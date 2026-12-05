"""Disassemble the 852 resolved fast3D display lists; report opcode histogram,
terminator coverage, and collect texture references."""
import json, collections, sys
sys.path.insert(0, "tools")
from rom import Rom
import f3dex2 as F

r = Rom()
addrs = [int(x, 16) for x in open("build/fast3d.txt").read().split()]
print("lists:", len(addrs))

hist = collections.Counter()
term = collections.Counter()
bad_first = []
lens = []
unknown_start = collections.Counter()

for a in addrs:
    w0 = r.u32(a)
    op = w0 >> 24
    if op not in F.G_OK:
        bad_first.append((a, op))
        continue
    lines, cmds, nb = F.disasm(r, a, None, max_cmds=40000)
    lens.append(nb)
    for c in cmds:
        hist[c["name"]] += 1
    last = cmds[-1]["name"] if cmds else "<none>"
    term[last] += 1

print("bad first opcode:", len(bad_first))
for a, op in bad_first[:10]:
    print("   %08X  %02X" % (a, op))
print("\nbytes per list: min %d  max %d  total %d" % (min(lens), max(lens), sum(lens)))
print("\nterminators:")
for k, v in term.most_common():
    print("   %-24s %d" % (k, v))
print("\ntop opcodes:")
for k, v in hist.most_common(40):
    print("   %-24s %d" % (k, v))
