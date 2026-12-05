"""Stats + texture-reference harvest over the 852 resolved display lists,
using the correct F3DEX table."""
import collections, json, sys
sys.path.insert(0, "tools")
from rom import Rom
import f3dex as F

r = Rom()
addrs = [int(x, 16) for x in open("build/fast3d.txt").read().split()]

hist = collections.Counter()
term = collections.Counter()
segs = collections.Counter()
bad = []
all_cmds = []
for a in addrs:
    lines, cmds = F.disasm(r, a)
    for c in cmds:
        hist[c["name"]] += 1
        if c["op"] in (0xFD, 0x03, 0x01, 0x06):
            segs[c.get("seg", -1)] += 1
    term[cmds[-1]["name"] if cmds else "<none>"] += 1
    all_cmds.append((a, cmds))

print("lists:", len(addrs))
print("terminators:", dict(term))
print("\nopcode histogram:")
for k, v in hist.most_common():
    print("   %-24s %d" % (k, v))
print("\nsegment numbers used by SETTIMG/MOVEMEM/MTX/DL:")
for s, c in sorted(segs.items()):
    print("   seg %02X  %d" % (s, c))

# texture refs: SETTIMG paired with the following SETTILE / LOADBLOCK / SETTILESIZE
refs = []
for a, cmds in all_cmds:
    cur = None
    for c in cmds:
        if c["op"] == 0xFD:
            cur = dict(dl=a, addr=c["addr"], seg=c["seg"], off=c["off"], **c["img"])
        elif cur is not None and c["op"] == 0xF5:
            cur["tile"] = c["tile"]
        elif cur is not None and c["op"] == 0xF2:
            cur["ts"] = c["ts"]
            refs.append(cur)
            cur = None
        elif cur is not None and c["op"] == 0xF3:
            cur["lb"] = c["lb"]
print("\ntexture refs (SETTIMG..SETTILE..SETTILESIZE):", len(refs))
uniq = {}
for t in refs:
    k = (t["seg"], t["off"])
    uniq.setdefault(k, []).append(t)
print("unique (seg,off):", len(uniq))
fmtc = collections.Counter((t["fmt"], t["siz"]) for t in refs)
print("fmt/siz:", dict(fmtc))
segc = collections.Counter(t["seg"] for t in refs)
print("seg:", dict(segc))
json.dump(refs, open("build/texrefs.json", "w"), indent=1)
print("wrote build/texrefs.json")
