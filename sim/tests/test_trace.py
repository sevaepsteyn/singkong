"""Tests for the reference trace that the JavaScript processor core is checked against. They need no firmware.

Run: .venv/bin/python -m unittest discover -s sim/tests -t .
"""
import unittest
from sim.trace import Tracer
from sim.tests.test_probe import WAIT, CONDITIONAL, BASE, RCC_CR, RCC_CFGR
from sim.tests.test_exceptions import ALL, MASKED


class TestTrace(unittest.TestCase):
    def test_register_uses_in_order(self):
        """Every read and write of a register is in the trace with its size and value, then the end."""
        t = Tracer(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2}); t.run(50)
        self.assertEqual([e for e in t.events if e[0] in 'rw'], [['r', RCC_CR, 4, 2], ['w', RCC_CFGR, 4, 0x80000000]])
        self.assertEqual(t.events[-1][0], 'end')

    def test_starts_with_the_state_at_reset(self):
        """The first entry is the processor's state before the first instruction: 13 registers, stack, link, place, flags."""
        t = Tracer(WAIT, BASE); t.run(10)
        kind, steps, state = t.events[0]
        self.assertEqual((kind, steps, len(state), state[13], state[15]), ('c', 0, 17, 0x20001000, BASE + 8))

    def test_states_at_intervals(self):
        """A state is recorded about every so many instructions, each at a count that only grows."""
        t = Tracer(ALL, BASE, every=100); t.run(2000)
        counts = [e[1] for e in t.events if e[0] == 'c']
        self.assertGreater(len(counts), 15)
        self.assertEqual(counts, sorted(set(counts)))

    def test_interrupts_with_their_moment(self):
        """Each interrupt the probe delivers is recorded with the count of instructions run before it. A supervisor call is
        not: the processor core has to do that one by itself."""
        t = Tracer(MASKED, BASE); t.run(500)
        self.assertEqual([e for e in t.events if e[0] == 'x'], [['x', 157, 14]])      # 6 at the start, 3 x 50 in the wait, 1 to unmask
        t = Tracer(ALL, BASE); t.run(60)
        self.assertEqual([e[2] for e in t.events if e[0] == 'x'], [14])

    def test_memory_changed_from_outside(self):
        """Memory that an effect changes behind the program's back is recorded, before the write that caused it."""
        t = Tracer(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2}, effects={RCC_CFGR: lambda p, v: p.fill(0x20000100, b'\x01\x02')}); t.run(50)
        kinds = [e for e in t.events if e[0] in 'mw']
        self.assertEqual(kinds, [['m', 0x20000100, '0102'], ['w', RCC_CFGR, 4, 0x80000000]])

    def test_the_trace_does_not_change_the_run(self):
        """Tracing leaves the program's result alone: conditional instructions after a register write still run."""
        t = Tracer(CONDITIONAL, BASE, every=1); t.run(100)
        self.assertEqual(t.state()[2:7], [1, 0, 5, 6, 7])


if __name__ == '__main__':
    unittest.main()
