#!/usr/bin/env python3
"""Prove the full decomp -> B3313 engine pipeline.

    sm64 source --(IDO / make)--> sm64.us.z64 --(+ b3313_code.ips)--> B3313 code

The source-built ROM is byte-identical to baserom.us.z64 (a matching build), so
applying the B3313 code IPS to it must reproduce every code segment of B3313
exactly.  That is the property this checks: the engine delta is expressible on
top of *compiled output*, which is what makes a C-level port possible.

Usage: python tools/engine_proof.py [built.z64] [ips]
"""
import sys

sys.path.insert(0, "tools")
import rom  # noqa: E402
import code_patch as cp  # noqa: E402

BUILT = "build/matching-us/sm64.us.matching.z64"
IPS = "out/b3313_code.ips"


def main(argv=None):
    a = argv if argv is not None else sys.argv[1:]
    built_path = a[0] if len(a) > 0 else BUILT
    ips_path = a[1] if len(a) > 1 else IPS

    built = open(built_path, "rb").read()
    base = open(cp.DEFAULT_BASE, "rb").read()
    target = open(rom.ROM_PATH, "rb").read()
    patch = open(ips_path, "rb").read()

    print("source-built ROM  %s\n                sha1 %s  (%d bytes)"
          % (built_path, cp.sha1(built), len(built)))
    print("baserom.us.z64    sha1 %s  (%d bytes)" % (cp.sha1(base), len(base)))
    identical = built == base
    print("built == baserom: %s" % ("YES (matching build)" if identical
                                    else "NO -- not a matching build"))

    patched = cp.apply_ips(built, patch)
    print("\nsource-built + %s vs B3313:" % ips_path)
    ok = True
    for name, rs, re_, _va in cp.CODE_SEGMENTS:
        want, got = target[rs:re_], patched[rs:re_]
        same = got == want
        ok = ok and same
        print("  [%08x,%08x) %-9s target %s  patched %s  %s"
              % (rs, re_, name, cp.sha1(want), cp.sha1(got),
                 "MATCH" if same else "MISMATCH"))

    diff = sum(1 for x, y in zip(patched, target) if x != y)
    print("\nwhole-ROM bytes still differing after the patch: %d of %d (%.2f%%)"
          % (diff, len(target), 100.0 * diff / len(target)))
    print("  (that remainder is B3313's asset data: levels, geometry, "
          "collision, audio -- already exported separately)")
    print("\n%s" % ("OK: decomp source -> ROM -> IPS == B3313 engine" if ok
                    else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
