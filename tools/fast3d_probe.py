"""Dump the bytes at every resolved 0x15 fast3D address and histogram the
first command, to pin down the real display-list format."""
import sys, os, collections

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, LEVEL_SCRIPT_HEAD

GLEN = {0x01: 4, 0x03: 4, 0x04: 4, 0x05: 4, 0x06: 4, 0x07: 4, 0x09: 4, 0x0B: 4,
        0x0C: 4, 0x17: 4, 0x20: 4, 0x00: 8, 0x02: 8, 0x0D: 8, 0x0E: 8, 0x16: 8,
        0x18: 8, 0x1A: 8, 0x1E: 8, 0x15: 8, 0x19: 8, 0x08: 0x0C, 0x13: 0x0C,
        0x0F: 0x14, 0x10: 0x10, 0x1F: 0x10}


def b2n(b):
    return int.from_bytes(b, "big")


def glen(rom, a):
    op = rom.u8(a)
    if op in GLEN:
        return GLEN[op]
    b1 = rom.u8(a + 1)
    if op == 0x0A:
        return 8 if b1 == 0 else 0x0C
    if op in (0x11, 0x12, 0x14):
        return 8 if (b1 >> 4) != 8 else 0x0C
    return None


def main():
    rom = Rom()
    segs = {0x02: (0x108A40, 0x114750), 0x15: (LEVEL_SCRIPT_HEAD, 0x2AC6B0)}
    stack = []
    head = LEVEL_SCRIPT_HEAD
    steps = 0
    first = collections.Counter()
    addrs = []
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
            area = cmd[2]
            if cmd[4] in segs:
                a = segs[cmd[4]][0] + b2n(cmd[5:8])
                base = segs.get(0x19, (0,))[0] + 0x5F00 + area * 0x10
                for _ in range(500):
                    if not (0 <= a < rom.size):
                        break
                    L = glen(rom, a)
                    if L is None:
                        break
                    if rom.u8(a) == 0x15:
                        off = b2n(rom.read(a + 5, 3))
                        if base + 4 <= rom.size:
                            ad = rom.u32(base) + off
                            if 0 <= ad <= rom.size - 8:
                                addrs.append(ad)
                                first[rom.u8(ad)] += 1
                    if rom.u8(a) == 0x01:
                        break
                    a += L
        head = nxt
    print("resolved fast3D addrs:", len(addrs))
    print("first opcode histogram:")
    for k, v in sorted(first.items(), key=lambda x: -x[1])[:20]:
        print("   %02X : %d" % (k, v))
    print("addr range: %08X .. %08X" % (min(addrs), max(addrs)))
    b = collections.Counter(a >> 20 for a in addrs)
    print("by 1MB:", {hex(k): v for k, v in sorted(b.items())})
    print("\nsamples:")
    for ad in addrs[:6]:
        print(" %08X" % ad)
        for i in range(0, 0x60, 8):
            print("   %s" % rom.read(ad + i, 8).hex(" "))
    with open("build/fast3d.txt", "w") as f:
        for a in sorted(set(addrs)):
            f.write("%08X\n" % a)


if __name__ == "__main__":
    main()
