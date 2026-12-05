"""Probe: resolve every G_SETTIMG / G_VTX reference in each area's display
lists against that area's seg-0x19 asset-blob bounds (row[0]..row[1]) and
report how many land in range."""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom
import f3d as F

m = json.load(open("build/dlmap.json"))
rom = Rom()
A = {(a["course"], a["area"]): a for a in m["areas"]}
stat = collections.Counter()
sizes = collections.Counter()
fmts = collections.Counter()
for d in m["dls"]:
    a = A[tuple(d["area"])]
    lo, hi = a["row"][0], a["row"][1]
    if not (0 <= lo < hi <= rom.size):
        stat["badblob"] += 1
        continue
    segs = F.Segs({0x0E: (lo, hi)})
    _, cmds = F.disasm(rom, d["addr"], segs=segs)
    stat["cmds"] += len(cmds)
    for c in cmds:
        if c["op"] in (0x04, 0xFD, 0x03):
            k = "img" if c["op"] == 0xFD else ("vtx" if c["op"] == 0x04 else "light")
            if c.get("file") is not None and lo <= c["file"] < hi:
                stat[k + "_in"] += 1
                if k == "img":
                    fmts[(c["settimg"]["fmt"], c["settimg"]["siz"])] += 1
            else:
                stat[k + "_out"] += 1
print(dict(stat))
print("img fmt:", dict(fmts))
