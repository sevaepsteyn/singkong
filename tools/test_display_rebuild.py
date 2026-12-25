"""Check that the display source can be edited: move the code around and see that it still does the same thing.

Usage: .venv/bin/python tools/test_display_rebuild.py [source.s]
Adds do-nothing instructions at random places, builds, and runs the moved and unmoved programs side by side in an emulator with the
same messages. Every instruction, and all RAM and hardware registers after every call, must match. Then it breaks one pointer on purpose: that must be noticed.
Only shows that moving code is harmless, for the code that ran. It says nothing about real hardware, timing or the bootloader.
"""
import bisect, pathlib, random, re, struct, subprocess, sys, tempfile
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import *
from build_display import build, BIN, BASE, R
from display_model import make_frame, status

SOURCE = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else R / 'rebuild/display/1.13/display.s'
STOP = 0x803F000


def variant(lines, folder, name, rnd=None, broken=None):
    """Build a copy with a label on every instruction, so that the same instruction can be found in both programs."""
    start = lines.index('.section .text')           # after the macros
    out, header, slots, count, added = lines[:start], False, 0, 0, 0
    for n, l in enumerate(lines):
        if n < start: continue
        if '.org ' in l: header = True               # the part before this has no room to grow
        if broken and l.strip() == f'.word {broken[0]}': l = f'    .word {broken[1]}'
        code = re.match(r'    [a-z]', l)
        if '.balign' in l or '.word' in l: slots = 8  # library code after a data word depends on exact distances
        if code:
            slots -= 1; out.append(f'X_{n}:'); count += 1
        out.append(l)
        if rnd and header and re.match(r'L_\w+:', l) and slots <= 0 and re.match(r'    [a-z]', lines[n + 1]) and rnd.random() < .3:
            out += ['    nop'] * rnd.choice([1, 1, 2, 3]); added += 1
        if rnd and header and re.match(r'F_\w+:', l) and rnd.random() < .5:
            out.insert(len(out) - 1, '    .short 0xbf00'); added += 1
    src = folder / f'{name}.s'; src.write_text('\n'.join(out) + '\n'); data = build(src, folder / f'{name}.bin')
    sym = subprocess.run([BIN / 'arm-none-eabi-nm', folder / f'{name}.elf'], capture_output=True, text=True, check=True).stdout
    return data, {l.split()[2]: int(l.split()[0], 16) for l in sym.splitlines()}, count, added


class Program:
    def __init__(self, data, symbols, names):
        self.sym, self.data = symbols, data
        self.back = {a: names[s] for s, a in symbols.items() if s in names}      # address here -> address in the unmoved build
        self.real = {a: names[s] for s, a in symbols.items() if s.startswith('X_')}  # leaves out the added instructions
        self.back[symbols['copy_table'] - 1] = names['copy_table'] - 1             # the start-up code keeps this in a register
        self.places = sorted(self.back)
        self.log, self.seen = [], set()
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        u.mem_map(0x8000000, 0x40000); u.mem_write(BASE, data); u.mem_map(0x20000000, 0x20000)
        for a, n in ((0x40000000, 0x30000), (0x42000000, 0x600000), (0xE000E000, 0x1000)): u.mem_map(a, n)
        # No hooks on memory: in Unicorn 2.1.4 they spoil the processor flags, and KingSong's own file then hangs at start-up
        u.hook_add(UC_HOOK_CODE, self.on_code); self.starting = False

    def clocks(self, u):
        """The clock hardware: always ready, and running from whichever clock was selected."""
        control, config = struct.unpack('<2I', u.mem_read(0x40021000, 8))
        u.mem_write(0x40021000, struct.pack('<2I', control | 0x02020002, config & ~0xc | (config & 3) << 2))

    def original(self, v):
        """A pointer into the program, as it would be in the unmoved build."""
        if BASE <= v < BASE + len(self.data) + 1: 
            near = self.places[bisect.bisect(self.places, v) - 1]
            return f'program+{self.back[near] + v - near:x}'
        return v

    def on_code(self, u, a, size, _):
        if self.starting: self.clocks(u)
        if a in self.real: self.log.append(self.real[a]); self.seen.add(self.real[a])

    def memory(self):
        """RAM and the hardware registers the program uses, with pointers into the program as in the unmoved build."""
        parts = [bytes(self.u.mem_read(a, n)) for a, n in ((0x20000000, 0x20000), (0x40000000, 0x24000), (0xE000E000, 0x1000))]
        out = {}
        for k, part in enumerate(parts):
            for n, (v,) in enumerate(struct.iter_unpack('<I', part)):
                picture = k == 0 and 0x1A54 <= n * 4 < 0x1A94                      # screen rows can look like pointers
                if v: out[k, n * 4] = v if picture else self.original(v)
        return out

    def run(self, name, until=None, count=3_000_000):
        self.log = []; self.last = None; u = self.u; self.starting = until is not None
        u.reg_write(UC_ARM_REG_SP, 0x2001FF00); u.reg_write(UC_ARM_REG_LR, STOP | 1)
        for r in (UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_R12): u.reg_write(r, 0)
        try: u.emu_start(self.sym[name] | 1, self.sym[until] if until else STOP, count=count)
        except UcError as e: self.log.append(str(e)); return self.log
        end = self.sym[until] if until else STOP; pc = u.reg_read(UC_ARM_REG_PC); self.last = pc if pc != end else None
        return self.log

    def message(self, raw):
        self.u.mem_write(0x40020000, struct.pack('<I', 0x2000)); self.u.mem_write(0x2000009C, b'\0')
        self.u.mem_write(0x20001AA9, raw.ljust(24, b'\0')); return self.run('F_0800518c')


def messages():
    yield from (status(speed=25), status(speed=25, page=1, volts=76), status(speed=25, page=2, amps=12), status(), status(error=7),
                status(screen=4, icons=0x20), status(charging=True, screen=0), status(screen=1), status(screen=9), status(screen=7),
                status(icons=0x02), status(icons=0x14), status(icons=0x88, options=0x12), status(options=2, speed=30))
    yield from ([2, 0, 0, 40, 60, 0, 0], [2, 0, 0, 0, 0, 0x85, 0], [2, 0, 0, 0, 0, 0, 0x85], [9, 0, 0, *range(1, 11)], [9, 0, 1, 5, 2],
                [9, 0, 3, *range(8)], [9, 0, 4, *range(8)], [0x23], [0x5C, 0x46, 0x4D, 1, 3, 5], [0x5C, 0x46, 0x4D, 2], [0xC1], [0xC2],
                [0xD1, 1], [0xD2, 1], [0xB0])


def compare(one, two):
    """Run the same things in both. Returns the first difference, or None, and the number of steps compared."""
    steps = 0
    def same(what, act):
        nonlocal steps
        a, b = act(one), act(two)
        cut = any(p.u.reg_read(UC_ARM_REG_PC) == p.last for p in (one, two))     # stopped by the limit, not by itself
        if cut: a, b = a[:min(len(a), len(b))], b[:min(len(a), len(b))]
        steps += len(a)
        if a != b:
            k = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            show = lambda t: ' '.join(f'{x:08x}' if isinstance(x, int) else x for x in t[k:k + 1]) or 'nothing'
            return f'{what}: step {k} is {show(a)}, then {show(b)}'
        if cut: return None
        a, b = one.memory(), two.memory()
        if a != b:
            k = min(k for k in {*a, *b} if a.get(k) != b.get(k))
            return f'{what}: memory differs at {[0x20000000, 0x40000000, 0xE000E000][k[0]] + k[1]:08x}: {a.get(k)}, then {b.get(k)}'
    # From reset, through unpacking the starting values for RAM, up to the C library
    bad = same('start-up', lambda p: p.run('F_0800420c', 'F_080041ec'))
    if not bad and one.u.reg_read(UC_ARM_REG_PC) != one.sym['F_080041ec']: bad = 'start-up did not finish'
    if bad: return bad, steps
    for m in messages():
        for k in range(12):
            what = 'message ' + bytes(m).hex() + f' pass {k}'
            bad = k % 5 == 0 and same(what, lambda p: p.message(make_frame(m))) or same(what, lambda p: p.run('F_08004bd4'))
            if bad: return bad, steps
    # Then every other function once, each with zeros as arguments
    for f in sorted(s for s in one.sym if re.fullmatch(r'F_[0-9a-f]{8}', s)):
        saved = [(p.u.context_save(), bytes(p.u.mem_read(0x20000000, 0x20000))) for p in (one, two)]
        bad = same(f, lambda p: p.run(f, count=20000))
        if bad: return bad, steps
        for p, (c, ram) in zip((one, two), saved): p.u.context_restore(c); p.u.mem_write(0x20000000, ram)
    return None, steps


if __name__ == '__main__':
    lines = SOURCE.read_text().splitlines(); failed = False
    with tempfile.TemporaryDirectory() as t:
        t = pathlib.Path(t); data, sym, count, _ = variant(lines, t, 'unmoved')
        for seed in (1, 2):
            moved, msym, _, added = variant(lines, t, f'moved{seed}', random.Random(seed))
            shifted = sum(msym[s] != a for s, a in sym.items() if s.startswith('X_'))
            one, two = Program(data, sym, sym), Program(moved, msym, sym)
            bad, steps = compare(one, two); failed |= bool(bad)
            print(f'moved {seed}: {added} insertions, {len(moved) - len(data)} bytes longer, {shifted} of {count} instructions moved')
            print(f'  {steps} steps compared, {len(one.seen)} different instructions ran:', bad or 'no difference')
        # The test must notice a pointer that was left as a plain number
        moved, msym, *_ = variant(lines, t, 'broken', random.Random(1), ('D_0800abe6', '0x0800abe6'))
        bad, _ = compare(Program(data, sym, sym), Program(moved, msym, sym)); failed |= not bad
        print('one pointer broken on purpose:', f'noticed ({bad[:90]})' if bad else 'NOT NOTICED')
    sys.exit(failed)
