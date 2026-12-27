"""KingSong's battery program in the boot probe: what it needs from its chip in order to start and run.

Usage: .venv/bin/python -m sim.probe --part battery [version, default 2.19, or "boot" for the bootloader] [steps]
No hardware access. The chip is taken to be a CMSemicon BAT32G157 (likely: docs/bms/chips.md). It was written before a manual was
found (docs/sources.md [140], of two sister chips; sim/engine/batterychip.js follows that). Everything here about the chip
comes from two files of the maker's pack (docs/sources.md [60]): the register list, for where a register is and what its bits are called, and the maker's driver code, for how a register is meant to be used.
KingSong's program uses that driver code nearly word for word. Nothing here says how the chip's parts behave in time.

What the probe gives the program, each made up from those names and that code:
  flash          "finished" (FLSTS bit 0) at once after every byte written and every sector erased
  interrupts     64 sources share 32 handlers. Each source has a flag byte and a mask byte; a source asks for its handler
                 when its flag is set and its mask is 0. The handlers clear the flags themselves
  converter      a conversion started (ADM0 bit 7) is finished at once: flag 22 is set and the result register holds the
                 value given for the chosen input in `analog`, or half of the range
  serial units   a byte written to a unit's send register is kept in `sent`, and the unit's "sent" source is flagged
  timer unit 1   a channel that is started flags its source after (its count + 1) x its divider cycles, again and again
  transfers      the program sends a message by giving the transfer controller a block of bytes and the serial unit's
                 send register, and asking for the first transfer itself. Each further byte follows one byte's time later
                 (10 bits at the speed the unit's registers give by the driver code's formula); after the last, the
                 unit's "sent" source is flagged. Only transfers to a serial unit are served
Not given: any byte arriving on a serial line, the battery chip (the program talks to it by moving two pins itself), and
the other devices on the board. Pins read as 0 unless `pins` says otherwise.
Time is the probe's: two cycles for every instruction, at the 48 million cycles a second the program works out for itself.
"""
import heapq, pathlib, re, struct
from unicorn.arm_const import UC_ARM_REG_R0, UC_ARM_REG_R1
from sim.probe import Probe, R, SYSTEM

BASE, BOOT, HZ = 0x8003000, 0x8000000, 48_000_000
FLAGS, MASKS = 0x40006000, 0x40006100                 # a flag and a mask for each interrupt source: byte 0 for sources 0-31, byte 1 for 32-63
FLSTS, FLERMD = 0x40020000, 0x4002000C                # flash: status, and the kind of erase asked for
ADM0, ADS, ADCR = 0x40045000, 0x40045008, 0x4004500C  # converter: mode (bit 7 starts), input, result (in the upper half of the word at +0C)
PORTS = 0x40040000                                    # the pins: levels at +00 (a word for A and B, then C and D, ... H in the upper half of +0C), read back at +80
UNITS = {0x40041000: (0, 7), 0x40041200: (1, 10), 0x40041400: (2, 13)}       # serial units: base -> its number, and its "sent" source
MOVER = 0x40005000                                    # the transfer controller (the list calls it DMA): switches at +00, table address at +08, requests at +10
MOVED = {11: 7, 12: 8, 13: 10, 14: 11, 15: 13, 16: 14}                     # its entry for each serial source: entry -> interrupt source (driver code [60])
TIMER = 0x40042180                                    # timer unit 1 (TM81): eight channels; sources 27 to 30 for the first four
CONVERTER, TIMER_SOURCE = 22, 27
TICK_NOW = 0xE000E018                                 # the processor's tick counter: its value now
LETTERS = 'ABCD...H'                                  # the program numbers the ports 0 to 3 (and 7): the register list calls them A to D (and H)
# The program's own function for reading one pin (port in r0, pin in r1), by its bytes: at 0x08007FAC in 2.19
READ_PIN = bytes.fromhex('10b502460120884083b202485400005b184010bd')

# The interrupt sources in the order of their numbers, from the register list [60]
IRQS = ('LVI INTP0 INTP1 INTP2 INTP3 USBI USBR ST0 SR0 SRE0 ST1 SR1 SRE1 ST2 SR2 SRE2 IICA0 IICA1 TM00 TM01 TM02 TM03 ADC RTC KEY '
        'CMP0 CMP1 TM10 TM11 TM12 TM13 FMC').split()

# The chip's parts by address, from the register list [60]: enough to name every register the battery programs use
NAMES = sorted({
    0x40005000: 'DMA', 0x40006000: 'INT.IF', 0x40006100: 'INT.MK', 0x4001C000: 'DIV', 0x40020000: 'FMC', 0x40020400: 'CGC',
    0x40020420: 'CGC.PER0', 0x40020440: 'LVD', 0x40020800: 'CGC+400', 0x40021000: 'WDT.WDTE', 0x40021C00: 'CGC.HOCO',
    0x40040000: 'PORT', 0x40040470: 'MISC', 0x40040900: 'PORT.CFG', 0x40041000: 'SCI0', 0x40041200: 'SCI1', 0x40041400: 'SCI2',
    0x40041A30: 'IICA0', 0x40041D80: 'TM40', 0x40042180: 'TM81', 0x40042400: 'SPIHS0', 0x40042800: 'SPIHS1', 0x40042E30: 'IICA1',
    0x40043400: 'ELC', 0x40043840: 'CMP', 0x40044B30: 'KEY', 0x40044F00: 'RTC', 0x40045000: 'ADC', 0x40045B38: 'INTM',
    0x40080000: 'USBF', 0xE000E000: 'SCS', 0xE000E010: 'SysTick', 0xE000E100: 'NVIC', 0xE000ED00: 'SCB',
}.items())

# Values after reset, from the register list [60]: every pin an input, every interrupt source masked
START = {MASKS + 4 * n: 0x0101 for n in range(32)}
START.update({PORTS + 0x10: 0xFFFFFFFF, PORTS + 0x14: 0xFFFFFFFF, PORTS + 0x1C: 0xFFFF0000,      # PMA to PMH: inputs
              PORTS + 0x50: 0xFFF7FFFF, PORTS + 0x54: 0xFFFFFFFF,                                # PMCA to PMCD: analog
              PORTS + 0x20: 0x00080400, PORTS + 0x24: 0x00010000, PORTS + 0x2C: 0x00030000})     # PUA to PUH: four pull-ups


# A pin by the register list's name, such as PD04, from the program's port number and pin
def pin_name(port, pin): return f'P{LETTERS[port] if port < len(LETTERS) else "?"}{pin:02d}'


# The part an address belongs to and the distance into it, such as SCI1+110
def name_of(address):
    base, name = max([(b, n) for b, n in NAMES if b <= address], default=(0, None))
    return f'{name}+{address - base:03X}' if name and address - base < 0x400 else f'{address:08x}'


class BatteryProbe(Probe):
    """The boot probe on the battery's chip. analog: converter input -> reading; pins: (port letter, pin) -> level read."""
    plain = ((0x08000000, 0x40000), (0x08500000, 0x1000), (0x20000000, 0x8000))       # program flash, data flash, RAM
    devices = ((0x40000000, 0x100000), SYSTEM)
    bits = ()

    def __init__(self, image, base=BASE, below=None, analog=None, pins=None):
        answers = {FLSTS: lambda p, v: v | 1, TICK_NOW: lambda p, v: self.tick_now()}
        effects = {ADM0: self.convert, TIMER + 0x30: self.timer_set, MOVER + 0x10: self.move_asked, MOVER + 0x14: self.move_asked}
        for n in range(32): effects[MASKS + 4 * n] = lambda p, v, n=n: self.unmasked(n)
        for a in range(PORTS + 0x60, PORTS + 0x80, 4): effects[a] = lambda p, v, a=a: self.drive(a, v)
        for a in range(PORTS + 0x80, PORTS + 0x90, 4): answers[a] = lambda p, v, a=a: self.levels(a)
        super().__init__(image, base, answers, effects, START)
        if below: self.fill(BOOT, below)              # the bootloader's bytes under the program, as in a pack: its option bytes set the clock
        self.analog, self.pins, self.waiting, self.added = analog or {}, pins or {}, [], 0
        self.sent, self.asked, self.running, self.conversions = {0: bytearray(), 1: bytearray(), 2: bytearray()}, [], set(), 0
        self.unserved = set()                         # entries of the transfer controller asked for that the probe does not serve
        self.driven, self.looked, self.inputs = {}, {}, set()                         # pins set or cleared, pins read, converter inputs used
        at = image.find(READ_PIN); self.read_pin = base + at if at >= 0 else None

    # Run this when the probe's clock has gone on by so many cycles
    def after(self, cycles, run): self.added += 1; heapq.heappush(self.waiting, (self.cycles() + cycles, self.added, run))

    # The tick counter's value now: it counts down from its top to 0 and starts again (the processor's manual)
    def tick_now(self): top = self.word(TICK_NOW - 4) & 0xFFFFFF; return top - self.cycles() % (top + 1)

    # The flag and mask bytes of a source
    def flag(self, source): return self.word(FLAGS + 4 * (source % 32)) >> 8 * (source // 32) & 0xFF
    def mask(self, source): return self.word(MASKS + 4 * (source % 32)) >> 8 * (source // 32) & 0xFF

    # A source's moment has come: set its flag, and ask for the handler it shares if it is not masked
    def ask(self, source):
        a = FLAGS + 4 * (source % 32); self.put(a, self.word(a) | 1 << 8 * (source // 32)); self.asked.append(source)
        if not self.mask(source): self.pending.add(16 + source % 32)

    # The program wrote a mask: a source that was flagged while masked asks now
    def unmasked(self, n):
        for source in (n, n + 32):
            if self.flag(source) and not self.mask(source): self.pending.add(16 + n)

    # The program wrote the converter's mode: a conversion that is started is finished at once
    def convert(self, probe, value):
        if not self.word(ADM0) & 0x80: return
        channel = self.word(ADS) & 0xFF; self.conversions += 1; self.inputs.add(channel)
        self.put(ADCR, self.word(ADCR) & 0xFFFF | self.analog.get(channel, 0x800) << 16)
        self.put(ADM0, self.word(ADM0) & ~0x80); self.ask(CONVERTER)

    # A single byte written to the low end of a serial unit's data register is a byte to send: keep it and say it has gone.
    # (The program also writes the register's upper bits, as a word, to set the line's speed.)
    def write(self, u, offset, size, value, start):
        super().write(u, offset, size, value, start)
        unit = start + offset - 0x110
        if size == 1 and unit in UNITS: number, source = UNITS[unit]; self.sent[number].append(value & 0xFF); self.ask(source)

    # Bits a second on a serial unit, by the driver code's formula: the clock / 2^divider / (count + 1) / 2
    def speed(self, number):
        unit = next(unit for unit, (n, _) in UNITS.items() if n == number)
        return HZ / (1 << (self.word(unit + 0x14) >> 16 & 15)) / ((self.word(unit + 0x110) >> 9 & 0x7F) + 1) / 2

    # The program asked for transfers itself (a 1 bit for each entry of the controller's table): do the first of each
    def move_asked(self, probe, value):
        for half in (0, 4):
            asked = self.word(MOVER + 0x10 + half); self.put(MOVER + 0x10 + half, 0)
            for bit in range(32):
                if asked >> bit & 1: self.move(half * 8 + bit)

    # One transfer of a table entry: a byte from the block to the serial unit's send register. The block is 16 bytes in
    # RAM: settings, size, count left, count to start with, from, to. When the count is used up the entry is switched
    # off and the unit's "sent" source is flagged; otherwise the next transfer comes when the byte has gone
    def move(self, entry):
        if not self.word(MOVER + entry // 32 * 4) >> entry % 32 & 1: return
        table = self.word(MOVER + 8); block = table + 0x40 + 16 * self.u.mem_read(table + entry, 1)[0]
        settings, _, left, _, source, target = struct.unpack('<4H2I', self.u.mem_read(block, 16))
        unit = target - 0x110
        if unit not in UNITS or entry not in MOVED or not left: self.unserved.add(entry); return
        number = UNITS[unit][0]; self.sent[number].append(self.u.mem_read(source, 1)[0])
        self.fill(block + 4, struct.pack('<H', left - 1)); self.fill(block + 8, struct.pack('<I', source + (settings >> 2 & 1)))
        if left > 1: self.after(int(10 * HZ / self.speed(number)), lambda: self.move(entry))
        else: self.put(MOVER + entry // 32 * 4, self.word(MOVER + entry // 32 * 4) & ~(1 << entry % 32)); self.ask(MOVED[entry])

    # Bytes arrive on a serial unit, one after another, `gap` cycles apart: each is put in the unit's receive register
    # (the low end of the second half of its data register) and the unit's "received" source is flagged
    def receive(self, number, data, gap=HZ // 960):
        unit, source = next((unit, source + 1) for unit, (n, source) in UNITS.items() if n == number)
        def arrive(byte): self.put(unit + 0x110, self.word(unit + 0x110) & 0xFF00FFFF | byte << 16); self.ask(source)
        for k, byte in enumerate(data): self.after((k + 1) * gap, lambda byte=byte: arrive(byte))

    # The program wrote a "set pins" or "clear pins" register: change the level register of those ports
    def drive(self, address, value):
        low = address - PORTS < 0x70; level = PORTS + (address - PORTS) % 0x10
        self.put(level, self.word(level) | value if low else self.word(level) & ~value); self.put(address, 0)
        for bit in range(32):
            if value >> bit & 1: pin = pin_name(((level - PORTS) * 8 + bit) // 16, bit % 16); self.driven[pin] = self.driven.get(pin, 0) + 1

    # The level registers the program reads back: what `pins` gives for inputs, and what the program set for outputs
    def levels(self, address):
        value = self.word(address - 0x80)
        for (port, pin), level in self.pins.items():
            shift = 'ABCD...H'.index(port) * 16 + pin - (address - PORTS - 0x80) * 8
            if 0 <= shift < 32: value = value & ~(1 << shift) | level << shift
        return value

    # The program wrote timer unit 1's start register: plan the first moment of each channel started
    def timer_set(self, probe, value):
        for channel in range(4):
            if value >> 16 >> channel & 1 and channel not in self.running: self.running.add(channel); self.after(self.period(channel), lambda c=channel: self.timer(c))

    # Cycles between two moments of a timer channel: (count + 1) x the divider its mode register chooses
    def period(self, channel):
        mode = self.word(TIMER + 0x10 + 2 * (channel & ~1)) >> 16 * (channel & 1) & 0xFFFF
        dividers = self.word(TIMER + 0x34) >> 16; choice = mode >> 14
        divider = (1 << (dividers & 15), 1 << (dividers >> 4 & 15), (2, 4, 16, 64)[dividers >> 8 & 3], (256, 1024, 4096, 16384)[dividers >> 12 & 3])[(0, 2, 1, 3)[choice]]
        count = self.word(TIMER + (0x198, 0x198, 0x1E4, 0x1E4)[channel]) >> 16 * (channel & 1) & 0xFFFF
        return (count + 1) * divider

    # A timer channel's moment
    def timer(self, channel): self.ask(TIMER_SOURCE + channel); self.after(self.period(channel), lambda: self.timer(channel))

    # Before each block of code: do what has come due outside the program
    def block(self, u, address, size, _):
        while self.waiting and self.waiting[0][0] <= self.cycles(): heapq.heappop(self.waiting)[2]()
        if address == self.read_pin:
            pin = pin_name(u.reg_read(UC_ARM_REG_R0), u.reg_read(UC_ARM_REG_R1) & 0xFF); self.looked[pin] = self.looked.get(pin, 0) + 1
        super().block(u, address, size, _)

    # Every handler is switched on in the processor from the start; the chip's own masks choose. So: the sources not masked
    def interrupts(self): return [f'{s} {IRQS[s]}' if s < 32 else f'{s} ?' for s in range(64) if not self.mask(s)]

    # How each pin the program has set up stands now: 'analog', 'in', 'out' or 'open-drain out', with '+pull-up' where set.
    # A pin whose four settings are as after reset is left out
    def modes(self):
        out = {}
        for port in (0, 1, 2, 3, 7):
            half = lambda offset, word=self.word: word(PORTS + offset + (port // 2) * 4) >> 16 * (port % 2) & 0xFFFF
            mode, analog, open_drain, up = half(0x10), half(0x50), half(0x40), half(0x20)
            changed = 0
            for offset in (0x10, 0x50, 0x40, 0x20): changed |= half(offset) ^ half(offset, lambda a: START.get(a, 0))
            for pin in range(16):
                if not changed >> pin & 1: continue
                kind = 'analog' if analog >> pin & 1 else 'in' if mode >> pin & 1 else 'open-drain out' if open_drain >> pin & 1 else 'out'
                out[pin_name(port, pin)] = kind + ('+pull-up' if up >> pin & 1 else '')
        return out

    # The sources that have asked, by name, with how often
    def sources(self): return {IRQS[s] if s < 32 else f'{s}': self.asked.count(s) for s in sorted(set(self.asked))}


# The battery files as {version: path}, such as 2.19 or 2.18-KSS16pA, and the bootloader as "boot"
def files():
    out = {}
    for f in sorted((R / 'firmware/bms').glob('*_v*_id*.bin')):
        v = re.search(r'_v(\d+)(\d\d)_', f.name)
        if 'Boot' in f.name: out['boot'] = f; continue
        if f.name.startswith('KSFL6'): continue                                       # another wheel's battery
        name = f'{int(v[1])}.{v[2]}'; out[name if name not in out else f'{name}-{f.name.split("_")[0]}'] = f
    return out


# A probe for one battery file: a program with the bootloader's bytes below it, or the bootloader alone
def probe_of(version, **more):
    found = files()
    if version not in found: raise SystemExit(f'no battery file for {version}; there are: {", ".join(found) or "none"}')
    image = found[version].read_bytes()
    if version == 'boot': return BatteryProbe(image, BOOT, **more)
    return BatteryProbe(image, BASE, below=found['boot'].read_bytes() if 'boot' in found else None, **more)
