"""Mark, favicon, README banner and social card.

Banner and card draw firmwareExe as a die: one cell per original source file, area in
proportion to its machine code, grouped by module, with bond pads for the shared
libraries it links. Bare hatched silicon is code that is not matched yet.
"""

from __future__ import annotations

from . import ledger
from .kit import (
    BARE,
    BLUE,
    BOLD,
    DEEP,
    DIM,
    DISPLAY,
    GOLD,
    INK,
    LIME,
    MAGENTA,
    METAL1,
    METAL2,
    ORANGE,
    SUBSTRATE,
    TEXT,
    TRACE,
    VIOLET,
    Canvas,
    cut_rect,
    mix,
    num,
    width,
)

LINKED_LIBRARIES = 29  # DT_NEEDED entries, see lab/firmwareexe-rebrew/DEPENDENCIES.md
SITE = "maci0.github.io/ad5m-decomp"

GROUPS = {
    "library": ("Libraries", "#87677a"),
    "ui": ("Touchscreen UI", MAGENTA),
    "cloud": ("Cloud", BLUE),
    "printer": ("Printer control", ORANGE),
    "network": ("Network", mix(BLUE, LIME, 0.28)),
    "media": ("Camera", VIOLET),
    "system": ("System", LIME),
}

Rect = tuple[float, float, float, float]


def squarify(sizes: list[float], area: Rect) -> list[Rect]:
    """Squarified treemap. Sizes must be sorted from large to small."""
    x, y, w, h = area
    scale = w * h / sum(sizes)
    todo, out = [s * scale for s in sizes], []
    while todo:
        side, row = min(w, h), 1

        def worst(count: int) -> float:
            total = sum(todo[:count])
            return max(side * side * todo[0] / total**2, total**2 / (side * side * todo[count - 1]))

        while row < len(todo) and worst(row + 1) <= worst(row):
            row += 1
        thick = sum(todo[:row]) / side
        at = 0.0
        for size in todo[:row]:
            run = size / thick
            out.append((x, y + at, thick, run) if w >= h else (x + at, y, run, thick))
            at += run
        if w >= h:
            x, w = x + thick, w - thick
        else:
            y, h = y + thick, h - thick
        todo = todo[row:]
    return out


def die(c: Canvas, area: Rect, label: float) -> None:
    """Draw the floorplan of firmwareExe. `label` is the text size of the module names."""
    c.defs.append(
        '<pattern id="open" width="5" height="5" patternUnits="userSpaceOnUse" patternTransform="rotate(45)">'
        f'<path d="M0 0V5" stroke="{BARE}" stroke-width="1.7"/></pattern>'
        '<pattern id="rows" width="8" height="4" patternUnits="userSpaceOnUse">'
        f'<path d="M0 .5H8" stroke="{DEEP}" stroke-opacity=".26"/></pattern>'
        '<pattern id="cols" width="4" height="8" patternUnits="userSpaceOnUse">'
        f'<path d="M.5 0V8" stroke="{DEEP}" stroke-opacity=".26"/></pattern>'
    )
    units = ledger.units()
    members = {key: sorted((u for u in units if u.group == key), key=lambda u: (-u.size, u.name)) for key in GROUPS}
    order = sorted(GROUPS, key=lambda key: -sum(u.size for u in members[key]))
    x, y, w, h = area
    c.rect(x - 8, y - 8, w + 16, h + 16, DEEP)
    blocks = squarify([sum(u.size for u in members[key]) for key in order], area)
    names = []
    for key, (bx, by, bw, bh) in zip(order, blocks):
        name, color = GROUPS[key]
        shades = (color, mix(color, SUBSTRATE, 0.13), mix(color, "#ffffff", 0.14), mix(color, SUBSTRATE, 0.25))
        fills: dict[str, list[str]] = {shade: [] for shade in shades}
        etched: dict[str, list[str]] = {"rows": [], "cols": []}
        bare: list[str] = []
        inner = (bx + 2.5, by + 2.5, bw - 5, bh - 5)
        for i, (unit, cell) in enumerate(zip(members[key], squarify([u.size for u in members[key]], inner))):
            cx, cy, cw, ch = cell
            gap = min(0.9, cw / 4, ch / 4)
            cw, ch, share = cw - gap, ch - gap, unit.open / unit.size
            solid = (cx, cy, cw * (1 - share), ch) if cw >= ch else (cx, cy, cw, ch * (1 - share))
            if share:
                empty = (cx + solid[2], cy, cw * share, ch) if cw >= ch else (cx, cy + solid[3], cw, ch * share)
                bare.append(box(empty))
            if share < 1:
                fills[shades[sum(unit.name.encode()) % len(shades)]].append(box(solid))
                if min(solid[2], solid[3]) > 7:
                    etched["rows" if i % 2 else "cols"].append(box(solid))
        for shade, cells in fills.items():
            c.path("".join(cells), shade)
        for pattern, cells in etched.items():
            c.path("".join(cells), f"url(#{pattern})")
        if bare:
            c.path("".join(bare), METAL1)
            c.path("".join(bare), "url(#open)")
        names.append((name, color, bx, by, bw))
    for name, color, bx, by, bw in names:
        size = label if width(name, BOLD, label) + 20 < bw else label * 0.945
        tag = width(name, BOLD, size) + 18
        c.rect(bx, by, tag, size * 1.5, DEEP)
        c.text(bx + 9, by + size * 1.08, name, BOLD, size, INK, limit=bw)


def box(cell: Rect) -> str:
    x, y, w, h = cell
    return f"M{x:.1f} {y:.1f}h{w:.1f}v{h:.1f}h{-w:.1f}z"


def pads(c: Canvas, area: Rect, across: int, down: int, size: float, reach: float) -> None:
    """Bond pads around the die: `across` on top and bottom, `down` on the right."""
    x, y, w, h = area
    wires, squares = [], []
    for i in range(across):
        px = x + w * (i + 0.5) / across
        for py, tip in ((y - reach, y - 8), (y + h + reach, y + h + 8)):
            squares.append(box((px - size / 2, py - size / 2, size, size)))
            wires.append(f"M{num(px)} {num(py)}V{num(tip)}")
    for i in range(down):
        py = y + h * (i + 0.5) / down
        squares.append(box((x + w + reach - size / 2, py - size / 2, size, size)))
        wires.append(f"M{num(x + w + reach)} {num(py)}H{num(x + w + 8)}")
    c.path("".join(wires), stroke=GOLD, sw=1.5)
    c.path("".join(squares), GOLD)


def caption() -> str:
    return (
        f"{ledger.matched_functions():,} of {ledger.TOTAL_FUNCTIONS:,} functions in the printer's main application "
        "are matched."
    )


def key(c: Canvas, x: float, y: float, size: float, gap: float) -> None:
    for i, color in enumerate((MAGENTA, ORANGE, BLUE, VIOLET)):
        c.rect(x + i * 7, y - size * 0.78, 7, size * 0.86, color)
    c.text(x + 38, y, "Matched: same instructions, addresses not compared", TEXT, size)
    y += gap
    c.rect(x, y - size * 0.78, 28, size * 0.86, METAL1)
    c.rect(x, y - size * 0.78, 28, size * 0.86, "url(#open)")
    c.text(x + 38, y, "Not matched yet", TEXT, size)


def hero() -> str:
    c = Canvas(1280, 440, "Rebuilding the AD5M firmware, byte for byte", describe())
    area = (560, 52, 654, 336)
    pads(c, area, 11, 7, 12, 25)
    die(c, area, 18)
    for i, line in enumerate(("Rebuilding", "the AD5M", "firmware,", "byte for byte")):
        c.text(48, 98 + i * 52, line, DISPLAY, 50)
    c.lines(48, 298, caption(), 440, TEXT, 18, DIM)
    key(c, 48, 368, 17, 25)
    return c.svg()


def card() -> str:
    """1280 by 640 social card."""
    c = Canvas(1280, 640, "AD5M Atlas", describe(), plate=False)
    c.rect(0, 0, 1280, 640, SUBSTRATE)
    area = (600, 70, 600, 500)
    pads(c, area, 10, 9, 15, 30)
    die(c, area, 22)
    draw_mark(c, 64, 70, 88)
    c.text(62, 258, "AD5M", DISPLAY, 104)
    c.text(62, 352, "Atlas", DISPLAY, 104)
    c.lines(
        64,
        416,
        "A 3D printer's firmware as a chip. Colored cells are matched: same instructions, addresses not compared.",
        490,
        TEXT,
        26,
        DIM,
        lead=1.3,
    )
    c.text(64, 566, SITE, BOLD, 24, GOLD)
    return c.svg()


def describe() -> str:
    return (
        "firmwareExe drawn as a chip. Each cell is one of its 431 original source files, sized by machine code and "
        f"grouped by module, with {LINKED_LIBRARIES} bond pads for the libraries it links. {caption()}"
    )


# Mark: a die with pin 1 cut, three pads on each edge and three printed layers, the top one still being laid down.
LAYERS = ((10, 4, 8, MAGENTA), (7, 4, 8, ORANGE), (4, 4, 5, GOLD))  # y, x, width on a 16-unit grid


def mark_shapes(u: float, x: float = 0, y: float = 0) -> list[tuple[str, str]]:
    def at(cell: Rect) -> str:
        return (
            f"M{num(x + cell[0] * u)} {num(y + cell[1] * u)}h{num(cell[2] * u)}v{num(cell[3] * u)}h{num(-cell[2] * u)}z"
        )

    edge = "".join(at(cell) for k in (4, 7, 10) for cell in ((0, k, 2, 2), (14, k, 2, 2), (k, 0, 2, 2), (k, 14, 2, 2)))
    shapes = [(edge, GOLD), (cut_rect(x + 2 * u, y + 2 * u, 12 * u, 12 * u, 3 * u), mix(METAL2, TRACE, 0.6))]
    return shapes + [(at((lx, ly, lw, 2)), color) for ly, lx, lw, color in LAYERS]


def draw_mark(c: Canvas, x: float, y: float, size: float) -> None:
    for d, fill in mark_shapes(size / 16, x, y):
        c.path(d, fill)


def mark(size: int = 64) -> str:
    shapes = "".join(f'<path d="{d}" fill="{fill}"/>' for d, fill in mark_shapes(size / 16))
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {size} {size}" width="{size}" height="{size}" '
        'role="img">'
        f"<title>AD5M Atlas</title>{shapes}</svg>\n"
    )


def favicon() -> str:
    return mark(16)
