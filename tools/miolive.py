"""Locate the LIVE copy of each MIO0 container payload.

Every container's payload was found (in `mioana.py`) to occur verbatim at other
ROM offsets.  This tool searches for the FULL payload of each container, reports
every match, and cross-references the matches against the segment map and the
walker's per-area blob / geometry ranges so we learn what the data is used for.
"""
import json
import os

from rom import Rom

WALK = "build/walk.json"
OUT = "out/assets/mio0"


def main():
    r = Rom()
    w = json.load(open(WALK, encoding="utf-8"))
    segs = {int(k, 16): (v["start"], v["end"]) for k, v in w["segments"].items()}

    # collect every range the walker knows about, tagged
    ranges = []
    for cid, c in w["courses"].items():
        for a in c["areas"].values():
            for key in ("geo", "collision", "fast3D", "terrain"):
                v = a.get(key)
                if isinstance(v, dict) and isinstance(v.get("start"), int) \
                        and isinstance(v.get("end"), int):
                    ranges.append((v["start"], v["end"], cid, c["name"],
                                   a["area"], key))
            for key in ("mio0",):
                for v in a.get(key) or []:
                    ranges.append((v["start"], v["end"], cid, c["name"],
                                   a["area"], key))
    for k, (s, e) in segs.items():
        ranges.append((s, e, "-", "segment %02X" % k, "-", "segment"))

    conts = json.load(open(os.path.join(OUT, "containers.json"),
                           encoding="utf-8"))
    live = []
    print("=== full-payload matches ===")
    for i, c in enumerate(conts):
        p, size, B = c["start"], c["size"], c["B"]
        pay = r.read(p + B, size)
        locs, off = [], 0
        while True:
            q = r.data.find(pay, off)
            if q < 0:
                break
            locs.append(q)
            off = q + 1
        self_loc = p + B
        others = [q for q in locs if q != self_loc]
        print("\n[%02d] container %08X size %06X: %d match(es)"
              % (i, p, size, len(locs)))
        for q in others[:12]:
            hits = [t for t in ranges if t[0] <= q < t[1]]
            tag = ("; ".join("%s %08X..%08X" % (t[5], t[0], t[1])
                             + (" [%s/%s a%s]" % (t[2], t[3], t[4])
                                if t[2] != "-" else "")
                             for t in hits[:3]) or "UNATTRIBUTED")
            print("   live %08X (delta %+08X) -> %s" % (q, q - self_loc, tag))
        if others:
            live.append({"container": p, "size": size, "self": self_loc,
                         "live": others})
    json.dump(live, open(os.path.join(OUT, "live_copies.json"), "w"), indent=1)
    print("\nwrote %s" % os.path.join(OUT, "live_copies.json"))


main()
