"""What passes between the phone, the main controller (2.55) and the battery (2.19), run in an emulator.

Usage: .venv/bin/python tools/battery_link.py
Answers two questions with KingSong's own compiled code:
  1. Which battery commands can a phone send over Bluetooth? Every command and sub-command is tried.
  2. What does the controller do about each battery fault?
No hardware access. Exits with 1 if a documented result changes.
"""
import json, multiprocessing, pathlib, struct, sys
from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_SP

R = pathlib.Path(__file__).resolve().parent.parent
STOP = 0x8070000                                      # an empty spot, used as the return address: reaching it means "done"
# Addresses KingSong's diagnostic mode gives names to
P = {r['name']: int(r['address'], 16) for r in json.loads((R / 'analysis/controller/2.55/params.json').read_text())}
BATTERY_2 = 0x331                                     # the controller's data for battery 2 sits this far after battery 1

# The battery commands a phone can get sent, found by trying all of them. Left: the Bluetooth command.
REACHABLE = {
    0x74: {0xA0, 0xA4, 0xA8, 0xAE, 0xAF, 0xB5, 0xB6, *range(0xD0, 0xE8)},
    0x76: {0xA6, 0xA7, 0xA9, 0xAB, 0xAC, 0xAD, 0xBD},
    0xE1: {0xC3},
    0xE3: {0x32, 0x35, 0x9E, 0x9F, 0xA1, 0xB1, 0xB2, 0xB3, *range(0xB7, 0xBD), 0xBE, 0xBF, 0xFF},
    0xE5: {0xC1},
}
REACHABLE |= {0x75: REACHABLE[0x74], 0x77: REACHABLE[0x76], 0xE2: REACHABLE[0xE1], 0xE4: REACHABLE[0xE3], 0xE6: REACHABLE[0xE5]}
MOVING = {0x35, 0x9E, 0x9F, 0xA1, 0xB1, 0xB2, 0xB3, *range(0xB7, 0xBD), 0xBE, 0xBF, 0xC1, 0xC3}   # also accepted while riding
LOCKED = {0xC1}                                       # also accepted without the unlock message

# Fault flags in the battery's status message: (address in the battery program, bit): name
FAULTS = {(0x20001815, i): n for i, n in enumerate(
    ['cell voltage high', 'cell voltage low', 'pack voltage high', 'pack voltage low', 'charge current', 'discharge current',
     'battery chip cut-off 1', 'battery chip cut-off 2'])}
FAULTS |= {(0x20001816, i): n for i, n in enumerate(
    ['hot while charging', 'hot while discharging', 'cold while charging', 'cold while discharging', 'switches hot', 'room hot', 'room cold', 'full'])}
FAULTS |= {(0x20001819, 3): 'supply voltage out of range'}
TILT_BACK = {'cell voltage low', 'pack voltage low', 'discharge current', 'battery chip cut-off 1', 'battery chip cut-off 2'}
NO_WARNING = {'cell voltage high', 'full'}
STOPS_CHARGING = {'cell voltage high', 'hot while charging'}


# One program in an emulator: its flash, starting memory, and plain memory where the hardware registers would be
class Program:
    def __init__(self, image, base, ram):
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x80000); u.mem_write(base, (R / image).read_bytes())
        u.mem_map(0x8500000, 0x1000); u.mem_map(0x20000000, 0x20000)
        for a, size in ((0x40000000, 0x100000), (0x42000000, 0x400000), (0xE0000000, 0x100000)): u.mem_map(a, size)
        self.ram = (R / ram).read_bytes()[:0x20000]; self.reset()

    # Back to the memory contents at power-on
    def reset(self): self.u.mem_write(0x20000000, self.ram); self.u.mem_write(0x40000000, bytes(0x30000))

    # Replace a function: call `do` instead of running it
    def replace(self, address, do=lambda: None):
        def hook(u, *_): do(); u.reg_write(UC_ARM_REG_PC, u.reg_read(UC_ARM_REG_LR))
        self.u.hook_add(UC_HOOK_CODE, hook, begin=address, end=address)

    def reg(self, r): return self.u.reg_read(r)

    # Run a function. Returns False if it does not come back, for example because it restarts the chip.
    def call(self, address, *args):
        self.u.reg_write(UC_ARM_REG_SP, 0x2001FF00); self.u.reg_write(UC_ARM_REG_LR, STOP | 1)
        for r, v in zip((UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2), args): self.u.reg_write(r, v)
        self.u.emu_start(address | 1, STOP, count=300_000)
        return self.reg(UC_ARM_REG_PC) == STOP

    # Read or write one variable; fmt is a struct code: B = 1 byte, H = 2, i = 4
    def get(self, a, fmt='B'): return struct.unpack('<' + fmt, self.u.mem_read(a, struct.calcsize(fmt)))[0]
    def put(self, a, v, fmt='B'): self.u.mem_write(a, struct.pack('<' + fmt, v))


# The checksum KingSong uses on these messages (CRC-16, polynomial 1021)
def crc16(data):
    c = 0
    for x in data:
        c ^= x << 8
        for _ in range(8): c = (c << 1 ^ 0x1021 if c & 0x8000 else c << 1) & 0xFFFF
    return c


# Main controller 2.55
class Controller(Program):
    def __init__(self):
        super().__init__('firmware/controller/KS-S16Pt_v255-decrypted.bin', 0x8008000, 'analysis/controller/2.55/ram.bin')
        self.sent = []                                # messages sent to a battery
        self.replace(0x8014800, self._send)
        self.replace(0x800E30C)                       # reply to the phone

    def _send(self):
        b, n = self.reg(UC_ARM_REG_R0), self.reg(UC_ARM_REG_R1)
        self.sent.append(bytes(self.u.mem_read(0x20005808 + b * BATTERY_2, n)))

    # Conditions for a command: wheel stopped or moving, battery commands unlocked or not
    def state(self, stopped=True, unlocked=True):
        self.reset(); self.sent = []
        self.put(0x200031AB, stopped)
        for b in (0, BATTERY_2): self.put(0x20005B20 + b, unlocked)

    # Give KingSong's Bluetooth handler one 20-byte message, with a correct checksum
    def bluetooth(self, command, sub, data=b''):
        m = b'\xAA\x55' + data.ljust(14, b'\0') + bytes([command, sub])
        self.u.mem_write(0x2001E000, m + struct.pack('>H', crc16(m[2:])))
        return self.call(0x8010350, 0x2001E000, 20)

    # The battery command now waiting to be sent, for either battery (0 = none)
    def queued(self): return self.get(0x20005B06) or self.get(0x20005B06 + BATTERY_2)

    # Run the battery polling function: it handles the two batteries in turn
    def poll(self, n=1):
        self.put(0x20000569, 1)
        for _ in range(n): self.call(0x8009030)


# Battery program 2.19
class Battery(Program):
    def __init__(self):
        super().__init__('firmware/bms/KSS16+A_v219_id1049.bin', 0x8003000, 'analysis/bms/2.19/ram.bin')
        self.sent, self.restart = [], False
        for a in (0x8004BB0, 0x8004C10): self.replace(a, self._send)
        self.replace(0x800CDD4, self._restart)

    def _send(self): self.sent.append(bytes(self.u.mem_read(self.reg(UC_ARM_REG_R0), self.reg(UC_ARM_REG_R1))))
    def _restart(self): self.restart = True

    # Let the battery handle one message from the controller. True if it decides to restart into update mode.
    def receive(self, message):
        self.reset(); self.restart = False
        self.u.mem_write(0x2001E000, message.ljust(256, b'\0')); self.call(0x8008F00, 1, 0x2001E000, len(message))
        return self.restart

    # The battery's own status message (command 44) with the given fault flags set
    def status(self, *flags):
        self.reset(); self.sent = []
        for a, bit in flags: self.put(a, self.get(a) | 1 << bit)
        self.call(0x80051D0, 0)                      # 0 = answer as battery 1
        return self.sent[-1]


# ---- 1. what a phone can reach -----------------------------------------------------------------------------------------

# Send every sub-command of the given Bluetooth commands in one state. Returns {command: battery commands queued}.
def sweep(job):
    commands, stopped, unlocked = job; c, found = Controller(), {}
    for data in (b'', b'KS', b'\x9D'):                # E1/E2 and E5/E6 only react to the last two
        for command in commands:
            for sub in range(256):
                c.state(stopped, unlocked); c.bluetooth(command, sub, data)
                assert not c.sent, 'sent straight to a battery, not through the queue'
                if c.queued(): found.setdefault(command, set()).add(c.queued())
    return stopped, unlocked, found


# What should be reachable in one state, according to the lists at the top
def documented(stopped, unlocked):
    d = {k: {x for x in v if (stopped or x in MOVING) and (unlocked or x in LOCKED)} for k, v in REACHABLE.items()}
    return {k: v for k, v in d.items() if v}


def check_reach():
    c, ok = Controller(), True
    c.state(unlocked=False); c.bluetooth(0x74, 1, b'654321'); unlocks = c.get(0x20005B20) == 1
    states = ((1, 1), (0, 1), (1, 0), (0, 0)); results = {s: {} for s in states}
    # Split into 24 jobs that run at the same time: all 256 commands in the most permissive state, then the ones that worked
    jobs = [(range(i, 256, 21), 1, 1) for i in range(21)] + [(list(REACHABLE), *s) for s in states[1:]]
    with multiprocessing.Pool(6) as pool:
        for stopped, unlocked, found in pool.imap_unordered(sweep, jobs): results[stopped, unlocked] |= found
    for (stopped, unlocked), found in results.items():
        ok &= found == documented(stopped, unlocked)
        every = sorted(set().union(*found.values()))
        print(f'  {"stopped" if stopped else "moving "}, {"unlocked" if unlocked else "locked  "}: {len(every):2} battery commands: '
              + ' '.join(f'{x:02X}' for x in every))
        ok &= not {0x9A, 0x9B} & set(every)
    print(f'  9A and 9B (switch charging or output) reachable: {"no" if ok else "CHECK THE LISTS ABOVE"}')
    print(f'  the fixed code 654321 unlocks: {"yes" if unlocks else "NO"}')
    return ok and unlocks


def check_restart():
    """Follow Bluetooth command E3/FF with argument 50 all the way into the battery's own command handler."""
    c, b, result = Controller(), Battery(), {}
    for stopped in (1, 0):
        c.state(stopped); c.bluetooth(0xE3, 0xFF, b'\x50'); c.poll(8)
        result[stopped] = any(b.receive(m) for m in c.sent)
    print(f'  battery restarts into update mode on FF 50: stopped {"yes" if result[1] else "no"}, moving {"yes" if result[0] else "no"}')
    return result == {1: True, 0: False}


# ---- 2. what the controller does about a fault --------------------------------------------------------------------------

# Build the battery's status message with one flag set, let the controller read it, and run its fault check for 1 second
def react(c, message, slow=True):
    c.state(stopped=not slow)
    c.put(0x200032E0, 10000 if slow else 40000, 'i')  # speed
    c.put(0x200032EC, 8000, 'i')                      # 80 V
    c.put(0x20000238, 4); c.put(P['motionstep'], 4, 'i'); c.put(P['HallState'], 1, 'i')
    c.put(0x200032E5, not slow)                       # the controller's own "too fast for forced tilt-back" flag
    c.put(0x20000174, 100, 'i')
    c.put(0x200057F7, 0x44)                           # waiting for a status message
    c.u.mem_write(0x2001E000, message); c.call(0x8011A0C, 0x2001E000, len(message))
    for _ in range(25): c.poll(); c.put(0x200057F9, 0)   # 0 = the battery answered
    for _ in range(50): c.call(0x801A754)
    return dict(tilt=bool(c.get(0x200032DA, 'H') & 0x20), shake=c.get(0x20003349) == 1, warn=bool(c.get(0x200030F2, 'H') & 0x200),
                no_charge=c.get(0x2000317B) > 10 or c.get(0x2000317C) > 10)


def check_faults():
    c, b, ok = Controller(), Battery(), True
    yes = lambda x: 'yes' if x else '-'
    print(f'  {"fault":28}{"tilt-back <20":>14}{"at speed":>10}{"shake":>7}{"warning":>9}{"stops charging":>16}')
    for flags, name in [((), 'none')] + [((k,), n) for k, n in FAULTS.items()]:
        m = b.status(*flags); r, fast = react(c, m), react(c, m, slow=False)
        print(f'  {name:28}{yes(r["tilt"]):>14}{yes(fast["tilt"]):>10}{yes(fast["shake"]):>7}{yes(r["warn"]):>9}{yes(r["no_charge"]):>16}')
        ok &= r == dict(tilt=name in TILT_BACK, shake=name in TILT_BACK, warn=name not in NO_WARNING | {'none'}, no_charge=name in STOPS_CHARGING)
        ok &= fast == dict(r, tilt=False)
    return ok



if __name__ == '__main__':
    print('Battery commands a phone can get sent through the controller'); a = check_reach(); b = check_restart()
    print('\nWhat controller 2.55 does about each battery fault (battery 2.19)'); f = check_faults()
    print('\nAs documented' if a and b and f else '\nDIFFERENT from what is documented')
    sys.exit(not (a and b and f))
