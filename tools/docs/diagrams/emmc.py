"""emmc-partition-map.svg: the disk at true scale, enlarged twice, plus the MCU flash.

Each strip is linear in bytes. The wedge between two strips shows which part of the
upper one is enlarged below.
"""

from __future__ import annotations

from .kit import (
    BOLD,
    BOOT,
    DEEP,
    DIM,
    DISPLAY,
    INK,
    LIME,
    METAL1,
    METAL2,
    MONO,
    ORANGE,
    SUBSTRATE,
    TEXT,
    TRACE,
    Canvas,
    mix,
)

W, LEFT, INNER = 1000, 40, 920
SECTORS = 15_269_888
HEAD_SECTORS = 219_148  # reserved prefix and p1..p5
RESERVED = 73_728
MCU_FLASH = 512 * 1024

FALLBACK = mix(BOOT, SUBSTRATE, 0.42)
DATA = mix(LIME, SUBSTRATE, 0.16)

# name, first LBA, sectors, color; None marks a part the printer never uses
HEAD_PARTS = (
    ("reserved", 0, 73_728, BOOT),
    ("p1", 73_728, 68_876, mix(BOOT, "#ffffff", 0.22)),
    ("p2", 142_604, 2_048, BOOT),
    ("p3", 144_652, 2_048, mix(BOOT, "#ffffff", 0.22)),
    ("p4", 146_700, 70_400, None),
    ("p5", 217_100, 2_048, None),
)


def strip(c: Canvas, y: float, h: float, parts, total: int) -> None:
    for _, start, size, color in parts:
        x, w = LEFT + INNER * start / total, INNER * size / total
        if color is None:
            c.rect(x + 0.5, y + 0.5, max(w - 1.5, 0.5), h - 1, METAL1, stroke=TRACE)
        else:
            c.rect(x, y, max(w - 1, 0.6) if total == HEAD_SECTORS else w, h, color)


def wedge(c: Canvas, x0: float, x1: float, top: float, flare: float, bottom: float, note: str) -> None:
    right = LEFT + INNER
    c.path(f"M{LEFT} {top:g}H{x1:.2f}V{flare:g}L{right} {bottom:g}H{LEFT}Z", mix(METAL1, SUBSTRATE, 0.35), stroke=TRACE)
    c.text(LEFT + 16, bottom - 14, note, BOLD, 14, INK)


def block(c: Canvas, x: float, y: float, rows, ink: str, dim: str | None = None, lead: float = 17.5) -> None:
    """Name in bold, then plain rows."""
    c.text(x, y, rows[0], BOLD, 16, ink)
    for i, row in enumerate(rows[1:], 1):
        c.text(x, y + 3 + i * lead, row, TEXT, 13, dim or ink)


def render() -> str:
    c = Canvas(W, 1184, "AD5M 7.8 GB eMMC partitions and external N32G455 MCU flash layout", DESC)
    c.text(LEFT, 58, "eMMC and MCU flash layout", DISPLAY, 32)
    c.text(
        LEFT,
        84,
        "7.8 GB eMMC: 7,818,182,656 B, 15,269,888 sectors of 512 B, 7,456 MiB, GPT + mirror. "
        "Every strip is to scale.",
        TEXT,
        14.5,
        DIM,
    )
    key(c, LEFT, 110)

    # Whole disk
    y, h = 176, 118
    c.text(LEFT, y - 12, "LBA 0", MONO, 13, DIM)
    c.text(
        LEFT + 72,
        y - 12,
        "Whole disk, ad5m-stock.img (sparse, 7.8 GB): assembled rootless, verified by "
        "build-stock-disk-image.py --verify",
        TEXT,
        13,
        DIM,
    )
    c.text(LEFT + INNER, y - 12, "LBA 15,269,887", MONO, 13, DIM, anchor="end")
    for name, start, size, color in HEAD_PARTS:
        c.rect(LEFT + INNER * start / SECTORS, y, INNER * size / SECTORS, h, color or METAL2)
    x6, x7 = LEFT + INNER * 219_148 / SECTORS, LEFT + INNER * 2_840_588 / SECTORS
    c.rect(x6 + 1, y, x7 - x6 - 2, h, LIME)
    c.rect(x7, y, LEFT + INNER - x7 - 3, h, DATA)
    c.rect(LEFT + INNER - 2, y, 2, h, FALLBACK)
    ty = y + 25
    block(c, x6 + 12, ty, ("p6 rootfs", "1.34 GB, 17.2%, ext4", "1,342,177,280 B", "LBA 219,148 ..", "2,840,587"), DEEP)
    block(
        c,
        x7 + 16,
        ty,
        (
            "p7 UDISK",
            "6.36 GB (6,363,784,704 B), 81.4% of the disk, ext4",
            "LBA 2,840,588 .. 15,269,854",
            "Mounted at /data/: printer configs, user G-code, logs and OTA staging",
        ),
        DEEP,
    )
    bottom = y + h
    c.text(x6 + 12, bottom + 31, "p6: stock-ABI Buildroot OS, Klipper v0.11,", TEXT, 13, DIM)
    c.text(x6 + 12, bottom + 48, "ad5m-tools and /opt/PROGRAM/firmwareExe", TEXT, 13, DIM)
    c.line((LEFT + INNER - 1, bottom), (LEFT + INNER - 1, bottom + 18), (LEFT + INNER - 9, bottom + 26))
    c.text(
        LEFT + INNER - 14,
        bottom + 31,
        "Backup GPT, fallback copy: 33 sectors, 16.5 KiB (16,896 B)",
        BOLD,
        13,
        INK,
        anchor="end",
    )
    c.text(
        LEFT + INNER - 14,
        bottom + 48,
        "LBA 15,269,855 .. 15,269,887. 128-entry partition array + backup header " "with recomputed CRC32",
        TEXT,
        13,
        DIM,
        anchor="end",
    )

    # First 112 MB
    y2, h2 = bottom + 108, 132
    wedge(
        c,
        LEFT,
        x6,
        bottom + 1,
        bottom + 56,
        y2,
        f"Reserved + p1..p5: 1.4% of the disk (112 MB), enlarged {SECTORS / HEAD_SECTORS:.0f}×",
    )
    strip(c, y2, h2, HEAD_PARTS, HEAD_SECTORS)

    def at(lba: int) -> float:
        return LEFT + INNER * lba / HEAD_SECTORS

    ty = y2 + 26
    block(
        c,
        LEFT + 14,
        ty,
        ("Reserved prefix", "36 MiB (37,748,736 B)", "LBA 0 .. 73,727", "MBR/GPT, boot0, TOC1", "reserved-gpt.bin"),
        DEEP,
    )
    block(
        c,
        at(73_728) + 14,
        ty,
        (
            "p1 boot-resource, FAT16",
            "35.3 MB (35,264,512 B)",
            "LBA 73,728 .. 142,603",
            "Active uImage, sunxi.dtb, 8821cu.ko,",
            "splash logos and boot resources",
        ),
        DEEP,
    )
    block(
        c,
        at(146_700) + 14,
        ty,
        (
            "p4 boot, boot.img",
            "36.0 MB (36,044,800 B)",
            "LBA 146,700 .. 217,099",
            "Inactive Android boot.img container;",
            "never booted by stock U-Boot. Unused",
        ),
        INK,
        DIM,
    )
    bottom2 = y2 + h2
    nx, ny = at(73_728) + 14, bottom2 + 34
    mid = at(144_652)
    c.line((mid, bottom2), (mid, bottom2 + 11), (mid - 8, bottom2 + 19), (nx, bottom2 + 19))
    block(
        c,
        nx,
        ny + 6,
        (
            "p2 / p3 env and redund, raw ×2",
            "1 MiB ×2 (1,048,576 B each)",
            "LBA 142,604 .. 146,699",
            "Dual-redundant U-Boot environment, CRC32",
        ),
        INK,
        DIM,
    )
    ex, end = at(146_700) + 14, LEFT + INNER - 4
    c.line((end, bottom2), (end, bottom2 + 11), (end - 8, bottom2 + 19), (ex, bottom2 + 19))
    block(
        c,
        ex,
        ny + 6,
        (
            "p5 dsp0, Cadence HiFi4 ELF. Unused",
            "1 MiB (1,048,576 B)",
            "LBA 217,100 .. 219,147",
            "FreeRTOS (261 KB); audio runs on the CPU",
        ),
        INK,
        DIM,
    )

    # Reserved prefix
    y3, h3 = bottom2 + 168, 46
    wedge(
        c,
        LEFT,
        at(RESERVED) - 1,
        bottom2 + 1,
        bottom2 + 112,
        y3,
        f"Reserved prefix, enlarged {SECTORS / RESERVED:.0f}×",
    )
    reserved(c, y3, h3)

    mcus(c, y3 + 252)
    c.text(
        LEFT,
        c.h - 26,
        "Geometry from tools/build/build-stock-reserved-gpt.py and build-stock-disk-image.py. "
        "DISK_GUID ab6f3888-569a-4926-9668-80941dcb40bc",
        TEXT,
        13,
        DIM,
    )
    return c.svg()


def reserved(c: Canvas, y: float, h: float) -> None:
    def at(lba: float) -> float:
        return LEFT + INNER * lba / RESERVED

    c.rect(LEFT + 0.5, y + 0.5, INNER - 1, h - 1, METAL1, stroke=TRACE)
    # first LBA, sectors, color; slivers are widened to 2 units so they stay visible
    for lba, size, color in (
        (0, 34, BOOT),
        (256, 96, BOOT),
        (24_504, 1, INK),
        (24_576, 2_624, BOOT),
        (32_800, 2_624, FALLBACK),
        (40_960, 34, FALLBACK),
    ):
        c.rect(at(lba), y, max(INNER * size / RESERVED, 2), h, color)
    c.text(at(12_000), y + 28, "empty", TEXT, 13, DIM, anchor="middle")
    c.text(at(57_000), y + 28, "empty", TEXT, 13, DIM, anchor="middle")
    items = (
        (0.4, "LBA 0 .. 33", "MBR + primary GPT", ("17 KiB, reserved1=1", "128 GPT entries"), False),
        (304, "LBA 16 and 256", "boot0 SPL (×2)", ("Primary and backup", "DRAM + eMMC SPL"), False),
        (24_504, "LBA 24,504", "sdmmc_arg", ("Boot parameters", "MMC tuning, timing"), False),
        (25_900, "LBA 24,576", "TOC1 primary", ("U-Boot 2023, OP-TEE,", "standby, DTB. 1.34 MB"), False),
        (34_100, "LBA 32,800", "TOC1 backup", ("U-Boot 2025, OP-TEE,", "standby, DTB. 1.34 MB"), True),
        (41_000, "LBA 40,960", "20-MiB GPT mirror", ("17,408 B (..40,993)", "SUNXI logical offset"), True),
    )
    bottom, step = y + h, INNER / len(items)
    tracks = (0, 26, 34, 26, 18, 10)  # rows for the leader lines, chosen so none cross
    for i, ((lba, where, name, rows, fallback), track) in enumerate(zip(items, tracks)):
        x, tx = at(lba), LEFT + 1 + i * step
        if track and tx - x > 8:
            c.line(
                (x, bottom),
                (x, bottom + track - 6),
                (x + 6, bottom + track),
                (tx - 6, bottom + track),
                (tx, bottom + track + 6),
                (tx, bottom + 116),
            )
        else:
            c.line((x, bottom), (x, bottom + 34), (tx, bottom + 36), (tx, bottom + 116))
        ty = bottom + 54
        c.text(tx + 9, ty, where, MONO, 13, DIM)
        c.text(tx + 9, ty + 19, name, BOLD, 14, INK)
        for k, row in enumerate(rows):
            c.text(tx + 9, ty + 36 + k * 17, row, TEXT, 13, DIM)
        if fallback:
            c.text(tx + 9, ty + 70, "Fallback copy", BOLD, 13, BOOT)


def mcus(c: Canvas, y: float) -> None:
    def span(size: int) -> float:
        return INNER * size / MCU_FLASH

    c.rect(LEFT, y - 32, INNER, 1, TRACE)
    c.text(LEFT, y, "External N32G455 MCUs, 512 KiB flash each", BOLD, 17)
    c.text(
        LEFT + INNER,
        y,
        "Cortex-M4 · base 0x08000000 · stock Klipper v0.11 · unified #ifdef tree",
        TEXT,
        13,
        DIM,
        anchor="end",
    )

    top, h = y + 18, 58
    app = span(38_812)
    c.rect(LEFT + 0.5, top + 0.5, INNER - 1, h - 1, METAL1, stroke=TRACE)
    c.rect(LEFT, top, app, h, ORANGE)
    x = LEFT + span(65_536 + 33_608) + 16
    c.text(x, top + 24, "Mainboard N32G455", BOLD, 15)
    c.text(LEFT + INNER - 14, top + 24, "ttyS5 · 230400 8E1 ROM ISP", TEXT, 13, DIM, anchor="end")
    c.text(
        x,
        top + 43,
        "0x08000000 Mainboard-20230831.bin, 37.9 KiB (38,812 B), Klipper v0.11, no IAP. " "100% 1:1 SHA-256",
        TEXT,
        13,
        DIM,
    )

    top += h + 8
    h = 76
    c.rect(LEFT + 0.5, top + 0.5, INNER - 1, h - 1, METAL1, stroke=TRACE)
    c.rect(LEFT, top, span(65_536), h, FALLBACK)
    c.rect(LEFT, top, span(9_356), h, BOOT)
    c.rect(LEFT + span(65_536), top, span(33_608), h, ORANGE)
    c.text(LEFT + span(65_536) / 2 + 8, top + h / 2 + 5, "IAP", BOLD, 15, INK, anchor="middle")
    c.text(x, top + 24, "Extruder board N32G455", BOLD, 15)
    c.text(LEFT + INNER - 14, top + 24, "ttyS1 · 115200 8E1 IAP", TEXT, 13, DIM, anchor="end")
    c.text(x, top + 43, "0x08000000 64-KiB IAP, 9.1 KiB used. 100% 1:1 (ARMCC 5.06u6) + GCC drop-in", TEXT, 13, DIM)
    c.text(x, top + 60, "0x08010000 Eboard-20231012, 32.8 KiB. App 100% 1:1 SHA-256", TEXT, 13, DIM)
    c.text(
        LEFT,
        top + h + 20,
        "The mainboard is flashed with nations-isp.py (factory ROM bootloader) or SWD. "
        "Flash to the right of the colored areas is unused.",
        TEXT,
        13,
        DIM,
    )


def key(c: Canvas, x: float, y: float) -> None:
    for swatch, text in (
        (BOOT, "Boot"),
        (LIME, "System and data"),
        (ORANGE, "Motion control"),
        (FALLBACK, "Fallback copy"),
        (None, "Unused"),
    ):
        if swatch:
            c.rect(x, y - 1, 20, 12, swatch)
        else:
            c.rect(x + 0.5, y - 0.5, 19, 11, METAL1, stroke=TRACE)
        x += 28 + c.text(x + 28, y + 9, text, TEXT, 13) + 26


DESC = (
    "The eMMC at true scale. Reserved prefix 36 MiB with MBR, GPT, boot0 and TOC1; p1 boot-resource 35.3 MB; "
    "p2 and p3 U-Boot environment 1 MiB each; p4 boot.img 36.0 MB, unused; p5 dsp0 1 MiB, unused; "
    "p6 rootfs 1.34 GB; p7 UDISK 6.36 GB; "
    "backup GPT 33 sectors. Below: flash of the mainboard and extruder board microcontrollers."
)
