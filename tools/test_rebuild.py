"""Check that the source can be edited: move the code around and see that it still does the same thing.

Usage: .venv/bin/python tools/test_rebuild.py [--fresh] [display|controller|bms ...]        default: all three, 15 to 30 seconds
Adds do-nothing instructions at random places, builds, and runs the moved and unmoved programs side by side in an emulator. Every
instruction, and all RAM and hardware registers after every call, must match. Then it breaks one pointer on purpose: that must be noticed.
Runs: start-up; for the display also real messages; then every function by itself with several made-up inputs.
Uses the source in rebuild/ if it exists, so it also checks an edited one. With --fresh, or if there is none, it makes a new one.
Only shows that moving code is harmless, for the code that ran. It says nothing about real hardware, timing or the bootloaders.
"""
import bisect, concurrent.futures, pathlib, random, re, struct, subprocess, sys, tempfile
from unicorn import Uc, UcError, UC_ARCH_ARM, UC_MODE_THUMB, UC_MODE_MCLASS, UC_HOOK_CODE
from unicorn.arm_const import *
from build_firmware import build, tool, BuildError
from images import IMAGES, R
from ram_values import copy_table

RAM, STOP = 0x20000000, 0x807F000
STACK = 0x2001E000                                  # leftovers from here on are not compared; what the program does with them is
HARDWARE = ((0x40000000, 0x80000), (0xE000E000, 0x1000))
ROUNDS = 5                                          # inputs tried for each function
# A pointer to break on purpose: section, label, plain number
BREAK = {'display': ('.text', 'D_0800abe6', '0x0800abe6'), 'controller': ('.ram', 'D_0801c664', '0x0801c664'),
         'bms': ('.text', 'F_0800f368 + 1', '0x0800f369')}


def variant(image, lines, folder, name, seed=None, broken=False):
    """Build a copy with a label on every instruction, so that the same instruction can be found in both programs."""
    text, ram = lines.index('.section .text'), lines.index('.section .ram, "aw"')
    reset = struct.unpack_from('<I', image.path.read_bytes(), 4)[0] & ~1
    crowded = set()                                  # functions where short branches cannot reach any further
    while True:
        rnd = random.Random(seed); out, owner = lines[:text], [''] * text
        movable, slots, count, added, function, to_break = False, 0, 0, 0, '', broken
        for n, l in enumerate(lines[text:], text):
            label = re.match(r'([FL])_([0-9a-f]{8}):', l)
            if label and int(label[2], 16) >= (image.header[1] if image.header else reset): movable = True
            if label and label[1] == 'F': function = label[0]
            section, old, new = BREAK[image.part]
            if broken and '.word' in l and old in l and (n > ram) == (section == '.ram'): l, to_break = l.replace(old, new), False
            code = n < ram and re.match(r'    [a-z]', l)
            if '.balign' in l or '.word' in l: slots = 8   # library code after a data word depends on exact distances
            add = seed is not None and movable and n < ram and label and rnd.random()
            many = rnd.choice([1, 1, 2, 3])
            if add and label[1] == 'F' and add < .5: out += ['    .short 0xbf00'] * many; added += 1
            if code: slots -= 1; out.append(f'X_{n}:'); count += 1
            out.append(l)
            if add and label[1] == 'L' and add < .3 and slots <= 0 and function not in crowded and re.match(r'    [a-z]', lines[n + 1]):
                out += ['    .short 0xbf00'] * many; added += 1
            owner += [function] * (len(out) - len(owner))
        if to_break: raise SystemExit('the pointer to break was not found')
        src = folder / f'{name}.s'; src.write_text('\n'.join(out) + '\n')
        try: data = build(image, src, folder / f'{name}.bin')
        except BuildError as e:
            full = {owner[int(k) - 1] for k in re.findall(r'\.s:(\d+): Error: .*(?:range|offset|too)', str(e))} - crowded
            if not full or seed is None: raise
            crowded |= full; continue
        symbols = {l.split()[2]: int(l.split()[0], 16) for l in tool('nm', folder / f'{name}.elf').splitlines()}
        return data, {s: a for s, a in symbols.items() if image.base <= a < image.limit}, count, added


# One build in an emulator. Everything it reports uses the addresses of the unmoved build, so that two builds can be compared
class Program:
    def __init__(self, image, data, symbols, names):
        self.image, self.data, self.sym = image, data, symbols
        self.back = {a: names[s] for s, a in symbols.items() if s in names}      # address here -> address in the unmoved build
        self.real = {a: names[s] for s, a in symbols.items() if s.startswith('X_')}  # leaves out the added instructions
        self.back[symbols['copy_table'] - 1] = names['copy_table'] - 1             # the start-up code keeps this in a register
        self.places = sorted(self.back)
        self.tables = [(a, self.places[self.places.index(a) + 1]) for s, a in symbols.items() if s.startswith('D_') and a < image.code_end]
        self.log, self.seen, self.starting = [], set(), False
        u = self.u = Uc(UC_ARCH_ARM, UC_MODE_THUMB | UC_MODE_MCLASS)
        for a, n in ((0x8000000, 0x80000), (0x8500000, 0x4000), (0x1FFFF000, 0x1000), (RAM, 0x20000), (0x42000000, 0x600000), *HARDWARE): u.mem_map(a, n)
        u.mem_write(image.base, data)
        # No hooks on memory: in Unicorn 2.1.4 they spoil the processor flags, and KingSong's own file then hangs at start-up
        u.hook_add(UC_HOOK_CODE, self.on_code)

    def leads_to(self, a, pointer=False):
        """Name of the function that the call at this address, or the pointer there, leads to."""
        h, l = struct.unpack_from('<2H', self.data, a - self.image.base)
        t = (h | l << 16) & ~1 if pointer else a + 4 + ((h & 0x7ff) << 12 | (l & 0x7ff) << 1)
        return next(s for s, x in self.sym.items() if x == t and s[:2] in ('F_', 'L_'))

    # Called before every instruction: note its address, and stop when the limit is reached
    def on_code(self, u, a, size, _):
        if self.starting and self.image.cpu == 'cortex-m3':   # the clock hardware: ready, and running from whichever clock was selected
            control, config = struct.unpack('<2I', u.mem_read(0x40021000, 8))
            u.mem_write(0x40021000, struct.pack('<2I', control | 0x02020002, config & ~0xc | (config & 3) << 2))
        if a in self.real:
            if len(self.log) >= self.limit: u.emu_stop(); return  # both programs stop in front of the same instruction
            self.log.append(self.real[a]); self.seen.add(self.real[a])

    def original(self, v):
        """A pointer into the program, as it would be in the unmoved build."""
        near = self.places[bisect.bisect(self.places, v) - 1]; return self.back[near] + v - near

    def could_point(self, v):
        """Whether this value would make sense as a pointer in the unmoved build: to an instruction (odd) or into a table."""
        return v & 1 and v - 1 in self.real or v >= self.image.code_end or any(a <= v < e for a, e in self.tables)

    # RAM without the stack, and the hardware registers
    def memory(self): return [(a, bytes(self.u.mem_read(a, n))) for a, n in ((RAM, STACK - RAM), *HARDWARE)]

    # Run a function from its first instruction until it returns, reaches `until`, or has done `limit` instructions
    def run(self, name, until=None, limit=3_000_000, registers=(0, 0, 0, 0)):
        self.log, self.limit = [], limit; u = self.u; self.starting = until is not None
        u.reg_write(UC_ARM_REG_SP, 0x2001FF00); u.reg_write(UC_ARM_REG_LR, STOP | 1)
        for r in range(4, 13): u.reg_write(UC_ARM_REG_R0 + r, 0)
        for r, v in enumerate(registers): u.reg_write(UC_ARM_REG_R0 + r, v)
        end = self.sym[until] if until else STOP
        try: u.emu_start(self.sym[name] | 1, end)
        except UcError as e: self.log.append(str(e))
        return self.log


def compare(one, two):
    """Run the same things in both. Returns the differences, and the number of steps compared."""
    image, steps, differences = one.image, 0, []
    # Do one thing in both programs. Returns what differs, or None
    def same(what, act, path=True):
        nonlocal steps
        a, b = act(one), act(two)
        steps += len(a)
        if path and a != b:
            k = next((k for k, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            show = lambda t: ' '.join(f'{x:08x}' if isinstance(x, int) else x for x in t[k:k + 1]) or 'nothing'
            return f'{what}: step {k} is {show(a)}, then {show(b)}'
        for (base, a), (_, b) in zip(one.memory(), two.memory()):
            places = set() if a == b else {k for k in range(0, len(a), 4) if a[k:k + 4] != b[k:k + 4]}
            # A value that is the same in both is wrong too, if it is a pointer: then it did not follow the move
            if base == RAM: places |= {m.start() - 2 for m in re.finditer(rb'[\x00\x01]\x08', a) if m.start() % 4 == 2}
            for k in sorted(places):
                x, y = (struct.unpack_from('<I', t, k)[0] for t in (a, b))
                inside = image.base <= y <= image.base + len(two.data)
                if x == y and not (inside and one.could_point(x)) or inside and two.original(y) == x: continue
                return f'{what}: memory at {base + k:08x} is {x:08x}, then {y:08x}'
    # From reset, through unpacking the starting values of RAM, up to the C library
    reset, library = one.leads_to(image.base + 4, True), one.leads_to(image.vectors_end + 4)
    bad = same('start-up', lambda p: p.run(reset, library), path=False)     # other pointers can pack differently
    if not bad and one.u.reg_read(UC_ARM_REG_PC) != one.sym[library]: bad = 'start-up did not finish'
    if bad: return [bad], steps
    if image.part == 'display':
        for m in display_messages():
            for k in range(12):
                what = 'message ' + bytes(m).hex() + f' pass {k}'
                bad = k % 5 == 0 and same(what, lambda p: receive(p, m)) or same(what, lambda p: p.run('F_08004bd4'))
                if bad: return [bad], steps
    # Every function by itself. Round 0 has zeros as input; later rounds have small numbers, addresses in RAM, and variables filled in
    values = copy_table(one.data, image.base); top = values[5] + values[6]
    clean = [(bytes(p.u.mem_read(RAM, 0x20000)), [bytes(p.u.mem_read(a, n)) for a, n in HARDWARE]) for p in (one, two)]
    for turn in range(ROUNDS):
        rnd = random.Random(turn); fill = {}
        if turn > 1:
            for a in range(values[1], top - 0x400, 4):
                if clean[0][0][a - RAM:a - RAM + 4] == bytes(4) and rnd.random() < .3: fill[a] = rnd.choice([1, 2, 3, 0x10, 0x55, 0x0101, 0x3000, 0x01010101])
        for f in sorted(s for s in one.sym if re.fullmatch(r'F_[0-9a-f]{8}', s)):
            registers = [0] * 4 if turn == 0 else [rnd.choice([rnd.randrange(8), rnd.randrange(256), rnd.randrange(values[1], top - 0x400) & ~3]) for _ in range(4)]
            for p, (ram, hardware) in zip((one, two), clean):
                ram = bytearray(ram)
                for a, v in fill.items(): struct.pack_into('<I', ram, a - RAM, v)
                p.u.mem_write(RAM, bytes(ram))
                for (a, n), h in zip(HARDWARE, hardware):
                    if p.u.mem_read(a, n) != h: p.u.mem_write(a, h)
                if p.u.mem_read(image.base, len(p.data)) != p.data: p.u.mem_write(image.base, p.data)
            bad = same(f'{f} round {turn}', lambda p: p.run(f, limit=4000, registers=registers))
            if bad: differences.append(bad)
    return differences, steps


# Messages for the display: one of each kind, with different contents
def display_messages():
    from display_model import status
    yield from (status(speed=25), status(speed=25, page=1, volts=76), status(speed=25, page=2, amps=12), status(), status(error=7),
                status(screen=4, icons=0x20), status(charging=True, screen=0), status(screen=1), status(screen=9), status(screen=7),
                status(icons=0x02), status(icons=0x14), status(icons=0x88, options=0x12), status(options=2, speed=30))
    yield from ([2, 0, 0, 40, 60, 0, 0], [2, 0, 0, 0, 0, 0x85, 0], [2, 0, 0, 0, 0, 0, 0x85], [9, 0, 0, *range(1, 11)], [9, 0, 1, 5, 2],
                [9, 0, 3, *range(8)], [9, 0, 4, *range(8)], [0x23], [0x5C, 0x46, 0x4D, 1, 3, 5], [0x5C, 0x46, 0x4D, 2], [0xC1], [0xC2],
                [0xD1, 1], [0xD2, 1], [0xB0])


# Hand a message to the display's interrupt routine, as if it had just arrived
def receive(p, message):
    from display_model import make_frame
    p.u.mem_write(0x40020000, struct.pack('<I', 0x2000)); p.u.mem_write(0x2000009C, b'\0')
    p.u.mem_write(0x20001AA9, make_frame(message).ljust(24, b'\0')); return p.run('F_0800518c')


def job(part, seed, fresh):
    """One moved copy against the unmoved one. Seed None breaks a pointer."""
    image = IMAGES[part]
    with tempfile.TemporaryDirectory() as t:
        t = pathlib.Path(t); src = image.source
        if fresh or not src.exists(): src = t / 'fresh.s'; subprocess.run([sys.executable, R / 'tools/disassemble.py', part, src], check=True, capture_output=True)
        lines = src.read_text().splitlines(); data, sym, count, _ = variant(image, lines, t, 'unmoved')
        moved, msym, _, added = variant(image, lines, t, 'moved', seed or 1, broken=seed is None)
        shifted = sum(msym[s] != a for s, a in sym.items() if s.startswith('X_'))
        one, two = Program(image, data, sym, sym), Program(image, moved, msym, sym)
        bad, steps = compare(one, two)
    if seed is None: return not bad, f'{part}, one pointer broken on purpose: ' + (f'noticed ({bad[0]})' if bad else 'NOT NOTICED')
    return bool(bad), f'{part}, copy {seed}: {added} insertions, {len(moved) - len(data)} bytes longer, {shifted} of {count} instructions moved\n' \
                      f'    {steps} steps compared, {len(one.seen)} different instructions ran: {len(bad) or "no"} differences' + ''.join(f'\n      {b}' for b in bad[:12])


if __name__ == '__main__':
    fresh = '--fresh' in sys.argv; parts = [a for a in sys.argv[1:] if a != '--fresh'] or list(IMAGES)
    if set(parts) - set(IMAGES): raise SystemExit(__doc__)
    failed = 0
    with concurrent.futures.ProcessPoolExecutor(4) as pool:
        for bad, text in pool.map(job, *zip(*[(p, s, fresh) for p in parts for s in (1, 2, None)])): failed += bad; print(text, flush=True)
    sys.exit(1 if failed else 0)
