import json

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
US = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"
b3 = open(B3313, "rb").read()
us = open(US, "rb").read()

CODE_START, CODE_END = 0x1000, 0x100000

# --- 1) locate segment table (relaxed) ---
pat = b"\x80\x24\x60\x00"
hits = []
i = 0
while True:
    i = b3.find(pat, i)
    if i < 0: break
    hits.append(i); i += 1
print("b3313 hits of 80246000 (first 12):", [hex(x) for x in hits[:12]])
for h in hits[:12]:
    if h % 4 == 0:
        ent = [int.from_bytes(b3[h+4*k:h+4*k+4], "big") for k in range(42)]
        if all(0x80000000 <= v <= 0x81000000 for v in ent):
            print("  SEGMENT TABLE @ %s" % hex(h))
            for k, v in enumerate(ent):
                print("    seg %02X -> %08X" % (k, v))
            break

# --- 2) word-level classification of code differences ---
n_diff_words = 0
opcode_same = 0
opcode_diff = 0
segptr_diff = 0
vaddr_diff = 0
real_code = []   # hunks where opcode changed
for off in range(CODE_START, CODE_END, 4):
    a = int.from_bytes(us[off:off+4], "big")
    b = int.from_bytes(b3[off:off+4], "big")
    if a == b:
        continue
    n_diff_words += 1
    if (a >> 26) != (b >> 26):
        opcode_diff += 1
        real_code.append((off, a, b))
    else:
        opcode_same += 1
        # segment-encoded pointer? top byte is segment number
        if (a >> 24) < 0x20 and (b >> 24) < 0x20 and (a & 0xFFFFFF) and (b & 0xFFFFFF):
            segptr_diff += 1
        elif (a >> 24) in (0x80, 0x00) and (b >> 24) in (0x80, 0x00):
            vaddr_diff += 1

print("\ncode region [%X,%X): words=%d  differing=%d" % (CODE_START, CODE_END, (CODE_END-CODE_START)//4, n_diff_words))
print("  opcode identical (immediate/reloc change): %d" % opcode_same)
print("     of which segment-encoded pointer change: %d" % segptr_diff)
print("     of which 0x80xxxxxx vaddr change:        %d" % vaddr_diff)
print("  opcode CHANGED (real code edit): %d" % opcode_diff)

# --- 3) hunk list of real code edits, merged within 0x20 bytes ---
real_code.sort()
hunks = []
for off, a, b in real_code:
    if hunks and off - hunks[-1][1] <= 0x20:
        hunks[-1][1] = off + 4
        hunks[-1][2] += 1
    else:
        hunks.append([off, off + 4, 1])
print("\nreal-code edit hunks (merged, gap<=0x20): %d" % len(hunks))
for s, e, c in hunks[:80]:
    print("  ROM %06X-%06X (%3d bytes)  vaddr %08X" % (s, e, e - s, s + 0x80245000))

out = {
    "codeRegion": [CODE_START, CODE_END],
    "diffWords": n_diff_words,
    "opcodeSame": opcode_same,
    "opcodeDiff": opcode_diff,
    "segPtrChanges": segptr_diff,
    "vaddrChanges": vaddr_diff,
    "hunks": [{"romStart": s, "romEnd": e, "words": c, "vaddrStart": s + 0x80245000} for s, e, c in hunks],
}
with open(r"D:\b3313_102_decomp\out\b3313_code_patches.json", "w") as f:
    json.dump(out, f, indent=1)
print("\nwrote out/b3313_code_patches.json")
