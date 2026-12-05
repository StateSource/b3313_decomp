import json, os, sys, collections
sys.path.insert(0, r'D:\b3313_102_decomp')
from tools.rom import Rom
import struct

r = Rom()
def recs(p, end):
    out = []
    while p + 16 <= end:
        f = struct.unpack_from('>6h3bB', r.data[p:p+16])
        if f[9] != 0xFF: break
        out.append(f)
        p += 16
    return out

for name, p, end in [('C1a2', 0x151E0D0, 0x1535280), ('C1a1', 0x14E2F30, 0x14E2FF0), ('C2a0', 0x18E2CD0, 0x18E2CD0+2666*16)]:
    R = recs(p, end)
    print('===', name, len(R), 'records')
    for i in range(10):
        vals = [x[i] for x in R]
        c = collections.Counter(vals)
        print(' f%d uniq=%5d min=%7d max=%7d top=%s' % (i, len(c), min(vals), max(vals), c.most_common(3)))
    sh = collections.Counter()
    for a, b in zip(R, R[1:]):
        sa = set(a[0:3]); sb = set(b[0:3])
        sh[len(sa & sb)] += 1
    print(' vertex overlap consecutive:', dict(sh))
    for x in R[:5]:
        print('  ', x)
