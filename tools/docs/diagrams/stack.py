"""stack-architecture.svg: the firmware as a cross-section through a chip.

Layers lie in boot order from the bottom up. Cells are the parts of each layer. The
gold vias join the parts that hand over to each other between power-on and printing.
"""

from __future__ import annotations

from dataclasses import dataclass

from . import ledger
from .kit import (
    BOLD,
    BOOT,
    DEEP,
    DIM,
    DISPLAY,
    GOLD,
    INK,
    LIME,
    MAGENTA,
    METAL1,
    MONO,
    NBSP,
    ORANGE,
    TEXT,
    TRACE,
    Canvas,
    cut_rect,
    wrap,
)

W, LEFT, INNER, GAP = 1000, 40, 920, 8
LIBRARY = "#a58c99"  # third-party code: a dim metal tone that still carries dark text


@dataclass(frozen=True)
class Part:
    name: str
    lines: tuple[str, ...]
    color: str
    share: float
    unused: bool = False
    done: float = 100.0
    tag: str = "100%"  # "100%" only when every byte was compared with stock


@dataclass(frozen=True)
class Layer:
    code: str
    title: str
    meta: str
    parts: tuple[Part, ...]


def layers() -> list[Layer]:
    """Top of the chip first. The first part of each layer is on the boot path."""
    funcs, total, size = ledger.matched_functions(), ledger.TOTAL_FUNCTIONS, ledger.matched_bytes()
    done = 100 * size / ledger.TOTAL_BYTES
    return [
        Layer(
            "L4",
            "External N32G455 MCUs",
            "Stock Klipper v0.11 · unified #ifdef tree · UART ttyS5 / ttyS1",
            (
                Part(
                    "Mainboard Klipper v0.11",
                    ("Mainboard-20230831.bin · UART ttyS5", "38,812/38,812 B · 1:1 SHA-256 (334/334)"),
                    ORANGE,
                    1,
                ),
                Part(
                    "Eboard Klipper v0.11",
                    ("Eboard-20231012.hex · UART ttyS1", "33,608/33,608 B · 1:1 SHA-256 (300/300)"),
                    ORANGE,
                    1,
                ),
                Part(
                    "Eboard 64-KiB IAP",
                    ("9,356/9,356 B · 1:1 SHA-256 (ARMCC 5.06u6)", "63/63 C + 16/16 RT (0 diffs) + GCC drop-in"),
                    ORANGE,
                    1,
                ),
            ),
        ),
        Layer(
            "L3a",
            "Userspace apps, first-party tools and /opt/ libraries",
            "Linaro GCC 4.9.4 · ARMv7 soft-float (0x5000202)",
            (
                Part(
                    "firmwareExe (Qt 4.8.6 UI)",
                    (
                        f"{100 * funcs / total:.2f}% of functions matched ({funcs:,}/{total:,})",
                        f"{done:.2f}% of .text ({size / 1e6:.2f}/{ledger.TOTAL_BYTES / 1e6:.2f} MB)",
                        "Same instructions, addresses not compared",
                        "894/894 TUs (1.71 MB)",
                    ),
                    MAGENTA,
                    1.5,
                    done=done,
                ),
                Part(
                    "First-party ELF tools (×5)",
                    ("play, serial-test, NationsCmd, ffstartup, IAPCmd", "271/271 functions identical", "ffstartup file: +53 B path string"),
                    LIME,
                    1,
                    tag="",
                ),
                Part(
                    "/opt/ and OTA libs (×15)",
                    (
                        "Qt4, tslib, OpenSSL, cURL, Boost, socketio, FFmpeg, x264, mencoder, mjpg, nim, zip, hostapd",
                        "33/33 files, same binary interface",
                    ),
                    LIBRARY,
                    1.12,
                    tag="built",
                ),
            ),
        ),
        Layer(
            "L3b",
            "Rootfs and data containers",
            "p6 ext4 (1.34 GB) · p7 ext4 (6.36 GB)",
            (
                Part(
                    "p6 stock-ABI rootfs",
                    ("Buildroot + Klipper v0.11 + stock overlay", "Rootless deterministic ext4 image"),
                    LIME,
                    1,
                    tag="built",
                ),
                Part(
                    "p7 UDISK and disk assembler",
                    ("/data/ factory skeleton (6.36 GB)", "7.8 GB sparse image + backup GPT"),
                    LIME,
                    1,
                    tag="built",
                ),
            ),
        ),
        Layer(
            "L2",
            "Boot partitions, Linux kernel and DSP coprocessor",
            "eMMC partitions p1..p5",
            (
                Part("Linux 5.4.61", ("BSP uImage + sunxi.dtb", "8821cu.ko Wi-Fi module"), LIME, 1),
                Part("p1 FAT16", ("boot-resource, 35.3 MB", "All live files identical"), BOOT, 1, tag="96.7%"),
                Part("p2 / p3 env", ("U-Boot env and redund", "1 MiB ×2 · CRC32"), BOOT, 1),
                Part(
                    "p4 boot.img", (f"Android boot.img (inactive), 36.0{NBSP}MB", "Never booted"), BOOT, 1, unused=True, tag="built"
                ),
                Part(
                    "p5 HiFi4 DSP0",
                    (f"dsp0.elf (261,240 B), 1{NBSP}MiB FreeRTOS", "Audio on CPU"),
                    BOOT,
                    1,
                    unused=True,
                ),
            ),
        ),
        Layer(
            "L1",
            "Secure world and bootloader",
            "TOC1 @ LBA 24,576 and 32,800 · 1.34 MB ×2",
            (
                Part("U-Boot 2023, 2025", ("Primary 2023 + backup 2025", "4 stock DTBs + control FDT"), BOOT, 1),
                Part("OP-TEE carrier", ("optee.bin (300,248 B)", "0 diffs · PSCI SMP and reboot"), BOOT, 1),
                Part("TOC1 packages (×2)", ("sunxi-package*.bin", "Primary and backup · 0 diffs"), BOOT, 1),
                Part(
                    "OP-TEE standby", ("standby.bin (8,400 B)", "16-KiB SRAM · deep sleep idle"), BOOT, 1, unused=True
                ),
            ),
        ),
        Layer(
            "L0",
            "eMMC reserved prefix and SPL",
            "LBA 0..73,727 · 36 MiB",
            (
                Part(
                    "boot0 SPL (primary and backup)",
                    ("Primary @ LBA 16 · backup @ LBA 256", "Allwinner T113-S3 DRAM + eMMC init"),
                    BOOT,
                    1,
                ),
                Part("reserved-gpt.bin", ("MBR + primary GPT + sdmmc_arg", "20-MiB GPT mirror (LBA 40,960)"), BOOT, 1),
            ),
        ),
    ]


PAD, NAME, BODY, LEAD = 13, 15, 13, 17.5


def part_lines(part: Part, w: float) -> tuple[list[str], list[str]]:
    """Wrapped name and body for a cell of width w. Text stays on the matched share."""
    room = w * part.done / 100 - 2 * PAD
    name = wrap(part.name, BOLD, NAME, room - (10 + 8 * len(part.tag) if part.done == 100 else 0))
    return name, [piece for line in part.lines for piece in wrap(line, TEXT, BODY, room)]


def cell_height(part: Part, w: float) -> float:
    name, body = part_lines(part, w)
    return 24 + (len(name) - 1) * 18 + len(body) * LEAD + (LEAD if part.unused else 0) + 13


def draw_part(c: Canvas, part: Part, x: float, y: float, w: float, h: float) -> None:
    ink = INK if part.unused else DEEP
    if part.unused:
        c.path(cut_rect(x + 0.5, y + 0.5, w - 1, h - 1, 10, "b"), METAL1, stroke=TRACE)
    elif part.done < 100:
        solid = w * part.done / 100
        c.hatch(x + solid, y, w - solid, h)
        c.rect(x, y, solid, h, part.color)
    else:
        c.path(cut_rect(x, y, w, h, 10, "b"), part.color)

    name, body = part_lines(part, w)
    ty = y + 24
    for i, line in enumerate(name):
        c.text(x + PAD, ty + i * 18, line, BOLD, NAME, ink)
    if part.done == 100:
        c.text(x + w - PAD, ty, part.tag, MONO, 13, DIM if part.unused else DEEP, anchor="end")
    ty += (len(name) - 1) * 18 + LEAD + 2
    for line in body:
        c.text(x + PAD, ty, line, TEXT, BODY, DIM if part.unused else DEEP)
        ty += LEAD
    if part.unused:
        c.text(x + PAD, ty, "Unused at runtime", BOLD, BODY, INK)
    if part.done < 100:
        left = ledger.TOTAL_FUNCTIONS - ledger.matched_functions()
        mid = x + w * part.done / 100 + w * (100 - part.done) / 200
        c.rect(mid - 34, y + h / 2 - 22, 68, 44, METAL1)
        c.text(mid, y + h / 2 - 4, f"{left:,}", BOLD, 17, INK, anchor="middle")
        c.text(mid, y + h / 2 + 13, "to match", TEXT, 13, DIM, anchor="middle")


def via(c: Canvas, top: float, bottom: float) -> None:
    """Boot path between two layers, pointing up."""
    c.rect(LEFT + 13, top + 14, 12, bottom - top - 14, GOLD)
    c.arrow(LEFT + 19, top + 1, "up", GOLD, 11)


def render() -> str:
    stack = layers()
    head, gutter, band = 132, 8, 38
    rows = []
    for layer in stack:
        usable = INNER - GAP * (len(layer.parts) - 1)
        total = sum(p.share for p in layer.parts)
        widths = [usable * p.share / total for p in layer.parts]
        rows.append((layer, widths, max(cell_height(p, w) for p, w in zip(layer.parts, widths))))
    height = head + sum(h + band + gutter for _, _, h in rows) + 92

    c = Canvas(W, height, "AD5M stock firmware stack and reconstruction progress", describe(stack))
    c.text(LEFT, 58, "AD5M stock firmware stack", DISPLAY, 32)
    c.text(
        LEFT,
        84,
        "FlashForge Adventurer 5M / 5M Pro (Allwinner T113-S3, sun8iw20). Read from the bottom up: "
        "each layer starts the one above.",
        TEXT,
        14.5,
        DIM,
    )
    key(c, LEFT, 110)

    y = head
    below: float | None = None  # lower edge of the layer drawn last
    for layer, widths, h in rows:
        top = y + band
        if below is not None:
            via(c, below, top)
        tx = LEFT + (40 if below is not None else 0)
        tx += c.text(tx, y + 27, layer.code, DISPLAY, 17) + 11
        c.text(tx, y + 27, layer.title, BOLD, 15)
        c.text(LEFT + INNER, y + 27, layer.meta, TEXT, 13, DIM, anchor="end")
        x = LEFT
        for part, w in zip(layer.parts, widths):
            draw_part(c, part, x, top, w, h)
            x += w + GAP
        below = top + h
        y = below + gutter

    base = y - gutter
    via(c, base, base + 34)
    c.rect(LEFT, base + 34, INNER, 1, TRACE)
    c.text(LEFT + 40, base + 24, "Power on: the boot ROM loads boot0", BOLD, 14, GOLD)
    c.text(
        LEFT,
        base + 58,
        "100%: every byte is identical to stock. built: made from source, bytes not compared. ReForge's Klipper 13 is a separate upgrade.",
        TEXT,
        13,
        DIM,
    )
    return c.svg()


def key(c: Canvas, x: float, y: float) -> None:
    def label(at: float, text: str) -> float:
        return at + c.text(at, y + 9, text, TEXT, 13, INK) + 26

    for i, color in enumerate((BOOT, LIME, MAGENTA, ORANGE)):
        c.rect(x + i * 9, y - 1, 9, 12, color)
    x = label(x + 44, "Rebuilt")
    c.path(cut_rect(x + 0.5, y - 0.5, 20, 11, 4, "b"), METAL1, stroke=TRACE)
    x = label(x + 28, "Rebuilt, unused at runtime")
    c.hatch(x, y - 1, 20, 12)
    x = label(x + 28, "Not matched yet")
    c.rect(x, y + 2, 20, 6, GOLD)
    label(x + 28, "Boot path")


def describe(stack: list[Layer]) -> str:
    parts = [
        f"{layer.code} {layer.title}: "
        + "; ".join(f"{p.name}, {p.done:.2f}%{', unused at runtime' if p.unused else ''}" for p in layer.parts)
        for layer in reversed(stack)
    ]
    return "Cross-section of the firmware in boot order. " + ". ".join(parts) + "."
