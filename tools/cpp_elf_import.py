#!/usr/bin/env python3
"""Standalone C++ / Qt4 / DWARF ELF metadata importer for Rebrew decompilation labs.

Extracts structural metadata from unstripped (or partially DWARF-annotated) ELF
binaries (such as FlashForge's ``firmwareExe``) that Rebrew does not yet import
automatically:

  1. ``tus``:      ``STT_FILE`` translation unit grouping + Rebrew coverage map
                    + optional per-TU ``.cpp`` skeleton scaffolding.
  2. ``classes``:  Itanium C++ ABI RTTI (``_ZTI*`` inheritance & base offsets),
                    vtables (``_ZTV*`` slot layouts), demangled method inventory,
                    and optional C++ ``.h`` class header scaffolding.
  3. ``qt-meta``:  Qt 4 ``QMetaObject`` (``staticMetaObject``) parser extracting
                    superclass, signals, slots, properties, enums, and classinfo.
  4. ``dwarf``:    DWARF ``.debug_info`` struct/typedef/prototype extractor.
  5. ``summary``:  Combined high-level inventory of all four metadata sources.
  6. ``consolidate``: Read-only plan for folding fragmented reconstructed
                    sources (``ff_batch*_*.cpp`` / ``lib_batch*_*.cpp``) back
                    into their original class/TU-owned files. Groups matched
                    functions by original ``STT_FILE`` TU, splits moc TU
                    bodies from class TU bodies, refuses mixed compiler flags
                    (never ``-O0`` ffsdk with ``-O2`` Qt), flags duplicate VAs
                    and unbound VAs, and emits the exact ``rebrew source
                    rehome`` commands plus per-target verification commands.
                    Never edits sources, metadata, or the toml itself.
  7. ``next``:       Ranked unmatched first-party candidate queue for the
                    matching lanes: demangled-owner library filter (Qt /
                    libstdc++ templates / boost / Json / mqtt / AlibabaCloud
                    OSS / paho C / rtmp / zlib / libqrencode), clone-suffix
                    and ``_GLOBAL__sub_I`` exclusion, cohesive owner-cluster
                    grouping, and ``--min-size``/``--max-size`` banding
                    (default 16 B..1,500 B per the matching review brief).

Zero third-party dependencies beyond ``pyelftools`` and ``c++filt`` (or
``arm-none-eabi-c++filt``).
"""

from __future__ import annotations

import argparse
import bisect
import hashlib
import json
import re
import shutil
import struct
import subprocess
import sys
import tomllib
from collections import defaultdict
from dataclasses import asdict, dataclass, field
from pathlib import Path
from typing import Any

from elftools.elf.elffile import ELFFile


# ---------------------------------------------------------------------------
# Low-level ELF memory & demangling helpers
# ---------------------------------------------------------------------------


class ELFImage:
    """Fast VA-to-bytes reader and symbol/relocation index over an ELF file."""

    def __init__(self, path: Path) -> None:
        self.path = path
        self._fp = path.open("rb")
        self.elf = ELFFile(self._fp)
        self.little_endian = self.elf.little_endian
        self.is_64 = self.elf.elfclass == 64
        self.ptr_size = 8 if self.is_64 else 4
        self.ptr_fmt = ("<" if self.little_endian else ">") + ("Q" if self.is_64 else "I")
        self.u32_fmt = ("<" if self.little_endian else ">") + "I"
        self.i32_fmt = ("<" if self.little_endian else ">") + "i"
        self.is_arm = self.elf["e_machine"] == "EM_ARM"

        # Cache PT_LOAD segments for O(1) VA -> bytes reads
        self._segments: list[tuple[int, int, bytes]] = []
        for seg in self.elf.iter_segments():
            if seg["p_type"] == "PT_LOAD":
                vaddr = int(seg["p_vaddr"])
                data = seg.data()
                self._segments.append((vaddr, vaddr + len(data), data))

        # Index symbols by VA (and Thumb-cleared VA) and by name
        self.syms_by_name: dict[str, tuple[int, int, str]] = {}
        self.syms_by_va: dict[int, list[str]] = defaultdict(list)
        self.relocs_by_va: dict[int, str] = {}
        self._index_symbols()

    def close(self) -> None:
        self._fp.close()

    def __enter__(self) -> ELFImage:
        return self

    def __exit__(self, *_: Any) -> None:
        self.close()

    def _index_symbols(self) -> None:
        for sec_name in (".symtab", ".dynsym"):
            sec = self.elf.get_section_by_name(sec_name)
            if sec is None:
                continue
            for sym in sec.iter_symbols():
                name = sym.name
                if not name:
                    continue
                # Normalize "@@VERSION" suffixes (.symtab) to bare names (.dynsym) to avoid duplicate classes; defined VA beats VA 0.
                bare = name.split("@", 1)[0]
                va = int(sym["st_value"])
                sz = int(sym["st_size"])
                st_type = sym["st_info"]["type"]
                cur = self.syms_by_name.get(bare)
                if cur is None or (cur[0] == 0 and va != 0):
                    self.syms_by_name[bare] = (va, sz, st_type)
                if va != 0:
                    clean_va = va & ~1 if (self.is_arm and st_type == "STT_FUNC") else va
                    if bare not in self.syms_by_va[clean_va]:
                        self.syms_by_va[clean_va].append(bare)

        # Index dynamic relocations (.rel.dyn / .rela.dyn) for external pointers
        for rel_name in (".rel.dyn", ".rela.dyn"):
            rel_sec = self.elf.get_section_by_name(rel_name)
            if rel_sec is None:
                continue
            dynsym = self.elf.get_section(rel_sec["sh_link"])
            if dynsym is None:
                continue
            for rel in rel_sec.iter_relocations():
                sym_idx = rel["r_info_sym"]
                if sym_idx == 0:
                    continue
                sym = dynsym.get_symbol(sym_idx)
                if sym and sym.name:
                    self.relocs_by_va[int(rel["r_offset"])] = sym.name

    def read_bytes(self, va: int, size: int) -> bytes | None:
        if va == 0 or size <= 0:
            return None
        for start, end, data in self._segments:
            if start <= va and va + size <= end:
                off = va - start
                return data[off : off + size]
        return None

    def read_ptr(self, va: int) -> int | None:
        raw = self.read_bytes(va, self.ptr_size)
        if raw is None:
            return None
        return struct.unpack(self.ptr_fmt, raw)[0]

    def read_u32(self, va: int) -> int | None:
        raw = self.read_bytes(va, 4)
        if raw is None:
            return None
        return struct.unpack(self.u32_fmt, raw)[0]

    def read_i32(self, va: int) -> int | None:
        raw = self.read_bytes(va, 4)
        if raw is None:
            return None
        return struct.unpack(self.i32_fmt, raw)[0]

    def read_cstring(self, va: int, max_len: int = 4096) -> str | None:
        if va == 0:
            return None
        for start, end, data in self._segments:
            if start <= va < end:
                off = va - start
                nul = data.find(b"\x00", off, min(end - start, off + max_len))
                if nul == -1:
                    return data[off : off + max_len].decode("utf-8", errors="replace")
                return data[off:nul].decode("utf-8", errors="replace")
        return None

    def resolve_ptr_symbol(self, ptr_slot_va: int) -> tuple[int, str | None]:
        """Resolve a pointer stored at ``ptr_slot_va`` via reloc or direct VA."""
        if ptr_slot_va in self.relocs_by_va:
            return 0, self.relocs_by_va[ptr_slot_va]
        target = self.read_ptr(ptr_slot_va)
        if target is None or target == 0:
            return 0, None
        clean = target & ~1 if self.is_arm else target
        names = self.syms_by_va.get(clean) or self.syms_by_va.get(target)
        if names:
            # Prefer non-local / mangled names when multiple aliases share a VA
            for n in names:
                if n.startswith("_Z"):
                    return clean, n
            return clean, names[0]
        return clean, None


def demangle_batch(names: list[str]) -> dict[str, str]:
    """Batch-demangle C++ symbol names using ``c++filt``."""
    if not names:
        return {}
    tool = shutil.which("arm-none-eabi-c++filt") or shutil.which("c++filt")
    if not tool:
        return {n: n for n in names}
    unique = list(dict.fromkeys(names))
    # Strip GCC clone suffixes (.isra.N, .part.N, .constprop.N) for c++filt?
    # c++filt handles them directly in modern binutils, so pass raw names.
    res = subprocess.run(
        [tool],
        input="\n".join(unique) + "\n",
        capture_output=True,
        text=True,
        check=False,
    )
    if res.returncode != 0:
        return {n: n for n in unique}
    lines = res.stdout.splitlines()
    if len(lines) != len(unique):
        return {n: n for n in unique}
    return dict(zip(unique, lines))


MATCHED_STATUSES = ("EXACT", "RELOC")
# Near misses: source exists and was measured, but bytes do not yet match.
# Promoting any of these is a rebrew-test promotion, never a toml edit here.
NEAR_MISS_STATUSES = ("NEAR_MATCHING", "SIZE_MISMATCH", "STUB")


def load_rebrew_statuses(toml_path: Path | None, thumb: bool = True) -> dict[int, tuple[str, str]]:
    """Return ``{va: (status, kind)}`` from a ``rebrew-functions.toml`` file.

    With ``thumb``, VA keys are Thumb-cleared (``& ~1``) to match
    ``load_rebrew_rows`` and ARM symbol lookup in ``extract_tus``. Pass False
    for other architectures, where functions may start at odd addresses.
    With the wrong setting an odd key silently misses its function and
    downgrades a matched/near-miss row to UNMATCHED. Top-level ``status`` stays authoritative: a STUB row whose
    nested verification measured EXACT is still a near miss until
    ``rebrew test`` (without ``--no-promote``) promotes it.
    """
    if toml_path is None or not toml_path.is_file():
        return {}
    data = tomllib.loads(toml_path.read_text(encoding="utf-8"))
    out: dict[int, tuple[str, str]] = {}
    for key, val in data.items():
        if not isinstance(val, dict) or "." not in key or ".verification" in key:
            continue
        try:
            va = int(key.split(".", 1)[1], 16)
        except ValueError:
            continue
        if thumb:
            va &= ~1
        st = str(val.get("status", "UNKNOWN"))
        out[va] = (st, _row_kind(val))
    return out


# ---------------------------------------------------------------------------
# 1. STT_FILE Translation Unit (TU) Grouping
# ---------------------------------------------------------------------------


@dataclass
class TUFunction:
    va: int
    size: int
    symbol: str
    demangled: str = ""
    bind: str = ""
    status: str = "UNMATCHED"


@dataclass
class TranslationUnit:
    file: str
    functions: list[TUFunction] = field(default_factory=list)

    @property
    def total_bytes(self) -> int:
        return sum(f.size for f in self.functions)

    @property
    def matched_count(self) -> int:
        return sum(1 for f in self.functions if f.status in MATCHED_STATUSES)

    @property
    def matched_bytes(self) -> int:
        return sum(f.size for f in self.functions if f.status in MATCHED_STATUSES)

    @property
    def near_miss_count(self) -> int:
        return sum(1 for f in self.functions if f.status in NEAR_MISS_STATUSES)

    @property
    def near_miss_bytes(self) -> int:
        return sum(f.size for f in self.functions if f.status in NEAR_MISS_STATUSES)


def _build_dwarf_func_tu_map(img: ELFImage) -> dict[int, str]:
    """Map DWARF subprogram low_pc -> compile-unit basename when .debug_info exists."""
    if not img.elf.has_dwarf_info():
        return {}
    result: dict[int, str] = {}
    try:
        di = img.elf.get_dwarf_info()
        for cu in di.iter_CUs():
            top = cu.get_top_DIE()
            name_attr = top.attributes.get("DW_AT_name")
            if not name_attr:
                continue
            cu_name = (
                name_attr.value.decode("utf-8", errors="replace")
                if isinstance(name_attr.value, bytes)
                else str(name_attr.value)
            )
            for die in cu.iter_DIEs():
                if die.tag != "DW_TAG_subprogram":
                    continue
                low_attr = die.attributes.get("DW_AT_low_pc")
                if low_attr is None:
                    continue
                va = int(low_attr.value)
                if img.is_arm:
                    va &= ~1
                if va:
                    result.setdefault(va, cu_name)
    except Exception:
        return {}
    return result


def extract_tus(
    img: ELFImage,
    rebrew_statuses: dict[int, tuple[str, str]] | None = None,
    file_filter: str | None = None,
    demangle: bool = True,
) -> list[TranslationUnit]:
    """Group non-zero ``STT_FUNC`` symbols by owning translation unit.

    In GNU ``ld`` ELF ``.symtab``, ``STB_LOCAL`` symbols appear first grouped
    under their ``STT_FILE`` markers, followed by a blank ``STT_FILE ""`` and
    all ``STB_GLOBAL``/``STB_WEAK`` symbols.  On ARM/AArch64 binaries, each
    object's ``STT_FILE`` block also carries ``$t``/``$a``/``$x`` mapping
    symbols at the start of every ``.text`` contribution, allowing exact VA-span
    attribution of global/weak functions back to their originating ``.cpp``/``.c``
    file.  When DWARF ``.debug_info`` is present, subprogram ``low_pc`` entries
    provide exact attribution on any architecture.
    """
    symtab = img.elf.get_section_by_name(".symtab")
    if symtab is None:
        return []
    rebrew_statuses = rebrew_statuses or {}
    text_sec = img.elf.get_section_by_name(".text")
    text_lo = int(text_sec["sh_addr"]) if text_sec is not None else 0
    text_hi = text_lo + int(text_sec["sh_size"]) if text_sec is not None else 0

    # Pass 1: collect local functions, mapping-symbol .text anchors, and global/weak funcs.
    mapping_anchors: dict[int, str] = {}
    local_funcs: list[tuple[str, int, int, str, str]] = []
    global_funcs: list[tuple[int, int, str, str]] = []

    current_file = ""
    for sym in symtab.iter_symbols():
        st_type = sym["st_info"]["type"]
        if st_type == "STT_FILE":
            current_file = sym.name or ""
            continue
        va = int(sym["st_value"])
        sz = int(sym["st_size"])
        bind = sym["st_info"]["bind"]
        if img.is_arm:
            va &= ~1

        if current_file:
            sname = sym.name or ""
            if (
                text_lo <= va < text_hi
                and (
                    sname in ("$t", "$a", "$x")
                    or sname.startswith(("$t.", "$a.", "$x."))
                )
            ):
                mapping_anchors.setdefault(va, current_file)
            if st_type == "STT_FUNC" and va != 0 and sz != 0:
                if text_lo <= va < text_hi and mapping_anchors:
                    mapping_anchors.setdefault(va, current_file)
                local_funcs.append((current_file, va, sz, sname, bind))
        else:
            if st_type == "STT_FUNC" and va != 0 and sz != 0:
                global_funcs.append((va, sz, sym.name, bind))

    sorted_anchor_vas = sorted(mapping_anchors)
    dwarf_tu_map = _build_dwarf_func_tu_map(img)

    tus_map: dict[str, TranslationUnit] = {}
    seen_va: set[tuple[str, int]] = set()
    rx = re.compile(file_filter, re.IGNORECASE) if file_filter else None

    def _add_fn(tu_name: str, va: int, sz: int, sym_name: str, bind: str) -> None:
        if rx and not rx.search(tu_name):
            return
        if (tu_name, va) in seen_va:
            return
        seen_va.add((tu_name, va))
        st = rebrew_statuses.get(va, ("UNMATCHED", "FUNCTION"))[0]
        tu = tus_map.setdefault(tu_name, TranslationUnit(file=tu_name))
        tu.functions.append(
            TUFunction(va=va, size=sz, symbol=sym_name, bind=bind, status=st)
        )

    for tu_name, va, sz, sym_name, bind in local_funcs:
        _add_fn(tu_name, va, sz, sym_name, bind)

    for va, sz, sym_name, bind in global_funcs:
        tu_name = dwarf_tu_map.get(va)
        if tu_name is None and sorted_anchor_vas and text_lo <= va < text_hi:
            idx = bisect.bisect_right(sorted_anchor_vas, va) - 1
            if idx >= 0:
                tu_name = mapping_anchors[sorted_anchor_vas[idx]]
        if not tu_name:
            tu_name = "<global/weak>"
        _add_fn(tu_name, va, sz, sym_name, bind)

    tus = list(tus_map.values())
    if demangle:
        all_names = [fn.symbol for tu in tus for fn in tu.functions]
        dm = demangle_batch(all_names)
        for tu in tus:
            for fn in tu.functions:
                fn.demangled = dm.get(fn.symbol, fn.symbol)
            tu.functions.sort(key=lambda x: x.va)
    else:
        for tu in tus:
            tu.functions.sort(key=lambda x: x.va)
    return tus


# ---------------------------------------------------------------------------
# 1c. First-party candidate queue (`next`): unmatched FUNCTIONs by owner
# ---------------------------------------------------------------------------

# Third-party library owners (route to library-attribution, never first-party FUNCTIONs).
# Matched on _demangled_owner + free-function head; Q[A-Z] covers Qt, std:: stays library even with first-party type args.
_LIBRARY_OWNER_PREFIXES = (
    "std::", "__gnu_cxx::", "boost::", "Json::", "tinyxml2::",
    "AlibabaCloud::", "mqtt::", "MQTT", "httplib::", "Poco::", "Aws::",
    "Ui::", "Ui_", "typeinfo", "vtable for",
)
_LIBRARY_OWNER_EXACT = {
    "QObject", "QFreeList", "__cxxabiv1", "__gcov", "_GLOBAL__sub_I",
    "__libc_csu_init", "__libc_csu_fini",
    # _demangled_owner strips the return type and leaves bare "std"/"boost"
    # for free templates (void std::_Destroy<T>(...), T&& std::forward<T>(...)).
    "std", "boost", "__gnu_cxx", "Json", "mqtt", "httplib", "tinyxml2",
}
# Compiler-generated bodies with no hand-matchable source: static-init
# helpers, atexit callbacks (__tcf_N), allocation stubs, and mangled
# names c++filt could not demangle (still starting _Z...).
_COMPILER_GENERATED_PREFIXES = (
    "__static_initialization_and_destruction_", "__tcf_", "__do_global_",
    "operator delete", "operator new",
)
_CLONE_SUFFIX_RX = re.compile(r"\.(?:isra|part|constprop|clone)\.\d+$")
_LIBRARY_TU_BASENAMES = {
    "instances.cpp", "json_reader.cpp", "json_value.cpp", "json_writer.cpp",
    "jsoncpp.cpp", "tinyxml2.cpp", "async_client.cpp", "rtmp.c", "amf.c",
    "parseurl.c", "hashswf.c", "log.c",
}
# STT_FILE basenames that are unambiguously vendored C libraries even when
# their functions demangle to plain C names (no owner). First-party C TUs in
# firmwareExe are none on the Qt/C++ side; ``MainWindow`` etc. are all .cpp.
_LIBRARY_TU_SUFFIXES = (".cc",)


def _is_library_demangled(demangled: str, symbol: str = "") -> bool:
    """True when a demangled name is third-party library code.

    Covers Qt (``Q*`` owners and free ``operator`` templates), libstdc++
    (``std::``/``__gnu_cxx::`` owners, incl. return-type-prefixed
    ``void std::vector<...>``), boost, Json, mqtt/MQTT C API, AlibabaCloud
    OSS, rtmp, and qrencode free functions. Global-initializer stubs
    (``_GLOBAL__sub_I*``) are never hand-matchable FUNCTIONs.
    """
    dm = demangled or symbol
    if dm.startswith("_GLOBAL__sub_I"):
        return True
    if dm.startswith(_COMPILER_GENERATED_PREFIXES):
        return True
    # Undemangled mangled name (c++filt missing/failed): owner unknown,
    # never queue it as a confident first-party candidate.
    if symbol.startswith("_Z") and dm == symbol:
        return True
    owner = _demangled_owner(dm) or ""
    # Strip multi-word return types from owner; for owner-less free functions, use the head before depth-0 "(".
    eff_owner = owner
    while " " in eff_owner:
        # Owner has no depth-0 space for a plain class (template args are
        # at depth >0), so a depth-0 space separates return type(s);
        # multi-word returns need repeated stripping ("unsigned int
        # const& std::max" -> "std" after two rounds).
        depth = 0
        cut = -1
        for i, ch in enumerate(eff_owner):
            if ch == "<":
                depth += 1
            elif ch == ">":
                depth = max(0, depth - 1)
            elif ch == " " and depth == 0:
                cut = i
                break
        if cut == -1:
            break
        eff_owner = eff_owner[cut + 1 :]
    if eff_owner:
        cands = (eff_owner,)
    else:
        # Free function name is last word of head (never infer owner from argument types).
        depth = 0
        paren = len(dm)
        for i, ch in enumerate(dm):
            if ch == "<":
                depth += 1
            elif ch == ">":
                depth = max(0, depth - 1)
            elif ch == "(" and depth == 0:
                paren = i
                break
        head = dm[:paren]
        # Function name: last depth-0 word of the head (return type may
        # be "void*", "unsigned int const&", ...; template args may
        # contain spaces at depth >0, e.g. qMetaTypeConstructHelper<T>).
        depth = 0
        last_space = -1
        for i, ch in enumerate(head):
            if ch == "<":
                depth += 1
            elif ch == ">":
                depth = max(0, depth - 1)
            elif ch == " " and depth == 0:
                last_space = i
        fname = head[last_space + 1 :].strip() if last_space != -1 else head.strip()
        cands = (fname, head.strip())
    for cand in cands:
        if cand.startswith(_LIBRARY_OWNER_PREFIXES):
            return True
        if cand in _LIBRARY_OWNER_EXACT:
            return True
        # Qt class owner: Q + uppercase (keeps first-party QrencodeApp); check owner/head leaf only, never args.
        leaf = cand
        for sep in ("<", "::"):
            idx = leaf.find(sep)
            if idx != -1:
                leaf = leaf[:idx]
        leaf = leaf.strip()
        if len(leaf) >= 2 and leaf[0] == "Q" and leaf[1].isupper():
            return True
    # Owner-less Qt/libstdc++ free helpers whose names are unambiguous
    # library internals (matched LIBRARY rows in firmwareExe).
    head0 = cands[0] if cands else ""
    if head0.startswith(("qMetaType", "qStringComparisonHelper", "__gthread_", "__cxa_", "__aeabi_")):
        return True
    if head0.startswith("operator") and "QString" in dm:
        return True
    if "::" in (cands[-1] if cands else ""):
        qualified = cands[-1]
        for pref in _LIBRARY_OWNER_PREFIXES:
            if qualified.startswith(pref) or f" {pref}" in qualified:
                return True
    if dm.startswith(("RTMP_", "QRcode_", "qrencode_", "deflate", "inflate")):
        return True
    # paho MQTT C free functions (MQTTAsync_create, MQTTClient_publish...)
    if re.match(r"^MQTT[A-Z]", dm):
        return True
    return False


def _is_clone_symbol(symbol: str) -> bool:
    return bool(_CLONE_SUFFIX_RX.search(symbol or ""))


def _is_library_tu(tu_file: str) -> bool:
    name = Path(tu_file).name
    if name in _LIBRARY_TU_BASENAMES:
        return True
    if name.endswith(_LIBRARY_TU_SUFFIXES):
        return True
    # Vendored C libraries ship as .c TUs (paho, rtmpdump, zlib/minizip,
    # libqrencode). qrc_*.cpp / string_collection.cpp stay first-party
    # candidates (their unmatched bodies are _GLOBAL__sub_I / mqtt::,
    # filtered by owner instead).
    if name.endswith(".c"):
        return True
    return False


@dataclass
class Candidate:
    va: int
    size: int
    symbol: str
    demangled: str
    bind: str
    status: str
    tu_file: str
    owner: str = ""


def build_candidate_queue(
    tus: list[TranslationUnit],
    *,
    min_size: int = 16,
    max_size: int = 1500,
    statuses: tuple[str, ...] = ("UNMATCHED",),
) -> list[Candidate]:
    """Ranked first-party unmatched candidates, smallest-owner-cluster first.

    Excludes library TUs/owners, GCC clone suffixes (``.isra.N`` etc.;
    compiler-generated, never a hand-matchable body), and
    ``_GLOBAL__sub_I`` initializers. Ranking: owner-cluster candidate
    count descending (cohesive class clusters first, per the matching
    brief), then size ascending, then VA, so ``--limit 40`` yields one
    class's small methods rather than 40 unrelated singletons.
    """
    cands: list[Candidate] = []
    for tu in tus:
        if _is_library_tu(tu.file):
            continue
        for fn in tu.functions:
            if fn.status not in statuses:
                continue
            if not (min_size <= fn.size <= max_size):
                continue
            if _is_clone_symbol(fn.symbol):
                continue
            dm = fn.demangled or fn.symbol
            if _is_library_demangled(dm, fn.symbol):
                continue
            owner = _demangled_owner(dm) or ""
            cands.append(Candidate(
                va=fn.va, size=fn.size, symbol=fn.symbol, demangled=dm,
                bind=fn.bind, status=fn.status, tu_file=tu.file, owner=owner,
            ))
    cluster: dict[str, int] = defaultdict(int)
    for c in cands:
        cluster[c.owner or c.tu_file] += 1
    cands.sort(key=lambda c: (-cluster[c.owner or c.tu_file], c.size, c.va))
    return cands


def summarize_candidates(cands: list[Candidate]) -> dict[str, Any]:
    by_owner: dict[str, int] = defaultdict(int)
    by_tu: dict[str, int] = defaultdict(int)
    for c in cands:
        by_owner[c.owner or "<free>"] += 1
        by_tu[c.tu_file] += 1
    return {
        "candidates": len(cands),
        "candidate_bytes": sum(c.size for c in cands),
        "owners": dict(sorted(by_owner.items(), key=lambda kv: -kv[1])),
        "tus": dict(sorted(by_tu.items(), key=lambda kv: -kv[1])),
    }


def emit_tu_skeletons(tus: list[TranslationUnit], out_dir: Path, module: str) -> int:
    """Write per-TU ``.cpp`` skeleton files for unmatched functions.

    Near misses (STUB/SIZE_MISMATCH/NEAR_MATCHING) already have a measured
    body in a reversed source, so scaffolding a fresh ``// ADDRESS:`` anchor
    for them would create a duplicate-VA binding. They are reported in the
    skeleton header count only via ``unmatched`` exclusion below: emit only
    truly UNMATCHED (and UNKNOWN) functions.
    """
    out_dir.mkdir(parents=True, exist_ok=True)
    written = 0
    for tu in tus:
        unmatched = [
            f for f in tu.functions
            if f.status not in MATCHED_STATUSES and f.status not in NEAR_MISS_STATUSES
        ]
        if not unmatched:
            continue
        safe = re.sub(r"[^A-Za-z0-9._-]+", "_", Path(tu.file).name)
        if not safe.endswith((".c", ".cpp", ".cc")):
            safe += ".cpp"
        out_path = out_dir / safe
        lines = [
            f"/* Auto-scaffolded TU skeleton from STT_FILE '{tu.file}'",
            f" * Total: {len(tu.functions)} funcs ({tu.total_bytes:,} B), "
            f"unmatched: {len(unmatched)} funcs */",
            "",
        ]
        for fn in unmatched:
            lines.append(f"// ADDRESS: 0x{fn.va:08x}")
            lines.append(f"// SYMBOL: {fn.symbol}")
            lines.append(f"// DEMANGLED: {fn.demangled}  ({fn.size} B)")
            lines.append("")
        out_path.write_text("\n".join(lines), encoding="utf-8")
        written += 1
    return written


# ---------------------------------------------------------------------------
# 1b. Consolidation planner: fragmented reconstructed TUs -> original TUs
# ---------------------------------------------------------------------------

_ADDRESS_RX = re.compile(r"^\s*//\s*ADDRESS:\s*(?:\S+\s+)?(0x[0-9a-fA-F]+)")
_SYMBOL_RX = re.compile(r"^\s*//\s*SYMBOL:\s*(\S+)")
_BATCH_RX = re.compile(r"^(?:ff|lib)_batch\d+.*\.(?:c|cc|cpp|cxx)$")
_SOURCE_SUFFIXES = (".c", ".cc", ".cpp", ".cxx")


@dataclass
class SourceBinding:
    va: int
    source_file: str
    symbol: str = ""


def parse_source_bindings(src_dir: Path) -> dict[int, SourceBinding]:
    """Map VA -> ``// ADDRESS:`` binding by scanning reversed sources."""
    out: dict[int, SourceBinding] = {}
    if not src_dir.is_dir():
        return out
    for path in sorted(src_dir.iterdir()):
        if path.suffix not in _SOURCE_SUFFIXES or not path.is_file():
            continue
        pending: int | None = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = _ADDRESS_RX.match(line)
            if m:
                pending = int(m.group(1), 16) & ~1
                if pending in out:
                    cur = out[pending]
                    if path.name not in cur.source_file.split("|"):
                        cur.source_file = f"{cur.source_file}|{path.name}"
                else:
                    out[pending] = SourceBinding(va=pending, source_file=path.name)
                continue
            if pending is not None:
                ms = _SYMBOL_RX.match(line)
                if ms:
                    out[pending].symbol = ms.group(1)
                    continue
                if line.strip() and not line.strip().startswith("//"):
                    pending = None
    return out


def _row_kind(row: dict[str, Any]) -> str:
    """Attribution kind for a toml row, shared by statuses and consolidation.

    Explicit ``kind`` wins: a ``FUNCTION`` row carrying a stray ``note``
    must never be re-tagged ``LIBRARY`` (attribution integrity). Only
    kind-less rows fall back to the ``match-lib`` convention that a
    library ``note`` marks a ``LIBRARY`` match; anything else (including
    retired rows left with only ``binding_history``/``verification``)
    stays ``FUNCTION`` so a sourceless matched row surfaces as unbound
    instead of being silently buried as sourceless-library.
    """
    kind = str(row.get("kind") or "")
    if kind:
        return kind
    return "LIBRARY" if row.get("note") else "FUNCTION"


def _row_cflags(row: dict[str, Any]) -> str:
    """Effective cflags for a toml row.

    Promoted rows record cflags at top level; rows verified without a
    promotion often carry them only under ``verification.cflags`` (the
    measured flags). Both record the flags the bytes were matched with,
    so the nested value is the fallback, never an override.
    """
    top = str(row.get("cflags") or "")
    if top:
        return top
    ver = row.get("verification")
    if isinstance(ver, dict):
        return str(ver.get("cflags") or "")
    return ""


def load_rebrew_rows(toml_path: Path | None) -> dict[int, dict[str, Any]]:
    """Return ``{va: row}`` for every dict row in a rebrew-functions.toml."""
    if toml_path is None or not toml_path.is_file():
        return {}
    data = tomllib.loads(toml_path.read_text(encoding="utf-8"))
    out: dict[int, dict[str, Any]] = {}
    for key, val in data.items():
        if not isinstance(val, dict) or "." not in key:
            continue
        try:
            va = int(key.split(".", 1)[1], 16) & ~1
        except ValueError:
            continue
        out[va] = val
    return out


def normalize_cflags(cflags: str, default_cflags: str = "") -> str:
    """Canonical flag string for compatibility checks.

    Empty per-function cflags fall back to the project default. Include
    roots (``-I...``) are dropped: they select headers, not codegen, so a
    TU recorded with Qt subdir includes and one with bare Qt roots stay
    compatible. Everything else is kept verbatim, order-normalised.
    """
    raw = (cflags or "").strip() or (default_cflags or "").strip()
    toks = raw.split()
    kept: list[str] = []
    i = 0
    while i < len(toks):
        tok = toks[i]
        if tok in ("-I", "-isystem") and i + 1 < len(toks):
            i += 2
            continue
        if tok.startswith("-I"):
            i += 1
            continue
        kept.append(tok)
        i += 1
    return " ".join(kept)


def opt_level(cflags: str) -> str:
    m = re.search(r"-O(0|1|2|3|s|z|fast)\b", cflags or "")
    return f"-O{m.group(1)}" if m else "(default)"


def target_filename_for_tu(tu_file: str) -> str:
    """Reconstructed source file name for an original ``STT_FILE`` TU.

    ``moc_mainWindow.cpp`` -> ``moc_main_window.cpp`` (camelCase split so
    the existing snake_case reconstructed names stay stable); every other
    TU keeps its stock basename lower-cased (``mainWindow.cpp`` ->
    ``mainwindow.cpp``, ``Utils.cc`` -> ``utils.cc`` -- extension kept).
    """
    name = Path(tu_file).name
    if name.startswith("moc_"):
        stem = name[4:]
        suffix = Path(stem).suffix.lower() or ".cpp"
        stem = Path(stem).stem
        stem = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", stem)
        stem = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", stem)
        return "moc_" + stem.lower() + suffix
    return name.lower()


def is_moc_tu(tu_file: str) -> bool:
    return Path(tu_file).name.startswith("moc_")


def is_batch_source(source_file: str) -> bool:
    return bool(_BATCH_RX.match(Path(source_file).name))


@dataclass
class ConsolidationEntry:
    va: int
    size: int
    status: str
    symbol: str
    demangled: str
    source_file: str
    toml_file: str
    current_file: str
    cflags: str
    opt: str
    kind: str


@dataclass
class ConsolidationPlan:
    original_tu: str
    target_file: str
    is_moc: bool
    matched_count: int
    total_count: int
    matched_bytes: int
    va_min: int
    va_max: int
    contiguous: bool
    opt_levels: dict[str, int]
    cflags_variants: dict[str, int]
    sources: dict[str, int]
    movable: list[ConsolidationEntry]
    already_home: list[ConsolidationEntry]
    unbound: list[ConsolidationEntry]
    sourceless_library: list[ConsolidationEntry]
    conflicts: list[str]
    entries: list[ConsolidationEntry] = field(default_factory=list)
    # Bound functions in the same source file(s) this plan moves from,
    # attributed to other original TUs. Non-empty means a whole-file
    # ``--from`` rehome would retarget foreign rows too; per-VA only.
    foreign_in_source: list[ConsolidationEntry] = field(default_factory=list)


def _entry_for(fn: TUFunction, va_file: dict[int, SourceBinding],
               rows: dict[int, dict[str, Any]], default_cflags: str) -> ConsolidationEntry:
    va = fn.va & ~1
    row = rows.get(va, {})
    binding = va_file.get(va)
    src = binding.source_file if binding else ""
    toml_file = Path(str(row.get("file", ""))).name if row.get("file") else ""
    current = src.split("|")[0] if src else toml_file
    cf = normalize_cflags(_row_cflags(row), default_cflags)
    return ConsolidationEntry(
        va=va, size=fn.size, status=fn.status, symbol=fn.symbol,
        demangled=fn.demangled or fn.symbol, source_file=src,
        toml_file=toml_file, current_file=current,
        cflags=_row_cflags(row), opt=opt_level(cf),
        kind=_row_kind(row),
    )


def build_consolidation_plans(
    tus: list[TranslationUnit],
    va_file: dict[int, SourceBinding],
    rows: dict[int, dict[str, Any]],
    *,
    default_cflags: str = "",
    src_dir: Path | None = None,
    min_matched: int = 1,
) -> list[ConsolidationPlan]:
    """Group matched (EXACT/RELOC) functions by original TU into plans.

    A plan is *movable* only when every matched function shares one
    normalised cflags string (include roots ignored) and one opt level,
    has a source-file binding, and is not already defined at that VA in
    more than one source (duplicate VAs are reported, never silently
    merged). Moc TUs (``moc_*.cpp`` originals) always plan to their own
    moc target file, never into the class TU. Unmatched functions are
    counted but never planned: they have no verified body to move.
    Sourceless ``LIBRARY`` rows (upstream ``match-lib`` matches with no
    reconstructed source file) are counted separately: they are expected
    to have no binding and never block a plan; only unbound first-party
    rows conflict.
    """
    plans: list[ConsolidationPlan] = []
    for tu in tus:
        if tu.file in ("", "<global/weak>"):
            continue
        matched = [f for f in tu.functions if f.status in MATCHED_STATUSES]
        if len(matched) < min_matched:
            continue
        target = target_filename_for_tu(tu.file)
        entries = [_entry_for(f, va_file, rows, default_cflags) for f in matched]
        sources: dict[str, int] = defaultdict(int)
        opts: dict[str, int] = defaultdict(int)
        cf_vars: dict[str, int] = defaultdict(int)
        for e in entries:
            sources[e.current_file or "<none>"] += 1
            opts[e.opt] += 1
            cf_vars[normalize_cflags(e.cflags, default_cflags)] += 1
        vas = sorted(e.va for e in entries)
        by_va = sorted(entries, key=lambda e: e.va)
        contiguous = all(
            by_va[i].va == by_va[i - 1].va + by_va[i - 1].size
            for i in range(1, len(by_va))
        ) if len(by_va) > 1 else True
        movable: list[ConsolidationEntry] = []
        already: list[ConsolidationEntry] = []
        unbound: list[ConsolidationEntry] = []
        sourceless_library: list[ConsolidationEntry] = []
        conflicts: list[str] = []
        if len(opts) > 1:
            conflicts.append(
                f"mixed optimisation levels ({dict(opts)}): split by flag "
                "group before moving; never merge -O0 with -O2"
            )
        elif len(cf_vars) > 1:
            # Same opt level but differing -std/-ffunction-sections/inline
            # limits: codegen-compatible enough to plan, but the executor
            # must pick ONE canonical flag set per target file and verify
            # with `rebrew test`. Recorded, not a hard conflict.
            pass
        for e in entries:
            if "|" in e.source_file:
                conflicts.append(f"0x{e.va:08x}: duplicate VA anchor in {e.source_file}")
                continue
            if not e.current_file:
                (sourceless_library if e.kind == "LIBRARY" else unbound).append(e)
                continue
            if e.current_file == target:
                already.append(e)
            elif is_batch_source(e.current_file):
                movable.append(e)
            else:
                already.append(e)
        if unbound:
            conflicts.append(
                f"{len(unbound)} matched function(s) have no source binding "
                "(no // ADDRESS: anchor, no toml file=); bind before moving"
            )
        plans.append(ConsolidationPlan(
            original_tu=tu.file, target_file=target, is_moc=is_moc_tu(tu.file),
            matched_count=len(matched), total_count=len(tu.functions),
            matched_bytes=sum(e.size for e in entries),
            va_min=vas[0] if vas else 0, va_max=vas[-1] if vas else 0,
            contiguous=contiguous, opt_levels=dict(opts),
            cflags_variants=dict(cf_vars), sources=dict(sources),
            movable=movable, already_home=already, unbound=unbound,
            sourceless_library=sourceless_library,
            conflicts=conflicts, entries=entries,
        ))
    plans.sort(key=lambda p: (-len(p.movable), -p.matched_count, p.original_tu))
    # Batch files often mix multiple TUs; record foreign rows so rehome_commands falls back from --from to per-VA specs.
    all_entries = [e for p in plans for e in p.entries]
    for p in plans:
        srcs = {e.current_file for e in p.movable if e.current_file}
        if srcs:
            p.foreign_in_source = [
                e for e in all_entries
                if e.va not in {m.va for m in p.entries} and e.current_file in srcs
            ]
    return plans


def rehome_commands(plan: ConsolidationPlan, src_dir: Path | None) -> list[str]:
    """Exact ``rebrew source rehome`` invocations for one plan's movable set."""
    movable_from = sorted({e.current_file for e in plan.movable})
    if (src_dir is not None and len(movable_from) == 1 and plan.already_home == []
            and not plan.foreign_in_source):
        old = movable_from[0]
        leftover = sum(1 for e in plan.entries if e.current_file == old and e not in plan.movable)
        if leftover == 0:
            return [f"rebrew source rehome --from src/firmwareexe/{old} --to src/firmwareexe/{plan.target_file} --dry-run"]
    return [
        f"rebrew source rehome 0x{e.va:08x}=src/firmwareexe/{plan.target_file} --dry-run"
        for e in plan.movable
    ]


def verification_commands(plan: ConsolidationPlan) -> list[str]:
    return [
        f"rebrew test src/firmwareexe/{plan.target_file} --no-promote",
        "rebrew test --all --no-promote",
    ]


def summarize_plans(plans: list[ConsolidationPlan]) -> dict[str, Any]:
    emptied: set[str] = set()
    for p in plans:
        if p.conflicts:
            continue
        for e in p.movable:
            emptied.add(e.current_file)
    surviving: set[str] = set()
    for p in plans:
        kept = p.entries if p.conflicts else p.already_home + p.unbound
        for e in kept:
            if e.current_file:
                surviving.add(e.current_file)
    reduced = emptied - surviving
    return {
        "plans": len(plans),
        "movable_functions": sum(len(p.movable) for p in plans),
        "already_home_functions": sum(len(p.already_home) for p in plans),
        "unbound_functions": sum(len(p.unbound) for p in plans),
        "sourceless_library_functions": sum(len(p.sourceless_library) for p in plans),
        "conflicted_plans": sum(1 for p in plans if p.conflicts),
        "moc_plans": sum(1 for p in plans if p.is_moc),
        "estimated_tu_reduction_conflict_free": len(reduced),
        "files_emptied_conflict_free": sorted(reduced),
    }


def plan_to_dict(plan: ConsolidationPlan, src_dir: Path | None) -> dict[str, Any]:
    return {
        "original_tu": plan.original_tu,
        "target_file": plan.target_file,
        "is_moc": plan.is_moc,
        "matched_count": plan.matched_count,
        "total_count": plan.total_count,
        "matched_bytes": plan.matched_bytes,
        "va_range": [f"0x{plan.va_min:08x}", f"0x{plan.va_max:08x}"],
        "contiguous": plan.contiguous,
        "opt_levels": plan.opt_levels,
        "cflags_variants": plan.cflags_variants,
        "sources": plan.sources,
        "movable_count": len(plan.movable),
        "already_home_count": len(plan.already_home),
        "unbound_count": len(plan.unbound),
        "sourceless_library_count": len(plan.sourceless_library),
        "foreign_in_source_count": len(plan.foreign_in_source),
        "foreign_in_source_vas": [f"0x{e.va:08x}" for e in plan.foreign_in_source],
        "conflicts": plan.conflicts,
        "flag_warnings": (
            [f"{len(plan.cflags_variants)} normalised cflags variants at one opt level "
             f"{plan.opt_levels}: pick one canonical flag set for the target and verify"]
            if len(plan.cflags_variants) > 1 and len(plan.opt_levels) == 1 and not plan.conflicts else []),
        "rehome_commands": rehome_commands(plan, src_dir),
        "verification_commands": verification_commands(plan),
        "movable_vas": [f"0x{e.va:08x}" for e in plan.movable],
    }


def emit_consolidation_markdown(plans: list[ConsolidationPlan], src_dir: Path | None) -> str:
    s = summarize_plans(plans)
    lines = [
        "# firmwareExe TU consolidation plan (generated, read-only)",
        "",
        "Generated by `tools/cpp_elf_import.py consolidate`. No file was moved;",
        "apply with `rebrew source rehome` (never hand-edit the toml), then",
        "`rebrew test <target> --no-promote` and `rebrew test --all --no-promote`.",
        "",
        f"- Plans: {s['plans']} ({s['moc_plans']} moc, {s['conflicted_plans']} conflicted)",
        f"- Movable: {s['movable_functions']} funcs; already home: {s['already_home_functions']}; "
        f"unbound: {s['unbound_functions']} (sourceless LIBRARY: {s['sourceless_library_functions']})",
        f"- Estimated TU reduction (conflict-free plans only): {s['estimated_tu_reduction_conflict_free']}",
        "",
    ]
    for p in plans:
        if not p.movable and not p.conflicts:
            continue
        lines.append(f"## {p.original_tu} -> {p.target_file}")
        lines.append(
            f"- matched {p.matched_count}/{p.total_count} ({p.matched_bytes:,} B), "
            f"VA 0x{p.va_min:08x}..0x{p.va_max:08x}, contiguous={p.contiguous}, moc={p.is_moc}"
        )
        lines.append(f"- opt levels: {p.opt_levels}")
        lines.append(f"- sources: {p.sources}")
        if p.foreign_in_source:
            lines.append(f"- FOREIGN IN SOURCE: {len(p.foreign_in_source)} matched row(s) from other TUs share the move-from file(s); per-VA rehome only (whole-file --from would retarget them)")
        for c in p.conflicts:
            lines.append(f"- CONFLICT: {c}")
        if len(p.cflags_variants) > 1 and len(p.opt_levels) == 1 and not p.conflicts:
            lines.append(f"- FLAG NOTE: {len(p.cflags_variants)} normalised cflags variants at one opt level {p.opt_levels}: pick one canonical flag set for the target and verify")
        for cmd in rehome_commands(p, src_dir):
            lines.append(f"- `{cmd}`")
        for cmd in verification_commands(p):
            lines.append(f"- verify: `{cmd}`")
        lines.append("")
    return "\n".join(lines)


# ---------------------------------------------------------------------------
# 2. Itanium C++ ABI RTTI (_ZTI*), Vtables (_ZTV*), and Class Header Scaffolder
# ---------------------------------------------------------------------------


@dataclass
class BaseClassInfo:
    name: str
    offset: int
    is_virtual: bool = False
    is_public: bool = True


@dataclass
class VtableSlot:
    index: int
    slot_va: int
    target_va: int
    symbol: str
    demangled: str = ""


@dataclass
class CppClassInfo:
    name: str
    rtti_va: int = 0
    rtti_kind: str = ""
    bases: list[BaseClassInfo] = field(default_factory=list)
    vtable_va: int = 0
    vtable_size: int = 0
    vtable_slots: list[VtableSlot] = field(default_factory=list)
    methods: list[tuple[int, int, str, str]] = field(default_factory=list)


def _rtti_type_name(img: ELFImage, zti_va: int, zti_sym: str | None) -> str:
    """Resolve human-readable class name for an Itanium ``_ZTI*`` address."""
    if zti_sym and zti_sym.startswith("_ZTI"):
        dm = demangle_batch([zti_sym]).get(zti_sym, zti_sym)
        return dm.removeprefix("typeinfo for ").strip()
    # Fallback: read __type_name pointer at offset +ptr_size
    if zti_va != 0:
        zts_ptr = img.read_ptr(zti_va + img.ptr_size)
        if zts_ptr:
            zts = img.read_cstring(zts_ptr)
            if zts:
                dm = demangle_batch([f"_ZTS{zts}"]).get(f"_ZTS{zts}", zts)
                return dm.removeprefix("typeinfo name for ").strip()
    return zti_sym or f"0x{zti_va:08x}"


def _demangled_owner(dm: str) -> str | None:
    """Owning class of a demangled member name, at template-angle depth 0.

    Naive ``find('(')``/``rsplit('::')`` truncates inside template arguments
    such as ``std::_Sp_counted_base<(__gnu_cxx::_Lock_policy)2>::~...()``
    (owner became ``std``) and drops every method of template classes.
    The method's ``(`` and its preceding ``::`` must both sit at depth 0;
    a leading return type (template methods) is stripped at depth 0 too.
    Thunk demanglings (``non-virtual thunk to MainWindow::~MainWindow()``)
    delegate to the underlying member, skipping the ``thunk to `` prefix.
    """
    for prefix in ("non-virtual thunk to ", "virtual thunk to ", "thunk to "):
        if dm.startswith(prefix):
            return _demangled_owner(dm[len(prefix) :])
    depth = 0
    paren = len(dm)
    for i, ch in enumerate(dm):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == "(" and depth == 0:
            paren = i
            break
    head = dm[:paren]
    depth = 0
    last = -1
    i = 0
    while i < len(head):
        ch = head[i]
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == ":" and depth == 0 and head[i : i + 2] == "::":
            last = i
            i += 1
        i += 1
    if last == -1:
        return None
    owner = head[:last]
    depth = 0
    for i, ch in enumerate(owner):
        if ch == "<":
            depth += 1
        elif ch == ">":
            depth = max(0, depth - 1)
        elif ch == " " and depth == 0:
            owner = owner[i + 1 :]
            break
    return owner


def extract_classes(img: ELFImage, class_filter: str | None = None) -> list[CppClassInfo]:
    """Extract Itanium C++ ABI RTTI inheritance, vtables, and class methods."""
    rx = re.compile(class_filter, re.IGNORECASE) if class_filter else None

    # Collect all _ZTI* and _ZTV* symbols
    zti_syms = [(n, va, sz) for n, (va, sz, _) in img.syms_by_name.items() if n.startswith("_ZTI") and va != 0]
    ztv_syms = [(n, va, sz) for n, (va, sz, _) in img.syms_by_name.items() if n.startswith("_ZTV") and va != 0]

    # Batch-demangle all _ZTI and _ZTV names up front
    dm_map = demangle_batch([n for n, _, _ in zti_syms] + [n for n, _, _ in ztv_syms])

    classes: dict[str, CppClassInfo] = {}

    # 1. Parse _ZTI* (Itanium ABI __class_type_info / __si_class_type_info / __vmi_class_type_info)
    for sym, va, sz in zti_syms:
        cname = dm_map.get(sym, sym).removeprefix("typeinfo for ").strip()
        if rx and not rx.search(cname):
            continue
        info = classes.setdefault(cname, CppClassInfo(name=cname))
        info.rtti_va = va

        # Word 0: vtable pointer of the type_info subclass itself
        ti_vptr_va, ti_vptr_sym = img.resolve_ptr_symbol(va)
        if ti_vptr_sym is None and ti_vptr_va:
            # Often points 2 words into _ZTVN10__cxxabiv120__si_class_type_infoE
            _, prev_sym = img.resolve_ptr_symbol(va)
            for back in (2 * img.ptr_size, 0):
                names = img.syms_by_va.get(ti_vptr_va - back)
                if names:
                    ti_vptr_sym = names[0]
                    break
        ti_vptr_str = ti_vptr_sym or ""
        if "__si_class_type_info" in ti_vptr_str or sz == 3 * img.ptr_size:
            info.rtti_kind = "single_inheritance"
            base_va, base_sym = img.resolve_ptr_symbol(va + 2 * img.ptr_size)
            if base_va or base_sym:
                bname = _rtti_type_name(img, base_va, base_sym)
                info.bases.append(BaseClassInfo(name=bname, offset=0))
        elif "__vmi_class_type_info" in ti_vptr_str or sz > 3 * img.ptr_size:
            info.rtti_kind = "multiple_inheritance"
            base_count = img.read_u32(va + 2 * img.ptr_size + 4) or 0
            if 0 < base_count <= 32:
                cursor = va + 2 * img.ptr_size + 8
                for _ in range(base_count):
                    b_va, b_sym = img.resolve_ptr_symbol(cursor)
                    off_flags = img.read_i32(cursor + img.ptr_size) or 0
                    is_virt = bool(off_flags & 0x1)
                    is_pub = bool(off_flags & 0x2)
                    offset = off_flags >> 8
                    bname = _rtti_type_name(img, b_va, b_sym)
                    info.bases.append(
                        BaseClassInfo(name=bname, offset=offset, is_virtual=is_virt, is_public=is_pub)
                    )
                    cursor += 2 * img.ptr_size
        else:
            info.rtti_kind = "leaf_or_root"

    # 2. Parse _ZTV* (Itanium ABI vtable: [0]=offset_to_top, [1]=rtti_ptr, [2..]=virtual slots)
    slot_syms_to_demangle: list[str] = []
    for sym, va, sz in ztv_syms:
        cname = dm_map.get(sym, sym).removeprefix("vtable for ").strip()
        if rx and not rx.search(cname):
            continue
        info = classes.setdefault(cname, CppClassInfo(name=cname))
        info.vtable_va = va
        info.vtable_size = sz
        n_words = sz // img.ptr_size
        # Locate primary (offset_to_top, RTTI) header via first _ZTI* word
        # (virtual bases prepend vcall offsets, e.g. mqtt::async_client @39,40,
        # boost clone_impl @1,2); unreadable .bss COPY vtables keep 0 slots.
        first = 2 * img.ptr_size
        for hdr_idx in range(1, n_words):
            hdr_va = va + hdr_idx * img.ptr_size
            if img.read_bytes(hdr_va, img.ptr_size) is None and hdr_va not in img.relocs_by_va:
                break
            _, hdr_sym = img.resolve_ptr_symbol(hdr_va)
            if hdr_sym and hdr_sym.startswith("_ZTI"):
                first = (hdr_idx + 1) * img.ptr_size
                break
        # Primary vtable entries start at word index first//ptr_size
        for idx in range(first // img.ptr_size, n_words):
            slot_va = va + idx * img.ptr_size
            # Unreadable word (.bss COPY-relocated vtable, e.g. imported
            # libstdc++ _ZTVSo): contents are filled by the dynamic linker,
            # so no primary slots can be recovered from the file. Stop here
            # instead of conflating it with a mapped zero word below.
            if img.read_bytes(slot_va, img.ptr_size) is None and slot_va not in img.relocs_by_va:
                break
            t_va, t_sym = img.resolve_ptr_symbol(slot_va)
            # Stop if we hit a secondary vtable header (rtti pointer or negative offset_to_top)
            if t_sym and t_sym.startswith("_ZTI"):
                break
            raw_word = img.read_i32(slot_va)
            if raw_word is not None and raw_word < 0 and t_sym is None:
                break
            if t_va == 0 and t_sym is None:
                # Emit mapped null slot (e.g. abstract D1/D2 in .data.rel.ro) to preserve ABI slot indexes.
                info.vtable_slots.append(
                    VtableSlot(index=idx - first // img.ptr_size, slot_va=slot_va, target_va=0, symbol="")
                )
                continue
            label = t_sym or f"sub_{t_va:08x}"
            slot_syms_to_demangle.append(label)
            info.vtable_slots.append(
                VtableSlot(index=idx - first // img.ptr_size, slot_va=slot_va, target_va=t_va, symbol=label)
            )

    slot_dm = demangle_batch(slot_syms_to_demangle)
    for info in classes.values():
        for sl in info.vtable_slots:
            sl.demangled = slot_dm.get(sl.symbol, sl.symbol)

    # 3. Attach member functions from .symtab for matched classes
    symtab = img.elf.get_section_by_name(".symtab")
    if symtab is not None and classes:
        cand_funcs: list[tuple[int, int, str]] = []
        for s in symtab.iter_symbols():
            if s["st_info"]["type"] == "STT_FUNC" and s["st_size"] > 0 and s.name.startswith("_Z"):
                va = int(s["st_value"]) & (~1 if img.is_arm else ~0)
                cand_funcs.append((va, int(s["st_size"]), s.name))
        func_dm = demangle_batch([n for _, _, n in cand_funcs])
        for va, sz, sym in cand_funcs:
            dm = func_dm.get(sym, sym)
            owner = _demangled_owner(dm)
            if owner is not None and owner in classes:
                classes[owner].methods.append((va, sz, sym, dm))
        for info in classes.values():
            info.methods.sort(key=lambda x: x[0])

    return sorted(classes.values(), key=lambda c: c.name)


# Qt 4.8.6 module map for RTTI bases; unknown Q* defaults to QtGui (widget classes).
_QT_MODULE: dict[str, str] = {
    **{n: "QtCore" for n in (
        "QObject", "QCoreApplication", "QTimer", "QProcess", "QThread",
        "QSettings", "QDir", "QFile", "QFileInfo", "QIODevice", "QBuffer",
        "QByteArray", "QString", "QStringList", "QList", "QMutex",
        "QMutexLocker", "QSemaphore", "QWaitCondition", "QEventLoop",
        "QAbstractItemModel", "QDate", "QDateTime", "QTime", "QUrl",
        "QPluginLoader", "QLibrary", "QSocketNotifier", "QTranslator",
        "QSignalMapper", "QFileSystemWatcher", "QRegExp", "QVariant",
        "QObjectList",
        # Verified in build/upstream-libs/qt-4.8.6/include/QtCore (no QtGui headers for these).
        "QPair", "QReadWriteLock", "QMap", "QVector", "QHash", "QSet",
        "QQueue", "QStack", "QLinkedList", "QMetaObject", "QMetaType",
        "QPointer", "QSharedPointer", "QWeakPointer", "QByteArrayMatcher",
        "QCryptographicHash", "QDirIterator", "QFileInfoList", "QLocale",
        "QMimeData", "QSystemSemaphore", "QSharedMemory", "QTemporaryFile",
        "QTextBoundaryFinder", "QTextCodec", "QThreadPool", "QUuid",
        "QAbstractListModel", "QAbstractTableModel", "QAbstractState",
        "QStateMachine",
    )},
    **{n: "QtNetwork" for n in (
        "QTcpSocket", "QTcpServer", "QUdpSocket", "QAbstractSocket",
        "QHostAddress", "QHostInfo", "QNetworkAccessManager",
        "QNetworkRequest", "QNetworkReply", "QFtp", "QHttp", "QHttpHeader",
        "QSslSocket", "QSslCertificate", "QSslKey", "QAuthenticator",
        "QNetworkCookie", "QNetworkCookieJar", "QLocalSocket", "QLocalServer",
    )},
    **{n: "QtSql" for n in (
        "QSqlDatabase", "QSqlQuery", "QSqlError", "QSqlDriver", "QSqlResult",
    )},
    **{n: "QtXml" for n in (
        "QDomDocument", "QDomNode", "QDomElement", "QXmlReader", "QXmlStreamWriter",
    )},
    **{n: "QtGui" for n in (
        # QApplication verified at QtGui/QApplication (no QtCore/QApplication).
        "QApplication", "QAction", "QClipboard", "QColor", "QCursor",
        "QDesktopWidget", "QFont", "QFontMetrics", "QIcon", "QPainter",
        "QPalette", "QPolygon", "QStyle", "QTextCursor", "QTextDocument",
        "QValidator",
        "QWidget", "QDialog", "QMainWindow", "QFrame", "QLabel",
        "QPushButton", "QToolButton", "QRadioButton", "QCheckBox",
        "QLineEdit", "QTextEdit", "QPlainTextEdit", "QTableWidget",
        "QTableWidgetItem", "QListWidget", "QComboBox", "QGroupBox",
        "QStackedWidget", "QProgressBar", "QMovie", "QImage", "QPixmap",
        "QGridLayout", "QHBoxLayout", "QVBoxLayout", "QLayout", "QMenu",
        "QMenuBar", "QStatusBar", "QToolBar", "QScrollArea", "QSlider",
        "QSpinBox", "QDateEdit", "QTimeEdit", "QDateTimeEdit", "QTabWidget",
        "QTreeWidget", "QTreeWidgetItem", "QWizard", "QFileDialog",
        "QMessageBox", "QErrorMessage", "QInputDialog", "QColorDialog",
        "QFontDialog", "QProgressDialog", "QPrintDialog", "QSystemTrayIcon",
        "QUndoStack", "QAbstractButton", "QAbstractSlider", "QAbstractScrollArea",
        "QAbstractItemView", "QGraphicsView", "QGraphicsWidget",
    )},
}


def qt_module_for(class_name: str) -> str:
    return _QT_MODULE.get(class_name, "QtGui")


def _offset_hex(offset: int) -> str:
    """Signed hex offset for RTTI base annotations.

    Virtual bases sit at negative offsets (``off_flags >> 8`` in
    ``__vmi_class_type_info`` is signed: mqtt::async_client's
    iasync_client base is at -0xa4). ``f"+0x{offset:x}"`` renders
    that as ``+0x-a4``, which reads as a malformed address; spell
    the sign once: ``+0x8`` / ``-0xa4`` / ``+0x0``.
    """
    return f"-0x{-offset:x}" if offset < 0 else f"+0x{offset:x}"


def emit_class_headers(
    classes: list[CppClassInfo],
    out_dir: Path,
    qt_metas: dict[str, Any] | None = None,
) -> int:
    """Scaffold C++ ``.h`` class headers with inheritance, Qt4 meta, vtables, and methods."""
    out_dir.mkdir(parents=True, exist_ok=True)
    qt_metas = qt_metas or {}
    written = 0
    for cls in classes:
        # Skip lambda closures (e.g. Foo::bar()::{lambda(...)#1}); RTTI/vtable evidence remains in JSON.
        if "{" in cls.name or "(" in cls.name or "#" in cls.name:
            continue
        # Emit namespace-wrapped class-heads for qualified names; skip template instantiations.
        if "<" in cls.name or ">" in cls.name:
            continue
        namespaces, _, leaf = cls.name.rpartition("::")
        if not leaf.isidentifier():
            continue
        safe = re.sub(r"[^A-Za-z0-9_]+", "_", cls.name).strip("_")
        if not safe:
            continue
        # Long template/lambda names exceed NAME_MAX (255) once ``.h`` is
        # appended, crashing the whole emit. Truncate with a hash suffix of
        # the full name so distinct long classes never collide.
        if len(safe) > 200:
            safe = safe[:191] + "_" + hashlib.sha256(cls.name.encode()).hexdigest()[:8]
        guard = f"REBREW_SCAFFOLD_{safe.upper()}_H"
        base_clause = ""
        # Initialised unconditionally: a baseless (leaf_or_root /
        # vtable-only) class previously left base_comments unbound and
        # crashed the whole emit with UnboundLocalError.
        base_comments: list[str] = []
        if cls.bases:
            parts = []
            for b in cls.bases:
                # Comment out template/lambda bases (kept in JSON); strip @@VERSION suffixes;
                # emit plain qualified bases verbatim (forward-declaring enclosing namespaces)
                # and sibling bases as relative leaf names to preserve verified offsets.
                b_clean = b.name.split("@", 1)[0].lstrip(":")
                b_ns, _, b_leaf = b_clean.rpartition("::")
                b_same_ns = bool(b_ns) and b_ns == namespaces
                b_spell = b_leaf if b_same_ns else b_clean
                if "<" in b_clean or "(" in b_clean or "{" in b_clean or "#" in b_clean or not b_leaf.isidentifier() or (b_ns and not all(p.isidentifier() for p in b_ns.split("::"))):
                    base_comments.append(f"// base {b.name} at {_offset_hex(b.offset)} ({'virtual ' if b.is_virtual else ''}{'public' if b.is_public else 'private'})")
                    continue
                vis = "public" if b.is_public else "private"
                virt = "virtual " if b.is_virtual else ""
                parts.append(f"{virt}{vis} {b_spell} /* {_offset_hex(b.offset)} */")
            base_clause = (" : " + ", ".join(parts)) if parts else ""
        # Forward-declare nested-namespace base leaves (global/Qt/std bases come from headers).
        fwd_decls: list[str] = []
        if cls.bases:
            for b in cls.bases:
                b_clean = b.name.split("@", 1)[0].lstrip(":")
                b_ns, _, b_leaf = b_clean.rpartition("::")
                if not b_ns or b_ns == namespaces or not b_leaf.isidentifier():
                    continue
                if "<" in b_clean or "(" in b_clean or "{" in b_clean or "#" in b_clean:
                    continue
                if not all(p.isidentifier() for p in b_ns.split("::")):
                    continue
                if b_ns.split("::")[0] in ("std",) or b_leaf.startswith("Q"):
                    continue
                # Sibling-nested (MqttManager::MqttCallback): parent
                # chain is the class's own enclosing namespace parts
                # only when b_ns extends it; otherwise absolute.
                decl = f"class {b_leaf};"
                # Wrap in nested namespaces for absolute spelling.
                inner = decl
                for p in reversed(b_ns.split("::")):
                    inner = f"namespace {p} {{ {inner} }}"
                if inner not in fwd_decls:
                    fwd_decls.append(inner)

        # Indent body one level per enclosing namespace so closing
        # braces line up; unqualified names get no preamble (byte-
        # identical to the pre-fix scaffold for global classes).
        ns_parts = namespaces.split("::") if namespaces else []
        indent = "    " * len(ns_parts)
        # Include real Qt 4.8.6 module headers (QtCore/QtNetwork/QtGui) for Qt bases / Q_OBJECT.
        qt_includes: list[str] = []
        qm_pre = qt_metas.get(cls.name)
        # Strip ``@@VERSION`` / leading ``::`` so a Qt or std base still
        # selects its real Qt 4.8.6 module header after cleaning above.
        base_names = [
            b.name.split("@", 1)[0].lstrip(":")
            for b in cls.bases
            if "<" not in b.name and "(" not in b.name and "{" not in b.name and "#" not in b.name and "::" not in b.name.split("@", 1)[0]
        ]
        if qm_pre is not None or any(n == "QObject" or n.startswith("Q") for n in base_names):
            qt_includes.append("#include <QtCore/QObject>")
            qt_includes.append("#include <QtCore/QMetaObject>")
        for n in base_names:
            if n.startswith("Q") and n not in ("QObject",):
                qt_includes.append(f"#include <{qt_module_for(n)}/{n}>")
        lines = [
            f"#ifndef {guard}",
            f"#define {guard}",
            "",
        ]
        lines.extend(qt_includes)
        if qt_includes:
            lines.append("")
        lines.append(
            f"// Auto-scaffolded from ELF RTTI (_ZTI @ 0x{cls.rtti_va:08x}) & vtable (_ZTV @ 0x{cls.vtable_va:08x})"
        )
        # Declaration-only nested-namespace forward decls for qualified bases (includer supplies definitions).
        lines.extend(fwd_decls)
        if fwd_decls:
            lines.append("")
        lines.extend(f"{'    ' * i}namespace {ns} {{" for i, ns in enumerate(ns_parts))
        lines.append(f"{indent}class {leaf}{base_clause} {{")
        lines.extend(f"{indent}{c}" for c in base_comments)
        qm = qt_metas.get(cls.name)
        if qm is not None:
            lines.append(
                f"{indent}    // Q_OBJECT (Qt4 QMetaObject rev={qm.revision} @ 0x{qm.va:08x}, super={qm.super_class or '<root>'})"
            )
            if qm.properties:
                for prop in qm.properties:
                    lines.append(f"{indent}    // Q_PROPERTY({prop.type_name} {prop.name})  /* flags=0x{prop.flags:x} */")
            if qm.enums:
                for en in qm.enums:
                    vals = ", ".join(f"{k} = {v}" for k, v in en.values)
                    lines.append(f"{indent}    // enum {en.name} {{ {vals} }};")
        lines.append(f"{indent}public:")
        if qm is not None:
            lines.append(f"{indent}    static const QMetaObject staticMetaObject; // @0x{qm.va:08x} 16B")
            sigs = [m for m in qm.methods if m.kind == "signal"]
            slots = [m for m in qm.methods if m.kind == "slot"]
            if sigs:
                lines.append(f"{indent}    // --- Qt4 signals (staticMetaObject) ---")
                for s in sigs:
                    lines.append(f"{indent}    //   signal: {s.signature}")
                lines.append("")
            if slots:
                lines.append(f"{indent}    // --- Qt4 slots (staticMetaObject) ---")
                for s in slots:
                    lines.append(f"{indent}    //   slot:   {s.signature}")
                lines.append("")
        if cls.vtable_slots:
            lines.append(f"{indent}    // --- Virtual table slots ---")
            for sl in cls.vtable_slots:
                lines.append(f"{indent}    // slot[{sl.index:2d}] @ 0x{sl.target_va:08x}: {sl.demangled}")
            lines.append("")
        if cls.methods:
            lines.append(f"{indent}    // --- Discovered methods (.symtab) ---")
            for va, sz, sym, dm in cls.methods:
                lines.append(f"{indent}    // 0x{va:08x} ({sz} B) {sym}")
                lines.append(f"{indent}    //   {dm};")
        lines.append(f"{indent}}};")
        lines.extend(f"{'    ' * i}}} // namespace {ns}" for i, ns in enumerate(reversed(ns_parts), start=len(ns_parts) - 1))
        lines.extend(["", f"#endif // {guard}", ""])
        (out_dir / f"{safe}.h").write_text("\n".join(lines), encoding="utf-8")
        written += 1
    return written


# ---------------------------------------------------------------------------
# 3. Qt 4 QMetaObject (staticMetaObject) Parser
# ---------------------------------------------------------------------------


@dataclass
class QtMethodMeta:
    kind: str  # "signal", "slot", "method"
    signature: str
    parameters: str
    return_type: str
    tag: str
    flags: int


@dataclass
class QtPropertyMeta:
    name: str
    type_name: str
    flags: int


@dataclass
class QtEnumMeta:
    name: str
    flags: int
    values: list[tuple[str, int]] = field(default_factory=list)


@dataclass
class QtMetaObjectInfo:
    symbol: str
    va: int
    class_name: str
    super_class: str
    revision: int
    classinfo: list[tuple[str, str]] = field(default_factory=list)
    methods: list[QtMethodMeta] = field(default_factory=list)
    properties: list[QtPropertyMeta] = field(default_factory=list)
    enums: list[QtEnumMeta] = field(default_factory=list)


def _qt4_str(img: ELFImage, stringdata_va: int, offset: int) -> str:
    return img.read_cstring(stringdata_va + offset) or ""


def extract_qt4_metaobjects(img: ELFImage, class_filter: str | None = None) -> list[QtMetaObjectInfo]:
    """Parse all Qt 4 ``staticMetaObject`` structs from an ELF binary."""
    rx = re.compile(class_filter, re.IGNORECASE) if class_filter else None
    qmo_syms = [
        (n, va, sz)
        for n, (va, sz, _) in img.syms_by_name.items()
        if "16staticMetaObjectE" in n and va != 0
    ]

    results: list[QtMetaObjectInfo] = []
    for sym, va, _ in sorted(qmo_syms, key=lambda x: x[1]):
        # Qt 4 QMetaObject: { superdata, stringdata, data, extradata }
        super_va, super_sym = img.resolve_ptr_symbol(va)
        stringdata_va = img.read_ptr(va + img.ptr_size) or 0
        data_va = img.read_ptr(va + 2 * img.ptr_size) or 0
        if stringdata_va == 0 or data_va == 0:
            continue

        # Qt 4 meta-object data header (uint32 array, revision 1..6)
        hdr = [img.read_u32(data_va + 4 * i) for i in range(14)]
        if any(x is None for x in hdr[:10]):
            continue
        revision = hdr[0] or 0
        if revision < 1 or revision > 6:
            continue

        class_name = _qt4_str(img, stringdata_va, hdr[1] or 0)
        if rx and not rx.search(class_name):
            continue

        if super_sym:
            super_dm = demangle_batch([super_sym]).get(super_sym, super_sym)
            super_class = super_dm.removesuffix("::staticMetaObject").strip()
        elif super_va:
            super_class = f"0x{super_va:08x}"
        else:
            super_class = ""

        info = QtMetaObjectInfo(
            symbol=sym,
            va=va,
            class_name=class_name,
            super_class=super_class,
            revision=revision,
        )

        # ClassInfo: count @ hdr[2], data_idx @ hdr[3] (2 uints per entry)
        ci_cnt, ci_idx = hdr[2] or 0, hdr[3] or 0
        for i in range(min(ci_cnt, 64)):
            k_off = img.read_u32(data_va + 4 * (ci_idx + 2 * i)) or 0
            v_off = img.read_u32(data_va + 4 * (ci_idx + 2 * i + 1)) or 0
            info.classinfo.append((_qt4_str(img, stringdata_va, k_off), _qt4_str(img, stringdata_va, v_off)))

        # Methods (signals / slots / invokables): count @ hdr[4], data_idx @ hdr[5] (5 uints each)
        m_cnt, m_idx = hdr[4] or 0, hdr[5] or 0
        for i in range(min(m_cnt, 512)):
            base = data_va + 4 * (m_idx + 5 * i)
            sig_off = img.read_u32(base) or 0
            prm_off = img.read_u32(base + 4) or 0
            ret_off = img.read_u32(base + 8) or 0
            tag_off = img.read_u32(base + 12) or 0
            flags = img.read_u32(base + 16) or 0
            # Qt 4 MethodType bits (bits 2..3): 0x00=Method, 0x04=Signal, 0x08=Slot, 0x0c=Constructor
            mtype = flags & 0x0C
            kind = {0x04: "signal", 0x08: "slot", 0x0C: "constructor"}.get(mtype, "method")
            info.methods.append(
                QtMethodMeta(
                    kind=kind,
                    signature=_qt4_str(img, stringdata_va, sig_off),
                    parameters=_qt4_str(img, stringdata_va, prm_off),
                    return_type=_qt4_str(img, stringdata_va, ret_off),
                    tag=_qt4_str(img, stringdata_va, tag_off),
                    flags=flags,
                )
            )

        # Properties: count @ hdr[6], data_idx @ hdr[7] (3 uints each)
        p_cnt, p_idx = hdr[6] or 0, hdr[7] or 0
        for i in range(min(p_cnt, 256)):
            base = data_va + 4 * (p_idx + 3 * i)
            name_off = img.read_u32(base) or 0
            type_off = img.read_u32(base + 4) or 0
            flags = img.read_u32(base + 8) or 0
            info.properties.append(
                QtPropertyMeta(
                    name=_qt4_str(img, stringdata_va, name_off),
                    type_name=_qt4_str(img, stringdata_va, type_off),
                    flags=flags,
                )
            )

        # Enums: count @ hdr[8], data_idx @ hdr[9] (4 uints each)
        e_cnt, e_idx = hdr[8] or 0, hdr[9] or 0
        for i in range(min(e_cnt, 128)):
            base = data_va + 4 * (e_idx + 4 * i)
            name_off = img.read_u32(base) or 0
            flags = img.read_u32(base + 4) or 0
            val_cnt = img.read_u32(base + 8) or 0
            val_idx = img.read_u32(base + 12) or 0
            em = QtEnumMeta(name=_qt4_str(img, stringdata_va, name_off), flags=flags)
            for j in range(min(val_cnt, 256)):
                k_off = img.read_u32(data_va + 4 * (val_idx + 2 * j)) or 0
                val = img.read_i32(data_va + 4 * (val_idx + 2 * j + 1)) or 0
                em.values.append((_qt4_str(img, stringdata_va, k_off), val))
            info.enums.append(em)

        results.append(info)

    return sorted(results, key=lambda r: r.class_name)


# ---------------------------------------------------------------------------
# 4. DWARF .debug_info Extractor
# ---------------------------------------------------------------------------


@dataclass
class DwarfField:
    name: str
    offset: int
    type_name: str


@dataclass
class DwarfStruct:
    name: str
    byte_size: int
    fields: list[DwarfField] = field(default_factory=list)


@dataclass
class DwarfFunc:
    name: str
    low_pc: int
    high_pc: int
    cu_file: str


def _die_str(die: Any, attr: str) -> str:
    a = die.attributes.get(attr)
    if a is None:
        return ""
    val = a.value
    return val.decode("utf-8", errors="replace") if isinstance(val, bytes) else str(val)


def _die_ref_target(die: Any, attr: str, cu_dies: dict[int, Any]) -> Any | None:
    a = die.attributes.get(attr)
    if a is None:
        return None
    off = die.cu.cu_offset + a.value if a.form.startswith("DW_FORM_ref") and a.form != "DW_FORM_ref_addr" else a.value
    return cu_dies.get(off)


def _array_bound(array_die: Any, cu_dies: dict[int, Any]) -> str:
    """Declarator suffix for a DWARF array type, e.g. ``[16]``.

    ``DW_AT_upper_bound`` is inclusive (char[16] -> 15), ``DW_AT_count``
    is already a length. An unbounded/flexible array has neither form
    on the subrange in stock firmwareExe DWARF; keep ``[]`` only then
    (valid solely as a trailing member -- emitter sizes it from the
    struct byte_size/next offset). Multi-dimensional arrays keep every
    bound, outermost first, matching C declarator order.
    """
    bounds: list[str] = []
    for child in array_die.iter_children():
        if child.tag != "DW_TAG_subrange_type":
            continue
        cnt = child.attributes.get("DW_AT_count")
        if cnt is not None:
            cnt_die = _die_ref_target(child, "DW_AT_count", cu_dies) if cnt.form.startswith("DW_FORM_ref") else None
            const = _die_str(cnt_die, "DW_AT_const_value") if cnt_die is not None else ""
            bounds.append(f"[{const or int(cnt.value)}]")
            continue
        ub = child.attributes.get("DW_AT_upper_bound")
        if ub is not None:
            if isinstance(ub.value, int):
                bounds.append(f"[{ub.value + 1}]")
            else:
                ub_die = _die_ref_target(child, "DW_AT_upper_bound", cu_dies)
                const = _die_str(ub_die, "DW_AT_const_value") if ub_die is not None else ""
                bounds.append(f"[{int(const) + 1}]" if const.lstrip("-").isdigit() else "[]")
            continue
        bounds.append("[]")
    return "".join(bounds) or "[]"


def _resolve_dwarf_type(die: Any, cu_dies: dict[int, Any], depth: int = 0) -> str:
    if depth > 8 or "DW_AT_type" not in die.attributes:
        return "void"
    t_die = _die_ref_target(die, "DW_AT_type", cu_dies)
    if t_die is None:
        return "uint32_t"
    tag = t_die.tag
    name = _die_str(t_die, "DW_AT_name")
    if tag == "DW_TAG_pointer_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)} *"
    if tag == "DW_TAG_const_type":
        return f"const {_resolve_dwarf_type(t_die, cu_dies, depth + 1)}"
    if tag == "DW_TAG_array_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)}{_array_bound(t_die, cu_dies)}"
    if tag == "DW_TAG_reference_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)} &"
    if tag == "DW_TAG_rvalue_reference_type":
        return f"{_resolve_dwarf_type(t_die, cu_dies, depth + 1)} &&"
    if tag in ("DW_TAG_base_type", "DW_TAG_typedef"):
        return name or "int"
    if tag == "DW_TAG_structure_type":
        return f"struct {name}" if name else "struct <anon>"
    if tag == "DW_TAG_union_type":
        return f"union {name}" if name else "union <anon>"
    if tag == "DW_TAG_class_type":
        return name or "struct <anon>"
    if tag == "DW_TAG_enumeration_type":
        return f"enum {name}" if name else "enum <anon>"
    return name or "void"


def extract_dwarf(img: ELFImage) -> dict[str, Any]:
    """Extract CUs, struct layouts, and function ranges from DWARF ``.debug_info``."""
    if not img.elf.has_dwarf_info():
        return {"has_dwarf": False, "cus": [], "structs": [], "functions": []}

    dwarf = img.elf.get_dwarf_info()
    cus: list[str] = []
    structs: dict[str, DwarfStruct] = {}
    funcs: list[DwarfFunc] = []

    for cu in dwarf.iter_CUs():
        top = cu.get_top_DIE()
        cu_name = _die_str(top, "DW_AT_name") or "<unknown>"
        cus.append(cu_name)
        cu_dies = {d.offset: d for d in cu.iter_DIEs()}

        for die in cu.iter_DIEs():
            if die.tag in ("DW_TAG_structure_type", "DW_TAG_class_type", "DW_TAG_union_type"):
                sname = _die_str(die, "DW_AT_name")
                bsize = die.attributes.get("DW_AT_byte_size")
                if not sname or bsize is None or sname in structs:
                    continue
                ds = DwarfStruct(name=sname, byte_size=int(bsize.value))
                for child in die.iter_children():
                    if child.tag != "DW_TAG_member":
                        continue
                    # Artificial members (_vptr.*) are compiler-generated
                    # vtable pointers, not source fields; spelling them
                    # would poison a recovered layout with a fake name.
                    if "DW_AT_artificial" in child.attributes:
                        continue
                    fname = _die_str(child, "DW_AT_name") or f"_anon_{len(ds.fields)}"
                    loc = child.attributes.get("DW_AT_data_member_location")
                    off = int(loc.value) if (loc is not None and isinstance(loc.value, int)) else 0
                    tname = _resolve_dwarf_type(child, cu_dies)
                    ds.fields.append(DwarfField(name=fname, offset=off, type_name=tname))
                structs[sname] = ds
            elif die.tag == "DW_TAG_subprogram":
                fname = _die_str(die, "DW_AT_name")
                low = die.attributes.get("DW_AT_low_pc")
                high = die.attributes.get("DW_AT_high_pc")
                if not fname or low is None:
                    continue
                low_pc = int(low.value)
                high_pc = int(high.value) if high is not None else 0
                if high is not None and high.form != "DW_FORM_addr":
                    high_pc = low_pc + high_pc
                funcs.append(DwarfFunc(name=fname, low_pc=low_pc, high_pc=high_pc, cu_file=cu_name))

    return {
        "has_dwarf": True,
        "cus": cus,
        "structs": sorted(structs.values(), key=lambda s: s.name),
        "functions": sorted(funcs, key=lambda f: f.low_pc),
    }


_DWARF_IDENT_RX = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")


def _dwarf_fwd_name(type_name: str) -> str | None:
    """Bare tag a field type needs forward-declared, else None."""
    t = type_name.strip()
    if t.startswith("struct ") and _DWARF_IDENT_RX.match(t[7:].strip()):
        return t[7:].strip()
    if _DWARF_IDENT_RX.match(t):
        return t
    return None


def emit_dwarf_header(dwarf_data: dict[str, Any], out_path: Path) -> None:
    lines = [
        "/* Auto-extracted DWARF struct definitions */",
        "#ifndef REBREW_DWARF_TYPES_H",
        "#define REBREW_DWARF_TYPES_H",
        "#include <stdint.h>",
        "#include <stddef.h>",
        "",
    ]
    structs = list(dwarf_data["structs"])
    defined = {s.name for s in structs}
    # Forward-declare every non-defined tag/typedef spelling a field
    # references (e.g. QRcode*, QRecLevel) so the header compiles
    # standalone; a by-value field of an unknown tag stays an error
    # worth seeing rather than a silently invented layout.
    fwd: set[tuple[str, str]] = set()
    for st in structs:
        for fld in st.fields:
            base = re.sub(r"(\[\d*\]|\s*\*|\s*&|\s*&&)+$", "", fld.type_name).strip()
            base = re.sub(r"^(const\s+)+", "", base)
            if base.startswith("struct ") and _DWARF_IDENT_RX.match(base[7:].strip()):
                tag = base[7:].strip()
                if tag not in defined:
                    fwd.add(("struct", tag))
            elif _DWARF_IDENT_RX.match(base) and base not in defined and not base.startswith("__") and base not in {
                "void", "char", "short", "int", "long", "float", "double", "size_t",
                "int8_t", "int16_t", "int32_t", "int64_t", "uint8_t", "uint16_t",
                "uint32_t", "uint64_t", "signed", "unsigned", "bool", "_Bool",
            }:
                fwd.add(("typedef", base))
    for kind, tag in sorted(fwd):
        lines.append(f"struct {tag};" if kind == "struct" else f"typedef int {tag};")
    if fwd:
        lines.append("")
    # Emit defined structs dependency-first (by-value field tags
    # before their users, e.g. timespec before stat/stat64) so no
    # field names an incomplete type; pointer-only cycles keep
    # sorted order via the fallback below.
    by_tag = {s.name: s for s in structs}
    ordered: list[Any] = []
    seen_tags: set[str] = set()
    visiting: set[str] = set()

    def visit(st: Any) -> None:
        if st.name in seen_tags or st.name in visiting:
            return
        visiting.add(st.name)
        for fld in st.fields:
            base = re.sub(r"(\[\d*\]|\s*\*|\s*&|\s*&&)+$", "", fld.type_name).strip()
            base = re.sub(r"^(const\s+)+", "", base)
            dep = base[7:].strip() if base.startswith("struct ") else base
            if dep in by_tag and fld.type_name.rstrip().endswith(("*", "&")) is False and "[" not in fld.type_name:
                visit(by_tag[dep])
        visiting.discard(st.name)
        seen_tags.add(st.name)
        ordered.append(st)

    for st in structs:
        visit(st)
    structs = ordered
    for si, st in enumerate(structs):
        lines.append(f"/* sizeof(struct {st.name}) == {st.byte_size} (0x{st.byte_size:x}) */")
        lines.append(f"struct {st.name} {{")
        for fi, fld in enumerate(st.fields):
            type_name, fname = fld.type_name, fld.name
            if not _DWARF_IDENT_RX.match(fname):
                fname = re.sub(r"[^A-Za-z0-9_]", "_", fname)
            # Emit C declarator order (`elem name[N]`); infer boundless single-byte [] from next offset/struct size.
            arr_m = re.match(r"^(.*?)\s*((?:\[\d*\])+)$", type_name)
            if arr_m:
                elem, arr = arr_m.group(1).strip(), arr_m.group(2)
                if arr == "[]":
                    nxt = st.fields[fi + 1].offset if fi + 1 < len(st.fields) else st.byte_size
                    span = nxt - fld.offset
                    if elem in ("char", "unsigned char", "signed char", "uint8_t", "int8_t") and span > 0:
                        arr = f"[{span}]"
                lines.append(f"    /* +0x{fld.offset:02x} */ {elem} {fname}{arr};")
                continue
            if type_name == "union <anon>":
                nxt = st.fields[fi + 1].offset if fi + 1 < len(st.fields) else st.byte_size
                lines.append(f"    /* +0x{fld.offset:02x} */ unsigned char {fname}[{max(nxt - fld.offset, 0)}]; /* anon union storage */")
                continue
            lines.append(f"    /* +0x{fld.offset:02x} */ {type_name} {fname};")
        lines.append("};")
        lines.append("")
    lines.append("#endif /* REBREW_DWARF_TYPES_H */")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


# ---------------------------------------------------------------------------
# CLI Entrypoint
# ---------------------------------------------------------------------------


def main() -> int:
    ap = argparse.ArgumentParser(
        description="Import STT_FILE TUs, C++ RTTI/vtables, Qt4 QMetaObject, and DWARF types from ELF binaries."
    )
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_sum = sub.add_parser("summary", help="Print combined inventory of TUs, C++ classes, Qt4 meta, and DWARF")
    p_sum.add_argument("elf", type=Path)
    p_sum.add_argument("--rebrew-toml", type=Path, default=None)
    p_sum.add_argument("--json", action="store_true")

    p_tus = sub.add_parser("tus", help="Group .symtab functions by STT_FILE translation unit")
    p_tus.add_argument("elf", type=Path)
    p_tus.add_argument("--rebrew-toml", type=Path, default=None)
    p_tus.add_argument("--filter", default=None, help="Regex filter on STT_FILE path")
    p_tus.add_argument("--top", type=int, default=30, help="Show top N TUs by remaining bytes (0 = all)")
    p_tus.add_argument("--emit-skeletons", type=Path, default=None, help="Write per-TU .cpp skeletons to directory (emission always covers every filtered TU; --top bounds only JSON/table output)")
    p_tus.add_argument("--module", default="FIRMWAREEXE", help="Rebrew module tag for skeletons")
    p_tus.add_argument("--json", action="store_true")

    p_cls = sub.add_parser("classes", help="Extract Itanium C++ ABI RTTI (_ZTI*), vtables (_ZTV*), and methods")
    p_cls.add_argument("elf", type=Path)
    p_cls.add_argument("--class", dest="class_filter", default=None, help="Regex filter on class name")
    p_cls.add_argument("--emit-headers", type=Path, default=None, help="Scaffold C++ .h headers into directory")
    p_cls.add_argument("--top", type=int, default=25)
    p_cls.add_argument("--json", action="store_true")

    p_qt = sub.add_parser("qt-meta", help="Extract Qt 4 QMetaObject (signals, slots, properties, enums)")
    p_qt.add_argument("elf", type=Path)
    p_qt.add_argument("--class", dest="class_filter", default=None, help="Regex filter on QObject class name")
    p_qt.add_argument("--json", action="store_true")

    p_dw = sub.add_parser("dwarf", help="Extract DWARF .debug_info CUs, structs, and function ranges")
    p_dw.add_argument("elf", type=Path)
    p_dw.add_argument("--emit-header", type=Path, default=None, help="Write extracted DWARF structs to C header")
    p_dw.add_argument("--json", action="store_true")

    p_con = sub.add_parser("consolidate", help="Plan folding fragmented batch TUs into original class/TU-owned files (read-only)")
    p_con.add_argument("elf", type=Path)
    p_con.add_argument("--rebrew-toml", type=Path, default=None)
    p_con.add_argument("--src-dir", type=Path, default=None, help="Reversed source dir scanned for // ADDRESS: bindings (default: <toml-dir>/src/firmwareexe)")
    p_con.add_argument("--default-cflags", default="", help="Project default cflags used when a row records none")
    p_con.add_argument("--filter", default=None, help="Regex filter on original STT_FILE TU name")
    p_con.add_argument("--class-filter", dest="class_filter", default=None, help="Regex filter kept for symmetry with classes; matches original TU name too")
    p_con.add_argument("--min-matched", type=int, default=1)
    p_con.add_argument("--top", type=int, default=0, help="Show top N plans by movable count (0 = all)")
    p_con.add_argument("--emit-markdown", type=Path, default=None, help="Write human-readable plan markdown to path")
    p_con.add_argument("--json", action="store_true")

    p_next = sub.add_parser("next", help="Ranked unmatched first-party candidate queue (library/clone-filtered, owner-clustered)")
    p_next.add_argument("elf", type=Path)
    p_next.add_argument("--rebrew-toml", type=Path, default=None)
    p_next.add_argument("--filter", default=None, help="Regex filter on STT_FILE TU name")
    p_next.add_argument("--owner", default=None, help="Regex filter on demangled owner class (e.g. ^MainWindow$)")
    p_next.add_argument("--min-size", type=int, default=16)
    p_next.add_argument("--max-size", type=int, default=1500)
    p_next.add_argument("--status", action="append", dest="statuses", help="Status to include (repeatable; default UNMATCHED)")
    p_next.add_argument("--limit", type=int, default=40, help="Max candidates to print (0 = all)")
    p_next.add_argument("--json", action="store_true")

    args = ap.parse_args()
    if not args.elf.is_file():
        print(f"error: ELF file not found: {args.elf}", file=sys.stderr)
        return 2

    with ELFImage(args.elf) as img:
        if args.cmd == "summary":
            statuses = load_rebrew_statuses(args.rebrew_toml, thumb=img.is_arm)
            tus = extract_tus(img, statuses, demangle=False)
            classes = extract_classes(img)
            qt_metas = extract_qt4_metaobjects(img)
            dw = extract_dwarf(img)
            total_funcs = sum(len(t.functions) for t in tus)
            matched_funcs = sum(t.matched_count for t in tus)
            near_miss_funcs = sum(t.near_miss_count for t in tus)
            status_counts: dict[str, int] = defaultdict(int)
            for t in tus:
                for f in t.functions:
                    status_counts[f.status] += 1
            out = {
                "elf": str(args.elf),
                "tus": len(tus),
                "functions": total_funcs,
                "matched_functions": matched_funcs,
                "near_miss_functions": near_miss_funcs,
                "near_miss_bytes": sum(t.near_miss_bytes for t in tus),
                "status_counts": dict(sorted(status_counts.items())),
                "classes": len(classes),
                "vtables": sum(1 for c in classes if c.vtable_va),
                "rtti": sum(1 for c in classes if c.rtti_va),
                "qt4_metaobjects": len(qt_metas),
                "qt4_signals": sum(sum(1 for m in q.methods if m.kind == "signal") for q in qt_metas),
                "qt4_slots": sum(sum(1 for m in q.methods if m.kind == "slot") for q in qt_metas),
                "dwarf_cus": len(dw["cus"]),
                "dwarf_structs": len(dw["structs"]),
                "dwarf_functions": len(dw["functions"]),
            }
            if args.json:
                print(json.dumps(out, indent=2))
            else:
                print(f"=== C++ ELF Metadata Summary: {args.elf.name} ===")
                print(f"  STT_FILE TUs     : {out['tus']:,} ({out['functions']:,} funcs, {out['matched_functions']:,} matched, {out['near_miss_functions']:,} near-miss)")
                print(f"  C++ Classes      : {out['classes']:,} ({out['rtti']:,} RTTI _ZTI*, {out['vtables']:,} vtables _ZTV*)")
                print(f"  Qt4 QMetaObjects : {out['qt4_metaobjects']:,} ({out['qt4_signals']:,} signals, {out['qt4_slots']:,} slots)")
                print(f"  DWARF .debug_info: {out['dwarf_cus']:,} CUs, {out['dwarf_structs']:,} structs, {out['dwarf_functions']:,} funcs")
            return 0

        if args.cmd == "tus":
            statuses = load_rebrew_statuses(args.rebrew_toml, thumb=img.is_arm)
            tus = extract_tus(img, statuses, file_filter=args.filter, demangle=bool(args.emit_skeletons or args.json))
            tus.sort(key=lambda t: -(t.total_bytes - t.matched_bytes))
            if args.emit_skeletons:
                n = emit_tu_skeletons(tus, args.emit_skeletons, args.module)
                print(
                    f"Wrote {n} TU skeleton file(s) to {args.emit_skeletons}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(
                    json.dumps(
                        [
                            {
                                "file": t.file,
                                "total_funcs": len(t.functions),
                                "matched_funcs": t.matched_count,
                                "near_miss_funcs": t.near_miss_count,
                                "total_bytes": t.total_bytes,
                                "matched_bytes": t.matched_bytes,
                                "near_miss_bytes": t.near_miss_bytes,
                                "functions": [asdict(f) for f in t.functions],
                            }
                            for t in (tus[: args.top] if args.top > 0 else tus)
                        ],
                        indent=2,
                    )
                )
            else:
                show = tus[: args.top] if args.top > 0 else tus
                print(f"{'Matched':>11}  {'Rem Bytes':>10}  {'Tot Bytes':>10}  STT_FILE")
                print("-" * 78)
                for t in show:
                    rem = t.total_bytes - t.matched_bytes
                    print(f"{t.matched_count:5d}/{len(t.functions):<5d}  {rem:10,d}  {t.total_bytes:10,d}  {t.file}")
            return 0

        if args.cmd == "classes":
            classes = extract_classes(img, class_filter=args.class_filter)
            if args.emit_headers:
                qt_map = {m.class_name: m for m in extract_qt4_metaobjects(img, class_filter=args.class_filter)}
                n = emit_class_headers(classes, args.emit_headers, qt_metas=qt_map)
                print(
                    f"Wrote {n} C++ header scaffold(s) to {args.emit_headers}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(json.dumps([asdict(c) for c in classes], indent=2))
            else:
                show = classes[: args.top] if (not args.class_filter and args.top > 0) else classes
                for c in show:
                    bases = ", ".join(
                        f"{'virtual ' if b.is_virtual else ''}{b.name}({_offset_hex(b.offset)})" for b in c.bases
                    ) or "(none)"
                    print(f"class {c.name}  [bases: {bases}]  rtti=0x{c.rtti_va:08x} vtable=0x{c.vtable_va:08x} ({len(c.vtable_slots)} slots, {len(c.methods)} methods)")
                    if args.class_filter:
                        for sl in c.vtable_slots:
                            print(f"  vtable[{sl.index:2d}] @ 0x{sl.target_va:08x}: {sl.demangled}")
            return 0

        if args.cmd == "qt-meta":
            metas = extract_qt4_metaobjects(img, class_filter=args.class_filter)
            if args.json:
                print(json.dumps([asdict(m) for m in metas], indent=2))
            else:
                for m in metas:
                    sigs = [x for x in m.methods if x.kind == "signal"]
                    slots = [x for x in m.methods if x.kind == "slot"]
                    print(f"{m.class_name} : {m.super_class or '<root>'}  (rev={m.revision}, {len(sigs)} signals, {len(slots)} slots, {len(m.properties)} props, {len(m.enums)} enums)")
                    if args.class_filter:
                        for s in sigs:
                            print(f"  signal: {s.signature}")
                        for s in slots:
                            print(f"  slot  : {s.signature}")
                        for p in m.properties:
                            print(f"  prop  : {p.type_name} {p.name}")
                        for e in m.enums:
                            vals = ", ".join(f"{k}={v}" for k, v in e.values[:8])
                            print(f"  enum  : {e.name} {{ {vals} }}")
            return 0

        if args.cmd == "consolidate":
            statuses = load_rebrew_statuses(args.rebrew_toml, thumb=img.is_arm)
            rows = load_rebrew_rows(args.rebrew_toml)
            src_dir = args.src_dir
            if src_dir is None and args.rebrew_toml is not None:
                src_dir = args.rebrew_toml.resolve().parent / "src" / "firmwareexe"
            if src_dir is not None and not src_dir.is_dir():
                print(f"error: source dir not found: {src_dir}", file=sys.stderr)
                return 2
            filt = args.filter or args.class_filter
            tus = extract_tus(img, statuses, file_filter=filt, demangle=True)
            default_cf = args.default_cflags
            if not default_cf and args.rebrew_toml is not None:
                proj = args.rebrew_toml.resolve().parent / "rebrew-project.toml"
                if proj.is_file():
                    try:
                        txt = proj.read_text(encoding="utf-8")
                        m = re.search(r'^cflags\s*=\s*"([^"]*)"', txt, re.M)
                        if m:
                            default_cf = m.group(1)
                    except OSError:
                        pass
            va_file = parse_source_bindings(src_dir) if src_dir is not None else {}
            plans = build_consolidation_plans(tus, va_file, rows, default_cflags=default_cf, src_dir=src_dir, min_matched=args.min_matched)
            summary = summarize_plans(plans)
            # Volatile VA-sorted duplicate check across all plans.
            seen_va: dict[int, str] = {}
            dup_vas: list[str] = []
            for pl in plans:
                for e in pl.entries:
                    if e.va in seen_va and seen_va[e.va] != pl.original_tu:
                        dup_vas.append(f"0x{e.va:08x}")
                    seen_va[e.va] = pl.original_tu
            summary["duplicate_vas_across_tus"] = sorted(set(dup_vas))
            if args.emit_markdown:
                args.emit_markdown.parent.mkdir(parents=True, exist_ok=True)
                args.emit_markdown.write_text(emit_consolidation_markdown(plans, src_dir), encoding="utf-8")
                print(f"Wrote consolidation plan to {args.emit_markdown}", file=sys.stderr if args.json else sys.stdout)
            if args.json:
                show = plans[: args.top] if args.top > 0 else plans
                print(json.dumps({"summary": summary, "plans": [plan_to_dict(pl, src_dir) for pl in show]}, indent=2))
            else:
                print(f"=== TU consolidation: {args.elf.name} ===")
                print(f"  Plans            : {summary['plans']} ({summary['moc_plans']} moc, {summary['conflicted_plans']} conflicted)")
                print(f"  Movable funcs    : {summary['movable_functions']:,}")
                print(f"  Already home     : {summary['already_home_functions']:,}")
                print(f"  Unbound funcs    : {summary['unbound_functions']:,}")
                print(f"  Sourceless LIB   : {summary['sourceless_library_functions']:,}")
                print(f"  Duplicate VAs    : {len(summary['duplicate_vas_across_tus'])}")
                print(f"  Est. TU reduction: {summary['estimated_tu_reduction_conflict_free']} (conflict-free plans only)")
                show = plans[: args.top] if args.top > 0 else plans
                for pl in show:
                    if not pl.movable and not pl.conflicts:
                        continue
                    flag = "CONFLICT" if pl.conflicts else "OK"
                    print(f"[{flag}] {pl.original_tu} -> {pl.target_file}  matched={pl.matched_count}/{pl.total_count} movable={len(pl.movable)} va=0x{pl.va_min:08x}..0x{pl.va_max:08x} contiguous={pl.contiguous} opt={pl.opt_levels} sources={pl.sources}")
                    for c in pl.conflicts:
                        print(f"    CONFLICT: {c}")
                    if len(pl.cflags_variants) > 1 and len(pl.opt_levels) == 1 and not pl.conflicts:
                        print(f"    FLAG NOTE: {len(pl.cflags_variants)} cflags variants at {pl.opt_levels}; pick one canonical set and verify")
                    for cmd in rehome_commands(pl, src_dir):
                        print(f"    $ {cmd}")
                    for cmd in verification_commands(pl):
                        print(f"    verify: {cmd}")
            return 0

        if args.cmd == "dwarf":
            dw = extract_dwarf(img)
            if args.emit_header:
                emit_dwarf_header(dw, args.emit_header)
                print(
                    f"Wrote {len(dw['structs'])} DWARF struct(s) to {args.emit_header}",
                    file=sys.stderr if args.json else sys.stdout,
                )
            if args.json:
                print(
                    json.dumps(
                        {
                            "has_dwarf": dw["has_dwarf"],
                            "cus": dw["cus"],
                            "structs": [asdict(s) for s in dw["structs"]],
                            "functions": [asdict(f) for f in dw["functions"]],
                        },
                        indent=2,
                    )
                )
            else:
                print(f"DWARF: {len(dw['cus'])} CUs, {len(dw['structs'])} structs, {len(dw['functions'])} functions")
                for st in dw["structs"][:20]:
                    print(f"  struct {st.name} ({st.byte_size} B, {len(st.fields)} fields)")
            return 0

        if args.cmd == "next":
            statuses = load_rebrew_statuses(args.rebrew_toml, thumb=img.is_arm)
            tus = extract_tus(img, statuses, file_filter=args.filter, demangle=True)
            want = tuple(args.statuses) if args.statuses else ("UNMATCHED",)
            cands = build_candidate_queue(
                tus, min_size=args.min_size, max_size=args.max_size, statuses=want,
            )
            if args.owner:
                orx = re.compile(args.owner, re.IGNORECASE)
                cands = [c for c in cands if orx.search(c.owner or "")]
            summary = summarize_candidates(cands)
            show = cands[: args.limit] if args.limit > 0 else cands
            if args.json:
                print(json.dumps(
                    {"summary": summary, "candidates": [asdict(c) for c in show]},
                    indent=2,
                ))
            else:
                print(f"=== First-party candidates: {summary['candidates']:,} funcs ({summary['candidate_bytes']:,} B, {args.min_size}..{args.max_size} B, status={','.join(want)}) ===")
                for owner, n in list(summary["owners"].items())[:15]:
                    print(f"  owner {owner}: {n}")
                print(f"{'VA':>10}  {'Size':>6}  {'TU':<28}  {'Owner':<24}  Symbol")
                print("-" * 120)
                for c in show:
                    print(f"0x{c.va:08x}  {c.size:6d}  {c.tu_file:<28}  {c.owner:<24}  {c.demangled}")
                if len(show) < len(cands):
                    print(f"... ({len(cands) - len(show)} more; --limit 0 shows all)")
            return 0

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
