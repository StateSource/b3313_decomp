"""Compare our ROM against the reference builds and test sym.txt alignment."""
import sys, os, struct
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from rom import Rom, load_symbols, VA_DELTA, VERSION_MARKER

ours = Rom()
REF = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "ref", "roms")
refs = {}
for fn in os.listdir(REF):
    if fn.endswith(".z64"):
        refs[fn] = open(os.path.join(REF, fn), "rb").read()

print("=== version markers ===")
print(f"ours                 {ours.read(VERSION_MARKER, 8).hex(' ')}")
for n, b in refs.items():
    print(f"{n:32s} {b[VERSION_MARKER:VERSION_MARKER+8].hex(' ')}")

print("\n=== byte-diff vs ours (sampled 64KB blocks) ===")
for n, b in refs.items():
    same = diff = 0
    for off in range(0, min(len(b), ours.size), 0x10000):
        if ours.data[off:off + 0x10000] == b[off:off + 0x10000]:
            same += 1
        else:
            diff += 1
    print(f"{n:32s} identical_blocks {same:5d}  differing {diff:5d}")

print("\n=== sym.txt alignment test ===")
syms = load_symbols(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "ref", "sym.txt"))
cands = [(a, n) for a, n in syms.items() if 0x80246000 <= a < 0x80246000 + 0x200000]
print("code-range syms:", len(cands))

def score(buf):
    """How many symbol addresses sit on a gcc prologue / plausible insn start."""
    good = 0
    for a, n in cands:
        f = a - VA_DELTA
        if 0 <= f < len(buf) - 4:
            w = struct.unpack_from(">I", buf, f)[0]
            op = w >> 26
            # prologue-ish: addiu sp,sp,-N ; or a normal non-zero instruction
            if (w >> 16) == 0x27BD or op not in (0x00,):
                good += 1
    return good

print(f"ours                             {score(ours.data)}/{len(cands)}")
for n, b in refs.items():
    print(f"{n:32s} {score(b)}/{len(cands)}")
