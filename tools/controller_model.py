"""Readable Python versions of two 2.55 controller functions, and a test against KingSong's own compiled code.

Usage: .venv/bin/python tools/controller_model.py     (runs the test; needs analysis/controller/2.55/ram.bin)
Exits with 1 if anything differs.
Units: 4096 = 1 degree, 1000 = 1 km/h, 100 = 1 V, 30000 = full motor drive. Explained in docs/controller/overview.md.
"""
import json, multiprocessing, pathlib, random, struct, sys

DEG = 4096
FILTER = (12976, 19792, 19792, 12976)  # 4-step smoothing filter; the sum is 16 x 4096


def div(a, b):
    """Integer division as in C: rounds towards zero."""
    return abs(a) // b * (1 if a > 0 else -1)


# Keep x between -limit and limit
def clamp(x, limit): return max(-limit, min(limit, x))


def push(x):
    """Extra push for small errors: grows quickly, then flattens at 1,100."""
    if x < 0: return -push(-x)
    if x > 800: return 1100
    if x > 600: return 1000 + (2 * x - 1200) // 4
    if x > 400: return 800 + (4 * x - 1600) // 4
    return 2 * x


class Balance:
    """08018bf4: one balance step, run 2,000 times a second."""
    # Strength settings (named in capitals in docs/controller/overview.md), then values remembered between steps
    def __init__(self, p, d, curve, speed, current, push):
        self.p, self.d, self.curve, self.speed, self.current, self.push = p, d, curve, speed, current, push
        self.history, self.smooth_speed, self.speed_term, self.authority = [0] * 4, 0, 0, 0

    # Work out the motor drive, -30000 to 30000. Odd-looking rounding copies what the compiled code does.
    def step(self, pitch, pitch_rate, wheel_speed, motor_current, target_shift, volts_x5):
        # 1. Lean: how far, how fast
        error = clamp(pitch + target_shift, 15 * DEG)
        curved = clamp(div(self.curve * div(abs(error), 410) * div(error, 410), 800), 16000)
        lean = div(error * self.p, 100) + curved
        damping = self.d * pitch_rate
        damping = (damping + (0x3fff if damping < 0 else 0)) >> 14
        raw = lean + div(self.push * push(lean), 1000) + damping
        self.history = self.history[1:] + [raw]
        lean_term = sum(a * b for a, b in zip(self.history, FILTER)) >> 12 >> 4

        # 2. Speed: the drive needed just to keep up with the turning motor
        speed = wheel_speed - clamp(wheel_speed, 133)
        self.smooth_speed = div(self.smooth_speed * 99 + speed * 100, 100)
        speed = div(self.smooth_speed, 100)
        self.speed_term += clamp(div(speed * self.speed, 1000) - self.speed_term, 20)

        # 3. Current: extra drive under load; fades out when it opposes the direction of travel
        load = motor_current - clamp(motor_current, 200)
        if load * speed < 0: load = div(load * max(0, 1600 - abs(speed)), 1600)
        top = 3900  # 3800 is set at start-up, plus 100
        s = min(abs(speed), top)
        current_term = clamp(div(div(load * self.current, 100) * (s * 3 + top * 2), top * 5), 12000)

        # 4. Add up, correct for battery voltage, and fade in after starting
        speed_drive = div(self.speed_term * 380, volts_x5)
        drive = div((current_term + lean_term) * 380, volts_x5) + speed_drive
        if self.authority < 31000: self.authority += 100
        return clamp(drive, self.authority)


def working_limit(limit, volts, cold_cap=76000, hall_cap=76000):
    """080183c0, first part: the speed limit after reductions. limit 200000 means tilt-back is off."""
    if volts > 7000:
        eff = 75000 if 75000 < limit < 200000 else limit
    else:
        top = 75000 if 75000 <= limit < 200000 else max(limit, 25000)
        percent = div((max(volts, 6000) - 6000) * 100, 1000)
        eff = min(limit, 25000 + div(percent * (top - 25000), 100))
    return min(eff, cold_cap, hall_cap)


def tiltback(speed, eff, drive, load_setting):
    """080183c0, second part: the tilt to aim for."""
    full, start = 16 * DEG, load_setting * 300
    over_load = max(0, div((drive - start) * 100, 30000))
    from_load = min(full, div(over_load ** 2 * full, 400))
    over_speed = max(0, div((abs(speed) - eff - 4000) * 100, 1000))
    from_speed = min(full, over_speed ** 2 * full // 90000)
    return max(from_load, from_speed)


# Run the balance step here and in KingSong's code with the same random input. Returns (steps, how many differ).
def compare_balance(seed):
    from emulate_tiltback import R, Tilt
    from unicorn.arm_const import UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_SP
    P = {r['name']: int(r['address'], 16) for r in json.loads((R / 'analysis/controller/2.55/params.json').read_text())}
    wrong = steps = 0
    r = random.Random(seed); u = Tilt('2.55').u
    g = dict(p=r.randint(5, 240), d=r.randint(50, 600), curve=r.randint(1, 6000), speed=r.randint(100, 5000), current=r.randint(1, 60), push=r.randint(1, 1000))
    for name, k in (('pidk_p', 'p'), ('pidk_acc', 'd'), ('pidk_agfac_v', 'curve'), ('pidk_speed', 'speed'), ('k_pcurr', 'current'), ('pidk_cmbfw', 'push')):
        u.mem_write(P[name], struct.pack('<H', g[k]))
    volts = r.randint(320, 410); u.mem_write(0x20000998, struct.pack('<i', volts))
    u.mem_write(0x20000978, struct.pack('<i', 3800))
    m, wheel, pitch = Balance(**g), 0, 0
    for i in range(400):
        if i % 50 == 1: pitch = r.randint(-30000, 30000)
        wheel = clamp(wheel + r.randint(-400, 420), 12000)
        rate, amps, shift = r.randint(-4000, 4000), r.randint(-3000, 3000), r.randint(-20000, 20000)
        u.mem_write(P['angleoffset_int'], struct.pack('<i', shift))
        for reg, v in ((UC_ARM_REG_R0, pitch), (UC_ARM_REG_R1, rate), (UC_ARM_REG_R2, wheel), (UC_ARM_REG_R3, amps)): u.reg_write(reg, v & 0xffffffff)
        u.reg_write(UC_ARM_REG_SP, 0x2001ff00); u.reg_write(UC_ARM_REG_LR, 0x8070001)
        u.emu_start(0x8018bf4 | 1, 0x8070000, count=5000)
        real = struct.unpack('<i', struct.pack('<I', u.reg_read(UC_ARM_REG_R0)))[0]
        wrong += abs(real - m.step(pitch, rate, wheel, amps, shift, volts)) > 2; steps += 1
    return steps, wrong


# The same for tilt-back: every case whose number leaves this remainder when divided by 4
def compare_tiltback(part):
    from emulate_tiltback import Tilt
    r = random.Random(5); wrong = 0
    for i in range(400):
        limit, volts, load = r.choice([10, 20, 30, 50, 60, 75, 80, 100, 200]) * 1000, r.randint(5500, 8400), r.randint(30, 90)
        cold, hall, drive = (76000, 76000, 0) if i % 2 else (r.randint(30000, 76000), r.randint(3000, 76000), r.randint(0, 32000))
        speed = r.randint(-90000, 90000)
        if i % 4 != part: continue
        t = Tilt('2.55'); t.set(speed=speed, limit=limit, volts=volts, temp=cold, hall=hall, pwm=drive, pwmset=load); t.step(3500)
        eff = working_limit(limit, volts, cold, hall)
        wrong += t.get('eff') != eff or abs(abs(t.get('offset')) - tiltback(speed, eff, drive, load)) > 160  # it settles within 0.04 degree
    return wrong


# Run both comparisons, several parts at a time
def test():
    with multiprocessing.Pool(4) as pool:
        tilt = pool.map_async(compare_tiltback, range(4)); balance = pool.map(compare_balance, range(30), 1)
        steps, wrong = (sum(x) for x in zip(*balance)); other = sum(tilt.get())
    print(f'balance: {steps} steps compared, {wrong} differ by more than 2 of 30000')
    print(f'tilt-back: 400 cases compared, {other} differ')
    return wrong + other == 0


if __name__ == '__main__': sys.exit(0 if test() else 1)
