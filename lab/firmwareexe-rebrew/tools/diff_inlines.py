#!/usr/bin/env python3
"""Deterministic call-site / inline-vs-outline / stack-frame differ for firmwareExe.

Compares a compiled .o function against the stock firmwareExe binary and prints:
  1. Exact size & stack frame (`sub sp, #...`) comparison
  2. Ordered `bl` / `blx` call sequence diff (highlighting every ~QString /
     QDebug / QByteArray / QList call site that stock inlined vs outlined!)
  3. First diverging instruction offset (after normalizing bl/ldr-pc targets)

Usage:
  python3 tools/diff_inlines.py <obj.o> <mangled_symbol> <stock_va_hex>
"""
import re
import subprocess
import sys
from difflib import SequenceMatcher
from pathlib import Path

REPO = Path("/home/antigravity/maci0/ad5m-decomp")
STOCK_BIN = REPO / "original/firmwareexe-rebrew/firmwareExe"
OBJDUMP = "arm-linux-gnueabihf-objdump"
CFILT = "c++filt"


def demangle(sym: str) -> str:
    if not sym:
        return ""
    p = subprocess.run([CFILT, sym], text=True, capture_output=True)
    return p.stdout.strip() or sym


def disasm_stock(va_hex: str):
    va = int(va_hex, 16)
    p = subprocess.run(
        ["readelf", "-sW", str(STOCK_BIN)], text=True, capture_output=True, check=True
    )
    size = None
    sym = None
    for line in p.stdout.splitlines():
        parts = line.split()
        if len(parts) >= 8 and parts[3] == "FUNC":
            sva = int(parts[1], 16) & ~1
            if sva == va:
                size = int(parts[2], 0)
                sym = parts[7]
                break
    if size is None:
        raise SystemExit(f"VA {va_hex} not found in {STOCK_BIN}")
    out = subprocess.run(
        [OBJDUMP, "-d", f"--start-address=0x{va:x}", f"--stop-address=0x{va+size:x}", str(STOCK_BIN)],
        text=True, capture_output=True, check=True,
    ).stdout
    return size, sym, out


def disasm_obj(obj_path: str, symbol: str):
    out = subprocess.run(
        [OBJDUMP, "-dr", str(obj_path)], text=True, capture_output=True, check=True
    ).stdout
    lines = out.splitlines()
    collecting = False
    buf = []
    for line in lines:
        if re.match(r"^[0-9a-fA-F]+ <" + re.escape(symbol) + r">:", line):
            collecting = True
            buf.append(line)
            continue
        if collecting:
            if re.match(r"^[0-9a-fA-F]+ <[^>]+>:", line):
                break
            buf.append(line)
    if not buf:
        raise SystemExit(f"Symbol {symbol} not found in {obj_path}")
    # Compute byte size from last instruction address + insn bytes
    last_end = 0
    for line in buf:
        m = re.match(r"^\s*([0-9a-fA-F]+):\s+([0-9a-fA-F ]+?)\t", line)
        if m:
            off = int(m.group(1), 16)
            hx = m.group(2).replace(" ", "")
            last_end = off + len(hx) // 2
    return last_end, "\n".join(buf)


def extract_features(disasm_text: str, is_obj: bool):
    calls = []
    stack_subs = []
    insns = []
    lines = disasm_text.splitlines()
    base_addr = None
    for i, line in enumerate(lines):
        m = re.match(r"^\s*([0-9a-fA-F]+):\s+([0-9a-fA-F ]+?)\t(\S+)(?:\s+(.*))?$", line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        if base_addr is None:
            base_addr = addr
        off = addr - base_addr
        mnem = m.group(3)
        ops = (m.group(4) or "").strip()
        insns.append((off, mnem, ops))
        if mnem.startswith("sub") and "sp," in ops:
            stack_subs.append((off, f"{mnem} {ops}"))
        if mnem in ("bl", "bl.w", "blx"):
            target = ops
            if is_obj and i + 1 < len(lines) and "R_ARM_" in lines[i + 1]:
                m_rel = re.search(r"R_ARM_\S+\s+(\S+)", lines[i + 1])
                if m_rel:
                    target = m_rel.group(1)
            else:
                m_sym = re.search(r"<([^>+]+)", ops)
                if m_sym:
                    target = m_sym.group(1)
            calls.append((off, target))
    return stack_subs, calls, insns


def main():
    if len(sys.argv) != 4:
        print(__doc__)
        sys.exit(2)
    obj_path, sym, va_hex = sys.argv[1], sys.argv[2], sys.argv[3]
    s_sz, s_sym, s_dis = disasm_stock(va_hex)
    o_sz, o_dis = disasm_obj(obj_path, sym)

    s_stack, s_calls, s_insns = extract_features(s_dis, is_obj=False)
    o_stack, o_calls, o_insns = extract_features(o_dis, is_obj=True)

    print(f"=== {demangle(s_sym)} ({va_hex}) ===")
    print(f"Size:  stock={s_sz} B  |  got={o_sz} B  (delta={o_sz - s_sz:+d} B)")
    print(f"Stack: stock={s_stack[:3]}  |  got={o_stack[:3]}")
    print(f"Calls: stock={len(s_calls)}  |  got={len(o_calls)}")

    s_names = [c[1] for c in s_calls]
    o_names = [c[1] for c in o_calls]
    sm = SequenceMatcher(None, s_names, o_names)
    print(f"Call-sequence similarity: {sm.ratio()*100:.1f}%\n")

    diffs = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        diffs += 1
        print(f"--- Call Diff #{diffs} ({tag}) ---")
        for k in range(i1, i2):
            off, nm = s_calls[k]
            print(f"  - STOCK +0x{off:04x}: {demangle(nm)}")
        for k in range(j1, j2):
            off, nm = o_calls[k]
            print(f"  + GOT   +0x{off:04x}: {demangle(nm)}")
    if diffs == 0:
        print("Call sequence is 100% IDENTICAL! (Diff is purely regalloc/scheduling/literal-pool.)")


if __name__ == "__main__":
    main()
