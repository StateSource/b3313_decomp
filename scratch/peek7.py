import json, io

def head(o, n=1):
    if isinstance(o, dict):
        return {k: head(v, n) for k, v in list(o.items())[:8]}
    if isinstance(o, list):
        return [head(x, n) for x in o[:n]] + ["...len=%d" % len(o)]
    return o

def rd(p):
    with io.open(p, encoding="utf-8") as fh:
        return json.load(fh)

idx = rd("out/index.json")
print("index keys", list(idx.keys()))
print("course dirs", [(c["course"], c["dir"]) for c in idx["courses"]][:6])

m = rd("build/dlmap.json")
print("dlmap keys", list(m.keys()))
print("area rec", head(m["areas"][:1]))
print("dl rec", head(m["dls"][:1]))

d = rd("out/assets/dlists.json")
print("dlists keys", list(d.keys()))
print("dl rec", head(d["displayLists"][:1]))

inv = rd("out/assets/inventory.json")
print("inv keys", list(inv.keys()))
print("inv row", head(inv["textures"][:1]))

v = rd("out/assets/vertices/4_1.json")
print("vtx keys", list(v.keys()), "blob", v["blob"])
print("vtx table", {k: head(val, 1) for k, val in v["tables"][0].items()})

l = rd("out/assets/lights/4_1.json")
print("lights keys", list(l.keys()))
print("lights rec", head(l["lights"][:1]))

lv = rd("out/levels/04_C5/levels.json")
print("levels keys", list(lv.keys()), "areas keys", list(lv["areas"].keys()))
a0 = lv["areas"][sorted(lv["areas"].keys())[0]]
print("area rec keys", list(a0.keys()))
print("obj rec", head(a0["objects"][:1]))
