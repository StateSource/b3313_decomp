"""Print every `0x0C` course-select record the walker found, with its raw
bytes and computed jump target, so we can see how per-course script bodies
(which live far from the main bank) are addressed."""
import json

from rom import Rom

W = json.load(open("build/walk.json", encoding="utf-8"))


def main():
    r = Rom()
    segs = {int(k, 16): (v["start"], v["end"])
            for k, v in W["segments"].items()}
    rows = []
    for cid, c in W["courses"].items():
        for h in c["scripts"]:
            cmd = r.read(h, 12)
            seg = cmd[8]
            off = int.from_bytes(cmd[9:12], "big")
            base = segs.get(seg, (None, None))[0]
            tgt = None if base is None else base + off
            rows.append((int(cid), h, cmd.hex(" "), seg, off, tgt))
    rows.sort()
    print("course  script@     raw                                    seg  off      target")
    for cid, h, raw, seg, off, tgt in rows:
        print("%6d  %08X  %s  %02X  %06X  %s"
              % (cid, h, raw, seg, off,
                 "%08X" % tgt if tgt is not None else "???"))
    print("\nseg 0x15 =", segs.get(0x15))
    print("courses walked:", len(W["courses"]))


main()
