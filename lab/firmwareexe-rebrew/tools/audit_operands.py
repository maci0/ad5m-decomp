#!/usr/bin/env python3
"""Compare the relocated operands of matched firmwareExe functions with stock.

A RELOC match compares instructions and ignores relocated operands, so a
function can count as matched while it calls the wrong function or uses the
wrong text. This tool resolves every relocated operand of the compiled
sources and compares its target with the one in the stock binary:

  call / address   the symbol must lie at the stock target
  text             the string literal must equal the stock string
  constant data    the first bytes of the object must equal the stock bytes

An operand whose symbol does not exist in the stock symbol table cannot be
checked and is counted as unknown.

    python3 lab/firmwareexe-rebrew/tools/audit_operands.py [--jobs N] [--file F] [--json OUT]

Needs the stock binary and the Linaro GCC 4.9.4 toolchain, like
build-firmwareexe.py. Exit status is 1 when an operand
or an instruction differs.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import importlib.util
import json
import re
import struct
import subprocess
import sys
import tempfile
import tomllib
from collections import defaultdict
from dataclasses import asdict, dataclass
from pathlib import Path

from elftools.elf.elffile import ELFFile
from elftools.elf.relocation import RelocationSection

LAB_DIR = Path(__file__).resolve().parents[1]
_spec = importlib.util.spec_from_file_location("build_firmwareexe", LAB_DIR / "build-firmwareexe.py")
assert _spec is not None and _spec.loader is not None
bf = importlib.util.module_from_spec(_spec)
sys.modules[_spec.name] = bf
_spec.loader.exec_module(bf)

DATA_PREFIX = 8
MAX_STRING = 4096
# GCC numbers its function clones per file, so .part.0 and .part.6 can be the same code.
CLONE = re.compile(r"\.(part|isra|constprop)\.\d+")


@dataclass
class Finding:
    file: str
    function: str
    va: int
    offset: int
    kind: str
    ours: str
    stock: str


def branch_target(code: bytes, pc: int) -> int:
    """Target of a Thumb-2 BL, BLX or B.W at ``pc``."""
    h1, h2 = struct.unpack("<HH", code)
    s = (h1 >> 10) & 1
    i1 = 1 - (((h2 >> 13) & 1) ^ s)
    i2 = 1 - (((h2 >> 11) & 1) ^ s)
    imm = (s << 24) | (i1 << 23) | (i2 << 22) | ((h1 & 0x3FF) << 12) | ((h2 & 0x7FF) << 1)
    if s:
        imm -= 1 << 25
    base = pc + 4
    if h2 & 0xD000 == 0xC000:  # BLX switches to ARM state, which is word aligned
        base &= ~3
    return (base + imm) & 0xFFFFFFFF


def same_clone(ours: str, stock: set[str]) -> bool:
    return bool(CLONE.search(ours)) and CLONE.sub("", ours) in {CLONE.sub("", name) for name in stock}


class Stock:
    def __init__(self, path: Path) -> None:
        self.raw, self.segments, _ = bf._load_stock_elf_index(path)
        self.by_name: dict[str, set[int]] = defaultdict(set)
        self.by_va: dict[int, set[str]] = defaultdict(set)
        with path.open("rb") as fp:
            elf = ELFFile(fp)
            for name in (".symtab", ".dynsym"):
                table = elf.get_section_by_name(name)
                for s in table.iter_symbols() if table else ():
                    if s.name and s["st_shndx"] != "SHN_UNDEF" and not s.name.startswith("$"):
                        self.add(s.name, int(s["st_value"]) & (~1 if s["st_info"]["type"] == "STT_FUNC" else ~0))
            self._plt(elf)

    def add(self, name: str, va: int) -> None:
        name = name.split("@")[0]
        self.by_name[name].add(va)
        self.by_va[va].add(name)

    def _plt(self, elf: ELFFile) -> None:
        """Map each PLT entry to its import by decoding the GOT slot it loads."""
        rel, plt = elf.get_section_by_name(".rel.plt"), elf.get_section_by_name(".plt")
        if rel is None or plt is None:
            return
        symbols = elf.get_section(rel["sh_link"])
        slots = {int(r["r_offset"]): symbols.get_symbol(r["r_info_sym"]).name for r in rel.iter_relocations()}
        data, base = plt.data(), int(plt["sh_addr"])

        def rotated(insn: int) -> int:
            turn = 2 * ((insn >> 8) & 0xF)
            imm = insn & 0xFF
            return ((imm >> turn) | (imm << (32 - turn))) & 0xFFFFFFFF if turn else imm

        for off in range(0, len(data) - 11, 4):
            a, b, c = struct.unpack_from("<III", data, off)
            if a & 0xFFFFF000 == 0xE28FC000 and b & 0xFFFFF000 == 0xE28CC000 and c & 0xFFFFF000 == 0xE5BCF000:
                name = slots.get((base + off + 8 + rotated(a) + rotated(b) + (c & 0xFFF)) & 0xFFFFFFFF)
                if name:
                    self.add(name, base + off)
                    if off >= 4 and data[off - 4 : off] == b"\x78\x47\xc0\x46":  # bx pc; nop
                        self.add(name, base + off - 4)

    def read(self, va: int, size: int) -> bytes | None:
        off = bf._va_to_file_offset(self.segments, va)
        return None if off is None else bytes(self.raw[off : off + size])

    def describe(self, va: int) -> str:
        names = self.by_va.get(va) or self.by_va.get(va & ~1)
        return "/".join(sorted(names)[:3]) if names else f"0x{va:08x}"


def c_string(data: bytes) -> str | None:
    """Printable NUL-terminated text at the start of ``data``, or None."""
    end = data.find(b"\0")
    if end < 0:
        return None
    try:
        text = data[:end].decode("utf-8")
    except UnicodeDecodeError:
        return None
    return text if all(ch.isprintable() or ch in "\n\r\t\x1b\x03" for ch in text) else None


def audit_object(obj: Path, specs: list, stock: Stock) -> tuple[int, list[str], list[Finding], list[Finding]]:
    """Return (checked operands, functions whose code does not match, differing operands, unknown operands)."""
    checked = 0
    broken: list[str] = []
    wrong: list[Finding] = []
    unknown: list[Finding] = []
    with obj.open("rb") as fp:
        elf = ELFFile(fp)
        symtab = elf.get_section_by_name(".symtab")
        syms = list(symtab.iter_symbols())
        sections = [s.data() if s["sh_type"] == "SHT_PROGBITS" else b"" for s in elf.iter_sections()]
        names = [s.name for s in elf.iter_sections()]
        defined = {
            s.name: (s["st_shndx"], int(s["st_value"]) & ~1, int(s["st_size"]))
            for s in syms
            if s.name and isinstance(s["st_shndx"], int) and s["st_info"]["type"] == "STT_FUNC"
        }
        objects = [
            (s["st_shndx"], int(s["st_value"]), int(s["st_value"]) + int(s["st_size"]))
            for s in syms
            if s["st_info"]["type"] == "STT_OBJECT" and s["st_size"] > 0
        ]
        rels: dict[int, list] = defaultdict(list)
        for sec in elf.iter_sections():
            if isinstance(sec, RelocationSection):
                rels[int(sec["sh_info"])] += [
                    (int(r["r_offset"]), int(r["r_info_type"]), int(r["r_info_sym"])) for r in sec.iter_relocations()
                ]

        for sp in specs:
            info = defined.get(sp.symbol)
            label = f"{sp.file}: {sp.symbol} (0x{sp.va:08x})"
            if info is None or info[2] != sp.size:
                broken.append(f"{label}: " + ("symbol not in object" if info is None else f"size {info[2]}, stock {sp.size}"))
                continue
            shndx, start, size = info
            code = sections[shndx][start : start + size]
            theirs = stock.read(sp.va, size)
            if theirs is None:
                broken.append(f"{label}: address outside the stock file")
                continue
            loose = {
                b
                for off, kind, _ in rels.get(shndx, ())
                for b in range(off - start, off - start + bf._reloc_byte_span(kind))
            }
            if any(code[b] != theirs[b] for b in range(size) if b not in loose):
                broken.append(f"{label}: instructions differ")
                continue

            low: dict[tuple[int, int], tuple[int, int]] = {}
            for off, kind, idx in sorted(rels.get(shndx, ())):
                off -= start
                if not 0 <= off <= size - 4:
                    continue
                mine, other = code[off : off + 4], theirs[off : off + 4]
                pc = sp.va + off
                if kind in (bf.R_ARM_THM_CALL, bf.R_ARM_THM_JUMP24):
                    addend, target = 0, branch_target(other, pc)
                elif kind == bf.R_ARM_THM_MOVW_ABS_NC:
                    low[idx, mine[3] & 0xF] = (bf._thm_movw_imm(mine), bf._thm_movw_imm(other))
                    continue
                elif kind == bf.R_ARM_THM_MOVT_ABS:
                    pair = low.get((idx, mine[3] & 0xF))
                    if pair is None:
                        continue
                    addend, target = pair[0], pair[1] | (bf._thm_movw_imm(other) << 16)
                elif kind in (bf.R_ARM_ABS32, bf.R_ARM_TARGET1):
                    addend, target = struct.unpack("<I", mine)[0], struct.unpack("<I", other)[0]
                else:
                    continue

                sym = syms[idx]
                where = (sp.file, sp.symbol, sp.va, off)
                section = sym["st_shndx"]
                local = isinstance(section, int)
                if sym.name and not sym.name.startswith(".L") and sym["st_info"]["type"] != "STT_SECTION":
                    homes = stock.by_name.get(sym.name)
                    if same_clone(sym.name, stock.by_va.get(target & ~1, set())):
                        checked += 1
                        continue
                    if homes:
                        checked += 1
                        signed = addend - (1 << 32) if addend & 0x80000000 else addend
                        if not any(target & ~1 == (home + signed) & 0xFFFFFFFE or target == (home + signed) & 0xFFFFFFFF for home in homes):
                            wrong.append(Finding(*where, "symbol", sym.name + (f"+{signed}" if signed else ""), stock.describe(target)))
                        continue
                    if not local or not names[section].startswith(".rodata"):
                        unknown.append(Finding(*where, "symbol", sym.name, stock.describe(target)))
                        continue
                if not local or not names[section].startswith(".rodata"):
                    unknown.append(Finding(*where, names[section] if local else "?", sym.name, stock.describe(target)))
                    continue

                at = int(sym["st_value"]) + addend
                ours = sections[section][at : at + MAX_STRING]
                theirs_data = stock.read(target, MAX_STRING) or b""
                checked += 1
                text = c_string(ours)
                if text is not None and (".str" in names[section] or len(text) > 2):
                    other_text = c_string(theirs_data)
                    if other_text != text:
                        path = text.endswith((".cpp", ".hpp", ".h", ".c", ".cc")) and "/" in text
                        kind_name = "path" if path and other_text and "/" in other_text else "text"
                        wrong.append(Finding(*where, kind_name, text, stock.describe(target) if other_text is None else other_text))
                    continue
                if text is not None and len(text) <= 2 and theirs_data.startswith(text.encode() + b"\0"):
                    continue
                # Words that hold addresses differ until link time; compare the others.
                ends = [end - at for sec, first, end in objects if sec == section and first <= at < end]
                length = min([DATA_PREFIX, len(ours), *ends])
                fixed = {b for o, _, _ in rels.get(section, ()) for b in range(o - at, o - at + 4)}
                if any(ours[b] != theirs_data[b] for b in range(length) if b not in fixed):
                    wrong.append(Finding(*where, "data", ours[:length].hex(), theirs_data[:length].hex()))
    return checked, broken, wrong, unknown


def load_jobs(only: str | None) -> tuple[list, str, str]:
    """Group matched, source-backed functions by (file, cflags)."""
    project = tomllib.loads(bf.PROJECT_TOML.read_text(encoding="utf-8")).get("compiler", {})
    va_file, va_sym = bf._parse_source_annotations()
    copies: dict[int, set[str]] = defaultdict(set)
    for path in bf.SRC_DIR.iterdir():
        if path.suffix in (".c", ".cpp", ".cc"):
            for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
                if m := bf.ADDR_RX.match(line):
                    copies[int(m[1], 16) & ~1].add(path.name)
    for va, names in sorted(copies.items()):
        if len(names) > 1:
            print(f"warning: 0x{va:08x} is annotated in {', '.join(sorted(names))}; only {va_file[va]} is checked", file=sys.stderr)
    stock_names: dict[int, str] = {}
    with bf.STOCK_ELF.open("rb") as fp:
        for s in ELFFile(fp).get_section_by_name(".symtab").iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s["st_size"] > 0 and s.name:
                stock_names.setdefault(int(s["st_value"]) & ~1, s.name)
    jobs: dict[tuple[str, str], list] = defaultdict(list)
    for key, row in tomllib.loads(bf.TOML_PATH.read_text(encoding="utf-8")).items():
        m = re.search(r"0x([0-9a-fA-F]+)$", key)
        if m is None or not isinstance(row, dict) or row.get("status") not in ("EXACT", "RELOC"):
            continue
        va = int(m[1], 16) & ~1
        name = va_file.get(va) or Path(row.get("file", "")).name
        symbol = va_sym.get(va) or row.get("symbol") or stock_names.get(va, "")
        if not name or not symbol or not row.get("size") or (only and only not in name):
            continue
        cflags = row.get("cflags") or (row.get("verification") or {}).get("cflags") or ""
        jobs[name, cflags].append(bf.FuncSpec(va, int(row["size"]), row["status"], symbol, name, cflags))
    return sorted(jobs.items()), project.get("base_cflags", ""), project.get("cflags", "")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--jobs", type=int, default=4, help="parallel compiler runs")
    ap.add_argument("--file", help="only sources whose name contains this text")
    ap.add_argument("--json", type=Path, help="write all findings to this file")
    ap.add_argument("--unknown", action="store_true", help="also list operands that cannot be checked")
    ap.add_argument("--paths", action="store_true", help="also list embedded source paths (__FILE__) that differ")
    args = ap.parse_args()
    for need in (bf.STOCK_ELF, bf.TOOLCHAIN_BIN / "arm-linux-gnueabi-g++"):
        if not need.is_file():
            print(f"error: not found: {need}", file=sys.stderr)
            return 2

    stock = Stock(bf.STOCK_ELF)
    jobs, base, default = load_jobs(args.file)
    checked = functions = 0
    broken: list[str] = []
    wrong: list[Finding] = []
    unknown: list[Finding] = []
    errors: list[str] = []
    with tempfile.TemporaryDirectory(dir=bf.REPO_ROOT / "build") as tmp:

        def run(i: int) -> tuple[Path | None, str]:
            (name, cflags), _ = jobs[i]
            src = bf.SRC_DIR / name
            cc = "g++" if src.suffix in (".cpp", ".cc") else "gcc"
            out = Path(tmp) / f"{i}.o"
            cmd = [str(bf.TOOLCHAIN_BIN / f"arm-linux-gnueabi-{cc}"), "-c", *bf.shlex.split(f"{base} {cflags or default}"), str(src), "-o", str(out)]
            res = subprocess.run(cmd, cwd=LAB_DIR, capture_output=True, text=True, timeout=600)
            return (out, "") if res.returncode == 0 else (None, f"{name}: {res.stderr.strip()[:300]}")

        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for (_, specs), (obj, error) in zip(jobs, pool.map(run, range(len(jobs)))):
                if obj is None:
                    errors.append(error)
                    continue
                c, s, w, u = audit_object(obj, specs, stock)
                functions += len(specs) - len(s)
                checked += c
                broken += s
                wrong += w
                unknown += u
                obj.unlink()

    paths = [f for f in wrong if f.kind == "path"]
    wrong = [f for f in wrong if f.kind != "path"]
    for f in sorted(wrong + (paths if args.paths else []), key=lambda f: (f.file, f.va, f.offset)):
        print(f"{f.file}: {f.function} (0x{f.va:08x}+0x{f.offset:x}) {f.kind}: ours {f.ours!r}, stock {f.stock!r}")
    if args.unknown:
        for f in sorted(unknown, key=lambda f: (f.file, f.va, f.offset)):
            print(f"unknown {f.file}: {f.function} (0x{f.va:08x}+0x{f.offset:x}): ours {f.ours!r}, stock {f.stock!r}")
    for line in broken:
        print(f"not matched: {line}")
    for e in errors:
        print(f"compile error: {e}", file=sys.stderr)
    if args.json:
        args.json.write_text(json.dumps({"wrong": [asdict(f) for f in wrong], "paths": [asdict(f) for f in paths], "unknown": [asdict(f) for f in unknown]}, indent=1), encoding="utf-8")
    print(
        f"{functions:,} functions, {checked:,} operands checked, {len(wrong):,} differ in "
        f"{len({f.va for f in wrong}):,} functions, {len(paths):,} source paths differ, {len(unknown):,} unknown, {len(broken):,} functions not matched, {len(errors)} compile errors"
    )
    return 1 if wrong or broken or errors else 0


if __name__ == "__main__":
    raise SystemExit(main())
