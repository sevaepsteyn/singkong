"""Send messages to the real display program (1.13) in an emulator and show what it draws. No hardware access.

Usage: .venv/bin/python tools/display_model.py
Prints several screens, then checks a readable Python version of the message check against KingSong's code.
Exits with 1 if anything differs.
"""
import pathlib, random, struct, sys
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC

ROOT = pathlib.Path(__file__).resolve().parent.parent
IMAGE = ROOT / 'firmware/display/KS-S16DIS_v113_id41.bin'
RAM = ROOT / 'analysis/display/1.13/ram.bin'          # starting memory, made by tools/ghidra/run.sh

RECEIVE, MAIN_PASS = 0x800518C, 0x8004BD4             # interrupt handler; one pass of the main loop
RAW, MESSAGE, READY = 0x20001AA9, 0x20001A94, 0x2000009C
COUNT = 0x2000006A                                    # goes up by one for each message with a correct sum
SCREEN = 0x20001A54                                   # 16 rows of 16 dots


# ---- readable version -------------------------------------------------------------------------------------------------

# Build a message the way the controller does: start mark, 15 data bytes, sum
def make_frame(data):
    data = bytes(data).ljust(15, b'\0')
    return b'\xa5\x55' + data + struct.pack('<H', sum(data))


def find_message(raw):
    """Look for A5 55 at any bit position, then return the 15 data bytes if their sum is right."""
    bits = int.from_bytes(raw, 'big')
    size = len(raw) * 8
    for shift in range(17):                           # 17 start positions in the first 4 bytes
        if bits >> (size - 16 - shift) & 0xFFFF == 0xA555:
            start = shift + 16
            body = (bits >> (size - start - 17 * 8) & (1 << 17 * 8) - 1).to_bytes(17, 'big')
            data, total = body[:15], struct.unpack('<H', body[15:])[0]
            return data if sum(data) == total else None
    return None


# ---- KingSong's code --------------------------------------------------------------------------------------------------

# KingSong's display 1.13 program in an emulator
class Display:
    def __init__(self):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x40000); u.mem_write(0x8004000, IMAGE.read_bytes())
        u.mem_map(0x20000000, 0x20000); u.mem_write(0x20000000, RAM.read_bytes()[:0x20000])
        for a, n in ((0x40000000, 0x30000), (0x42000000, 0x600000), (0xE000E000, 0x1000)):
            u.mem_map(a, n)                           # hardware registers: plain memory here

    # Run the function at this address until it returns. The return address 0x803F000 is an empty spot used as a stop sign.
    def call(self, address):
        self.u.reg_write(UC_ARM_REG_SP, 0x2001FF00); self.u.reg_write(UC_ARM_REG_LR, 0x803F001)
        self.u.emu_start(address | 1, 0x803F000, count=5_000_000)
        assert self.u.reg_read(UC_ARM_REG_PC) == 0x803F000, 'did not return'

    # Hand over raw bytes as if they had just arrived. Returns 1 if the program marks a message as ready.
    def receive(self, raw):
        self.u.mem_write(0x40020000, struct.pack('<I', 0x2000))       # "transfer finished"
        self.u.mem_write(READY, b'\0'); self.u.mem_write(RAW, raw.ljust(24, b'\0')); self.call(RECEIVE)
        return self.u.mem_read(READY, 1)[0]

    # Run the main loop, repeating the message every 5 passes, and return the 16 rows of the screen
    def show(self, data, passes=1):
        for i in range(passes):
            if i % 5 == 0:
                self.receive(make_frame(data))
            self.call(MAIN_PASS)
        return struct.unpack('<16H', self.u.mem_read(SCREEN, 32))


# Turn the rows into text: # is a lit dot
def picture(rows):
    return [''.join('#' if r >> x & 1 else '.' for x in range(16)) for r in rows]


# Data bytes of a live status message; see docs/display/reference.md for each byte
def status(screen=2, speed=0, battery=(80, 80), percent=True, charging=False, page=0, error=0, icons=0, amps=0, volts=0, options=1):
    return [1, screen, speed, battery[0] | percent << 7, battery[1] | charging << 7, page, error, 0, icons, amps, volts, 0, 7, options, 0]


if __name__ == '__main__':
    shows = [('riding, 25 km/h', dict(speed=25)), ('volts page', dict(speed=25, page=1, volts=76)),
             ('amps page', dict(speed=25, page=2, amps=12)), ('standing still', dict()),
             ('error 7', dict(error=7)), ('locked', dict(screen=4, icons=0x20))]
    drawn = []
    for name, o in shows:
        d = Display(); drawn.append((name, picture(d.show(status(**o), 400))))
    for i in range(0, len(drawn), 3):
        print('   '.join(n.ljust(16) for n, _ in drawn[i:i + 3]))
        for r in range(16): print('   '.join(p[r] for _, p in drawn[i:i + 3]))
        print()

    rnd = random.Random(1); d = Display(); accepted = differ = 0
    for _ in range(3000):
        frame = make_frame(rnd.choices(range(256), k=15)); shift = rnd.choice([0, 0, 3, 8, 11, 16, 17])
        raw = bytearray((int.from_bytes(frame, 'big') << 24 * 8 - len(frame) * 8 - shift).to_bytes(24, 'big'))
        if rnd.random() < .4: raw[rnd.randrange(21)] ^= 1 << rnd.randrange(8)
        d.u.mem_write(COUNT, b'\0'); d.receive(bytes(raw))
        if d.u.mem_read(READY, 1)[0]: d.call(MAIN_PASS)
        theirs = bytes(d.u.mem_read(MESSAGE, 15)) if d.u.mem_read(COUNT, 1)[0] else None
        accepted += theirs is not None; differ += theirs != find_message(raw[:21])
    print(f'message check: 3000 transfers, {accepted} accepted, {differ} differ')
    sys.exit(1 if differ or not accepted else 0)
