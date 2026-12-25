"""Print the instructions of one or more functions, with the constants they load and who calls them.

Usage: .venv/bin/python tools/bdis.py <address>[:<most instructions, default 400>] ...
       IMG=<file.bin> BASE=<load address> .venv/bin/python tools/bdis.py ...
Reads BMS 1.91 by default. Example: .venv/bin/python tools/bdis.py 8008718
"""
import bisect, struct, sys
import bmsimg as M                                            # finds the code and functions in the image when imported

F = sorted(M.funcs)


# Start of the function that contains address a
def fo(a): return F[bisect.bisect_right(F, a) - 1]


# Print the function that starts at s, up to the start of the next one
def dis(s, mx=400):
    i = bisect.bisect_right(F, s)
    e = F[i] if i < len(F) else M.E
    k = 0
    print(f'\n### {s:#x} callers', [hex(fo(c)) for c in sorted(M.calls.get(s, ()))][:8])
    for a in sorted(q for q in M.ins if s <= q < e):
        x = M.ins[a]
        c = ''
        if a in M.lit:                                        # the instruction loads a constant: show its value
            v = M.lit[a]
            c = f' ; ={v:#x}'
            # In this range it may be a decimal number (float), so show that reading too
            if 0x3a000000 < v < 0x4c000000: c += f' f={struct.unpack("<f", struct.pack("<I", v))[0]:g}'
        print(f'{a:x} {x.mnemonic} {x.op_str}{c}')
        k += 1
        if k >= mx: print('...'); break


if __name__ == '__main__':
    for a in sys.argv[1:]:
        s, _, m = a.partition(':')
        dis(int(s, 16), int(m or 400))
