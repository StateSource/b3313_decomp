"""dlmap.py -- segment-accurate walker that records, for every area, the live
segment bases plus the resolved fast3D display-list addresses.

Unlike tools/fast3d_probe.py this keeps the course/area/layer context and dumps
the whole live segment table per area, so display lists can later be associated
with areas and their seg-0x0E asset references resolved with the right base.
"""
import sys, os, json, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD

GLEN = {0x01: 4, 0x03: 4, 0x04: 4, 0x05: 4, 0x06: 4, 0x07: 4, 0x09: 4, 0x0B: 4,
        0x0C: 4, 0x17: 4, 0x20: 4, 0x00: 8, 0x02: 8, 0x0D: 8, 0x0E: 8, 0x16: 8,
        0x18: 8, 0x1A: 8, 0x1E: 8, 0x15: 8, 0x19: 8, 0x08: 0x0C, 0x13: 0x0C,
        0x0F: 0x14, 0x10: 0x10, 0x1F: 0x10}

# decimal course id -> (code, name, slot) from ref/BIFE/main.js
COURSES = {
    9: ("C1", "BOB OMB BATTLEFIELD", 0), 24: ("C2", "WHOMPS FORTRESS", 1),
    12: ("C3", "JOLLY ROGER BAY", 2), 5: ("C4", "COOL COOL MOUNTAIN", 3),
    4: ("C5", "BIG BOOS HAUNT", 4), 7: ("C6", "HAZY MAZE", 5),
    22: ("C7", "LETHAL LAVA LAND", 6), 8: ("C8", "SHIFTING SAND LAND", 7),
    23: ("C9", "DIRE DIRE DOCKS", 8), 10: ("C10", "SNOWMANS LAND", 9),
    11: ("C11", "WET DRY WORLD", 10), 36: ("C12", "TALL TALL MOUNTAIN", 11),
    13: ("C13", "TINY HUGE ISLAND", 12), 14: ("C14", "TICK TOCK CLOCK", 13),
    15: ("C15", "RAINBOW RIDE", 14), 16: ("OW", "CASTLE GROUNDS", 15),
    6: ("OW", "INSIDE CASTLE", 16), 26: ("OW", "CASTLE COURTYARD", 17),
    17: ("B1", "BOWSER 1", 18), 19: ("B2", "BOWSER 2", 19),
    21: ("B3", "BOWSER 3", 20), 28: ("MC", "MUSHROOM KINGDOM", 21),
    29: ("WC", "WING CAPTAIN", 22), 18: ("VC", "VANISH CAPTAIN", 23),
    30: ("BB", "BOWSER BATTLE 1", 24), 33: ("BB", "BOWSER BATTLE 2", 25),
    34: ("BB", "BOWSER BATTLE 3", 26), 20: ("S2", "SECRET AQUARIUM", 27),
    31: ("S1", "RAINBOW CLOUDS", 28), 25: ("S3", "END CAKE PICTURE", 29),
    27: ("PSS", "PSS", 30),
}


def b2n(b):
    return int.from_bytes(b, "big")


def glen(rom, a):
    op = rom.u8(a)
    if op in GLEN:
        return GLEN[op]
    b1 = rom.u8(a + 1)
    if op == 0x0A:
        return 8 if b1 == 0 else 0x0C
    if op in (0x11, 0x12, 0x14):
        return 8 if (b1 >> 4) != 8 else 0x0C
    return None


def main():
    rom = Rom()
    segs = {0x02: (0x108A40, 0x114750), 0x15: (LEVEL_SCRIPT_HEAD, 0x2AC6B0)}
    stack = []
    head = LEVEL_SCRIPT_HEAD
    steps = 0
    cur_course = None
    cur_area = None
    dls = []          # one entry per 0x15 command
    areas = {}        # (course, area) -> {seg table, geo addr, blob addr}
    while steps < 3_000_000:
        steps += 1
        if not (0 <= head < rom.size):
            if not stack:
                break
            head = stack.pop()
            continue
        ln = rom.u8(head + 1)
        if ln == 0:
            if not stack:
                break
            head = stack.pop()
            continue
        cmd = rom.read(head, ln)
        nxt = head + ln
        op = cmd[0]
        if op in (0x00, 0x17) and ln >= 12:
            segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
            if op == 0x00 and cmd[3] != 0x14 and cmd[12] in segs:
                stack.append(nxt)
                head = segs[cmd[12]][0] + b2n(cmd[13:16])
                continue
        elif op == 0x01 and ln >= 12:
            segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
        elif op in (0x02, 0x03, 0x04, 0x05, 0x07):
            if not stack:
                break
            head = stack.pop()
            continue
        elif op in (0x06, 0x11) and ln >= 8:
            if cmd[4] in segs:
                stack.append(nxt)
                head = segs[cmd[4]][0] + b2n(cmd[5:8])
                continue
        elif op == 0x0C and ln >= 12 and cmd[8] in segs:
            cid = cmd[7]
            if cid in COURSES:
                cur_course = cid
                cur_area = None
            if cmd[8] in segs:
                stack.append(nxt)
                head = segs[cmd[8]][0] + b2n(cmd[9:12])
                continue
        elif op == 0x1F and ln >= 8:
            cur_area = cmd[2]
            key = (cur_course, cur_area)
            geo = segs[cmd[4]][0] + b2n(cmd[5:8]) if cmd[4] in segs else None
            base = segs.get(0x19, (0,))[0] + 0x5F00 + cur_area * 0x10
            row = [rom.u32(base + i * 4) for i in range(4)] if base + 16 <= rom.size else [0] * 4
            areas[key] = {"course": cur_course, "area": cur_area, "geo": geo,
                          "seg19": segs.get(0x19, (0,))[0], "row": row,
                          "segs": {("%02X" % k): list(v) for k, v in segs.items()}}
            if geo is not None:
                a = geo
                for _ in range(2000):
                    if not (0 <= a < rom.size):
                        break
                    L = glen(rom, a)
                    if L is None:
                        break
                    if rom.u8(a) == 0x15:
                        seg = rom.u8(a + 4)
                        off = b2n(rom.read(a + 5, 3))
                        if seg == 0x0E:
                            ad = row[0] + off if row[0] else None
                        else:
                            v = segs.get(seg)
                            ad = v[0] + off if v else None
                        dls.append({"area": [cur_course, cur_area],
                                    "layer": rom.u8(a + 1), "seg": seg, "off": off,
                                    "addr": ad})
                    if rom.u8(a) == 0x01:
                        break
                    a += L
        head = nxt
    print("steps:", steps)
    print("areas:", len(areas), " 0x15 cmds:", len(dls))
    res = [d for d in dls if d["addr"] is not None and 0 <= d["addr"] < rom.size - 8]
    print("resolved:", len(res), " unique:", len({d["addr"] for d in res}))
    print("first-op histogram:", dict(collections.Counter(rom.u8(d["addr"]) for d in res)))
    json.dump({"areas": [{"course": k[0], "area": k[1], **v} for k, v in sorted(
        areas.items(), key=lambda x: (x[0][0] is None, x[0][0] or 0, x[0][1] or 0))],
        "dls": res}, open("build/dlmap.json", "w"), indent=1)
    print("wrote build/dlmap.json")
    for k in list(areas)[:4]:
        print(k, "seg19=%08X row=%s" % (areas[k]["seg19"], [hex(x) for x in areas[k]["row"]]))


if __name__ == "__main__":
    main()
