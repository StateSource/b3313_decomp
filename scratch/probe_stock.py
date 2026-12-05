import json, os, sys
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom

r = Rom()
idx = json.load(open(r'D:\b3313_102_decomp\out\index.json', encoding='utf-8'))

FORCE = {0x0004, 0x000A, 0x0028, 0x0029, 0x0033, 0x003C, 0x0045}  # stock force-bearing types (approx)
# stock: SURFACE_FLOWING_WATER 0x0A? use real set from surface_terrains.h below
FORCE = {0x0004, 0x000A, 0x0028, 0x0029, 0x0033, 0x003C, 0x0045}

def parse(p, end):
    """Try stock terrain stream. Return (ok, consumed, types, ntri, nvert)."""
    start = p
    types = {}
    ntri = nvert = 0
    while p + 2 <= end:
        t = r.u16(p); p += 2
        types[t] = types.get(t, 0) + 1
        if t == 0x42:
            return True, p - start, types, ntri, nvert
        if t == 0x41:
            continue
        if p + 2 > end: return False, 0, types, ntri, nvert
        n = r.u16(p); p += 2
        if n == 0 or n > 65535: return False, 0, types, ntri, nvert
        if t == 0x40:
            nvert += n; step = 3 * n
        elif t == 0x44:
            step = 6 * n
        elif t == 0x43:
            return False, 0, types, ntri, nvert   # special objects: unknown here
        else:
            ntri += n
            step = (3 + (1 if t in FORCE else 0)) * n
        p += step
        if p > end: return False, 0, types, ntri, nvert
    return False, 0, types, ntri, nvert

seen = {}
for c in idx['courses']:
    for a in c['areas']:
        p = a['collision']
        if p in seen: continue
        seen[p] = (c['dir'], a['area'], a.get('collisionEnd'))

ok = 0; tot = 0; exact = 0
res = []
for p, (d, aid, end) in sorted(seen.items()):
    if not end: end = p + 0x8000
    tot += 1
    good, used, types, ntri, nvert = parse(p, end)
    if good:
        ok += 1
        if used == end - p: exact += 1
        res.append((d, aid, hex(p), used, end - p, ntri, nvert, sorted(types)[:8]))

print('windows', tot, 'stock-parse OK', ok, 'exact-to-end', exact)
for x in res[:40]:
    print(x)
