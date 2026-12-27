"""What the boot probe sees when KingSong's display programs start and are sent one message of each kind.

Each expected value was first seen in a probe run and is explained in docs/display/reference.md, "Chip wiring".
Run: .venv/bin/python -m unittest sim.tests.test_display_probe
Needs the display programs (firmware/display). All 11 take about a minute.
"""
import multiprocessing, unittest
from sim.display import ANSWERS, DisplayProbe, HZ, files
from sim.probe import name_of, EVERY

STEPS = 72_000_000                                    # 2.25 s of the display's time: the whole story of sim/display.py
FILES = files()
TICK, CLOCK = 0xE000E014, 0x40021004
# Registers that hold the wiring, by name: the value after the run must be the same in every version
SAME = {'clock choice': 0x40021004, 'clock control': 0x40021000, 'tick': 0xE000E014, 'handlers': 0xE000ED08,
        'timer 1 top': 0x40012C2C, 'timer 1 divider': 0x40012C28, 'timer 1 requests': 0x40012C0C, 'timer 1 burst': 0x40012C48,
        'timer 1 modes a': 0x40012C18, 'timer 1 modes b': 0x40012C1C, 'timer 1 outputs': 0x40012C20,
        'timer 3 top': 0x4000042C, 'timer 3 divider': 0x40000428, 'timer 3 requests': 0x4000040C, 'timer 3 modes b': 0x4000041C, 'timer 3 outputs': 0x40000420,
        'timer 2 top': 0x4000002C, 'timer 2 divider': 0x40000028, 'timer 6 top': 0x4000102C, 'timer 6 divider': 0x40001028,
        'SPI control 1': 0x40003800, 'SPI control 2': 0x40003804, 'port B low': 0x40010C00, 'port B high': 0x40010C04,
        'converter inputs': 0x40012434, 'remap': 0x40010004,
        'transfer 1': 0x40020008, 'transfer 1 count': 0x4002000C, 'transfer 1 from': 0x40020010,
        'transfer 2': 0x4002001C, 'transfer 2 count': 0x40020020, 'transfer 2 to': 0x40020024,
        'transfer 4': 0x40020044, 'transfer 4 from': 0x4002004C, 'transfer 5': 0x40020058, 'transfer 5 to': 0x40020060,
        'transfer 6': 0x4002006C, 'transfer 6 count': 0x40020070, 'transfer 6 to': 0x40020074, 'update flag page': 0x40022014, 'restart': 0xE000ED0C}
EXPECTED = {'clock choice': 0x38840A, 'clock control': 0x03000003, 'tick': 639_999, 'handlers': 0x8004000,
            'timer 1 top': 88, 'timer 1 divider': 0, 'timer 1 requests': 0x200, 'timer 1 burst': 0x20E,
            'timer 1 modes a': 0x6868, 'timer 1 modes b': 0x6868, 'timer 1 outputs': 0x3333,
            'timer 3 top': 88, 'timer 3 divider': 0, 'timer 3 requests': 0x200, 'timer 3 modes b': 0x68, 'timer 3 outputs': 0x303,
            'timer 2 top': 3200, 'timer 2 divider': 1, 'timer 6 top': 16000, 'timer 6 divider': 1,
            'SPI control 1': 0x43, 'SPI control 2': 3, 'port B low': 0x3333333B, 'port B high': 0xBBBB3344,
            'converter inputs': 3, 'remap': 0x02000000,
            'transfer 1': 0x25A1, 'transfer 1 count': 1, 'transfer 1 from': 0x4001244C,
            'transfer 2': 0x1B3, 'transfer 2 count': 6363, 'transfer 2 to': 0x40012C4C,
            'transfer 4': 0x83, 'transfer 4 from': 0x4000380C, 'transfer 5': 0x91, 'transfer 5 to': 0x4000380C,
            'transfer 6': 0x1B3, 'transfer 6 count': 2121, 'transfer 6 to': 0x4000043C, 'update flag page': 0x0803D000, 'restart': 0x05FA0304}
PARTS = ['ADC1', 'AFIO', 'BKP', 'DMA1', 'FLASH', 'GPIOA', 'GPIOB', 'NVIC', 'PWR', 'RCC', 'SCB', 'SPI2', 'SysTick', 'TIM1', 'TIM2', 'TIM3', 'TIM6']
PORT_A = (0x40010800, 0x40010804)


# Run one display file through the story and collect the facts the tests look at
def boot(item):
    version, file = item
    p = DisplayProbe(file.read_bytes()); r = p.run(STEPS)
    return dict(version=version, why=r.why, interrupts=p.interrupts(), answers=p.used & set(ANSWERS), parts=sorted({name_of(a).split('+')[0] for a in p.log}),
                same={n: p.word(a) for n, a in SAME.items()}, port_a=[p.word(a) for a in PORT_A], messages=p.messages, replies=[x.hex() for x in p.replies],
                rounds=p.rounds, dropped=p.dropped, pulses={n: (len(v), set(v)) for n, v in p.pulses.items()},
                pages=sorted(v for v in p.log[0x40022014].values), seconds=p.cycles() / HZ)


@unittest.skipUnless(len(FILES) == 11, 'needs the 11 display programs')
class TestDisplayProbe(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with multiprocessing.Pool(6) as pool: cls.boots = {b['version']: b for b in pool.map(boot, FILES.items() if EVERY else [('1.13', FILES['1.13'])])}   # the newest, or all 11 with KS_VERSIONS=all
        cls.new = cls.boots['1.13']

    def test_every_version_runs_the_whole_story(self):
        """No version stops for missing hardware or a fault; each takes all 86 messages, has a reply ready for each, and needs
        every made-up answer in sim/display.py. No interrupt came while it was switched off."""
        for v, b in self.boots.items():
            self.assertEqual((v, b['why'], b['messages'], len(b['replies']), b['answers'], b['dropped']), (v, 'limit', 86, 86, set(ANSWERS), 0))

    def test_every_version_uses_the_same_parts_and_interrupts(self):
        """Seventeen parts of the chip and five of its interrupts: three transfers, timer 2 and timer 6."""
        for v, b in self.boots.items():
            self.assertEqual((v, b['parts'], b['interrupts']), (v, PARTS, ['12 DMA1_Ch2', '14 DMA1_Ch4', '16 DMA1_Ch6', '28 TIM2', '54 TIM6']))

    def test_every_version_sets_the_chip_up_the_same_way(self):
        """Clock, tick, timers, SPI, transfers and port B: the same values in all 11 files."""
        for v, b in self.boots.items(): self.assertEqual((v, b['same']), (v, EXPECTED))

    def test_clock_is_64_mhz_from_the_chips_own_oscillator(self):
        """The clock choice asks for the multiplier's output (bits 0-1 = 2), fed by half the inner 8 MHz oscillator (bit 16
        = 0), times 16 (bits 18-21 = 14): 64 MHz. The tick then counts 640,000 cycles: 10 ms. The outer crystal (bit 16 of
        the control register) is never switched on."""
        choice, control = self.new['same']['clock choice'], self.new['same']['clock control']
        self.assertEqual((choice & 3, choice >> 16 & 1, (choice >> 18 & 15) + 2, control >> 16 & 1), (2, 0, 16, 0))
        self.assertEqual(8_000_000 // 2 * 16 // (self.new['same']['tick'] + 1), 100)

    def test_strips(self):
        """Each strip timer counts 89 cycles for a bit, and asks for new compare values at each match of its first channel
        (bit 9). Timer 1 takes three at a time into compare 2 to 4 (burst: 3 values from register 14). A round is 2,121 bits and
        the rounds follow each other without a gap: about 339 a second."""
        burst = self.new['same']['timer 1 burst']
        self.assertEqual(((burst >> 8 & 31) + 1, (burst & 31) * 4), (3, 0x38))
        for v, b in self.boots.items():
            self.assertEqual((v, b['pulses'][2][0], b['pulses'][6][0]), (v, 6363, 2121))
            self.assertLessEqual(b['pulses'][2][1] | b['pulses'][6][1], {0, 22, 66})
            self.assertAlmostEqual(b['rounds'][2] / b['seconds'], HZ / 89 / 2121, delta=20)

    def test_tracker_pins_come_with_1_12(self):
        """PA7 and PA8 are outputs from 1.12 on; before that they are left as inputs."""
        for v, b in self.boots.items():
            self.assertEqual((v, [f'{x:08x}' for x in b['port_a']]), (v, ['33330333', '3884bbb3'] if v in ('1.12', '1.13') else ['43330333', '3884bbb4']))

    def test_flash_pages(self):
        """Every version erases the update flag page 0803D000 when asked for update mode. Only 1.11 and 1.12 erase two more
        pages in this story, 0803C000 and 0803C800: their saved colours."""
        for v, b in self.boots.items():
            self.assertEqual((v, b['pages']), (v, [0x803C000, 0x803C800, 0x803D000] if v in ('1.11', '1.12') else [0x803D000]))

    def test_version_reply(self):
        """Every version answers the version query with its own number, as two digits and 01: "13 01" for 1.13."""
        for v, b in self.boots.items():
            found = [r for r in b['replies'] if r.startswith('00a55523')]
            self.assertTrue(found, v)
            self.assertEqual((v, found[0][12:16]), (v, v[2:4] + '01'))
