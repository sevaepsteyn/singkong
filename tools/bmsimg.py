"""Find the code in a firmware image: which bytes are instructions, where functions start, and who calls whom.

Usage: .venv/bin/python tools/bmsimg.py          (prints a summary)
       IMG=<file.bin> BASE=<load address> .venv/bin/python tools/bmsimg.py
Reads BMS 1.91 by default. Mostly used as a library by bdis.py, which prints the instructions of one function.
A quick alternative to Ghidra: it lists instructions, it does not decompile.
"""
# A firmware file mixes instructions and data with nothing to tell them apart. So this starts at addresses that are
# known to be code (the interrupt table at the start of the file) and follows every jump and call from there.
# The work is done on import. Results other scripts can use:
#   ins    address -> decoded instruction
#   funcs  addresses where a function starts
#   calls  function address -> addresses of the instructions that call it
#   lit    address of a "load constant" instruction -> the constant
#   B, E   first address of the image, and the address just after it
import bisect, collections, os, re, struct
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_MODE_MCLASS

P = os.environ.get('IMG') or os.path.join(os.path.dirname(os.path.abspath(__file__)), '../firmware/bms/KSS16+A_v191_id853.bin')
B = int(os.environ.get('BASE', '0x8003000'), 16)
b = open(P, 'rb').read()
E = B + len(b)
u4 = lambda a: struct.unpack_from('<I', b, a - B)[0]          # the 32-bit number stored at address a

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB | CS_MODE_MCLASS)
md.detail = True                                              # needed to read jump targets from x.operands

ins = {}
funcs = set()
calls = collections.defaultdict(set)
lit = {}
work = []                                                     # addresses still to be followed

# Start from the interrupt table: a list of function addresses. Entry 0 is the stack pointer, so skip it.
# Code addresses are stored with the lowest bit set (it means "Thumb code"), so v & ~1 is the real address.
vec = []
for i in range(1, 120):
    v = u4(B + 4 * i)
    if v and not (B <= v < E and v & 1): break                # not a code address: the table has ended
    vec.append((i, v))
    if v:
        work.append(v & ~1)
        funcs.add(v & ~1)


def run():
    """Follow the code from every address in `work` until nothing new turns up."""
    while work:
        a = work.pop()
        while B <= a < E and a not in ins:
            x = next(md.disasm(b[a - B:a - B + 4], a), None)
            if x is None: break                               # not a valid instruction
            ins[a] = x
            m = x.mnemonic
            nx = a + x.size                                   # address of the next instruction

            # Constant stored near the code: remember its value
            if m.startswith('ldr') and '[pc' in x.op_str:
                try:
                    t = ((a + 4) & ~3) + x.operands[1].mem.disp
                    if B <= t < E - 3: lit[a] = u4(t)
                except Exception: pass

            if m == 'bl':                                     # call: a new function; carry on after it
                t = x.operands[0].imm
                funcs.add(t)
                calls[t].add(a)
                work.append(t)
            elif m in ('b', 'b.w'):                           # plain jump: nothing continues after it
                work.append(x.operands[0].imm)
                break
            elif m in ('cbz', 'cbnz'):                        # jump if zero / not zero: follow both ways
                work.append(x.operands[1].imm)
            elif re.match(r'b(eq|ne|cs|cc|hs|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le)', m):   # other conditional jumps: both ways
                work.append(x.operands[0].imm)
            elif m in ('tbb', 'tbh'):
                # Jump table (a "switch"): offsets of 1 or 2 bytes follow the instruction. Its length is not stored, so
                # this is a guess: read on until the table would run into the first code it points to.
                sz = 1 if m == 'tbb' else 2
                k = 0
                lim = 10**9                                   # lowest target so far
                while k < 256:
                    o = nx + k * sz
                    if o >= lim or o >= E - 1: break
                    v = b[o - B] if sz == 1 else struct.unpack_from('<H', b, o - B)[0]
                    t = nx + 2 * v
                    if v == 0 or t <= o: break
                    lim = min(lim, t)
                    work.append(t)
                    k += 1
                break
            elif (m == 'bx' or (m.startswith('pop') and 'pc' in x.op_str)
                  or (m.startswith('ldr') and x.op_str.startswith('pc')) or m == 'udf'):
                break                                         # return, or a jump that cannot be followed
            a = nx


run()

# Some functions are never called directly; only their address is stored somewhere (tasks, callbacks). Look for stored
# values that could be a code address and point at a `push`, which is how most functions start. Four rounds, because
# each one can uncover more.
for r in range(4):
    for v in list(lit.values()) + [u4(a) for a in range(B, E - 3, 4)]:
        if v & 1 and B < v < E and (v & ~1) not in ins:
            x = next(md.disasm(b[v - 1 - B:v + 3 - B], v - 1), None)
            if x and x.mnemonic.startswith('push'):
                work.append(v & ~1)
                funcs.add(v & ~1)
    run()

# Constants loaded by code are better evidence, so accept those without the `push` test
for v in list(lit.values()):
    if v & 1 and B < v < E:
        funcs.add(v & ~1)
        work.append(v & ~1)
run()

cov = sum(x.size for x in ins.values())                       # bytes recognised as code

if __name__ == '__main__':
    print('code bytes', cov, 'of', len(b), 'funcs', len(funcs))

    # Interrupt table: the most common entry is the "unused" handler; show the others. Number - 16 is the chip's
    # interrupt number; negative ones are built into the processor.
    h = collections.Counter(v for _, v in vec)
    d = h.most_common(1)[0][0]
    print('vectors', len(vec), 'default', hex(d))
    print([(i - 16, hex(v)) for i, v in vec if v and v != d])

    # Hardware blocks (serial ports, timers and so on): address, number of functions that use it, first 8 of them
    F = sorted(funcs)
    fo = lambda a: F[bisect.bisect_right(F, a) - 1]           # start of the function that contains address a
    per = collections.defaultdict(set)
    for a, v in lit.items():
        if 0x40000000 <= v < 0x60000000 or v >= 0xE0000000 and v < 0xE0100000: per[v & ~0x3ff].add(hex(fo(a)))
    for p in sorted(per): print(hex(p), len(per[p]), sorted(per[p])[:8])

    # Readable text, and the instructions that use it ("lit": through a stored address, "adr": directly)
    print('--strings')
    for m in re.finditer(rb'[\x20-\x7e]{4,}(?=\x00)', b):
        a = B + m.start()
        refs = [hex(q) for q, v in lit.items() if v == a]
        adr = [hex(q) for q, x in ins.items() if x.mnemonic in ('adr', 'adr.w') and ((q + 4) & ~3) + x.operands[1].imm == a]
        if refs or adr or re.search(rb'[A-Za-z]{4}|%|\*\*', m[0]): print(hex(a), m[0].decode(), 'lit', refs[:4], 'adr', adr[:4])
