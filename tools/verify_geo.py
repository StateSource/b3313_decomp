"""Cross-check out/index.json fast3D refs + blob rows against build/dlmap.json."""
import json

dm = json.load(open("build/dlmap.json"))
areas = {(a["course"], a["area"]): a for a in dm["areas"]}
want = {}
for d in dm["dls"]:
    want.setdefault(tuple(d["area"]), []).append(d["addr"])

idx = json.load(open("out/index.json"))
got = {}
for f in idx["fast3D"]:
    got.setdefault(tuple(f["area"]), []).append(f["addr"])

bad_addr = [k for k in set(want) | set(got)
            if sorted(want.get(k, [])) != sorted(got.get(k, []))]
print("areas with dls: dlmap %d  export %d   address mismatches: %d"
      % (len(want), len(got), len(bad_addr)))
for k in bad_addr[:5]:
    print("  ", k, sorted(want.get(k, []))[:4], sorted(got.get(k, []))[:4])

bad_blob = 0
nb = 0
for c in idx["courses"]:
    for a in c["areas"]:
        key = (c["course"], a["area"])
        ref = areas.get(key)
        if not ref:
            print("  missing in dlmap:", key)
            continue
        nb += 1
        if tuple((a.get("blob") or [])[:2]) != tuple(ref["row"][:2]):
            bad_blob += 1
            if bad_blob < 5:
                print("  blob mismatch", key, a.get("blob"), ref["row"])
print("areas compared: %d   blob mismatches: %d" % (nb, bad_blob))
