"""Prove the patch model: stock US baserom + code-region patch == B3313 code bytes.

Emits an IPS patch covering ONLY the code region, applies it back, and asserts
byte equality. Also reports how much of the rest of the ROM is shared.
"""
import hashlib
import json
import os

STOCK = r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64"
B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"
OUT_DIR = r"D:\b3313_102_decomp\out"
CODE_START, CODE_END = 0x1000, 0x109000

stock = open(STOCK, "rb").read()
hack = open(B3313, "rb").read()

# ---- collect differing byte runs inside the code region -------------------
runs = []
i = CODE_START
n = min(CODE_END, len(stock), len(hack))
while i < n:
    if stock[i] != hack[i]:
        j = i
        while j < n and stock[j] != hack[j]:
            j += 1
        runs.append([i, j])
        i = j
    else:
        i += 1

# merge runs separated by a small gap (fewer equal bytes than the edit itself)
merged = []
for r in runs:
    if merged and r[0] - merged[-1][1] <= 8:
        merged[-1][1] = r[1]
    else:
        merged.append(r)

print(f"raw runs: {len(runs)}  merged runs: {len(merged)}")
tot = sum(r[1] - r[0] for r in merged)
print(f"patched bytes in [{CODE_START:#x},{CODE_END:#x}): {tot} ({tot/(CODE_END-CODE_START)*100:.2f}%)")

# ---- build IPS -------------------------------------------------------------
def build_ips(patches):
    out = bytearray(b"PATCH")
    for off, data in patches:
        if len(data) >= 0x10000:
            raise ValueError("record too long")
        out += off.to_bytes(3, "big")
        out += len(data).to_bytes(2, "big")
        out += data
    out += b"EOF"
    return bytes(out)

patches = [(r[0], hack[r[0]:r[1]]) for r in merged]
ips = build_ips(patches)
os.makedirs(OUT_DIR, exist_ok=True)
ips_path = os.path.join(OUT_DIR, "b3313_code.ips")
open(ips_path, "wb").write(ips)
print(f"wrote {ips_path} ({len(ips)} bytes)")

# ---- apply IPS to stock, compare ------------------------------------------
def apply_ips(base, patch):
    assert patch[:5] == b"PATCH"
    out = bytearray(base)
    p = 5
    while p < len(patch):
        if patch[p:p + 3] == b"EOF":
            break
        off = int.from_bytes(patch[p:p + 3], "big")
        ln = int.from_bytes(patch[p + 3:p + 5], "big")
        p += 5
        if ln == 0:  # RLE record
            ln = int.from_bytes(patch[p:p + 2], "big")
            p += 2
            out[off:off + ln] = patch[p:p + 1] * ln
            p += 1
        else:
            out[off:off + ln] = patch[p:p + ln]
            p += ln
    return bytes(out)

patched = apply_ips(stock, ips)
seg_stock = stock[CODE_START:CODE_END]
seg_hack = hack[CODE_START:CODE_END]
seg_patched = patched[CODE_START:CODE_END]
print("stock code sha1   :", hashlib.sha1(seg_stock).hexdigest())
print("b3313 code sha1   :", hashlib.sha1(seg_hack).hexdigest())
print("patched code sha1 :", hashlib.sha1(seg_patched).hexdigest())
print("MATCH:", seg_patched == seg_hack)

# whole-ROM sanity: how many bytes outside code are identical
same = sum(1 for a, b in zip(stock, hack) if a == b)
print(f"\nwhole-ROM identical bytes: {same} / {min(len(stock), len(hack))} "
      f"({same/min(len(stock),len(hack))*100:.2f}%)")

# header region 0x0-0x1000 diff count
hdr = sum(1 for a, b in zip(stock[:CODE_START], hack[:CODE_START]) if a != b)
print(f"header [0,{CODE_START}) differing bytes: {hdr}")

# JSON manifest of the hunks (vaddr = rom + 0x80245000)
manifest = {
    "base": "baserom.us.z64",
    "baseSha1": hashlib.sha1(stock).hexdigest(),
    "target": os.path.basename(B3313),
    "codeRegion": [CODE_START, CODE_END],
    "vaddrBias": 0x80245000,
    "runs": len(merged),
    "patchedBytes": tot,
    "hunks": [
        {"romStart": r[0], "romEnd": r[1], "len": r[1] - r[0],
         "vaddrStart": r[0] + 0x80245000}
        for r in merged
    ],
}
mpath = os.path.join(OUT_DIR, "b3313_code_ips_manifest.json")
json.dump(manifest, open(mpath, "w"), indent=1)
print("wrote", mpath)
