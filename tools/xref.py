"""List functions that read/write a RAM address or named parameter: python3 tools/xref.py <dir> <name|addr> ..."""
import json, sys, collections
d = sys.argv[1]; P = collections.defaultdict(list); missing = False
for r in json.load(open(d + '/params.json')):
    a = int(r['address'], 16)
    if a not in P[r['name']]: P[r['name']].append(a)          # a name can belong to more than one variable
# Each line: variable address, kind of use, address of the instruction, function
R = [l.rstrip('\n').split('\t') for l in open(d + '/ramrefs.tsv')]
for w in sys.argv[2:]:
    try: found = P[w] if w in P else [int(w, 16)]
    except ValueError: print('not found', w); missing = True; continue
    for a in found:
        c = collections.defaultdict(set)
        for t, k, i, f in R:
            if int(t, 16) == a and k in ('READ', 'WRITE', 'READ_WRITE'): c[k].add(f)
        print(w, hex(a), {k: sorted(v) for k, v in c.items()})
sys.exit(1 if missing else 0)
