"""Look things up in the program of KingSong's newer app (1.4.173), which is machine code made by Dart.

Usage: .venv/bin/python tools/app_code.py refs 'REGEX'       functions that use a text matching REGEX
       .venv/bin/python tools/app_code.py callers ADDRESS    functions that call this one directly
       .venv/bin/python tools/app_code.py show ADDRESS [CLASS]   the code, with its texts
Many calls are indirect: they pick a function by the class of the object. With CLASS (a number; 3371 is the class that sends commands to an
S16 Pro) `show` names the function that such a call reaches. The names in the app are scrambled, so functions are known by address only.
Needs the app in app/ and the output of blutter in app/decompiled/1.4.173-dart/: see docs/tools.md. Neither is in git.
"""
import array
import bisect
import re
import sys
import zipfile
from pathlib import Path
from capstone import CS_ARCH_ARM64, CS_MODE_ARM, Cs

R = Path(__file__).resolve().parents[1]
DART = R / 'app/decompiled/1.4.173-dart'
CODE, SIZE = 0x370000, 9954528                          # where the program is in libapp.so; address = place in the file
START = 0xA9BF79FD                                      # first instruction of nearly every function


# The program, and the place of each function start
def load():
    lib = zipfile.ZipFile(R / 'app/SoftTuner_1.4.173.apk').read('lib/arm64-v8a/libapp.so')
    words = array.array('I', lib[CODE:CODE + SIZE])
    return lib, words, [i for i, x in enumerate(words) if x == START]


# Constants of the program by their offset in the pool, as blutter lists them
def constants():
    found = (re.match(r'\[pp\+(0x[0-9a-f]+)\] (.*)', line) for line in (DART / 'pp.txt').open(errors='replace'))
    return {int(m[1], 16): m[2][:150] for m in found if m}


# Every use of a constant: (instruction, offset in the pool). Register x27 points to the pool
def uses(words):
    for i, x in enumerate(words[:-1]):
        if x & 0xFFC003E0 == 0xF9400360: yield i, (x >> 10 & 0xFFF) * 8
        elif x & 0xFFC003E0 == 0x91400360:              # a far constant takes two instructions
            y = words[i + 1]
            if y & 0xFFC003E0 == 0xF9400000 | (x & 31) << 5: yield i, ((x >> 10 & 0xFFF) << 12) + (y >> 10 & 0xFFF) * 8


# Print one function. The table of indirect calls is used if a class is given
def show(address, kind, lib, words, starts):
    k = bisect.bisect_right(starts, (address - CODE) // 4)
    end = CODE + 4 * (starts[k] if k < len(starts) else len(words))
    table = {}
    if kind is not None: table = {int(a): b for a, b in (line.split() for line in (DART / 'dispatch.txt').open())}
    pool, far = constants(), {}
    for i in Cs(CS_ARCH_ARM64, CS_MODE_ARM).disasm(lib[address:end], address):
        note = ''
        if i.mnemonic == 'add' and (m := re.match(r'(x\d+), x27, #(\w+), lsl #12', i.op_str)): far[m[1]] = int(m[2], 0) << 12
        elif i.mnemonic == 'ldr' and (m := re.match(r'x\d+, \[(x\d+)(?:, #(\w+))?\]', i.op_str)) and (m[1] == 'x27' or m[1] in far):
            note = pool.get((0 if m[1] == 'x27' else far[m[1]]) + int(m[2] or '0', 0), '')
        elif table and i.mnemonic in ('add', 'sub') and (m := re.match(r'x30, x0, #(\w+)(, lsl #12)?$', i.op_str)):
            step = int(m[1], 0) << (12 if m[2] else 0); note = 'calls ' + table.get(kind + (step if i.mnemonic == 'add' else -step), '?')
        print(f'{i.address:x}  {i.mnemonic} {i.op_str}' + (f'   ; {note}' if note else ''))


def main():
    if len(sys.argv) < 3 or sys.argv[1] not in ('refs', 'callers', 'show'): sys.exit(__doc__)
    lib, words, starts = load()
    inside = lambda i: CODE + 4 * starts[max(0, bisect.bisect_right(starts, i) - 1)]
    if sys.argv[1] == 'show':
        return show(int(sys.argv[2], 16), int(sys.argv[3]) if len(sys.argv) > 3 else None, lib, words, starts)
    if sys.argv[1] == 'refs':
        want, found = {o: t for o, t in constants().items() if re.search(sys.argv[2], t)}, {}
        for i, o in uses(words):
            if o in want: found.setdefault(o, set()).add(inside(i))
        for o, t in want.items(): print(t, '<-', ' '.join(f'{a:x}' for a in sorted(found.get(o, ()))) or 'not used directly')
        return
    target = int(sys.argv[2], 16)
    for i, x in enumerate(words):
        if x >> 26 in (0x25, 5):                        # bl and b, with a signed distance
            step = (x & 0x3FFFFFF) - ((x >> 25 & 1) << 26)
            if CODE + 4 * (i + step) == target: print(f'{inside(i):x} at {CODE + 4 * i:x}')


if __name__ == '__main__':
    main()
