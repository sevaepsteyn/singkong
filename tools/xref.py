"""List functions that read/write a RAM address or named parameter: python3 tools/xref.py <dir> <name|addr> ..."""
import json, sys, collections
d = sys.argv[1]; P = {}
for r in json.load(open(d + '/params.json')): P.setdefault(r['name'], int(r['address'], 16))
R = [l.rstrip('\n').split('\t') for l in open(d + '/ramrefs.tsv')]
for w in sys.argv[2:]:
    a = P.get(w) or int(w, 16); c = collections.defaultdict(set)
    for t, k, i, f in R:
        if int(t, 16) == a and k in ('READ', 'WRITE', 'READ_WRITE'): c[k].add(f)
    print(w, hex(a), {k: sorted(v) for k, v in c.items()})
