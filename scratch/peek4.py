import json

d = json.load(open("out/assets/dlists.json"))["displayLists"]
print("dlists.json n=%d" % len(d))
for r in d[:2]:
    print("  ", r)

m = json.load(open("build/dlmap.json"))
areas = {(a["course"], a["area"]): a for a in m["areas"]}
print("area 4/1:", areas[(4, 1)])
print("dlmap dl recs for 4/1:", [x for x in m["dls"] if tuple(x["area"]) == (4, 1)])

v = json.load(open("out/assets/vertices/4_1.json"))
print("vert keys", list(v.keys()), "blob", v["blob"], "ntab", len(v["tables"]))
t = v["tables"][0]
print("  tab keys", list(t.keys()), "segOff", t["segOff"], "file", t["file"], "count", t["count"])
print("  v0", t["verts"][0])

l = json.load(open("out/assets/lights/4_1.json"))
print("light keys", list(l.keys()), "n", len(l["lights"]))
print("  l0", l["lights"][0])

inv = json.load(open("out/assets/inventory.json"))["textures"]
print("inv n", len(inv))
for r in inv[:2]:
    print("  ", r)

idx = json.load(open("out/index.json"))
print("idx keys", list(idx.keys()), "rom", idx["rom"])
print("courses[:2]", idx["courses"][:2])

lv = json.load(open("out/levels/04_C5/levels.json"))
print("levels.json type", type(lv), list(lv.keys())[:12] if isinstance(lv, dict) else len(lv))
