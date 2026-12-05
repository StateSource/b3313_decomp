import json, struct

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"
b3 = open(B3313, "rb").read()
us = open(US, "rb").read()

# --- find segment table in stock US: 42 monotonic u32 entries in 0x8024_0000..0x8100_0000 ---
def find_tables(rom, n=42):
    out = []
    for i in range(0, 0x200000, 4):
        v0 = struct.unpack_from(">I", rom, i)[0]
        if not (0x80240000 <= v0 <= 0x81000000):
            continue
        ok = True
        prev = v0
        for k in range(1, n):
            v = struct.unpack_from(">I", rom, i + 4 * k)[0]
            if not (0x80000000 <= v <= 0x81000000) or v < prev:
                ok = False; break
            prev = v
        if ok:
            out.append(i)
    return out

for name, rom in (("us", us), ("b3313", b3)):
    t = find_tables(rom)
    print("%s tables:" % name, [hex(x) for x in t[:6]])

# fall back: locate by known stock US seg02 = 0x80246000 anywhere in first 0x200000
i = us.find(b"\x80\x24\x60\x00", 0x1000)
print("\nstock us 80246000 occurrences after 0x1000:", hex(i) if i >= 0 else "none")

# scan for the table allowing seg00/seg01 entries to be 0 (common: seg 0/1 unused)
def find_tables2(rom, n=42):
    out = []
    for i in range(0, 0x200000, 4):
        vals = [struct.unpack_from(">I", rom, i + 4 * k)[0] for k in range(n)]
        nz = [v for v in vals if v]
        if len(nz) < 20: continue
        if all(0x80000000 <= v <= 0x81000000 for v in nz) and nz == sorted(nz):
            out.append(i)
    return out
for name, rom in (("us", us), ("b3313", b3)):
    t = find_tables2(rom)
    print("%s tables2:" % name, [hex(x) for x in t[:6]])
    if t:
        vals = [struct.unpack_from(">I", rom, t[0] + 4 * k)[0] for k in range(42)]
        for k, v in enumerate(vals):
            print("   seg %02X -> %08X" % (k, v))
        break
