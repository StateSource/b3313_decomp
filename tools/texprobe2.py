"""Probe texture geometry: cross-check SETTILESIZE dims against LOADBLOCK
length / SETTILE line, and per-area uniqueness."""
import sys, os, json, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom
import f3d as F

SIZB = {"4b": 0.5, "8b": 1, "16b": 2, "32b": 4}
SBITS = {"4b": 4, "8b": 8, "16b": 16, "32b": 32}


def gdxt(siz, width):
    b = width * SBITS[siz]
    return ((1 << 11) + b // 64 - 1) // (b // 64) if b > 64 else (1 << 11)


m = json.load(open("build/dlmap.json"))
rom = Rom()
A = {(a["course"], a["area"]): a for a in m["areas"]}
recs = []
for d in m["dls"]:
    a = A[tuple(d["area"])]
    lo, hi = a["row"][0], a["row"][1]
    segs = F.Segs({0x0E: (lo, hi)})
    _, cmds = F.disasm(rom, d["addr"], segs=segs)
    cur = None
    for c in cmds:
        if c["op"] == 0xFD:
            cur = {"area": [a["course"], a["area"]], "dl": d["addr"], "addr": c["addr"],
                   "off": c["off"], "file": c["file"], "layer": d["layer"],
                   **c["settimg"], "tiles": []}
        elif cur is not None and c["op"] == 0xF5:
            cur["tiles"].append(c["settile"])
        elif cur is not None and c["op"] == 0xF3:
            cur["lb"] = c["loadblock"]
        elif cur is not None and c["op"] == 0xF2:
            cur["ts"] = c["settilesize"]
            recs.append(cur)
            cur = None
print("records:", len(recs))
ok = collections.Counter()
dims = collections.Counter()
for t in recs:
    ts = t["ts"]
    w, h = ts["w"], ts["h"]
    bpp = SIZB[t["siz"]]
    nbytes = int(w * h * bpp)
    lb = t.get("lb")
    if lb:
        ok["lb_bytes==wh*bpp" if (lb["lrs"] + 1) * 8 == nbytes else "lb_bytes!=wh*bpp"] += 1
        ok["dxt==G_DXT" if lb["dxt"] == gdxt(t["siz"], w) else "dxt!=G_DXT"] += 1
    rt = next((x for x in t["tiles"] if x["tile"] == 0), None)
    if rt:
        ok["line*8==w*bpp" if rt["line"] * 8 == w * bpp else "line*8!=w*bpp"] += 1
        ok["rtfmt==imgfmt" if (rt["fmt"], rt["siz"]) == (t["fmt"], t["siz"]) else "rtfmt!=imgfmt"] += 1
    dims[(w, h)] += 1
print(dict(ok))
print("distinct dims:", len(dims))
for k, v in dims.most_common(20):
    print("   %dx%d x%d" % (k[0], k[1], v))
uniq = {}
for t in recs:
    uniq.setdefault((t["area"][0], t["area"][1], t["off"]), []).append(t)
print("unique per-area textures:", len(uniq))
g = collections.Counter()
for k, v in uniq.items():
    g[(v[0]["fmt"], v[0]["siz"])] += 1
print("unique fmt:", dict(g))
json.dump(recs, open("build/texrecs.json", "w"), indent=1)
print("wrote build/texrecs.json")
