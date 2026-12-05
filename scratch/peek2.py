import json
d = json.load(open("build/dlmap.json", encoding="utf-8"))
print(type(d), list(d.keys()))
a = d["areas"]
print(type(a), len(a))
print(json.dumps(a[0], indent=1)[:900])
print("dls", type(d["dls"]), len(d["dls"]))
print(json.dumps(d["dls"][0], indent=1)[:400])
i = json.load(open("out/index.json", encoding="utf-8"))
print(i["rom"])
print([c["dir"] for c in i["courses"]][:6])
print({kk: vv for kk, vv in i["courses"][0].items() if kk != "areas"})
