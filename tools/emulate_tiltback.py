"""Run the controller's own tilt-back function, from all 20 versions, in an emulator and print what it does.

Usage: .venv/bin/python tools/emulate_tiltback.py
Needs the decrypted controller files and analysis/controller/<version>/ram.bin. No hardware access.
Units: 4096 = 1 degree, 1000 = 1 km/h, 100 = 1 V. The function runs 100 times a second.
Exits with 1 if a version does not behave as docs/controller/tilt-back.md says.
"""
import multiprocessing, os, pathlib, struct, sys
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP

R = pathlib.Path(__file__).resolve().parent.parent

# Read from each version's decompiled code: file, address of the function, then the last four digits of the variables'
# addresses (0x2000....): speed and pedal offset. The other variables sit at fixed distances from the speed.
FILES = {
 '2.37': ('KS-S16P_v237', 0x8018e90, 0x3280, 0x092c), '2.38': ('KS-S16Pdb_v238', 0x8018fe0, 0x3280, 0x092c),
 '2.39': ('KS-S16P_v239', 0x8018fec, 0x3284, 0x092c), '2.40': ('KS-S16P_v240', 0x80181d8, 0x3280, 0x0928),
 '2.41': ('KS-S16Pdig_v241', 0x8018270, 0x3288, 0x0930), '2.42': ('KS-S16P_v242', 0x8018344, 0x329c, 0x0944),
 '2.43': ('KS-S16Pdb_v243', 0x801835c, 0x329c, 0x0944), '2.44': ('KS-S16P_v244', 0x80183a8, 0x329c, 0x0944),
 '2.45': ('KS-S16P_v245', 0x801848c, 0x32a8, 0x0950), '2.46': ('KS-S16P_v246', 0x801848c, 0x32a8, 0x0950),
 '2.47': ('KS-S16P_v247', 0x8018494, 0x32a8, 0x0950), '2.48-B': ('KS-S16PB_v248', 0x8018490, 0x32a8, 0x0950),
 '2.48-db': ('KS-S16Pdb_v248', 0x80184b4, 0x32a8, 0x0950), '2.49': ('KS-S16P_v249', 0x8018394, 0x32a8, 0x0950),
 '2.50': ('KS-S16P_v250', 0x8018354, 0x32a8, 0x0950), '2.51': ('KS-S16P_v251', 0x8018444, 0x32a8, 0x0950),
 '2.52': ('KS-S16P_v252', 0x8018444, 0x32a8, 0x0950), '2.53': ('KS-S16Pt_v253', 0x8018444, 0x32a8, 0x0950),
 '2.54': ('KS-S16P_v254', 0x801830c, 0x32dc, 0x0978), '2.55': ('KS-S16Pt_v255', 0x80183c0, 0x32e0, 0x097c),
}
# The versions that are run: the newest, unless the KS_VERSIONS setting is "all", which the --full option of the checking script gives
RUN = list(FILES) if os.environ.get('KS_VERSIONS') == 'all' else ['2.55']
NEW = ('2.54', '2.55')                                # these two have a motor-load setting and a different function
V = {}
for ver, (img, fn, speed, offset) in FILES.items():
    s = 0x20000000 + speed
    V[ver] = dict(img=img, fn=fn, speed=s, volts=s + 0xC, pwm=s + 0x18, limit=s + 0x1C, temp=s + 0x20, hall=s + 0x24,
                  pwmset=s + 0x28 if ver in NEW else None, eff=0x200001F4 if ver in NEW else 0x200001EC, offset=0x20000000 + offset)

# What docs/controller/tilt-back.md says: speed (km/h) where tilt-back starts with the limit set to 100, and motor load (%)
EXPECT = {v: (79, 85) if v in NEW else (59, 86) if v >= '2.46' else (54, 86) for v in V}
BANDS = (2, 4, 8, 14, 16)                             # degrees still to go: the step changes at these
RETURN = {'speeds': (.17, .34, .51, .85, 1.20), 'level': 33.8, 'from 8': 25.1, 'rolling back': 11.3}   # degrees a second in each band; seconds
OVER = {0: 0, 4: 0, 4.5: 0.44, 5: 1.78, 5.5: 4.0, 6: 7.1, 7: 16.0, 8: 16.0}   # km/h over the limit: final tilt in degrees


# One controller version in an emulator, with its tilt-back function ready to run
class Tilt:
    # Load the program and starting memory. Normal conditions: 80 V, 50 km/h limit, no temperature or sensor reduction.
    def __init__(self, ver):
        c = self.c = V[ver]; d = R / f'analysis/controller/{ver}'
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x80000)
        u.mem_write(0x8008000, (R / f'firmware/controller/{c["img"]}-decrypted.bin').read_bytes())
        u.mem_map(0x20000000, 0x20000); u.mem_write(0x20000000, (d / 'ram.bin').read_bytes())
        self.set(temp=76000, hall=76000, volts=8000, pwm=0, speed=0, limit=50000)
        if self.c['pwmset']: self.set(pwmset=85)

    # Write or read variables by the names used in V
    def set(self, **k):
        for n, v in k.items(): self.u.mem_write(self.c[n], struct.pack('<i', v))

    def get(self, n): return struct.unpack('<i', self.u.mem_read(self.c[n], 4))[0]

    # Run the function n times (100 = 1 second) and return the pedal tilt in degrees
    def step(self, n=1):
        for _ in range(n):
            self.u.reg_write(UC_ARM_REG_SP, 0x2001ff00); self.u.reg_write(UC_ARM_REG_LR, 0x8070001)
            self.u.emu_start(self.c['fn'] | 1, 0x8070000, count=5000)
            assert self.u.reg_read(UC_ARM_REG_PC) == 0x8070000
        return self.get('offset') / 4096


# Lowest speed (km/h) at which the pedals move, tried in steps of 0.1 km/h
def start(v, lim, volts=80):
    lo, hi = 200, 1100
    while lo < hi:                                    # halve the range until one value is left
        mid = (lo + hi) // 2; t = Tilt(v); t.set(limit=lim * 1000, volts=volts * 100, speed=mid * 100)
        if abs(t.step(400)) > 0.001: hi = mid
        else: lo = mid + 1
    return (lo - 1) / 10                              # the last speed without tilt


# Highest motor load (%) without tilt, well below the speed limit
def load_start(v):
    for p in range(80, 100):
        t = Tilt(v); t.set(speed=40000, pwm=(p + 1) * 300)
        if abs(t.step(400)) > 0.001: return p


# How the pedals come level again: 16 degrees back, then the speed drops. Returns the degrees a second in each band, the
# seconds from 16 and from 8 degrees to level, and the seconds when the wheel rolls back a trace (speed -1, 0.001 km/h)
def back(v, speed=0):
    def fall(speed):
        t = Tilt(v); t.set(speed=60000); seen = [t.step(1500)]; t.set(speed=speed)
        while seen[-1] > 0.05 and len(seen) < 6000: seen.append(t.step())
        return seen
    seen = fall(speed); at = lambda deg: next((i for i, x in enumerate(seen) if x <= deg), None)
    if at(0.05) is None: return None
    edges = (0.1,) + BANDS
    speeds = tuple(round((seen[at(hi - .1)] - seen[at(lo + .1)]) / (at(lo + .1) - at(hi - .1)) * 100, 2) for lo, hi in zip(edges, edges[1:]))
    return {'speeds': speeds, 'level': at(0.05) / 100, 'from 8': (at(0.05) - at(8)) / 100, 'rolling back': (len(fall(-1)) - 1) / 100}


# Whether a return is as documented
def returns(got): return got is not None and all(abs(a - b) < 0.02 for a, b in zip(got['speeds'], RETURN['speeds'])) and all(abs(got[k] - RETURN[k]) < 0.15 for k in ('level', 'from 8', 'rolling back'))


# Everything for one version; versions run at the same time
def measure(v):
    tilt = {}
    for over in OVER:
        t = Tilt(v); t.set(speed=int(50000 + over * 1000)); tilt[over] = t.step(2500)
    return v, tilt, start(v, 100), load_start(v)


if __name__ == '__main__':
    print('Final pedal tilt (degrees) by speed over a 50 km/h limit, 80 V, low motor load. Then: the speed above which speed')
    print('tilt-back starts with the limit at 100 km/h, and the motor load above which motor-load tilt-back starts')
    print(f'{"version":8}' + ''.join(f'{f"+{o}":>7}' for o in OVER) + f'{"latest":>9}{"load":>7}')
    ok = True
    with multiprocessing.Pool(6) as pool:
        for v, tilt, latest, load in pool.imap(measure, RUN):
            same = all(abs(tilt[o] - OVER[o]) < 0.06 for o in OVER) and (latest, load) == EXPECT[v]; ok &= same
            print(f'{v:8}' + ''.join(f'{x:7.2f}' for x in tilt.values()) + f'{latest:9.1f}{load:6}%' + ('' if same else '   DIFFERS'))
    print('\n2.55: tilt after a sudden jump in speed (seconds: degrees)')
    for over in (5, 6, 7, 10):
        t = Tilt('2.55'); t.set(speed=50000 + over * 1000); out = []
        for s in range(1, 13):
            a = t.step(100)
            if s in (1, 2, 3, 5, 8, 12): out.append(f'{s}s: {a:.2f}')
        print(f'  +{over} km/h  ' + '  '.join(out))
    print('\nBack to level from 16 degrees with the wheel below the limit: degrees a second with 0-2, 2-4, 4-8, 8-14 and 14-16 degrees to go')
    with multiprocessing.Pool(6) as pool:
        for v, got, moving in zip(RUN, pool.map(back, RUN), pool.starmap(back, [(v, 20000) for v in RUN])):
            same = returns(got) and got == moving; ok &= same      # the same at a standstill and at 20 km/h
            print(f'  {v:8}{got}' + ('' if same else f'   DIFFERS, at 20 km/h {moving}'))
    print('\n2.55: speed below the limit, 85% motor-load setting (load %: degrees)')
    print('  ' + '  '.join(f'{p}%: {(lambda t: (t.set(speed=40000, pwm=p * 300), t.step(2500))[1])(Tilt("2.55")):.2f}' for p in (80, 85, 88, 90, 95, 100, 105)))
    print('\n2.55: working speed limit for a 50 km/h setting (battery volts: km/h)')
    print('  ' + '  '.join(f'{v}V: {(lambda t: (t.set(volts=v * 100), t.step(), t.get("eff"))[2])(Tilt("2.55")) / 1000:.1f}' for v in (84, 71, 70, 68, 66, 64, 62, 60)))
    print('\nSpeed above which tilt-back starts (limit 200 = turned off, 2.54 and later)')
    for v, lims in (('2.45', (60,)), ('2.49', (60, 70)), ('2.54', (75, 200)), ('2.55', (75, 200))):
        if v not in RUN: continue
        for lim in lims: print(f'  {v}, limit {lim}: ' + '  '.join(f'{x}V: {start(v, lim, x)}' for x in (80, 68, 64, 62)))
    print(f'\n{"All 20 versions" if len(RUN) == 20 else " and ".join(RUN) + " only (KS_VERSIONS=all: all 20),"} as documented' if ok else '\nDIFFERENT from what is documented')
    sys.exit(not ok)
