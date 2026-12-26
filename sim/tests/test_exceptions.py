"""Tests for the probe's processor exceptions: task switch request (PendSV), supervisor call (SVC) and timer tick (SysTick).

The programs were written in assembly, shown above each one, and built with the Arm toolchain for address 0x8008000.
Each starts with the table of 16 start addresses that the processor reads. They need no firmware.
Run: .venv/bin/python -m unittest discover -s sim/tests -t .
"""
import unittest
from unicorn.arm_const import *
from sim.probe import Probe, CYCLES_PER_STEP

BASE = 0x8008000
TABLE = '0010002041800008' + '00000000' * 9 + '{svc}0000000000000000{pendsv}{systick}'

# reset:  r4-r7 = 0; ask for PendSV; nop; nop; svc 0; r6 += 16; SysTick: every 100 cycles, with interrupt
# loop:   r4 += 1; b loop
# pendsv: r5 += 1; return        svc: r6 += 1; return        systick: r7 += 1; return
ALL = bytes.fromhex(TABLE.format(svc='6b800008', pendsv='67800008', systick='6f800008') +
                    '0c484ff080510024002500260027016000bf00bf00df1036074863214160072101600134fde7013570470136704701377047000004ed00e010e000e0')

# reset:  interrupts off; r4 = r5 = 0; ask for PendSV
# wait:   r4 += 1; until r4 == 50; interrupts on
# loop:   r4 += 1; b loop
# pendsv: r5 = r4; return
MASKED = bytes.fromhex(TABLE.format(svc='00000000', pendsv='5b800008', systick='00000000') +
                       '72b607484ff080510024002501600134322cfcd162b60134fde725467047000004ed00e0')

# reset:  build a saved task at 0x20000800 (r0 = 0x77, start address = task); process stack = 0x20000800; ask for PendSV
# loop:   b loop
# pendsv: return to the task on the process stack (lr = 0xFFFFFFFD)
# task:   r6 = 11; b .
SWITCH = bytes.fromhex(TABLE.format(svc='00000000', pendsv='5f800008', systick='00000000') +
                       '09480a4981614ff08071c1617721016080f3098806484ff080510160fee76ff0020e70470b26fee7000800206580000804ed00e0')


# The probe after running a program for some steps, and a function that reads a register
def ran(image, steps):
    p = Probe(image, BASE); r = p.run(steps)
    return p, r, lambda name: p.u.reg_read(globals()['UC_ARM_REG_' + name])


class TestExceptions(unittest.TestCase):
    def test_pendsv_and_svc(self):
        """Each handler runs once, and the program carries on after the supervisor call."""
        p, r, reg = ran(ALL, 60)
        self.assertEqual(r.why, 'limit')
        self.assertEqual((reg('R5'), reg('R6')), (1, 17))

    def test_tick(self):
        """The timer tick comes every 100 processor cycles once it is switched on, and nothing is skipped or run twice."""
        p, r, reg = ran(ALL, 10_000)
        ticks = reg('R7')
        self.assertTrue(10_000 * CYCLES_PER_STEP // 100 - 3 <= ticks <= 10_000 * CYCLES_PER_STEP // 100, ticks)
        # every step is accounted for: 20 at the start with its two handlers, 2 for each turn of the loop, 2 for each tick
        self.assertLessEqual(abs(r.steps - (20 + 2 * reg('R4') + 2 * ticks)), 2)

    def test_masked(self):
        """With interrupts off the request waits; it is served right after they are switched on."""
        p, r, reg = ran(MASKED, 500)
        self.assertIn(reg('R5'), (50, 51))
        self.assertGreater(reg('R4'), 100)

    def test_back_in_thread(self):
        """After a handler the processor is back in normal code with its registers as before."""
        p, r, reg = ran(MASKED, 500)
        self.assertEqual(reg('IPSR'), 0)
        self.assertEqual(reg('R0'), 0xE000ED04)
        self.assertEqual(reg('SP'), 0x20001000)

    def test_switch_to_a_task(self):
        """A handler can return to a task saved on the process stack, as the operating system does to start its first task."""
        p, r, reg = ran(SWITCH, 200)
        self.assertEqual((reg('R6'), reg('R0')), (11, 0x77))
        self.assertEqual(reg('SP'), 0x20000820)
        self.assertEqual(reg('CONTROL') & 2, 2)
        self.assertEqual(reg('MSP'), 0x20000FE0)      # the main stack keeps the 32 bytes saved on it: nothing returned there

    def test_same_again(self):
        """Two runs give the same result, step for step."""
        a, b = ran(ALL, 5000), ran(ALL, 5000)
        self.assertEqual([a[2](f'R{n}') for n in range(8)], [b[2](f'R{n}') for n in range(8)])


if __name__ == '__main__':
    unittest.main()
