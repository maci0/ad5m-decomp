"""debug-and-recovery-flow.svg: how the three chips connect, the unbrick path for each
one, and the ports those paths use. One lane per chip, read downward.
"""

from __future__ import annotations

from dataclasses import dataclass

from .kit import (
    BOLD,
    DEEP,
    DIM,
    DISPLAY,
    GOLD,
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
    cut_rect,
)

W, LEFT, INNER = 1000, 40, 920
LANE, GUTTER = 286, 31
CHIP_W, CHIP_H = 206, 66


@dataclass(frozen=True)
class Step:
    question: str
    action: str
    after: str = "No"  # word on the trace to the next step


@dataclass(frozen=True)
class Port:
    name: str
    spec: str
    facts: tuple[str, ...]


@dataclass(frozen=True)
class Lane:
    chip: str
    about: str
    role: str
    color: str
    link: str
    steps: tuple[Step, ...]
    ports: tuple[Port, ...]


SWD_PINS = ("Pins: PA13 (SWDIO), PA14 (SWCLK)", "Pins: NRST, GND (3.3V logic)")

LANES = (
    Lane(
        "Allwinner T113-S3",
        "Dual Cortex-A7 · eMMC 7.8 GB",
        "Host Linux / U-Boot / BROM",
        LIME,
        "UART3 / FEL",
        (
            Step("Linux boots?", "USB OTA or dd partition"),
            Step("U-Boot shell?", "Run ums 0 mmc 0 over USB"),
            Step("Dead boot0?", "Short eMMC CLK to GND, then xfel"),
        ),
        (
            Port(
                "UART3 serial console",
                "115200 8N1 · 3.3V",
                (
                    "ttyS3 (PG8/PG9), 3.3V TTL only (UART0 off)",
                    "boot0 key '2' enters BROM FEL",
                    "U-Boot bootdelay=3",
                    "Live Linux root shell: diagnostics, recovery",
                ),
            ),
            Port(
                "USB FEL mode",
                "sunxi-fel / xfel",
                (
                    "Trigger: short eMMC CLK/CMD to GND on boot",
                    "BROM falls back to USB FEL (VID 1f3a:efe8)",
                    "Loads SPL + U-Boot to RAM without eMMC",
                ),
            ),
            Port(
                "U-Boot ums and USB OTA",
                "ums 0 mmc 0",
                (
                    "Exposes the full 7.8 GB eMMC as a USB drive",
                    "Write partitions or the full ad5m-stock.img",
                    "Healthy host: standard USB stick OTA update",
                ),
            ),
        ),
    ),
    Lane(
        "Mainboard N32G455",
        "Cortex-M4 · steppers / bed",
        "Steppers, heaters, endstops",
        ORANGE,
        "SWD",
        (
            Step("Host Linux up?", "nations-isp.py on /dev/ttyS5"),
            Step("ISP/GPIO dead?", "Flash 0x08000000 via SWD", "Then"),
            Step("Verify state", "Check Klippy handshake on ttyS5"),
        ),
        (
            Port(
                "UART ttyS5 ROM ISP",
                "nations-isp.py",
                (
                    "230400 8E1 via host /dev/ttyS5",
                    "Uses GPIO BOOT0 + NRST sequencing",
                    "Enters the factory N32G455 ROM bootloader",
                ),
            ),
            Port("SWD debug header", "OpenOCD / SWD", (*SWD_PINS, "Full flash read/write and live GDB debug")),
            Port(
                "Stock firmware layout",
                "0x08000000",
                (
                    "Target: Mainboard-20230831.bin (38,812 B)",
                    "Flashed directly at 0x08000000 (no IAP)",
                    "Stock Klipper v0.11 (100% 1:1 SHA-256)",
                ),
            ),
        ),
    ),
    Lane(
        "Extruder N32G455",
        "Cortex-M4 · hotend / load cell",
        "Hotend, extruder, load cell",
        ORANGE,
        "SWD",
        (
            Step("IAP alive?", "eboard-iap.py to 0x08010000"),
            Step("SWD access?", "Back up 0x08000000..FFFF", "Then"),
            Step("IAP bricked?", "SWD flash eboard_iap_64k.bin"),
        ),
        (
            Port(
                "UART ttyS1 64-KiB IAP",
                "eboard-iap.py",
                (
                    "115200 8E1 (IAP) / 230400 8N1 (app) on ttyS1",
                    "Custom 1,030 B XMODEM-1K framed protocol",
                    "Writes the app to 0x08010000 (above the IAP)",
                ),
            ),
            Port("SWD debug header", "OpenOCD / SWD", (*SWD_PINS, "Required if the 64-KiB IAP is erased or corrupt")),
        ),
    ),
)


def lane_x(i: int) -> float:
    return LEFT + i * (LANE + GUTTER)


def render() -> str:
    c = Canvas(W, 1052, "AD5M hardware debug interfaces and unbrick decision map", describe())
    c.text(LEFT, 58, "Debug ports and unbrick paths", DISPLAY, 32)
    c.text(
        LEFT,
        84,
        "FlashForge Adventurer 5M / 5M Pro: host SoC (Allwinner T113-S3) and two external MCUs " "(Nations N32G455).",
        TEXT,
        14.5,
        DIM,
    )
    topology(c, 112)

    y = 340
    c.rect(LEFT, y - 28, INNER, 1, TRACE)
    c.text(LEFT, y, "Unbrick path", BOLD, 18)
    c.text(LEFT + 120, y, "Pick the chip that is down and ask from the top.", TEXT, 14, DIM)
    for i, lane in enumerate(LANES):
        ladder(c, lane_x(i), y + 34, lane.steps)

    y += 310
    c.rect(LEFT, y - 28, INNER, 1, TRACE)
    c.text(LEFT, y, "Debug and flashing ports", BOLD, 18)
    c.text(LEFT + INNER, y, "3.3V TTL only. Never apply 5V to T113-S3 or N32G455 pins.", BOLD, 14, GOLD, anchor="end")
    for i, lane in enumerate(LANES):
        ports(c, lane_x(i), y + 32, lane)
    c.text(LEFT, c.h - 24, "Procedures: docs/FLASHING-AND-RECOVERY.md", TEXT, 13, DIM)
    return c.svg()


def topology(c: Canvas, y: float) -> None:
    bar, chips = 38, y + 38 + 42
    c.rect(LEFT + 0.5, y + 0.5, INNER - 1, bar - 1, METAL1, stroke=TRACE)
    c.text(LEFT + 16, y + 24, "Host PC / lab bench", BOLD, 15)
    c.text(LEFT + INNER - 16, y + 24, "USB · 3.3V UART · SWD probe", TEXT, 13, DIM, anchor="end")
    for i, lane in enumerate(LANES):
        x = lane_x(i)
        c.line((x + 24, y + bar), (x + 24, chips - 6), stroke=DIM, sw=2)
        c.arrow(x + 24, chips - 5, "down", DIM, 6)
        c.text(x + 38, y + bar + 25, lane.link, BOLD, 13, INK)
        chip(c, x, chips, lane)
    a, b = lane_x(0) + CHIP_W + 5, lane_x(1) - 5
    mid = chips + 26
    c.line((a, mid), (b - 8, mid), stroke=ORANGE, sw=2.5)
    c.arrow(b, mid, "right", ORANGE, 6)
    c.text((a + b) / 2 - 2, mid - 9, "ttyS5 · 230400", TEXT, 13, INK, anchor="middle")
    low, run, end = chips + 50, chips + CHIP_H + 17, lane_x(2) - 5
    c.line(
        (a, low),
        (a + 14, low),
        (a + 14 + run - low, run),
        (end - 24 - run + low, run),
        (end - 24, low),
        (end - 8, low),
        stroke=ORANGE,
        sw=2.5,
    )
    c.arrow(end, low, "right", ORANGE, 6)
    c.text(lane_x(1) + CHIP_W / 2, run + 17, "ttyS1 · 230400 · toolhead umbilical", TEXT, 13, INK, anchor="middle")


def chip(c: Canvas, x: float, y: float, lane: Lane) -> None:
    for k in range(4):
        c.rect(x - 5, y + 9 + k * 13, 5, 7, DIM)
        c.rect(x + CHIP_W, y + 9 + k * 13, 5, 7, DIM)
    c.path(cut_rect(x, y, CHIP_W, CHIP_H, 10), lane.color)
    c.text(x + 13, y + 29, lane.chip, BOLD, 17, DEEP)
    c.text(x + 13, y + 49, lane.about, TEXT, 13, DEEP, limit=CHIP_W - 18)


def ladder(c: Canvas, x: float, y: float, steps: tuple[Step, ...]) -> None:
    pitch, spine = 82, x + 9
    last = y + pitch * (len(steps) - 1) + 35
    c.line((spine, y), (spine, last - 6), (spine + 6, last), (x + 22, last), stroke=GOLD, sw=2.5)
    for i, step in enumerate(steps):
        at = y + i * pitch
        c.path(f"M{spine:g} {at - 9:g}l9 9l-9 9l-9 -9z", SUBSTRATE, stroke=GOLD, sw=2.5)
        c.text(x + 30, at + 5, step.question, BOLD, 15.5)
        plate = at + 18
        if i < len(steps) - 1:
            c.line((spine, plate + 17), (x + 22, plate + 17), stroke=GOLD, sw=2.5)
            c.text(x + 30, plate + 50, step.after, TEXT, 13, DIM)
        c.arrow(x + 28, plate + 17, "right", GOLD, 6)
        c.path(cut_rect(x + 29, plate, LANE - 29, 34, 8, "c"), METAL2)
        tx = x + 38
        if step.question.endswith("?"):
            tx += c.text(tx, plate + 22, "Yes", BOLD, 13, GOLD) + 7
        c.text(tx, plate + 22, step.action, TEXT, 13, limit=x + LANE - 7 - tx)


def ports(c: Canvas, x: float, y: float, lane: Lane) -> None:
    c.text(x, y, lane.chip, BOLD, 15, lane.color)
    c.text(x, y + 18, lane.role, TEXT, 13, DIM)
    y += 50
    for port in lane.ports:
        c.rect(x, y - 19, LANE, 1, TRACE)
        c.text(x, y, port.name, BOLD, 14)
        c.text(x + LANE, y, port.spec, MONO, 13, DIM, anchor="end")
        y += 19
        for fact in port.facts:
            y = c.lines(x, y, fact, LANE, TEXT, 13, DIM)
        y += 15
    if lane is LANES[2]:
        c.path(cut_rect(x, y - 14, LANE, 104, 8, "c"), METAL2)
        c.text(x + 12, y + 7, "Back up the IAP before any erase", BOLD, 14)
        c.lines(
            x + 12,
            y + 26,
            "Dump 0x08000000..FFFF via SWD first. To restore: factory 64-KiB IAP, 1:1 SHA-256 "
            "(ARMCC 5.06u6, 9,356/9,356 B, 0 diffs), or clean-room GCC 64 KiB.",
            LANE - 24,
            TEXT,
            13,
            DIM,
        )


def describe() -> str:
    lanes = [
        f"{lane.chip}: " + " ".join(f"{s.question.rstrip('?')}? {s.action}." for s in lane.steps) for lane in LANES
    ]
    return "Recovery decisions for each chip. " + " ".join(lanes)
