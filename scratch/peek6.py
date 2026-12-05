import json
lv = json.load(open("out/levels/04_C5/levels.json"))
print("areas type", type(lv["areas"]))
ks = list(lv["areas"].keys()) if isinstance(lv["areas"], dict) else None
print("keys", ks[:6] if ks else len(lv["areas"]))
a = lv["areas"][ks[1]] if ks else lv["areas"][1]
print("area keys", list(a.keys()))
for k, v in a.items():
    if isinstance(v, list):
        print(k, "list n=%d" % len(v), (v[0] if v else None))
    elif isinstance(v, dict):
        print(k, "dict", list(v.keys()))
    else:
        print(k, "=", v)
