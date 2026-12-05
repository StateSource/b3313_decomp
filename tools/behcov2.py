"""Coverage report for placed-object behavior names."""
import json, os, collections

ROOT = r"D:\b3313_102_decomp"
beh = json.load(open(os.path.join(ROOT, "ref", "BIFE", "BehaviorList.json"),
                     encoding="utf-8"))["BehaviorNames"]
by_addr = {e["Behavior"]: e["Name"] for e in beh}
cfg = json.load(open(os.path.join(ROOT, "ref", "silved.config"), encoding="utf-8"))
bank = {b["BankAddress"]: b["Name"] for b in
        cfg["GlobalBehaviorBank"]["BehaviorConfigs"] if b.get("Name")}
print("BehaviorList entries: %d   silved named bank entries: %d"
      % (len(beh), len(bank)))

cnt = collections.Counter()
tot = named = 0
for d in sorted(os.listdir(os.path.join(ROOT, "out", "levels"))):
    p = os.path.join(ROOT, "out", "levels", d, "levels.json")
    if not os.path.exists(p):
        continue
    j = json.load(open(p, encoding="utf-8"))
    for a in j["areas"].values():
        for o in a.get("objects", []):
            tot += 1
            if o.get("name"):
                named += 1
            else:
                cnt[o.get("behavior")] += 1
print("objects: %d  named: %d  unnamed: %d" % (tot, named, tot - named))
print("distinct unnamed behaviors: %d" % len(cnt))
inbank = sum(v for k, v in cnt.items() if k in bank)
print("unnamed-but-in-silved-bank: %d" % inbank)
for b, n in cnt.most_common(30):
    print("  %08X x%-5d silved=%r" % (b, n, bank.get(b)))
