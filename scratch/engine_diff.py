"""Identify B3313's engine by byte-comparing its code region against local baselines."""
import os
import re
import sys

B3313 = r"D:\b3313_102_decomp\b3313v1.0.2 6150ce351a4b5263dfebff62.z64"

CANDS = {
    "stock_jp":       r"D:\b3313_102_decomp\sm64.jp.z64",
    "stock_us":       r"D:\1\SM64 decomp\sm64-vanilla-clean\baserom.us.z64",
    "gcc_us_build":   r"D:\1\SM64 decomp\sm64-vanilla-clean\build\us\sm64.us.z64",
    "hsm64_new":      r"D:\1\SM64 decomp\HackerSM64\build\us_n64\sm64.z64",
    "hsm64_old":      r"D:\1\SM64 decomp\old\hackersm64-decomp\build\us_n64\sm64.z64",
    "hsm64_baserom":  r"D:\1\SM64 decomp\HackerSM64\baserom.us.z64",
    "master4_us":     r"D:\1\SM64 decomp\old\sm64-master4\sm64-master\build\us\sm64.us.z64",
}

HEAD = 0x400000


def head(path, n=HEAD):
    with open(path, "rb") as f:
        return f.read(n)


def hexdump(buf, off, n):
    out = []
    for i in range(off, off + n, 16):
        row = buf[i:i + 16]
        asc = "".join(chr(c) if 32 <= c < 127 else "." for c in row)
        out.append("%08X  %s  %s" % (i, " ".join("%02X" % c for c in row), asc))
    return "\n".join(out)


def main():
    b3 = head(B3313)
    print("B3313 size: %d (0x%X)" % (os.path.getsize(B3313), os.path.getsize(B3313)))
    print("\n--- B3313 header ---")
    print(hexdump(b3, 0, 0x40))

    print("\n--- candidate similarity over first 0x%X bytes ---" % HEAD)
    print("%-16s %10s %8s %12s %12s" % ("candidate", "size", "match%", "lcp", "code_lcp"))
    results = {}
    for name, path in CANDS.items():
        if not os.path.exists(path):
            print("%-16s  MISSING" % name)
            continue
        c = head(path)
        n = min(len(b3), len(c))
        same = sum(1 for i in range(n) if b3[i] == c[i])
        # longest common prefix
        lcp = 0
        while lcp < n and b3[lcp] == c[lcp]:
            lcp += 1
        # longest common prefix starting at the game-code entry (skip boot/IPL3 at 0x0-0x1000)
        cl = 0x1000
        while cl < n and b3[cl] == c[cl]:
            cl += 1
        results[name] = (same / n * 100.0, lcp, cl)
        print("%-16s %10d %7.2f%% %12s %12s" % (
            name, os.path.getsize(path), same / n * 100.0, hex(lcp), hex(cl)))

    # per-64K block match against the best stock and best hack candidates
    print("\n--- per-64K match ratio (stock_jp | hsm64_new) ---")
    jp = head(CANDS["stock_jp"])
    hn = head(CANDS["hsm64_new"])
    for base in range(0, HEAD, 0x10000):
        r = []
        for c in (jp, hn):
            n = min(0x10000, len(c) - base, len(b3) - base)
            if n <= 0:
                r.append("   --  ")
                continue
            same = sum(1 for i in range(base, base + n) if b3[i] == c[i])
            r.append("%5.1f%%" % (same / n * 100.0))
        print("  %08X  %s  %s" % (base, r[0], r[1]))

    # engine fingerprint strings in the code region
    print("\n--- engine fingerprint strings in B3313 [0x1000,0x400000) ---")
    pats = [rb"SM64Ex", rb"SM64EX", rb"HackerSM64", rb"hacks-m642", rb"hacks-m6p",
            rb"Extended Collision", rb"ExtendedCollision", rb"ext_collision",
            rb"Level Script", rb"sm64\.ex", rb"SM64 Hacks", rb"Renderware",
            rb"decomp", rb"n64decomp", rb"Bowser", rb"VERSION"]
    found = {}
    for p in pats:
        for m in re.finditer(p, b3[0x1000:HEAD]):
            s = max(0, m.start() + 0x1000 - 24)
            e = m.end() + 0x1000 + 40
            snippet = b3[s:e]
            snippet = bytes(c if 32 <= c < 127 else 0x2E for c in snippet)
            key = p.decode()
            found.setdefault(key, []).append((0x1000 + m.start(), snippet.decode("ascii", "replace")))
    for k in sorted(found):
        print("  %s: %d hit(s)" % (k, len(found[k])))
        for addr, snip in found[k][:4]:
            print("      %08X  %s" % (addr, snip))

    # readable strings that look like a version banner
    print("\n--- printable runs containing digits near start of code ---")
    runs = re.findall(rb"[\x20-\x7E]{10,64}", b3[0x1000:0x20000])
    seen = set()
    for r in runs:
        s = r.decode("ascii", "replace")
        if any(t in s for t in ("Ex", "ex+", "Hack", "hack", "Ver", "ver ", "B3313", "b3313")):
            if s not in seen:
                seen.add(s)
                print("   ", s)
        if len(seen) > 40:
            break


if __name__ == "__main__":
    main()
