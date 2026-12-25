"""Run the controller's own tilt-back function in an emulator and print what it does.

Usage: .venv/bin/python tools/emulate_tiltback.py
Needs analysis/controller/<version>/ram.bin (made by tools/ghidra/run.sh). No hardware access.
Units: 4096 = 1 degree, 1000 = 1 km/h, 100 = 1 V. The function runs 100 times a second.
"""
import pathlib, struct
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_SP

R = pathlib.Path(__file__).resolve().parent.parent
V = {  # function, then variable addresses, read from each version's decompiled code
 '2.55': dict(img='KS-S16Pt_v255', fn=0x80183c0, speed=0x200032e0, volts=0x200032ec, limit=0x200032fc, temp=0x20003300,
              hall=0x20003304, pwm=0x200032f8, pwmset=0x20003308, eff=0x200001f4, offset=0x2000097c),
 '2.54': dict(img='KS-S16P_v254', fn=0x801830c, speed=0x200032dc, volts=0x200032e8, limit='LimitSpeed', temp=0x200032fc,
              hall=0x20003300, pwm=0x200032f4, pwmset=0x20003304, eff='g_winespeed_lv', offset='angleoffset_int'),
 '2.49': dict(img='KS-S16P_v249', fn=0x8018394, speed=0x200032a8, volts=0x200032b4, limit='LimitSpeed', temp=0x200032c8,
              hall=0x200032cc, pwm=0x200032c0, pwmset=None, eff='g_winespeed_lv', offset='angleoffset_int'),
}


# One controller version in an emulator, with its tilt-back function ready to run
class Tilt:
    # Load the program and starting memory. Normal conditions: 80 V, 50 km/h limit, no temperature or sensor reduction.
    def __init__(self, ver):
        import json
        c = V[ver]; d = R / f'analysis/controller/{ver}'
        P = {r['name']: int(r['address'], 16) for r in json.loads((d / 'params.json').read_text())}
        self.c = {k: (P[v] if isinstance(v, str) and k not in ('img',) else v) for k, v in c.items()}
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


if __name__ == '__main__':
    print('Final pedal tilt (degrees) by speed over a 50 km/h limit, 80 V, low motor load')
    print('over  ' + ''.join(f'{v:>8}' for v in V))
    for over in (0, 3, 4, 4.5, 5, 5.5, 6, 6.5, 7, 8):
        row = []
        for v in V:
            t = Tilt(v); t.set(speed=int(50000 + over * 1000)); row.append(t.step(2500))
        print(f'{over:>4}  ' + ''.join(f'{x:8.2f}' for x in row))
    print('\n2.55: tilt after a sudden jump in speed (seconds: degrees)')
    for over in (5, 6, 7, 10):
        t = Tilt('2.55'); t.set(speed=50000 + over * 1000); out = []
        for s in range(1, 13):
            a = t.step(100)
            if s in (1, 2, 3, 5, 8, 12): out.append(f'{s}s: {a:.2f}')
        print(f'  +{over} km/h  ' + '  '.join(out))
    print('\n2.55: speed below the limit, 85% motor-load setting (load %: degrees)')
    print('  ' + '  '.join(f'{p}%: {(lambda t: (t.set(speed=40000, pwm=p * 300), t.step(2500))[1])(Tilt("2.55")):.2f}' for p in (80, 85, 88, 90, 95, 100, 105)))
    print('\n2.55: working speed limit for a 50 km/h setting (battery volts: km/h)')
    print('  ' + '  '.join(f'{v}V: {(lambda t: (t.set(volts=v * 100), t.step(), t.get("eff"))[2])(Tilt("2.55")) / 1000:.1f}' for v in (84, 71, 70, 68, 66, 64, 62, 60)))
    print('\nSpeed at which tilt-back starts, to the nearest 0.5 km/h above (limit 200 = turned off, 2.54 and later)')
    # Lowest speed at which the pedals move, tried in steps of 0.5 km/h
    def start(v, lim, volts):
        for sp in range(20000, 110000, 500):
            t = Tilt(v); t.set(limit=lim * 1000, volts=volts * 100, speed=sp)
            if abs(t.step(400)) > 0.01: return sp / 1000
    for v, lims in (('2.49', (60, 70)), ('2.54', (75, 200)), ('2.55', (75, 200))):
        for lim in lims: print(f'  {v}, limit {lim}: ' + '  '.join(f'{x}V: {start(v, lim, x)}' for x in (80, 68, 64, 62)))
