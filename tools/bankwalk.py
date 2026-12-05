"""Recover the script banks that hold the delta-+0 `0x1A` records.

Every level-script record stores its own length at `head+1`, so the previous
record head is `head - rom.u8(head-1)`.  That gives a deterministic reverse
walk.  Starting from each known `0x1A` site we walk backwards until the chain
stops looking like script, then forward-walk from the recovered bank start to
confirm the chain and pick up the `0x0C` course-select records on the way.
"""
import json
import sys

from rom import Rom

SCRIPT_OPS = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x0A, 0x0B,
              0x0C, 0x11, 0x12, 0x15, 0x17, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E,
              0x1F, 0x20, 0x21, 0x22, 0x24, 0x25, 0x26, 0x27, 0x28, 0x2B,
              0x2E, 0x30, 0x31, 0x32, 0x36, 0x39, 0x3C}


def ok_rec(r, p):
    op = r.u8(p)
    ln = r.u8(p + 1)
    return op in SCRIPT_OPS and 4 <= ln <= 0x40


def back(r, p, limit=4000):
    """Walk backwards.  A predecessor must satisfy prev+ln(prev)==p and
    ln(prev)==r.u8(prev+1), so try every plausible length."""
    last = p
    for _ in range(limit):
        nxt = None
        for ln in range(4, 0x41):
            prev = last - ln
            if prev < 0:
                break
            if r.u8(prev + 1) == ln and ok_rec(r, prev):
                nxt = prev          # nearest plausible predecessor
                break
        if nxt is None:
            break
        last = nxt
    return last


def fwd(r, p, limit=4000):
    """Walk forwards; return (end, records) where records is a list of heads."""
    recs = []
    for _ in range(limit):
        if not ok_rec(r, p):
            break
        ln = r.u8(p + 1)
        recs.append((p, r.read(p, ln)))
        p += ln
    return p, recs


def main():
    r = Rom()
    sites = [int(x, 16) for x in sys.argv[1:]]
    if not sites:
        sites = [0x00269F40, 0x00269FCC, 0x00382CF4, 0x004EB594, 0x0048D03C]
    banks = {}
    for s in sites:
        start = back(r, s)
        end, recs = fwd(r, start)
        reached = any(h == s for h, _ in recs)
        print("site %08X -> bank %08X..%08X (%d recs, reached=%s)"
              % (s, start, end, len(recs), reached))
        banks.setdefault((start, end), []).append(s)

    print("\n=== distinct banks ===")
    for (start, end), ss in sorted(banks.items()):
        _, recs = fwd(r, start)
        ops = {}
        courses = []
        areas = []
        segs = []
        for h, cmd in recs:
            ops[cmd[0]] = ops.get(cmd[0], 0) + 1
            if cmd[0] == 0x0C and len(cmd) >= 12:
                courses.append((h, cmd[7], cmd[8],
                                int.from_bytes(cmd[9:12], "big")))
            if cmd[0] == 0x1F and len(cmd) >= 8:
                areas.append((h, cmd[2], cmd[4],
                              int.from_bytes(cmd[5:8], "big")))
            if cmd[0] in (0x17, 0x1A) and len(cmd) >= 12:
                segs.append((cmd[0], cmd[3],
                             int.from_bytes(cmd[4:8], "big"),
                             int.from_bytes(cmd[8:12], "big")))
        print("\nbank %08X..%08X (%06X) sites %s"
              % (start, end, end - start, " ".join("%08X" % s for s in ss)))
        print("  ops: %s" % " ".join("%02Xx%d" % (k, v)
                                     for k, v in sorted(ops.items())))
        print("  course recs (%d): %s" % (len(courses),
                                          " ".join("%d" % c[1]
                                                   for c in courses[:40])))
        print("  area recs: %d   seg recs: %d" % (len(areas), len(segs)))
        for k, sg, a, b in segs[:20]:
            print("     %02X seg %02X %08X..%08X" % (k, sg, a, b))


main()
