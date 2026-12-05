"""Inspect the 0x1A container records: which segments do they define, and what
does the referenced MIO0 block payload start with?"""
import os, json
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom(path=os.path.join(ROOT, "b3313v1.0.2 6150ce351a4b5263dfebff62.z64"))
j = json.load(open(os.path.join(ROOT, "out", "index.json"), encoding="utf-8"))
print("index keys:", list(j.keys()))

# gather mio0 records from levels.json
seen = {}
for d in sorted(os.listdir(os.path.join(ROOT, "out", "levels"))):
    p = os.path.join(ROOT, "out", "levels", d, "levels.json")
    if not os.path.exists(p):
        continue
    jj = json.load(open(p, encoding="utf-8"))
    for aid, a in jj["areas"].items():
        for m in a.get("mio0", []):
            seen[(m["segment"], m["start"], m["end"])] = (jj["course"], aid, m["offset"])
for k in sorted(seen):
    seg, s, e = k
    print("seg %02X  %08X..%08X (%d)  course %s area %s script %08X" %
          (seg, s, e, e - s, seen[k][0], seen[k][1], seen[k][2]))
    if rom.in_file(s) and s + 16 <= rom.size:
        print("     head:", rom.read(s, 16).hex(" "))
