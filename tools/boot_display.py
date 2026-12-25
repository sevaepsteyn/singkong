"""Switch on the real display program (1.13) in an emulator and take pictures of its screen and light strips. No hardware access.

Usage: .venv/bin/python tools/boot_display.py [output folder]        default: rebuild/display/1.13/boot
Starts at the reset address with empty memory, as at power-on, and runs all of KingSong's own code: start-up, task switching, drawing.
The pictures are not read from memory. They are decoded from the signals on the pins, as the LED driver chips would do it.
Writes boot.png (moments side by side), boot-animation.png (moving) and font.png. Exits with 1 if the pins show anything other than the
program's own copy of the screen, or if the supply pin does not go on once and off once.

What is made up here: the messages from the controller, their rate, an endlessly fast processor (interrupts only arrive when the
program is idle), a silent microphone, and the look of the LEDs.
The screen is drawn white; its real colour is not known. The strips are read as green, red, blue: the usual order for such LEDs.
"""
import heapq, pathlib, struct, sys, zlib
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import *
from display_model import IMAGE, make_frame, picture, status, RAW, SCREEN
from images import R

BASE, FONT, GLYPHS = 0x8004000, 0x800ABE6, 23
RETURN = 0x803F00C                                    # an empty spot, used as the return address of interrupt handlers
RESET_PIN, SET_PIN = 0x80056C4, 0x80056C8             # KingSong's functions that switch pins: r0 = port, r1 = pins
UNMASK, FIRST_TASK, IDLE = 0x8004258, 0x8004278, 0x8006258     # interrupts back on; waiting for the first task; idle task
PORT_A, PORT_B, ICSR = 0x40010800, 0x40010C00, 0xE000ED04
# The four LED driver chips: (select pin, clock pin, data pin): (first row, first column) of the quarter of the screen it drives
CHIPS = {((PORT_A, 15), (PORT_B, 3), (PORT_B, 4)): (0, 0), ((PORT_B, 5), (PORT_B, 6), (PORT_B, 7)): (0, 8),
         ((PORT_B, 2), (PORT_B, 10), (PORT_B, 11)): (8, 0), ((PORT_A, 4), (PORT_A, 5), (PORT_A, 6)): (8, 8)}


# One LED driver chip: 16 bytes of memory, filled over three wires, lowest bit first
class Chip:
    def __init__(self): self.memory, self.on, self.brightness, self.selected, self.bits = bytearray(16), False, 0, False, []

    # Select goes low: a transfer starts. It goes high: the transfer is complete and takes effect
    def select(self, low):
        if self.selected and not low and len(self.bits) >= 8:
            data = [sum(b << k for k, b in enumerate(self.bits[i:i + 8])) for i in range(0, len(self.bits) - 7, 8)]
            if data[0] >> 6 == 3:                     # address, then data
                for k, v in enumerate(data[1:]): self.memory[(data[0] + k) & 15] = v
            elif data[0] >> 6 == 2: self.on, self.brightness = bool(data[0] & 8), data[0] & 7
        if low and not self.selected: self.bits = []
        self.selected = low

    # The 8 rows of 8 dots. The board uses only 4 dots of each byte, so two bytes make one row
    def rows(self): return [(self.memory[2 * r] & 15 | (self.memory[2 * r + 1] & 15) << 4) if self.on else 0 for r in range(8)]


class Board:
    """The display's processor and what is connected to it."""
    def __init__(self):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x40000); u.mem_write(0x8000000, b'\xff' * 0x40000); u.mem_write(BASE, IMAGE.read_bytes())
        for a, n in ((0x20000000, 0x10000), (0x40000000, 0x30000), (0x42000000, 0x600000), (0xE000E000, 0x1000), (0x1FFFF000, 0x1000)): u.mem_map(a, n)
        self.pins, self.chips, self.changes = {}, {c: Chip() for c in CHIPS}, 0
        self.pulses = [bytes(5760), bytes(1920)]; self.in_handler, self.why, self.threads = False, None, False
        self.time = 0
        for a in (RESET_PIN, SET_PIN): u.hook_add(UC_HOOK_CODE, self.pin, begin=a, end=a)
        u.hook_add(UC_HOOK_CODE, self.clocks, begin=0x80064E8, end=0x800658A)
        u.hook_add(UC_HOOK_CODE, self.converter, begin=0x800491E, end=0x800492E)
        for a in (UNMASK, FIRST_TASK, IDLE): u.hook_add(UC_HOOK_CODE, self.pause, begin=a, end=a)
        stack, reset = struct.unpack('<2I', u.mem_read(BASE, 8))
        self.main_stack = stack; u.reg_write(UC_ARM_REG_SP, stack); self.pc = reset & ~1

    def word(self, a): return struct.unpack('<I', self.u.mem_read(a, 4))[0]
    def put(self, a, v): self.u.mem_write(a, struct.pack('<I', v))

    # A pin changes: pass it on to the LED chips. Data counts at the moment the clock goes high
    def pin(self, u, a, *_):
        port, mask, high = u.reg_read(UC_ARM_REG_R0), u.reg_read(UC_ARM_REG_R1), a == SET_PIN
        for bit in range(16):
            if not mask >> bit & 1: continue
            pin, before = (port, bit), self.pins.get((port, bit), False); self.pins[pin] = high; self.changes += 1
            for (select, clock, data), chip in self.chips.items():
                if pin == select: chip.select(not high)
                elif pin == clock and high and not before and chip.selected: chip.bits.append(int(self.pins.get(data, False)))

    # The clock hardware: always ready, and running from whichever clock was selected
    def clocks(self, u, *_):
        control, config = struct.unpack('<2I', u.mem_read(0x40021000, 8))
        u.mem_write(0x40021000, struct.pack('<2I', control | 0x02000002, config & ~0xC | (config & 3) << 2))

    # The microphone's converter says its calibration is finished
    def converter(self, u, *_): self.put(0x40012408, self.word(0x40012408) & ~0xC)

    # Stop the emulator where something has to happen from outside
    def pause(self, u, a, *_):
        if a == UNMASK and (self.in_handler or u.reg_read(UC_ARM_REG_R0) & 1 or not self.word(ICSR) >> 28 & 1): return
        self.why = a; u.emu_stop()

    # Run normal code until the program is idle. On the way, do every task switch it asks for
    def settle(self):
        while True:
            self.why = None; self.u.emu_start(self.pc | 1, 0, timeout=20_000_000); self.pc = self.u.reg_read(UC_ARM_REG_PC)
            if self.why == IDLE: return
            if self.why is None: raise SystemExit(f'the program hangs at {self.pc:08x}, {self.time / 1e6:.3f} s after power-on')
            self.interrupt(None)

    # What the processor does for an interrupt: save registers on the stack, run the handler, switch tasks if asked, restore.
    # Handlers run as normal code with their own stack, because that is easier to control in Unicorn
    def interrupt(self, number):
        u = self.u; saved = (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R12, UC_ARM_REG_LR)
        sp = u.reg_read(UC_ARM_REG_SP) - 32
        u.mem_write(sp, struct.pack('<8I', *(u.reg_read(r) for r in saved), self.pc, u.reg_read(UC_ARM_REG_XPSR)))
        if self.threads: u.reg_write(UC_ARM_REG_PSP, sp)
        else: self.main_stack = sp
        self.in_handler = True
        if number is not None: self.handler(16 + number)
        if self.word(ICSR) >> 28 & 1:                  # task switch
            self.put(ICSR, 0); self.handler(14); self.threads = True
        self.in_handler = False
        sp = u.reg_read(UC_ARM_REG_PSP) if self.threads else self.main_stack
        *values, self.pc, flags = struct.unpack('<8I', u.mem_read(sp, 32)); self.pc &= ~1
        for r, v in zip(saved, values): u.reg_write(r, v)
        u.reg_write(UC_ARM_REG_APSR_NZCVQ, flags & 0xF8000000); u.reg_write(UC_ARM_REG_SP, sp + 32)

    # Run one interrupt handler from the vector table
    def handler(self, vector):
        u = self.u; u.reg_write(UC_ARM_REG_SP, self.main_stack); u.reg_write(UC_ARM_REG_LR, RETURN | 1)
        u.emu_start(self.word(BASE + 4 * vector), RETURN, timeout=5_000_000)
        if u.reg_read(UC_ARM_REG_PC) != RETURN: raise SystemExit(f'handler {vector} does not return')

    # A data transfer is complete: set its flag, run the handler, clear the flag as the hardware would
    def transfer(self, channel, number):
        flag = 2 << 4 * (channel - 1); self.put(0x40020000, flag); self.interrupt(number); self.put(0x40020000, 0)

    def run(self, seconds, script):
        """Let time pass. script(time) gives the controller's message, or None. Yields the time after every pass of 10 ms."""
        self.settle()
        queue = [(10_000, 0, 'tick'), (10_000, 1, 'timer'), (2_950, 2, 'strips'), (20_000, 3, 'message')]
        while queue[0][0] < seconds * 1e6:
            self.time, order, what = heapq.heappop(queue)
            if what == 'tick': self.interrupt(-1); step = 10_000
            elif what == 'timer':                       # only once the program has switched it on; its clock is 64 MHz
                step = 10_000
                if self.word(0x40001000) & 1:
                    self.put(0x40001010, 1); self.interrupt(54)
                    step = ((self.word(0x40001028) & 0xFFFF) + 1) * ((self.word(0x4000102C) & 0xFFFF) + 1) / 64
            elif what == 'strips':
                step = 2_950                            # the time 80 LEDs x 24 bits take
                if self.word(0x2000012C) & 0xFF:
                    self.pulses[0] = bytes(self.u.mem_read(0x200027C8 + 600, 5760)); self.transfer(2, 12); self.settle()
                if self.word(0x2000010C) >> 8 & 0xFF:
                    self.pulses[1] = bytes(self.u.mem_read(0x20001ABE + 200, 1920)); self.transfer(6, 16)
            else:
                m = script(self.time / 1e6); step = 20_000
                if m: self.u.mem_write(RAW, make_frame(m).ljust(24, b'\0')); self.transfer(4, 14)
            self.settle(); heapq.heappush(queue, (self.time + step, order, what))
            if what == 'tick': yield self.time / 1e6

    # The strips get a pulse for every bit: long is 1, short is 0. Three strips are sent together, the fourth on its own.
    # Returns 80 x 3 bytes for each strip
    def strips(self):
        def colours(p): return bytes(sum((p[i + k] > 40) << 7 - k for k in range(8)) for i in range(0, len(p), 8))
        three, one = self.pulses
        return [colours(one)] + [colours(three[k::3]) for k in range(3)]

    # The 16 rows of the screen as the LEDs show them
    def screen(self):
        rows = [0] * 16
        for wires, (top, left) in CHIPS.items():
            for r, v in enumerate(self.chips[wires].rows()): rows[top + r] |= v << left
        return rows

    # Pin that likely switches the supply of the screen and the strips
    def power(self): return bool(self.word(0x42218184) & 1)


# ---- pictures ---------------------------------------------------------------------------------------------------------

# A PNG file; with more than one frame it moves
def png(path, frames, width, height, milliseconds=50):
    def chunk(kind, data): return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    packed = [zlib.compress(b''.join(b'\0' + bytes(f[y * width * 3:(y + 1) * width * 3]) for y in range(height)), 9) for f in frames]
    out, n = [b'\x89PNG\r\n\x1a\n', chunk(b'IHDR', struct.pack('>2I5B', width, height, 8, 2, 0, 0, 0))], 0
    if len(frames) > 1: out.append(chunk(b'acTL', struct.pack('>2I', len(frames), 0)))
    for k, p in enumerate(packed):
        if len(frames) > 1: out.append(chunk(b'fcTL', struct.pack('>5I2H2B', n, width, height, 0, 0, milliseconds, 1000, 0, 0))); n += 1
        if k == 0: out.append(chunk(b'IDAT', p))
        else: out.append(chunk(b'fdAT', struct.pack('>I', n) + p)); n += 1
    path.write_bytes(b''.join(out) + chunk(b'IEND', b''))


class Canvas:
    """A picture to draw on."""
    def __init__(self, width, height): self.w, self.h, self.data = width, height, bytearray(bytes((18, 18, 20)) * (width * height))

    # A filled circle
    def dot(self, cx, cy, radius, colour):
        for y in range(max(0, int(cy - radius)), min(self.h, int(cy + radius) + 1)):
            for x in range(max(0, int(cx - radius)), min(self.w, int(cx + radius) + 1)):
                if (x - cx) ** 2 + (y - cy) ** 2 <= radius ** 2: self.data[(y * self.w + x) * 3:(y * self.w + x) * 3 + 3] = bytes(colour)

    # Rows of LEDs, lit or dark
    def dots(self, left, top, rows, columns=16, size=12):
        for r, v in enumerate(rows):
            for c in range(columns): self.dot(left + (c + .5) * size, top + (r + .5) * size, size * .4, (255, 255, 255) if v >> c & 1 else (42, 42, 46))

    # Text in KingSong's own font, for the time under each picture. Only digits
    def number(self, left, top, text, font, size=2):
        for ch in text:
            glyph = font[int(ch)] if ch.isdigit() else [0, 0, 0, 0, 0, 1, 1]
            for r, v in enumerate(glyph):
                for c in range(5):
                    if v >> c & 1: self.dot(left + (c + .5) * size, top + (r + .5) * size, size * .6, (150, 150, 155))
            left += (6 if ch.isdigit() else 3) * size


PANEL_W, PANEL_H = 216, 292

# The screen, the four strips under it (80 LEDs each, sent as green, red, blue), and the time
def panel(canvas, left, top, shot, font):
    time, rows, strips = shot
    canvas.dots(left + 12, top + 12, rows)
    for s, strip in enumerate(strips):
        for k in range(80):
            g, r, b = strip[3 * k:3 * k + 3]
            canvas.dot(left + 12 + 192 * (k + .5) / 80, top + 220 + 12 * s, 1.6, [min(255, 30 + v) for v in (r, g, b)])
    canvas.number(left + 12, top + 270, f'{time:.2f}', font)


# ---- the story --------------------------------------------------------------------------------------------------------

# What the controller tells the display after power-on. Made up, from the messages in docs/display/reference.md
def controller(t):
    o = dict(battery=(86, 84), options=0)
    if t < .3: return None                             # the controller is still starting itself
    if t < .5: return status(screen=0, **o)            # its first state: the power button is not released yet
    if t < .52: return status(screen=1, **o)           # start-up: one message, as controller 2.55 leaves this state at once
    o['screen'] = 3                                    # ready
    if t < 5: return status(**o)                       # standing still
    if t < 9: return status(speed=min(25, int((t - 5) * 12)), **o)
    if t < 10.5: return status(speed=45, icons=0x10, **o)     # at the third alarm speed
    return status(**(o | dict(screen=9)))                       # switching off


def main():
    out = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else R / 'rebuild/display/1.13/boot'; out.mkdir(parents=True, exist_ok=True)
    board, shots, differ, power = Board(), [], 0, [(0, False)]
    for t in board.run(16, controller):
        on = board.power(); shots.append((t, board.screen() if on else [0] * 16, board.strips() if on else [bytes(240)] * 4))
        differ += board.screen() != list(struct.unpack('<16H', board.u.mem_read(SCREEN, 32)))
        if on != power[-1][1]: power.append((t, on))
    font = [board.u.mem_read(FONT + 8 * g, 8) for g in range(GLYPHS)]
    first = next((t for t, rows, _ in shots if any(rows)), None)
    print(f'first light on the screen {first:.2f} s after power-on; supply pin: ' + ', '.join(f'{"on" if p else "off"} at {t:.2f} s' for t, p in power[1:]))
    print(f'{board.changes} pin changes decoded; pictures that differ from the program\'s own copy of the screen: {differ} of {len(shots)}\n')

    moments = [min(shots, key=lambda s: abs(s[0] - t)) for t in (1, 1.5, 2.3, 4, 5.5, 8, 10, 11.8)]
    for i in range(0, 8, 4):
        print('   '.join(f'{m[0]:.2f} s'.ljust(16) for m in moments[i:i + 4]))
        for row in zip(*(picture(m[1]) for m in moments[i:i + 4])): print('   '.join(row))
        print()
    c = Canvas(PANEL_W * 4, PANEL_H * 2)
    for k, m in enumerate(moments): panel(c, k % 4 * PANEL_W, k // 4 * PANEL_H, m, font)
    png(out / 'boot.png', [c.data], c.w, c.h)
    frames = []
    for shot in shots[::6]:
        c = Canvas(PANEL_W, PANEL_H); panel(c, 0, 0, shot, font); frames.append(c.data)
    png(out / 'boot-animation.png', frames, PANEL_W, PANEL_H, 60)
    c = Canvas(12 * 72, 2 * 116)
    for g, glyph in enumerate(font): c.dots(g % 12 * 72 + 6, g // 12 * 116 + 10, glyph, 6, 10)
    png(out / 'font.png', [c.data], c.w, c.h)
    print(f'pictures written to {out}')
    return 1 if differ or first is None or [p for _, p in power] != [False, True, False] else 0


if __name__ == '__main__':
    sys.exit(main())
