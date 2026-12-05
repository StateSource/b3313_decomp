"""For each MIO0 container, locate its payload verbatim elsewhere in the ROM.

If a container's payload is a byte-for-byte duplicate of a plain ROM block, the
container is a redundant (packer-marked) copy and the plain block is the one the
0x17 segment records already point at.
"""
import sys, os, re, json, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom

CONT_RE = re.compile(rb"\x1a\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")
SEG_RE = re.compile(rb"\x17\x0c\x00((?:[\s\S]))([\s\S]{4})([\s\S]{4})")


def b2n(b):
    return int.from_bytes(b, "big")


def main():
    r = Rom()
    segs = collections.defaultdict(list)
    for m in SEG_RE.finditer(r.data):
        segs[m.group(1)[0]].append((m.start(), b2n(m.group(2)), b2n(m.group(3))))

    out = []
    seen = set()
    for m in CONT_RE.finditer(r.data):
        seg = m.group(1)[0]
        s, e = b2n(m.group(2)), b2n(m.group(3))
        if (seg, s, e) in seen or not (0 <= s < r.size - 16):
            continue
        seen.add((seg, s, e))
        if r.read(s, 4) != b"MIO0":
            continue
        size, A, B = r.u32(s + 4), r.u32(s + 8), r.u32(s + 12)
        pay = s + B
        blob = r.read(pay, min(size, 0x400))
        sites = []
        p = 0
        while True:
            p = r.data.find(blob, p)
            if p < 0:
                break
            sites.append(p)
            p += 1
        # longest common run at each 0x17 seg-09/0A range start
        runs = []
        for sg in (0x09, 0x0A):
            for st, a, b in segs.get(sg, []):
                if not (0 <= a < r.size):
                    continue
                n = 0
                lim = min(b - a, size, 0x40000)
                while n < lim and r.data[a + n] == r.data[pay + n]:
                    n += 1
                if n >= 64:
                    runs.append((sg, st, a, b, n))
        rec = {"container": s, "end": e, "seg": seg, "size": size, "A": A,
               "B": B, "payload": pay, "verbatim_sites": sites,
               "runs": runs[:8]}
        out.append(rec)
        print("cont %08X seg %02X size=%X pay=%08X verbatim=%s" %
              (s, seg, size, pay, [hex(x) for x in sites]))
        for sg, st, a, b, n in runs[:8]:
            print("    run seg %02X site %08X range %08X..%08X len=%X common=%X"
                  % (sg, st, a, b, b - a, n))
    json.dump(out, open("build/miorel.json", "w"), indent=1)
    print("wrote build/miorel.json")


if __name__ == "__main__":
    main()
