"""Analyse the MIO0 container payloads.

The containers are no-op MIO0 archives: the descriptor table is all 0xFF (every
8-bit group is a literal), so the `size` bytes at `p+B` are the decompressed
segment image verbatim.  This tool:

  * prints the segment map the walker recovered, in hex,
  * checks whether a payload duplicates bytes already present in the ROM
    (i.e. the container is the compressed twin of a live segment),
  * profiles each payload (entropy, zero runs, u16 value histogram) and
    measures autocorrelation to expose the record stride / row width.
"""
import json
import math
import struct
from collections import Counter

from rom import Rom

WALK = "build/walk.json"


def entropy(buf):
    if not buf:
        return 0.0
    c = Counter(buf)
    n = len(buf)
    return -sum((v / n) * math.log2(v / n) for v in c.values())


def main():
    r = Rom()
    w = json.load(open(WALK, encoding="utf-8"))

    print("=== walker segment map ===")
    for k, v in sorted(w["segments"].items(), key=lambda kv: int(kv[0], 16)):
        print("  seg %s: %08X..%08X (%#x)" % (k, v["start"], v["end"],
                                              v["end"] - v["start"]))

    conts = json.load(open("out/assets/mio0/containers.json", encoding="utf-8"))
    print("\n=== containers ===")
    for i, c in enumerate(conts):
        p, size, A, B = c["start"], c["size"], c["A"], c["B"]
        pay = r.read(p + B, size)
        segs = [d["segment"] for d in c["declaredBy"]]
        print("\n[%02d] file %08X size %06X (A %05X B %05X) segs %s"
              % (i, p, size, A, B, sorted({"%02X" % s for s in segs})))
        print("   entropy %.3f  zeros %d/%d  head %s"
              % (entropy(pay), pay.count(0), len(pay), pay[:24].hex(" ")))

        # Does the payload appear verbatim elsewhere in the ROM?
        probe = pay[:64]
        locs, off = [], 0
        while True:
            q = r.data.find(probe, off)
            if q < 0:
                break
            locs.append(q)
            off = q + 1
            if len(locs) > 8:
                break
        if locs:
            print("   payload head found verbatim at: %s"
                  % " ".join("%08X" % q for q in locs))

        # u16 histogram
        n16 = size // 2
        vals = struct.unpack(">%dH" % n16, pay[:n16 * 2])
        top = Counter(vals).most_common(8)
        print("   u16 top: %s" % " ".join("%04Xx%d" % (v, n) for v, n in top))

        # autocorrelation over candidate strides (sampled for speed)
        step = max(1, size // 0x4000)
        s = pay[::step]
        best = []
        for stride in range(2, min(0x800, len(s) // 2), 2):
            num = 0
            den = 0
            for i in range(0, len(s) - stride, 7):
                d0 = abs(s[i] - s[i + stride])
                num += d0
                den += s[i] if s[i] else 1
            best.append((num / den, stride))
        best.sort()
        print("   best strides: %s"
              % " ".join("0x%X:%.3f" % (st, sc) for sc, st in best[:6]))


main()
