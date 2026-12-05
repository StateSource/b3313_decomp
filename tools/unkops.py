"""Print samples + length histograms for the still-unknown level-script ops."""
import json, os
ROOT = r"D:\b3313_102_decomp"
j = json.load(open(os.path.join(ROOT, "out", "index.json"), encoding="utf-8"))
for op, v in j["unknownOps"].items():
    print("%s  count=%d lens=%s" % (op, v["count"], v["lens"]))
    for s in v["samples"]:
        print("     %08X  %s" % (s["head"], s["raw"]))
