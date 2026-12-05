import json
from collections import defaultdict

man = json.load(open("out/b3313_code_manifest.json", encoding="utf-8"))
funcs = json.load(open("out/b3313_code_funcs.json", encoding="utf-8"))

# Prefer the per-function rollup if it carries object names.
print("manifest keys:", list(man)[:8] if isinstance(man, dict) else "list")
if isinstance(man, dict):
    for k, v in man.items():
        if isinstance(v, list) and v:
            print(" ", k, len(v), "sample:", json.dumps(v[0])[:300])
            break
print("funcs type:", type(funcs).__name__,
      len(funcs) if hasattr(funcs, "__len__") else "")
if isinstance(funcs, list) and funcs:
    print("func sample:", json.dumps(funcs[0])[:400])
elif isinstance(funcs, dict):
    print("func keys:", list(funcs)[:10])
