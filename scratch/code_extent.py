import json, struct

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"
b3 = open(B3313, "rb").read()
us = open(US, "rb").read()

# where does b3313 stop resembling stock US code? use 4K granularity, require >60% match
def block_match(off, size=0x1000):
    a, b = b3[off:off+size], us[off:off+size]
    return sum(1 for i in range(size) if a[i] == b[i]) / size

# find last 4K block before 0x200000 with >60% match
last = None
runs = []
start = None
for off in range(0x1000, 0x200000, 0x1000):
    if block_match(off) > 0.60:
        if start is None: start = off
        last = off + 0x1000
    else:
        if start is not None:
            runs.append((start, last)); start = None
if start is not None: runs.append((start, last))
print("high-similarity (>=60%%/4K) runs in [0x1000,0x200000):")
for s, e in runs:
    print("   %06X-%06X  (%d KB)" % (s, e, (e - s) // 1024))
print("last high-similarity end:", hex(last) if last else None)

# stock US: where does seg02 (engine code) end? find segment table in stock US by scanning
# for 42-entry monotonic table where entry0 == 0x80246000
def find_table(rom):
    for i in range(0x1000, 0x2000, 4):
        if rom[i:i+4] == b"\x80\x24\x60\x00":
            vals = [struct.unpack_from(">I", rom, i + 4*k)[0] for k in range(42)]
            if all(0x80000000 <= v <= 0x81000000 for v in vals):
                return i, vals
    return None, None
off, vals = find_table(us)
print("\nstock us table search @", off)
# relaxed: allow seg00/01 = 0
for i in range(0x1000, 0x2000, 4):
    vals = [struct.unpack_from(">I", us, i + 4*k)[0] for k in range(42)]
    nz = [v for v in vals if v]
    if len(nz) >= 30 and all(0x80240000 <= v <= 0x81000000 for v in nz) and nz == sorted(nz):
        print("stock us segment table @ %s" % hex(i))
        for k, v in enumerate(vals):
            print("   seg %02X -> %08X" % (k, v))
        break
