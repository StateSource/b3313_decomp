"""Characterise B3313's behavior-script language.

ref/silved.config gives us the devs' own behavior bank: 725 records, each with a
BankAddress in segment 0x13 and an authoritative length.  The records tile the
bank with no gaps, so we can slice every behavior out of the ROM and study the
opcode/length structure of the language as a whole.
"""
import json, os, collections
from rom import Rom

ROOT = r"D:\b3313_102_decomp"
rom = Rom()
cfg = json.load(open(os.path.join(ROOT, "ref", "silved.config"), encoding="utf-8-sig"))
bank = sorted(cfg["GlobalBehaviorBank"]["BehaviorConfigs"],
              key=lambda b: b["BankAddress"])

SEG13 = 0x050467A0            # seg-0x13 base (file offset) from the main bank map
BASE = 0x13000000


def f_off(bank_addr):
    return SEG13 + (bank_addr - BASE)


print("bank: %d records, %08X..%08X  file %08X..%08X" % (
    len(bank), bank[0]["BankAddress"],
    bank[-1]["BankAddress"] + bank[-1]["ExpectedLength"],
    f_off(bank[0]["BankAddress"]),
    f_off(bank[-1]["BankAddress"]) + bank[-1]["ExpectedLength"]))

# --- opcode / length structure -------------------------------------------
op_len = collections.defaultdict(collections.Counter)   # op -> Counter(len)
op_count = collections.Counter()
first_op = collections.Counter()
bad = 0
for b in bank:
    off = f_off(b["BankAddress"])
    ln = b["ExpectedLength"]
    data = rom.read(off, ln)
    op_count[data[0]] += 1
    first_op[data[0]] += 1
    # walk the behavior as 4-byte-ish commands using byte[1] as the length
    p = 0
    while p < ln:
        if p + 2 > ln:
            bad += 1
            break
        op, l = data[p], data[p + 1]
        if l == 0 or p + l > ln:
            bad += 1
            op_len[op][l] += 1
            break
        op_len[op][l] += 1
        p += l

print("behaviors whose inner walk failed:", bad)
print("distinct first-opcodes:", len(first_op))
print("distinct opcodes overall:", len(op_len))
print()
print("first opcode histogram (top 30):")
for op, n in first_op.most_common(30):
    print("   %02X  %5d" % (op, n))
print()
print("opcode -> observed length bytes:")
for op in sorted(op_len):
    ls = op_len[op]
    print("   %02X  n=%-6d lens=%s" % (op, sum(ls.values()),
                                       sorted(ls.items(), key=lambda x: -x[1])[:6]))
