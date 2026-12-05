"""Locate the per-course stub table and map course-id -> course script body.

A stub is a 16-byte `0x00` record (define segment + jump) followed by a 4-byte
`0x07` return, i.e. 20 bytes per course:

    00 10 00 <seg> | u32 bodyStart | u32 bodyEnd | <seg> | u24 jumpOff
    07 04 00 00

Every `0x0C` course-select record in the main bank jumps to one of these stubs,
which defines the course's own script body as a segment and enters it.
"""
import json
import re

from rom import Rom

STUB_RE = re.compile(rb"\x00\x10\x00(.)((?:[\s\S]){4})((?:[\s\S]){4})\1((?:[\s\S]){3})\x07\x04\x00\x00")


def stub_info(r, h):
    b = r.read(h, 20)
    return {
        "addr": h,
        "seg": b[3],
        "start": int.from_bytes(b[4:8], "big"),
        "end": int.from_bytes(b[8:12], "big"),
        "jseg": b[12],
        "off": int.from_bytes(b[13:16], "big"),
        "raw": b,
    }


def main():
    r = Rom()
    lo, hi = 0x2AB000, 0x2AD200
    hits = [m.start() for m in STUB_RE.finditer(r.data, lo, hi)]
    print("stub candidates in %08X..%08X: %d" % (lo, hi, len(hits)))
    for h in hits:
        s = stub_info(r, h)
        print("  %08X  seg %02X  body %08X..%08X (len %X)  jump seg %02X + %X"
              % (s["addr"], s["seg"], s["start"], s["end"],
                 s["end"] - s["start"], s["jseg"], s["off"]))
    if not hits:
        return

    runs = []
    cur = [hits[0]]
    for a, b in zip(hits, hits[1:]):
        if b - a == 20:
            cur.append(b)
        else:
            runs.append(cur)
            cur = [b]
    runs.append(cur)
    for run in runs:
        print("run %08X..%08X  n=%d" % (run[0], run[-1] + 20, len(run)))

    W = json.load(open("build/walk.json"))
    segs = {int(k, 16): (v["start"], v["end"]) for k, v in W["segments"].items()}
    rows = []
    for cid, c in sorted(W["courses"].items()):
        for head in c.get("scripts", []):
            b = r.read(head, 12)
            jseg = b[8]
            off = int.from_bytes(b[9:12], "big")
            rows.append((int(cid), head, jseg, off, segs[jseg][0] + off))
    rows.sort()
    hitmap = {h: stub_info(r, h) for h in hits}
    print("\ncourse-select records (from walk.json):")
    for cid, head, jseg, off, tgt in rows:
        s = hitmap.get(tgt)
        if s:
            print("  course %3d  rec %08X  -> stub %08X  body %08X..%08X (len %X)"
                  % (cid, head, tgt, s["start"], s["end"], s["end"] - s["start"]))
        else:
            print("  course %3d  rec %08X  -> seg %02X + %05X = %08X  NO STUB"
                  % (cid, head, jseg, off, tgt))

    seg = rows[0][2]
    bases = {tgt - off for _, _, _, off, tgt in rows}
    print("\nseg-%02X base implied by course-select records: %s"
          % (seg, [hex(x) for x in bases]))
    print("walk.json seg-%02X base: %08X" % (seg, segs[seg][0]))
    if len(bases) == 1:
        print("=> consistent; delta %+X" % (bases.pop() - segs[seg][0]))

    tab = [stub_info(r, h) for h in hits]
    for t in tab:
        t["raw"] = t["raw"].hex(" ")
    json.dump(tab, open("build/stubs.json", "w"), indent=1)
    print("\nwrote build/stubs.json (%d entries)" % len(tab))


main()
