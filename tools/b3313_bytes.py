#!/usr/bin/env python3
"""Dump the raw stock-vs-B3313 bytes of one linker-map symbol.

Unlike `make diffshow` (which disassembles, useless for data), this prints the
bytes and the differing runs, so it works for .data/.rodata symbols too.

  python tools/b3313_bytes.py sLevelAreaReverbs
  python tools/b3313_bytes.py sLevelAreaReverbs 0x58
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import b3313_diff as d


def main(argv):
    if not argv:
        __doc__ and print(__doc__)
        return 2
    name = argv[0]
    size = int(argv[1], 0) if len(argv) > 1 else None
    p = d.Pair(d.MATCH_MAP, d.MATCH_ROM)
    seg, va, sz, _n, obj, sec = p.find(name)
    if size:
        sz = size
    off = p.rom_off(va)
    stock = p.stock[off:off + sz]
    real = p.b3313[off:off + sz]
    print('%s  vaddr=0x%08X size=0x%X  seg=%s sec=%s\n  file=%s'
          % (name, va, sz, seg, sec, obj))
    print('stock %s' % stock.hex())
    print('b3313 %s' % real.hex())
    i = n = 0
    while i < sz:
        if stock[i] != real[i]:
            j = i
            while j < sz and stock[j] != real[j]:
                j += 1
            print('  +%03X len=%d  %s -> %s'
                  % (i, j - i, stock[i:j].hex(), real[i:j].hex()))
            n += j - i
            i = j
        else:
            i += 1
    print('  %d of %d bytes differ' % (n, sz))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
