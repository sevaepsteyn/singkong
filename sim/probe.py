"""Boot probe: start a controller program from its reset address in an emulator and note every hardware register it uses.

Usage: .venv/bin/python -m sim.probe [version, default 2.55] [steps, default 3,000,000]
       .venv/bin/python -m sim.probe --part display [version, default 1.13] [steps]      the display program: see sim/display.py
No hardware access. The chip's hardware is not modelled: a register just keeps what was written to it, unless sim/controller.py
gives it a made-up answer or effect.
The run stops when the program waits for hardware (it keeps reading one register) or reaches for an address with nothing behind
it. The report then shows what to model next. Steps are instructions, counted block by block.
A place in the program is given as the start of its block: the last branch target before it.
Registers are served through Unicorn's memory-mapped I/O. Its memory hooks cannot be used: in Unicorn 2.1.4 a write hook that
fires inside a group of conditional instructions makes the processor skip instructions after it (sim/tests/test_probe.py shows it).

Three processor exceptions are served, as the Cortex-M3 manual describes them: the task switch request (PendSV), the supervisor
call (SVC) and the timer tick (SysTick). That is what an operating system needs to start its tasks. Simplified: a handler is never
interrupted by another, priorities and BASEPRI are ignored, and a request is noticed at the next branch, not at once.
Time is made up: every instruction takes CYCLES_PER_STEP processor cycles.
"""
import collections, os, pathlib, struct, sys, time
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_BLOCK, UC_HOOK_INTR, UC_HOOK_MEM_UNMAPPED
from unicorn.arm_const import *

R = pathlib.Path(__file__).resolve().parent.parent
# Whether the tests run every version of a program: only if the KS_VERSIONS setting is "all", which the --full option of
# the checking script gives. Without it they run the newest only, as starting 20 controllers costs 20 times as much
EVERY = os.environ.get('KS_VERSIONS') == 'all'


# The files a test runs, out of a list with the newest last
def chosen(files): return list(files) if EVERY else list(files)[-1:]
FLASH, RAM, DEVICES, SYSTEM, CHIP_ID = (0x8000000, 0x80000), (0x20000000, 0x20000), (0x40000000, 0x30000), (0xE000E000, 0x1000), (0x1FFFF000, 0x1000)
RAM_BITS, DEVICE_BITS = (0x22000000, RAM[1] * 32), (0x42000000, DEVICES[1] * 32)   # bit-band: one word for each bit
CYCLES_PER_STEP = 2                                   # a guess at the average; the real time of an instruction is 1 to 12 cycles
ICSR, VTOR, TICK_CONTROL, TICK_RELOAD = 0xE000ED04, 0xE000ED08, 0xE000E010, 0xE000E014
PENDSV, SVC, TICK = 14, 11, 15                        # exception numbers
SWI, RETURN = 2, 8                                    # Unicorn's numbers for "supervisor call" and "return from a handler"
SAVED = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R12, UC_ARM_REG_LR)   # then come PC and flags
PATIENCE = 10_000                                     # this many identical reads of a register from one place count as waiting

# Where each part of an STM32F103 sits, from its reference manual (RM0008, memory map) and the Cortex-M3 manual
NAMES = sorted({
    0x40000000: 'TIM2', 0x40000400: 'TIM3', 0x40000800: 'TIM4', 0x40000C00: 'TIM5', 0x40001000: 'TIM6', 0x40001400: 'TIM7',
    0x40001800: 'TIM12', 0x40001C00: 'TIM13', 0x40002000: 'TIM14', 0x40002800: 'RTC', 0x40002C00: 'WWDG', 0x40003000: 'IWDG',
    0x40003800: 'SPI2', 0x40003C00: 'SPI3', 0x40004400: 'USART2', 0x40004800: 'USART3', 0x40004C00: 'UART4', 0x40005000: 'UART5',
    0x40005400: 'I2C1', 0x40005800: 'I2C2', 0x40005C00: 'USB', 0x40006000: 'USBRAM', 0x40006400: 'CAN1', 0x40006800: 'CAN2',
    0x40006C00: 'BKP', 0x40007000: 'PWR', 0x40007400: 'DAC', 0x40010000: 'AFIO', 0x40010400: 'EXTI', 0x40010800: 'GPIOA',
    0x40010C00: 'GPIOB', 0x40011000: 'GPIOC', 0x40011400: 'GPIOD', 0x40011800: 'GPIOE', 0x40011C00: 'GPIOF', 0x40012000: 'GPIOG',
    0x40012400: 'ADC1', 0x40012800: 'ADC2', 0x40012C00: 'TIM1', 0x40013000: 'SPI1', 0x40013400: 'TIM8', 0x40013800: 'USART1',
    0x40013C00: 'ADC3', 0x40020000: 'DMA1', 0x40020400: 'DMA2', 0x40021000: 'RCC', 0x40022000: 'FLASH', 0x40023000: 'CRC',
    0xE000E000: 'SCS', 0xE000E010: 'SysTick', 0xE000E100: 'NVIC', 0xE000ED00: 'SCB', 0xE000EDF0: 'DEBUG', 0x1FFFF000: 'CHIPID',
}.items())

# The chip's interrupts in the order of their numbers, from the same manual (table of vectors, high-density devices)
IRQS = ('WWDG PVD TAMPER RTC FLASH RCC EXTI0 EXTI1 EXTI2 EXTI3 EXTI4 DMA1_Ch1 DMA1_Ch2 DMA1_Ch3 DMA1_Ch4 DMA1_Ch5 DMA1_Ch6 DMA1_Ch7 ADC1_2 '
        'USB_HP_CAN_TX USB_LP_CAN_RX0 CAN_RX1 CAN_SCE EXTI9_5 TIM1_BRK TIM1_UP TIM1_TRG_COM TIM1_CC TIM2 TIM3 TIM4 I2C1_EV I2C1_ER I2C2_EV '
        'I2C2_ER SPI1 SPI2 USART1 USART2 USART3 EXTI15_10 RTCAlarm USBWakeUp TIM8_BRK TIM8_UP TIM8_TRG_COM TIM8_CC ADC3 FSMC SDIO TIM5 SPI3 '
        'UART4 UART5 TIM6 TIM7 DMA2_Ch1 DMA2_Ch2 DMA2_Ch3 DMA2_Ch4_5').split()
ENABLE, DISABLE = 0xE000E100, 0xE000E180              # NVIC: a 1 bit switches that interrupt on, or off

Access = collections.namedtuple('Access', 'reads writes first_pc values')
Result = collections.namedtuple('Result', 'why pc register steps')


# The manual's name for an address: the part and the distance into it, such as USART1+04
def name_of(address):
    base, name = max([(b, n) for b, n in NAMES if b <= address], default=(0, None))
    return f'{name}+{address - base:02X}' if name and address - base < 0x1000 else f'{address:08x}'


class Probe:
    """A program in an emulator, with a log of the registers it uses.

    answers: register address -> function(probe, value) giving the value the program reads.
    effects: register address -> function(probe, value written), for a write that should do something.
    start: register address -> value after reset. A register not listed starts as 0.
    A subclass for another chip changes where things are: `plain` is kept memory (flash first; all of it starts as FF but the
    last, the RAM), `devices` are the ranges of registers, `bits` the bit-band ranges with the range each stands for."""
    plain = (FLASH, RAM)
    devices = (DEVICES, SYSTEM, CHIP_ID)
    bits = ((RAM_BITS, RAM), (DEVICE_BITS, DEVICES))

    def __init__(self, image, base, answers=None, effects=None, start=None):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        for first, size in self.plain: u.mem_map(first, size)
        for first, size in (*self.devices, *(alias for alias, _ in self.bits)): u.mmio_map(first, size, self.read, first, self.write, first)
        for first, size in self.plain[:-1]: u.mem_write(first, b'\xff' * size)
        u.mem_write(base, image)
        self.answers, self.effects, self.used, self.log, self.steps, self.limit = answers or {}, effects or {}, set(), {}, 0, 0
        self.sizes, self.same, self.stop, self.at, self.registers = {}, collections.Counter(), None, 0, dict(start or {})
        self.pending, self.active, self.next_tick, self.enabled = set(), 0, None, set()
        self.put(VTOR, base)                          # the table of handlers: the program's own, until it says otherwise
        self.decoder = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
        u.hook_add(UC_HOOK_MEM_UNMAPPED, self.nothing); u.hook_add(UC_HOOK_INTR, self.exception); u.hook_add(UC_HOOK_BLOCK, self.block)
        stack, reset = struct.unpack('<2I', image[:8])
        u.reg_write(UC_ARM_REG_SP, stack); self.pc = reset & ~1

    # True for flash and RAM, which Unicorn keeps; everything else is a register, kept here
    def memory(self, a): return any(first <= a < first + size for first, size in self.plain)

    # A word of memory, or the value a register holds
    def word(self, a): return struct.unpack('<I', self.u.mem_read(a, 4))[0] if self.memory(a) else self.registers.get(a, 0)

    def put(self, a, v):
        if self.memory(a): self.u.mem_write(a, struct.pack('<I', v & 0xFFFFFFFF))
        else: self.registers[a] = v & 0xFFFFFFFF

    # Change memory from outside the program, as an effect may do
    def fill(self, address, data): self.u.mem_write(address, bytes(data))

    # Add one use of a register to the log
    def note(self, register, read, value=None):
        a = self.log.get(register) or Access(0, 0, self.at, [])
        if value is not None and value not in a.values and len(a.values) < 8: a.values.append(value)
        self.log[register] = a._replace(reads=a.reads + read, writes=a.writes + (not read))

    # A bit-band address stands for one bit of a word elsewhere: returns that word's address and the bit, or None
    def bit_of(self, address):
        for (alias, size), (start, _) in self.bits:
            if alias <= address < alias + size: return start + ((address - alias) // 32 & ~3), (address - alias) // 4 % 32

    # The program reads 1, 2 or 4 bytes of a register: give a made-up answer if we have one, log it, and notice waiting
    def read(self, u, offset, size, start):
        address = start + offset; bit = self.bit_of(address); register = bit[0] if bit else address & ~3
        if register == ICSR: self.put(ICSR, self.active | (PENDSV in self.pending) << 28 | (TICK in self.pending) << 26)
        if register in self.answers: self.put(register, self.answers[register](self, self.word(register))); self.used.add(register)
        value = self.word(register)
        if not self.memory(register):
            self.note(register, True); seen = (self.at, register, value)
            self.same[seen] += 1                      # counted until the program writes a register or a handler starts
            if self.same[seen] >= PATIENCE: self.halt('waiting', register, self.at)
        return value >> bit[1] & 1 if bit else value >> 8 * (address & 3) & (1 << 8 * size) - 1

    # The program writes 1, 2 or 4 bytes of a register, or one bit through a bit-band address: keep it, log it, do its effect
    def write(self, u, offset, size, value, start):
        address = start + offset; bit = self.bit_of(address); register = bit[0] if bit else address & ~3
        shift, mask = (bit[1], 1) if bit else (8 * (address & 3), (1 << 8 * size) - 1)
        value = (value & mask) << shift               # the bits written, in their place in the register
        self.put(register, self.word(register) & ~(mask << shift) | value)
        if self.memory(register): return
        self.note(register, False, value); self.same.clear()
        if register in self.effects: self.effects[register](self, value); self.used.add(register)
        for first, change in ((ENABLE, self.enabled.update), (DISABLE, self.enabled.difference_update)):
            if first <= register < first + 32: change((register - first) * 8 + b for b in range(32) if value >> b & 1)
        if register == ICSR:                          # requests for PendSV and the tick: bits 28 and 26 set them, 27 and 25 clear them
            for number, on, off in ((PENDSV, 28, 27), (TICK, 26, 25)):
                if value >> on & 1: self.pending.add(number)
                if value >> off & 1: self.pending.discard(number)
        if register == TICK_CONTROL: self.next_tick = self.cycles() + self.word(TICK_RELOAD) + 1 if value & 1 else None

    # The program reaches for an address with nothing behind it
    def nothing(self, u, access, address, size, value, _): self.halt('fault', address); return False

    # Unicorn reports a supervisor call, a return from a handler, or something this probe does not serve
    def exception(self, u, number, _): self.halt({SWI: 'call', RETURN: 'return'}.get(number, 'exception'), number)

    # Processor cycles since the start
    def cycles(self): return self.steps * CYCLES_PER_STEP

    # Start a handler: save eight registers on the stack in use, switch to the main stack, jump to the handler from the table
    def enter(self, number):
        u = self.u; self.pending.discard(number); self.same.clear()
        control, sp, flags = u.reg_read(UC_ARM_REG_CONTROL), u.reg_read(UC_ARM_REG_SP), u.reg_read(UC_ARM_REG_XPSR) | 1 << 24
        if sp & 4: sp -= 4; flags |= 1 << 9           # keep the stack on a multiple of 8, and say so in the saved flags
        sp -= 32; u.mem_write(sp, struct.pack('<8I', *(u.reg_read(r) for r in SAVED), self.pc, flags))
        u.reg_write(UC_ARM_REG_SP, sp); u.reg_write(UC_ARM_REG_CONTROL, control & ~2)
        u.reg_write(UC_ARM_REG_IPSR, number); u.reg_write(UC_ARM_REG_LR, 0xFFFFFFFD if control & 2 else 0xFFFFFFF9)
        self.active, self.pc = number, self.word(self.word(VTOR) + 4 * number) & ~1

    # Return from a handler: the value it jumps to names the stack, and the eight registers come back from there
    def leave(self, code):
        u = self.u; self.active = 0; u.reg_write(UC_ARM_REG_IPSR, 0)
        u.reg_write(UC_ARM_REG_CONTROL, u.reg_read(UC_ARM_REG_CONTROL) & ~2 | (2 if code & 4 else 0))
        sp = u.reg_read(UC_ARM_REG_SP); *values, pc, flags = struct.unpack('<8I', u.mem_read(sp, 32))
        for r, v in zip(SAVED, values): u.reg_write(r, v)
        u.reg_write(UC_ARM_REG_XPSR, flags & ~0x1FF); u.reg_write(UC_ARM_REG_SP, sp + 32 + (4 if flags >> 9 & 1 else 0))
        self.pc = pc & ~1

    # Count the instructions of each block of code as it starts, and stop at the limit
    def block(self, u, address, size, _):
        self.at = address
        if address not in self.sizes: self.sizes[address] = sum(1 for _ in self.decoder.disasm_lite(bytes(u.mem_read(address, size)), address))
        if self.next_tick is not None and self.cycles() >= self.next_tick:
            self.next_tick += self.word(TICK_RELOAD) + 1
            if self.word(TICK_CONTROL) & 2: self.pending.add(TICK)
        if self.steps >= self.limit: self.halt('limit', None)
        elif self.pending and not self.active and not u.reg_read(UC_ARM_REG_PRIMASK) & 1: self.halt('take', None)
        else: self.steps += self.sizes[address]       # a block that is stopped here has not run yet, so it is not counted

    # Stop the run and remember why and where. The first reason wins
    def halt(self, why, register, where=None):
        if not self.stop: self.stop = (why, self.u.reg_read(UC_ARM_REG_PC) if where is None else where, register); self.u.emu_stop()

    def run(self, steps):
        """Run on for about this many instructions. Returns why it stopped, where, and the register or address involved."""
        self.limit = self.steps + steps; self.same.clear()
        while True:
            self.stop = None
            try: self.u.emu_start(self.pc | 1, 0)
            except UcError as e:
                if not self.stop: self.stop = ('fault', self.u.reg_read(UC_ARM_REG_PC), str(e))
            why, pc, register = self.stop or ('ended', self.u.reg_read(UC_ARM_REG_PC), None)
            self.pc = self.u.reg_read(UC_ARM_REG_PC) & ~1
            if why == 'take': self.enter(min(self.pending, key=lambda n: (n == PENDSV, n)))      # the task switch comes last
            elif why == 'call': self.enter(SVC)
            elif why == 'return': self.leave(pc)
            else: return Result(why, pc, register, self.steps)

    # The interrupts the program has switched on, as number and name
    def interrupts(self): return [f'{n} {IRQS[n] if n < len(IRQS) else "?"}' for n in sorted(self.enabled)]

    def report(self, name_of=name_of):
        """The log as text: one line for each register, in address order. name_of: the chip's names, if not the controller's."""
        lines = [f'{"register":14}{"address":10}{"reads":>8}{"writes":>8}  {"first at":10}{"now":10}values written']
        for register, a in sorted(self.log.items()):
            values = ' '.join(f'{v:x}' for v in a.values) + (' ...' if len(a.values) == 8 else '')
            lines.append(f'{name_of(register):14}{register:08x}  {a.reads:8}{a.writes:8}  {a.first_pc:08x}  {self.word(register):<10x}{values}')
        return '\n'.join(lines)


# The decrypted controller file of one version, such as 2.55
def controller_image(version):
    files = sorted((R / 'firmware/controller').glob(f'*_v{version.replace(".", "")}-decrypted.bin'))
    if len(files) != 1: raise SystemExit(f'expected one decrypted controller file for {version}, found {len(files)}')
    return files[0].read_bytes()


# Print what a run found
def show(p, r, seconds, name_of=name_of):
    print(p.report(name_of))
    where = r.register if not isinstance(r.register, int) else name_of(r.register) if r.register >= 0x1000 else r.register
    print(f'\nstopped: {r.why} at {r.pc:08x}' + (f' ({where})' if r.register is not None else '')
          + f' after {r.steps:,} instructions, {r.steps / max(seconds, 1e-9) / 1e6:.1f} million a second')
    print(f'interrupts switched on: {", ".join(p.interrupts()) or "none"}')
    print(f'made-up answers used: {", ".join(sorted(name_of(a) for a in p.used)) or "none"}')


if __name__ == '__main__':
    args = sys.argv[1:]; part = 'controller'
    if '--part' in args: i = args.index('--part'); part = args[i + 1]; del args[i:i + 2]
    if part == 'display':
        from sim.display import DisplayProbe, display_image, HZ
        version, steps = (args + ['1.13'])[0], int((args[1:] + [72_000_000])[0])
        p = DisplayProbe(display_image(version)); t = time.time(); r = p.run(steps); show(p, r, time.time() - t)
        print(f'{p.cycles() / HZ:.2f} s of the display\'s time; messages given: {p.messages}, replies taken: {len(p.replies)}, '
              f'strip rounds: {", ".join(f"channel {n}, {p.rounds[n]} of {len(v)} values" for n, v in sorted(p.pulses.items())) or "none"}; '
              f'interrupts dropped because they were not switched on: {p.dropped}')
    elif part == 'controller':
        version, steps = (args + ['2.55'])[0], int((args[1:] + [3_000_000])[0])
        from sim.controller import ANSWERS, BASE, EFFECTS, START
        p = Probe(controller_image(version), BASE, ANSWERS, EFFECTS, START); t = time.time(); r = p.run(steps); show(p, r, time.time() - t)
    elif part == 'battery':
        from sim.battery import probe_of, name_of as battery_name, HZ as BATTERY_HZ
        version, steps = (args + ['2.19'])[0], int((args[1:] + [48_000_000])[0])
        p = probe_of(version); t = time.time(); r = p.run(steps); show(p, r, time.time() - t, battery_name)
        print(f'{p.cycles() / BATTERY_HZ:.2f} s of the battery\'s time; sources that asked: {p.sources()}; conversions: {p.conversions} on inputs {sorted(p.inputs)}; '
              f'bytes sent on the serial units: {", ".join(f"{n}: {len(b)}" for n, b in p.sent.items())}')
        print(f'pins now: {p.modes()}\npins set or cleared: {p.driven}\npins read one at a time: {p.looked}')
    else: raise SystemExit(f'no part called {part}: controller, display or battery')
