#!/usr/bin/env python3
"""Three-way code-segment diff for the Phase-3 port.

  stock  = build/matching-us/sm64.us.matching.z64   (byte-exact baserom.us)
  mine   = build/b3313-us/sm64.us.b3313.z64         (this repo's B3313 build)
  real   = the actual B3313 ROM

All three share the segment layout, so each code segment is read at the same
ROM offset from each image.  The goal of the port is to drive "mine vs real"
down from the stock baseline toward zero, one guarded edit at a time.  Any byte
where "stock vs mine" differs but "mine vs real" still differs is a ported edit
that is wrong or misplaced.

Usage:
    python tools/b3313_cmp.py            # per-segment summary
    python tools/b3313_cmp.py -v         # + list every changed byte run
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import patch_map
import rom as rom_mod

ROOT = Path(__file__).resolve().parent.parent
STOCK = ROOT / "build" / "matching-us" / "sm64.us.matching.z64"
MINE = ROOT / "build" / "b3313-us" / "sm64.us.b3313.z64"
MAP = ROOT / "build" / "matching-us" / "sm64.us.map"


def load_segs():
    text = MAP.read_text(encoding="utf-8", errors="replace")
    return [s for s in patch_map.parse_segments(text)
            if s["name"] in patch_map.CODE_SEGMENTS], text


def ndef(a, b, off, sz):
    return sum(1 for x, y in zip(a[off:off + sz], b[off:off + sz]) if x != y)


def symbol_index(segs, text):
    syms, _ = patch_map.parse_symbols(text.split("\n"))
    by_seg = {}
    for va, size, name, obj, sec in syms:
        for s in segs:
            if s["vaddr"] <= va < s["vaddr"] + s["size"]:
                by_seg.setdefault(s["name"], []).append((va, size, name))
                break
    for lst in by_seg.values():
        lst.sort()
    return by_seg


def name_at(by_seg, seg_name, vaddr):
    best = None
    for va, size, nm in by_seg.get(seg_name, []):
        if va <= vaddr < va + max(size, 4):
            best = (nm, va)
    return best


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-v", "--verbose", action="store_true",
                    help="list every byte run stock->mine changed")
    args = ap.parse_args()

    for p in (STOCK, MINE, MAP):
        if not p.exists():
            print("missing %s -- build it first (make wslbuild / wslbuild-b3313)" % p)
            return 1

    stock = STOCK.read_bytes()
    mine = MINE.read_bytes()
    real = rom_mod.Rom().data
    segs, text = load_segs()

    print("%-10s %-9s %10s %10s %10s" % ("seg", "size", "stock-r", "mine-r", "stock-m"))
    tr = tm = ts = 0
    for s in segs:
        off, sz = s["rom"], s["size"]
        r = ndef(stock, real, off, sz)
        m = ndef(mine, real, off, sz)
        c = ndef(stock, mine, off, sz)
        print("%-10s %#09x %10d %10d %10d" % (s["name"], sz, r, m, c))
        tr += r; tm += m; ts += c
    print("%-10s %9s %10d %10d %10d" % ("TOTAL", "", tr, tm, ts))
    print("baseline stock->real = %d ; ported so far = %d ; remaining = %d"
          % (tr, tr - tm, tm))

    if args.verbose:
        by_seg = symbol_index(segs, text)
        for s in segs:
            off, sz = s["rom"], s["size"]
            i = 0
            while i < sz:
                if stock[off + i] != mine[off + i]:
                    j = i
                    while j < sz and stock[off + j] != mine[off + j]:
                        j += 1
                    va = s["vaddr"] + i
                    info = name_at(by_seg, s["name"], va)
                    tag = ("%s @%#x" % (info[0], info[1])) if info else "?"
                    ok = "OK" if mine[off + i:off + j] == real[off + i:off + j] else "MISMATCH"
                    print("  %-9s %#010x len=%d %-34s stock=%s mine=%s real=%s %s"
                          % (s["name"], va, j - i, tag,
                             stock[off + i:off + j].hex(),
                             mine[off + i:off + j].hex(),
                             real[off + i:off + j].hex(), ok))
                    i = j
                else:
                    i += 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
