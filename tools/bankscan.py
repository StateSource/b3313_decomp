"""Map every level-script bank in the ROM.

Scans for the structural signatures we know:
  * `0C 0C ..` course-select records (len 12, cmd[7] = course id)
  * `1F 08 ..` area records
  * `17 0C 00` / `1A 0C 00` segment records
  * `24 18 ..` inline object records
and clusters them into contiguous "script-like" regions so we can see how many
script banks exist and which ones the walker never reaches.
"""
import re
from collections import Counter

from rom import Rom

COURSE_NAMES = {}


def main():
    r = Rom()
    d = r.data

    marks = []          # (offset, kind)
    course_recs = []
    for m in re.finditer(rb"\x0c\x0c(.)(.)\x00\x00\x00(.)", d):
        p = m.start()
        course_recs.append((p, m.group(4)[0], m.group(1)[0], m.group(2)[0]))
    print("course-select records:", len(course_recs))
    for p, cid, seg, ln3 in course_recs[:80]:
        off = int.from_bytes(d[p + 9:p + 12], "big")
        print("  %08X course %3d -> seg %02X off %06X" % (p, cid, seg, off))

    print("\n=== opcode census per 64K region (script-like ops only) ===")
    SCRIPT_OPS = {0x00, 0x01, 0x02, 0x03, 0x06, 0x07, 0x0C, 0x11, 0x15, 0x17,
                  0x1A, 0x1D, 0x1E, 0x1F, 0x21, 0x22, 0x24, 0x26, 0x27, 0x28,
                  0x2E, 0x31, 0x32, 0x36, 0x39, 0x3C}
    # Walk the ROM as a script stream from every plausible bank start by
    # validating: at p, op in SCRIPT_OPS and len(cmd) plausible and next record
    # also plausible.  Chain 6 deep.
    def plausible(p, depth=6):
        n = 0
        while depth:
            if p >= len(d):
                return n
            op = d[p]
            ln = d[p + 1]
            if op not in SCRIPT_OPS or ln < 4 or ln > 0x40:
                return n
            n += 1
            p += ln
            depth -= 1
        return n

    starts = []
    p = 0
    while p < len(d) - 0x40:
        n = plausible(p)
        if n >= 6:
            starts.append((p, n))
            # skip ahead past this chain; re-probe at the chain end
            q = p
            while plausible(q) >= 1:
                q += d[q + 1] if 4 <= d[q + 1] <= 0x40 else 4
                if q - p > 0x40000:
                    break
            p = max(p + 4, q)
        else:
            p += 4
    print("script-chain starts:", len(starts))
    # merge into regions
    regions = []
    for p, n in starts:
        if regions and p - regions[-1][1] <= 0x40:
            regions[-1][1] = p
        else:
            regions.append([p, p])
    print("merged script regions:", len(regions))
    big = [rg for rg in regions if rg[1] - rg[0] >= 0x200]
    print("regions >= 0x200 bytes:", len(big))
    for a, b in big:
        print("  %08X..%08X (%06X)" % (a, b, b - a))


main()
