"""Look for structure at the start of each area asset blob (light table?)."""
import json, collections
from rom import Rom

rom = Rom()
dm = json.load(open("build/dlmap.json"))
heads = []
for a in dm["areas"]:
    lo, hi = a["row"][0], a["row"][1]
    if not lo or hi <= lo:
        continue
    heads.append(((a["course"], a["area"]), lo, hi, rom.read(lo, min(0x60, hi - lo))))

print("blobs:", len(heads))
c = collections.Counter(h[3][:16].hex() for h in heads)
print("distinct first 16 bytes:", len(c))
for k, n in c.most_common(8):
    print("  %4d  %s" % (n, k))

for key, lo, hi, b in heads[:6]:
    print("\n%s blob %06X..%06X (%X)" % (key, lo, hi, hi - lo))
    for i in range(0, len(b), 16):
        print("  %04X  %s" % (i, " ".join("%02X" % x for x in b[i:i + 16])))

# how big is the region referenced by G_MV_LIGHT / light offsets?
print("\nbyte histograms of first 0x20 bytes, per column")
for col in range(0x20):
    vals = collections.Counter(h[3][col] for h in heads if len(h[3]) > col)
    top = vals.most_common(3)
    print("  +%02X  n=%d  %s" % (col, len(vals), top))
