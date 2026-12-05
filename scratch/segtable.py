import json, os, re

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"

b3 = open(B3313, "rb").read()
us = open(US, "rb").read()

# --- segment tables ---
def find_seg_table(rom, seg0=0x80246000):
    """stock segment table: 42 u32 entries, first = 0x80246000, monotonic."""
    pats = []
    for i in range(0, 0x2000, 4):
        if rom[i:i+4] == seg0.to_bytes(4, "big"):
            # check next entries are increasing and reasonable
            vals = [int.from_bytes(rom[i+4*k:i+4*k+4], "big") for k in range(1, 6)]
            if all(0x80000000 <= v < 0x81000000 for v in vals) and vals == sorted(vals):
                pats.append(i)
    return pats

print("b3313 seg-table candidate offsets:", [hex(x) for x in find_seg_table(b3)])
print("us    seg-table candidate offsets:", [hex(x) for x in find_seg_table(us)])

for name, rom in (("b3313", b3), ("us", us)):
    off = find_seg_table(rom)[0]
    print("\n%s segment table @ %s" % (name, hex(off)))
    for k in range(42):
        v = int.from_bytes(rom[off+4*k:off+4*k+4], "big")
        print("   seg %02X -> %08X" % (k, v))
