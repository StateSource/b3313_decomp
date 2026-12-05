"""Dump the interesting parts of ref/silved.config: music sequences, object
banks, behavior bank, asm bank."""
import json

d = json.load(open(r"D:\b3313_102_decomp\ref\silved.config", encoding="utf-8"))


def show(o, depth=0, maxd=4, prefix=""):
    pad = "  " * depth
    if isinstance(o, dict):
        for k, v in o.items():
            if k == "$id":
                continue
            if isinstance(v, (dict, list)):
                n = len(v)
                print("%s%s: %s(%d)" % (pad, k, type(v).__name__, n))
                if depth < maxd:
                    show(v, depth + 1, maxd)
            else:
                print("%s%s: %r" % (pad, k, v))
    elif isinstance(o, list):
        for i, v in enumerate(o[:6]):
            if isinstance(v, (dict, list)):
                print("%s[%d] %s(%d)" % (pad, i, type(v).__name__, len(v)))
                if depth < maxd:
                    show(v, depth + 1, maxd)
            else:
                print("%s[%d]: %r" % (pad, i, v))
        if len(o) > 6:
            print("%s... (%d more)" % (pad, len(o) - 6))


print("=== MusicConfig ===")
show(d["MusicConfig"], maxd=3)
print("\n=== GlobalCustomAsmBank ===")
show(d["GlobalCustomAsmBank"], maxd=2)
print("\n=== GlobalBehaviorBank (head) ===")
show({k: v for k, v in d["GlobalBehaviorBank"].items() if k != "BehaviorConfigs"},
     maxd=2)
bc = d["GlobalBehaviorBank"].get("BehaviorConfigs")
print("BehaviorConfigs: %s" % type(bc).__name__, len(bc) if bc else 0)
if isinstance(bc, list) and bc:
    show(bc[:3], maxd=3)
elif isinstance(bc, dict):
    show(dict(list(bc.items())[:3]), maxd=3)

print("\n=== GlobalObjectBankConfig (head) ===")
goc = d["GlobalObjectBankConfig"]["CustomObjectConfigs"]
print("count:", len(goc))
show(dict(list(goc.items())[:3]), maxd=3)

print("\n=== GlobalObjectBank ===")
show(d["GlobalObjectBank"], maxd=3)

print("\n=== ObjectBankInfoData ===")
show(d["ObjectBankInfoData"], maxd=4)

print("\n=== CollisionBaseConfig ===")
show(d["CollisionBaseConfig"], maxd=3)

print("\n=== LevelConfigs[24] (biggest local bank) ===")
show(d["LevelConfigs"]["24"], maxd=3)
