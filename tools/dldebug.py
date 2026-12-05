"""Debug: show the tail of display lists that fail to terminate on G_ENDDL."""
import sys, collections
sys.path.insert(0, "tools")
from rom import Rom
import f3dex as F

r = Rom()
addrs = [int(x, 16) for x in open("build/fast3d.txt").read().split()]

fails = []
for a in addrs:
    lines, cmds = F.disasm(r, a)
    if not cmds or cmds[-1]["op"] != 0xB8:
        fails.append((a, lines, cmds))
print("failing:", len(fails), "of", len(addrs))

# what opcode appears right where we stopped?
stop = collections.Counter()
for a, lines, cmds in fails:
    nxt = cmds[-1]["addr"] + (16 if cmds[-1]["op"] in (0x04,) else 8)
    stop[r.u32(nxt) >> 24] += 1
print("\nopcode at stop point:")
for op, c in stop.most_common(20):
    print("   %02X %d" % (op, c))

for a, lines, cmds in fails[:3]:
    print("\n=== %08X  (%d cmds) ===" % (a, len(cmds)))
    print("\n".join(lines[:12]))
    print("   ...")
    print("\n".join(lines[-14:]))
