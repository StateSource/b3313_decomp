import json
from collections import defaultdict

d = json.load(open("out/b3313_code_funcs.json"))
per = defaultdict(lambda: [0, 0])
for h in d["hunks"]:
    k = (h["segment"], h.get("object"))
    per[k][0] += h["len"]
    per[k][1] += 1

for seg in (".main", ".engine", ".goddard"):
    tot = sum(v[0] for k, v in per.items() if k[0] == seg)
    print(seg, tot, "bytes")

for seg in (".goddard", ".engine"):
    print("\n%s objects:" % seg)
    for k, v in sorted(per.items(), key=lambda x: -x[1][0]):
        if k[0] == seg:
            print("  %6d %3d  %s" % (v[0], v[1], k[1]))
