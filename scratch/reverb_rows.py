import sys
sys.path.insert(0, "tools")
import b3313_diff as d

p = d.Pair(d.MATCH_MAP, d.MATCH_ROM)
seg, va, sz, n, obj, sec = p.find("sLevelAreaReverbs")
off = p.rom_off(va)
s = p.stock[off:off + sz]
r = p.b3313[off:off + sz]
print("rows = %d" % (sz // 3))
for i in range(0, sz, 3):
    mark = "   " if s[i:i + 3] == r[i:i + 3] else " *"
    print("%2d  stock %s   b3313 %s%s" % (i // 3, s[i:i + 3].hex(),
                                          r[i:i + 3].hex(), mark))
