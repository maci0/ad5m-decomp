#!/usr/bin/env python3
"""Deterministic parallel IPA-budget & Qt-outline sweeper for firmwareExe TUs.

Auto-discovers every `// UNPROMOTED: FIRMWAREEXE 0x...` + `// UNPROMOTED_SYMBOL: ...`
pair in a `.cpp` file, sweeps GCC 4.9.4 `--param large-unit-insns=100 --param inline-unit-growth=G`
(and optional `-Iinclude/qt_outline_overrides` / `-DQT_NO_EXCEPTIONS` / extra flags) in parallel
using ccache, and automatically runs `rebrew test --dry-run` on every exact-size (delta == 0) hit!

Usage:
    python3 tools/ipa_sweep.py src/firmwareexe/tu_foo.cpp
    python3 tools/ipa_sweep.py src/firmwareexe/tu_foo.cpp --iug 0 65 --jobs 2
    python3 tools/ipa_sweep.py src/firmwareexe/tu_foo.cpp --extra "-pthread -DW90_SP_PAD=8"
"""
from __future__ import annotations

import argparse
import concurrent.futures
import os
import re
import shlex
import subprocess
import sys
import tempfile
from pathlib import Path

LAB_DIR = Path(__file__).resolve().parent.parent
REPO_ROOT = LAB_DIR.parent.parent
TOOLCHAIN = REPO_ROOT / "build/toolchains/gcc-linaro-4.9.4-2017.01-x86_64_arm-linux-gnueabi/bin"
GXX = TOOLCHAIN / "arm-linux-gnueabi-g++"
NM = TOOLCHAIN / "arm-linux-gnueabi-nm"
STOCK_ELF = REPO_ROOT / "original/firmwareexe-rebrew/firmwareExe"
REBREW = Path("/home/antigravity/maci0/rebrew/.venv/bin/rebrew")
CCACHE = Path("/usr/bin/ccache")

ARCH_FLAGS = [
    "-march=armv7-a", "-mtune=cortex-a9", "-mfloat-abi=soft",
    "-mfpu=vfpv3-d16", "-mthumb", "-mtls-dialect=gnu",
]
BASE_CFLAGS = [
    "-O2", "-std=gnu++11", "-ffunction-sections",
    "-Iinclude", "-I../../build/upstream-libs/qt-4.8.6/include",
]


def load_stock_sizes() -> dict[int, int]:
    out = subprocess.run([str(NM), "-S", str(STOCK_ELF)], text=True, capture_output=True, check=True).stdout
    sizes: dict[int, int] = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4 and p[2] in ("T", "t", "W", "w"):
            try:
                va = int(p[0], 16) & ~1
                sz = int(p[1], 16)
            except ValueError:
                continue
            if sz > 0:
                sizes[va] = sz
    return sizes


def parse_unpromoted(src: Path, stock_sizes: dict[int, int]) -> list[tuple[int, str, int]]:
    lines = src.read_text(encoding="utf-8", errors="replace").splitlines()
    targets: list[tuple[int, str, int]] = []
    i = 0
    while i < len(lines):
        m = re.match(r"^\s*//\s*(?:UNPROMOTED|ADDRESS):\s*FIRMWAREEXE\s+(0x[0-9a-fA-F]+)", lines[i])
        if m and i + 1 < len(lines):
            ms = re.match(r"^\s*//\s*(?:UNPROMOTED_SYMBOL|SYMBOL):\s*(\S+)", lines[i + 1])
            if ms:
                va = int(m.group(1), 16)
                sym = ms.group(1)
                sz = stock_sizes.get(va, 0)
                if sz > 0:
                    targets.append((va, sym, sz))
                i += 2
                continue
        i += 1
    return targets


def compile_and_measure(
    src: Path,
    cflags: list[str],
    target_syms: set[str],
    tmpdir: Path,
    idx: int,
) -> tuple[list[str], dict[str, int] | None, str]:
    obj = tmpdir / f"cfg_{idx}.o"
    cmd = ([str(CCACHE)] if CCACHE.exists() else []) + [str(GXX), "-c", str(src), "-o", str(obj)] + ARCH_FLAGS + cflags
    r = subprocess.run(cmd, cwd=LAB_DIR, text=True, capture_output=True)
    if r.returncode != 0:
        return cflags, None, r.stderr.splitlines()[0] if r.stderr else "compile error"
    nm_out = subprocess.run([str(NM), "-S", str(obj)], text=True, capture_output=True, check=True).stdout
    got: dict[str, int] = {}
    for line in nm_out.splitlines():
        p = line.split()
        if len(p) >= 4 and p[3] in target_syms:
            got[p[3]] = int(p[1], 16)
    try:
        obj.unlink()
    except OSError:
        pass
    return cflags, got, ""


def dry_run_rebrew(src: Path, va: int, sym: str, size: int, cflags: list[str]) -> tuple[str, str]:
    env = os.environ.copy()
    env["REBREW_TOOLCHAIN_OVERLAY_DIR"] = "toolchains"
    cf_str = " ".join(cflags)
    cmd = [
        str(REBREW), "test", "--dry-run",
        "--va", f"0x{va:08x}", "--symbol", sym, "--size", str(size),
        "--cflags", cf_str, str(src),
    ]
    r = subprocess.run(cmd, cwd=LAB_DIR, env=env, text=True, capture_output=True)
    out = (r.stdout or "") + "\n" + (r.stderr or "")
    for line in out.splitlines():
        if "EXACT MATCH" in line or "RELOC-NORMALIZED MATCH" in line:
            return "MATCH", line.strip()
    for line in out.splitlines():
        if "NEAR_MATCHING" in line or "SIZE_MISMATCH" in line or "MISMATCH" in line:
            return "MISS", line.strip()
    return ("MATCH" if r.returncode == 0 else "MISS"), (out.strip().splitlines()[-1] if out.strip() else "")


def main() -> int:
    ap = argparse.ArgumentParser(description="Deterministic parallel IPA-budget sweeper")
    ap.add_argument("src", help="Path to TU .cpp (relative to lab/firmwareexe-rebrew/)")
    ap.add_argument("--iug-min", type=int, default=0)
    ap.add_argument("--iug-max", type=int, default=65)
    ap.add_argument("--lui", type=int, default=100, help="large-unit-insns value (default 100)")
    ap.add_argument("--extra", default="", help="Extra cflags to append to every config")
    ap.add_argument("--no-eh", action="store_true", help="Also sweep with -DQT_NO_EXCEPTIONS")
    ap.add_argument("--jobs", type=int, default=2)
    args = ap.parse_args()

    src = Path(args.src)
    src_abs = src if src.is_absolute() else (LAB_DIR / src)
    if not src_abs.exists():
        print(f"ERROR: {src_abs} not found", file=sys.stderr)
        return 1

    stock_sizes = load_stock_sizes()
    targets = parse_unpromoted(src_abs, stock_sizes)
    if not targets:
        print(f"ERROR: No // UNPROMOTED: FIRMWAREEXE + // UNPROMOTED_SYMBOL: targets in {src}", file=sys.stderr)
        return 1

    print(f"Targets ({len(targets)}) in {src}:")
    for va, sym, sz in targets:
        print(f"  0x{va:08x}  {sz:5d} B  {sym}")

    extra = shlex.split(args.extra) if args.extra else []
    # Ensure -Iinclude/qt_outline_overrides always precedes upstream Qt4 include
    base = list(BASE_CFLAGS)
    if "-Iinclude/qt_outline_overrides" in extra:
        extra = [x for x in extra if x != "-Iinclude/qt_outline_overrides"]
        base = [
            "-O2", "-std=gnu++11", "-ffunction-sections",
            "-Iinclude/qt_outline_overrides", "-Iinclude",
            "-I../../build/upstream-libs/qt-4.8.6/include",
        ]
    configs: list[list[str]] = []
    # Plain baseline
    configs.append(base + extra)
    # Fine IPA-budget sweep (large-unit-insns=lui, inline-unit-growth=min..max)
    for g in range(args.iug_min, args.iug_max + 1):
        configs.append(base + ["--param", f"large-unit-insns={args.lui}", "--param", f"inline-unit-growth={g}"] + extra)
    if args.no_eh:
        configs.append(base + ["-DQT_NO_EXCEPTIONS"] + extra)
        for g in range(args.iug_min, args.iug_max + 1, 2):
            configs.append(base + ["-DQT_NO_EXCEPTIONS", "--param", f"large-unit-insns={args.lui}", "--param", f"inline-unit-growth={g}"] + extra)

    target_syms = {sym for _, sym, _ in targets}
    best: dict[str, tuple[int, int, list[str]]] = {}  # sym -> (abs_delta, signed_delta, cflags)
    exact_hits: dict[str, list[list[str]]] = {sym: [] for _, sym, _ in targets}

    print(f"Sweeping {len(configs)} configs with -j{args.jobs}...")
    with tempfile.TemporaryDirectory(prefix="ipa_sweep_") as td:
        tmpdir = Path(td)
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
            futs = [
                ex.submit(compile_and_measure, src, cf, target_syms, tmpdir, idx)
                for idx, cf in enumerate(configs)
            ]
            for fut in concurrent.futures.as_completed(futs):
                cf, got, err = fut.result()
                if got is None:
                    continue
                for va, sym, sz in targets:
                    if sym not in got:
                        continue
                    delta = got[sym] - sz
                    ad = abs(delta)
                    if sym not in best or ad < best[sym][0]:
                        best[sym] = (ad, delta, cf)
                    if delta == 0:
                        exact_hits[sym].append(cf)

    print("\n=== Summary ===")
    matches_found = 0
    for va, sym, sz in targets:
        hits = exact_hits[sym]
        if hits:
            print(f"  0x{va:08x} ({sz} B) {sym}: {len(hits)} exact-size configs -> verifying with rebrew test --dry-run...")
            verified = False
            for cf in hits[:6]:
                status, msg = dry_run_rebrew(src, va, sym, sz, cf)
                if status == "MATCH":
                    print(f"    *** VERIFIED MATCH: {msg}")
                    print(f"    *** CFLAGS: {' '.join(cf)}")
                    matches_found += 1
                    verified = True
                    break
            if not verified:
                status, msg = dry_run_rebrew(src, va, sym, sz, hits[0])
                print(f"    exact size (no RELOC yet): {msg}")
                print(f"    sample cflags: {' '.join(hits[0])}")
        elif sym in best:
            ad, sd, cf = best[sym]
            print(f"  0x{va:08x} ({sz} B) {sym}: best delta={sd:+d} B  cflags={' '.join(cf)}")
        else:
            print(f"  0x{va:08x} ({sz} B) {sym}: NOT EMITTED")

    print(f"\nTotal verified matches: {matches_found}/{len(targets)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
