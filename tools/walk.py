"""B3313 v1.0.2 level-script walker, faithful to ref/BIFE/main.js.

B3313 uses its own level-script command set (NOT vanilla SM64 segment commands):

  0x00 len 0x10  define segment(cmd[3]) = cmd[4:8]..cmd[8:12]; jump seg=cmd[12] off=cmd[13:16]
                 (segment 0x14 = star select, skipped by BIFE)
  0x01 len 0x10  define segment (same layout, no jump)
  0x02 len 0x04  return (breaks when stack depth == 1)
  0x03 len 0x04  end
  0x06 len 0x08  call: jump seg=cmd[4] off=cmd[5:8]
  0x07 len 0x04  return
  0x0A len 0x04  (unused / nop)
  0x0B len 0x04  (unused / nop)
  0x0C len 0x0C  course select: cmd[7] = course id; jump seg=cmd[8] off=cmd[9:12]
  0x11 len 0x08  jump seg=cmd[4] off=cmd[5:8]
  0x15 len 0x0C  ???
  0x17 len 0x0C  define segment only (no jump)
  0x1A len 0x0C  define segment from a MIO0 container: cmd[3]=seg,
                 cmd[4:8]=ROM start of 'MIO0' block, cmd[8:12]=end of block
  0x1D len 0x04  ???
  0x1E len 0x04  ???
  0x1F len 0x08  AREA: cmd[2] = area id; geometry at seg=cmd[4] off=cmd[5:8]
  0x21 len 0x08  id/pointer entry
  0x22 len 0x08  id/pointer entry
  0x24 len 0x24  OBJECT (inline): cmd[2]=actMask, pos 4:16, bparams 16:20, behavior 20:24
  0x26 len 0x08  warp node: cmd[2]=node, cmd[3]=stage, cmd[4]=area, cmd[5]=warpID, cmd[6]=0x80 checkpoint
  0x27 len 0x08  painting warp (same layout)
  0x28 len 0x10  instawarp: cmd[2]=collision, cmd[3]=dest, x=cmd[4:6] y=cmd[6:8] z=cmd[8:10]
  0x2E len 0x08  collision + special objects: seg=cmd[4] off=cmd[5:8]
  0x31 len 0x04  terrain: cmd[3]
  0x32 len 0x04  area end
  0x36 len 0x08  music: cmd[5]
  0x39 len 0x08  object macros: seg=cmd[4] off=cmd[5:8]
  0x3C len 0x04  ???
"""
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD, MACRO_PRESET_TABLE, VA_DELTA

COURSE_NAMES = {
    9:  ("C1", "BOB OMB BATTLEFIELD"),   24: ("C2", "WHOMPS FORTRESS"),
    12: ("C3", "JOLLY ROGER BAY"),       5:  ("C4", "COOL COOL MOUNTAIN"),
    4:  ("C5", "BIG BOOS HAUNT"),        7:  ("C6", "HAZY MAZE"),
    22: ("C7", "LETHAL LAVA LAND"),      8:  ("C8", "SHIFTING SAND LAND"),
    23: ("C9", "DIRE DIRE DOCKS"),      10:  ("C10", "SNOWMANS LAND"),
    11: ("C11", "WET DRY WORLD"),       36:  ("C12", "TALL TALL MOUNTAIN"),
    13: ("C13", "TINY HUGE ISLAND"),    14:  ("C14", "TICK TOCK CLOCK"),
    15: ("C15", "RAINBOW RIDE"),        16:  ("OW", "CASTLE GROUNDS"),
    6:  ("OW", "INSIDE CASTLE"),        26:  ("OW", "CASTLE COURTYARD"),
    17: ("B1", "BOWSER FIRST COURSE"),  19:  ("B2", "BOWSER SECOND COURSE"),
    21: ("B3", "BOWSER THIRD COURSE"),  28:  ("MC", "METAL CAP COURSE"),
    29: ("WC", "WING CAP"),             18:  ("VC", "VANISH CAP"),
    30: ("B1", "BOWSER FIRST BATTLE"),  33:  ("B2", "BOWSER SECOND BATTLE"),
    34: ("B3", "BOWSER THIRD BATTLE"),  20:  ("S2", "SECRET AQUARIUM"),
    31: ("S1", "RAINBOW CLOUDS"),       25:  ("S3", "END CAKE PICTURE"),
    27: ("PSS", "PEACH SECRET SLIDE"),
}

TERRAIN = ["Normal [0x00]", "Normal [0x01]", "Snow [0x02]", "Sand [0x03]",
           "Haunted House [0x04]", "Water Levels [0x05]", "Slippery Slide [0x06]"]


def b2n(b):
    return int.from_bytes(b, "big")


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


class Walker:
    def __init__(self, rom):
        self.rom = rom
        self.segs = {0x02: (0x108A40, 0x114750), 0x15: (0x2ABCA0, 0x2AC6B0)}
        self.courses = {}
        self.unknown = {}
        self.containers = []
        self.calls = []
        self.steps = 0
        self.loop_guard = set()
        self.stack_depth_seen = set()

    def addr(self, seg, off):
        if seg not in self.segs:
            return None
        return self.segs[seg][0] + off

    def area(self, course, area_id):
        c = self.courses.setdefault(course, {
            "course": course,
            "id": COURSE_NAMES.get(course, ("?", "?"))[0],
            "name": COURSE_NAMES.get(course, ("?", "?"))[1],
            "areas": {}, "scripts": []})
        return c["areas"].setdefault(area_id, {"area": area_id, "objects": [],
                                               "warps": [], "paintingWarps": [],
                                               "instawarps": [], "fast3D": {},
                                               "geo_cmds": 0})

    def note(self, op, head, cmd):
        k = op
        e = self.unknown.setdefault(k, {"count": 0, "lens": {}, "samples": []})
        e["count"] += 1
        e["lens"][len(cmd)] = e["lens"].get(len(cmd), 0) + 1
        if len(e["samples"]) < 6:
            e["samples"].append({"head": head, "raw": cmd.hex(" ")})

    def walk(self, head, course=None, area=None):
        rom = self.rom
        stack = []
        cur_c, cur_a = course, area
        while self.steps < 4_000_000:
            self.steps += 1
            if not (0 <= head < rom.size):
                if not stack:
                    return
                head, cur_c, cur_a = stack.pop()
                continue
            ln = rom.u8(head + 1)
            if ln == 0:
                if not stack:
                    return
                head, cur_c, cur_a = stack.pop()
                continue
            cmd = rom.read(head, ln)
            nxt = head + ln
            op = cmd[0]

            def A():
                return self.area(cur_c, cur_a) if cur_c is not None else None

            # ---------------- segment definitions -------------------------
            if op == 0x17 and ln >= 12:
                self.segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
                head = nxt
                continue
            if op == 0x1A and ln >= 12:
                # Segment whose source data is a MIO0 container in the ROM.
                # The game decompresses the container into a RAM buffer, so we
                # deliberately do NOT overwrite self.segs (which holds ROM
                # addresses); the container is recorded for the asset exporter.
                start, end = b2n(cmd[4:8]), b2n(cmd[8:12])
                self.containers.append({"script": head, "segment": cmd[3],
                                        "start": start, "end": end,
                                        "course": cur_c, "area": cur_a})
                a = A()
                if a is not None:
                    a.setdefault("mio0", []).append(
                        {"offset": head, "segment": cmd[3],
                         "start": start, "end": end})
                head = nxt
                continue
            if op == 0x00 and ln >= 16:
                seg = cmd[3]
                if seg != 0x14:
                    self.segs[seg] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
                    tgt = self.addr(cmd[12], b2n(cmd[13:16]))
                    self.calls.append((head, tgt, op))
                    if tgt is not None:
                        stack.append((nxt, cur_c, cur_a))
                        head = tgt
                        continue
                head = nxt
                continue
            if op == 0x01 and ln >= 12:
                self.segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
                head = nxt
                continue

            # ---------------- control flow --------------------------------
            if op == 0x02:
                if len(stack) == 0:
                    return
                head, cur_c, cur_a = stack.pop()
                continue
            if op == 0x07:
                if not stack:
                    return
                head, cur_c, cur_a = stack.pop()
                continue
            if op in (0x03, 0x04, 0x05):
                if not stack:
                    return
                head, cur_c, cur_a = stack.pop()
                continue
            if op in (0x06, 0x11) and ln >= 8:
                tgt = self.addr(cmd[4], b2n(cmd[5:8]))
                self.calls.append((head, tgt, op))
                if tgt is not None:
                    stack.append((nxt, cur_c, cur_a))
                    head = tgt
                    continue
                head = nxt
                continue
            if op == 0x0C and ln >= 12:
                course_id = cmd[7]
                cur_c = course_id
                cur_a = None
                c = self.courses.setdefault(course_id, {
                    "course": course_id,
                    "id": COURSE_NAMES.get(course_id, ("?", "?"))[0],
                    "name": COURSE_NAMES.get(course_id, ("?", "?"))[1],
                    "areas": {}, "scripts": []})
                c["scripts"].append(head)
                tgt = self.addr(cmd[8], b2n(cmd[9:12]))
                self.calls.append((head, tgt, op))
                if tgt is not None:
                    stack.append((nxt, cur_c, cur_a))
                    head = tgt
                    continue
                head = nxt
                continue

            # ---------------- area + geometry -----------------------------
            if op == 0x1F and ln >= 8:
                cur_a = cmd[2]
                a = A()
                if a is not None:
                    a["offset"] = head
                    a["geo"] = self.addr(cmd[4], b2n(cmd[5:8]))
                head = nxt
                continue

            if op == 0x32:
                head = nxt
                continue

            # ---------------- objects -------------------------------------
            if op == 0x24 and ln >= 24:
                a = A()
                if a is not None:
                    a["objects"].append({
                        "src": "inline", "offset": head, "actMask": cmd[2],
                        "x": s16(b2n(cmd[4:6])), "y": s16(b2n(cmd[6:8])),
                        "z": s16(b2n(cmd[8:10])),
                        "rx": s16(b2n(cmd[10:12])), "ry": s16(b2n(cmd[12:14])),
                        "rz": s16(b2n(cmd[14:16])),
                        "bparams": list(cmd[16:20]),
                        "behavior": b2n(cmd[20:24]),
                    })
                head = nxt
                continue

            if op == 0x39 and ln >= 8:
                a = A()
                if a is not None:
                    a["macro"] = self.addr(cmd[4], b2n(cmd[5:8]))
                head = nxt
                continue

            # ---------------- warps ---------------------------------------
            if op in (0x26, 0x27) and ln >= 8:
                a = A()
                if a is not None:
                    rec = {"offset": head, "node": cmd[2], "destCourse": cmd[3],
                           "destArea": cmd[4], "warpID": cmd[5],
                           "checkpoint": cmd[6] == 0x80}
                    (a["warps"] if op == 0x26 else a["paintingWarps"]).append(rec)
                head = nxt
                continue

            if op == 0x28 and ln >= 10:
                a = A()
                if a is not None:
                    a["instawarps"].append({
                        "offset": head, "collision": cmd[2], "dest": cmd[3],
                        "x": s16(b2n(cmd[4:6])), "y": s16(b2n(cmd[6:8])),
                        "z": s16(b2n(cmd[8:10]))})
                head = nxt
                continue

            # ---------------- per-area data -------------------------------
            if op == 0x2E and ln >= 8:
                a = A()
                if a is not None:
                    a["collision"] = self.addr(cmd[4], b2n(cmd[5:8]))
                head = nxt
                continue

            if op == 0x36 and ln >= 6:
                a = A()
                if a is not None:
                    a["music"] = cmd[5]
                head = nxt
                continue

            if op == 0x31 and ln >= 4:
                a = A()
                if a is not None:
                    a["terrain"] = TERRAIN[cmd[3]] if cmd[3] < len(TERRAIN) else cmd[3]
                head = nxt
                continue

            if op in (0x0A, 0x0B, 0x1D, 0x1E, 0x3C):
                self.note(op, head, cmd)
                head = nxt
                continue

            self.note(op, head, cmd)
            head = nxt

        return


def main():
    rom = Rom()
    w = Walker(rom)
    w.walk(LEVEL_SCRIPT_HEAD)
    print("steps:", w.steps)
    print("segments:", len(w.segs))
    for s, v in sorted(w.segs.items()):
        print(f"  seg 0x{s:02X}: {v[0]:#010x}..{v[1]:#010x} ({v[1]-v[0]:#x})")
    print("courses:", len(w.courses))
    tot_obj = 0
    for cid in sorted(w.courses):
        c = w.courses[cid]
        ar = sorted(k for k in c["areas"] if k is not None)
        nobj = sum(len(a["objects"]) for a in c["areas"].values())
        ngeo = sum(1 for a in c["areas"].values() if a.get("geo") is not None)
        tot_obj += nobj
        print(f"  {cid:3d} {c['id']:4s} {c['name']:24s} areas={ar} geo={ngeo} obj={nobj}")
    print("total inline objects:", tot_obj)
    print("\n=== MIO0 container declarations ===")
    print("count:", len(w.containers))
    for d in w.containers:
        cn = COURSE_NAMES.get(d["course"], ("?", "?"))
        print(f"  script {d['script']:#010x} seg 0x{d['segment']:02X} "
              f"data {d['start']:#010x}..{d['end']:#010x}  "
              f"{cn[0]} {cn[1]} area {d['area']}")
    print("\n=== unknown opcodes ===")
    for op in sorted(w.unknown):
        e = w.unknown[op]
        print(f"  op {op:#04x} count {e['count']:5d} lens {sorted(e['lens'])}")
        for s in e["samples"][:3]:
            print(f"      {s['head']:#010x} {s['raw']}")
    out = {"segments": {f"{s:02X}": {"start": v[0], "end": v[1]}
                        for s, v in sorted(w.segs.items())},
           "containers": w.containers,
           "courses": {str(k): v for k, v in w.courses.items()},
           "unknown": {f"{op:#04x}": v for op, v in w.unknown.items()}}
    os.makedirs(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build"), exist_ok=True)
    p = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build", "walk.json")
    json.dump(out, open(p, "w"), indent=1)
    print("\nwrote", p)


if __name__ == "__main__":
    main()
