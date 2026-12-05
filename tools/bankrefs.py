"""Search the ROM for references to the level-script bank.

The script addresses in the ROM are raw file offsets (e.g. 0x01E09280), so the
game must reach the bank through a pointer.  Look for both the plain file
offset and the cartridge-mapped VA form of the known bank anchors.
"""
import sys

from rom import Rom

ANCHORS = {
    "LEVEL_SCRIPT_HEAD": 0x2ABCA0,
    "course_select": 0x2ABF1C,
    "stub_table": 0x2AC094,
    "seg02_table": 0x108A40,
}


def main():
    r = Rom()
    for name, off in ANCHORS.items():
        pats = {
            "file": off.to_bytes(4, "big"),
            "va": (off + 0x80245000).to_bytes(4, "big"),
            "k0": (off + 0x80000000).to_bytes(4, "big"),
        }
        print("== %s = 0x%08X" % (name, off))
        for label, pat in pats.items():
            hits, i = [], 0
            while True:
                j = r.data.find(pat, i)
                if j < 0:
                    break
                hits.append(j)
                i = j + 1
                if len(hits) >= 12:
                    break
            print("   %-5s %s  n=%d %s"
                  % (label, pat.hex(" "), len(hits),
                     " ".join("%08X" % h for h in hits[:12])))

    # jump-table hunt: long runs of increasing, aligned u32 VAs in code range
    print("\n=== candidate switch jump tables (>=24 increasing aligned u32) ===")
    lo, hi = 0x1000, 0x200000
    p = lo
    found = 0
    while p < hi:
        v = r.u32(p)
        if not (0x80246000 <= v < 0x80400000) or v & 3:
            p += 4
            continue
        q = p
        prev = 0
        n = 0
        while q < hi:
            w = r.u32(q)
            if not (0x80246000 <= w < 0x80400000) or w & 3 or w <= prev:
                break
            prev = w
            n += 1
            q += 4
        if n >= 24:
            found += 1
            if found <= 20:
                print("  %08X  n=%d  first=%08X last=%08X" % (p, n, r.u32(p), r.u32(q - 4)))
        p = max(q, p + 4)
    print("total:", found)


main()
