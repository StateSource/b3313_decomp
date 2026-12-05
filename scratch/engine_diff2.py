import hashlib, os, re, json

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
JP = r"D:\b3313_102_decomp\sm64.jp.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"

def rd(p, n=None):
    with open(p, "rb") as f:
        return f.read(n)

b3 = rd(B3313)
jp = rd(JP)
us = rd(US)

def sha(b): return hashlib.sha1(b).hexdigest()
print("sha1 b3313[:8M]", sha(b3[:8388608]))
print("sha1 jp       ", sha(jp))
print("sha1 us       ", sha(us))

def match(a, b, n=None):
    n = n or min(len(a), len(b))
    same = sum(1 for i in range(n) if a[i] == b[i])
    return 100.0 * same / n

print("\njp vs us stock: %.2f%%" % match(jp, us))
print("b3313[:4M] vs us: %.2f%%" % match(b3, us, 0x400000))
print("b3313[:4M] vs jp: %.2f%%" % match(b3, jp, 0x400000))

# per-64K for stock us over first 0x200000 (code area) and beyond
print("\nper-64K match b3313 vs stock_us (first 0x300000):")
for off in range(0, 0x300000, 0x10000):
    print("  %08X  %5.1f%%" % (off, match(b3[off:off+0x10000], us[off:off+0x10000])))

# find where b3313 code diverges from us: longest common subsequence-ish check via anchors
# locate stock US boot/code markers
print("\nfirst divergence b3313 vs us:", next(i for i in range(0x400000) if b3[i] != us[i]))

# scan b3313 for stock segment boundaries (segment table in boot? use known seg start values)
# print b3313 bytes at 0x1000 (boot code start) vs us
print("\nb3313 @0x1000:", b3[0x1000:0x1020].hex())
print("us    @0x1000:", us[0x1000:0x1020].hex())

# Look for the segment table: in stock US, the ROM segment table lives in boot code near 0x1000? 
# Instead: search b3313 for the 16-entry table of ROM offsets matching known stock seg offsets
usSegs = []
# derive stock US segment offsets by locating known asset signatures? simpler: read from decomp build map
print("\nstrings in b3313 code region (0x1000-0x100000) with length>=8:")
found = set()
for m in re.finditer(rb"[ -~]{10,}", b3[0x1000:0x100000]):
    s = m.group().decode()
    if s not in found:
        found.add(s)
print(len(found), "unique strings; sample:")
for s in sorted(found)[:40]:
    print("   ", s)
