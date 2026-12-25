#!/usr/bin/env python3
"""Stage a model-specific AD5M / AD5M Pro stock rootfs overlay copy.

Selects `printer.cfg` and `Adventurer5M[Pro].json`, optionally stages splash
assets, and verifies all `[include ...]` directives resolve without cycles.

License: MIT
"""

from __future__ import annotations

import argparse
import glob
import json
import os
from pathlib import Path
import re
import shutil
import sys
from typing import Sequence


REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_OVERLAY_SRC = (
    REPO_ROOT / "br-external" / "board" / "ad5m" / "stock" / "rootfs-overlay"
)

INCLUDE_SECTION_RE = re.compile(r"^\[\s*include\s+(.+?)\s*\]\s*(?:[#;].*)?$")

MODEL_SPECS: dict[str, dict[str, str]] = {
    "ad5m": {
        "printer_src": "printer.cfg",
        "json_keep": "Adventurer5M.json",
        "json_drop": "Adventurer5MPro.json",
        "model_name": "Adventurer5M",
    },
    "ad5m-pro": {
        "printer_src": "printer-pro.cfg",
        "json_keep": "Adventurer5MPro.json",
        "json_drop": "Adventurer5M.json",
        "model_name": "Adventurer5MPro",
    },
}


def resolve_klipper_includes(
    entry_cfg: Path,
    *,
    config_root: Path | None = None,
) -> list[Path]:
    """Recursively resolve `[include ...]` targets from `entry_cfg` within `config_root`.

    Raises FileNotFoundError on missing/unmatched targets and ValueError on cycles or root escapes.
    """
    entry_resolved = Path(entry_cfg).resolve()
    if not entry_resolved.is_file():
        raise FileNotFoundError(f"Entry Klipper config does not exist: {entry_cfg}")

    root_resolved = (
        Path(config_root).resolve() if config_root is not None else entry_resolved.parent
    )
    visited: list[Path] = []
    seen: set[Path] = set()
    stack: list[Path] = []

    def _walk(cfg_path: Path) -> None:
        if cfg_path in stack:
            cycle = " -> ".join(str(p) for p in [*stack, cfg_path])
            raise ValueError(f"Circular Klipper [include] detected: {cycle}")
        if cfg_path in seen:
            return
        seen.add(cfg_path)
        visited.append(cfg_path)
        stack.append(cfg_path)
        try:
            text = cfg_path.read_text(encoding="utf-8")
            for lineno, raw_line in enumerate(text.splitlines(), start=1):
                line = raw_line.strip()
                if not line or line.startswith(("#", ";")):
                    continue
                match = INCLUDE_SECTION_RE.match(line)
                if not match:
                    continue
                spec = match.group(1).strip()
                if not spec:
                    raise ValueError(f"Empty [include] directive in {cfg_path}:{lineno}")

                # Klipper resolves relative include paths relative to the including file's dir.
                spec_path = Path(spec)
                pattern_path = spec_path if spec_path.is_absolute() else cfg_path.parent / spec_path

                if glob.has_magic(spec):
                    # Escape literal base dir components so dirs like cfg[1] are not treated as globs.
                    if spec_path.is_absolute():
                        literal_root = Path(spec_path.anchor)
                        rest = []
                        for part in spec_path.parts[1:]:
                            candidate = literal_root / part
                            if glob.has_magic(part) and not candidate.exists():
                                rest.append(part)
                            elif rest:
                                rest.append(part)
                            else:
                                literal_root = candidate
                        remainder = "/".join(rest)
                        glob_pattern = (
                            f"{glob.escape(str(literal_root))}/{remainder}"
                            if remainder
                            else glob.escape(str(literal_root))
                        )
                    else:
                        glob_pattern = f"{glob.escape(str(cfg_path.parent))}/{spec}"
                    # Klipper glob includes match files only; ignore directories.
                    matches = sorted(
                        Path(p).resolve()
                        for p in glob.glob(glob_pattern)
                        if Path(p).is_file()
                    )
                    if not matches:
                        raise FileNotFoundError(
                            f"Klipper [include {spec}] in {cfg_path}:{lineno} matched zero files"
                        )
                else:
                    target = pattern_path.resolve()
                    if not target.is_file():
                        raise FileNotFoundError(
                            f"Missing Klipper [include {spec}] referenced by {cfg_path}:{lineno} "
                            f"(resolved to {target})"
                        )
                    matches = [target]

                for target in matches:
                    try:
                        target.relative_to(root_resolved)
                    except ValueError as exc:
                        raise ValueError(
                            f"Klipper [include {spec}] escapes config root {root_resolved}: {target}"
                        ) from exc
                    _walk(target)
        finally:
            stack.pop()

    _walk(entry_resolved)
    return visited


def stage_model_overlay(
    model: str,
    out_dir: Path,
    *,
    overlay_src: Path = DEFAULT_OVERLAY_SRC,
    splashes_dir: Path | None = None,
    ensure_mountpoints: bool = True,
) -> dict[str, object]:
    """Stage a model-selected copy of `overlay_src` into `out_dir`."""
    if model not in MODEL_SPECS:
        raise ValueError(f"Unsupported model {model!r}; expected one of {sorted(MODEL_SPECS)}")

    src = Path(overlay_src).resolve()
    if not src.is_dir():
        raise FileNotFoundError(f"Overlay source directory does not exist: {src}")

    # Resolve splashes_dir up front to forbid overlapping with out_dir before rmtree/copytree.
    sp_src_resolved: Path | None = None
    if splashes_dir is not None:
        sp_src_resolved = Path(splashes_dir).resolve()
        if not sp_src_resolved.is_dir():
            raise FileNotFoundError(f"Splashes directory does not exist: {sp_src_resolved}")

    out_dir = Path(out_dir)
    # Reject symlinked out_dir so rmtree/copytree cannot target outside paths.
    if out_dir.is_symlink():
        raise ValueError(f"Output path must not be a symbolic link: {out_dir}")
    dst = out_dir.resolve()
    if dst == src or src in dst.parents:
        raise ValueError(f"Output directory {dst} must not be inside overlay source {src}")
    if dst in src.parents:
        raise ValueError(f"Output directory {dst} must not contain overlay source {src}")
    if sp_src_resolved is not None:
        if dst == sp_src_resolved or sp_src_resolved in dst.parents:
            raise ValueError(
                f"Output directory {dst} must not be inside splashes source {sp_src_resolved}"
            )
        if dst in sp_src_resolved.parents:
            raise ValueError(
                f"Output directory {dst} must not contain splashes source {sp_src_resolved}"
            )

    if dst.exists():
        if not dst.is_dir():
            raise ValueError(f"Output path exists and is not a directory: {dst}")
        shutil.rmtree(dst)
    shutil.copytree(src, dst, symlinks=True)

    spec = MODEL_SPECS[model]
    cfg_dir = dst / "opt" / "config"
    # Reject symlinked opt/ or opt/config/ so staging mutations stay strictly inside dst.
    for _part in (dst / "opt", cfg_dir):
        if _part.is_symlink():
            raise ValueError(f"Staged config path must not be a symbolic link: {_part}")
    if not cfg_dir.is_dir():
        raise FileNotFoundError(f"Missing opt/config directory in staged overlay: {cfg_dir}")

    def _materialize_file(path: Path) -> Path:
        """Replace a staged symlink with a regular file copy; reject dirs and dangling links."""
        if path.is_dir() and not path.is_symlink():
            raise ValueError(f"Expected a file, found a directory: {path}")
        if path.is_symlink():
            try:
                data = path.read_bytes()
            except OSError as exc:
                raise ValueError(f"Symbolic link target is missing or unreadable: {path}") from exc
            path.unlink()
            path.write_bytes(data)
            return path
        if not path.is_file():
            raise FileNotFoundError(f"Missing file in staged overlay: {path}")
        return path

    printer_src = cfg_dir / spec["printer_src"]
    printer_dst = cfg_dir / "printer.cfg"
    if not printer_src.is_file():
        raise FileNotFoundError(f"Missing source printer config for {model}: {printer_src}")
    # Materialize source before deleting templates so symlinks stay intact; skip self-copy when src == dst.
    _materialize_file(printer_src)
    if printer_src != printer_dst:
        if printer_dst.is_dir() and not printer_dst.is_symlink():
            raise ValueError(f"Expected a file, found a directory: {printer_dst}")
        if printer_dst.is_symlink():
            printer_dst.unlink()
        elif printer_dst.exists():
            printer_dst.unlink()
        shutil.copy2(printer_src, printer_dst)

    # Remove unused pro template; reject if directory.
    pro_template = cfg_dir / "printer-pro.cfg"
    if pro_template.is_dir() and not pro_template.is_symlink():
        raise ValueError(f"Model template must not be a directory: {pro_template}")
    if pro_template.is_symlink() or pro_template.exists():
        pro_template.unlink()

    # Keep and materialize only the selected model's JSON descriptor.
    json_keep = cfg_dir / spec["json_keep"]
    json_drop = cfg_dir / spec["json_drop"]
    if not json_keep.is_file():
        raise FileNotFoundError(f"Missing model JSON descriptor: {json_keep}")
    _materialize_file(json_keep)
    if json_drop.is_dir() and not json_drop.is_symlink():
        raise ValueError(f"Model JSON descriptor must not be a directory: {json_drop}")
    if json_drop.is_symlink() or json_drop.exists():
        json_drop.unlink()

    # Validate selected model JSON descriptor.
    descriptor = json.loads(json_keep.read_text(encoding="utf-8"))
    if not isinstance(descriptor, dict):
        raise ValueError(
            f"Model JSON {json_keep} must contain a JSON object, got {type(descriptor).__name__}"
        )
    if descriptor.get("model_id") != model:
        raise ValueError(
            f"Model JSON {json_keep} has model_id={descriptor.get('model_id')!r}, expected {model!r}"
        )
    if descriptor.get("model") != spec["model_name"]:
        raise ValueError(
            f"Model JSON {json_keep} has model={descriptor.get('model')!r}, "
            f"expected {spec['model_name']!r}"
        )

    # Verify zero missing [include] files starting from /opt/config/printer.cfg.
    resolved_cfgs = resolve_klipper_includes(printer_dst, config_root=cfg_dir)

    # Optionally stage generated splashes into /opt/splashes/ inside the rootfs.
    staged_splashes: list[str] = []
    if sp_src_resolved is not None:
        sp_src = sp_src_resolved
        sp_dst = dst / "opt" / "splashes"
        # Replace any overlay opt/splashes symlink so writes stay inside dst.
        if sp_dst.is_symlink():
            sp_dst.unlink()
        sp_dst.mkdir(parents=True, exist_ok=True)
        for item in sorted(sp_src.iterdir()):
            if item.is_file() and item.suffix.lower() in (".img", ".bmp"):
                if item.is_symlink():
                    # Allow symlinked splash assets only if target stays within sp_src.
                    target = item.resolve()
                    if target != sp_src and sp_src not in target.parents:
                        raise ValueError(
                            f"Splash asset must not be a symbolic link outside {sp_src}: {item}"
                        )
                shutil.copy2(item, sp_dst / item.name)
                staged_splashes.append(f"opt/splashes/{item.name}")

    # Ensure standard Linux mountpoint directories exist for direct ext4 packing.
    if ensure_mountpoints:
        for rel in ("dev", "proc", "sys", "tmp", "run", "mnt", "data", "lib/modules"):
            d = dst / rel
            # Refuse symlinked mountpoints or parents so mkdir/chmod never escapes dst.
            if d.is_symlink() or any(part.is_symlink() for part in d.parents if dst in part.parents or part == dst):
                raise ValueError(f"Mountpoint must not be a symbolic link: {d}")
            try:
                d.mkdir(parents=True, exist_ok=True)
            except FileExistsError as exc:
                raise ValueError(f"Mountpoint exists and is not a directory: {d}") from exc
            if d.is_symlink():
                raise ValueError(f"Mountpoint must not be a symbolic link: {d}")
            os.chmod(d, 0o755)

    return {
        "model": model,
        "out_dir": str(dst),
        "printer_cfg": str(printer_dst.relative_to(dst)),
        "model_json": str(json_keep.relative_to(dst)),
        "included_configs": [str(p.relative_to(dst)) for p in resolved_cfgs],
        "staged_splashes": staged_splashes,
    }


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Stage a model-selected AD5M or AD5M Pro stock rootfs overlay."
    )
    parser.add_argument(
        "--model",
        required=True,
        choices=sorted(MODEL_SPECS.keys()),
        help="Target printer model (ad5m or ad5m-pro)",
    )
    parser.add_argument(
        "--overlay-src",
        type=Path,
        default=DEFAULT_OVERLAY_SRC,
        help="Source rootfs overlay directory (default: stock rootfs-overlay)",
    )
    parser.add_argument(
        "-o",
        "--out-dir",
        type=Path,
        required=True,
        help="Target directory for the staged rootfs overlay copy",
    )
    parser.add_argument(
        "--splashes-dir",
        type=Path,
        default=None,
        help="Optional directory of generated splash assets (.bmp/.img) to stage under /opt/splashes",
    )
    parser.add_argument(
        "--no-mountpoints",
        action="store_true",
        help="Do not create default empty mountpoint directories (dev, proc, sys, ...)",
    )
    args = parser.parse_args(argv)

    try:
        summary = stage_model_overlay(
            model=args.model,
            out_dir=args.out_dir,
            overlay_src=args.overlay_src,
            splashes_dir=args.splashes_dir,
            ensure_mountpoints=not args.no_mountpoints,
        )
    except (OSError, ValueError, json.JSONDecodeError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1

    print(json.dumps(summary, indent=2, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
