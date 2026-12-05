"""Raw opcode histogram over the resolved display lists, to identify the GBI."""
import collections, sys
sys.path.insert(0, "tools")
from rom import Rom

r = Rom()
addrs = [int(x, 16) for x in open("build/fast3d.txt").read().split()]

# Walk with a *neutral* 8-byte stride, only counting opcodes that look valid,
# and separately try both GBI variants' variable-length rules.
F3D_OPS = set(range(0x00, 0x08)) | set(range(0xB0, 0xC1)) | set(range(0xE0, 0x100))
F3DEX2_OPS = set(range(0x00, 0x09)) | set(range(0xB3, 0xC1)) | set(range(0xD3, 0x100))

for label, ops in (("F3D/F3DEX", F3D_OPS), ("F3DEX2", F3DEX2_OPS)):
    h = collections.Counter()
    ok = 0
    for a in addrs:
        n = 0
        good = True
        while n < 40000:
            if not (0 <= a < r.size - 7):
                good = False
                break
            w0 = r.u32(a)
            op = w0 >> 24
            if op not in ops:
                good = False
                break
            h[op] += 1
            if op == 0x04:                       # F3D/F3DEX G_VTX
                a += 8 + 16 * (((w0 >> 20) & 0x1F) + 1)
            elif op == 0x01 and label == "F3DEX2":  # F3DEX2 G_VTX
                a += 8 + 16 * (((w0 >> 20) & 0x1F) + 1)
            else:
                a += 8
            n += 1
            if op in (0xB8, 0xDF):
                break
        if good:
            ok += 1
    print("=== %s: %d/%d lists fully parsed, %d distinct opcodes, %d cmds"
          % (label, ok, len(addrs), len(h), sum(h.values())))
    for op, c in sorted(h.items()):
        print("   %02X  %d" % (op, c))
    print()
