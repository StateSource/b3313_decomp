"""Cross-check ref/silved.config against the ROM.

- GlobalBehaviorBank.BehaviorConfigs: BankAddress is a 0x13000000-based virtual
  address (segment 0x13).  Map it onto the ROM range we found for segment 0x13
  and confirm the FixedLength chain is contiguous.
- GlobalCustomAsmBank.Areas: RomAddress values are file offsets.
- LevelConfigs keys vs our course ids.
"""
import json
from rom import Rom

rom = Rom()
cfg = json.load(open(r"D:\b3313_102_decomp\ref\silved.config", encoding="utf-8"))

BEH_BASE = 0x13000000
SEG13 = (0x050467A0, 0x0504EF40)

bc = cfg["GlobalBehaviorBank"]["BehaviorConfigs"]
print("behavior configs:", len(bc))
named = [b for b in bc if b.get("Name")]
print("named:", len(named))
addrs = sorted(b["BankAddress"] for b in bc)
print("BankAddress range: %08X .. %08X" % (addrs[0], addrs[-1]))
print("delta base: %08X" % (addrs[0] - BEH_BASE))

# contiguity check
prev = None
gaps = 0
for b in sorted(bc, key=lambda x: x["BankAddress"]):
    if prev is not None and b["BankAddress"] != prev:
        gaps += 1
    prev = b["BankAddress"] + (b["FixedLength"] or 0)
print("chain gaps:", gaps, " end:", "%08X" % prev)

# map first few named behaviors to ROM and dump first word
print("\nsample named behaviors:")
for b in named[:8]:
    off = b["BankAddress"] - addrs[0]
    f = SEG13[0] + off
    ln = b["FixedLength"]
    print("  %-34s %08X -> file %08X len %d  %s"
          % (b["Name"], b["BankAddress"], f, ln, rom.read(f, 8).hex(" ")))

print("\nlast named:", named[-1]["Name"], "%08X" % named[-1]["BankAddress"],
      "len", named[-1]["FixedLength"])

# custom asm bank
asm = cfg["GlobalCustomAsmBank"]["Areas"]
print("\ncustom asm entries:", len(asm))
for a in asm[:6]:
    r = a["RomAddress"]
    print("  %-36s rom %08X ram %08X len %3d  %s"
          % (a["Name"], r, a["RamAddress"], a["Length"], rom.read(r, 4).hex(" ")))
print("  ... last:", asm[-1]["Name"], "%08X" % asm[-1]["RomAddress"],
      "len", asm[-1]["Length"], "end %08X" % (asm[-1]["RomAddress"] + asm[-1]["Length"]))
print("contiguous:", all(asm[i]["RomAddress"] + asm[i]["Length"] == asm[i+1]["RomAddress"]
                         for i in range(len(asm) - 1)))

# course ids
import os
dirs = sorted(os.listdir(r"D:\b3313_102_decomp\out\levels"))
print("\nout/levels dirs:", len(dirs))
print(" ".join(dirs))
print("\nsilved course ids:", sorted(int(k) for k in cfg["LevelConfigs"]))
