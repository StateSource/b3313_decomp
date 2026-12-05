"""Check whether B3313's code segments match stock US."""
import sys
sys.path.insert(0, 'tools')
import rom

base = open('baserom.us.z64', 'rb').read()
tgt = open(rom.ROM_PATH, 'rb').read()

segs = [
    ('.main', 0x1000, 0xF5580),
    ('.engine', 0xF5580, 0x108A10),
    ('.goddard', 0x21F4C0, 0x269EA0),
]
for name, s, e in segs:
    b, t = base[s:e], tgt[s:e]
    same = sum(1 for x, y in zip(b, t) if x == y)
    print('%-9s rom %08X-%08X size %7d identical %7d (%.2f%%) match=%s'
          % (name, s, e, e - s, same, 100.0 * same / (e - s), b == t))

print('')
print('.goddard 4K blocks that differ:')
s, e = 0x21F4C0, 0x269EA0
bad = 0
for a in range(s, e, 0x1000):
    n = min(0x1000, e - a)
    if base[a:a + n] != tgt[a:a + n]:
        d = sum(1 for x, y in zip(base[a:a + n], tgt[a:a + n]) if x != y)
        print('  %08X  %3d/%d bytes differ' % (a, d, n))
        bad += 1
print('differing blocks: %d / %d' % (bad, (e - s + 0xFFF) // 0x1000))
