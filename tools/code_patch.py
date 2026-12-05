#!/usr/bin/env python3
"""B3313 <-> stock-US code-region patcher (IPS format).

Phase-2 finding: B3313's engine is the stock US SM64 code region with in-place
edits, so the whole engine delta can be carried as an IPS patch applied on top
of the stock baserom.  This tool extracts, applies and verifies that patch.

  extract  <base> <target> <out.ips> [--start H --end H]
      Diff base vs target over a byte range, emit an IPS patch.
  apply    <base> <in.ips> <out.bin>
      Apply an IPS patch (supports RLE records) to a base ROM.
  verify   <base> <in.ips> <target> [--start H --end H]
      Apply the patch and assert the patched range matches the target.

Default range is the three executable segments of the matching build's linker
map: .main (rom 0x1000), .engine (rom 0xF5580) and .goddard (rom 0x21F4C0).
Use --segments to narrow them, or --range 0:0x800000 to patch the whole ROM.
"""

import argparse
import hashlib
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import ROM_PATH  # noqa: E402  (canonical B3313 ROM path)

# Code region = .main + .engine (rom 0x1000 .. 0x108A10); kept as the default
# single-span bounds for --segments none.  .goddard lives far above the asset
# region and is only reachable through CODE_SEGMENTS below.
CODE_START = 0x1000
CODE_END = 0x108A10
# seg02 vaddr 0x80246000 sits at ROM 0x1000, so vaddr = rom + this bias.
VADDR_BIAS = 0x80245000
MERGE_GAP = 8
DEFAULT_BASE = "baserom.us.z64"

# All three executable segments, straight from the matching build's linker map.
# Each has its own vaddr<->ROM offset, so a single bias only works for .main.
CODE_SEGMENTS = [
    (".main", 0x1000, 0xF5580, 0x80246000),
    (".engine", 0xF5580, 0x108A10, 0x80378800),
    (".goddard", 0x21F4C0, 0x269EA0, 0x8016F000),
]


def segment_of(rom_off: int):
    for name, rs, re_, va in CODE_SEGMENTS:
        if rs <= rom_off < re_:
            return name, va - rs
    return None, None


def sha1(b: bytes) -> str:
    return hashlib.sha1(b).hexdigest()


def diff_runs(base: bytes, target: bytes, start: int, end: int) -> list:
    """Byte runs where base and target differ, within [start, end)."""
    n = min(end, len(base), len(target))
    runs = []
    i = max(0, start)
    while i < n:
        if base[i] != target[i]:
            j = i
            while j < n and base[j] != target[j]:
                j += 1
            runs.append([i, j])
            i = j
        else:
            i += 1
    return runs


def merge_runs(runs: list, gap: int = MERGE_GAP) -> list:
    """Absorb tiny equal-length gaps so a run covers one logical edit."""
    out = []
    for r in runs:
        if out and r[0] - out[-1][1] <= gap:
            out[-1][1] = r[1]
        else:
            out.append(r)
    return out


def build_ips(patches: list) -> bytes:
    """Emit IPS records, splitting any run longer than 0xFFFF bytes."""
    out = bytearray(b"PATCH")
    for off, data in patches:
        for k in range(0, len(data), 0xFFFF):
            chunk = data[k:k + 0xFFFF]
            out += (off + k).to_bytes(3, "big") + len(chunk).to_bytes(2, "big") + chunk
    out += b"EOF"
    return bytes(out)


def apply_ips(base: bytes, patch: bytes) -> bytes:
    if patch[:5] != b"PATCH":
        raise ValueError("not an IPS patch (missing PATCH magic)")
    out = bytearray(base)
    p = 5
    while p < len(patch):
        if patch[p:p + 3] == b"EOF":
            break
        off = int.from_bytes(patch[p:p + 3], "big")
        ln = int.from_bytes(patch[p + 3:p + 5], "big")
        p += 5
        if ln == 0:
            ln = int.from_bytes(patch[p:p + 2], "big")
            p += 2
            out[off:off + ln] = patch[p:p + 1] * ln
            p += 1
        else:
            out[off:off + ln] = patch[p:p + ln]
            p += ln
    return bytes(out)


def cmd_extract(a):
    base = open(a.base, "rb").read()
    target = open(target_path(a.target), "rb").read()
    runs = []
    span = 0
    for s, e in ranges_for(a):
        e = min(e, len(base), len(target))
        span += e - s
        runs += merge_runs(diff_runs(base, target, s, e), a.gap)
    patches = [(r[0], target[r[0]:r[1]]) for r in runs]
    ips = build_ips(patches)
    with open(a.out, "wb") as f:
        f.write(ips)
    tot = sum(len(d) for _, d in patches)
    print(f"extract {os.path.basename(a.base)} -> {os.path.basename(a.target)}")
    for s, e in ranges_for(a):
        seg, _ = segment_of(s)
        print(f"  range      [{s:#x},{e:#x})  {seg or ''}")
    print(f"  span       {span} bytes")
    print(f"  runs       {len(runs)}   patched bytes {tot} ({tot / span * 100:.2f}%)")
    print(f"  ips        {a.out} ({len(ips)} bytes)")
    if a.manifest:
        hunks = []
        for r in runs:
            seg, bias = segment_of(r[0])
            hunks.append({"romStart": r[0], "romEnd": r[1], "len": r[1] - r[0],
                          "segment": seg,
                          "vaddrStart": (r[0] + bias) if bias else r[0] + VADDR_BIAS})
        man = {
            "base": os.path.basename(a.base),
            "baseSha1": sha1(base),
            "target": os.path.basename(target_path(a.target)),
            "targetSha1": sha1(target),
            "ranges": [list(x) for x in ranges_for(a)],
            "segments": [{"name": n, "romStart": rs, "romEnd": re_, "vaddr": va}
                         for n, rs, re_, va in CODE_SEGMENTS],
            "runs": len(runs),
            "patchedBytes": tot,
            "hunks": hunks,
        }
        with open(a.manifest, "w") as f:
            json.dump(man, f, indent=1)
        print(f"  manifest   {a.manifest}")
    return 0


def cmd_apply(a):
    base = open(a.base, "rb").read()
    patch = open(a.inp, "rb").read()
    out = apply_ips(base, patch)
    with open(a.out, "wb") as f:
        f.write(out)
    print(f"applied {os.path.basename(a.inp)} to {os.path.basename(a.base)}"
          f" -> {a.out} ({len(out)} bytes, sha1 {sha1(out)})")
    return 0


def ranges_for(a) -> list:
    """Byte ranges to diff/verify.

    Default is all three code segments.  --segments .main,.engine narrows them;
    --range 0:0x800000 replaces them with one custom span.
    """
    if a.range:
        return [a.range]
    if a.segments == "none":
        return [(a.start, a.end)]
    names = None if a.segments == "all" else set(a.segments.split(","))
    return [(rs, re_) for n, rs, re_, _va in CODE_SEGMENTS
            if names is None or n in names]


def cmd_verify(a):
    base = open(a.base, "rb").read()
    patch = open(a.inp, "rb").read()
    target = open(target_path(a.target), "rb").read()
    patched = apply_ips(base, patch)
    ok = True
    for s, e in ranges_for(a):
        e = min(e, len(base), len(target))
        got, want = patched[s:e], target[s:e]
        seg, _ = segment_of(s)
        same = got == want
        ok = ok and same
        print(f"  [{s:#08x},{e:#08x}) {seg or '':<9} target {sha1(want)}  "
              f"patched {sha1(got)}  {'MATCH' if same else 'MISMATCH'}")
        if not same:
            bad = sum(1 for x, y in zip(got, want) if x != y)
            first = next(i for i in range(len(want)) if got[i] != want[i])
            print(f"      {bad} bytes differ, first at {s + first:#x}")
    if ok:
        print("MATCH: patched base reproduces every patched range byte-for-byte")
        return 0
    return 1


def target_path(s: str) -> str:
    """Accept a path, or the literal 'b3313' for tools/rom.ROM_PATH.

    The B3313 filename contains a space, which is painful to quote through
    make's $(shell); the keyword sidesteps that entirely.
    """
    return ROM_PATH if s.strip().lower() == "b3313" else s


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    sub = ap.add_subparsers(dest="cmd", required=True)

    def add_range(p):
        p.add_argument("--segments", default="all",
                       help="comma list of code segments to patch (all|none| "
                            ".main,.engine,.goddard); default all")
        p.add_argument("--range", type=lambda s: tuple(
                        int(x, 0) for x in s.split(":")), default=None, metavar="S:E",
                       help="patch one custom byte range instead of the segments")
        p.add_argument("--start", type=lambda s: int(s, 0), default=CODE_START)
        p.add_argument("--end", type=lambda s: int(s, 0), default=CODE_END,
                       help=f"used only with --segments none (default {CODE_END:#x})")
        return p

    e = sub.add_parser("extract", help="diff base vs target, emit IPS")
    e.add_argument("base")
    e.add_argument("target")
    e.add_argument("out")
    add_range(e)
    e.add_argument("--gap", type=int, default=MERGE_GAP,
                   help="absorb equal gaps up to this many bytes into a run")
    e.add_argument("--manifest", help="also write a JSON hunk manifest here")
    e.set_defaults(fn=cmd_extract)

    p = sub.add_parser("apply", help="apply IPS to a base ROM")
    p.add_argument("base")
    p.add_argument("inp")
    p.add_argument("out")
    p.set_defaults(fn=cmd_apply)

    v = sub.add_parser("verify", help="apply IPS then compare to target")
    v.add_argument("base")
    v.add_argument("inp")
    v.add_argument("target")
    add_range(v)
    v.set_defaults(fn=cmd_verify)

    a = ap.parse_args(argv)
    return a.fn(a)


if __name__ == "__main__":
    raise SystemExit(main())
