"""Tests for the boot probe, using tiny hand-written programs. They need no firmware.

Run: .venv/bin/python -m unittest discover -s sim/tests -t .
"""
import struct, unittest
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6
from sim.probe import Probe, name_of

BASE, RCC_CR, RCC_CFGR = 0x8008000, 0x40021000, 0x40021004


# A program image: stack pointer, start address, then the code at BASE + 8 and one constant after it
def program(code, constant):
    words = struct.pack(f'<{len(code)}H', *code)
    assert len(words) % 4 == 0
    return struct.pack('<2I', 0x20001000, BASE + 9) + words + struct.pack('<I', constant)


# Waits until bit 1 of a register is set, then writes the shifted value to the next register and stops in a loop
WAIT = program([0x4802, 0x6801, 0x078A, 0xD5FC, 0x6042, 0xE7FE], RCC_CR)
# Sets bit 0 of a register through its bit-band address, then loops
BITBAND = program([0x4801, 0x2101, 0x6001, 0xE7FE], 0x42000000 + (RCC_CR - 0x40000000) * 32)
# Reads two registers in turn (0x40012408 and 0x400 further on) until bit 1 is set in either: built with the Arm toolchain from
#   ldr r0, =0x40012408;  loop: ldr r1, [r0]; ldr.w r2, [r0, #0x400]; orrs r1, r2; lsls r3, r1, #30; bpl loop;  b .
TWO = bytes.fromhex('001000200980000803480168d0f8002411438b07f9d5fee708240140')
# Writes a register from inside a group of conditional instructions, then calls a function: built with the Arm toolchain from
#   ldr r0, =0x40021000; r1 = 1; r3 = 0; cmp r1, #1; ittee eq; streq r1, [r0]; moveq r2, #1; movne r2, #2; movne r3, #3; bl next; b .
#   next: r4 = 5; r5 = 6; r6 = 7; return
CONDITIONAL = bytes.fromhex('0010002009800008074801210023012907bf016001220222032300f001f8fee7052406250726704700100240')
# Reads an address where the chip has nothing
NOTHING = program([0x4801, 0x6801, 0xE7FE, 0xE7FE], 0x60000000)


class TestPrograms(unittest.TestCase):
    def test_the_test_program_is_what_we_think(self):
        """The hand-written numbers really are the instructions meant (checked with the disassembler)."""
        text = [f'{i.mnemonic} {i.op_str}' for i in Cs(CS_ARCH_ARM, CS_MODE_THUMB).disasm(WAIT[8:20], BASE + 8)]
        self.assertEqual(text, ['ldr r0, [pc, #8]', 'ldr r1, [r0]', 'lsls r2, r1, #0x1e', 'bpl #0x800800a', 'str r2, [r0, #4]', 'b #0x8008012'])


class TestProbe(unittest.TestCase):
    def test_a_wait_for_hardware_is_found(self):
        """A loop that keeps reading one register is reported, with the place and the register."""
        p = Probe(WAIT, BASE); r = p.run(1_000_000)
        self.assertEqual((r.why, r.pc, r.register), ('waiting', BASE + 10, RCC_CR))
        self.assertLess(r.steps, 100_000)

    def test_registers_are_logged(self):
        """Every register touched is in the log with its counts, where it was first used, and what was written."""
        p = Probe(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2}); r = p.run(1000)
        self.assertEqual(r.why, 'limit')
        cr, cfgr = p.log[RCC_CR], p.log[RCC_CFGR]
        self.assertEqual((cr.reads, cr.writes, cr.first_pc), (1, 0, BASE + 8))
        self.assertEqual((cfgr.reads, cfgr.writes, cfgr.values), (0, 1, [0x80000000]))

    def test_answers_are_counted(self):
        """The made-up hardware answers that were needed are listed, so that none is forgotten."""
        p = Probe(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2, RCC_CFGR: lambda p, v: 0}); p.run(1000)
        self.assertEqual(p.used, {RCC_CR})

    def test_a_wait_for_two_registers_is_found(self):
        """A loop that reads two registers in turn is waiting too. It is reported with the one that got there first."""
        r = Probe(TWO, BASE).run(1_000_000)
        self.assertEqual((r.why, r.register), ('waiting', 0x40012408))

    def test_a_write_can_do_something(self):
        """A register can be given an effect: here, writing to one sets another."""
        p = Probe(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2}, effects={RCC_CFGR: lambda p, v: p.put(0x40021008, v >> 4)})
        p.run(1000)
        self.assertEqual(p.word(0x40021008), 0x8000000)
        self.assertEqual(p.used, {RCC_CR, RCC_CFGR})

    def test_report_shows_the_last_value(self):
        """The report gives each register's value at the end of the run."""
        p = Probe(WAIT, BASE, answers={RCC_CR: lambda p, v: v | 2}); p.run(1000)
        line = next(l for l in p.report().split('\n') if l.startswith('RCC+04'))
        self.assertEqual(line.split()[:6], ['RCC+04', '40021004', '0', '1', '08008010', '80000000'])

    def test_logging_does_not_disturb_the_program(self):
        """A register write inside a group of conditional instructions leaves the instructions after it alone.
        (With one of Unicorn's memory hooks on that write, version 2.1.4 skips some of them.)"""
        p = Probe(CONDITIONAL, BASE); p.run(100)
        self.assertEqual([p.u.reg_read(r) for r in (UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6)], [1, 0, 5, 6, 7])
        self.assertEqual(p.log[RCC_CR].writes, 1)

    def test_code_hooks_do_not_disturb_the_program(self):
        """The other scripts here use Unicorn's code hooks. Those do not have that fault."""
        from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
        u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        for start in (0x8000000, 0x20000000, 0x40000000): u.mem_map(start, 0x30000)
        u.mem_write(BASE, CONDITIONAL); u.reg_write(UC_ARM_REG_SP, 0x20001000); u.hook_add(UC_HOOK_CODE, lambda *a: None)
        u.emu_start(BASE + 9, 0, count=40)
        self.assertEqual([u.reg_read(r) for r in (UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6)], [1, 0, 5, 6, 7])

    def test_memory_hook_fault_in_unicorn(self):
        """Unicorn 2.1.4 only: an empty memory-write hook on that write makes the program skip instructions (Unicorn issue 2309).
        Version 2.1.3 and the dev branch after pull request 2344 give the right values, so this is skipped on other versions."""
        import unicorn
        from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_MEM_WRITE
        if unicorn.__version__ != '2.1.4': self.skipTest('the fault is known in 2.1.4 only')
        u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        for start in (0x8000000, 0x20000000, 0x40000000): u.mem_map(start, 0x30000)
        u.mem_write(BASE, CONDITIONAL); u.reg_write(UC_ARM_REG_SP, 0x20001000); u.hook_add(UC_HOOK_MEM_WRITE, lambda *a: None)
        u.emu_start(BASE + 9, 0, count=40)
        self.assertEqual([u.reg_read(r) for r in (UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R4, UC_ARM_REG_R5, UC_ARM_REG_R6)], [0, 0, 5, 6, 0])

    def test_starting_values(self):
        """A register can be given the value it has after reset. It is not in the log until the program uses it."""
        p = Probe(WAIT, BASE, start={RCC_CR: 0x83}); r = p.run(1000)
        self.assertEqual((r.why, p.word(RCC_CFGR)), ('limit', 0xC0000000))
        q = Probe(BITBAND, BASE, start={0x40010800: 0x44444444}); q.run(100)
        self.assertNotIn(0x40010800, q.log)

    def test_bit_band(self):
        """A write to a bit-band address changes one bit of the register behind it, and is logged as that register."""
        p = Probe(BITBAND, BASE); p.run(100)
        self.assertEqual(p.word(RCC_CR), 1)
        self.assertEqual(p.log[RCC_CR].writes, 1)

    def test_nothing_there(self):
        """An address with nothing behind it stops the run and says where."""
        r = Probe(NOTHING, BASE).run(100)
        self.assertEqual((r.why, r.pc, r.register), ('fault', BASE + 10, 0x60000000))

    def test_same_again(self):
        """Two runs of the same program give the same log."""
        a, b = Probe(WAIT, BASE), Probe(WAIT, BASE); a.run(5000); b.run(5000)
        self.assertEqual(a.report(), b.report())

    def test_interrupts_switched_on(self):
        """The probe keeps the list of interrupts the program has switched on (NVIC set and clear registers), by name."""
        p = Probe(WAIT, BASE)
        for register, value in ((0xE000E100, 1 << 25), (0xE000E104, 1 << 5 | 1 << 7), (0xE000E184, 1 << 7)): p.write(p.u, register - 0xE000E000, 4, value, 0xE000E000)
        self.assertEqual(p.interrupts(), ['25 TIM1_UP', '37 USART1'])

    def test_unknown_address_has_no_name(self):
        """An address outside the chip's parts is shown as a number."""
        self.assertEqual(name_of(0x60000000), '60000000')
        self.assertEqual(name_of(0), '00000000')

    def test_names(self):
        """Addresses are shown by the names in the chip's manual."""
        self.assertEqual(name_of(RCC_CR), 'RCC+00')
        self.assertEqual(name_of(0x40013804), 'USART1+04')
        self.assertEqual(name_of(0xE000E010), 'SysTick+00')


if __name__ == '__main__':
    unittest.main()
