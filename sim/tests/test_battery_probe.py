"""What the boot probe sees when KingSong's battery programs start: 2.19, the older 1.91 and the bootloader.

The expected values were first seen in a probe run. They are explained in docs/bms/reference.md, "Chip wiring", and the
table of pins there is compared with the run, so that the page and the program cannot drift apart.
Run: .venv/bin/python -m unittest sim.tests.test_battery_probe
Needs the battery programs (firmware/bms). About a minute.
"""
import json, re, unittest
from sim.battery import BatteryProbe, HZ, MASKS, MOVER, R, START, TIMER, files, pin_name, probe_of
from sim.pack_frames import request
from sim.probe import EVERY

FILES = files()
STEPS = 60_000_000                                    # 2.5 s of the battery's time
PAGE = R / 'docs/bms/reference.md'
RECORDED = json.loads((R / 'sim/engine/test/pack-frames.json').read_text())['requests']
COMMANDS = ('42', '44', 'C1', 'C2')


# The table of pins in the reference page, as {pin: (set up as, set or cleared, read one at a time)}
def page_pins():
    rows = re.findall(r'^\| `(P[A-DH]\d\d)` \| ([^|]+) \| (Yes|No) \| (Yes|No) \|', PAGE.read_text(), re.M)
    return {pin: (mode.strip(), driven == 'Yes', read == 'Yes') for pin, mode, driven, read in rows}


# A request as the second pack gets it on the 9,600 baud line: the byte A5, then the frame with pack number 2
def second(command):
    body = '250246%02XE00201' % command
    return b'\xa5' + ('~%s%04X\r' % (body, -sum(body.encode()) & 0xFFFF)).encode()


# A tiny program for tests of the probe itself: a stack, and a reset address where the processor loops for ever
def idle(): return (0x20001000).to_bytes(4, 'little') + (0x08003009).to_bytes(4, 'little') + b'\xfe\xe7'


class Mechanics(unittest.TestCase):
    """The probe's own parts, with values worked out by hand from the register list and the driver code."""

    def test_a_source_asks_only_when_flagged_and_not_masked(self):
        p = BatteryProbe(idle())
        p.ask(22); self.assertEqual(p.flag(22), 1); self.assertEqual(p.pending, set())           # masked after reset
        p.put(MASKS + 4 * 22, 0x0100); p.unmasked(22); self.assertEqual(p.pending, {16 + 22})    # the low byte is source 22's mask
        p.pending.clear(); p.ask(32 + 4); self.assertEqual(p.pending, set())                     # source 36 has the high byte of entry 4
        p.put(MASKS + 4 * 4, 0x0001); p.ask(36); self.assertEqual(p.pending, {16 + 4})           # and shares handler 4

    def test_serial_speed_is_the_driver_codes_formula(self):
        p = BatteryProbe(idle())
        p.put(0x40041214, 1 << 16); p.put(0x40041310, 0x67 << 9)      # divider 2^1, count 103: 48 MHz / 2 / 104 / 2
        self.assertAlmostEqual(p.speed(1), 48e6 / 2 / 104 / 2); self.assertEqual(round(p.speed(1)), 115_385)
        p.put(0x40041014, 5 << 16); p.put(0x40041110, 77 << 9)        # divider 2^5, count 77
        self.assertEqual(round(p.speed(0)), 9_615)

    def test_timer_period_is_count_plus_one_times_the_chosen_divider(self):
        p = BatteryProbe(idle())
        p.put(TIMER + 0x34, 0x00F0 << 16); p.put(TIMER + 0x10, 0x8000); p.put(TIMER + 0x198, 59_999)       # channel 0 on the second divider, 2^15
        self.assertEqual(p.period(0), 60_000 * 32_768)

    def test_a_transfer_block_goes_out_byte_by_byte_and_then_flags_the_sent_source(self):
        p = BatteryProbe(idle()); text = b'~hello\r'
        p.put(0x40041214, 1 << 16); p.put(0x40041310, 0x67 << 9); p.put(MASKS + 4 * 10, 0x0100)
        p.fill(0x20000100, text); p.fill(0x20000000 + 13, b'\x02')                                        # entry 13 uses block 2
        p.fill(0x20000040 + 32, (0x26).to_bytes(2, 'little') + (1).to_bytes(2, 'little') + len(text).to_bytes(2, 'little') * 2
               + (0x20000100).to_bytes(4, 'little') + (0x40041310).to_bytes(4, 'little'))
        p.put(MOVER + 8, 0x20000000); p.put(MOVER, 1 << 13); p.put(MOVER + 0x10, 1 << 13); p.move_asked(p, 0)
        self.assertEqual(bytes(p.sent[1]), b'~')                                                           # the first at once
        p.run(200_000); self.assertEqual(bytes(p.sent[1]), text)                                           # 7 bytes of 4,160 cycles
        self.assertEqual(p.word(MOVER), 0); self.assertEqual(p.sources(), {'ST1': 1})

    def test_pins_are_named_as_the_register_list_names_them(self):
        self.assertEqual([pin_name(3, 4), pin_name(0, 3), pin_name(7, 2)], ['PD04', 'PA03', 'PH02'])


@unittest.skipUnless('2.19' in FILES and 'boot' in FILES, 'needs firmware/bms')
class Start(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.p = probe_of('2.19'); cls.r = cls.p.run(STEPS)

    def test_2_19_runs_on_without_waiting_for_a_register(self):
        self.assertEqual(self.r.why, 'limit'); self.assertEqual(self.p.unserved, set())

    def test_2_19_works_out_48_mhz_and_a_tick_of_a_millisecond(self):
        self.assertEqual(self.p.word(0xE000E014), HZ // 1000 - 1)
        self.assertEqual(self.p.word(0x20000858), HZ)                 # the program's own figure for its clock

    def test_2_19_serial_units_speeds_and_sources(self):
        self.assertEqual([round(self.p.speed(n)) for n in (0, 1)], [9_615, 115_385])
        self.assertEqual(self.p.interrupts(), ['7 ST0', '8 SR0', '10 ST1', '11 SR1'])
        self.assertEqual(sorted(self.p.inputs), [0, 1, 2, 26, 129])   # the converter inputs it measures
        self.assertEqual(self.p.period(0), 60_000 * 32_768)           # timer unit 1, channel 0: started, its source left masked

    def test_2_19_pins_are_as_the_reference_page_says(self):
        run = {pin: (mode, pin in self.p.driven, pin in self.p.looked) for pin, mode in self.p.modes().items()}
        self.assertEqual(run, page_pins())
        self.assertLessEqual(set(self.p.driven) | set(self.p.looked), set(run))                 # nothing used that was not set up

    def test_2_19_answers_the_four_requests_as_pack_1_on_the_fast_line(self):
        p = probe_of('2.19'); p.run(36_000_000)
        for command in COMMANDS: p.receive(1, request(int(command, 16))); p.run(12_000_000)
        replies = bytes(p.sent[1]).decode().split('\r')[:-1]
        self.assertEqual([r[:9] for r in replies], [f'~250146{c}' for c in COMMANDS]); self.assertEqual(bytes(p.sent[0]), b'')
        # the name is as recorded from a single function, but for the pack number and so the checksum
        self.assertEqual(replies[2][9:-4], RECORDED['C1'][1][9:-5])
        # the fourth reply: 17 letters, with no serial number saved the program's own default (the recording has zeros there,
        # because a single function was run on memory that the program had not set up)
        self.assertEqual(bytes.fromhex(replies[3][13:47]), b'KSC02AV0222D08***')

    def test_2_19_answers_as_pack_2_on_the_slow_line_with_a_byte_before_each_frame(self):
        p = probe_of('2.19'); p.run(36_000_000)
        for command in COMMANDS: p.receive(0, second(int(command, 16))); p.run(12_000_000)
        replies = bytes(p.sent[0]).split(b'\r')[:-1]
        self.assertTrue(all(r[:1] == b'\xaa' for r in replies)); self.assertEqual(bytes(p.sent[1]), b'')
        self.assertEqual(replies[2][1:].decode() + '\r', RECORDED['C1'][1])                     # the recorded reply was made as pack 2
        p.receive(0, request(0x42)); p.run(12_000_000); self.assertEqual(len(bytes(p.sent[0]).split(b'\r')), 5)   # a frame without the byte: no answer

    def test_the_bootloader_alone_gives_its_version_on_the_fast_line(self):
        p = probe_of('boot'); r = p.run(24_000_000)
        self.assertEqual(r.why, 'limit'); self.assertEqual(bytes(p.sent[1]), b' ff ff Ver=1c'); self.assertEqual(round(p.speed(1)), 115_385)

    @unittest.skipUnless('1.91' in FILES and EVERY, 'needs 1.91, and KS_VERSIONS=all: the newest version only without it')
    def test_1_91_starts_with_the_same_clock_and_lines(self):
        p = probe_of('1.91'); r = p.run(STEPS)
        self.assertEqual(r.why, 'limit'); self.assertEqual(p.word(0xE000E014), HZ // 1000 - 1)
        self.assertEqual([round(p.speed(n)) for n in (0, 1)], [9_615, 115_385])
        self.assertEqual(p.interrupts(), ['3 INTP2', '8 SR0', '11 SR1', '18 TM00', '36 ?'])


if __name__ == '__main__':
    unittest.main()
