"""Function-level comparison of two decompiled versions, ignoring moved addresses.

Usage: python3 tools/fndiff.py <old dir> <new dir> [--full]
A navigation aid: it can miss changes to addresses or data tables, and pairs functions by similarity.
"""
import difflib, re, sys


# Read all functions from decompiled.c, with addresses and made-up names replaced, so that only real changes remain
def load(d):
    t = open(d + '/decompiled.c').read(); out = []
    p = re.split(r'\n/\* ==== (\S+) (\S+) ==== \*/\n', t)
    for a, n, c in zip(p[1::3], p[2::3], p[3::3]):
        c = re.sub(r'\b(thunk_)?(FUN|DAT|LAB|UNK|PTR|switchD|caseD|vec\d*|joined_r0x|s)_[\w:]+', r'\2', c)
        c = re.sub(r'\bswitchD\(', 'FUN(', c)                       # calls into functions the decompiler named after a switch
        c = re.sub(r'_?DAT_\w+|0x(?:20|08|8)[0-9a-f]{5,6}\b', 'ADDR', c)
        c = re.sub(r'[a-zA-Z]*Var\d+|extraout_\w+|local_\w+|[a-z]*Stack_\w+|param_\d+', 'v', c)
        out.append((a, [l.strip() for l in c.split('\n') if l.strip() and not re.match(r'\s*(\w+ )+\**v( ?\[.*\])?;', l) and not l.startswith('/*')]))
    return out


a, b = load(sys.argv[1]), load(sys.argv[2])
# Set aside the functions that are identical in both versions
ka = {}
for x, c in a: ka.setdefault('\n'.join(c), []).append(x)
nb = []
for x, c in b:
    k = '\n'.join(c)
    if ka.get(k): ka[k].pop()
    else: nb.append((x, c))
left = {x for v in ka.values() for x in v}
na = [(x, c) for x, c in a if x in left]
print(len(a), len(b), 'functions; unmatched old', len(na), 'new', len(nb))
# Pair each remaining new function with the most similar old one, and print the difference
used = set()
for x, c in nb:
    best = max(((difflib.SequenceMatcher(None, c, d, autojunk=False).ratio(), y, d) for y, d in na if y not in used and .5 < (len(d) + 5) / (len(c) + 5) < 2), default=(0, None, []), key=lambda t: t[0])
    if best[0] < .5: print(f'\n## NEW {x} ({len(c)} lines)'); print('\n'.join(c[:60 if "--full" in sys.argv else 6])); continue
    used.add(best[1]); D = [l for l in difflib.unified_diff(best[2], c, lineterm='', n=1)][2:]
    print(f'\n## {best[1]} -> {x} similarity {best[0]:.3f}, {sum(l[0] in "+-" for l in D)} changed lines')
    print('\n'.join(D[:200 if '--full' in sys.argv else 45]))
print('\nremoved:', [y for y, _ in na if y not in used])
