"""B3313 level-script walker (port of ref/BIFE/main.js, corrected for v1.0.2).

Level script lives at file 0x2ABCA0 (segments[0x15].start).  Commands are
length-prefixed: byte0 = opcode, byte1 = total length.

Observed v1.0.2 command set:
  0x00 len 0x10 : define segment (seg=cmd[3], start=cmd[4:8], end=cmd[8:12])
                  then jump to segments[cmd[12]].start + cmd[13:16]
  0x01 len 0x10 : same shape as 0x00
  0x02 len 0x04 : return
  0x06 len 0x08 : jump to segments[cmd[4]].start + cmd[5:8]
  0x07 len 0x04 : return
  0x0C len 0x0C : area def; jump to segments[cmd[8]].start + cmd[9:12]
  0x17 len 0x0C : define segment only (no jump)
  0x21/0x22 len 0x08 : id(2) -> seg(1)+offset(3), or full VA when seg>=0x80
"""
import sys, os, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD

SEG_DEFS = (0x00, 0x01, 0x17)


def b2n(b):
    return int.from_bytes(b, "big")


def resolve(segments, seg, off):
    return segments[seg]["start"] + off if seg in segments else None


def walk(rom, head=LEVEL_SCRIPT_HEAD, max_steps=100000):
    segments = {0x02: {"start": 0x108A40, "end": 0x114750},
                0x15: {"start": 0x2ABCA0, "end": 0x2AC6B0}}
    stack, events, ptr_entries, areas = [], [], [], []
    steps = 0
    seen = set()

    while steps < max_steps:
        steps += 1
        if head in seen or head + 1 >= rom.size:
            if head in seen and not stack:
                break
        seen.add(head)
        ln = rom.u8(head + 1)
        if ln == 0:
            break
        cmd = rom.read(head, ln)
        next_head = head + ln
        c = cmd[0]

        if c in SEG_DEFS and ln >= 12:
            seg = cmd[3]
            start, end = b2n(cmd[4:8]), b2n(cmd[8:12])
            segments[seg] = {"start": start, "end": end}
            events.append({"head": head, "op": c, "seg": seg, "start": start, "end": end})
            if c != 0x17 and ln >= 16:
                tgt = resolve(segments, cmd[12], b2n(cmd[13:16]))
                if tgt is not None:
                    stack.append(next_head)
                    head = tgt
                    continue
            head = next_head
            continue

        if c == 0x06 and ln >= 8:
            tgt = resolve(segments, cmd[4], b2n(cmd[5:8]))
            if tgt is not None:
                stack.append(next_head)
                head = tgt
                continue
            head = next_head
            continue

        if c == 0x0C and ln >= 12:
            areas.append({"head": head, "raw": cmd.hex(" ")})
            tgt = resolve(segments, cmd[8], b2n(cmd[9:12]))
            if tgt is not None:
                stack.append(next_head)
                head = tgt
                continue
            head = next_head
            continue

        if c in (0x02, 0x07):
            if not stack:
                break
            head = stack.pop()
            continue

        if c in (0x21, 0x22) and ln >= 8:
            ident = b2n(cmd[2:4])
            seg = cmd[4]
            off = b2n(cmd[5:8])
            if seg >= 0x80:
                ptr_entries.append({"head": head, "op": c, "id": ident,
                                    "va": b2n(cmd[4:8]), "seg": None, "off": None,
                                    "file": None})
            else:
                ptr_entries.append({"head": head, "op": c, "id": ident,
                                        "seg": seg, "off": off, "va": None,
                                    "file": resolve(segments, seg, off)})
            head = next_head
            continue

        head = next_head

    return {"segments": segments, "events": events, "ptr_entries": ptr_entries,
            "areas": areas, "steps": steps}


if __name__ == "__main__":
    rom = Rom()
    r = walk(rom)
    segs = r["segments"]
    print("steps:", r["steps"], " segments:", len(segs),
          " ptr_entries:", len(r["ptr_entries"]), " areas:", len(r["areas"]))
    print("\n=== segment map ===")
    total = 0
    for s in sorted(segs):
        st, en = segs[s]["start"], segs[s]["end"]
        total += en - st
        print(f"  seg 0x{s:02X}: file {st:#010x} .. {en:#010x}  size {en - st:#08x}")
    print(f"  total mapped: {total:#x} of {rom.size:#x}")
    print("\n=== first 20 pointer entries ===")
    for e in r["ptr_entries"][:20]:
        if e["file"] is not None:
            t = hex(e["file"])
        elif e["va"]:
            t = "VA " + hex(e["va"])
        else:
            t = "?"
        print(f"  op {e['op']:#04x} id {e['id']:#06x} -> {t}")
    out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "build")
    os.makedirs(out, exist_ok=True)
    json.dump(r, open(os.path.join(out, "levelscript.json"), "w"), indent=1)
    print("\nwrote build/levelscript.json")
