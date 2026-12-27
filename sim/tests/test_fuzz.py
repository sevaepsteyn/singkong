"""Tests for the single-instruction cases that the JavaScript processor core is checked against. They need no firmware.

Run: .venv/bin/python -m unittest discover -s sim/tests -t .
"""
import unittest
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_R0
from sim.fuzz import Reference, cases, CODE, POINTER

FLAGS = dict(n=1 << 31, z=1 << 30, c=1 << 29, v=1 << 28)


class TestFuzz(unittest.TestCase):
    def setUp(self): self.ref = Reference()

    # Run instruction bytes (hex) with r0-r12 set from a list; returns the registers after, the flags and the memory changes
    def run_one(self, code, registers, flags=0):
        before = (registers + [0] * 13)[:13] + [POINTER, 0x1234, flags]
        after, memory = self.ref.run(bytes.fromhex(code), before, 1)
        return after[:16], after[16], memory

    def test_add_with_flags(self):
        """adds r0, r1, r2 with 0x7FFFFFFF + 1: the result is negative and has overflowed."""
        r, flags, _ = self.run_one('8818', [0, 0x7FFFFFFF, 1])
        self.assertEqual((r[0], flags & 0xF0000000), (0x80000000, FLAGS['n'] | FLAGS['v']))
        self.assertEqual(r[15], CODE + 2)

    def test_store_is_recorded(self):
        """str r1, [r0] changes four bytes of memory, and they are listed."""
        r, flags, memory = self.run_one('0160', [POINTER, 0xAABBCCDD])
        self.assertEqual(memory, [[POINTER, 0xDD], [POINTER + 1, 0xCC], [POINTER + 2, 0xBB], [POINTER + 3, 0xAA]])

    def test_conditional_group(self):
        """it eq; adds r0, #1 with the zero flag clear: the add is skipped. With it set, the add runs and leaves the flags alone."""
        r, flags, _ = self.ref.run(bytes.fromhex('08bf0130'), [5] + [0] * 12 + [POINTER, 0, 0], 0)[0][:1], None, None
        self.assertEqual(r, [5])
        after, _ = self.ref.run(bytes.fromhex('08bf0130'), [5] + [0] * 12 + [POINTER, 0, FLAGS['z']], 0)
        self.assertEqual((after[0], after[16] & 0xF0000000, after[13], after[15]), (6, FLAGS['z'], POINTER, CODE + 4))

    def test_one_case_does_not_leak_into_the_next(self):
        """A second instruction at the same place is run as itself, not as the first one again."""
        self.run_one('8818', [0, 1, 1])
        r, flags, _ = self.run_one('881a', [0, 9, 2])              # subs r0, r1, r2
        self.assertEqual(r[0], 7)

    def test_invalid_is_refused(self):
        """Bytes that are no Cortex-M3 instruction give no case."""
        self.assertIsNone(self.ref.run(bytes.fromhex('ffffffff'), [0] * 16, 1))

    def test_cases_repeat_and_cover(self):
        """The same seed gives the same cases, and they include short, long and conditional-group instructions."""
        a, b = cases(3, 7, 20_000), cases(3, 7, 20_000)
        self.assertEqual(a, b)
        self.assertNotEqual(a, cases(3, 8, 20_000))
        names = [c[0].removeprefix('it; ').split()[0].removesuffix('.w') for c in a]
        self.assertLessEqual(max(names.count(n) for n in set(names)), 3)
        self.assertGreater(len(set(names)), 60)
        self.assertTrue(any(len(c[1]) == 4 for c in a) and any(len(c[1]) == 8 for c in a) and any(c[2] == 2 for c in a))
        for c in a: self.assertEqual((len(c[3]), len(c[4])), (16, 17))

    def test_unicorns_cortex_m0_does_not_refuse_what_a_cortex_m0_must(self):
        """Why the refusals come from ARM's list and not from Unicorn: its Cortex-M0 divides and loads from an odd address."""
        from unicorn.arm_const import UC_CPU_ARM_CORTEX_M0
        for code, registers, expected in (('b1fbf2f0', [0, 30, 3], 10), ('0868', [0, POINTER + 1], None)):
            u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS); u.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_M0)
            u.mem_map(0x8000000, 0x2000); u.mem_map(0x20000000, 0x4000); u.mem_write(CODE, bytes.fromhex(code))
            for n, v in enumerate(registers): u.reg_write(UC_ARM_REG_R0 + n, v)
            u.emu_start(CODE | 1, CODE + len(code) // 2)
            if expected is not None: self.assertEqual(u.reg_read(UC_ARM_REG_R0), expected)

    def test_cases_for_the_small_processor(self):
        """Short instructions and the call have a result; long ones, compare-and-branch and unaligned addresses are refused."""
        found = cases(3, 7, 40_000, small=True); names = {}
        for c in found: names.setdefault(c[0].split()[0], set()).add('refused' if c[4] is None else 'runs')
        self.assertEqual(names['adds'], {'runs'}); self.assertEqual(names['bl'], {'runs'}); self.assertEqual(names['muls'], {'runs'})
        for name in ('cbz', 'movw', 'udiv', 'adds.w', 'ldr.w', 'tbb', 'clz'): self.assertEqual(names[name], {'refused'}, name)
        self.assertEqual(names['ldrh'], {'refused', 'runs'}); self.assertEqual(names['ldrb'], {'runs'})
        self.assertFalse(any(c[0].startswith('it') for c in found))


if __name__ == '__main__':
    unittest.main()
