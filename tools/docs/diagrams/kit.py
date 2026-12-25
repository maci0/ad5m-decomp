"""Drawing kit for the documentation diagrams: palette, outlined text, shapes.

Every string is measured against the outline table before it is drawn. `Canvas.svg()`
raises when text leaves the canvas or two strings collide, so an edited fact cannot
silently overlap its neighbor.
"""

from __future__ import annotations

import json
from dataclasses import dataclass
from functools import cache
from html import escape
from pathlib import Path

HERE = Path(__file__).resolve().parent
REPO = HERE.parents[2]

# DESIGN.md
SUBSTRATE = "#1a0d14"
DEEP = "#11080d"
METAL1 = "#2a1620"
METAL2 = "#3b2130"
TRACE = "#5c394b"
INK = "#fbeef0"
DIM = "#cfb0ba"
GOLD = "#f2bd4b"
GREEN = "#4fd6a0"
BLUE = "#5fb4f0"
MAGENTA = "#f0689e"
ORANGE = "#f58a4c"
LIME = "#c3d95a"
VIOLET = "#b795f5"
BOOT = "#c98f52"
BARE = "#8d7a80"

# Text styles in glyphs.json
DISPLAY, TEXT, BOLD, MONO = "d", "r", "b", "m"

NBSP = "\u00a0"  # keeps a number and its unit on one line

HATCH = (
    '<pattern id="hatch" width="7" height="7" patternUnits="userSpaceOnUse" patternTransform="rotate(45)">'
    f'<path d="M0 0V7" stroke="{BARE}" stroke-width="2.6"/></pattern>'
)


@cache
def styles() -> dict:
    return json.loads((HERE / "glyphs.json").read_text(encoding="utf-8"))["styles"]


def num(value: float) -> str:
    text = f"{value:.2f}".rstrip("0").rstrip(".")
    return "0" if text in ("-0", "") else text


def layout(text: str, style: str) -> tuple[list[tuple[str, int]], int]:
    """Pen positions of the visible glyphs and the advance width, in 1/1000 em."""
    table = styles()[style]
    pen, placed = 0, []
    text = text.replace(NBSP, " ")
    for i, char in enumerate(text):
        if char not in table["glyphs"]:
            raise ValueError(f"no outline for {char!r} in {text!r}; add it to extract_glyphs.py")
        if i:
            pen += table["kern"].get(text[i - 1] + char, 0)
        if char != " ":
            placed.append((char, pen))
        pen += table["glyphs"][char][0]
    return placed, pen


def mix(a: str, b: str, amount: float) -> str:
    """Color a with the given amount of color b in it."""
    pairs = zip((a[1:3], a[3:5], a[5:7]), (b[1:3], b[3:5], b[5:7]))
    return "#" + "".join(f"{round(int(p, 16) * (1 - amount) + int(q, 16) * amount):02x}" for p, q in pairs)


def width(text: str, style: str = TEXT, size: float = 13) -> float:
    return layout(text, style)[1] * size / 1000


def wrap(text: str, style: str, size: float, limit: float) -> list[str]:
    lines: list[str] = []
    for word in text.split(" "):
        if lines and width(f"{lines[-1]} {word}", style, size) <= limit:
            lines[-1] += f" {word}"
        else:
            lines.append(word)
    return lines


def poly(points: list[tuple[float, float]], close: bool = True) -> str:
    return "M" + "L".join(f"{num(x)} {num(y)}" for x, y in points) + ("Z" if close else "")


def cut_rect(x: float, y: float, w: float, h: float, cut: float, corners: str = "a") -> str:
    """Rectangle with 45 degree cuts. Corners: a top left, b top right, c bottom right, d bottom left."""
    points: list[tuple[float, float]] = []
    points += [(x, y + cut), (x + cut, y)] if "a" in corners else [(x, y)]
    points += [(x + w - cut, y), (x + w, y + cut)] if "b" in corners else [(x + w, y)]
    points += [(x + w, y + h - cut), (x + w - cut, y + h)] if "c" in corners else [(x + w, y + h)]
    points += [(x + cut, y + h), (x, y + h - cut)] if "d" in corners else [(x, y + h)]
    return poly(points)


@dataclass(frozen=True)
class Box:
    x0: float
    y0: float
    x1: float
    y1: float
    text: str

    def hits(self, other: "Box") -> bool:
        return self.x0 < other.x1 and other.x0 < self.x1 and self.y0 < other.y1 and other.y0 < self.y1


class Canvas:
    def __init__(self, w: float, h: float, title: str, desc: str, *, plate: bool = True) -> None:
        self.w, self.h, self.title, self.desc = w, h, title, desc
        self.body: list[str] = []
        self.defs: list[str] = []
        self.used: set[tuple[str, str]] = set()
        self.boxes: list[Box] = []
        if plate:
            self.path(cut_rect(0.5, 0.5, w - 1, h - 1, 30), SUBSTRATE, stroke=TRACE)

    def raw(self, markup: str) -> None:
        self.body.append(markup)

    def path(
        self, d: str, fill: str = "none", *, stroke: str = "", sw: float = 1, dash: str = "", extra: str = ""
    ) -> None:
        line = f' stroke="{stroke}"' if stroke else ""
        line += f' stroke-width="{num(sw)}"' if stroke and sw != 1 else ""
        line += f' stroke-dasharray="{dash}"' if dash else ""
        self.body.append(f'<path d="{d}" fill="{fill}"{line}{extra}/>')

    def rect(self, x: float, y: float, w: float, h: float, fill: str, *, stroke: str = "", dash: str = "") -> None:
        line = f' stroke="{stroke}"' if stroke else ""
        line += f' stroke-dasharray="{dash}"' if dash else ""
        self.body.append(f'<rect x="{num(x)}" y="{num(y)}" width="{num(w)}" height="{num(h)}" fill="{fill}"{line}/>')

    def hatch(self, x: float, y: float, w: float, h: float) -> None:
        if HATCH not in self.defs:
            self.defs.append(HATCH)
        self.rect(x, y, w, h, METAL1)
        self.rect(x, y, w, h, "url(#hatch)")

    def line(self, *points: tuple[float, float], stroke: str = TRACE, sw: float = 1, dash: str = "") -> None:
        self.path(poly(list(points), close=False), stroke=stroke, sw=sw, dash=dash)

    def arrow(self, x: float, y: float, direction: str, fill: str = GOLD, size: float = 6) -> None:
        """Solid arrowhead with its tip at (x, y)."""
        dx, dy = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}[direction]
        bx, by = x - dx * size * 1.35, y - dy * size * 1.35
        self.path(poly([(x, y), (bx - dy * size, by - dx * size), (bx + dy * size, by + dx * size)]), fill)

    def text(
        self,
        x: float,
        y: float,
        text: str,
        style: str = TEXT,
        size: float = 13,
        fill: str = INK,
        *,
        anchor: str = "start",
        limit: float | None = None,
        guard: bool = True,
    ) -> float:
        """Draw one line with its baseline at y and return its width."""
        placed, advance = layout(text, style)
        w = advance * size / 1000
        if limit is not None and w > limit + 0.01:
            raise ValueError(f"{text!r} is {w:.1f} wide, limit {limit:.1f}")
        x0 = {"start": x, "middle": x - w / 2, "end": x - w}[anchor]
        glyphs = "".join(
            f'<use href="#{style}{ord(char):x}"' + (f' x="{pen}"' if pen else "") + "/>" for char, pen in placed
        )
        self.used.update((style, char) for char, _ in placed)
        self.body.append(
            f'<g transform="translate({num(x0)} {num(y)})scale({num(size / 10)}e-2)" fill="{fill}" '
            f'aria-label="{escape(text, quote=True)}">{glyphs}</g>'
        )
        if guard:
            cap = styles()[style]["cap"] * size / 1000
            self.boxes.append(Box(x0, y - cap, x0 + w, y + size * 0.14, text))
        return w

    def lines(
        self,
        x: float,
        y: float,
        text: str,
        limit: float,
        style: str = TEXT,
        size: float = 13,
        fill: str = INK,
        lead: float = 1.32,
    ) -> float:
        """Draw wrapped text and return the baseline after the last line."""
        for line in wrap(text, style, size, limit):
            self.text(x, y, line, style, size, fill, limit=limit)
            y += size * lead
        return y

    def check(self) -> None:
        for i, box in enumerate(self.boxes):
            if box.x0 < 0 or box.y0 < 0 or box.x1 > self.w or box.y1 > self.h:
                raise ValueError(f"{self.title}: {box.text!r} leaves the canvas")
            for other in self.boxes[i + 1 :]:
                if box.hits(other):
                    raise ValueError(f"{self.title}: {box.text!r} overlaps {other.text!r}")

    def svg(self) -> str:
        self.check()
        glyphs = [
            f'<path id="{style}{ord(char):x}" d="{styles()[style]["glyphs"][char][1]}"/>'
            for style, char in sorted(self.used)
        ]
        w, h = num(self.w), num(self.h)
        return "\n".join(
            [
                f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w} {h}" width="{w}" height="{h}" role="img">',
                f"<title>{escape(self.title)}</title>",
                f"<desc>{escape(self.desc)}</desc>",
                "<defs>",
                *self.defs,
                *glyphs,
                "</defs>",
                *self.body,
                "</svg>\n",
            ]
        )
