#!/usr/bin/env python3
"""Per-function diff: stock (compiled) code vs B3313's code.

The stock US decomp compiles byte-identical to baserom.us.z64, and B3313's
three code segments sit at the same ROM offsets as the stock segments (see
code_patch.py). So a function's stock bytes and B3313's bytes for that same
function live at the *same* ROM offset in the two ROMs, and can be compared
instruction by instruction.

This is the Phase-3 workbench: read the assembly diff of one B3313-modified
function, port it to C in sm64/src, rebuild, re-diff.

Commands
--------
rank    rank functions by how much they differ (default)
show    disassemble stock vs B3313 for one function and diff them

Examples
--------
    python tools/b3313_diff.py rank --limit 20
    python tools/b3313_diff.py rank --object src/engine/surface_collision.c
    python tools/b3313_diff.py show find_wall_collisions
    python tools/b3313_diff.py show bhv_eyerok_boss_loop --full
"""

from __future__ import annotations

import argparse
import difflib
import sys
from bisect import bisect_right
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

import patch_map
import rom as rom_mod

try:
    from capstone import CS_ARCH_MIPS, CS_MODE_BIG_ENDIAN, CS_MODE_MIPS32, Cs
except ImportError:  # pragma: no cover
    Cs = None

ROOT = Path(__file__).resolve().parent.parent
MATCH_ROM = ROOT / "build" / "matching-us" / "sm64.us.matching.z64"
MATCH_MAP = ROOT / "build" / "matching-us" / "sm64.us.map"

CODE_SEGMENTS = patch_map.CODE_SEGMENTS


class Pair:
    """Stock and B3313 views of the same code region."""

    def __init__(self, map_path: Path, match_rom: Path):
        text = map_path.read_text(encoding="utf-8", errors="replace")
        self.segs = [s for s in patch_map.parse_segments(text)
                     if s["name"] in CODE_SEGMENTS]
        syms, _ = patch_map.parse_symbols(text.split("\n"))
        # per segment: (vaddr, size, name, object, section) sorted by vaddr
        self.by_seg = {}
        for va, size, name, obj, sec in syms:
            sn = self.seg_of(va)
            if sn:
                self.by_seg.setdefault(sn, []).append((va, size, name, obj, sec))
        for lst in self.by_seg.values():
            lst.sort()
        self.stock = match_rom.read_bytes()
        self.b3313 = rom_mod.Rom().data
        self.md = Cs(CS_ARCH_MIPS, CS_MODE_MIPS32 | CS_MODE_BIG_ENDIAN) if Cs else None

    def seg_of(self, vaddr: int):
        for s in self.segs:
            if s["vaddr"] <= vaddr < s["vaddr"] + s["size"]:
                return s["name"]
        return None

    def rom_off(self, vaddr: int):
        for s in self.segs:
            if s["vaddr"] <= vaddr < s["vaddr"] + s["size"]:
                return vaddr - s["vaddr"] + s["rom"]
        return None

    def sym_list(self, segment: str):
        return self.by_seg.get(segment, [])

    def name_at(self, vaddr):
        """Best symbol name for an absolute vaddr (used to annotate jumps)."""
        segment = self.seg_of(vaddr)
        if not segment:
            return None
        lst = self.sym_list(segment)
        i = bisect_right([x[0] for x in lst], vaddr) - 1
        if i < 0:
            return None
        va, size, name, _obj, _sec = lst[i]
        if va + size > vaddr:
            return name if va == vaddr else "%s+0x%x" % (name, vaddr - va)
        return None

    def find(self, name: str):
        for segment in CODE_SEGMENTS:
            for e in self.sym_list(segment):
                if e[2] == name:
                    return (segment,) + e
        raise KeyError("no symbol %r in the linker map" % name)

    def asm(self, blob: bytes, off: int, vaddr: int, size: int):
        out = []
        pos = 0
        while pos < size:
            got = False
            for ins in self.md.disasm(blob[off + pos:off + size], vaddr + pos):
                text = (ins.mnemonic + " " + ins.op_str).rstrip()
                note = ""
                for tok in ins.op_str.replace(",", " ").split():
                    if not tok.startswith("0x"):
                        continue
                    try:
                        tgt = int(tok, 16)
                    except ValueError:
                        continue
                    if tgt < 0x80000000:
                        continue
                    nm = self.name_at(tgt)
                    if nm:
                        note = "  ; " + nm
                        break
                out.append("%08X  %-42s %s%s"
                           % (ins.address, text, ins.bytes.hex(), note))
                pos = ins.address - vaddr + ins.size
                got = True
            if not got:
                # Undecodable word: emit it raw and keep going so patches past
                # padding/data are still visible.
                word = blob[off + pos:off + pos + 4]
                out.append("%08X  %-42s %s  ; (not decoded)"
                           % (vaddr + pos, ".word 0x%08X" % int.from_bytes(word, "big"),
                              word.hex()))
                pos += 4
        return out


def diff_lines(a, b):
    return list(difflib.unified_diff(a, b, "stock", "b3313", lineterm="", n=2))


def hex_diff(p: Pair, off: int, va: int, size: int):
    """Byte-level diff, used when the two listings disassemble identically.

    Capstone stops at the first undecodable word, so patches inside padding,
    un-disassembled tails or data blobs still show up here.
    """
    out = []
    runs = []
    i = 0
    while i < size:
        if p.stock[off + i] != p.b3313[off + i]:
            j = i
            while j < size and p.stock[off + j] != p.b3313[off + j]:
                j += 1
            runs.append((i, j))
            i = j
        else:
            i += 1
    for a, b in runs:
        base = va + a
        out.append("  +%08X..%08X  stock %s  ->  b3313 %s"
                   % (base, va + b,
                      p.stock[off + a:off + b].hex(),
                      p.b3313[off + a:off + b].hex()))
    return out


def iter_functions(p: Pair, obj_filter=None, sec_filter=None):
    for segment in CODE_SEGMENTS:
        for va, size, name, obj, sec in p.sym_list(segment):
            if not size:
                continue
            if obj_filter and obj != obj_filter:
                continue
            if sec_filter and sec != sec_filter:
                continue
            yield segment, va, size, name, obj, sec


def cmd_rank(p: Pair, a) -> int:
    rows = []
    for segment, va, size, name, obj, sec in iter_functions(p, a.object, a.section):
        off = p.rom_off(va)
        stock_bytes = p.stock[off:off + size]
        b3_bytes = p.b3313[off:off + size]
        n = sum(1 for x, y in zip(stock_bytes, b3_bytes) if x != y)
        if not n:
            continue
        sim = None
        if a.sort == "sim":
            # Instruction-level similarity: how much of the stock body survives.
            # High ratio == a small localised edit (cheap to port to C);
            # low ratio == the function was rewritten or resized.
            sim = difflib.SequenceMatcher(
                None, p.asm(p.stock, off, va, size),
                p.asm(p.b3313, off, va, size)).ratio()
        rows.append((n, name, segment, obj, sec, size, sim))
    if a.sort == "sim":
        rows.sort(key=lambda t: (-t[6], -t[0]))
    else:
        rows.sort(key=lambda t: (-t[0], t[1]))
    print("%d functions differ, %d differing bytes total"
          % (len(rows), sum(r[0] for r in rows)))
    if a.sort == "sim":
        print("%-7s %-6s %-36s %-9s %-9s %s"
              % ("bytes", "same", "function", "segment", "size", "source file"))
        for n, name, segment, obj, _sec, size, sim in rows[: a.limit]:
            print("%7d %5.0f%% %-36s %-9s 0x%-7X %s"
                  % (n, sim * 100, name, segment, size, obj or "-"))
    else:
        print("%-7s %-36s %-9s %-9s %s"
              % ("bytes", "function", "segment", "size", "source file"))
        for n, name, segment, obj, _sec, size, _sim in rows[: a.limit]:
            print("%7d %-36s %-9s 0x%-7X %s"
                  % (n, name, segment, size, obj or "-"))
    return 0


def cmd_show(p: Pair, a) -> int:
    segment, va, ssize, name, obj, sec = p.find(a.symbol)
    off = p.rom_off(va)
    size = a.size or ssize or 16
    same = p.stock[off:off + size] == p.b3313[off:off + size]
    print("%s  vaddr=0x%08X rom=0x%06X size=0x%X  segment=%s section=%s"
          % (name, va, off, size, segment, sec))
    print("  file=%s" % (obj or "-"))
    stock = p.asm(p.stock, off, va, size)
    b3 = p.asm(p.b3313, off, va, size)
    if same:
        print("  (bytes identical to stock)")
    if a.full:
        print("\n--- stock (%d instructions) ---" % len(stock))
        print("\n".join(stock))
        print("\n--- b3313 (%d instructions) ---" % len(b3))
        print("\n".join(b3))
    else:
        d = diff_lines(stock, b3)
        if not d:
            # Identical listings: either the bytes really are the same, or the
            # patch sits past where the disassembler stopped (padding, data,
            # or an undecodable word). Fall back to a byte-level diff.
            print("  (disassembly identical: %d of %d bytes decoded)"
                  % (len(stock) * 4, size))
            hd = hex_diff(p, off, va, size)
            if hd:
                print("  byte-level differences:")
                print("\n".join(hd))
        else:
            print("\n".join(d))
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--map", default=str(MATCH_MAP))
    ap.add_argument("--match-rom", default=str(MATCH_ROM))
    sub = ap.add_subparsers(dest="cmd")

    r = sub.add_parser("rank", help="rank functions by differing bytes")
    r.add_argument("--limit", type=int, default=25)
    r.add_argument("--object", help="only functions from this source file")
    r.add_argument("--section", help="only functions in this section")
    r.add_argument("--sort", choices=("bytes", "sim"), default="bytes",
                   help="'bytes' = biggest diffs first; 'sim' = most stock "
                        "instructions preserved first (cheapest C ports)")

    s = sub.add_parser("show", help="disassemble and diff one function")
    s.add_argument("symbol")
    s.add_argument("--size", type=lambda x: int(x, 16), help="override size (hex)")
    s.add_argument("--full", action="store_true", help="dump both listings")

    a = ap.parse_args(argv)
    if Cs is None:
        print("capstone is required: pip install capstone", file=sys.stderr)
        return 2
    for pth in (a.map, a.match_rom):
        if not Path(pth).exists():
            print("missing %s (build the engine in WSL first)" % pth,
                  file=sys.stderr)
            return 2
    pair = Pair(Path(a.map), Path(a.match_rom))
    if a.cmd == "show":
        return cmd_show(pair, a)
    return cmd_rank(pair, a)


if __name__ == "__main__":
    sys.exit(main())
