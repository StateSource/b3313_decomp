import json, os, sys, collections
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom

r = Rom()
idx = json.load(open(r'D:\b3313_102_decomp\out\index.json', encoding='utf-8'))
seen = {}
for c in idx['courses']:
    for a in c['areas']:
        p = a['collision']
        if p not in seen: seen[p] = (c['dir'], a['area'], a.get('collisionEnd'))
print('windows', len(seen))
first = collections.Counter()
for p, (d, aid, end) in sorted(seen.items()):
    w = [r.u16(p + 2*i) for i in range(6)]
    first[tuple(w)] += 1
for w, n in first.most_common(25):
    print(n, ' '.join('%04X' % x for x in w))
