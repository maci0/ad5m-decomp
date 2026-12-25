"""memory-mmio-map.svg: two address axes at true scale, with each used window pulled out.

Low addresses are at the top. A wedge joins a window on the axis to its contents.
"""

from __future__ import annotations

from .kit import (
    BLUE,
    BOLD,
    BOOT,
    DEEP,
    DIM,
    DISPLAY,
    INK,
    LIME,
    METAL1,
    MONO,
    ORANGE,
    SUBSTRATE,
    TEXT,
    TRACE,
    VIOLET,
    Canvas,
    mix,
)

W, LEFT, RIGHT = 1000, 40, 960
AXIS, AXIS_W = 404, 26
MB = 1 << 20

ON_CHIP = (
    ("0x00000000", "Mask BROM", "Used", "Primary boot ROM and USB0 FEL fallback"),
    ("0x00020000", "SRAM A1", "Used", "boot0 SPL and OP-TEE standby.bin (8,400 B)"),
    ("0x00045000", "FEL scratchpad", "Debug", "BROM USB FEL scratchpad (xfel ver)"),
    ("0x00400000", "DSP0 local SRAM", "Unused", "HiFi4 IRAM / DRAM (idle on stock)"),
)

MMIO = (
    ("0x02000000", "PIO / GPIO", "pinctrl@2000000"),
    ("0x02000C00", "PWM", "Buzzer and CPU reg"),
    ("0x02001000", "CCU", "Clock Control Unit"),
    ("0x02500400", "UART1 (ttyS1)", "Eboard 230400"),
    ("0x02500C00", "UART3 (ttyS3)", "Console PG8/PG9"),
    ("0x02501400", "UART5 (ttyS5)", "Mainboard 230400"),
    ("0x03006000", "SID / eFuse", "Chip ID and keys"),
    ("0x03021000", "GIC-400", "GICD / GICC"),
    ("0x03040000", "Crypto Engine", "CE NS/S (+0x800)"),
    ("0x04022000", "SMHC2 (eMMC)", "7.8 GB eMMC"),
    ("0x04100000", "USB0 OTG", "FEL / ums gadget"),
    ("0x05000000", "DE / TCON", "LCD / TCON0"),
)

# first address, size (0 marks a load address), color (None: unused), label, name, state, note
DRAM = (
    (
        0x40008000,
        0,
        INK,
        "0x40008000",
        "Linux kernel (zImage / uImage entry)",
        "Used",
        "Stock BSP Linux 5.4.61, kernel_addr = 0x40008000",
    ),
    (
        0x41000000,
        0,
        DIM,
        "0x41000000",
        "Ramdisk load address",
        "Unused",
        "boot.img ramdisk_addr; stock boots p6 ext4 directly",
    ),
    (
        0x41900000,
        2 * MB,
        None,
        "0x41900000..41AFFFFF",
        "OP-TEE shared memory, SHM 2 MiB",
        "Unused, +2M",
        "No OP-TEE client in kernel; Forge-X reclaims +2,048 kB",
    ),
    (
        0x41B00000,
        1 * MB,
        BOOT,
        "0x41B00000..41BFFFFF",
        "OP-TEE TEE_RAM, secure world",
        "Used, keep 1M",
        "optee.bin carrier (300,248 B), REQUIRED for PSCI, reboot",
    ),
    (
        0x41C00000,
        4 * MB,
        None,
        "0x41C00000..41FFFFFF",
        "OP-TEE trusted app RAM, TA 4 MiB",
        "Unused, +4M",
        "No TAs loaded on stock; Forge-X reclaims +4,096 kB",
    ),
    (
        0x42000000,
        0x110000,
        None,
        "0x42000000..4210FFFF",
        "HiFi4 DSP0 + share, 1.06 MiB",
        "Unused, +1.1M",
        "dsp0 /memreserve/; skip boot_dsp0 to reclaim +1,088 kB",
    ),
    (
        0x43000000,
        0,
        INK,
        "0x43000000",
        "U-Boot staging (uImage and dsp0 load)",
        "Used",
        "fatload mmc 0:1 0x43000000 uImage; sunxi_flash read dsp0",
    ),
    (
        0x44864E70,
        0,
        INK,
        "0x44864E70",
        "Flattened device tree (sunxi.dtb)",
        "Used",
        "bootm 0x43000000 - 0x44864e70; Linux heap to 0x47FFFFFF",
    ),
    (
        0x48000000,
        128 * MB,
        None,
        "0x48000000..4FFFFFFF",
        "T113-S4 256 MB hardware mod",
        "+128 MB",
        "Pin-compatible T113M4020DC0 SoC swap + 256 MB boot0 SPL",
    ),
)

PERIPHERALS = (
    (
        "APB1 bus (0x40000000)",
        (
            ("0x40000000", "TIM2 / TIM3 / TIM4", "PWM and Klipper step timers"),
            ("0x40003000", "IWDG", "Independent watchdog timer"),
            ("0x40003800", "SPI2 / SPI3", "Peripheral SPI buses"),
            ("0x40004C00", "UART4 / UART5 (+0x400)", "Mainboard / TMC serial"),
            ("0x40005400", "I2C1/2 · PWR (+0x1C00)", "Sensors and power control"),
        ),
    ),
    (
        "APB2 bus (0x40010000)",
        (
            ("0x40010000", "AFIO / EXTI (+0x400)", "Pin remap and external IRQs"),
            ("0x40010800", "GPIOA .. GPIOE", "Port A to E banks (+0x400 each)"),
            ("0x40012C00", "TIM1 / SPI1 (+0x400)", "Advanced PWM and SPI1"),
            ("0x40013800", "USART1", "Primary host UART link"),
        ),
    ),
    (
        "AHB bus (0x40020000)",
        (
            ("0x40020000", "DMA1 / DMA2 (+0x400)", "UART and ADC DMA channels"),
            ("0x40020800", "ADC1 / ADC2 (+0x400)", "Thermistors and load cell"),
            ("0x40021000", "RCC", "Reset and Clock Control"),
            ("0x40022000", "FLASH", "Flash controller, wait states"),
        ),
    ),
)

PPB = (
    ("0xE0001000", "DWT", "CYCCNT cycle counter (Klipper timer_read_time)"),
    ("0xE000E010", "SysTick", "24-bit system tick timer (CTRL / LOAD / VAL)"),
    ("0xE000E100", "NVIC", "Nested Vectored Interrupt Controller"),
    ("0xE000ED00", "SCB / VTOR", "System Control Block, Vector Table Offset"),
    ("0xE000ED88", "CPACR", "Cortex-M4F FPU coprocessor access control"),
)


def render() -> str:
    c = Canvas(W, 1514, "AD5M memory and MMIO map for the Allwinner T113-S3 and Nationstech N32G455", DESC)
    c.text(LEFT, 58, "Memory and MMIO map", DISPLAY, 32)
    c.text(
        LEFT,
        84,
        "Physical addresses verified from kernel.dts, OP-TEE, Forge-X Extra RAM, the T113-S4 256 MB mod "
        "and n32g45x_regs.h.",
        TEXT,
        14.5,
        DIM,
    )
    host(c, 124)
    mcu(c, 874)
    c.text(
        LEFT,
        c.h - 42,
        "Sources: br-external/board/ad5m/stock/kernel.dts, docs/board-notes/forge-x-overclock-and-ram-" "mods.md,",
        TEXT,
        13,
        DIM,
    )
    c.text(
        LEFT,
        c.h - 24,
        "docs/board-notes/t113-s4-256mb-ram-upgrade.md, lab/mcu-rebrew/src/mcu/n32g45x_regs.h",
        TEXT,
        13,
        DIM,
    )
    return c.svg()


def section(c: Canvas, y: float, name: str, about: str) -> None:
    c.rect(LEFT, y - 26, RIGHT - LEFT, 1, TRACE)
    c.text(LEFT, y, name, BOLD, 18)
    c.text(RIGHT, y, about, TEXT, 13, DIM, anchor="end")


def wedge(c: Canvas, x0: float, a0: float, a1: float, x1: float, b0: float, b1: float) -> None:
    c.path(f"M{x0:g} {a0:.2f}L{x1:g} {b0:.2f}V{b1:.2f}L{x0:g} {a1:.2f}Z", mix(METAL1, SUBSTRATE, 0.1), stroke=TRACE)


def bracket(c: Canvas, x: float, top: float, bottom: float, color: str, turn: int) -> None:
    """Edge of a window: a hairline whose ends turn toward the listed contents."""
    c.path(f"M{x + 6 * turn:g} {top:g}H{x:g}V{bottom:g}H{x + 6 * turn:g}", stroke=color, sw=1.5)


def head(c: Canvas, x: float, y: float, right: float, name: str, span: str) -> None:
    c.text(x, y, name, BOLD, 15)
    c.text(right, y, span, MONO, 13, DIM, anchor="end")


def host(c: Canvas, y: float) -> None:
    section(c, y, "Allwinner T113-S3 (sun8iw20)", "Dual ARM Cortex-A7 + Cadence HiFi4 DSP0 · 32-bit physical space")
    top, h, end = y + 64, 622, 0x50000000

    def at(address: int) -> float:
        return top + h * address / end

    edge = 380
    chip_top, chip_bottom, io_top, io_bottom = top, top + 200, top + 220, top + 520
    wedge(c, AXIS, at(0), at(0x500000), edge, chip_top, chip_bottom)
    wedge(c, AXIS, at(0x02000000), at(0x07090320), edge, io_top, io_bottom)
    zoom, zoom_w = 474, 38
    wedge(c, AXIS + AXIS_W, at(0x40000000), at(end), zoom, top, top + h)
    c.rect(AXIS, top, AXIS_W, h, METAL1, stroke=TRACE)
    c.rect(AXIS, at(0), AXIS_W, at(0x500000) - at(0), BOOT)
    c.rect(AXIS, at(0x02000000), AXIS_W, at(0x07090320) - at(0x02000000), BLUE)
    c.rect(AXIS, at(0x40000000), AXIS_W, at(0x48000000) - at(0x40000000), LIME)
    c.text(AXIS + AXIS_W / 2, top - 8, "0x00000000", MONO, 13, DIM, anchor="middle")
    c.text(AXIS + AXIS_W / 2, top + h + 18, "0x4FFFFFFF", MONO, 13, DIM, anchor="middle")

    bracket(c, edge, chip_top, chip_bottom, BOOT, -1)
    right = edge - 16
    head(c, LEFT, top + 13, right, "On-chip BROM and SRAM", "..0x004FFFFF")
    ry = top + 40
    for address, name, state, note in ON_CHIP:
        c.text(LEFT, ry, address, MONO, 13, BOOT)
        c.text(LEFT + 86, ry, name, BOLD, 13.5)
        c.text(right, ry, state, BOLD if state == "Used" else TEXT, 13, INK if state == "Used" else DIM, anchor="end")
        c.text(LEFT, ry + 17, note, TEXT, 13, DIM, limit=right - LEFT)
        ry += 42

    bracket(c, edge, io_top, io_bottom, BLUE, -1)
    head(c, LEFT, io_top + 16, right, "MMIO peripherals", "..0x07090320")
    ry = io_top + 42
    for address, name, note in MMIO:
        c.text(LEFT, ry, address, MONO, 13, BLUE)
        c.text(LEFT + 86, ry, name, BOLD, 13.5)
        c.text(LEFT + 196, ry, note, TEXT, 13, DIM, limit=right - LEFT - 190)
        ry += 21.6
    c.lines(
        LEFT,
        io_bottom + 44,
        "Both axes are to scale. Empty stretches of the axis are address space this map does " "not cover.",
        310,
        TEXT,
        13,
        DIM,
    )

    dram(c, zoom, top, zoom_w, h)


def dram(c: Canvas, x: float, top: float, w: float, h: float) -> None:
    base, size = 0x40000000, 256 * MB

    def at(address: int) -> float:
        return top + h * (address - base) / size

    c.rect(x, top, w, h / 2, LIME)
    c.rect(x + 0.5, top + h / 2 + 0.5, w - 1, h / 2 - 1, METAL1, stroke=DIM, dash="5 4")
    labels, name_x, pitch = [], x + w + 60, 66.5
    for i, (start, length, color, *_rest) in enumerate(DRAM):
        if length and start < 0x48000000:
            c.rect(x, at(start), w, h * length / size, METAL1)
            if color:
                c.rect(x, at(start), w, h * length / size, color)
        source = at(start + length // 2) if start < 0x48000000 else top + h * 0.93
        labels.append((source, top + 6 + i * pitch, start))
    head(c, name_x, top - 24, RIGHT, "DDR3, 128 MB (mod: 256)", "0x40000000 .. 0x4FFFFFFF")
    for i, ((source, y, start), row) in enumerate(zip(labels, DRAM)):
        _, length, color, span, name, state, note = row
        track = x + w + 49 - i * 5.2
        if start < 0x48000000 and not length:
            c.rect(x, source - 0.75, w, 1.5, DEEP)
        c.line((x + w, source), (track, source), (track, y - 5 + 6), (name_x - 6, y - 5 + 6), stroke=DIM)
        used = state.startswith("Used")
        c.text(name_x, y + 6, name, BOLD, 14, INK)
        c.text(RIGHT, y + 6, state, BOLD if used else TEXT, 13, INK if used else DIM, anchor="end")
        c.text(name_x, y + 23, span, MONO, 13, LIME if color == INK else BOOT if color == BOOT else DIM)
        c.text(name_x, y + 39.5, note, TEXT, 13, DIM, limit=RIGHT - name_x)
    c.text(RIGHT, top + h + 18, "Forge-X can reclaim +7,232 kB of the unused regions", BOLD, 14, INK, anchor="end")


def table(c: Canvas, x: float, y: float, rows, color: str, name_w: float) -> float:
    for address, name, note in rows:
        c.text(x, y, address, MONO, 13, color)
        c.text(x + 86, y, name, BOLD, 13.5)
        c.text(x + 86 + name_w, y, note, TEXT, 13, DIM, limit=RIGHT - x - 86 - name_w)
        y += 20
    return y


def mcu(c: Canvas, y: float) -> None:
    section(c, y, "Nationstech N32G455 (×2)", "ARM Cortex-M4F · mainboard (ttyS5) and extruder board (ttyS1)")
    top, h = y + 46, 500

    def at(address: int) -> float:
        return top + h * address / (1 << 32)

    edge, right, x = 380, 364, 484
    flash_top, flash_bottom, sram_top, sram_bottom = top, top + 288, top + 310, top + 402
    io_top, io_bottom, ppb_top, ppb_bottom = top, top + 376, top + 396, top + 520
    wedge(c, AXIS, at(0x08000000), at(0x08000000) + 2, edge, flash_top, flash_bottom)
    wedge(c, AXIS, at(0x20000000), at(0x20000000) + 2, edge, sram_top, sram_bottom)
    wedge(c, AXIS + AXIS_W, at(0x40000000), at(0x40000000) + 2, x - 16, io_top, io_bottom)
    wedge(c, AXIS + AXIS_W, at(0xE0000000), at(0xE0000000) + 2, x - 16, ppb_top, ppb_bottom)
    c.rect(AXIS, top, AXIS_W, h, METAL1, stroke=TRACE)
    for address, color in ((0x08000000, ORANGE), (0x20000000, LIME), (0x40000000, BLUE), (0xE0000000, VIOLET)):
        c.rect(AXIS, at(address), AXIS_W, 2, color)
    c.text(AXIS + AXIS_W / 2, top - 8, "0x00000000", MONO, 13, DIM, anchor="middle")
    c.text(AXIS + AXIS_W / 2, top + h + 18, "0xFFFFFFFF", MONO, 13, DIM, anchor="middle")

    bracket(c, edge, flash_top, flash_bottom, ORANGE, -1)
    bracket(c, edge, sram_top, sram_bottom, LIME, -1)
    bracket(c, x - 16, io_top, io_bottom, BLUE, 1)
    bracket(c, x - 16, ppb_top, ppb_bottom, VIOLET, 1)

    head(c, LEFT, top + 13, right, "Internal flash, 512 KiB", "..0x0807FFFF")
    flash_strip(c, top + 26, right, ((0, 38_812, ORANGE),))
    c.text(LEFT, top + 58, "Mainboard (ttyS5, ROM ISP)", BOLD, 13.5)
    c.text(right, top + 58, "VTOR = 0x08000000", TEXT, 13, DIM, anchor="end")
    c.text(LEFT, top + 76, "0x08000000..0x0800979B", MONO, 13, ORANGE)
    c.text(LEFT, top + 93, "Mainboard-20230831.bin (37.9 KiB)", TEXT, 13, DIM)
    c.text(LEFT, top + 110, "Direct boot (no custom IAP), Klipper v0.11, 100% 1:1", TEXT, 13, DIM)
    e = top + 136
    flash_strip(c, e, right, ((0, 65_536, mix(BOOT, SUBSTRATE, 0.42)), (0, 9_356, BOOT), (65_536, 33_608, ORANGE)))
    c.text(LEFT, e + 32, "Extruder board (ttyS1, 64-KiB IAP)", BOLD, 13.5)
    c.text(LEFT, e + 50, "0x08000000..0x0800FFFF", MONO, 13, BOOT)
    c.text(LEFT, e + 67, "64-KiB IAP (63/63 C 100% + GCC drop-in)", TEXT, 13, DIM)
    c.text(LEFT, e + 87, "0x08010000..0x08018347", MONO, 13, ORANGE)
    c.text(LEFT, e + 121, "App VTOR = 0x08010000", TEXT, 13, DIM)
    c.text(LEFT, e + 104, "Eboard-20231012.hex (32.8 KiB, 100%)", TEXT, 13, DIM)

    s = sram_top + 16
    head(c, LEFT, s, right, "Internal SRAM, 128 KiB", "..0x20020000")
    c.text(LEFT, s + 21, "0x20000000", MONO, 13, LIME)
    c.text(LEFT + 86, s + 21, ".data / .bss / Klipper heap / DMA", TEXT, 13, DIM)
    c.text(LEFT, s + 41, "0x20020000", MONO, 13, LIME)
    c.text(LEFT + 86, s + 41, "MSP. Vector table word[0] sets the", TEXT, 13, DIM)
    c.text(LEFT + 86, s + 58, "initial SP here (top of 128-KiB SRAM)", TEXT, 13, DIM)

    head(c, x, top + 13, RIGHT, "Peripherals", "0x40000000 .. 0x40024000")
    ry = top + 37
    for group, rows in PERIPHERALS:
        c.text(x, ry, group, TEXT, 13, INK)
        ry = table(c, x, ry + 20, rows, BLUE, 170) + 7
    p = ppb_top + 16
    head(c, x, p, RIGHT, "Cortex-M4 private bus (PPB)", "0xE0000000 .. 0xE00FFFFF")
    table(c, x, p + 24, PPB, VIOLET, 84)


def flash_strip(c: Canvas, y: float, right: float, parts) -> None:
    full = right - LEFT
    c.rect(LEFT + 0.5, y + 0.5, full - 1, 13, METAL1, stroke=TRACE)
    for start, size, color in parts:
        c.rect(LEFT + full * start / 524_288, y, full * size / 524_288, 14, color)


DESC = (
    "Allwinner T113-S3: on-chip ROM and SRAM from 0x00000000, peripherals from 0x02000000, and DRAM from 0x40000000 "
    "with the kernel, OP-TEE, DSP and device tree regions. Nationstech N32G455: flash at 0x08000000, "
    "SRAM at 0x20000000, peripherals at 0x40000000 and the private peripheral bus at 0xE0000000."
)
