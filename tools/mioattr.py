"""Attribute the MIO0 segment-container script records to courses/areas.

The level script declares these containers with a 12-byte record::

    1A 0C 00 <seg> | u32 start | u32 end

which is the same shape as the ``17 0C 00 <seg>`` segment declarations, except
the data it names is a MIO0 container.  This tool finds every such record,
identifies the course/area whose script text contains it (using the area script
offsets recorded by ``walk.py``), and reports which segment number each course
assigns to the container.
"""
import json
import struct
import sys

from rom import Rom

WALK = "build/walk.json"
OUT = "out/assets/mio0/containers.json"


def main():
    r = Rom()
    walk = json.load(open(WALK, encoding="utf-8"))

    # Build a sorted list of (script_start, course, area) so each script byte
    # can be attributed to the area that owns it.
    spans = []
    for cid, c in walk["courses"].items():
        areas = []
        for aid, a in c["areas"].items():
            if a.get("offset"):
                areas.append((int(a["offset"]), cid, aid))
        areas.sort()
        for i, (off, cc, aa) in enumerate(areas):
            end = areas[i + 1][0] if i + 1 < len(areas) else 1 << 40
            spans.append((off, end, cc, aa))
    spans.sort()

    def owner(addr):
        for start, end, cc, aa in spans:
            if start <= addr < end:
                return walk["courses"][cc]["name"], cc, aa
        return None, None, None

    # Locate every 1A 0C 00 <seg> (start,end) record in the script region.
    recs = []
    for p in range(0x260000, 0x500000):
        if r.data[p] != 0x1A or r.data[p + 1] != 0x0C or r.data[p + 2] != 0x00:
            continue
        a, b = struct.unpack_from(">II", r.data, p + 4)
        if not (0x800000 <= a < 0xE00000):
            continue
        if r.read(a, 4) != b"MIO0":
            continue
        size, A, B = struct.unpack_from(">III", r.data, a + 4)
        if b != a + B + size:
            continue
        recs.append((p, r.data[p + 3], a, b))

    print("found %d container declarations in the script region" % len(recs))
    by_block = {}
    for p, seg, a, b in recs:
        cn, cid, aid = owner(p)
        size, A, B = struct.unpack_from(">III", r.data, a + 4)
        print("  script %08X  seg %02X  data %08X..%08X  size %06X  ->  %s (C%s A%s)"
              % (p, seg, a, b, size, cn or "?", cid or "?", aid or "?"))
        by_block.setdefault(a, []).append(
            {"script": p, "segment": seg, "start": a, "end": b,
             "size": size, "A": A, "B": B,
             "course": cid, "area": aid, "courseName": cn})

    # Dump the container table.
    import os
    os.makedirs("out/assets/mio0", exist_ok=True)
    blocks = []
    for p in range(0x800000, 0xE00000):
        if r.read(p, 4) != b"MIO0":
            continue
        size, A, B = struct.unpack_from(">III", r.data, p + 4)
        blocks.append({"start": p, "size": size, "A": A, "B": B,
                       "end": p + B + size,
                       "declaredBy": sorted(by_block.get(p, []),
                                            key=lambda d: d["script"])})
    json.dump(blocks, open(OUT, "w", encoding="utf-8"), indent=1)
    print("wrote %s (%d containers)" % (OUT, len(blocks)))


if __name__ == "__main__":
    main()
