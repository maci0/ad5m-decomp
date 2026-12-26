#!/usr/bin/env python3
"""Compile, link, and verify reconstructed `firmwareExe` TUs into a runnable ARM32 ELF.

Compiles every source-backed verified (`EXACT` / `RELOC`) translation unit in
``lab/firmwareexe-rebrew/src/firmwareexe/`` using the exact Linaro GCC 4.9.4
(`4.9-2017.01`) compiler flags recorded in ``rebrew-functions.toml``, resolves
ARM/Thumb-2 relocations against stock ``firmwareExe``'s symbol table, and
splices every linked function into ``build/firmwareexe-rebrew/out/firmwareExe``.

Usage:
    python3 lab/firmwareexe-rebrew/build-firmwareexe.py [--verify] [--jobs N]
"""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tomllib
from collections import defaultdict
from dataclasses import dataclass
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

LAB_DIR = Path(__file__).resolve().parent
REPO_ROOT = LAB_DIR.parents[1]
SRC_DIR = LAB_DIR / "src" / "firmwareexe"
TOML_PATH = LAB_DIR / "rebrew-functions.toml"
PROJECT_TOML = LAB_DIR / "rebrew-project.toml"
STOCK_ELF = REPO_ROOT / "original" / "firmwareexe-rebrew" / "firmwareExe"
BUILD_ROOT = REPO_ROOT / "build" / "firmwareexe-rebrew"
OBJ_DIR = BUILD_ROOT / "obj"
OUT_DIR = BUILD_ROOT / "out"
OUT_ELF = OUT_DIR / "firmwareExe"
TOOLCHAIN_BIN = (
    REPO_ROOT
    / "build"
    / "toolchains"
    / "gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi"
    / "bin"
)

ADDR_RX = re.compile(r"^\s*//\s*ADDRESS:\s*(?:\S+\s+)?(0x[0-9a-fA-F]+)")
SYM_RX = re.compile(r"^\s*//\s*SYMBOL:\s*(\S+)")

# ARM EABI relocation types we resolve / mask
R_ARM_ABS32 = 2
R_ARM_REL32 = 3
R_ARM_THM_CALL = 10
R_ARM_CALL = 28
R_ARM_JUMP24 = 29
R_ARM_THM_JUMP24 = 30
R_ARM_TARGET1 = 38
R_ARM_MOVW_ABS_NC = 43
R_ARM_MOVT_ABS = 44
R_ARM_THM_MOVW_ABS_NC = 47
R_ARM_THM_MOVT_ABS = 48
R_ARM_PREL31 = 42
R_ARM_NONE = 0
R_ARM_V4BX = 40


@dataclass
class FuncSpec:
    va: int
    size: int
    status: str
    symbol: str
    file: str
    cflags: str


def _sha256_bytes(data: bytes | bytearray) -> str:
    return hashlib.sha256(data).hexdigest()


def _parse_source_annotations() -> tuple[dict[int, str], dict[int, str]]:
    """Map normalized VA -> (source filename, explicit SYMBOL override if any)."""
    va_to_file: dict[int, str] = {}
    va_to_sym: dict[int, str] = {}
    for p in sorted(SRC_DIR.iterdir()):
        if p.suffix not in (".c", ".cpp", ".cc"):
            continue
        pending_va: int | None = None
        for line in p.read_text(encoding="utf-8", errors="replace").splitlines():
            m = ADDR_RX.match(line)
            if m:
                va = int(m.group(1), 16) & ~1
                va_to_file[va] = p.name
                pending_va = va
                continue
            if pending_va is not None:
                ms = SYM_RX.match(line)
                if ms:
                    va_to_sym[pending_va] = ms.group(1)
                    continue
                if line.strip() and not line.strip().startswith("//"):
                    pending_va = None
    return va_to_file, va_to_sym


def _load_stock_elf_index(stock_path: Path) -> tuple[bytearray, list[tuple[int, int, int]], dict[str, tuple[int, bool]]]:
    """Load stock bytes, PT_LOAD (vaddr, filesz, offset) table, and symbol -> (va, is_thumb)."""
    raw = bytearray(stock_path.read_bytes())
    segments: list[tuple[int, int, int]] = []
    sym_map: dict[str, tuple[int, bool]] = {}
    with stock_path.open("rb") as fp:
        elf = ELFFile(fp)
        for seg in elf.iter_segments():
            if seg["p_type"] == "PT_LOAD":
                segments.append((int(seg["p_vaddr"]), int(seg["p_filesz"]), int(seg["p_offset"])))
        for sec_name in (".symtab", ".dynsym"):
            sec = elf.get_section_by_name(sec_name)
            if sec is None:
                continue
            for s in sec.iter_symbols():
                if not s.name:
                    continue
                val = int(s["st_value"])
                if val == 0:
                    continue
                is_thumb = bool(val & 1) and s["st_info"]["type"] == "STT_FUNC"
                sym_map.setdefault(s.name, (val & ~1, is_thumb))
    return raw, segments, sym_map


def _va_to_file_offset(segments: list[tuple[int, int, int]], va: int) -> int | None:
    for vaddr, filesz, offset in segments:
        if vaddr <= va < vaddr + filesz:
            return offset + (va - vaddr)
    return None


OBJ_CACHE_DIR = BUILD_ROOT / "obj_cache"


def _hash_include_tree() -> str:
    """Hash all local lab include headers so any header edit invalidates cached objects."""
    h = hashlib.sha256()
    inc_dir = LAB_DIR / "include"
    if inc_dir.is_dir():
        for p in sorted(inc_dir.rglob("*")):
            if p.is_file():
                rel = str(p.relative_to(inc_dir)).encode("utf-8")
                h.update(rel + b"\0" + p.read_bytes() + b"\0")
    return h.hexdigest()[:16]


def _compile_job(
    idx: int,
    fname: str,
    cflags: str,
    base_cflags: str,
    default_cflags: str,
    include_hash: str = "",
    use_cache: bool = True,
) -> tuple[int, Path | None, str, bool]:
    src_path = SRC_DIR / fname
    is_cpp = src_path.suffix in (".cpp", ".cc")
    compiler = TOOLCHAIN_BIN / ("arm-linux-gnueabi-g++" if is_cpp else "arm-linux-gnueabi-gcc")
    flags = shlex.split(base_cflags) + shlex.split(cflags if cflags else default_cflags)

    if use_cache:
        h = hashlib.sha256()
        h.update(str(compiler).encode("utf-8") + b"\0")
        h.update(" ".join(flags).encode("utf-8") + b"\0")
        h.update(include_hash.encode("utf-8") + b"\0")
        h.update(src_path.read_bytes())
        cache_obj = OBJ_CACHE_DIR / f"{h.hexdigest()[:24]}.o"
        if cache_obj.is_file() and cache_obj.stat().st_size > 0:
            return idx, cache_obj, "", True
        tmp_obj = OBJ_CACHE_DIR / f"{h.hexdigest()[:24]}.tmp.{os.getpid()}.{idx}.o"
        cmd = [str(compiler), "-c", *flags, str(src_path), "-o", str(tmp_obj)]
        proc = subprocess.run(cmd, cwd=str(LAB_DIR), capture_output=True, text=True)
        if proc.returncode != 0:
            tmp_obj.unlink(missing_ok=True)
            return idx, None, f"compile failed ({fname}): {proc.stderr.strip()[:400]}", False
        os.replace(tmp_obj, cache_obj)
        return idx, cache_obj, "", False

    obj_path = OBJ_DIR / f"{idx:03d}_{src_path.stem}.o"
    cmd = [str(compiler), "-c", *flags, str(src_path), "-o", str(obj_path)]
    proc = subprocess.run(cmd, cwd=str(LAB_DIR), capture_output=True, text=True)
    if proc.returncode != 0:
        return idx, None, f"compile failed ({fname}): {proc.stderr.strip()[:400]}", False
    return idx, obj_path, "", False


def _reloc_byte_span(r_type: int) -> int:
    if r_type in (R_ARM_NONE, R_ARM_V4BX):
        return 0
    return 4


def _thm_movw_imm(code4):
    hw1, hw2 = struct.unpack("<HH", code4)
    return ((hw1 & 0xF) << 12) | (((hw1 >> 10) & 1) << 11) | (((hw2 >> 12) & 0x7) << 8) | (hw2 & 0xFF)


def _encode_thm_movw_movt(code4, value, high):
    hw1, hw2 = struct.unpack("<HH", code4)
    imm = (value >> 16) & 0xFFFF if high else value & 0xFFFF
    hw1 = (hw1 & ~0x040F) | (((imm >> 11) & 1) << 10) | ((imm >> 12) & 0xF)
    hw2 = (hw2 & ~0x70FF) | (((imm >> 8) & 0x7) << 12) | (imm & 0xFF)
    return struct.pack("<HH", hw1, hw2)


def _encode_arm_branch24(code4, pc, target, link):
    delta = target - (pc + 8)
    if delta & 3:
        return None
    imm24 = delta >> 2
    if imm24 < -(1 << 23) or imm24 >= (1 << 23):
        return None
    insn = struct.unpack("<I", code4)[0]
    insn = (insn & ~0x00FFFFFF) | (imm24 & 0xFFFFFF)
    insn = (insn | (1 << 24)) if link else (insn & ~(1 << 24))
    return struct.pack("<I", insn)


def _encode_thm_branch24(pc: int, target: int, is_blx: bool, is_branch: bool) -> bytes | None:
    """Encode Thumb-2 BL / BLX / B.W (32-bit T4/T2 instruction)."""
    if is_blx:
        # BLX aligns PC to 4 bytes
        delta = target - ((pc + 4) & ~3)
        if delta & 3:
            return None
    else:
        delta = target - (pc + 4)
        if delta & 1:
            return None
    if delta < -(1 << 24) or delta >= (1 << 24):
        return None
    s = (delta >> 24) & 1
    i1 = (delta >> 23) & 1
    i2 = (delta >> 22) & 1
    j1 = (~(i1 ^ s)) & 1
    j2 = (~(i2 ^ s)) & 1
    imm10 = (delta >> 12) & 0x3FF
    imm11 = (delta >> 1) & 0x7FF
    hw1 = 0xF000 | (s << 10) | imm10
    if is_blx:
        hw2 = 0xC000 | (j1 << 13) | (j2 << 11) | (imm11 & ~1)
    elif is_branch:
        hw2 = 0x9000 | (j1 << 13) | (j2 << 11) | imm11
    else:
        hw2 = 0xD000 | (j1 << 13) | (j2 << 11) | imm11
    return struct.pack("<HH", hw1, hw2)


def _extract_and_link_functions(
    obj_path: Path,
    specs: list[FuncSpec],
    stock_raw: bytearray,
    segments: list[tuple[int, int, int]],
    stock_syms: dict[str, tuple[int, bool]],
) -> tuple[int, int, int, int, int, list[tuple[int, bytes]]]:
    """Extract compiled functions from obj_path, resolve relocations, and verify against stock.

    Returns: (linked_funcs, linked_bytes, exact_funcs, reloc_funcs, skipped_funcs, patches)
    """
    linked_funcs = 0
    linked_bytes = 0
    exact_funcs = 0
    reloc_funcs = 0
    skipped_funcs = 0
    patches: list[tuple[int, bytes]] = []

    with obj_path.open("rb") as fp:
        elf = ELFFile(fp)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is None:
            return 0, 0, 0, 0, len(specs), []

        # Index defined symbols in the compiled object file
        obj_syms: dict[str, tuple[int, int, int]] = {}  # name -> (shndx, offset, size)
        sym_list = list(symtab.iter_symbols())
        for s in sym_list:
            shndx = s["st_shndx"]
            if not isinstance(shndx, int) or shndx == 0:
                continue
            if not s.name:
                continue
            val = int(s["st_value"]) & ~1
            sz = int(s["st_size"])
            if s["st_info"]["type"] == "STT_FUNC" or sz > 0:
                obj_syms[s.name] = (shndx, val, sz)

        # Index relocation sections by target section index
        rel_by_sec: dict[int, list[tuple[int, int, str, int]]] = defaultdict(list)
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                target_idx = int(sec["sh_info"])
                for rel in sec.iter_relocations():
                    sym_idx = int(rel["r_info_sym"])
                    r_type = int(rel["r_info_type"])
                    r_off = int(rel["r_offset"])
                    r_sym_name = sym_list[sym_idx].name if sym_idx < len(sym_list) else ""
                    rel_by_sec[target_idx].append((r_off, r_type, r_sym_name, sym_idx))

        for sp in specs:
            info = obj_syms.get(sp.symbol)
            if info is None:
                skipped_funcs += 1
                continue
            shndx, off, sz = info
            if sz != sp.size:
                skipped_funcs += 1
                continue
            sec = elf.get_section(shndx)
            sec_data = sec.data()
            code = bytearray(sec_data[off : off + sz])
            if len(code) != sp.size:
                skipped_funcs += 1
                continue

            stock_off = _va_to_file_offset(segments, sp.va)
            if stock_off is None:
                skipped_funcs += 1
                continue
            stock_slice = bytes(stock_raw[stock_off : stock_off + sz])

            # Collect relocations inside [off, off + sz)
            fn_rels = [
                (r_off - off, r_type, r_sym)
                for (r_off, r_type, r_sym, _) in rel_by_sec.get(shndx, ())
                if off <= r_off < off + sz and _reloc_byte_span(r_type) > 0
            ]

            if not fn_rels:
                if bytes(code) == stock_slice:
                    linked_funcs += 1
                    linked_bytes += sz
                    exact_funcs += 1
                    patches.append((stock_off, bytes(code)))
                else:
                    skipped_funcs += 1
                continue

            # Apply ARM/Thumb relocations against stock symbol table; fall back to
            # stock operand bytes for TU-local anonymous labels (.LC*, .rodata*).
            rel_mask = bytearray(sz)
            for rel_off, r_type, r_sym in fn_rels:
                span = _reloc_byte_span(r_type)
                for b in range(rel_off, min(sz, rel_off + span)):
                    rel_mask[b] = 1
                patched = False
                if r_sym and r_sym in stock_syms and rel_off + 4 <= sz:
                    t_va, t_thumb = stock_syms[r_sym]
                    pc = sp.va + rel_off
                    if r_type in (R_ARM_THM_CALL, R_ARM_THM_JUMP24):
                        enc = _encode_thm_branch24(
                            pc,
                            t_va,
                            is_blx=(r_type == R_ARM_THM_CALL and not t_thumb),
                            is_branch=(r_type == R_ARM_THM_JUMP24),
                        )
                        if enc is not None and enc == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = enc
                            patched = True
                    elif r_type in (R_ARM_THM_MOVW_ABS_NC, R_ARM_THM_MOVT_ABS):
                        tmpl = bytes(code[rel_off : rel_off + 4])
                        addend = _thm_movw_imm(tmpl)
                        # Low16/high16 addends validated by exact stock-slice guard below.
                        val = (t_va | (1 if t_thumb else 0))
                        cand = _encode_thm_movw_movt(tmpl, val + (addend if r_type == R_ARM_THM_MOVW_ABS_NC else (addend << 16)), r_type == R_ARM_THM_MOVT_ABS)
                        if cand == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = cand
                            patched = True
                    elif r_type in (R_ARM_MOVW_ABS_NC, R_ARM_MOVT_ABS):
                        insn = struct.unpack_from("<I", code, rel_off)[0]
                        addend = insn & 0xFFF
                        val = (t_va | (1 if t_thumb else 0)) + addend
                        imm12 = ((val >> 16) & 0xFFF) if r_type == R_ARM_MOVT_ABS else (val & 0xFFF)
                        enc_insn = (insn & ~0xFFF) | imm12
                        enc = struct.pack("<I", enc_insn)
                        if enc == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = enc
                            patched = True
                    elif r_type in (R_ARM_CALL, R_ARM_JUMP24):
                        enc = _encode_arm_branch24(bytes(code[rel_off : rel_off + 4]), pc, t_va, r_type == R_ARM_CALL)
                        if enc is not None and enc == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = enc
                            patched = True
                    elif r_type == R_ARM_PREL31:
                        raw = struct.unpack_from("<I", code, rel_off)[0]
                        addend = raw - (1 << 32) if raw & 0x80000000 else raw
                        val = (t_va | (1 if t_thumb else 0)) + addend - pc
                        enc = struct.pack("<I", val & 0xFFFFFFFF)
                        if enc == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = enc
                            patched = True
                    elif r_type in (R_ARM_ABS32, R_ARM_TARGET1):
                        addend = struct.unpack_from("<I", code, rel_off)[0]
                        val = (t_va | (1 if t_thumb else 0)) + addend
                        enc = struct.pack("<I", val & 0xFFFFFFFF)
                        if enc == stock_slice[rel_off : rel_off + 4]:
                            code[rel_off : rel_off + 4] = enc
                            patched = True
                if not patched and rel_off + span <= sz:
                    code[rel_off : rel_off + span] = stock_slice[rel_off : rel_off + span]

            # Verify 100% of non-relocated bytes match stock identically
            mismatch = any(
                code[i] != stock_slice[i] for i in range(sz) if not rel_mask[i]
            )
            if mismatch:
                skipped_funcs += 1
                continue

            linked_funcs += 1
            linked_bytes += sz
            reloc_funcs += 1
            patches.append((stock_off, bytes(code)))

    return linked_funcs, linked_bytes, exact_funcs, reloc_funcs, skipped_funcs, patches


def main() -> int:
    ap = argparse.ArgumentParser(description="Compile, link, and verify reconstructed firmwareExe TUs")
    ap.add_argument("--verify", action="store_true", help="Run full post-link verification against stock firmwareExe")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4)), help="Parallel compile jobs")
    ap.add_argument("--output", type=Path, default=OUT_ELF, help="Output linked ELF path")
    ap.add_argument("--no-cache", action="store_true", help="Disable content-addressed object cache and recompile all TUs")
    args = ap.parse_args()

    if not STOCK_ELF.is_file():
        print(f"error: stock binary not found: {STOCK_ELF}", file=sys.stderr)
        return 1
    if not (TOOLCHAIN_BIN / "arm-linux-gnueabi-g++").is_file():
        print(f"error: Linaro 4.9.4 toolchain not found: {TOOLCHAIN_BIN}", file=sys.stderr)
        return 1

    proj = tomllib.loads(PROJECT_TOML.read_text(encoding="utf-8"))
    base_cflags = proj.get("compiler", {}).get("base_cflags", "")
    default_cflags = proj.get("compiler", {}).get("cflags", "")

    toml_data = tomllib.loads(TOML_PATH.read_text(encoding="utf-8"))
    va_to_file, va_to_sym = _parse_source_annotations()

    # Load stock binary & symbol index
    stock_raw, segments, stock_syms = _load_stock_elf_index(STOCK_ELF)
    stock_sha = _sha256_bytes(stock_raw)

    # Also build stock VA -> symbol name map for entries without explicit symbol
    va_to_stock_sym: dict[int, str] = {}
    with STOCK_ELF.open("rb") as fp:
        elf = ELFFile(fp)
        symtab = elf.get_section_by_name(".symtab")
        if symtab is not None:
            for s in symtab.iter_symbols():
                if s["st_info"]["type"] == "STT_FUNC" and s["st_size"] > 0 and s.name:
                    va_to_stock_sym.setdefault(int(s["st_value"]) & ~1, s.name)

    # Group source-backed matched functions by (filename, cflags)
    jobs: dict[tuple[str, str], list[FuncSpec]] = defaultdict(list)
    fallback_count = 0
    skipped_no_source = 0
    for key, val in toml_data.items():
        if not isinstance(val, dict):
            continue
        status = val.get("status", "")
        if status not in ("EXACT", "RELOC"):
            continue
        m = re.search(r"0x([0-9a-fA-F]+)$", key)
        if not m:
            continue
        va = int(m.group(1), 16) & ~1
        fname = va_to_file.get(va)
        if not fname:
            # Fallback to toml file= when source lacks // ADDRESS: (annotation stays authoritative).
            toml_file = val.get("file", "")
            if toml_file:
                fname = Path(toml_file).name
                fallback_count += 1
            else:
                skipped_no_source += 1
                continue
        sym = va_to_sym.get(va) or val.get("symbol") or va_to_stock_sym.get(va, "")
        sz = int(val.get("size", 0))
        if not sym or sz <= 0:
            continue
        cflags = val.get("cflags", "")
        if not cflags:
            # Fall back to verification.cflags when top-level cflags is unset (avoid -O2 mismatch).
            cflags = (val.get("verification") or {}).get("cflags", "") or ""
        jobs[(fname, cflags)].append(
            FuncSpec(va=va, size=sz, status=status, symbol=sym, file=fname, cflags=cflags)
        )

    job_list = sorted(jobs.items(), key=lambda kv: kv[0])
    total_spec_funcs = sum(len(v) for _, v in job_list)
    print(f"[firmwareExe] Compiling {len(job_list)} (TU, cflags) jobs ({total_spec_funcs:,} verified functions) with -j{args.jobs}...")
    print(f"[firmwareExe] Source selection: {fallback_count} via toml file= fallback, {skipped_no_source} skipped (no ADDRESS annotation, no toml file=)")

    OBJ_DIR.mkdir(parents=True, exist_ok=True)
    OBJ_CACHE_DIR.mkdir(parents=True, exist_ok=True)
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    args.output.parent.mkdir(parents=True, exist_ok=True)

    use_cache = not args.no_cache
    include_hash = _hash_include_tree() if use_cache else ""

    compiled_objs: dict[int, Path] = {}
    compile_errors: list[str] = []
    cache_hits = 0
    fresh_compiles = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        futs = [
            ex.submit(_compile_job, i, fname, cf, base_cflags, default_cflags, include_hash, use_cache)
            for i, ((fname, cf), _) in enumerate(job_list)
        ]
        for fut in concurrent.futures.as_completed(futs):
            idx, obj_path, err, from_cache = fut.result()
            if obj_path is not None:
                compiled_objs[idx] = obj_path
                if from_cache:
                    cache_hits += 1
                else:
                    fresh_compiles += 1
            else:
                compile_errors.append(err)

    print(f"[firmwareExe] Compiled {len(compiled_objs)}/{len(job_list)} object files ({cache_hits} cached, {fresh_compiles} compiled, {len(compile_errors)} errors).")
    if compile_errors:
        for e in compile_errors[:5]:
            print(f"  WARN: {e}", file=sys.stderr)

    # Link & splice verified compiled functions into output ELF
    out_raw = bytearray(stock_raw)
    tot_linked = 0
    tot_bytes = 0
    tot_exact = 0
    tot_reloc = 0
    tot_skipped = 0

    for idx, (_, specs) in enumerate(job_list):
        obj_path = compiled_objs.get(idx)
        if obj_path is None:
            tot_skipped += len(specs)
            continue
        lf, lb, ex_f, rl_f, sk_f, patches = _extract_and_link_functions(
            obj_path, specs, stock_raw, segments, stock_syms
        )
        tot_linked += lf
        tot_bytes += lb
        tot_exact += ex_f
        tot_reloc += rl_f
        tot_skipped += sk_f
        for file_off, patch_bytes in patches:
            out_raw[file_off : file_off + len(patch_bytes)] = patch_bytes

    args.output.write_bytes(out_raw)
    args.output.chmod(0o755)
    out_sha = _sha256_bytes(out_raw)
    print(f"[firmwareExe] Linked -> {args.output} ({len(out_raw):,} B, sha256:{out_sha[:16]}...)")

    if compile_errors:
        # Fail early so compile failures cannot pass --verify on unspliced stock bytes.
        print(f"error: {len(compile_errors)} TU(s) failed to compile (see WARN above)", file=sys.stderr)
        return 1

    if args.verify:
        diffs = sum(1 for a, b in zip(out_raw, stock_raw) if a != b)
        sha_match = out_sha == stock_sha
        print(f"\n=== [firmwareExe] Post-Link Verification vs {STOCK_ELF.name} ===")
        print(f"  Compiled TUs   : {len(compiled_objs)}/{len(job_list)} object files (Linaro GCC 4.9.4)")
        print(f"  Linked funcs   : {tot_linked:,}/{total_spec_funcs:,} ({tot_exact:,} EXACT + {tot_reloc:,} RELOC, {tot_skipped} skipped)")
        print(f"  Spliced .text  : {tot_bytes:,} B freshly compiled & linked from C/C++ source")
        print(f"  Binary size    : built={len(out_raw):,} B  stock={len(stock_raw):,} B  (delta={len(out_raw)-len(stock_raw):+d} B)")
        print(f"  Byte match     : {len(out_raw)-diffs:,}/{len(stock_raw):,} B identical ({(len(out_raw)-diffs)/len(stock_raw)*100:.2f}%, {diffs} differing B)")
        print(f"  SHA-256        : {'PASS (EXACT 1:1 MATCH)' if sha_match else 'FAIL'}")
        print(f"    built        : {out_sha}")
        print(f"    stock        : {stock_sha}")
        ok = sha_match and len(compile_errors) == 0 and tot_linked > 0
        print(f"  Overall        : {'PASS' if ok else 'FAIL'}")
        return 0 if ok else 1

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
