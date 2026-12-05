import json
lv = json.load(open("out/levels/04_C5/levels.json"))
a = lv["areas"][1]
print("area keys", list(a.keys()))
for k, v in a.items():
    if isinstance(v, list):
        print(k, "list n=%d" % len(v), (v[0] if v else None))
    else:
        print(k, "=", v if not isinstance(v, (dict,)) else list(v.keys()))
