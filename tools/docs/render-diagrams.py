#!/usr/bin/env python3
"""Render the documentation diagrams, the README banner and the site mark.

docs/assets/:
  - stack-architecture.svg     : firmware stack and reconstruction progress (L0 to L4)
  - emmc-partition-map.svg     : 7.8 GB eMMC and MCU flash layout, to scale
  - debug-and-recovery-flow.svg: debug interfaces and unbrick paths
  - memory-mmio-map.svg        : memory and MMIO map
  - hero.svg                   : README banner, firmwareExe drawn as a die
tools/atlas/src/site/public/brand/:
  - mark.svg, favicon.svg
  - og.png                     : social card, written only with --card (needs rsvg-convert)

Python 3 standard library only. Match figures come from lab/firmwareexe-rebrew, so
rerun `make diagrams` after the ledger changes. Lettering is drawn as paths from
diagrams/glyphs.json, because GitHub blocks web fonts in SVG images.
"""

from __future__ import annotations

import argparse
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET
from pathlib import Path

from diagrams import brand, emmc, memory, recovery, stack

REPO = Path(__file__).resolve().parents[2]
ASSETS = REPO / "docs" / "assets"
BRAND = REPO / "tools" / "atlas" / "src" / "site" / "public" / "brand"

DRAWINGS = {
    ASSETS / "stack-architecture.svg": stack.render,
    ASSETS / "emmc-partition-map.svg": emmc.render,
    ASSETS / "debug-and-recovery-flow.svg": recovery.render,
    ASSETS / "memory-mmio-map.svg": memory.render,
    ASSETS / "hero.svg": brand.hero,
    BRAND / "mark.svg": brand.mark,
    BRAND / "favicon.svg": brand.favicon,
}


def validate(svg: str, name: str) -> None:
    try:
        root = ET.fromstring(svg)
    except ET.ParseError as exc:
        raise SystemExit(f"ERROR: {name} is not well-formed XML: {exc}") from exc
    if not root.tag.endswith("svg"):
        raise SystemExit(f"ERROR: {name} root tag is {root.tag!r}, expected <svg>")


def write_card(target: Path) -> None:
    tool = shutil.which("rsvg-convert")
    if tool is None:
        raise SystemExit("ERROR: --card needs rsvg-convert (librsvg)")
    target.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([tool, "-o", str(target)], input=brand.card().encode(), check=True, timeout=60)
    print(f"wrote {target}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Render AD5M documentation SVG diagrams and brand assets.")
    parser.add_argument(
        "-o", "--output-dir", type=Path, help="Put every file in this directory instead of its place in the repository."
    )
    parser.add_argument(
        "--check", action="store_true", help="Verify existing SVGs match generator output without overwriting."
    )
    parser.add_argument("--card", action="store_true", help="Also write the social card og.png with rsvg-convert.")
    args = parser.parse_args(argv)

    def place(path: Path) -> Path:
        return args.output_dir / path.name if args.output_dir else path

    stale: list[Path] = []
    for path, build in DRAWINGS.items():
        svg, target = build(), place(path)
        validate(svg, path.name)
        if args.check:
            if not target.exists() or target.read_text(encoding="utf-8") != svg:
                stale.append(target)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(svg, encoding="utf-8")
            print(f"wrote {target} ({len(svg):,} bytes)")

    if stale:
        print("ERROR: Out-of-date SVG diagrams, run `make diagrams`:", file=sys.stderr)
        for target in stale:
            print(f"  - {target}", file=sys.stderr)
        return 1
    if args.check:
        print(f"OK: {len(DRAWINGS)} SVG diagrams are up to date and well-formed XML.")
    elif args.card:
        write_card(place(BRAND / "og.png"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
