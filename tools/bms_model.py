"""Readable Python versions of the battery's main safety decisions (BMS 2.19), checked against KingSong's code.

Usage: .venv/bin/python tools/bms_model.py
Runs KingSong's compiled code in an emulator (unicorn). No hardware access.
Exits with 1 if anything differs or a documented result changes.
"""
import os, pathlib, random, struct, sys
from unicorn import Uc, UC_HOOK_CODE, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS
from unicorn.arm_const import UC_ARM_REG_SP, UC_ARM_REG_LR, UC_ARM_REG_PC, UC_ARM_REG_R0

# Fault flags, in KingSong's order: bits 0-7 are byte 20001815, bits 8-15 are byte 20001816
FAULTS = ['cell_high', 'cell_low', 'pack_high', 'pack_low', 'charge_current', 'discharge_current', 'chip_cutoff_1', 'chip_cutoff_2',
          'charge_hot', 'discharge_hot', 'charge_cold', 'discharge_cold', 'switches_hot', 'room_hot', 'room_cold', 'full']


# ---- readable version -------------------------------------------------------------------------------------------------

def must_switch_off_output(faults):
    """Low voltage is not in this list."""
    return bool(faults & {'discharge_current', 'chip_cutoff_1', 'chip_cutoff_2', 'discharge_hot', 'discharge_cold'})


class OutputSwitch:
    """Decides, 4 times a second, whether to turn a working output off. `in_use` counts down after the controller says so."""
    def __init__(self):
        self.wait = 6

    # One pass. Returns 'off' when the output has to be switched off, otherwise None
    def step(self, faults, in_use):
        if in_use > 0 or not must_switch_off_output(faults):
            self.wait = 6
        elif self.wait == 0:
            self.wait = 6
            return 'off'
        else:
            self.wait -= 1
        return None


class CellCheck:
    """Cell voltage check with KingSong's default limits, in millivolts. Runs 4 times a second."""
    def __init__(self):
        self.count = dict(high=0, high_warn=0, low=0, low_warn=0)
        self.faults, self.warnings = set(), set()

    # Count a bad reading; set the flag once there have been enough
    def _count(self, name, group, flag):
        if self.count[name] < 80:
            self.count[name] += 2                     # 40 bad readings, about 10 seconds
        else:
            group.add(flag)

    # One pass, with the highest and lowest cell voltage in millivolts
    def step(self, highest, lowest):
        if highest > 4300: self._count('high', self.faults, 'cell_high')
        if highest > 4280: self._count('high_warn', self.warnings, 'cell_high')
        if highest <= 4200:
            self.count['high'] = self.count['high_warn'] = 0
            self.faults.discard('cell_high'); self.warnings.discard('cell_high')

        if lowest < 2500: self._count('low', self.faults, 'cell_low')
        if lowest < 2800: self._count('low_warn', self.warnings, 'cell_low')
        if lowest >= 3000:
            self.count['low'] = self.count['low_warn'] = 0
            self.faults.discard('cell_low'); self.warnings.discard('cell_low')


def cells_to_drain(cells, in_use, start=3600.0, difference=20.0):
    """Cells to balance, given all 20 voltages in millivolts."""
    highest, lowest, average = max(cells), min(cells), sum(cells) / 20
    if in_use or highest <= start or highest - lowest <= difference:
        return []
    return [i for i, v in enumerate(cells) if v > (average + highest) / 2 and v > start]


# ---- KingSong's code --------------------------------------------------------------------------------------------------

# KingSong's BMS 2.19 program in an emulator. The numbers below are addresses in that program.
class Battery:
    def __init__(self):
        root = pathlib.Path(__file__).resolve().parent.parent
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x40000); u.mem_write(0x8003000, (root / 'firmware/bms/KSS16+A_v219_id1049.bin').read_bytes())
        u.mem_map(0x8500000, 0x1000); u.mem_map(0x20000000, 0x20000); u.mem_map(0x40000000, 0x50000)
        u.mem_write(0x20000000, (root / 'analysis/bms/2.19/ram.bin').read_bytes()[:0x20000])
        self.call(0x800CDFC)                          # load the default limits

    # Run the function at address a until it returns. The return address 0x803F000 is an empty spot used as a stop sign.
    def call(self, a):
        self.u.reg_write(UC_ARM_REG_SP, 0x2001FF00); self.u.reg_write(UC_ARM_REG_LR, 0x803F001)
        self.u.emu_start(a | 1, 0x803F000, count=1_000_000)
        assert self.u.reg_read(UC_ARM_REG_PC) == 0x803F000, 'did not return'
        return self.u.reg_read(UC_ARM_REG_R0)

    # Write or read a variable; fmt is a struct code: B = 1 byte, H = 2, I = 4
    def put(self, a, fmt, v): self.u.mem_write(a, struct.pack('<' + fmt, v))
    def get(self, a, fmt): return struct.unpack('<' + fmt, self.u.mem_read(a, struct.calcsize(fmt)))[0]


# Give both versions the same random faults, step by step, and count the differences. Same idea in check_cells and
# check_balancing.
def check_output_switch(rnd, runs=300, steps=40):
    bad = offs = 0
    for _ in range(runs):
        b, m = Battery(), OutputSwitch()
        b.put(0x20001841, 'B', 6)
        b.put(0x20002578, 'B', 3)                     # the battery chip reports both switches on
        b.put(0x20001834, 'B', 1); b.put(0x2000183A, 'B', 1); b.put(0x200005E0, 'B', 0)
        word, use = 0, 0
        for _ in range(steps):
            if rnd.random() < .12: word = 0 if rnd.random() < .3 else 1 << rnd.randrange(16) | (1 << rnd.randrange(16) if rnd.random() < .5 else 0)
            if rnd.random() < .12: use = rnd.choice([0, 0, 1000])
            b.put(0x20001815, 'H', word); b.put(0x20001832, 'H', use); b.put(0x200005EC, 'B', 0)
            b.call(0x800C888)
            theirs = {0: None, 0x80: 'off', 0x81: 'on'}[b.get(0x200005EC, 'B')]
            ours = m.step({f for i, f in enumerate(FAULTS) if word >> i & 1}, use)
            bad += theirs != ours; offs += theirs == 'off'
    return runs * steps, offs, bad


def check_low_voltage():
    """Every low-voltage flag set for 10 minutes, with the wheel idle: does the output get switched off here?"""
    b = Battery(); b.put(0x20002578, 'B', 3); b.put(0x20001834, 'B', 1); b.put(0x2000183A, 'B', 1); off = False
    for _ in range(2400):
        b.put(0x20001815, 'H', 0x000A); b.put(0x20001832, 'H', 0); b.put(0x200005EC, 'B', 0); b.call(0x800C888)
        off |= b.get(0x200005EC, 'B') == 0x80
    return off


def check_low_cells_at_rest(in_use):
    """Low-cell timer already run out, no current: is switching both off requested within 10 minutes?"""
    b = Battery(); b.put(0x2000184D, 'H', 1000); b.put(0x20001838, 'B', 1); b.put(0x20001839, 'B', 1)
    for n in range(2400):
        b.put(0x20001832, 'H', in_use); b.call(0x800C36C)
        if b.get(0x200005ED, 'B') == 0x80: return True
    return False


def check_old_version():
    """The same question for 1.91: which switch does its safety check turn off when only the cell-low flag is set?"""
    root = pathlib.Path(__file__).resolve().parent.parent; hits = []
    u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
    u.mem_map(0x8000000, 0x40000); u.mem_write(0x8003000, (root / 'firmware/bms/KSS16+A_v191_id853.bin').read_bytes())
    u.mem_map(0x20000000, 0x20000); u.mem_write(0x20000000, (root / 'analysis/bms/1.91/ram.bin').read_bytes()[:0x20000])
    # Called before every instruction: notes which switch is turned off, then skips that routine
    def on_code(uc, address, size, _):
        if address == 0x80115C4:                      # "switch off" routine: 1 = charge, 2 = output
            hits.append(uc.reg_read(UC_ARM_REG_R0)); uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))
    u.hook_add(UC_HOOK_CODE, on_code)
    u.mem_write(0x200003E4, b'\1'); u.mem_write(0x200002DD, b'\2'); u.mem_write(0x20000400, b'\3')
    u.reg_write(UC_ARM_REG_SP, 0x2001FF00); u.reg_write(UC_ARM_REG_LR, 0x803F001)
    u.emu_start(0x8008719, 0x803F000, count=100000)
    assert u.reg_read(UC_ARM_REG_PC) == 0x803F000, 'did not return'
    return hits


# See check_output_switch. Voltages are chosen around the limits, where mistakes would show.
def check_cells(rnd, runs=60, steps=260):
    bad = 0
    for _ in range(runs):
        b, m = Battery(), CellCheck()
        hi, lo = 3700, 3650
        for _ in range(steps):
            if rnd.random() < .02: hi, lo = rnd.choice([(4310, 4100), (4290, 4000), (4250, 4000), (4190, 4000), (3500, 2490), (3500, 2790), (3500, 2900), (3600, 3000), (4310, 2400)])
            b.put(0x200005CE, 'H', hi * 10); b.put(0x200005D0, 'H', lo * 10); b.call(0x8010724); m.step(hi, lo)
            f, w = b.get(0x20001815, 'B'), b.get(0x20001823, 'B')
            bad += (f & 1, f >> 1 & 1, w & 1, w >> 1 & 1) != tuple(int(x in s) for s in (m.faults, m.warnings) for x in ('cell_high', 'cell_low'))
    return runs * steps, bad


# See check_output_switch. Compares which cells are drained.
def check_balancing(rnd, runs=2000):
    b = Battery(); bad = used = 0
    b.put(0x20000650, 'I', 36000); b.put(0x20000654, 'I', 200); b.put(0x200005E0, 'B', 0)
    for _ in range(runs):
        base = rnd.choice([3400, 3595, 3650, 4100]); cells = [base + rnd.choice([0, 5, 10, 18, 22, 40]) * rnd.random() for _ in range(20)]
        raw = [round(c * 10) for c in cells]; use = rnd.choice([0, 0, 0, 1000])
        for i, v in enumerate(raw): b.put(0x20002644 + 4 * i, 'I', v); b.put(0x20002591 + 2 * (i if i < 16 else 2 * i - 15), 'H', v)
        b.put(0x200005D4, 'I', sum(raw) // 10); b.put(0x20001832, 'H', use); b.put(0x20000668, 'I', 25 * 4)
        b.call(0x800A200)
        theirs = b.get(0x2000066C, 'I'); ours = sum(1 << i for i in cells_to_drain([v / 10 for v in raw], use))
        bad += theirs != ours; used += theirs != 0
    return runs, used, bad


if __name__ == '__main__':
    rnd = random.Random(1); ok = True
    n, offs, bad = check_output_switch(rnd); ok &= bad == 0 and offs > 0
    print(f'output switch: {n} steps, {offs} switch-offs, {bad} differ')
    off = check_low_voltage(); ok &= off is False
    print('output switched off by the low-voltage flags alone, idle, 10 minutes:', off)
    rest, use = check_low_cells_at_rest(0), check_low_cells_at_rest(1000); ok &= rest and not use
    print('cells low for a long time, both switches turned off: at rest', rest, '/ in use', use)
    # the older version only when every version is asked for (the --full option of the checking script gives the setting): the newest only without it
    if os.environ.get('KS_VERSIONS') == 'all':
        old = check_old_version(); ok &= old == [2]
        print('1.91, cell-low flag only: switches turned off (1 = charge, 2 = output):', old)
    else: print('1.91 was left out: set KS_VERSIONS=all for it')
    n, bad = check_cells(rnd); ok &= bad == 0; print(f'cell voltage check: {n} steps, {bad} differ')
    n, used, bad = check_balancing(rnd); ok &= bad == 0 and used > 0; print(f'balancing: {n} cases, {used} with cells to drain, {bad} differ')
    sys.exit(0 if ok else 1)
