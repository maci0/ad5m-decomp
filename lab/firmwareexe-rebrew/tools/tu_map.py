#!/usr/bin/env python3
"""Deterministically map all remaining unmatched functions in firmwareExe.

Combines:
  - ELF32 .symtab STT_FILE + STT_FUNC entries (pure Python, zero external deps)
  - Contiguous .text VA clusters & class prefixes (demangled via c++filt)
  - .rodata source-file string references (e.g. qDebug __FILE__ strings)
  - rebrew-functions.toml match status & src/firmwareexe/ sibling TU index

Groups remaining unmatched functions by:
  1. Original .cpp TU cluster (with VA range, matched/total count, remaining bytes)
  2. Class prefix & already-matched sibling TUs in src/firmwareexe/
  3. Twin / near-duplicate pairs (same method name across classes, flagging any
     already-matched twin that can be cloned directly)

Works cleanly with both system python3 and rebrew's .venv Python.

Usage (from lab/firmwareexe-rebrew/):
    python3 tools/tu_map.py --top 25
    python3 tools/tu_map.py --class ServerListener
    python3 tools/tu_map.py --min-size 40 --max-size 400 --top 20
    python3 tools/tu_map.py --twins --top 40
    python3 tools/tu_map.py --json
"""

from __future__ import annotations

import argparse
import json
import os
import re
import struct
import subprocess
import sys
import time
from collections import Counter, defaultdict
from dataclasses import asdict, dataclass
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
LAB_DIR = SCRIPT_DIR.parent
REPO_ROOT = LAB_DIR.parents[1]
STOCK_ELF = REPO_ROOT / "original" / "firmwareexe-rebrew" / "firmwareExe"
TOML_PATH = LAB_DIR / "rebrew-functions.toml"
SRC_DIR = LAB_DIR / "src" / "firmwareexe"
TOOLCHAIN_BIN = (
    REPO_ROOT
    / "build"
    / "toolchains"
    / "gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi"
    / "bin"
)

MATCHED_STATUSES = frozenset({"EXACT", "RELOC"})
RODATA_SRC_RX = re.compile(rb"[A-Za-z0-9_./-]{2,80}\.(?:cpp|cc|cxx|c|h|hpp)\x00")


@dataclass
class FuncInfo:
    va: int
    size: int
    symbol: str
    demangled: str
    cls: str
    method: str
    stt_file: str
    matched: bool
    status: str
    matched_file: str


# ---------------------------------------------------------------------------
# Pure-Python ELF32 reader (sections + .symtab + .rodata)
# ---------------------------------------------------------------------------

def _cstr(table: bytes, offset: int) -> str:
    end = table.find(b"\x00", offset)
    if end == -1:
        return table[offset:].decode("utf-8", errors="replace")
    return table[offset:end].decode("utf-8", errors="replace")


def load_elf_symbols_and_rodata(elf_path: Path) -> tuple[list[tuple[int, int, str, str]], set[str]]:
    """Return ([(va, size, symbol, stt_file), ...], rodata_src_basenames)."""
    data = elf_path.read_bytes()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise ValueError(f"Not a little-endian ELF32 file: {elf_path}")

    (
        _e_type, _e_machine, _e_version, _e_entry, _e_phoff, e_shoff,
        _e_flags, _e_ehsize, _e_phentsize, _e_phnum,
        e_shentsize, e_shnum, e_shstrndx,
    ) = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)

    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        vals = struct.unpack_from("<IIIIIIIIII", data, off)
        secs.append({
            "idx": i,
            "sh_name": vals[0],
            "sh_type": vals[1],
            "sh_flags": vals[2],
            "sh_addr": vals[3],
            "sh_offset": vals[4],
            "sh_size": vals[5],
            "sh_link": vals[6],
            "sh_info": vals[7],
            "sh_addralign": vals[8],
            "sh_entsize": vals[9],
        })

    shstr_sec = secs[e_shstrndx]
    shstr = data[shstr_sec["sh_offset"]: shstr_sec["sh_offset"] + shstr_sec["sh_size"]]
    sec_by_name: dict[str, dict] = {}
    for s in secs:
        name = _cstr(shstr, s["sh_name"])
        s["name"] = name
        sec_by_name.setdefault(name, s)

    # Extract .rodata source file string hints (e.g. qDebug / assert __FILE__)
    rodata_files: set[str] = set()
    ro = sec_by_name.get(".rodata")
    if ro:
        ro_bytes = data[ro["sh_offset"]: ro["sh_offset"] + ro["sh_size"]]
        for m in RODATA_SRC_RX.finditer(ro_bytes):
            s = m.group(0)[:-1].decode("utf-8", errors="ignore")
            rodata_files.add(os.path.basename(s))

    # Walk .symtab preserving STT_FILE attribution
    symtab = sec_by_name.get(".symtab")
    if not symtab:
        return [], rodata_files
    strtab_sec = secs[symtab["sh_link"]]
    strtab = data[strtab_sec["sh_offset"]: strtab_sec["sh_offset"] + strtab_sec["sh_size"]]
    text_sec = sec_by_name.get(".text")
    text_lo = text_sec["sh_addr"] if text_sec else 0
    text_hi = text_lo + text_sec["sh_size"] if text_sec else 0xFFFFFFFF

    funcs: list[tuple[int, int, str, str]] = []
    cur_file = "(unknown)"
    seen_va: set[int] = set()
    start = symtab["sh_offset"]
    end = start + symtab["sh_size"]
    ent = symtab["sh_entsize"] or 16
    for off in range(start, end, ent):
        st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        stype = st_info & 0x0F
        if stype == 4:  # STT_FILE
            fname = _cstr(strtab, st_name) if st_name else ""
            if fname:
                cur_file = os.path.basename(fname)
            continue
        if stype != 2 or st_value == 0 or st_shndx == 0:  # STT_FUNC
            continue
        va = st_value & ~1
        if not (text_lo <= va < text_hi):
            continue
        if va in seen_va:
            continue
        seen_va.add(va)
        name = _cstr(strtab, st_name) if st_name else f"sub_{va:08x}"
        funcs.append((va, st_size, name, cur_file))

    return funcs, rodata_files


# ---------------------------------------------------------------------------
# Fast TOML scan & demangling
# ---------------------------------------------------------------------------

def load_toml_status(toml_path: Path) -> dict[int, tuple[str, str, int, str]]:
    """Return va -> (status, file, size, symbol)."""
    out: dict[int, tuple[str, str, int, str]] = {}
    if not toml_path.is_file():
        return out
    text = toml_path.read_text(encoding="utf-8", errors="replace")
    rx_block = re.compile(
        r'^\["FIRMWAREEXE\.(0x[0-9a-fA-F]+)"\](.*?)(?=^\[|\Z)',
        re.M | re.S,
    )
    rx_status = re.compile(r'^status\s*=\s*"([^"]*)"', re.M)
    rx_file = re.compile(r'^file\s*=\s*"([^"]*)"', re.M)
    rx_size = re.compile(r"^size\s*=\s*(\d+)", re.M)
    rx_sym = re.compile(r'^symbol\s*=\s*"([^"]*)"', re.M)

    for m in rx_block.finditer(text):
        va = int(m.group(1), 16) & ~1
        body = m.group(2)
        ms = rx_status.search(body)
        mf = rx_file.search(body)
        mz = rx_size.search(body)
        my = rx_sym.search(body)
        out[va] = (
            ms.group(1) if ms else "",
            mf.group(1) if mf else "",
            int(mz.group(1)) if mz else 0,
            my.group(1) if my else "",
        )
    return out


def demangle_batch(symbols: list[str]) -> list[str]:
    if not symbols:
        return []
    filt = TOOLCHAIN_BIN / "arm-linux-gnueabi-c++filt"
    exe = str(filt) if filt.is_file() else "c++filt"
    try:
        proc = subprocess.run(
            [exe],
            input="\n".join(symbols) + "\n",
            capture_output=True,
            text=True,
            check=False,
        )
        lines = proc.stdout.splitlines()
        if len(lines) == len(symbols):
            return lines
    except FileNotFoundError:
        pass
    return symbols


def split_class_method(demangled: str) -> tuple[str, str]:
    """Extract (class_name, method_name) from a demangled C++ signature."""
    # Strip trailing const/volatile and parameter list
    sig = demangled.strip()
    paren = sig.find("(")
    if paren != -1:
        # Handle template args containing parens? Usually fine for Qt/app classes
        sig = sig[:paren]
    # Remove return type if present (spaces outside <>)
    depth = 0
    last_space = -1
    for i, ch in enumerate(sig):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == " " and depth == 0:
            last_space = i
    if last_space != -1:
        sig = sig[last_space + 1:]

    # Find last :: outside <>
    depth = 0
    last_col = -1
    i = 0
    while i < len(sig) - 1:
        ch = sig[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == ":" and sig[i + 1] == ":" and depth == 0:
            last_col = i
            i += 1
        i += 1
    if last_col == -1:
        return "(free)", sig
    cls = sig[:last_col].strip()
    method = sig[last_col + 2:].strip()
    # Clean anonymous/clone suffixes like [clone .isra.12]
    method = re.sub(r"\s*\[clone\b.*$", "", method)
    return cls or "(free)", method or sig


def normalize_twin_key(method: str) -> str:
    """Normalize method names slightly so X/Y or indexed twins pair together."""
    m = method
    # Collapse trailing X/Y/Z axis or digit suffixes only for known UI slot patterns
    if m.startswith(("on_start", "on_stop", "on_btn", "on_")):
        m = re.sub(r"([A-Za-z_])[XY]$", r"\1<Axis>", m)
    return m


# ---------------------------------------------------------------------------
# Analysis & Reporting
# ---------------------------------------------------------------------------

def _infer_tu_name(
    cls: str,
    va: int,
    stt_file: str,
    known_tu_by_stem: dict[str, str],
    va_anchors: list[tuple[int, str]],
    anchor_vas: list[int],
) -> str:
    """Resolve crtstuff.c/unknown STT_FILE on global symbols using class & VA order."""
    if stt_file and stt_file != "(unknown)" and "crtstuff" not in stt_file:
        return stt_file
    if cls and cls != "(free)":
        short = cls.split("::")[-1]
        if short.startswith("Ui_"):
            short = short[3:]
        key = short.lower()
        if key in known_tu_by_stem:
            return known_tu_by_stem[key]
        # Strip trailing template args or inner class
        base_key = re.sub(r"<.*$", "", cls.split("::")[0]).lower()
        if base_key in known_tu_by_stem:
            return known_tu_by_stem[base_key]
    if anchor_vas:
        import bisect
        idx = bisect.bisect_right(anchor_vas, va) - 1
        if idx >= 0:
            return va_anchors[idx][1]
    return stt_file or "(unknown)"


def build_func_index() -> tuple[list[FuncInfo], set[str]]:
    raw_funcs, rodata_files = load_elf_symbols_and_rodata(STOCK_ELF)
    toml_map = load_toml_status(TOML_PATH)

    # Deduplicate/merge symbols and batch-demangle
    syms = [s for _, _, s, _ in raw_funcs]
    demangled_list = demangle_batch(syms)

    # Collect genuine non-crtstuff STT_FILE names and contiguous .text VA anchors
    known_tu_by_stem: dict[str, str] = {}
    va_anchors: list[tuple[int, str]] = []
    for va, _sz, _sym, stt_file in raw_funcs:
        if not stt_file or stt_file == "(unknown)" or "crtstuff" in stt_file:
            continue
        stem = os.path.splitext(stt_file)[0].lower()
        known_tu_by_stem.setdefault(stem, stt_file)
        if va >= 0x040000:
            va_anchors.append((va, stt_file))
    va_anchors.sort()
    anchor_vas = [a[0] for a in va_anchors]

    funcs: list[FuncInfo] = []
    for (va, elf_sz, sym, stt_file), dem in zip(raw_funcs, demangled_list):
        status, mfile, toml_sz, toml_sym = toml_map.get(va, ("", "", 0, ""))
        matched = status in MATCHED_STATUSES
        size = toml_sz or elf_sz
        if not sym and toml_sym:
            sym = toml_sym
        cls, method = split_class_method(dem)
        eff_tu = _infer_tu_name(cls, va, stt_file, known_tu_by_stem, va_anchors, anchor_vas)
        funcs.append(
            FuncInfo(
                va=va,
                size=size,
                symbol=sym,
                demangled=dem,
                cls=cls,
                method=method,
                stt_file=eff_tu,
                matched=matched,
                status=status or "UNMATCHED",
                matched_file=os.path.basename(mfile) if mfile else "",
            )
        )
    return funcs, rodata_files


def analyze_twins(funcs: list[FuncInfo]) -> list[dict]:
    """Find same-method-name pairs/groups across classes with >=1 unmatched member."""
    # Ignore ubiquitous boilerplate names
    skip_methods = {
        "metaObject", "qt_metacast", "qt_metacall", "qt_static_metacall",
        "sizeHint", "minimumSizeHint", "paintEvent", "resizeEvent",
        "closeEvent", "showEvent", "hideEvent", "eventFilter",
    }
    by_method: dict[str, list[FuncInfo]] = defaultdict(list)
    for f in funcs:
        if f.cls == "(free)" or not f.method:
            continue
        if f.method.startswith("~") or f.method == f.cls.split("::")[-1]:
            continue  # skip ctors/dtors
        if f.method in skip_methods:
            continue
        if len(f.method) < 5:
            continue
        # Only non-template app classes (keep output sharp)
        if f.cls.startswith(("std::", "boost::", "AlibabaCloud::", "Json::")):
            continue
        key = normalize_twin_key(f.method)
        by_method[key].append(f)

    twins = []
    for key, members in by_method.items():
        classes = {m.cls for m in members}
        # Either across >=2 distinct classes OR normalized axis/UI twin in same class
        if len(classes) < 2 and "<Axis>" not in key:
            continue
        unmatched = [m for m in members if not m.matched]
        if not unmatched:
            continue
        matched = [m for m in members if m.matched]
        # Prefer groups where sizes are close OR at least one twin is already matched
        rem_bytes = sum(m.size for m in unmatched)
        twins.append({
            "method_key": key,
            "unmatched_count": len(unmatched),
            "matched_count": len(matched),
            "rem_bytes": rem_bytes,
            "has_matched_twin": bool(matched),
            "members": [
                {
                    "va": f"0x{m.va:08x}",
                    "size": m.size,
                    "cls": m.cls,
                    "method": m.method,
                    "status": "MATCHED" if m.matched else "REM",
                    "file": m.matched_file,
                }
                for m in sorted(members, key=lambda x: (x.matched, -x.size))
            ],
        })
    # Sort: matched-twin-available first, then by remaining bytes desc
    twins.sort(key=lambda t: (not t["has_matched_twin"], -t["rem_bytes"], t["method_key"]))
    return twins


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Map remaining unmatched functions in firmwareExe by TU, class, and twin pairs."
    )
    ap.add_argument("--top", type=int, default=25, help="Number of clusters/entries to print (default: 25)")
    ap.add_argument("--class", dest="cls_filter", default="", help="Filter to a class name substring")
    ap.add_argument("--min-size", type=int, default=0, help="Minimum function size in bytes")
    ap.add_argument("--max-size", type=int, default=0, help="Maximum function size in bytes (0 = no limit)")
    ap.add_argument("--twins", action="store_true", help="Show twin/near-duplicate method groups")
    ap.add_argument("--json", action="store_true", help="Emit JSON output")
    args = ap.parse_args()

    t0 = time.monotonic()
    funcs, rodata_files = build_func_index()
    elapsed = time.monotonic() - t0

    def passes_filter(f: FuncInfo) -> bool:
        if args.cls_filter and args.cls_filter.lower() not in f.cls.lower():
            return False
        if args.min_size and f.size < args.min_size:
            return False
        if args.max_size and f.size > args.max_size:
            return False
        return True

    filtered = [f for f in funcs if passes_filter(f)]
    total_fn = len(filtered)
    matched_fn = sum(1 for f in filtered if f.matched)
    rem_fn = total_fn - matched_fn
    rem_bytes = sum(f.size for f in filtered if not f.matched)
    tot_bytes = sum(f.size for f in filtered)

    # Group by class -> already-matched sibling TUs
    cls_siblings: dict[str, Counter[str]] = defaultdict(Counter)
    cls_stats: dict[str, dict] = defaultdict(lambda: {"matched": 0, "total": 0, "rem_bytes": 0, "tot_bytes": 0})
    for f in funcs:
        if f.matched and f.matched_file:
            cls_siblings[f.cls][f.matched_file] += 1
    for f in filtered:
        st = cls_stats[f.cls]
        st["total"] += 1
        st["tot_bytes"] += f.size
        if f.matched:
            st["matched"] += 1
        else:
            st["rem_bytes"] += f.size

    # Group by original STT_FILE (contiguous TU clusters)
    tu_stats: dict[str, dict] = defaultdict(
        lambda: {
            "matched": 0,
            "total": 0,
            "rem_bytes": 0,
            "tot_bytes": 0,
            "min_va": 0xFFFFFFFF,
            "max_va": 0,
            "classes": Counter(),
            "siblings": Counter(),
            "rodata_hit": False,
        }
    )
    for f in filtered:
        tu = f.stt_file
        st = tu_stats[tu]
        st["total"] += 1
        st["tot_bytes"] += f.size
        st["min_va"] = min(st["min_va"], f.va)
        st["max_va"] = max(st["max_va"], f.va)
        if f.cls != "(free)":
            st["classes"][f.cls] += 1
        if f.matched:
            st["matched"] += 1
            if f.matched_file:
                st["siblings"][f.matched_file] += 1
        else:
            st["rem_bytes"] += f.size
        if tu in rodata_files:
            st["rodata_hit"] = True

    ranked_tus = sorted(
        ((tu, st) for tu, st in tu_stats.items() if st["rem_bytes"] > 0),
        key=lambda x: (-x[1]["rem_bytes"], x[0]),
    )
    ranked_classes = sorted(
        ((cls, st) for cls, st in cls_stats.items() if st["rem_bytes"] > 0),
        key=lambda x: (-x[1]["rem_bytes"], x[0]),
    )
    twins = analyze_twins(filtered) if (args.twins or args.json) else []

    if args.json:
        payload = {
            "summary": {
                "total_funcs": total_fn,
                "matched_funcs": matched_fn,
                "remaining_funcs": rem_fn,
                "total_bytes": tot_bytes,
                "remaining_bytes": rem_bytes,
                "elapsed_s": round(elapsed, 2),
            },
            "top_tus": [
                {
                    "stt_file": tu,
                    "va_range": f"0x{st['min_va']:08x}-0x{st['max_va']:08x}",
                    "matched": st["matched"],
                    "total": st["total"],
                    "rem_bytes": st["rem_bytes"],
                    "rodata_hit": st["rodata_hit"],
                    "top_classes": [c for c, _ in st["classes"].most_common(3)],
                    "sibling_tus": [s for s, _ in st["siblings"].most_common(4)],
                }
                for tu, st in ranked_tus[: args.top]
            ],
            "top_classes": [
                {
                    "class": cls,
                    "matched": st["matched"],
                    "total": st["total"],
                    "rem_bytes": st["rem_bytes"],
                    "sibling_tus": [s for s, _ in cls_siblings[cls].most_common(4)],
                }
                for cls, st in ranked_classes[: args.top]
            ],
            "twins": twins[: args.top],
        }
        print(json.dumps(payload, indent=2))
        return 0

    pct = (100.0 * matched_fn / total_fn) if total_fn else 0.0
    print(
        f"tu_map: {matched_fn}/{total_fn} matched ({pct:.1f}%) | "
        f"remaining: {rem_fn} funcs, {rem_bytes:,} B / {tot_bytes:,} B | "
        f"({elapsed:.2f}s)"
    )
    if args.cls_filter:
        print(f"filter: --class {args.cls_filter}")
    print()

    if args.twins:
        print(f"=== Twin / Near-Duplicate Groups (top {args.top}, matched-twin first) ===")
        for g in twins[: args.top]:
            tag = "[CLONEABLE]" if g["has_matched_twin"] else "[UNMATCHED PAIR]"
            print(f"  {tag} {g['method_key']}  (rem={g['unmatched_count']}, matched={g['matched_count']}, rem_bytes={g['rem_bytes']:,}B)")
            for m in g["members"][:6]:
                sib = f"  <- {m['file']}" if m["file"] else ""
                print(f"    {m['status']:<7} {m['va']}  {m['size']:>5}B  {m['cls']}::{m['method']}{sib}")
        return 0

    if args.cls_filter:
        print(f"=== Unmatched Functions for --class {args.cls_filter} (top {args.top} by VA) ===")
        rem_list = sorted((f for f in filtered if not f.matched), key=lambda x: x.va)
        seen_cls = sorted({f.cls for f in filtered})
        for c in seen_cls[:8]:
            sibs = ", ".join(s for s, _ in cls_siblings[c].most_common(5)) or "(none)"
            print(f"  siblings[{c}]: {sibs}")
        print()
        print(f"  {'VA':<12} {'SIZE':>6}  {'STT_FILE':<24}  METHOD")
        for f in rem_list[: args.top]:
            print(f"  0x{f.va:08x}  {f.size:>5}B  {f.stt_file:<24}  {f.cls}::{f.method}")
        if len(rem_list) > args.top:
            print(f"  ... ({len(rem_list) - args.top} more)")
        return 0

    print(f"=== Top {args.top} Original TU Clusters (by remaining bytes) ===")
    print(f"  {'MATCH':>9}  {'REM_B':>8}  {'RO':<2}  {'STT_FILE':<28}  {'VA_RANGE':<23}  SIBLINGS")
    for tu, st in ranked_tus[: args.top]:
        m_str = f"{st['matched']}/{st['total']}"
        ro_str = "Y" if st["rodata_hit"] else "-"
        vr = f"0x{st['min_va']:06x}-0x{st['max_va']:06x}"
        sibs = ", ".join(s for s, _ in st["siblings"].most_common(3)) or "(none)"
        print(f"  {m_str:>9}  {st['rem_bytes']:>8,}  {ro_str:<2}  {tu:<28}  {vr:<23}  {sibs}")

    print()
    print(f"=== Top {min(args.top, 20)} Classes with Remaining Bytes ===")
    print(f"  {'MATCH':>9}  {'REM_B':>8}  {'CLASS':<36}  SIBLING TUs IN src/firmwareexe/")
    for cls, st in ranked_classes[: min(args.top, 20)]:
        m_str = f"{st['matched']}/{st['total']}"
        sibs = ", ".join(s for s, _ in cls_siblings[cls].most_common(3)) or "(none)"
        print(f"  {m_str:>9}  {st['rem_bytes']:>8,}  {cls[:36]:<36}  {sibs}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
