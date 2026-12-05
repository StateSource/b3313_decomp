import json
d = json.load(open("build/dlmap.json", encoding="utf-8"))
for k, v in list(d["areas"].items())[:3]:
    print(k, {kk: vv for kk, vv in v.items() if kk != "segs"}, v["segs"])
i = json.load(open("out/index.json", encoding="utf-8"))
print(i["rom"])
print([c["dir"] for c in i["courses"]][:6])
print({kk: vv for kk, vv in i["courses"][0].items() if kk != "areas"})
