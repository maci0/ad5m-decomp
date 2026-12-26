#!/usr/bin/env python3
"""Multi-core parallel GCC 4.9.4 Thumb-2 flag & --param sweeper.

Compiles a C/C++ translation unit across a deterministic matrix of GCC 4.9.4
Thumb-2 flags and inline-unit-growth --param values using multiprocessing.Pool,
extracts target symbol bytes and relocations directly from ELF32 objects (pure
Python, zero external dependencies), and compares against stock firmwareExe
using rebrew's AAELF32 relocation bitmasks.

Works cleanly with both system python3 and rebrew's .venv Python.

Usage (from lab/firmwareexe-rebrew/):
    python3 tools/fast_sweep.py src/firmwareexe/server_cmds_w46.cpp
    python3 tools/fast_sweep.py path/to/tu.cpp --va 0x000b3844 --fine-iug
    python3 tools/fast_sweep.py path/to/tu.cpp --quick
    python3 tools/fast_sweep.py path/to/tu.cpp --full --extra-cflags "-Iinclude"
"""

from __future__ import annotations

import argparse
import difflib
import multiprocessing as mp
import os
import re
import shlex
import struct
import subprocess
import sys
import tempfile
import time
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable

SCRIPT_DIR = Path(__file__).resolve().parent
LAB_DIR = SCRIPT_DIR.parent
REPO_ROOT = LAB_DIR.parents[1]
STOCK_ELF = REPO_ROOT / "original" / "firmwareexe-rebrew" / "firmwareExe"
TOML_PATH = LAB_DIR / "rebrew-functions.toml"
QT_INCLUDE = REPO_ROOT / "build" / "upstream-libs" / "qt-4.8.6" / "include"
QT_OUTLINE_INCLUDE = LAB_DIR / "include" / "qt_outline_overrides"
QT_OUTLINE_FLAGS: list[tuple[str, str]] = [
    ("QS", "-DREBREW_OUTLINE_QSTRING_DTOR"),
    ("QB", "-DREBREW_OUTLINE_QBYTEARRAY_DTOR"),
    ("QD", "-DREBREW_OUTLINE_QDEBUG_DTOR"),
    ("QDS", "-DREBREW_OUTLINE_QDEBUG_STR"),
    ("QDQ", "-DREBREW_OUTLINE_QDEBUG_QSTR"),
    ("QDC", "-DREBREW_OUTLINE_QDEBUG_CTOR"),
]
TOOLCHAIN_BIN = (
    REPO_ROOT
    / "build"
    / "toolchains"
    / "gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi"
    / "bin"
)

BASE_ARCH_FLAGS = (
    "-march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 "
    "-mthumb -mtls-dialect=gnu -O2"
)

# Exact AAELF32 instruction-field bitmasks matching rebrew/compare/coff_reloc.py.
# For Thumb-2 32-bit instructions stored as <HH, high 16 bits mask hw1 and low 16 bits mask hw2.
ARM_RELOC_MASKS: dict[int, int] = {
    0: 0x00000000,   # R_ARM_NONE
    1: 0x00FFFFFF,   # R_ARM_PC24
    2: 0xFFFFFFFF,   # R_ARM_ABS32
    3: 0xFFFFFFFF,   # R_ARM_REL32
    10: 0x3FFF07FF,  # R_ARM_THM_CALL (Thumb-2 bl/blx)
    24: 0xFFFFFFFF,  # R_ARM_GOTOFF32
    25: 0xFFFFFFFF,  # R_ARM_BASE_PREL
    26: 0xFFFFFFFF,  # R_ARM_GOT_BREL
    27: 0x00FFFFFF,  # R_ARM_PLT32
    28: 0x01FFFFFF,  # R_ARM_CALL
    29: 0x00FFFFFF,  # R_ARM_JUMP24
    30: 0x2FFF07FF,  # R_ARM_THM_JUMP24 (Thumb-2 b.w)
    38: 0xFFFFFFFF,  # R_ARM_TARGET1
    40: 0x00000000,  # R_ARM_V4BX
    42: 0x7FFFFFFF,  # R_ARM_PREL31
    43: 0x000F0FFF,  # R_ARM_MOVW_ABS_NC
    44: 0x000F0FFF,  # R_ARM_MOVT_ABS
    45: 0x000F0FFF,  # R_ARM_MOVW_PREL_NC
    46: 0x000F0FFF,  # R_ARM_MOVT_PREL
    47: 0x70FF040F,  # R_ARM_THM_MOVW_ABS_NC
    48: 0x70FF040F,  # R_ARM_THM_MOVT_ABS
    49: 0x70FF040F,  # R_ARM_THM_MOVW_PREL_NC
    50: 0x70FF040F,  # R_ARM_THM_MOVT_PREL
    51: 0x2FFF043F,  # R_ARM_THM_JUMP19 (Thumb-2 b<cc>.w)
    104: 0xFFFFFFFF, # R_ARM_TLS_GD32
    105: 0xFFFFFFFF, # R_ARM_TLS_LDM32
    106: 0xFFFFFFFF, # R_ARM_TLS_LDO32
    107: 0xFFFFFFFF, # R_ARM_TLS_IE32
    108: 0xFFFFFFFF, # R_ARM_TLS_LE32
}

THUMB_SPLIT_RELOCS = frozenset({10, 30, 47, 48, 49, 50, 51})

ADDR_RX = re.compile(
    r"^\s*//\s*(?:UNPROMOTED|ADDRESS|FUNCTION):\s*(?:\S+\s+)?(0x[0-9a-fA-F]+)"
)
SYM_RX = re.compile(r"^\s*//\s*(?:UNPROMOTED_SYMBOL|SYMBOL):\s*(\S+)")

SINGLE_TOGGLES: list[str] = [
    "-fno-schedule-insns2",
    "-fno-reorder-blocks",
    "-fno-tree-ch",
    "-fno-cse-follow-jumps",
    "-fno-crossjumping",
    "-fno-inline-functions-called-once",
    "-fno-expensive-optimizations",
    "-fno-rerun-cse-after-loop",
    "-fno-devirtualize-speculatively",
    "-fno-strict-aliasing",
    "-fno-tree-loop-im",
    "-fno-ivopts",
    "-fno-peephole2",
    "-fno-gcse",
]

IUG_COARSE = [5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 60, 80, 120]


@dataclass(frozen=True)
class TargetFunc:
    va: int
    symbol: str
    size: int
    stock_bytes: bytes


@dataclass(frozen=True)
class SweepResult:
    va: int
    symbol: str
    flags_label: str
    flags: str
    status: str  # EXACT | RELOC | NEAR | MISSING | COMPILE_ERR
    cand_size: int
    target_size: int
    size_delta: int
    similarity: float
    reloc_count: int
    error: str = ""


# ---------------------------------------------------------------------------
# Pure-Python ELF32 Little-Endian Parser (zero external dependencies)
# ---------------------------------------------------------------------------

class MiniELF32:
    """Minimal fast ELF32 LE reader for sections, symbols, PT_LOAD, and REL."""

    def __init__(self, data: bytes) -> None:
        self.data = data
        if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
            raise ValueError("Not a little-endian ELF32 binary")
        (
            self.e_type,
            self.e_machine,
            self.e_version,
            self.e_entry,
            self.e_phoff,
            self.e_shoff,
            self.e_flags,
            self.e_ehsize,
            self.e_phentsize,
            self.e_phnum,
            self.e_shentsize,
            self.e_shnum,
            self.e_shstrndx,
        ) = struct.unpack_from("<HHIIIIIHHHHHH", data, 16)

        self.sections: list[dict] = []
        self.sec_by_name: dict[str, dict] = {}
        self._load_sections()

    def _cstr(self, table: bytes, offset: int) -> str:
        end = table.find(b"\x00", offset)
        if end == -1:
            return table[offset:].decode("utf-8", errors="replace")
        return table[offset:end].decode("utf-8", errors="replace")

    def _load_sections(self) -> None:
        raw_secs = []
        for i in range(self.e_shnum):
            off = self.e_shoff + i * self.e_shentsize
            vals = struct.unpack_from("<IIIIIIIIII", self.data, off)
            raw_secs.append({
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
        shstr = b""
        if 0 <= self.e_shstrndx < len(raw_secs):
            s = raw_secs[self.e_shstrndx]
            shstr = self.data[s["sh_offset"]: s["sh_offset"] + s["sh_size"]]
        for s in raw_secs:
            name = self._cstr(shstr, s["sh_name"]) if shstr else ""
            s["name"] = name
            self.sections.append(s)
            if name and name not in self.sec_by_name:
                self.sec_by_name[name] = s

    def pt_loads(self) -> list[tuple[int, int, int]]:
        loads: list[tuple[int, int, int]] = []
        for i in range(self.e_phnum):
            off = self.e_phoff + i * self.e_phentsize
            p_type, p_offset, p_vaddr, _p_paddr, p_filesz = struct.unpack_from(
                "<IIIII", self.data, off
            )
            if p_type == 1:  # PT_LOAD
                loads.append((p_vaddr, p_filesz, p_offset))
        return loads

    def read_va(self, loads: list[tuple[int, int, int]], va: int, size: int) -> bytes:
        for vaddr, filesz, offset in loads:
            if vaddr <= va < vaddr + filesz:
                foff = offset + (va - vaddr)
                return self.data[foff: foff + size]
        return b""

    def iter_symbols(self, sec_name: str = ".symtab") -> Iterable[tuple[str, int, int, int, int]]:
        """Yield (name, st_value, st_size, st_info, st_shndx)."""
        sec = self.sec_by_name.get(sec_name)
        if not sec or sec["sh_entsize"] < 16:
            return
        link_idx = sec["sh_link"]
        if not (0 <= link_idx < len(self.sections)):
            return
        str_sec = self.sections[link_idx]
        strtab = self.data[str_sec["sh_offset"]: str_sec["sh_offset"] + str_sec["sh_size"]]
        start = sec["sh_offset"]
        end = start + sec["sh_size"]
        ent = sec["sh_entsize"]
        for off in range(start, end, ent):
            st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from(
                "<IIIBBH", self.data, off
            )
            name = self._cstr(strtab, st_name) if st_name else ""
            yield name, st_value, st_size, st_info, st_shndx

    def extract_func_and_relocs(self, symbol: str) -> tuple[bytes, list[tuple[int, int]]] | None:
        """Return (func_bytes, [(rel_offset_in_func, r_type), ...]) for a symbol in a .o."""
        sym_match = None
        for name, st_value, st_size, st_info, st_shndx in self.iter_symbols(".symtab"):
            if name == symbol and (st_info & 0x0F) == 2 and 0 < st_shndx < len(self.sections):
                sym_match = (st_value & ~1, st_size, st_shndx)
                break
        if sym_match is None:
            return None
        func_off, func_size, sec_idx = sym_match
        sec = self.sections[sec_idx]
        sec_off = sec["sh_offset"]
        if func_size <= 0:
            func_size = max(0, sec["sh_size"] - func_off)
        func_bytes = self.data[sec_off + func_off: sec_off + func_off + func_size]

        relocs: list[tuple[int, int]] = []
        for s in self.sections:
            if s["sh_type"] == 9 and s["sh_info"] == sec_idx:  # SHT_REL
                start = s["sh_offset"]
                end = start + s["sh_size"]
                ent = s["sh_entsize"] or 8
                for off in range(start, end, ent):
                    r_offset, r_info = struct.unpack_from("<II", self.data, off)
                    rel_in_func = r_offset - func_off
                    if 0 <= rel_in_func < func_size:
                        relocs.append((rel_in_func, r_info & 0xFF))
        return func_bytes, relocs


# ---------------------------------------------------------------------------
# Relocation Masking & Similarity
# ---------------------------------------------------------------------------

def apply_arm_reloc_masks(
    cand: bytes,
    target: bytes,
    relocs: list[tuple[int, int]],
) -> tuple[bytes, bytes]:
    """Zero-mask relocation fields in BOTH cand and target using AAELF32 masks."""
    mc = bytearray(cand)
    mt = bytearray(target)
    clen = len(mc)
    tlen = len(mt)
    for rel_off, r_type in relocs:
        mask = ARM_RELOC_MASKS.get(r_type, 0xFFFFFFFF)
        if mask == 0:
            continue
        if rel_off + 4 > clen or rel_off + 4 > tlen:
            continue
        if r_type in THUMB_SPLIT_RELOCS:
            hw1_mask = mask & 0xFFFF
            hw2_mask = (mask >> 16) & 0xFFFF
            for buf in (mc, mt):
                hw1, hw2 = struct.unpack_from("<HH", buf, rel_off)
                hw1 &= ~hw1_mask
                hw2 &= ~hw2_mask
                struct.pack_into("<HH", buf, rel_off, hw1, hw2)
        else:
            for buf in (mc, mt):
                word = struct.unpack_from("<I", buf, rel_off)[0]
                word &= ~mask
                struct.pack_into("<I", buf, rel_off, word)
    return bytes(mc), bytes(mt)


def compare_bytes(
    cand: bytes,
    target: bytes,
    relocs: list[tuple[int, int]],
) -> tuple[str, float]:
    """Return (status, similarity_pct)."""
    if len(cand) == len(target):
        if cand == target:
            return "EXACT", 100.0
        mc, mt = apply_arm_reloc_masks(cand, target, relocs)
        if mc == mt:
            return "RELOC", 100.0
        # Byte-exact similarity across equal-length masked buffers
        same = sum(1 for a, b in zip(mc, mt) if a == b)
        # Also blend halfword similarity for Thumb-2 alignment
        sim = 100.0 * same / max(1, len(mt))
        return "NEAR", sim

    # Different lengths: mask within overlap for sequence similarity
    mc, mt = apply_arm_reloc_masks(cand, target, relocs)
    # Chunk into 2-byte Thumb halfwords for meaningful instruction-aware ratio
    ch = [mc[i:i + 2] for i in range(0, len(mc), 2)]
    th = [mt[i:i + 2] for i in range(0, len(mt), 2)]
    sim = 100.0 * difflib.SequenceMatcher(None, ch, th, autojunk=False).ratio()
    return "NEAR", sim


# ---------------------------------------------------------------------------
# Annotation & Stock Metadata Parsing
# ---------------------------------------------------------------------------

def parse_tu_targets(src_path: Path, va_filter: set[int] | None) -> list[tuple[int, str]]:
    """Parse (va, symbol) annotations from a .c/.cpp TU."""
    targets: list[tuple[int, str]] = []
    pending_va: int | None = None
    for line in src_path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = ADDR_RX.match(line)
        if m:
            pending_va = int(m.group(1), 16) & ~1
            continue
        if pending_va is not None:
            ms = SYM_RX.match(line)
            if ms:
                va = pending_va
                pending_va = None
                if va_filter is None or va in va_filter:
                    targets.append((va, ms.group(1)))
                continue
            stripped = line.strip()
            if stripped and not stripped.startswith("//"):
                pending_va = None
    return targets


def fast_toml_sizes(vas: set[int]) -> dict[int, tuple[int, str]]:
    """Fast regex lookup of (size, symbol) for specific VAs in rebrew-functions.toml."""
    out: dict[int, tuple[int, str]] = {}
    if not TOML_PATH.is_file() or not vas:
        return out
    va_hex_map = {f"0x{v:08x}": v for v in vas}
    text = TOML_PATH.read_text(encoding="utf-8", errors="replace")
    for va_hex, va in va_hex_map.items():
        # Match header case-insensitively with optional leading zeros
        rx = re.compile(
            rf'^\["FIRMWAREEXE\.0x0*{va:x}"\](.*?)(?=^\[|\Z)',
            re.M | re.S | re.I,
        )
        m = rx.search(text)
        if not m:
            continue
        body = m.group(1)
        msz = re.search(r"^size\s*=\s*(\d+)", body, re.M)
        msym = re.search(r'^symbol\s*=\s*"([^"]*)"', body, re.M)
        if msz:
            out[va] = (int(msz.group(1)), msym.group(1) if msym else "")
    return out


def resolve_targets(src_path: Path, va_filter: set[int] | None) -> list[TargetFunc]:
    raw_targets = parse_tu_targets(src_path, va_filter)
    stock_data = STOCK_ELF.read_bytes()
    elf = MiniELF32(stock_data)
    loads = elf.pt_loads()

    sym_by_va: dict[int, tuple[str, int]] = {}
    sym_by_name: dict[str, tuple[int, int]] = {}
    for name, st_value, st_size, st_info, _st_shndx in elf.iter_symbols(".symtab"):
        if (st_info & 0x0F) == 2 and st_value:
            va = st_value & ~1
            sym_by_va.setdefault(va, (name, st_size))
            if name:
                sym_by_name.setdefault(name, (va, st_size))

    # If user passed --va not annotated in file, try resolving directly from ELF
    seen_vas = {va for va, _ in raw_targets}
    if va_filter:
        for va in sorted(va_filter):
            if va not in seen_vas and va in sym_by_va:
                raw_targets.append((va, sym_by_va[va][0]))

    toml_info = fast_toml_sizes({va for va, _ in raw_targets})
    resolved: list[TargetFunc] = []
    for va, sym in raw_targets:
        t_sz, t_sym = toml_info.get(va, (0, ""))
        e_sym, e_sz = sym_by_va.get(va, ("", 0))
        size = t_sz or e_sz
        if not size and sym in sym_by_name:
            size = sym_by_name[sym][1]
        symbol = sym or t_sym or e_sym
        stock_bytes = elf.read_va(loads, va, size) if size else b""
        resolved.append(TargetFunc(va=va, symbol=symbol, size=size, stock_bytes=stock_bytes))
    return resolved


# ---------------------------------------------------------------------------
# Flag Matrix Builder
# ---------------------------------------------------------------------------

def detect_auto_includes(src_path: Path) -> str:
    txt = src_path.read_text(encoding="utf-8", errors="replace")
    parts: list[str] = []
    if re.search(r"#\s*include\s*<Qt|#\s*include\s*<Q[A-Z]", txt) and QT_INCLUDE.is_dir():
        parts.append(f"-I{QT_INCLUDE}")
    return " ".join(parts)


def build_flag_matrix(
    is_cpp: bool,
    mode: str,
    extra_cflags: str,
    iug_override: list[int] | None = None,
) -> list[tuple[str, str]]:
    """Return deduplicated list of (label, full_cflags)."""
    std_flag = "-std=gnu++11" if is_cpp else ""
    base = f"{BASE_ARCH_FLAGS} {std_flag}".strip()
    if extra_cflags:
        base = f"{base} {extra_cflags}".strip()

    jobs: list[tuple[str, str]] = []
    seen_flags: set[str] = set()

    def add(label: str, suffix: str) -> None:
        full = f"{base} {suffix}".strip() if suffix else base
        norm = " ".join(shlex.split(full))
        if norm not in seen_flags:
            seen_flags.add(norm)
            jobs.append((label, full))

    if mode == "qt-outline":
        import itertools
        for mask in itertools.product((False, True), repeat=len(QT_OUTLINE_FLAGS)):
            chosen = [QT_OUTLINE_FLAGS[i] for i, on in enumerate(mask) if on]
            label = "qt_outline:" + ("+".join(k for k, _ in chosen) if chosen else "none")
            suffix = " ".join(f for _, f in chosen)
            add(label, suffix)
        return jobs

    if iug_override is not None:
        for n in iug_override:
            add(f"iug={n}", f"--param large-unit-insns=100 --param inline-unit-growth={n}")
        return jobs

    # Base profiles
    add("base", "")
    if is_cpp:
        # Replace gnu++11 with c++11 properly
        c11_base = " ".join(
            "-std=c++11" if tok == "-std=gnu++11" else tok for tok in shlex.split(base)
        )
        norm_c11 = " ".join(shlex.split(c11_base))
        if norm_c11 not in seen_flags:
            seen_flags.add(norm_c11)
            jobs.append(("c++11", c11_base))

    add("QT_NO_EXCEPTIONS", "-DQT_NO_EXCEPTIONS")
    add("ffunction-sections", "-ffunction-sections")
    add("fno-section-anchors", "-fno-section-anchors")
    add("fkeep-inline-functions", "-fkeep-inline-functions")

    if mode != "quick":
        # Combos of base profiles
        add("fsec + no-ex", "-ffunction-sections -DQT_NO_EXCEPTIONS")
        add("fsec + no-sa", "-ffunction-sections -fno-section-anchors")
        add("fsec + keep-inl", "-ffunction-sections -fkeep-inline-functions")
        add("no-sa + no-ex", "-fno-section-anchors -DQT_NO_EXCEPTIONS")

    # Single-flag toggles
    toggles = SINGLE_TOGGLES[:6] if mode == "quick" else SINGLE_TOGGLES
    for tog in toggles:
        add(tog, tog)
        if mode == "full":
            add(f"fsec {tog}", f"-ffunction-sections {tog}")

    # Targeted --param sweep
    iug_vals = [10, 20, 30, 45, 60] if mode == "quick" else IUG_COARSE
    for n in iug_vals:
        add(f"iug={n}", f"--param large-unit-insns=100 --param inline-unit-growth={n}")
        if mode == "full":
            add(
                f"fsec iug={n}",
                f"-ffunction-sections --param large-unit-insns=100 --param inline-unit-growth={n}",
            )

    misp_vals = [15, 25, 35, 45] if mode == "quick" else [10, 15, 20, 25, 30, 35, 40, 45, 50]
    for m in misp_vals:
        add(f"misp={m}", f"--param max-inline-insns-single={m}")

    if mode == "full":
        for tog in ("-fno-schedule-insns2", "-fno-reorder-blocks", "-fno-tree-ch", "-fno-section-anchors"):
            for n in (10, 20, 30, 40):
                add(
                    f"iug={n} {tog}",
                    f"--param large-unit-insns=100 --param inline-unit-growth={n} {tog}",
                )

    return jobs


# ---------------------------------------------------------------------------
# Parallel Worker
# ---------------------------------------------------------------------------

_CCACHE_BIN = "/usr/bin/ccache" if os.path.isfile("/usr/bin/ccache") else None


def _worker_compile(args: tuple) -> list[SweepResult]:
    label, flags, compiler, src_path, tmp_dir, idx, targets = args
    obj_path = os.path.join(tmp_dir, f"obj_{idx:04d}.o")
    prefix = [_CCACHE_BIN] if _CCACHE_BIN else []
    cmd = [*prefix, compiler, "-c", *shlex.split(flags), src_path, "-o", obj_path]
    proc = subprocess.run(cmd, cwd=str(LAB_DIR), capture_output=True, text=True)
    if proc.returncode != 0:
        err_line = (proc.stderr or "").strip().splitlines()
        short_err = err_line[0][:140] if err_line else "compile error"
        return [
            SweepResult(
                va=t.va,
                symbol=t.symbol,
                flags_label=label,
                flags=flags,
                status="COMPILE_ERR",
                cand_size=0,
                target_size=t.size,
                size_delta=-t.size,
                similarity=0.0,
                reloc_count=0,
                error=short_err,
            )
            for t in targets
        ]

    try:
        obj_data = Path(obj_path).read_bytes()
        elf = MiniELF32(obj_data)
    except Exception as exc:  # pragma: no cover
        return [
            SweepResult(
                va=t.va,
                symbol=t.symbol,
                flags_label=label,
                flags=flags,
                status="COMPILE_ERR",
                cand_size=0,
                target_size=t.size,
                size_delta=-t.size,
                similarity=0.0,
                reloc_count=0,
                error=str(exc)[:140],
            )
            for t in targets
        ]
    finally:
        try:
            os.unlink(obj_path)
        except OSError:
            pass

    results: list[SweepResult] = []
    for t in targets:
        extracted = elf.extract_func_and_relocs(t.symbol)
        if extracted is None:
            results.append(
                SweepResult(
                    va=t.va,
                    symbol=t.symbol,
                    flags_label=label,
                    flags=flags,
                    status="MISSING",
                    cand_size=0,
                    target_size=t.size,
                    size_delta=-t.size,
                    similarity=0.0,
                    reloc_count=0,
                )
            )
            continue
        cand_bytes, relocs = extracted
        status, sim = compare_bytes(cand_bytes, t.stock_bytes, relocs)
        results.append(
            SweepResult(
                va=t.va,
                symbol=t.symbol,
                flags_label=label,
                flags=flags,
                status=status,
                cand_size=len(cand_bytes),
                target_size=t.size,
                size_delta=len(cand_bytes) - t.size,
                similarity=sim,
                reloc_count=len(relocs),
            )
        )
    return results


def _rank_key(r: SweepResult) -> tuple:
    status_rank = {"EXACT": 0, "RELOC": 1, "NEAR": 2, "MISSING": 3, "COMPILE_ERR": 4}
    return (
        status_rank.get(r.status, 9),
        abs(r.size_delta),
        -r.similarity,
        r.flags_label,
    )


def _find_bracket_iug(results: list[SweepResult]) -> list[int]:
    """Identify inline-unit-growth N values around any size-bracketing hit."""
    iug_points: list[tuple[int, int]] = []
    for r in results:
        if r.status != "NEAR":
            continue
        m = re.fullmatch(r"iug=(\d+)", r.flags_label)
        if m:
            iug_points.append((int(m.group(1)), r.size_delta))
    if not iug_points:
        return []
    seen_n = {n for n, _ in iug_points}
    iug_points.sort()
    candidates: set[int] = set()
    # Bracket: sign change between consecutive iug points
    for (n1, d1), (n2, d2) in zip(iug_points, iug_points[1:]):
        if (d1 < 0 < d2) or (d2 < 0 < d1) or d1 == 0 or d2 == 0:
            for k in range(max(1, n1 - 4), n2 + 5):
                if k not in seen_n:
                    candidates.add(k)
    # Also probe ±1..4 around the closest-size iug point
    best_n, best_d = min(iug_points, key=lambda x: abs(x[1]))
    if abs(best_d) <= 16:
        for k in range(max(1, best_n - 4), best_n + 5):
            if k not in seen_n:
                candidates.add(k)
    return sorted(candidates)


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Parallel GCC 4.9.4 Thumb-2 flag & --param sweeper for firmwareExe TUs."
    )
    ap.add_argument("tu", help="Path to .cpp/.c translation unit")
    ap.add_argument(
        "--va",
        action="append",
        help="Target VA (hex, e.g. 0x000b3844). Repeatable.",
    )
    ap.add_argument("--extra-cflags", default="", help="Additional compiler flags")
    group = ap.add_mutually_exclusive_group()
    group.add_argument("--quick", action="store_true", help="Run reduced fast matrix")
    group.add_argument("--full", action="store_true", help="Run expanded matrix with combos")
    group.add_argument(
        "--qt-outline",
        action="store_true",
        help="Sweep all 16 combinations of -DREBREW_OUTLINE_* with -Iinclude/qt_outline_overrides",
    )
    ap.add_argument(
        "--fine-iug",
        action="store_true",
        help="Run fine-grained inline-unit-growth N±1..4 around size-bracketing hits",
    )
    ap.add_argument("--jobs", type=int, default=0, help="Worker processes (default: cpu_count)")
    ap.add_argument("--top", type=int, default=5, help="Rows to show per function (default: 5)")
    args = ap.parse_args()

    src_path = Path(args.tu)
    if not src_path.is_absolute():
        cand = Path.cwd() / src_path
        src_path = cand.resolve() if cand.exists() else (LAB_DIR / src_path).resolve()
    if not src_path.is_file():
        print(f"ERROR: source file not found: {args.tu}", file=sys.stderr)
        return 1

    va_filter = {int(v, 16) & ~1 for v in args.va} if args.va else None
    targets = resolve_targets(src_path, va_filter)
    if not targets:
        print(f"ERROR: no target functions found in {src_path}", file=sys.stderr)
        return 1

    is_cpp = src_path.suffix.lower() in (".cpp", ".cc", ".cxx")
    compiler = str(TOOLCHAIN_BIN / ("arm-linux-gnueabi-g++" if is_cpp else "arm-linux-gnueabi-gcc"))
    if not os.path.isfile(compiler):
        print(f"ERROR: compiler not found: {compiler}", file=sys.stderr)
        return 1

    auto_inc = detect_auto_includes(src_path)
    if args.qt_outline:
        outline_inc = f"-I{QT_OUTLINE_INCLUDE}"
        extra = f"{outline_inc} {args.extra_cflags} {auto_inc}".strip()
        mode = "qt-outline"
    else:
        extra = f"{args.extra_cflags} {auto_inc}".strip()
        mode = "quick" if args.quick else ("full" if args.full else "default")
    matrix = build_flag_matrix(is_cpp, mode, extra)
    jobs = args.jobs or (os.cpu_count() or 2)

    print(
        f"fast_sweep: {src_path.name} | {len(targets)} target(s) | "
        f"{len(matrix)} configs | {jobs} worker(s) | mode={mode}"
    )

    t0 = time.monotonic()
    all_results: dict[int, list[SweepResult]] = {t.va: [] for t in targets}

    with tempfile.TemporaryDirectory(prefix="fast_sweep_") as tmp_dir:
        with mp.Pool(processes=jobs) as pool:
            work = [
                (label, flags, compiler, str(src_path), tmp_dir, i, targets)
                for i, (label, flags) in enumerate(matrix)
            ]
            for batch in pool.imap_unordered(_worker_compile, work):
                for r in batch:
                    all_results[r.va].append(r)

            # Fine-grained inline-unit-growth pass around size-bracketing hits
            unsolved_targets = [
                t for t in targets
                if not any(r.status in ("EXACT", "RELOC") for r in all_results[t.va])
            ]
            if args.fine_iug and unsolved_targets:
                fine_n_set: set[int] = set()
                for t in unsolved_targets:
                    fine_n_set.update(_find_bracket_iug(all_results[t.va]))
                if fine_n_set:
                    fine_matrix = build_flag_matrix(
                        is_cpp, mode, extra, iug_override=sorted(fine_n_set)
                    )
                    print(f"  + fine-iug pass: {len(fine_matrix)} configs ({sorted(fine_n_set)[:12]}...)")
                    fine_work = [
                        (label, flags, compiler, str(src_path), tmp_dir, 10000 + i, unsolved_targets)
                        for i, (label, flags) in enumerate(fine_matrix)
                    ]
                    for batch in pool.imap_unordered(_worker_compile, fine_work):
                        for r in batch:
                            all_results[r.va].append(r)

    elapsed = time.monotonic() - t0
    print(f"Completed in {elapsed:.2f}s\n")

    matched_count = 0
    for t in targets:
        rows = sorted(all_results[t.va], key=_rank_key)
        best = rows[0] if rows else None
        is_hit = bool(best and best.status in ("EXACT", "RELOC"))
        if is_hit:
            matched_count += 1
        marker = " [MATCH!]" if is_hit else ""
        print(f"=== 0x{t.va:08x}  {t.symbol}  (target={t.size}B){marker} ===")
        print(f"  {'STATUS':<7} {'DELTA':>6} {'CAND':>5} {'SIM%':>6} {'REL':>3}  FLAG")
        shown = 0
        for r in rows:
            if shown >= args.top:
                break
            if r.status == "COMPILE_ERR" and shown > 0:
                continue
            delta_s = f"{r.size_delta:+d}B" if r.status not in ("COMPILE_ERR", "MISSING") else "-"
            cand_s = f"{r.cand_size}B" if r.status not in ("COMPILE_ERR", "MISSING") else "-"
            sim_s = f"{r.similarity:5.1f}%" if r.status not in ("COMPILE_ERR", "MISSING") else "   -  "
            extra_info = f"  ({r.error})" if r.error else ""
            print(f"  {r.status:<7} {delta_s:>6} {cand_s:>5} {sim_s:>6} {r.reloc_count:>3}  {r.flags_label}{extra_info}")
            shown += 1
        if is_hit and best is not None:
            print(f"  REPRO: {best.flags}")
        print()

    print(f"Summary: {matched_count}/{len(targets)} target(s) EXACT/RELOC matched.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
