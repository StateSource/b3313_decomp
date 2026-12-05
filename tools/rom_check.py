"""Byte-compare build/b3313.z64 against the original ROM.

A clean split+build round trip must be byte-identical (the 6102 checksums
already match, so nothing should differ). Any diff is reported as a list of
(offset, original, rebuilt) triples.
"""
import glob
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BUILT = os.path.join(ROOT, "build", "b3313.z64")
CHUNK = 1 << 20


def find_original():
    if len(sys.argv) > 1:
        return sys.argv[1]
    hits = sorted(glob.glob(os.path.join(ROOT, "*.z64")))
    if not hits:
        sys.exit("no original .z64 in repo root")
    return hits[0]


def main():
    orig = find_original()
    if not os.path.exists(BUILT):
        sys.exit("missing %s (run: make rom)" % BUILT)
    n = os.path.getsize(orig)
    if os.path.getsize(BUILT) != n:
        print("SIZE MISMATCH: %d vs %d" % (n, os.path.getsize(BUILT)))
        return 1

    diffs = []
    with open(orig, "rb") as a, open(BUILT, "rb") as b:
        for off in range(0, n, CHUNK):
            x = a.read(CHUNK)
            y = b.read(CHUNK)
            if x == y:
                continue
            for i in range(len(x)):
                if x[i] != y[i]:
                    diffs.append((off + i, x[i], y[i]))
                    if len(diffs) > 64:
                        break
            if len(diffs) > 64:
                break

    print("original:", os.path.basename(orig), n)
    print("rebuilt :", os.path.basename(BUILT), n)
    print("differing bytes:", len(diffs))
    for o, x, y in diffs[:32]:
        print("  %08X  %02X -> %02X" % (o, x, y))
    return 0 if not diffs else 1


if __name__ == "__main__":
    sys.exit(main())
