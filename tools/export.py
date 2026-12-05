"""B3313 v1.0.2 exporter: levels, geometry, objects, warps, collision, assets.

Faithful to ref/BIFE/main.js (the devs' own B3313 level editor), which defines
the command set.  Writes:

  out/index.json                        segments + course/area inventory
  out/levels/<NN_CODE>/levels.json      full level data (objects named via BehaviorList)
  out/levels/<NN_CODE>/area<N>.geo.bin  raw geometry stream
  out/levels/<NN_CODE>/area<N>.geo.txt  disassembled geometry stream
  out/levels/<NN_CODE>/area<N>.macro.bin raw object-macro stream
  out/levels/<NN_CODE>/area<N>.coll.bin raw collision + special-object stream
"""
import sys, os, json, struct

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD, MACRO_PRESET_TABLE

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, ".."))
OUT = os.path.join(ROOT, "out")

# Collision-stream bounding heuristics (see find_coll_bounds).
COLL_GAP_MAX = 0x80000    # a gap this large means the next pointer is another course
COLL_RUN_SCAN = 0x400000  # how far to look for the end of a record run
COLL_FALLBACK = 0x10      # minimum slice when no records are recognised

# --------------------------------------------------------------------------
# course table (from ref/BIFE/main.js course template list)
# --------------------------------------------------------------------------
COURSES = {
    9:  ("C1", "BOB OMB BATTLEFIELD", "1-1"),  24: ("C2", "WHOMPS FORTRESS", "1-2"),
    12: ("C3", "JOLLY ROGER BAY", "1-3"),      5:  ("C4", "COOL COOL MOUNTAIN", "2-1"),
    4:  ("C5", "BIG BOOS HAUNT", "2-2"),       7:  ("C6", "HAZY MAZE", "2-3"),
    22: ("C7", "LETHAL LAVA LAND", "3-1"),     8:  ("C8", "SHIFTING SAND LAND", "3-2"),
    23: ("C9", "DIRE DIRE DOCKS", "3-3"),     10:  ("C10", "SNOWMANS LAND", "4-1"),
    11: ("C11", "WET DRY WORLD", "4-2"),      36:  ("C12", "TALL TALL MOUNTAIN", "4-3"),
    13: ("C13", "TINY HUGE ISLAND", "5-1"),   14:  ("C14", "TICK TOCK CLOCK", "5-2"),
    15: ("C15", "RAINBOW RIDE", "5-3"),       16:  ("OW", "CASTLE GROUNDS", "OW1"),
    6:  ("OW", "INSIDE CASTLE", "OW2"),       26:  ("OW", "CASTLE COURTYARD", "OW3"),
    17: ("B1", "BOWSER FIRST COURSE", "B1"),  19:  ("B2", "BOWSER SECOND COURSE", "B2"),
    21: ("B3", "BOWSER THIRD COURSE", "B3"),  28:  ("MC", "METAL CAP COURSE", "MC"),
    29: ("WC", "WING CAP", "WC"),             18:  ("VC", "VANISH CAP", "VC"),
    30: ("B1", "BOWSER FIRST BATTLE", "BT1"), 33:  ("B2", "BOWSER SECOND BATTLE", "BT2"),
    34: ("B3", "BOWSER THIRD BATTLE", "BT3"), 20:  ("S2", "SECRET AQUARIUM", "S2"),
    31: ("S1", "RAINBOW CLOUDS", "S1"),       25:  ("S3", "END CAKE PICTURE", "S3"),
    27: ("PSS", "PEACH SECRET SLIDE", "PSS"),
}

# BIFE's presentation order (decimal course ids)
COURSE_ORDER = [9, 24, 12, 5, 4, 7, 22, 8, 23, 10, 11, 36, 13, 14, 15, 16, 6,
                26, 17, 19, 21, 28, 29, 18, 30, 33, 34, 20, 31, 25, 27]

TERRAIN = {0: "Normal", 1: "Normal", 2: "Snow", 3: "Sand", 4: "Haunted House",
           5: "Water", 6: "Slippery Slide"}


def load_behaviors():
    p = os.path.join(ROOT, "ref", "BIFE", "BehaviorList.json")
    if not os.path.exists(p):
        return {}
    d = json.load(open(p, encoding="utf-8"))
    out = {}
    for e in d["BehaviorNames"]:
        out[e["Behavior"]] = {"name": e["Name"],
                              "bp": [e.get("BP1 Name", ""), e.get("BP2 Name", ""),
                                     e.get("BP3 Name", ""), e.get("BP4 Name", "")]}
    return out


def b2n(b):
    return int.from_bytes(b, "big")


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


# --------------------------------------------------------------------------
# geometry (scene) stream: opcode -> length, per BIFE's `commandLength` IIFE
# --------------------------------------------------------------------------
GEO_NAMES = {
    0x00: "G00", 0x01: "END", 0x02: "G02", 0x03: "G03", 0x04: "G04",
    0x05: "G05", 0x06: "G06", 0x07: "G07", 0x08: "CAMERA", 0x09: "G09",
    0x0A: "G0A", 0x0B: "G0B", 0x0C: "G0C", 0x0D: "G0D", 0x0E: "G0E",
    0x0F: "G0F", 0x10: "G10", 0x11: "G11", 0x12: "G12", 0x13: "G13",
    0x14: "G14", 0x15: "FAST3D", 0x16: "G16", 0x17: "G17", 0x18: "G18",
    0x19: "BACKGROUND", 0x1A: "NOP", 0x1D: "G1D", 0x1E: "G1E", 0x1F: "G1F",
    0x20: "G20",
}


def geo_len(rom, a):
    op = rom.u8(a)
    if op in (0x01, 0x03, 0x04, 0x05, 0x06, 0x07, 0x09, 0x0B, 0x0C, 0x17, 0x20):
        return 4
    b1 = rom.u8(a + 1)
    if op in (0x00, 0x02, 0x0D, 0x0E, 0x16, 0x18, 0x1A, 0x1E):
        return 8
    if op == 0x0A:
        return 8 if b1 == 0 else 0x0C
    if op in (0x11, 0x12, 0x14):
        return 8 if (b1 >> 4) != 8 else 0x0C
    if op in (0x15, 0x19):
        return 8
    if op in (0x08, 0x13):
        return 0x0C
    if op == 0x0F:
        return 0x14
    if op in (0x10, 0x1F):
        return 0x10
    return 4


class Segs:
    def __init__(self):
        # seeded exactly like BIFE's initial segment table: the head script
        # lives in segment 0x15 and the course table in segment 0x02.  Segment
        # 0x19 (the per-area asset blob table) is deliberately NOT seeded: the
        # main bank defines it at 0x02975C70 but every course bank redefines it
        # with its own base, so the live value must come from the walk.
        self.d = {0x02: (0x108A40, 0x114750), 0x15: (LEVEL_SCRIPT_HEAD, 0x2AC6B0)}

    def define(self, s, a, b):
        self.d[s] = (a, b)

    def addr(self, s, off):
        if s not in self.d:
            return None
        return self.d[s][0] + off

    def dump(self):
        return {f"{k:02X}": {"start": v[0], "end": v[1]}
                for k, v in sorted(self.d.items())}


class Exporter:
    def __init__(self, rom):
        self.rom = rom
        self.segs = Segs()
        self.behaviors = load_behaviors()
        self.courses = {}
        self.global_models = []
        self.cur_course = None
        self.cur_area = None
        self.steps = 0
        self.unknown_ops = {}
        self.op_counts = {}
        self.fast3d = []
        self.area_blobs = {}
        self.containers = []
        # seg 0x19 (the per-area asset blob table) is never defined by a 0x17
        # record; it is the destination of a 0x1A container upload.  Track it
        # live so each area records the base that was current when it ran.
        self.seg19 = None

    def area(self):
        if self.cur_course is None:
            return None
        return self.courses[self.cur_course]["areas"].get(self.cur_area)

    def note(self, op, head, cmd):
        e = self.unknown_ops.setdefault(op, {"count": 0, "lens": {}, "samples": []})
        e["count"] += 1
        e["lens"][len(cmd)] = e["lens"].get(len(cmd), 0) + 1
        if len(e["samples"]) < 4:
            e["samples"].append({"head": head, "raw": cmd.hex(" ")})

    def beh_name(self, va):
        b = self.behaviors.get(va)
        return b["name"] if b else None

    # -- geometry stream ---------------------------------------------------
    def parse_geo(self, a, area_key, area=None):
        rom = self.rom
        cmds = []
        start = a
        guard = 0
        # the seg-0x19 base must be the one that was live when this area's
        # script ran; the final table entry belongs to whichever course defined
        # it last and is wrong for every other area.
        seg19 = (area or {}).get("seg19") or [None, None]
        blob_row = None
        if seg19[0] is not None:
            p = seg19[0] + 0x5F00 + area_key[1] * 0x10
            if p + 8 <= rom.size:
                blob_row = (rom.u32(p), rom.u32(p + 4))
        (area or {})["blob"] = blob_row
        while guard < 200000:
            guard += 1
            if not (0 <= a < rom.size):
                break
            ln = geo_len(rom, a)
            op = rom.u8(a)
            cmd = rom.read(a, ln)
            rec = {"offset": a, "op": op, "len": ln, "raw": cmd.hex(" ")}
            if op == 0x15:
                layer, seg, off = cmd[1], cmd[4], b2n(cmd[5:8])
                tgt = None
                if seg == 0x0E:
                    if blob_row and blob_row[0]:
                        tgt = blob_row[0] + off
                    rec["indirect"] = True
                else:
                    tgt = self.segs.addr(seg, off)
                rec.update(layer=layer, segment=seg, off3=off, addr=tgt)
                if tgt is not None:
                    self.fast3d.append({"area": area_key, "layer": layer, "addr": tgt})
            elif op == 0x19:
                rec["background"] = b2n(cmd[2:4])
            elif op == 0x08:
                rec["arg"] = b2n(cmd[1:4])
                rec["vals"] = [b2n(cmd[i:i + 2]) for i in (4, 6, 8, 10)]
            elif op == 0x0F:
                rec["arg"] = b2n(cmd[1:4])
                rec["ptr"] = b2n(cmd[16:20])
            elif op in (0x0A, 0x11, 0x12, 0x14, 0x13):
                rec["arg"] = b2n(cmd[1:4])
                if ln == 0x0C:
                    rec["ptr"] = b2n(cmd[8:12])
            elif op == 0x18:
                rec["arg"] = b2n(cmd[1:4])
                rec["ptr"] = b2n(cmd[4:8])
            cmds.append(rec)
            if op == 0x01:
                break
            a += ln
        return {"offset": start, "commands": cmds, "end": a + 4}

    # -- macro stream ------------------------------------------------------
    def parse_macros(self, a):
        rom = self.rom
        out = []
        i = 0
        while i < 20000:
            p = a + 10 * i
            if not (0 <= p <= rom.size - 10):
                break
            m = rom.read(p, 10)
            v = b2n(m[0:2])
            rotY = v >> 9
            mid = v - (rotY << 9)
            if mid in (0x00, 0x1E):
                break
            rec = {"macroID": mid, "rotY": rotY,
                   "x": s16(b2n(m[2:4])), "y": s16(b2n(m[4:6])),
                   "z": s16(b2n(m[6:8])), "bp1": m[8], "bp2": m[9]}
            entry = mid - 31
            pp = MACRO_PRESET_TABLE + entry * 8
            if entry >= 0 and pp + 8 <= rom.size:
                o = rom.read(pp, 8)
                beh = b2n(o[0:4])
                rec.update(preset=entry, behavior=beh, objectID=b2n(o[4:6]),
                           defBP=[o[6], o[7]], name=self.beh_name(beh))
            out.append(rec)
            i += 1
        return out

    # -- level-script walk -------------------------------------------------
    def walk(self, head):
        rom = self.rom
        stack = []
        while self.steps < 4_000_000:
            self.steps += 1
            if not (0 <= head < rom.size):
                if not stack:
                    return
                head = stack.pop()
                continue
            ln = rom.u8(head + 1)
            if ln == 0:
                if not stack:
                    return
                head = stack.pop()
                continue
            cmd = rom.read(head, ln)
            nxt = head + ln
            op = cmd[0]
            self.op_counts[op] = self.op_counts.get(op, 0) + 1

            if op == 0x17 and ln >= 12:
                self.segs.define(cmd[3], b2n(cmd[4:8]), b2n(cmd[8:12]))
                head = nxt
                continue
            if op == 0x00 and ln >= 16:
                if cmd[3] != 0x14:
                    self.segs.define(cmd[3], b2n(cmd[4:8]), b2n(cmd[8:12]))
                    tgt = self.segs.addr(cmd[12], b2n(cmd[13:16]))
                    if tgt is not None:
                        stack.append(nxt)
                        head = tgt
                        continue
                head = nxt
                continue
            if op == 0x01 and ln >= 12:
                self.segs.define(cmd[3], b2n(cmd[4:8]), b2n(cmd[8:12]))
                head = nxt
                continue

            if op in (0x02, 0x03, 0x04, 0x05, 0x07):
                if not stack:
                    return
                head = stack.pop()
                continue
            if op in (0x06, 0x11) and ln >= 8:
                tgt = self.segs.addr(cmd[4], b2n(cmd[5:8]))
                if tgt is not None:
                    stack.append(nxt)
                    head = tgt
                    continue
                head = nxt
                continue
            if op == 0x0C and ln >= 12:
                cid = cmd[7]
                self.cur_course = cid
                self.cur_area = None
                info = COURSES.get(cid, ("?%d" % cid, "UNKNOWN %d" % cid, "?"))
                c = self.courses.setdefault(cid, {
                    "course": cid, "code": info[0], "name": info[1], "slot": info[2],
                    "areas": {}, "models": [], "scriptOffsets": []})
                c["scriptOffsets"].append(head)
                tgt = self.segs.addr(cmd[8], b2n(cmd[9:12]))
                if tgt is not None:
                    stack.append(nxt)
                    head = tgt
                    continue
                head = nxt
                continue

            if op == 0x1F and ln >= 8:
                self.cur_area = cmd[2]
                c = self.courses[self.cur_course]
                a = c["areas"].setdefault(cmd[2], {
                    "area": cmd[2], "objects": [], "macros": [], "warps": [],
                    "paintingWarps": [], "instawarps": [], "geo": None,
                    "geoInfo": None, "collision": None, "macroOffset": None,
                    "music": None, "terrain": None, "scriptOffset": head,
                    "seg19": list(self.segs.d.get(0x19, (None, None)))})
                a["geo"] = self.segs.addr(cmd[4], b2n(cmd[5:8]))
                head = nxt
                continue

            if op in (0x21, 0x22) and ln >= 8:
                c = self.courses.get(self.cur_course)
                packed = b2n(cmd[2:4])
                ptr = b2n(cmd[4:8])
                model = {
                    "offset": head,
                    "area": self.cur_area,
                    "command": op,
                    "kind": "displayList" if op == 0x21 else "geoLayout",
                    "modelID": packed & 0x0FFF if op == 0x21 else packed,
                    "layer": packed >> 12 if op == 0x21 else 0,
                    "targetPointer": ptr,
                    "targetRomOffset": self.segs.addr(
                        cmd[4], b2n(cmd[5:8])),
                    "segments": self.segs.dump(),
                }
                if c is not None:
                    c["models"].append(model)
                else:
                    model["globalModel"] = True
                    self.global_models.append(model)
                head = nxt
                continue

            if op == 0x1A and ln >= 12:
                # Segment whose source data lives in a 'MIO0' container block.
                # The game decompresses/copies the block into a RAM buffer, so we
                # do not write a ROM address into self.segs; the container is
                # recorded for the asset exporter instead.
                start, end = b2n(cmd[4:8]), b2n(cmd[8:12])
                self.containers.append({"script": head, "segment": cmd[3],
                                        "start": start, "end": end,
                                        "course": self.cur_course,
                                        "area": self.cur_area})
                a = self.area()
                if a is not None:
                    a.setdefault("mio0", []).append(
                        {"offset": head, "segment": cmd[3],
                         "start": start, "end": end})
                head = nxt
                continue

            if op == 0x32:
                head = nxt
                continue

            if op == 0x24 and ln >= 24:
                a = self.area()
                if a is not None:
                    beh = b2n(cmd[20:24])
                    a["objects"].append({
                        "src": "inline", "offset": head, "actMask": cmd[2],
                        "modelID": cmd[3],
                        "x": s16(b2n(cmd[4:6])), "y": s16(b2n(cmd[6:8])),
                        "z": s16(b2n(cmd[8:10])),
                        "rx": s16(b2n(cmd[10:12])), "ry": s16(b2n(cmd[12:14])),
                        "rz": s16(b2n(cmd[14:16])),
                        "bparams": list(cmd[16:20]),
                        "behavior": beh, "name": self.beh_name(beh)})
                head = nxt
                continue

            if op == 0x39 and ln >= 8:
                a = self.area()
                tgt = self.segs.addr(cmd[4], b2n(cmd[5:8]))
                if a is not None and tgt is not None:
                    a["macroOffset"] = tgt
                    a["macros"] = self.parse_macros(tgt)
                head = nxt
                continue

            if op in (0x26, 0x27) and ln >= 8:
                a = self.area()
                if a is not None:
                    rec = {"offset": head, "node": cmd[2], "destCourse": cmd[3],
                           "destArea": cmd[4], "warpID": cmd[5],
                           "checkpoint": cmd[6] == 0x80}
                    (a["warps"] if op == 0x26 else a["paintingWarps"]).append(rec)
                head = nxt
                continue

            if op == 0x28 and ln >= 10:
                a = self.area()
                if a is not None:
                    a["instawarps"].append({
                        "offset": head, "collision": cmd[2], "dest": cmd[3],
                        "x": s16(b2n(cmd[4:6])), "y": s16(b2n(cmd[6:8])),
                        "z": s16(b2n(cmd[8:10]))})
                head = nxt
                continue

            if op == 0x2E and ln >= 8:
                a = self.area()
                if a is not None:
                    a["collision"] = self.segs.addr(cmd[4], b2n(cmd[5:8]))
                head = nxt
                continue

            if op == 0x36 and ln >= 6:
                a = self.area()
                if a is not None:
                    a["music"] = cmd[5]
                head = nxt
                continue

            if op == 0x31 and ln >= 4:
                a = self.area()
                if a is not None:
                    a["terrain"] = TERRAIN.get(cmd[3], cmd[3])
                    a["terrainRaw"] = cmd[3]
                head = nxt
                continue

            self.note(op, head, cmd)
            head = nxt
        return

    # -- collision slice bounds -------------------------------------------
    def coll_run(self, p, limit):
        """Length in bytes of the B3313 collision-record run starting at p.

        B3313 stores collision as a stream of 16-byte records whose layout was
        established empirically (see tools/levels_tree.py for the analysis):
        six big-endian s16 fields, three s8 normal components and a 0xFF
        terminator.  Field 3 is always zero and the normal is always
        quantised to |n| ~= 127, which makes a record cheap to recognise.
        """
        n = 0
        while p + 16 <= limit:
            f = struct.unpack_from(">6h3bB", self.rom.data, p)
            if f[9] != 0xFF or f[3] != 0:
                break
            nn = f[6] * f[6] + f[7] * f[7] + f[8] * f[8]
            if not (15000 <= nn <= 16600):
                break
            n += 1
            p += 16
        return n * 16

    def find_coll_bounds(self):
        """Bound each area's collision stream by the next collision pointer.

        Every 0x2E TERRAIN pointer sits in one contiguous per-course region, so
        the tightest defensible end for a stream is simply the next pointer in
        ROM order (across all courses -- the course banks themselves are laid
        out back to back).  Areas that share a pointer share a stream.

        The last stream of a course has no successor in its own region, so the
        next pointer belongs to the following course and the gap is filled with
        unrelated data.  Where that happens we fall back to the length of the
        recognised record run and flag the bound as inexact.
        """
        pts = sorted({a["collision"] for c in self.courses.values()
                      for a in c["areas"].values() if a.get("collision")})
        nxt = {}
        for i, p in enumerate(pts):
            nxt[p] = pts[i + 1] if i + 1 < len(pts) else self.rom.size
        for c in self.courses.values():
            for a in c["areas"].values():
                p = a.get("collision")
                if not p:
                    continue
                end = nxt[p]
                if end - p > COLL_GAP_MAX:
                    run = self.coll_run(p, min(end, p + COLL_RUN_SCAN))
                    end = p + max(run, COLL_FALLBACK)
                    a["collisionEndExact"] = False
                a["collisionEnd"] = end


def main():
    rom = Rom()
    ex = Exporter(rom)
    ex.walk(LEVEL_SCRIPT_HEAD)
    ex.find_coll_bounds()

    os.makedirs(os.path.join(OUT, "levels"), exist_ok=True)

    index = []
    for cid in COURSE_ORDER:
        if cid not in ex.courses:
            continue
        c = ex.courses[cid]
        d = os.path.join(OUT, "levels", "%02d_%s" % (cid, c["code"]))
        os.makedirs(d, exist_ok=True)
        entry = {"course": cid, "code": c["code"], "name": c["name"],
                 "slot": c["slot"], "dir": os.path.basename(d),
                 "modelLoads": len(c["models"]), "areas": []}
        for aid in sorted(k for k in c["areas"] if k is not None):
            a = c["areas"][aid]
            if a["geo"] is not None:
                gi = ex.parse_geo(a["geo"], (cid, aid), a)
                a["geoInfo"] = {"offset": gi["offset"], "end": gi["end"],
                                "count": len(gi["commands"])}
                with open(os.path.join(d, "area%d.geo.bin" % aid), "wb") as f:
                    f.write(rom.read(gi["offset"], gi["end"] - gi["offset"]))
                with open(os.path.join(d, "area%d.geo.txt" % aid), "w") as f:
                    for cm in gi["commands"]:
                        nm = GEO_NAMES.get(cm["op"], "OP%02X" % cm["op"])
                        f.write("%08X  %02X %02X  %-11s %s\n" % (
                            cm["offset"], cm["op"], cm["len"], nm, cm["raw"]))
                        if "addr" in cm:
                            f.write("            -> layer %d seg %02X off %06X = %s\n" % (
                                cm["layer"], cm["segment"], cm["off3"],
                                hex(cm["addr"]) if cm["addr"] else "UNRESOLVED"))
                a["geoCommands"] = gi["commands"]
            if a.get("macroOffset") is not None:
                with open(os.path.join(d, "area%d.macro.bin" % aid), "wb") as f:
                    f.write(rom.read(a["macroOffset"], len(a["macros"]) * 10))
            if a.get("collision") is not None:
                p = a["collision"]
                end = a.get("collisionEnd") or min(p + 0x8000, rom.size)
                with open(os.path.join(d, "area%d.coll.bin" % aid), "wb") as f:
                    f.write(rom.read(p, min(end, rom.size) - p))
            if a.get("blob") is None:
                a["blob"] = ex.area_blobs.get((cid, aid))
            entry["areas"].append({
                "area": aid,
                "geo": a["geo"],
                "geoCmds": a["geoInfo"]["count"] if a.get("geoInfo") else 0,
                "objects": len(a["objects"]), "macros": len(a["macros"]),
                "warps": len(a["warps"]), "paintingWarps": len(a["paintingWarps"]),
                "instawarps": len(a["instawarps"]),
                "collision": a.get("collision"),
                "collisionEnd": a.get("collisionEnd"),
                "collisionEndExact": a.get("collisionEndExact", True),
                "music": a.get("music"),
                "terrain": a.get("terrain"), "blob": a.get("blob")})
        slim = {}
        for aid, a in c["areas"].items():
            a2 = dict(a)
            a2.pop("geoCommands", None)
            slim[str(aid)] = a2
        with open(os.path.join(d, "levels.json"), "w", encoding="utf-8") as f:
            json.dump({"course": cid, "code": c["code"], "name": c["name"],
                       "slot": c["slot"], "models": c["models"],
                       "areas": slim}, f, indent=1)
        index.append(entry)

    # Merge rather than replace: tools/audio_export.py owns the "audio" key and
    # runs at a different point in the pipeline, so blindly writing a fresh dict
    # here would drop it (and vice versa).
    idx_path = os.path.join(OUT, "index.json")
    doc = {}
    if os.path.exists(idx_path):
        try:
            with open(idx_path, encoding="utf-8") as f:
                doc = json.load(f)
        except (ValueError, OSError):
            doc = {}
    doc.update({"rom": os.path.basename(rom.path), "segments": ex.segs.dump(),
                "courses": index,
                "globalModels": ex.global_models,
                "fast3D": ex.fast3d,
                "unknownOps": {f"{op:#04x}": {"count": v["count"],
                                              "lens": sorted(v["lens"]),
                                              "samples": v["samples"]}
                               for op, v in sorted(ex.unknown_ops.items())}})
    with open(idx_path, "w", encoding="utf-8") as f:
        json.dump(doc, f, indent=1)

    print("courses:", len(index))
    print("areas:", sum(len(e["areas"]) for e in index))
    print("inline objects:", sum(a["objects"] for e in index for a in e["areas"]))
    print("model loads:", sum(e["modelLoads"] for e in index))
    print("macro objects:", sum(a["macros"] for e in index for a in e["areas"]))
    print("warps:", sum(a["warps"] + a["paintingWarps"] + a["instawarps"]
                        for e in index for a in e["areas"]))
    print("fast3D refs:", len(ex.fast3d))
    print("segments:", len(ex.segs.d))
    print("unknown ops:", {hex(k): v["count"] for k, v in sorted(ex.unknown_ops.items())})
    print("opcode census:", {hex(k): v for k, v in sorted(ex.op_counts.items())})
    with open(os.path.join(ROOT, "build", "opcensus.json"), "w") as f:
        json.dump({hex(k): v for k, v in sorted(ex.op_counts.items())}, f, indent=1)
    print("wrote", OUT)


if __name__ == "__main__":
    main()
