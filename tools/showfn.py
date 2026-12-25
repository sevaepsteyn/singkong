"""Print decompiled functions: python3 tools/showfn.py <analysis dir> <address or name> ..."""
import re, sys
t = open(sys.argv[1] + '/decompiled.c').read()
# Gives: text before the first function, then address, name and code of each one in turn
parts = re.split(r'\n/\* ==== (\S+) (\S+) ==== \*/\n', t)
for w in sys.argv[2:]:
    hit = False
    for a, n, c in zip(parts[1::3], parts[2::3], parts[3::3]):
        if w.lower().replace('0x', '').zfill(8) == a or w == n:
            print(f'/* {a} {n} */', re.sub(r'\n\s*\n', '\n', c)); hit = True
    if not hit: print('not found', w)
