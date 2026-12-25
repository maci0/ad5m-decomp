#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.11,<3.14"
# dependencies = ["fonttools[woff]==4.60.1", "uharfbuzz==0.51.6"]
# ///
"""Convert the atlas fonts to the outline table used by the documentation diagrams.

GitHub shows SVG files as images and blocks web fonts in them, so the diagrams draw
their lettering as paths. Run this only when a font or style changes:

    bun install --cwd tools/atlas
    uv run --script tools/docs/diagrams/extract_glyphs.py
"""

from __future__ import annotations

import io
import json
from pathlib import Path

import uharfbuzz as hb
from fontTools.misc.transform import Transform
from fontTools.pens.basePen import BasePen
from fontTools.pens.transformPen import TransformPen
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

HERE = Path(__file__).resolve().parent
FONTS = HERE.parents[1] / "atlas" / "node_modules" / "@fontsource-variable"
UPEM = 1000
MIN_KERN = 10
CHARS = "".join(chr(c) for c in range(0x20, 0x7F)) + "\u00b7\u00d7\u2019"

# style id: (font file, axis values)
STYLES = {
    "d": ("anybody/files/anybody-latin-standard-normal.woff2", {"wdth": 125, "wght": 800}),
    "r": ("instrument-sans/files/instrument-sans-latin-standard-normal.woff2", {"wdth": 100, "wght": 500}),
    "b": ("instrument-sans/files/instrument-sans-latin-standard-normal.woff2", {"wdth": 100, "wght": 700}),
    "m": ("martian-mono/files/martian-mono-latin-standard-normal.woff2", {"wdth": 75, "wght": 450}),
}


class CompactPen(BasePen):
    """Write relative integer path data. Quadratic curves stay quadratic."""

    def __init__(self, glyph_set) -> None:
        super().__init__(glyph_set)
        self.out: list[str] = []
        self.at = (0, 0)

    def _rel(self, *points) -> str:
        nums: list[int] = []
        x0, y0 = self.at
        for x, y in points:
            nums += [round(x) - x0, round(y) - y0]
        self.at = (round(points[-1][0]), round(points[-1][1]))
        return "".join(f" {n}" if n >= 0 and i else str(n) for i, n in enumerate(nums))

    def _moveTo(self, pt) -> None:
        self.at = (0, 0)
        self.out.append("M" + self._rel(pt))

    def _lineTo(self, pt) -> None:
        x0, y0 = self.at
        x, y = round(pt[0]), round(pt[1])
        if (x, y) == self.at:
            return
        if y == y0:
            self.out.append(f"h{x - x0}")
        elif x == x0:
            self.out.append(f"v{y - y0}")
        else:
            self.out.append("l" + self._rel(pt))
        self.at = (x, y)

    def _qCurveToOne(self, ctrl, pt) -> None:
        self.out.append("q" + self._rel(ctrl, pt))

    def _curveToOne(self, a, b, pt) -> None:
        self.out.append("c" + self._rel(a, b, pt))

    def _closePath(self) -> None:
        self.out.append("z")


def kerning(font: TTFont) -> dict[str, int]:
    buffer = io.BytesIO()
    font.flavor = None
    font.save(buffer)
    shaper = hb.Font(hb.Face(buffer.getvalue()))
    scale = UPEM / font["head"].unitsPerEm

    def width(text: str) -> int:
        buf = hb.Buffer()
        buf.add_str(text)
        buf.guess_segment_properties()
        hb.shape(shaper, buf, {"liga": False, "clig": False, "calt": False})
        return sum(p.x_advance for p in buf.glyph_positions)

    single = {c: width(c) for c in CHARS}
    pairs = {}
    for a in CHARS:
        for b in CHARS:
            k = round((width(a + b) - single[a] - single[b]) * scale)
            if abs(k) >= MIN_KERN:
                pairs[a + b] = k
    return pairs


def extract(path: str, axes: dict[str, float]) -> dict:
    font = instantiateVariableFont(TTFont(FONTS / path), axes)
    scale = UPEM / font["head"].unitsPerEm
    cmap, glyph_set = font.getBestCmap(), font.getGlyphSet()
    glyphs = {}
    for char in CHARS:
        name = cmap[ord(char)]
        pen = CompactPen(glyph_set)
        glyph_set[name].draw(TransformPen(pen, Transform(scale, 0, 0, -scale, 0, 0)))
        glyphs[char] = [round(glyph_set[name].width * scale), "".join(pen.out)]
    fixed = len({g[0] for g in glyphs.values()}) == 1
    return {
        "cap": round(font["OS/2"].sCapHeight * scale),
        "x": round(font["OS/2"].sxHeight * scale),
        "glyphs": glyphs,
        "kern": {} if fixed else kerning(font),
    }


def main() -> None:
    table = {
        "license": "Outlines from Anybody, Instrument Sans and Martian Mono, SIL Open Font License 1.1, see OFL.txt",
        "styles": {style: extract(*spec) for style, spec in STYLES.items()},
    }
    target = HERE / "glyphs.json"
    target.write_text(json.dumps(table, separators=(",", ":"), ensure_ascii=False) + "\n", encoding="utf-8")
    print(f"wrote {target} ({target.stat().st_size:,} bytes)")


if __name__ == "__main__":
    main()
