#!/usr/bin/env python3
"""Engine-identification report: how B3313's code relates to stock US.

Reads the IPS manifest (out/b3313_code_manifest.json) and, when present, the
annotated worklist (out/b3313_code_funcs.json).  Run `make patch` first.

Usage: python tools/engine_report.py [manifest] [funcs.json]
"""
import json
import os
import sys

sys.path.insert(0, "tools")
import code_patch as cp  # noqa: E402

MAN = "out/b3313_code_manifest.json"
FUNCS = "out/b3313_code_funcs.json"


def main(argv=None):
    a = argv if argv is not None else sys.argv[1:]
    man_path = a[0] if len(a) > 0 else MAN
    funcs_path = a[1] if len(a) > 1 else FUNCS

    man = json.load(open(man_path))
    span = sum(e - s for s, e in man["ranges"])
    print("engine: stock US SM64 code + in-place patches")
    print("  base        %s  sha1 %s" % (man["base"], man["baseSha1"]))
    print("  target      %s  sha1 %s" % (man["target"], man["targetSha1"]))
    print("  segments    %s" % ", ".join(
        "%s [%x,%x)" % (s["name"], s["romStart"], s["romEnd"])
        for s in man["segments"]))
    print("  patched     %d runs, %d of %d bytes (%.2f%%)"
          % (man["runs"], man["patchedBytes"], span,
             100.0 * man["patchedBytes"] / span))
    print("  ips         out/b3313_code.ips")

    if not os.path.exists(funcs_path):
        print("\n  worklist    run `make patchmap` (needs the matching build's "
              "linker map)")
        return 0

    d = json.load(open(funcs_path))
    unmapped = sum(1 for h in d["hunks"] if not h.get("object"))
    per_seg = {}
    for h in d["hunks"]:
        e = per_seg.setdefault(h["segment"], {"bytes": 0, "hunks": 0})
        e["bytes"] += h["len"]
        e["hunks"] += 1
    print("\n  worklist    %s" % funcs_path)
    print("    hunks     %d   unmapped %d" % (len(d["hunks"]), unmapped))
    print("    functions %d   objects %d" % (len(d["functions"]),
                                             len(d["objects"])))
    for s in d["segments"]:
        if s["name"] in per_seg:
            e = per_seg[s["name"]]
            print("    %-9s %7d bytes in %3d hunks" % (s["name"], e["bytes"],
                                                       e["hunks"]))
    print("\n  top objects by patched bytes:")
    for e in d["objects"][:10]:
        print("    %7d  %5d code %5d data  %s"
              % (e["bytes"], e["code"], e["data"], e["object"]))
    print("\n  top functions by patched bytes:")
    for e in d["functions"][:10]:
        print("    %7d  %s  (%s)" % (e["bytes"], e["function"],
                                     e["object"].split("/")[-1]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
