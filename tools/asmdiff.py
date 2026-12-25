"""Compare two battery or display images instruction by instruction, ignoring moved addresses.

Usage: .venv/bin/python tools/asmdiff.py <old.bin> <new.bin> <base address, for example 0x8003000>
Slower to read than fndiff.py, but it also covers functions that did not decompile. Each changed line shows its address.
"""
import difflib, pathlib, re, struct, sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS


# Return (address, text) for every instruction. Addresses inside the text are replaced by RAM, CODE or nothing, so
# code that only moved compares as equal. The first 0xC0 bytes are the interrupt table, not code.
def load(path, base):
    b = pathlib.Path(path).read_bytes(); md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS); md.skipdata = True
    pool, out = set(), []
    for i in md.disasm(b[0xC0:], base + 0xC0):
        if i.address & ~3 in pool: continue                      # constants are shown where they are used
        m = re.fullmatch(r'(\w+), \[pc, #(\w+)\]', i.op_str); t = f'{i.mnemonic} {i.op_str}'
        if m and i.mnemonic.startswith('ldr'):
            a = (i.address + 4 & ~3) + int(m[2], 0); pool.add(a)
            v = struct.unpack_from('<I', b, a - base)[0] if a - base + 4 <= len(b) else 0
            t = f'{i.mnemonic} {m[1]}, =' + ('RAM' if v >> 17 == 0x20000000 >> 17 else 'CODE' if base <= v < base + len(b) + 2 else hex(v))
        elif re.match(r'(b|bl|blx|cb)n?z?\b|b(eq|ne|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)\b', i.mnemonic) and '#' in i.op_str:
            t = i.mnemonic
        elif 'pc' in i.op_str and i.mnemonic.startswith(('adr', 'add')): t = i.mnemonic + ' pc'
        elif i.mnemonic == '.byte': t = 'data ' + i.op_str
        out.append((i.address, t))
    return out


# Print every place where the two files differ
def main():
    base = int(sys.argv[3], 16); a, b = load(sys.argv[1], base), load(sys.argv[2], base)
    x, y = [t for _, t in a], [t for _, t in b]; n = 0
    # Split at blocks that occur once in both files; this keeps the comparison fast
    W = 12
    # Runs of W instructions that occur exactly once, with their position
    def once(s):
        d = {}
        for i in range(len(s) - W): d.setdefault('\n'.join(s[i:i + W]), []).append(i)
        return {k: v[0] for k, v in d.items() if len(v) == 1}
    # Walk through the runs both files share, in order, and note the stretches between them. The 4000 limit rejects
    # chance matches far away.
    p, q = once(x), once(y); i = j = 0; spans = []
    for k, u in sorted(p.items(), key=lambda t: t[1]):
        v = q.get(k)
        if v is None or u < i or v < j or abs((v - u) - (j - i)) > 4000: continue
        spans.append((i, u, j, v)); i, j = u, v
        while i < len(x) and j < len(y) and x[i] == y[j]: i += 1; j += 1
    spans.append((i, len(x), j, len(y)))
    for i0, i1, j0, j1 in spans:
        if x[i0:i1] == y[j0:j1]: continue
        for op, s, e, f, g in difflib.SequenceMatcher(None, x[i0:i1], y[j0:j1], autojunk=False).get_opcodes():
            if op == 'equal': continue
            n += 1; print(f'@ {a[min(i0 + s, len(a) - 1)][0]:08x} -> {b[min(j0 + f, len(b) - 1)][0]:08x}')
            for l in x[i0 + s:i0 + e]: print('  -', l)
            for l in y[j0 + f:j0 + g]: print('  +', l)
    print(n, 'changed places')


if __name__ == '__main__':
    main()
