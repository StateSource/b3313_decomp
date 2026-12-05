#!/usr/bin/env python3
"""Annotate B3313 code patch hunks with stock sm64 symbol names.

Uses the linker map from the byte-exact matching US build. Code lives in
several output segments (.main, .engine, .goddard), each with its own
vaddr/ROM offset, so hunks are resolved inside their own segment.

Map layout (GNU ld):

     .text          0x8027a7d0      0xef0 build/us/src/game/area.o
                    0x8027a7d0                override_viewport_and_clip
                    0x8027ae44                load_area

Symbol sizes are implied by the next symbol (or the end of the section).

Usage: python tools/patch_map.py [map] [manifest] [out.json]
"""
import bisect
import json
import re
import sys

MAP = "build/matching-us/sm64.us.map"
MAN = "out/b3313_code_manifest.json"
OUT = "out/b3313_code_funcs.json"

SEC_RE = re.compile(r"^ (\.\S+) +0x([0-9a-f]+) +0x([0-9a-f]+) (\S+)$")
SEC_SPLIT_RE = re.compile(r"^ (\.\S+)$")
SYM_RE = re.compile(r"^\s+0x([0-9a-f]+) +([A-Za-z_.$][\w.$]*)$")
SEG_RE = re.compile(r"^(\.\S+)\n? +0x([0-9a-f]+) +0x([0-9a-f]+) load address 0x([0-9a-f]+)", re.M)

CODE_SEGMENTS = (".main", ".engine", ".goddard")


def parse_segments(text):
    segs = []
    for m in SEG_RE.finditer(text):
        name = m.group(1)
        va, size, load = (int(m.group(i), 16) for i in (2, 3, 4))
        if "noload" in name:
            continue
        segs.append({"name": name, "vaddr": va, "size": size, "rom": load})
    segs.sort(key=lambda s: s["rom"])
    return segs


def parse_symbols(lines):
    """Return ([(vaddr, size, name, object, section)], [(vaddr, size, section, object)])."""
    out = []
    secs = []
    sec_va = sec_size = 0
    sec_obj = sec_name = None
    pending = []  # symbols of the current section, sized on flush

    def flush():
        for i, (va, name) in enumerate(pending):
            end = pending[i + 1][0] if i + 1 < len(pending) else sec_va + sec_size
            out.append((va, end - va, name, sec_obj, sec_name))
        pending.clear()

    i = 0
    while i < len(lines):
        ln = lines[i]
        parts = None
        m = SEC_RE.match(ln)
        if m:
            parts = (m.group(1), m.group(2), m.group(3), m.group(4))
        else:
            m2 = SEC_SPLIT_RE.match(ln)
            if m2 and i + 1 < len(lines):
                nxt = re.match(r"^ +0x([0-9a-f]+) +0x([0-9a-f]+) (\S+)$", lines[i + 1])
                if nxt:
                    parts = (m2.group(1), nxt.group(1), nxt.group(2), nxt.group(3))
                    i += 1
        if parts:
            flush()
            sec_name, sec_va, sec_size, sec_obj = parts[0], int(parts[1], 16), int(parts[2], 16), parts[3]
            if sec_size:
                secs.append((sec_va, sec_size, sec_name, sec_obj))
            i += 1
            continue
        m = SYM_RE.match(ln)
        if m and sec_obj:
            pending.append((int(m.group(1), 16), m.group(2)))
        i += 1
    flush()
    return out, secs


def main():
    map_path = sys.argv[1] if len(sys.argv) > 1 else MAP
    man_path = sys.argv[2] if len(sys.argv) > 2 else MAN
    out_path = sys.argv[3] if len(sys.argv) > 3 else OUT

    text = open(map_path, encoding="utf-8", errors="replace").read()
    lines = text.split("\n")
    segs = parse_segments(text)
    syms, raw_secs = parse_symbols(lines)

    def seg_of(va):
        for s in segs:
            if s["vaddr"] <= va < s["vaddr"] + s["size"]:
                return s["name"]
        return None

    by_seg = {}
    for va, size, name, obj, sec in syms:
        sn = seg_of(va)
        if sn in CODE_SEGMENTS:
            by_seg.setdefault(sn, []).append((va, size, name, obj, sec))
    for v in by_seg.values():
        v.sort()

    # Per-segment input-section table, used when a hunk is not inside a symbol
    # (patched data tables, behavior trees, string pools).
    sections = {}
    for va, size, sec, obj in raw_secs:
        sn = seg_of(va)
        if sn in CODE_SEGMENTS:
            sections.setdefault(sn, []).append((va, size, sec, obj))
    for v in sections.values():
        v.sort()

    print("code segments:")
    for s in segs:
        if s["name"] in CODE_SEGMENTS:
            print("  %-10s rom %08X-%08X  vaddr %08X  syms %d" % (
                s["name"], s["rom"], s["rom"] + s["size"], s["vaddr"],
                len(by_seg.get(s["name"], []))))
    print("symbols parsed: %d" % len(syms))

    man = json.load(open(man_path))
    annotated = []
    for h in man["hunks"]:
        rom = h["romStart"]
        seg = None
        for s in segs:
            if s["name"] in CODE_SEGMENTS and s["rom"] <= rom < s["rom"] + s["size"]:
                seg = s
                break
        if seg is None:
            annotated.append(dict(h, segment=None, function=None, object=None))
            continue
        va = rom - seg["rom"] + seg["vaddr"]
        lst = by_seg.get(seg["name"], [])
        i = bisect.bisect_right([x[0] for x in lst], va) - 1
        fn = obj = sec = None
        if i >= 0:
            sva, ssize, sname, sobj, ssec = lst[i]
            if va < sva + ssize:
                fn, obj, sec = sname, sobj, ssec
        if obj is None:
            sl = sections.get(seg["name"], [])
            j = bisect.bisect_right([x[0] for x in sl], va) - 1
            if j >= 0:
                sva, ssize, ssec, sobj = sl[j]
                if va < sva + ssize:
                    obj, sec = sobj, ssec
        kind = "code" if (sec or "").startswith(".text") else ("data" if sec else None)
        annotated.append(dict(h, segment=seg["name"], vaddr=va, function=fn,
                              object=obj, section=sec, kind=kind))

    per_fn, per_obj, per_sec = {}, {}, {}
    for h in annotated:
        if h.get("function"):
            e = per_fn.setdefault(h["function"], {"function": h["function"],
                                                  "object": h["object"], "bytes": 0,
                                                  "hunks": 0, "vaddr": h["vaddr"]})
            e["bytes"] += h["len"]
            e["hunks"] += 1
        if h.get("object"):
            e = per_obj.setdefault(h["object"], {"object": h["object"], "bytes": 0,
                                                 "code": 0, "data": 0, "hunks": 0})
            e["bytes"] += h["len"]
            e["hunks"] += 1
            e[h.get("kind") or "data"] += h["len"]
        if h.get("section"):
            e = per_sec.setdefault(h["section"], {"section": h["section"], "bytes": 0, "hunks": 0})
            e["bytes"] += h["len"]
            e["hunks"] += 1

    out = {"segments": segs, "hunks": annotated,
           "functions": sorted(per_fn.values(), key=lambda x: -x["bytes"]),
           "objects": sorted(per_obj.values(), key=lambda x: -x["bytes"]),
           "sections": sorted(per_sec.values(), key=lambda x: -x["bytes"])}
    json.dump(out, open(out_path, "w"), indent=1)

    unmapped = sum(1 for h in annotated if not h.get("object"))
    code_bytes = sum(h["len"] for h in annotated if h.get("kind") == "code")
    data_bytes = sum(h["len"] for h in annotated if h.get("kind") == "data")
    print("\nhunks: %d  unmapped: %d" % (len(annotated), unmapped))
    print("patched bytes: code %d   data %d" % (code_bytes, data_bytes))
    print("functions touched: %d   objects touched: %d" % (len(per_fn), len(per_obj)))
    print("\n== patched bytes per input section ==")
    for e in out["sections"][:12]:
        print("  %7d %3d  %s" % (e["bytes"], e["hunks"], e["section"]))
    print("\n== patched bytes per object file (code / data) ==")
    for e in out["objects"][:25]:
        print("  %7d %3d  %6d code %6d data  %s" % (e["bytes"], e["hunks"], e["code"], e["data"], e["object"]))
    print("\n== top patched functions ==")
    for e in out["functions"][:30]:
        print("  %6d %3d  %s  (%s)" % (e["bytes"], e["hunks"], e["function"], e["object"]))
    print("\nwrote", out_path)


if __name__ == "__main__":
    main()
