"""Enumerate every segment-0x14 script bank in the ROM.

B3313 reuses segment slot 0x14 for a family of "star select" script banks.  Each
bank opens with an `01 10 00 14 | start | end | 14 | u24 off` record that points
the slot at its own byte range, carries its own `0x17` segment map and `0x1A`
container records, has its own `0x0C` course-select table (course ids such as
100/101), and then calls into the main bank (segment 0x15) for shared work.

This tool finds every such record, reports the bank extents, and dumps the
course-select tables and container records found inside each extent.
"""
import json
import os
import re
import sys

from rom import Rom

# NB: in bytes patterns `.` does NOT match 0x0A, so every field that can hold a
# byte >= 0x0A (segment numbers such as 0x0A, course ids, offsets) must use [\s\S].
B = rb"(?:[\s\S])"
SEG14_RE = re.compile(rb"\x01\x10\x00\x14((?:[\s\S]){4})((?:[\s\S]){4})\x14((?:[\s\S]){3})")
COURSE_RE = re.compile(rb"\x0c\x0c\x02\x00\x00\x00\x00((?:[\s\S]))((?:[\s\S]))((?:[\s\S]){3})")
CONT_RE = re.compile(rb"\x1a\x0c\x00((?:[\s\S]))((?:[\s\S]){4})((?:[\s\S]){4})")
SEGMAP_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))((?:[\s\S]){4})((?:[\s\S]){4})")


def n(b):
    return int.from_bytes(b, "big")


def scan(rx, data, lo, hi):
    out = []
    for m in rx.finditer(data, lo, hi):
        out.append((m.start(), m.groups()))
    return out


def main():
    r = Rom()
    banks = []
    for m in SEG14_RE.finditer(r.data):
        p = m.start()
        start, end, off = n(m.group(1)), n(m.group(2)), n(m.group(3))
        if not (0 < start < end <= r.size):
            continue
        if (end - start) % 4 or (end - start) < 0x40 or (end - start) > 0x40000:
            continue
        banks.append({"addr": p, "start": start, "end": end, "off": off})

    print("segment-0x14 bank declarations: %d" % len(banks))
    banks.sort(key=lambda b: b["start"])
    for b in banks:
        print("  decl %08X  seg14 = %08X..%08X (%X)  jump +%X -> %08X"
              % (b["addr"], b["start"], b["end"], b["end"] - b["start"],
                 b["off"], b["start"] + b["off"]))

    # group declarations that name the same extent
    byext = {}
    for b in banks:
        byext.setdefault((b["start"], b["end"]), []).append(b)
    print("\ndistinct extents: %d" % len(byext))

    out = []
    for (start, end), decls in sorted(byext.items()):
        courses = [(p, g[0][0], g[1][0], n(g[2])) for p, g in scan(COURSE_RE, r.data, start, end)]
        conts = [(p, g[0][0], n(g[1]), n(g[2])) for p, g in scan(CONT_RE, r.data, start, end)]
        segs = [(p, g[0][0], n(g[1]), n(g[2])) for p, g in scan(SEGMAP_RE, r.data, start, end)]
        print("\n== bank %08X..%08X (%X)  decls %s" %
              (start, end, end - start, " ".join("%08X" % d["addr"] for d in decls)))
        if segs:
            print("   segment map:")
            for p, seg, s, e in segs:
                print("     %08X seg %02X %08X..%08X (%X)" % (p, seg, s, e, e - s))
        if conts:
            print("   containers:")
            for p, seg, s, e in conts:
                mio = r.read(s, 4) == b"MIO0" if s < r.size else None
                print("     %08X seg %02X %08X..%08X (%X)  mio0=%s" % (p, seg, s, e, e - s, mio))
        if courses:
            print("   course-select records:")
            for p, cid, seg, off in courses:
                base = {"14": start}.get("%02X" % seg)
                print("     %08X course %3d  seg %02X + %X -> %s"
                      % (p, cid, seg, off, "%08X" % (base + off) if base else "?"))
        out.append({"start": start, "end": end, "decls": [d["addr"] for d in decls],
                    "segments": [{"addr": p, "seg": seg, "start": s, "end": e}
                                 for p, seg, s, e in segs],
                    "containers": [{"addr": p, "seg": seg, "start": s, "end": e}
                                   for p, seg, s, e in conts],
                    "courses": [{"addr": p, "course": cid, "segment": seg, "off": off}
                                for p, cid, seg, off in courses]})

    os.makedirs("build", exist_ok=True)
    with open("build/seg14banks.json", "w") as f:
        json.dump(out, f, indent=1)
    print("\nwrote build/seg14banks.json (%d banks)" % len(out))


main()
