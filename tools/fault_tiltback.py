"""At what speed does a serious fault ask for forced tilt-back? Runs KingSong's own code from all 20 controller versions in an emulator.

Usage: .venv/bin/python tools/fault_tiltback.py
Needs the decrypted controller files and analysis/controller/<version>/. No hardware access.
Two faults are set by hand: motor electronics at 85 degrees C, and a battery at 58 V. Then the program's fault check, and from 2.51 on the function
that measures the speed, run in turn as they do 50 times a second. Exits with 1 if a version does not do what docs/controller/changelog.md says.
"""
import json, multiprocessing, struct, sys
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP
from emulate_tiltback import R, RUN, Tilt, V

# Read from each version's decompiled code: the fault check, the word whose bit 5 asks for forced tilt-back (0x2000....), and
# from 2.51 on the function that measures the speed and the count that holds the request back while the wheel is too fast
CODE = {
 '2.37': (0x801adf4, 0x327a), '2.38': (0x801af44, 0x327a), '2.39': (0x801af60, 0x327e), '2.40': (0x801a150, 0x327a), '2.41': (0x801a1e8, 0x3282),
 '2.42': (0x801a344, 0x3296), '2.43': (0x801a364, 0x3296), '2.44': (0x801a3b0, 0x3296), '2.45': (0x801a4b4, 0x32a2), '2.46': (0x801a4bc, 0x32a2),
 '2.47': (0x801a4c4, 0x32a2), '2.48-B': (0x801a4c0, 0x32a2), '2.48-db': (0x801a4e4, 0x32a2), '2.49': (0x801a3bc, 0x32a2), '2.50': (0x801a374, 0x32a2),
 '2.51': (0x801a464, 0x32a2, 0x8017e3c, 0x32ac), '2.52': (0x801a464, 0x32a2, 0x8017e3c, 0x32ac), '2.53': (0x801a464, 0x32a2, 0x8017e3c, 0x32ac),
 '2.54': (0x801a624, 0x32d6, 0x8017d04, 0x32e0), '2.55': (0x801a754, 0x32da, 0x8017da4, 0x32e5),
}
STEP = {'2.54': 0x20000234, '2.55': 0x20000238}        # the program's own state of the motor, 4 while it runs; 20000220 before 2.54
SPEEDS = (2, 5, 15, 19, 22, 40)                        # km/h

# What docs/controller/changelog.md says: the speed below which the request is taken, in km/h (None: at any speed)
def gate(v): return 20 if v == '2.55' else 3 if v >= '2.51' else None


# One version, riding, with its fault check ready to run
class Faults(Tilt):
    def __init__(self, v):
        super().__init__(v)
        self.check, self.word, self.measure, self.count = (*CODE[v], None, None)[:4]
        self.at = {r['name']: int(r['address'], 16) for r in json.loads((R / f'analysis/controller/{v}/params.json').read_text())}
        self.put('motionstep', 4); self.put('HallState', 1); self.put('TotalVoltage', 8000); self.put('MosTemp', 30, 'h')
        self.u.mem_write(STEP.get(v, 0x20000220), b'\x04')

    def put(self, name, value, kind='i'): self.u.mem_write(self.at[name], struct.pack('<' + kind, value))

    # Call one function of the program
    def call(self, address):
        self.u.reg_write(UC_ARM_REG_SP, 0x2001ff00); self.u.reg_write(UC_ARM_REG_LR, 0x8070001)
        self.u.emu_start(address | 1, 0x8070000, count=20000)
        assert self.u.reg_read(UC_ARM_REG_PC) == 0x8070000

    # Ride at this speed for some seconds. Returns whether forced tilt-back was asked for in that time
    def ride(self, kmh, seconds):
        self.u.mem_write(0x20000000 + self.word, b'\0\0')
        for _ in range(int(seconds * 50)):
            self.set(speed=kmh * 1000); self.put('HallRSP', kmh * 1000 * 15000 // 0x11495)
            if self.measure: self.call(self.measure)
            self.call(self.check)
        return bool(self.u.mem_read(0x20000000 + self.word, 1)[0] & 0x20)


# Everything for one version: hot electronics at each speed; then a battery at 58 V that is ridden at 40 km/h first and at 2 km/h after
def measure(v):
    hot = {}
    for kmh in SPEEDS:
        f = Faults(v); f.ride(kmh, 2); f.put('MosTemp', 85, 'h'); hot[kmh] = f.ride(kmh, 10)
    f = Faults(v); f.ride(40, 2); f.put('TotalVoltage', 5800)
    return v, hot, f.ride(40, 10), f.ride(2, 20)


if __name__ == '__main__':
    print('Is forced tilt-back asked for? Motor electronics at 85 degrees C, by speed in km/h; then a battery at 58 V, first at 40 km/h and later at 2 km/h')
    print(f'{"version":8}' + ''.join(f'{k:>6}' for k in SPEEDS) + f'{"58 V at 40":>14}{"then at 2":>12}')
    good = True; word = lambda yes: 'yes' if yes else '-'
    with multiprocessing.Pool(6) as pool:
        for v, hot, fast, after in pool.imap(measure, RUN):
            g = gate(v); want = {k: g is None or k < g for k in SPEEDS}
            # with a low battery the check asks once, 4 s after the fall, and only 2.55 asks again: too fast at that moment, and 2.51 to 2.54 never tilt
            same = hot == want and (fast, after) == (g is None, v == '2.55'); good &= same
            print(f'{v:8}' + ''.join(f'{word(x):>6}' for x in hot.values()) + f'{word(fast):>14}{word(after):>12}' + ('' if same else '   DIFFERS'))
    print(f'\n{"All 20 versions" if len(RUN) == 20 else " and ".join(RUN) + " only (KS_VERSIONS=all: all 20),"} as documented' if good else '\nDIFFERENT from what is documented')
    sys.exit(not good)
