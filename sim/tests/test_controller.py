"""What the boot probe sees when KingSong's controller programs start. Needs the decrypted controller files.

Each expected value was first seen in a probe run and is explained in docs/controller/reference.md, "Board wiring".
Run: .venv/bin/python -m unittest discover -s sim/tests -t .
"""
import multiprocessing, re, unittest
from sim.probe import Probe, R, chosen
from sim.controller import ANSWERS, BASE, EFFECTS, START

STEPS = 20_000_000                                    # about 0.55 s of the wheel's time: all the set-up is done by then
SPI_DATA, TICK_RELOAD, PWM_TOP, PWM_REPEAT, PWM_MODE, HANDLERS = 0x4001300C, 0xE000E014, 0x40012C2C, 0x40012C30, 0x40012C00, 0xE000ED08
RATES = {'USART1': 0x40013808, 'USART3': 0x40004808, 'UART4': 0x40004C08}
PINS = {'A low': 0x40010800, 'A high': 0x40010804, 'B low': 0x40010C00, 'B high': 0x40010C04, 'C low': 0x40011000, 'C high': 0x40011004, 'D low': 0x40011400}
ORDER = (0x40012434, 0x40012430)                      # the first converter's list of inputs, 5 bits each
# The two converters, and the transfer channel that copies converter 1's results. Registers by the chip's manual (RM0008, chapter 11)
ADC1, ADC2, COPY = 0x40012400, 0x40012800, 0x40020008
FILES = sorted((R / 'firmware/controller').glob('*-decrypted.bin'), key=lambda f: re.search(r'_v(\d+)', f.name).group(1))


# Start one controller file in the probe and collect the facts the tests look at
def boot(file):
    sent, effects = [], dict(EFFECTS); effects[SPI_DATA] = lambda p, v: sent.append(v)
    p = Probe(file.read_bytes(), BASE, ANSWERS, effects, START); r = p.run(STEPS)
    inputs = [p.word(a) >> 5 * k & 31 for a in ORDER for k in range(6)][:9]
    reads, written = lambda a: p.log[a].reads if a in p.log else 0, lambda a: p.log[a].writes if a in p.log else 0
    spare = dict(mode=p.word(ADC2 + 0x04), places=p.word(ADC2 + 0x2C), inputs=(written(ADC2 + 0x30), written(ADC2 + 0x34)), results=reads(ADC2 + 0x4C),
                 pair=p.word(ADC1 + 0x04) >> 16 & 15, copied=(p.word(COPY + 8), p.word(COPY + 4), p.word(COPY) >> 8 & 15, reads(ADC1 + 0x4C)))
    return dict(spare=spare, version=int(re.search(r'_v(\d+)', file.name).group(1)), why=r.why, used=p.used - {SPI_DATA}, interrupts=p.interrupts(), sensor=bytes(sent[:16]).hex(),
                tick=p.word(TICK_RELOAD), top=p.word(PWM_TOP), repeat=p.word(PWM_REPEAT), centred=p.word(PWM_MODE) >> 5 & 3, handlers=p.word(HANDLERS),
                rates={n: p.word(a) for n, a in RATES.items()}, pins={n: f'{p.word(a):08x}' for n, a in PINS.items()}, inputs=inputs)


class TestController(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        with multiprocessing.Pool(6) as pool: cls.boots = pool.map(boot, chosen(FILES))    # the newest, or all 20 with KS_VERSIONS=all
        cls.new = cls.boots[-1]

    def test_all_files_are_here(self):
        self.assertEqual((len(FILES), self.new['version']), (20, 255))

    def test_every_version_starts(self):
        """No version stops for missing hardware or a fault, and each needs every made-up answer in sim/controller.py."""
        for b in self.boots:
            self.assertEqual((b['version'], b['why'], b['used']), (b['version'], 'limit', set(ANSWERS) | set(EFFECTS)))

    def test_clock(self):
        """The tick comes every 720,000 processor cycles, and the serial lines divide by 625 and 3,750: at 72 MHz that is
        100 ticks a second, 115,200 baud and (on the half-speed bus) 9,600 baud."""
        self.assertEqual(self.new['tick'], 719_999)
        self.assertEqual(self.new['rates'], {'USART1': 625, 'USART3': 3750, 'UART4': 3750})
        self.assertEqual(self.new['handlers'], BASE)

    def test_motor_timer(self):
        """The motor timer counts up and down to 2,250 (3,000 before 2.42) and reports after every second turn-round."""
        for b in self.boots:
            self.assertEqual((b['version'], b['top'], b['repeat'], b['centred']), (b['version'], 3000 if b['version'] < 242 else 2250, 1, 1))

    def test_interrupts(self):
        self.assertEqual(self.new['interrupts'], ['12 DMA1_Ch2', '14 DMA1_Ch4', '18 ADC1_2', '25 TIM1_UP', '37 USART1', '39 USART3', '52 UART4', '59 DMA2_Ch4_5'])

    def test_motion_sensor(self):
        """The first bytes sent to the motion sensor: read register 75, then write 6B, 6B, 19, 1A, 1C, 1B and 38."""
        self.assertEqual(self.new['sensor'], 'f5ff6b806b0019001a001c001b083801')

    def test_pins_and_inputs(self):
        self.assertEqual(self.new['pins'], {'A low': 'bbb30000', 'A high': '88834bbb', 'B low': '8b484400', 'B high': '33388b43',
                                            'C low': '44040400', 'C high': '44848b44', 'D low': '44444344'})
        self.assertEqual(self.new['inputs'], [9, 8, 0, 15, 11, 13, 17, 10, 16])

    def test_spare_list_of_converter_2(self):
        """Every version leaves converter 2 with a first list of 16 places (length field 15) whose inputs it never chooses,
        so all are input 0, with "scan" on (and the second list's interrupt: 0x180). It never reads that converter's result.
        The two converters do not work as a pair, and the transfer channel copies 9 results of 16 bits from converter 1's
        result register, which the program itself does not read either. See "Board wiring" in docs/controller/reference.md."""
        for b in self.boots:
            self.assertEqual((b['version'], b['spare']), (b['version'], dict(mode=0x180, places=0xFF00000, inputs=(0, 0), results=0, pair=0, copied=(ADC1 + 0x4C, 9, 5, 0))))

    def test_versions_agree(self):
        """Apart from the motor timer's count, all 20 versions set the board up the same way."""
        for b in self.boots:
            for key in ('interrupts', 'sensor', 'tick', 'rates', 'pins', 'inputs'): self.assertEqual((b['version'], b[key]), (b['version'], self.new[key]))


if __name__ == '__main__':
    unittest.main()
