"""Find every level-script bank head in the ROM.

A script bank opens by defining a segment slot to its *own* byte range: an
`00`/`01` record `op 10 00 <seg> | u32 start | u32 end | ...` where the record's
own address lies inside [start, end).  That self-reference is what makes a bank
relocatable, and it is the only reliable way to enumerate them, because the game
reaches most banks through computed offsets rather than stored pointers.
"""
import json
import re
import sys

from rom import Rom

DEF_RE = re.compile(rb"([\x00\x01])\x10\x00((?:[\s\S]))((?:[\s\S]){4})((?:[\s\S]){4})")


def n(b):
    return int.from_bytes(b, "big")


def main():
    r = Rom()
    heads = []
    for m in DEF_RE.finditer(r.data):
        p = m.start()
        op, seg = m.group(1)[0], m.group(2)[0]
        start, end = n(m.group(3)), n(m.group(4))
        if not (0 < start < end <= r.size):
            continue
        if not (start <= p < end):
            continue
        if (end - start) % 4 or (end - start) < 0x40 or (end - start) > 0x100000:
            continue
        ln = r.u8(p + 1)
        heads.append({"addr": p, "op": op, "seg": seg, "start": start, "end": end,
                      "jump": n(r.read(p + 13, 3)) if ln >= 16 else None})

    heads.sort(key=lambda h: (h["start"], h["addr"]))
    print("self-referential segment-definition records: %d" % len(heads))
    exts = {}
    for h in heads:
        exts.setdefault((h["seg"], h["start"], h["end"]), []).append(h)
    print("distinct (seg, extent): %d\n" % len(exts))
    for (seg, start, end), hs in sorted(exts.items(), key=lambda kv: kv[0][1]):
        print("seg %02X  %08X..%08X (%06X)  decls %s"
              % (seg, start, end, end - start,
                 " ".join("%08X(op%02X%s)" % (h["addr"], h["op"],
                                              "+%X" % h["jump"] if h["jump"] is not None else "")
                          for h in hs)))

    with open("build/bankheads.json", "w") as f:
        json.dump(heads, f, indent=1)
    print("\nwrote build/bankheads.json")


main()
