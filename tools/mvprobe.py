"""Tabulate every G_MOVEMEM in the ROM's display lists: len, index, target offset."""
import json, collections
from rom import Rom
from f3d import Segs, disasm, SHORT

rom = Rom()
dm = json.load(open("build/dlmap.json"))
areas = {(a["course"], a["area"]): a for a in dm["areas"]}

rows = collections.Counter()
by_off = collections.defaultdict(list)
for d in dm["dls"]:
    key = tuple(d["area"])
    a = areas[key]
    segs = Segs({0x0E: (a["row"][0], a["row"][1])})
    lines, cmds = disasm(rom, d["addr"], segs=segs)
    for c in cmds:
        if c["op"] != 0x03:
            continue
        mv = c.get("movemem") or {}
        off = c.get("off")
        rows[(mv.get("size"), mv.get("index"), off)] += 1
        by_off[off].append((mv.get("size"), mv.get("index"), key, d["addr"]))

print("distinct (len,index,off):", len(rows))
for (ln, ix, off), n in sorted(rows.items(), key=lambda kv: -kv[1])[:40]:
    print("  len=%-4s idx=%-4s off=%s  n=%d" % (ln, ix, hex(off) if off is not None else "?", n))

print("\noffsets seen:", sorted(hex(o) for o in by_off))
# dump the bytes each distinct offset points at, for 3 areas
for off in sorted(by_off):
    print("\n== offset %s (%d uses)" % (hex(off), len(by_off[off])))
    for (ln, ix, key, addr) in by_off[off][:3]:
        blob = areas[key]["row"][0]
        b = rom.read(blob + off, 24)
        print("  area %s len=%s idx=%s blob=%06X:" % (key, ln, ix, blob),
              " ".join("%02X" % x for x in b))
