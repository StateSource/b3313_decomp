import json, io, sys, os
sys.path.insert(0, "tools")
import f3d
from rom import Rom

def rd(p):
    with io.open(p, encoding="utf-8") as fh:
        return json.load(fh)

inv = rd("out/assets/inventory.json")
dups = [r for r in inv["textures"] if r.get("dup_of")]
print("dup rows", len(dups))
print("dup_of sample", [d["dup_of"] for d in dups[:5]])
print("dup row sample", dups[0])
uniq = [r for r in inv["textures"] if not r.get("dup_of")]
print("unique", len(uniq))
# do dup_of point at a unique row name?
names = {r["name"] for r in uniq}
print("dup_of in unique names:", sum(1 for d in dups if d["dup_of"] in names))

m = rd("build/dlmap.json")
areas = {(a["course"], a["area"]): a for a in m["areas"]}
a = areas[(4, 1)]
print("row", a["row"], "segs0E", a["segs"]["0E"], "seg19", a["seg19"])

rom = Rom()
lines, cmds = f3d.disasm(rom, 0x01CBA640, segs={0x0E: (a["row"][0], a["row"][1])})
print("ncmds", len(cmds))
for c in cmds[:12]:
    print(c["name"], "%08X %08X" % (c["w0"], c["w1"]), {k: v for k, v in c.items() if k not in ("addr", "op", "w0", "w1", "name")})
