"""Inspect ref/silved.config (the devs' level/object-bank config dump)."""
import json
import sys

d = json.load(open(r"D:\b3313_102_decomp\ref\silved.config", encoding="utf-8"))
print("top keys:", list(d.keys()))
for k, v in d.items():
    if isinstance(v, dict):
        print("  %-28s dict(%d) keys[:8]=%s" % (k, len(v), list(v.keys())[:8]))
    elif isinstance(v, list):
        print("  %-28s list(%d)" % (k, len(v)))
    else:
        print("  %-28s %r" % (k, v))

lc = d.get("LevelConfigs") or {}
print("\nLevelConfigs: %d entries" % len(lc))
for cid, cfg in sorted(lc.items(), key=lambda x: int(x[0])):
    lob = cfg.get("LocalObjectBank") or {}
    objs = lob.get("CustomObjectConfigs") or {}
    print("  course %-3s name=%-16s localBank=%-5s objects=%-4d keys=%s"
          % (cid, cfg.get("LevelName"), cfg.get("EnableLocalObjectBank"),
             len(objs), [k for k in cfg if k not in
                         ("LevelName", "LocalObjectBank",
                          "EnableLocalObjectBank", "$id")]))
