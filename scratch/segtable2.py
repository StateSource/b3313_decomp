import re

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"
b3 = open(B3313, "rb").read()
us = open(US, "rb").read()

# 1) locate segment table anywhere: entry for seg02 = 0x80246000, seg03 > seg02
def find_seg_table(rom, limit=None):
    hits = []
    n = limit or len(rom)
    for i in range(0, n - 4, 4):
        if rom[i:i+4] == b"\x80\x24\x60\x00":
            nxt = int.from_bytes(rom[i+4:i+8], "big")
            nxt2 = int.from_bytes(rom[i+8:i+12], "big")
            if 0x80246000 < nxt < 0x81000000 and nxt < nxt2 < 0x81000000:
                hits.append(i)
    return hits

print("b3313 seg02-anchor hits:", [hex(x) for x in find_seg_table(b3, 0x200000)])
print("us    seg02-anchor hits:", [hex(x) for x in find_seg_table(us, 0x200000)])

# 2) how far does high similarity to stock US extend? per-64K out to 0x800000
print("\nper-64K b3313 vs stock_us (0x0F0000-0x800000):")
for off in range(0x0F0000, 0x800000, 0x10000):
    a, b = b3[off:off+0x10000], us[off:off+0x10000]
    same = sum(1 for i in range(len(a)) if a[i] == b[i])
    print("  %08X  %5.1f%%" % (off, 100.0*same/len(a)))
