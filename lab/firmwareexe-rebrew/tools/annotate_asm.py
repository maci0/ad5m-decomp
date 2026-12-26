#!/usr/bin/env python3
"""Deterministic 1-second ARM Thumb-2 disassembler + string/call annotator for firmwareExe.

Given a function VA (or symbol substring) in original/firmwareexe-rebrew/firmwareExe:
  - Prints a compact summary header: symbol, demangled name, exact size,
    push regs, sub sp frame, whether __cxa_end_cleanup (C++ EH) is present,
    sorted unique .rodata strings, and callee call counts.
  - Prints full Thumb-2 disassembly with inline demangled `bl`/`blx` names
    and inline resolved `.rodata` string literals (both `ldr [pc]` literal
    pools and `movw`/`movt` pairs!).

Usage (from lab/firmwareexe-rebrew/ or repo root):
    python3 lab/firmwareexe-rebrew/tools/annotate_asm.py 0x000bf5dc
    python3 lab/firmwareexe-rebrew/tools/annotate_asm.py 0x000bf5dc --summary-only
    python3 lab/firmwareexe-rebrew/tools/annotate_asm.py 0x000bf5dc --out /tmp/fn.asm
"""

from __future__ import annotations

import argparse
import re
import struct
import subprocess
import sys
from collections import Counter
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
LAB_DIR = SCRIPT_DIR.parent
REPO_ROOT = LAB_DIR.parents[1]
STOCK_ELF = REPO_ROOT / "original" / "firmwareexe-rebrew" / "firmwareExe"
OBJDUMP = (
    REPO_ROOT
    / "build"
    / "toolchains"
    / "gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi"
    / "bin"
    / "arm-linux-gnueabi-objdump"
)


def load_elf_segments_and_rodata():
    """Return (raw_bytes, pt_load_segments, rodata_ranges)."""
    from elftools.elf.elffile import ELFFile

    raw = STOCK_ELF.read_bytes()
    segs = []
    rodata_ranges = []
    with STOCK_ELF.open("rb") as fp:
        elf = ELFFile(fp)
        for seg in elf.iter_segments():
            if seg["p_type"] == "PT_LOAD":
                segs.append((int(seg["p_vaddr"]), int(seg["p_filesz"]), int(seg["p_offset"])))
        for sec in elf.iter_sections():
            if sec.name in (".rodata", ".rodata.str1.4", ".data.rel.ro"):
                rodata_ranges.append((int(sec["sh_addr"]), int(sec["sh_addr"]) + int(sec["sh_size"])))
    return raw, segs, rodata_ranges


def va_to_off(segs, va: int) -> int | None:
    for vaddr, filesz, offset in segs:
        if vaddr <= va < vaddr + filesz:
            return offset + (va - vaddr)
    return None


def read_u32(raw: bytes, segs, va: int) -> int | None:
    off = va_to_off(segs, va)
    if off is None or off + 4 > len(raw):
        return None
    return struct.unpack_from("<I", raw, off)[0]


def read_cstring(raw: bytes, segs, rodata_ranges, va: int, max_len: int = 120) -> str | None:
    if not any(lo <= va < hi for lo, hi in rodata_ranges):
        return None
    off = va_to_off(segs, va)
    if off is None:
        return None
    end = raw.find(b"\x00", off, min(len(raw), off + max_len))
    if end == -1 or end == off:
        return None
    chunk = raw[off:end]
    # Must be mostly printable ASCII / UTF-8
    try:
        s = chunk.decode("utf-8")
    except UnicodeDecodeError:
        return None
    if not all(c in "\n\r\t" or (32 <= ord(c) < 127) or ord(c) >= 0x80 for c in s):
        return None
    return s


def lookup_func(target: str) -> tuple[int, int, str]:
    p = subprocess.run(["readelf", "-sW", str(STOCK_ELF)], text=True, capture_output=True, check=True)
    is_va = target.lower().startswith("0x")
    want_va = int(target, 16) & ~1 if is_va else None
    best = None
    for line in p.stdout.splitlines():
        parts = line.split()
        if len(parts) < 8 or parts[3] != "FUNC":
            continue
        va = int(parts[1], 16) & ~1
        sz = int(parts[2], 0)
        sym = parts[7]
        if sz == 0:
            continue
        if is_va and va == want_va:
            if best is None or len(sym) > len(best[2]):
                best = (va, sz, sym)
        elif not is_va and target in sym:
            if best is None or len(sym) < len(best[2]):
                best = (va, sz, sym)
    if best is None:
        raise SystemExit(f"error: function not found for {target!r}")
    return best


def batch_demangle(syms: list[str]) -> dict[str, str]:
    uniq = sorted(set(syms))
    if not uniq:
        return {}
    p = subprocess.run(["c++filt"], input="\n".join(uniq), text=True, capture_output=True)
    return dict(zip(uniq, p.stdout.splitlines()))


def main() -> int:
    ap = argparse.ArgumentParser(description="Fast annotated ARM Thumb-2 disassembler for firmwareExe")
    ap.add_argument("target", help="Function VA (0x...) or symbol substring")
    ap.add_argument("--summary-only", action="store_true", help="Print only summary header, strings, and call counts")
    ap.add_argument("--out", type=Path, help="Write full annotated output to file")
    args = ap.parse_args()

    va, size, sym = lookup_func(args.target)
    raw, segs, rodata_ranges = load_elf_segments_and_rodata()

    dis = subprocess.run(
        [
            str(OBJDUMP),
            "-d",
            f"--start-address=0x{va:x}",
            f"--stop-address=0x{va + size:x}",
            str(STOCK_ELF),
        ],
        text=True,
        capture_output=True,
        check=True,
    ).stdout

    # Decode .plt entries -> GOT relocation symbols so blx <_init+0x...> resolves cleanly
    plt_to_sym: dict[int, str] = {}
    try:
        rel_out = subprocess.run(
            [str(OBJDUMP), "-R", str(STOCK_ELF)],
            text=True, capture_output=True, check=True,
        ).stdout
        got_to_sym: dict[int, str] = {}
        for rl in rel_out.splitlines():
            if "R_ARM_JUMP_SLOT" in rl:
                rp = rl.split()
                if len(rp) >= 3:
                    got_to_sym[int(rp[0], 16)] = rp[2]
        plt_out = subprocess.run(
            [str(OBJDUMP), "-d", "-j", ".plt", str(STOCK_ELF)],
            text=True, capture_output=True, check=True,
        ).stdout
        plines = plt_out.splitlines()
        for pi, pl in enumerate(plines):
            pm = re.match(r"^\s*([0-9a-f]+):\s+[0-9a-f]+\s+add\s+ip,\s*pc,\s*#(\d+)", pl)
            if pm and pi + 2 < len(plines):
                pva = int(pm.group(1), 16)
                imm1 = int(pm.group(2))
                l2, l3 = plines[pi + 1], plines[pi + 2]
                m2h = re.search(r";\s*0x([0-9a-f]+)", l2)
                m2d = re.search(r"add\s+ip,\s*ip,\s*#(\d+)", l2)
                imm2 = int(m2h.group(1), 16) if m2h else (int(m2d.group(1)) if m2d else 0)
                m3 = re.search(r"ldr\s+pc,\s*\[ip,\s*#(\d+)\]!", l3)
                if m3:
                    got = pva + 8 + imm1 + imm2 + int(m3.group(1))
                    if got in got_to_sym:
                        plt_to_sym[pva] = got_to_sym[got]
    except Exception:
        pass

    lines = dis.splitlines()
    raw_syms = [sym]
    for line in lines:
        m = re.search(r"<([^>+]+)", line)
        if m:
            raw_syms.append(m.group(1))
        mb = re.search(r"\bblx?\s+([0-9a-fA-F]+)\s", line)
        if mb:
            tva = int(mb.group(1), 16)
            if tva in plt_to_sym:
                raw_syms.append(plt_to_sym[tva])
    dem = batch_demangle(raw_syms)

    # Track movw/movt register values & literal pool loads
    reg_lo: dict[str, int] = {}
    pushes: list[str] = []
    subs: list[str] = []
    call_counts: Counter[str] = Counter()
    strings_seen: list[tuple[int, int, str]] = []
    seen_str_vas: set[int] = set()
    annotated_lines: list[str] = []

    insn_rx = re.compile(r"^\s*([0-9a-fA-F]+):\s+([0-9a-fA-F ]+?)\t(\S+)(?:\s+(.*))?$")
    for line in lines:
        m = insn_rx.match(line)
        if not m:
            continue
        addr = int(m.group(1), 16)
        off = addr - va
        mnem = m.group(3)
        ops = (m.group(4) or "").strip()
        notes: list[str] = []

        if mnem.startswith("push") and len(pushes) < 2:
            pushes.append(f"{mnem} {ops}")
        if mnem.startswith("sub") and "sp," in ops and len(subs) < 4:
            subs.append(f"+0x{off:x}: {mnem} {ops}")

        if mnem in ("bl", "bl.w", "blx"):
            mt = re.match(r"([0-9a-fA-F]+)\s+<([^>+]+)", ops)
            if mt:
                tva = int(mt.group(1), 16)
                target_sym = plt_to_sym.get(tva, mt.group(2))
                dm = dem.get(target_sym, target_sym)
                if tva in plt_to_sym:
                    dm = f"{dm}@plt"
                call_counts[dm] += 1
                notes.append(f"CALL {dm}")

        # Track movw / movt pairs for .rodata pointers
        if mnem == "movw":
            mm = re.match(r"(\w+),\s*#(\d+)", ops)
            if mm:
                reg_lo[mm.group(1)] = int(mm.group(2))
        elif mnem == "movt":
            mm = re.match(r"(\w+),\s*#(\d+)", ops)
            if mm and mm.group(1) in reg_lo:
                full_va = (int(mm.group(2)) << 16) | reg_lo[mm.group(1)]
                s = read_cstring(raw, segs, rodata_ranges, full_va)
                if s is not None:
                    notes.append(f"STR 0x{full_va:x}={s!r}")
                    if full_va not in seen_str_vas:
                        seen_str_vas.add(full_va)
                        strings_seen.append((off, full_va, s))
                else:
                    notes.append(f"ADDR 0x{full_va:x}")
        elif mnem in ("ldr", "ldr.w") and "[pc," in ops:
            mp = re.search(r";\s*([0-9a-fA-F]+)\s", ops)
            if mp:
                pool_va = int(mp.group(1), 16)
                val = read_u32(raw, segs, pool_va)
                if val is not None:
                    s = read_cstring(raw, segs, rodata_ranges, val)
                    if s is not None:
                        notes.append(f"STR 0x{val:x}={s!r}")
                        if val not in seen_str_vas:
                            seen_str_vas.add(val)
                            strings_seen.append((off, val, s))
                    else:
                        notes.append(f"POOL=0x{val:x}")

        suffix = f"   ; {' | '.join(notes)}" if notes else ""
        annotated_lines.append(f"+0x{off:04x} ({addr:08x}): {mnem:8s} {ops}{suffix}")

    has_eh = any(
        tok in k
        for k in call_counts
        for tok in ("__cxa_end_cleanup", "__cxa_begin_catch", "std::terminate")
    )
    outline_map = [
        ("QString::~QString()", "REBREW_OUTLINE_QSTRING_DTOR"),
        ("QByteArray::~QByteArray()", "REBREW_OUTLINE_QBYTEARRAY_DTOR"),
        ("QDebug::QDebug(QtMsgType)", "REBREW_OUTLINE_QDEBUG_CTOR"),
        ("QDebug::~QDebug()", "REBREW_OUTLINE_QDEBUG_DTOR"),
        ("QDebug::operator<<(char const*)", "REBREW_OUTLINE_QDEBUG_STR"),
        ("QDebug::operator<<(QString const&)", "REBREW_OUTLINE_QDEBUG_QSTR"),
        ("QDebug::operator<<(int)", "REBREW_OUTLINE_QDEBUG_INT"),
        ("QString::toStdString() const", "REBREW_OUTLINE_QSTRING_TOSTDSTRING"),
        ("operator+(QString const&, char const*)", "REBREW_OUTLINE_QSTRING_PLUS_CSTR"),
        ("operator+(char const*, QString const&)", "REBREW_OUTLINE_CSTR_PLUS_QSTRING"),
        ("operator+(QString const&, QString const&)", "REBREW_OUTLINE_QSTRING_PLUS_QSTR"),
        ("QString::operator=(char const*)", "REBREW_OUTLINE_QSTRING_ASSIGN_CSTR"),
    ]
    rec_defs = [f"-D{macro}" for cname, macro in outline_map if call_counts.get(cname, 0) > 0]
    rec_line = (
        f"-Iinclude/qt_outline_overrides {' '.join(rec_defs)}"
        if rec_defs
        else "(none needed)"
    )
    header = [
        f"=== {dem.get(sym, sym)} ===",
        f"VA: 0x{va:08x}  Size: {size} B  Symbol: {sym}",
        f"Prologue: {', '.join(pushes) or 'none'}  |  Stack: {', '.join(subs) or 'none'}",
        f"Exceptions: {'YES (__cxa_end_cleanup present -> do NOT use -fno-exceptions)' if has_eh else 'NO'}",
        f"Recommended qt_outline flags: {rec_line}",
        f"Total calls: {sum(call_counts.values())} ({len(call_counts)} unique)",
        "",
        "--- .rodata Strings ---",
    ]
    for off, sva, s in strings_seen:
        header.append(f"  +0x{off:04x} 0x{sva:08x}: {s!r}")
    header.append("")
    header.append("--- Call Counts ---")
    for name, cnt in call_counts.most_common():
        header.append(f"  {cnt:3d}x  {name}")

    out_text = "\n".join(header)
    if not args.summary_only:
        out_text += "\n\n--- Annotated Disassembly ---\n" + "\n".join(annotated_lines)
    out_text += "\n"

    if args.out:
        args.out.write_text(out_text, encoding="utf-8")
        print(f"Wrote {len(annotated_lines)} insns + summary to {args.out}")
    else:
        sys.stdout.write(out_text)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
