"""Probe: resolve geometry 0x15 fast3D pointers using the segment table as it
stands at each area, and check which land on real F3DEX2 display lists."""
import sys, os, json, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD

MAGIC = bytes.fromhex("e700000000000000")


def b2n(b):
    return int.from_bytes(b, "big")


def main():
    rom = Rom()
    segs = {0x02: (0x108A40, 0x114750), 0x15: (LEVEL_SCRIPT_HEAD, 0x2AC6B0)}
    stack = []
    head = LEVEL_SCRIPT_HEAD
    steps = 0
    hits = collections.Counter()
    samples = []
    cur_area = None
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
        if op == 0x17 and ln >= 12:
            segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
        elif op == 0x00 and ln >= 16 and cmd[3] != 0x14:
            segs[cmd[3]] = (b2n(cmd[4:8]), b2n(cmd[8:12]))
            if cmd[12] in segs:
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
        elif op == 0x0C and ln >= 12:
            if cmd[8] in segs:
                stack.append(nxt)
                head = segs[cmd[8]][0] + b2n(cmd[9:12])
                continue
        elif op == 0x1F and ln >= 8:
            cur_area = cmd[2]
            # geometry stream: scan for 0x15
            if cmd[4] in segs:
                g = segs[cmd[4]][0] + b2n(cmd[5:8])
                a = g
                for _ in range(400):
                    if not (0 <= a < rom.size):
                        break
                    o = rom.u8(a)
                    if o == 0x15:
                        seg = rom.u8(a + 4)
                        off = b2n(rom.read(a + 5, 3))
                        cands = []
                        if seg in segs:
                            cands.append(("seg%02X" % seg, segs[seg][0] + off))
                        if 0x19 in segs:
                            tb = segs[0x19][0] + 0x5F00 + cur_area * 0x10
                            if tb + 4 <= rom.size:
                                ptr = rom.u32(tb)
                                if ptr:
                                    cands.append(("tbl%02X" % cur_area, ptr + off))
                        for tag, ad in cands:
                            ok = (0 <= ad <= rom.size - 8) and rom.read(ad, 8) == MAGIC
                            hits[(seg, tag, ok)] += 1
                            if ok and len(samples) < 10:
                                samples.append((cur_area, tag, hex(ad)))
                        if not cands:
                            hits[(seg, "noseg", False)] += 1
                    if o == 0x01:
                        break
                    # crude length table
                    L = {0x01: 4, 0x03: 4, 0x04: 4, 0x05: 4, 0x06: 4, 0x07: 4,
                         0x09: 4, 0x0B: 4, 0x0C: 4, 0x17: 4, 0x20: 4,
                         0x00: 8, 0x02: 8, 0x0D: 8, 0x0E: 8, 0x16: 8, 0x18: 8,
                         0x1A: 8, 0x1E: 8, 0x15: 8, 0x19: 8,
                         0x08: 0x0C, 0x13: 0x0C, 0x0F: 0x14, 0x10: 0x10, 0x1F: 0x10}
                    if o not in L:
                        b1 = rom.u8(a + 1)
                        if o in (0x0A, 0x11, 0x12, 0x14):
                            if o == 0x0A:
                                a += 8 if b1 == 0 else 0x0C
                                continue
                            a += 8 if (b1 >> 4) != 8 else 0x0C
                            continue
                        break
                    a += L[o]
        head = nxt
    print("steps:", steps)
    print("0x15 resolution outcomes (segment, method, isF3DEX2magic):")
    for k, v in sorted(hits.items()):
        print("  ", k, v)
    print("samples:", samples)


if __name__ == "__main__":
    main()
