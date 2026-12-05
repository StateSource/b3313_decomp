"""Dump raw bytes at resolved fast3D addresses to look for record structure."""
import json, os, sys, collections
sys.path.insert(0, os.path.dirname(__file__))
from rom import Rom

r = Rom(os.path.join(os.path.dirname(__file__), '..',
                     'b3313v1.0.2 6150ce351a4b5263dfebff62.z64'))
idx = json.load(open(os.path.join(os.path.dirname(__file__), '..', 'out', 'index.json')))
addrs = sorted({e['addr'] for e in idx['fast3D']})

n = int(sys.argv[1]) if len(sys.argv) > 1 else 3
for a in addrs[:n]:
    print('=== 0x%08X ===' % a)
    d = r.read(a, 0x300)
    for i in range(0, len(d), 8):
        w = d[i:i + 8]
        print('  +%04X  %s  %s' % (i, w.hex(' '),
                                   ''.join(chr(c) if 32 <= c < 127 else '.' for c in w)))
    print()
