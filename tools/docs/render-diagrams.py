#!/usr/bin/env python3
"""Generate publication-quality SVG diagrams for AD5M Stock Firmware documentation.

Outputs (under docs/assets/ by default):
  - stack-architecture.svg     : AD5M Stock Firmware Stack & Reconstruction Progress (L0 -> L4)
  - emmc-partition-map.svg     : 7.8 GiB eMMC Partition & Boot Layout Map
  - debug-and-recovery-flow.svg: Hardware Debug Interfaces & Unbrick Decision Map
  - memory-mmio-map.svg        : Memory & MMIO Map

Zero external dependencies (Python 3 stdlib only). Reproducible & deterministic.
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass
from html import escape
from pathlib import Path
import sys
import xml.etree.ElementTree as ET


FONT_SANS = "system-ui, -apple-system, 'Segoe UI', Roboto, Helvetica, Arial, sans-serif"
FONT_MONO = "'JetBrains Mono', 'Fira Code', ui-monospace, SFMono-Regular, Menlo, Consolas, monospace"

# Theme palette (dark-slate card aesthetic that reads cleanly on GitHub light & dark themes)
C_BG = "#0f172a"
C_BG_BORDER = "#334155"
C_PANEL = "#162032"
C_PANEL_BORDER = "#2a3b55"
C_CARD = "#1e293b"
C_CARD_BORDER = "#334155"
C_TRACK = "#0b1220"

C_TEXT = "#f8fafc"
C_TEXT_SEC = "#cbd5e1"
C_TEXT_MUTED = "#94a3b8"

C_GREEN = "#22c55e"
C_GREEN_TXT = "#4ade80"
C_GREEN_BG = "#123524"
C_GREEN_BD = "#1f6a3c"

C_AMBER = "#f59e0b"
C_AMBER_TXT = "#fbbf24"
C_AMBER_BG = "#3b260b"
C_AMBER_BD = "#854d0e"

C_RED = "#ef4444"
C_RED_TXT = "#f87171"
C_RED_BG = "#3c1418"
C_RED_BD = "#991b1b"

C_SKY = "#38bdf8"
C_SKY_BG = "#0f2c42"
C_SKY_BD = "#0369a1"

C_INDIGO = "#818cf8"
C_INDIGO_BG = "#1e2046"
C_INDIGO_BD = "#4338ca"

C_TEAL = "#2dd4bf"
C_VIOLET = "#a78bfa"
C_PINK = "#f472b6"
C_ORANGE = "#fb923c"
C_SLATE_ACCENT = "#64748b"


def esc(text: str) -> str:
    return escape(text, quote=True)


def svg_header(width: int, height: int, title: str, defs: str = "") -> list[str]:
    return [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" '
        f'width="{width}" height="{height}" role="img" aria-label="{esc(title)}">',
        f"  <title>{esc(title)}</title>",
        "  <defs>",
        '    <linearGradient id="bgGrad" x1="0%" y1="0%" x2="100%" y2="100%">',
        f'      <stop offset="0%" stop-color="{C_BG}"/>',
        '      <stop offset="100%" stop-color="#0b1324"/>',
        "    </linearGradient>",
        '    <marker id="arrowDown" viewBox="0 0 10 10" refX="5" refY="8" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L5,9 L9,1 z" fill="{C_SLATE_ACCENT}"/>',
        "    </marker>",
        '    <marker id="arrowRight" viewBox="0 0 10 10" refX="8" refY="5" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L9,5 L1,9 z" fill="{C_SLATE_ACCENT}"/>',
        "    </marker>",
        '    <marker id="arrowRightSky" viewBox="0 0 10 10" refX="8" refY="5" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L9,5 L1,9 z" fill="{C_SKY}"/>',
        "    </marker>",
        '    <marker id="arrowRightIndigo" viewBox="0 0 10 10" refX="8" refY="5" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L9,5 L1,9 z" fill="{C_INDIGO}"/>',
        "    </marker>",
        '    <marker id="arrowRightAmber" viewBox="0 0 10 10" refX="8" refY="5" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L9,5 L1,9 z" fill="{C_AMBER}"/>',
        "    </marker>",
        '    <marker id="arrowDownAmber" viewBox="0 0 10 10" refX="5" refY="8" '
        'markerWidth="7" markerHeight="7" orient="auto">',
        f'      <path d="M1,1 L5,9 L9,1 z" fill="{C_AMBER}"/>',
        "    </marker>",
        defs,
        "  </defs>",
        f'  <rect x="1" y="1" width="{width - 2}" height="{height - 2}" rx="16" '
        f'fill="url(#bgGrad)" stroke="{C_BG_BORDER}" stroke-width="1.5"/>',
    ]


def text_el(
    x: float,
    y: float,
    text: str,
    *,
    size: int = 13,
    weight: str = "400",
    fill: str = C_TEXT,
    font: str = FONT_SANS,
    anchor: str = "start",
    letter_spacing: str | None = None,
) -> str:
    ls = f' letter-spacing="{letter_spacing}"' if letter_spacing else ""
    return (
        f'  <text x="{x:.1f}" y="{y:.1f}" font-family="{font}" font-size="{size}" '
        f'font-weight="{weight}" fill="{fill}" text-anchor="{anchor}"{ls}>{esc(text)}</text>'
    )


def pill_badge(
    x: float,
    y: float,
    w: float,
    h: float,
    label: str,
    *,
    bg: str,
    border: str,
    fg: str,
    font: str = FONT_MONO,
    size: int = 11,
    weight: str = "700",
) -> list[str]:
    return [
        f'  <rect x="{x:.1f}" y="{y:.1f}" width="{w:.1f}" height="{h:.1f}" '
        f'rx="{h / 2:.1f}" fill="{bg}" stroke="{border}" stroke-width="1"/>',
        text_el(
            x + w / 2,
            y + h / 2 + size * 0.36,
            label,
            size=size,
            weight=weight,
            fill=fg,
            font=font,
            anchor="middle",
        ),
    ]


def usage_badge(
    x: float,
    y: float,
    usage: str,
    *,
    h: float = 18,
    size: float = 9.0,
) -> tuple[float, list[str]]:
    """Render a compact runtime-usage pill ('used' | 'unused' | 'backup' | 'debug').

    Returns (width, svg_elements).
    """
    u = usage.lower()
    if u == "used":
        label, bg, bd, fg, w = "USED", "#0d2e2b", "#14b8a6", C_TEAL, 44.0
    elif u == "unused":
        label, bg, bd, fg, w = "UNUSED", "#272320", "#78716c", "#d6d3d1", 56.0
    elif u == "backup":
        label, bg, bd, fg, w = "BACKUP", "#1e2046", "#4f46e5", "#a5b4fc", 56.0
    else:
        label, bg, bd, fg, w = u.upper(), "#172536", "#475569", C_TEXT_MUTED, max(46.0, len(u) * 6.5 + 14.0)
    return w, pill_badge(x, y, w, h, label, bg=bg, border=bd, fg=fg, size=size, weight="700")


# ---------------------------------------------------------------------------
# Diagram 1: Stack Architecture & Reconstruction Progress (L0 -> L4)
# ---------------------------------------------------------------------------


@dataclass(frozen=True)
class StackCard:
    title: str
    line1: str
    line2: str
    pct: float
    pct_label: str
    status: str  # "done" | "wip" | "todo"
    usage: str = "used"  # "used" | "unused"
    weight: float = 1.0


@dataclass(frozen=True)
class StackLayer:
    code: str
    title: str
    meta: str
    cards: tuple[StackCard, ...]


def status_colors(status: str) -> tuple[str, str, str, str]:
    """Return (bar_fill, text_fg, pill_bg, pill_border)."""
    if status == "done":
        return (C_GREEN, C_GREEN_TXT, C_GREEN_BG, C_GREEN_BD)
    if status == "wip":
        return (C_AMBER, C_AMBER_TXT, C_AMBER_BG, C_AMBER_BD)
    return (C_RED, C_RED_TXT, C_RED_BG, C_RED_BD)


def render_stack_architecture() -> str:
    W, H = 1280, 1296
    out = svg_header(
        W,
        H,
        "AD5M Stock Firmware Stack and From-Scratch Reconstruction Progress (L0 to L4)",
    )

    # Header
    out.append(
        text_el(
            40,
            46,
            "AD5M Stock Firmware Stack & Reconstruction",
            size=23,
            weight="700",
            fill=C_TEXT,
        )
    )
    out.append(
        text_el(
            40,
            71,
            "FlashForge Adventurer 5M / 5M Pro (Allwinner T113-S3 · sun8iw20) — Boot & Execution Stack (L0 → L4)",
            size=13,
            fill=C_TEXT_MUTED,
        )
    )

    # Legend (top-right, generous clearance from title): Rebuild Status | Runtime Usage
    status_legend = [
        (728, C_GREEN, C_GREEN_TXT, C_GREEN_BG, C_GREEN_BD, "100% Rebuilt", 112),
        (848, C_AMBER, C_AMBER_TXT, C_AMBER_BG, C_AMBER_BD, "In Progress", 102),
    ]
    for lx, dot_c, fg, bg, bd, label, lw in status_legend:
        out.append(
            f'  <rect x="{lx}" y="26" width="{lw}" height="28" rx="14" '
            f'fill="{bg}" stroke="{bd}" stroke-width="1"/>'
        )
        out.append(f'  <circle cx="{lx + 15}" cy="40" r="4.5" fill="{dot_c}"/>')
        out.append(
            text_el(
                lx + 26,
                44,
                label,
                size=11,
                weight="600",
                fill=fg,
            )
        )

    # Subtle divider between status and runtime-usage legends
    out.append(f'  <line x1="964" y1="28" x2="964" y2="52" stroke="{C_BG_BORDER}" stroke-width="1.2"/>')

    out.extend(
        pill_badge(
            978,
            26,
            124,
            28,
            "USED · Runtime",
            bg="#0d2e2b",
            border="#14b8a6",
            fg=C_TEAL,
            size=10.5,
            weight="600",
        )
    )
    out.extend(
        pill_badge(
            1110,
            26,
            130,
            28,
            "UNUSED · Idle",
            bg="#272320",
            border="#78716c",
            fg="#d6d3d1",
            size=10.5,
            weight="600",
        )
    )

    out.append(f'  <line x1="40" y1="88" x2="{W - 40}" y2="88" stroke="{C_CARD}" stroke-width="1.5"/>')

    layers: list[StackLayer] = [
        StackLayer(
            code="L0",
            title="Layer 0 — eMMC Reserved Prefix & SPL",
            meta="LBA 0..73,727 · 36 MiB",
            cards=(
                StackCard(
                    title="reserved-gpt.bin",
                    line1="MBR + Primary GPT + sdmmc_arg",
                    line2="20-MiB GPT mirror (LBA 40,960)",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="boot0 SPL (Primary & Backup)",
                    line1="Primary @ LBA 16 · Backup @ LBA 256",
                    line2="Allwinner T113-S3 DRAM + eMMC init",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
            ),
        ),
        StackLayer(
            code="L1",
            title="Layer 1 — Secure World & Bootloader",
            meta="TOC1 @ LBA 24,576 & 32,800 · 1.34 MiB ×2",
            cards=(
                StackCard(
                    title="U-Boot 2023 & 2025",
                    line1="Primary 2023 + Backup 2025",
                    line2="4 stock DTBs + control FDT",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="OP-TEE SRAM Standby",
                    line1="standby.bin (8,400 B)",
                    line2="16-KiB SRAM · deep sleep idle",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="unused",
                ),
                StackCard(
                    title="OP-TEE Carrier",
                    line1="optee.bin (300,248 B)",
                    line2="0 diffs · PSCI SMP & reboot",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="TOC1 Packages (×2)",
                    line1="sunxi-package*.bin",
                    line2="Primary & Backup · 0 diffs",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
            ),
        ),
        StackLayer(
            code="L2",
            title="Layer 2 — Boot Partitions, Linux Kernel & DSP Coprocessor",
            meta="eMMC Partitions p1..p5",
            cards=(
                StackCard(
                    title="p1 FAT16",
                    line1="boot-resource",
                    line2="35.3 MiB · active payloads",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="Linux 5.4.61",
                    line1="BSP uImage + sunxi.dtb",
                    line2="8821cu.ko Wi-Fi module",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="p2 / p3 env",
                    line1="U-Boot env & redund",
                    line2="1 MiB ×2 · CRC32",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="p4 boot.img",
                    line1="Android boot.img (inactive)",
                    line2="34.4 MiB · never booted",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="unused",
                ),
                StackCard(
                    title="p5 HiFi4 DSP0",
                    line1="dsp0.elf (261,240 B)",
                    line2="1 MiB FreeRTOS · audio on CPU",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="unused",
                ),
            ),
        ),
        StackLayer(
            code="L3a",
            title="Layer 3a — Stock Userspace Apps, First-Party ELF Tools & /opt/ Runtime Libs",
            meta="Linaro GCC 4.9.4 · ARMv7 Soft-Float (0x5000202)",
            cards=(
                StackCard(
                    title="firmwareExe (Qt 4.8.6 UI)",
                    line1="97.71% funcs (18,554/18,989) · 73.99% .text",
                    line2="2.63/3.56 MB .text · 809/809 TUs (1.53 MB)",
                    pct=73.99,
                    pct_label="73.99%",
                    status="wip",
                    usage="used",
                    weight=1.15,
                ),
                StackCard(
                    title="First-Party ELF Tools (×5)",
                    line1="play, serial-test, NationsCmd, ffstartup, IAPCmd",
                    line2="271/271 funcs EXACT · 5/5 binaries 100%",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                    weight=1.15,
                ),
                StackCard(
                    title="Stock /opt/ & OTA Libs (×15)",
                    line1="Qt4, tslib, OpenSSL, cURL, Boost, socketio, FFmpeg",
                    line2="x264, mencoder, mjpg, nim, zip, hostapd · 33/33",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                    weight=1.15,
                ),
            ),
        ),
        StackLayer(
            code="L3b",
            title="Layer 3b — Rootfs & Data Containers (p6 / p7)",
            meta="p6 ext4 (1.28 GiB) · p7 ext4 (6.07 GiB)",
            cards=(
                StackCard(
                    title="p6 Stock-ABI Rootfs",
                    line1="Buildroot + Klipper v0.11 + stock overlay",
                    line2="Rootless deterministic ext4 image",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                    weight=1.0,
                ),
                StackCard(
                    title="p7 UDISK & Disk Assembler",
                    line1="/data/ factory skeleton (6.07 GiB)",
                    line2="7.8 GiB sparse image + Backup GPT",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                    weight=1.0,
                ),
            ),
        ),
        StackLayer(
            code="L4",
            title="Layer 4 — External N32G455 MCUs",
            meta="Stock Klipper v0.11 · Unified #ifdef Tree · UART ttyS5 / ttyS1",
            cards=(
                StackCard(
                    title="Mainboard Klipper v0.11",
                    line1="Mainboard-20230831.bin · UART ttyS5",
                    line2="38,812/38,812 B · 1:1 SHA-256 (334/334)",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="Eboard Klipper v0.11",
                    line1="Eboard-20231012.hex · UART ttyS1",
                    line2="33,608/33,608 B · 1:1 SHA-256 (300/300)",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
                StackCard(
                    title="Eboard 64-KiB IAP",
                    line1="9,356/9,356 B · 1:1 SHA-256 (ARMCC 5.06u6)",
                    line2="63/63 C + 16/16 RT (0 diffs) + GCC drop-in",
                    pct=100.0,
                    pct_label="100%",
                    status="done",
                    usage="used",
                ),
            ),
        ),
    ]

    rail_x = 64
    panel_x = 104
    panel_w = W - panel_x - 40  # 1136
    layer_h = 172
    layer_gap = 18
    top_y = 108

    # Vertical boot-flow label centered across all 6 layers
    total_layers_h = len(layers) * layer_h + (len(layers) - 1) * layer_gap
    rail_mid_y = top_y + total_layers_h / 2
    out.append(
        f'  <text x="24" y="{rail_mid_y:.1f}" font-family="{FONT_MONO}" font-size="11" '
        f'font-weight="700" fill="{C_SLATE_ACCENT}" text-anchor="middle" letter-spacing="3" '
        f'transform="rotate(-90 24 {rail_mid_y:.1f})">BOOT &amp; EXECUTION FLOW</text>'
    )

    layer_centers: list[float] = []

    for idx, layer in enumerate(layers):
        ly = top_y + idx * (layer_h + layer_gap)
        cy = ly + layer_h / 2
        layer_centers.append(cy)

        # Layer container
        out.append(
            f'  <rect x="{panel_x}" y="{ly}" width="{panel_w}" height="{layer_h}" rx="12" '
            f'fill="{C_PANEL}" stroke="{C_PANEL_BORDER}" stroke-width="1.2"/>'
        )
        # Layer header row
        out.append(
            text_el(
                panel_x + 18,
                ly + 28,
                layer.title,
                size=14,
                weight="700",
                fill=C_TEXT,
            )
        )
        out.append(
            text_el(
                panel_x + panel_w - 18,
                ly + 27,
                layer.meta,
                size=11,
                weight="500",
                fill=C_TEXT_MUTED,
                font=FONT_MONO,
                anchor="end",
            )
        )

        # Cards row inside layer
        pad_x = 16
        card_gap = 14
        card_y = ly + 42
        card_h = layer_h - 56  # 116
        avail_w = panel_w - 2 * pad_x - card_gap * (len(layer.cards) - 1)
        total_weight = sum(c.weight for c in layer.cards)

        cx = panel_x + pad_x
        for card in layer.cards:
            cw = avail_w * (card.weight / total_weight)
            bar_c, fg_c, bg_c, bd_c = status_colors(card.status)

            # Card box (subtle warm-slate border for UNUSED components)
            card_bd = "#4b4642" if card.usage == "unused" else C_CARD_BORDER
            out.append(
                f'  <rect x="{cx:.1f}" y="{card_y}" width="{cw:.1f}" height="{card_h}" rx="9" '
                f'fill="{C_CARD}" stroke="{card_bd}" stroke-width="1"/>'
            )
            # Left status accent bar
            out.append(
                f'  <rect x="{cx:.1f}" y="{card_y + 10}" width="3.5" height="{card_h - 20}" '
                f'rx="1.75" fill="{bar_c}"/>'
            )

            # Title & completion status pill
            pill_w = 58 if len(card.pct_label) >= 6 else 48
            pill_x = cx + cw - pill_w - 11
            out.extend(
                pill_badge(
                    pill_x,
                    card_y + 11,
                    pill_w,
                    21,
                    card.pct_label,
                    bg=bg_c,
                    border=bd_c,
                    fg=fg_c,
                    size=10,
                )
            )

            # Card title (leave generous room before pill)
            title_size = 12 if cw < 230 else 13
            out.append(
                text_el(
                    cx + 14,
                    card_y + 26,
                    card.title,
                    size=title_size,
                    weight="700",
                    fill=C_TEXT,
                )
            )

            # Detail lines (compact sizing so text never overflows card borders)
            sub_size = 10 if cw < 230 else 11
            out.append(
                text_el(
                    cx + 14,
                    card_y + 50,
                    card.line1,
                    size=sub_size,
                    fill=C_TEXT_SEC,
                )
            )
            use_mono_line2 = cw >= 250 and len(card.line2) <= 44
            line2_size = 10 if use_mono_line2 else sub_size
            out.append(
                text_el(
                    cx + 14,
                    card_y + 69,
                    card.line2,
                    size=line2_size,
                    fill=C_TEXT_MUTED,
                    font=FONT_MONO if use_mono_line2 else FONT_SANS,
                )
            )

            # Bottom row: Progress bar (left) + Runtime USED/UNUSED badge (right)
            u_w_est = 56.0 if card.usage == "unused" else 44.0
            u_x = cx + cw - u_w_est - 11
            u_y = card_y + card_h - 27
            u_w, u_els = usage_badge(u_x, u_y, card.usage, h=18, size=8.5)
            out.extend(u_els)

            bar_x = cx + 14
            bar_y = u_y + 5  # vertically centered with 18px pill
            bar_w = max(40.0, u_x - bar_x - 10)
            bar_h = 8
            out.append(
                f'  <rect x="{bar_x:.1f}" y="{bar_y:.1f}" width="{bar_w:.1f}" height="{bar_h}" '
                f'rx="4" fill="{C_TRACK}"/>'
            )
            if card.pct > 0:
                fill_w = max(8.0, bar_w * (card.pct / 100.0))
                out.append(
                    f'  <rect x="{bar_x:.1f}" y="{bar_y:.1f}" width="{fill_w:.1f}" height="{bar_h}" '
                    f'rx="4" fill="{bar_c}"/>'
                )
            else:
                out.append(
                    f'  <rect x="{bar_x:.1f}" y="{bar_y:.1f}" width="{bar_w:.1f}" height="{bar_h}" '
                    f'rx="4" fill="none" stroke="{C_RED_BD}" stroke-width="1"/>'
                )

            cx += cw + card_gap

        # Left rail badge
        layer_done = all(c.status == "done" for c in layer.cards)
        badge_fill = C_GREEN_BG if layer_done else C_AMBER_BG
        badge_bd = C_GREEN_BD if layer_done else C_AMBER_BD
        badge_fg = C_GREEN_TXT if layer_done else C_AMBER_TXT
        out.append(
            f'  <circle cx="{rail_x}" cy="{cy:.1f}" r="18" '
            f'fill="{badge_fill}" stroke="{badge_bd}" stroke-width="1.5"/>'
        )
        out.append(
            text_el(
                rail_x,
                cy + 4.5,
                layer.code,
                size=12,
                weight="700",
                fill=badge_fg,
                font=FONT_MONO,
                anchor="middle",
            )
        )
        # Horizontal tick connecting rail badge to layer box
        out.append(
            f'  <line x1="{rail_x + 18}" y1="{cy:.1f}" x2="{panel_x - 2}" y2="{cy:.1f}" '
            f'stroke="#475569" stroke-width="1.5" stroke-dasharray="3 3"/>'
        )

    # Vertical arrows connecting rail badges L0 -> L1 -> L2 -> L3 -> L4
    for i in range(len(layer_centers) - 1):
        y1 = layer_centers[i] + 20
        y2 = layer_centers[i + 1] - 22
        out.append(
            f'  <line x1="{rail_x}" y1="{y1:.1f}" x2="{rail_x}" y2="{y2:.1f}" '
            f'stroke="{C_SLATE_ACCENT}" stroke-width="2" marker-end="url(#arrowDown)"/>'
        )

    # Footer
    out.append(
        text_el(
            40,
            H - 20,
            "Note: Stock AD5M MCUs run Klipper v0.11; ReForge's Klipper 13 is a separate replacement OS upgrade. "
            "UNUSED badges mark stock components idle on the printer (standby, p4 boot.img, p5 DSP0).",
            size=11,
            fill=C_TEXT_MUTED,
        )
    )
    out.append("</svg>\n")
    return "\n".join(out)


# ---------------------------------------------------------------------------
# Diagram 2: 7.8 GiB eMMC Partition & Boot Layout Map
# ---------------------------------------------------------------------------


def render_emmc_partition_map() -> str:
    W, H = 1280, 985
    out = svg_header(
        W,
        H,
        "AD5M 7.8 GiB eMMC Partition and External N32G455 MCU Firmware Layout Map",
    )

    # Title
    out.append(
        text_el(
            40,
            48,
            "7.8 GiB eMMC & External MCU Firmware Layout Map",
            size=24,
            weight="700",
            fill=C_TEXT,
        )
    )
    out.append(
        text_el(
            40,
            72,
            "Host eMMC: 7,818,182,656 B (15,269,888 × 512 B sectors · 7,456 MiB) + Dual N32G455 External MCU Flash Maps",
            size=13,
            fill=C_TEXT_MUTED,
        )
    )
    out.extend(
        pill_badge(
            W - 246,
            32,
            206,
            26,
            "512 B/sector · GPT + Mirror",
            bg=C_SKY_BG,
            border=C_SKY_BD,
            fg=C_SKY,
            size=11,
        )
    )
    out.append(f'  <line x1="40" y1="88" x2="{W - 40}" y2="88" stroke="{C_CARD}" stroke-width="1.5"/>')

    # --- Top Visual Segmented Partition Bar (readable weighted widths) ---
    bar_x = 40
    bar_y = 132
    bar_w = W - 80  # 1200
    bar_h = 66

    out.append(
        text_el(
            bar_x,
            116,
            "LOGICAL LAYOUT (WEIGHTED FOR READABILITY)",
            size=11,
            weight="700",
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            letter_spacing="1",
        )
    )
    out.append(
        text_el(
            bar_x + bar_w,
            116,
            "LBA 0  ──────────────────────────────────────────────────────────────────────────────►  LBA 15,269,887",
            size=10,
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            anchor="end",
        )
    )

    segments = [
        # (name, sub, size_txt, lba_start, width_px, fill, stroke, text_fg)
        ("Reserved", "MBR/GPT · boot0 · TOC1", "36 MiB", "0", 176, "#312e81", C_INDIGO, "#e0e7ff"),
        ("p1", "boot-resource", "35.3 MiB", "73,728", 126, "#0c4a6e", C_SKY, "#e0f2fe"),
        ("p2/p3", "env ×2", "2 MiB", "142,604", 82, "#134e4a", C_TEAL, "#ccfbf1"),
        ("p4", "boot.img", "34.4 MiB", "146,700", 112, "#3b0764", C_VIOLET, "#f3e8ff"),
        ("p5", "dsp0", "1 MiB", "217,100", 72, "#7c2d12", C_ORANGE, "#ffedd5"),
        ("p6", "rootfs (ext4)", "1.28 GiB", "219,148", 220, "#14532d", C_GREEN, "#dcfce7"),
        ("p7", "UDISK (ext4 · /data/)", "6.07 GiB", "2,840,588", 326, "#1e3a5f", "#60a5fa", "#dbeafe"),
        ("Bak GPT", "33 sec", "16.5 KiB", "15,269,855", 86, C_BG_BORDER, C_TEXT_MUTED, "#f1f5f9"),
    ]
    if sum(s[4] for s in segments) != bar_w:
        raise ValueError("eMMC segment widths must fill bar_w")

    sx = bar_x
    reserved_end_x = bar_x + segments[0][4]
    for idx, (name, sub, size_txt, lba_s, sw, fill_c, stroke_c, fg_c) in enumerate(segments):
        rx_left = 8 if idx == 0 else 0
        rx_right = 8 if idx == len(segments) - 1 else 0
        # Draw rectangle (use rounded outer ends cleanly)
        if rx_left or rx_right:
            out.append(
                f'  <rect x="{sx}" y="{bar_y}" width="{sw}" height="{bar_h}" rx="6" '
                f'fill="{fill_c}" stroke="{stroke_c}" stroke-width="1.4"/>'
            )
        else:
            out.append(
                f'  <rect x="{sx}" y="{bar_y}" width="{sw}" height="{bar_h}" '
                f'fill="{fill_c}" stroke="{stroke_c}" stroke-width="1.4"/>'
            )

        cx = sx + sw / 2
        out.append(
            text_el(
                cx,
                bar_y + 24,
                name,
                size=12 if sw >= 80 else 11,
                weight="700",
                fill=fg_c,
                anchor="middle",
            )
        )
        out.append(
            text_el(
                cx,
                bar_y + 41,
                sub,
                size=10,
                fill=C_TEXT_SEC,
                anchor="middle",
            )
        )
        out.append(
            text_el(
                cx,
                bar_y + 57,
                size_txt,
                size=10,
                weight="700",
                fill=stroke_c,
                font=FONT_MONO,
                anchor="middle",
            )
        )
        sx += sw

    # --- True-Scale Proportion Strip ---
    ts_y = bar_y + bar_h + 18
    out.append(
        text_el(
            bar_x,
            ts_y + 9,
            "TRUE BYTE SCALE:",
            size=10,
            weight="700",
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
        )
    )
    strip_x = bar_x + 122
    strip_w = bar_w - 122  # 1078
    # Actual proportions: Reserved+p1..p5 = 112 MiB (1.44%), p6 = 1280 MiB (17.17%), p7 = 6069 MiB (81.39%)
    w_boot = 18
    w_p6 = int(round(strip_w * 0.172))
    w_p7 = strip_w - w_boot - w_p6
    out.append(f'  <rect x="{strip_x}" y="{ts_y}" width="{w_boot}" height="12" rx="3" fill="{C_INDIGO}"/>')
    out.append(f'  <rect x="{strip_x + w_boot + 2}" y="{ts_y}" width="{w_p6 - 2}" height="12" rx="3" fill="{C_GREEN}"/>')
    out.append(f'  <rect x="{strip_x + w_boot + w_p6 + 2}" y="{ts_y}" width="{w_p7 - 2}" height="12" rx="3" fill="#3b82f6"/>')
    # Non-overlapping true-scale inline legend row below strip
    leg_y = ts_y + 27
    out.append(f'  <circle cx="{strip_x + 5}" cy="{leg_y - 3.5}" r="4" fill="{C_INDIGO}"/>')
    out.append(
        text_el(
            strip_x + 15,
            leg_y,
            "Reserved + p1..p5: 1.4% (112 MiB)",
            size=10,
            fill=C_INDIGO,
            font=FONT_MONO,
        )
    )
    out.append(f'  <circle cx="{strip_x + 290}" cy="{leg_y - 3.5}" r="4" fill="{C_GREEN}"/>')
    out.append(
        text_el(
            strip_x + 300,
            leg_y,
            "p6 rootfs: 17.2% (1.28 GiB)",
            size=10,
            fill=C_GREEN_TXT,
            font=FONT_MONO,
        )
    )
    out.append(f'  <circle cx="{strip_x + 545}" cy="{leg_y - 3.5}" r="4" fill="#3b82f6"/>')
    out.append(
        text_el(
            strip_x + 555,
            leg_y,
            "p7 UDISK: 81.4% (6.07 GiB)",
            size=10,
            fill="#93c5fd",
            font=FONT_MONO,
        )
    )

    # --- Zoom-in Panel: Reserved 36 MiB Boot Prefix ---
    zoom_y = 264
    zoom_h = 148
    out.append(
        f'  <rect x="{bar_x}" y="{zoom_y}" width="{bar_w}" height="{zoom_h}" rx="12" '
        f'fill="{C_PANEL}" stroke="{C_INDIGO_BD}" stroke-width="1.3"/>'
    )
    out.append(
        f'  <rect x="{bar_x + 14}" y="{zoom_y}" width="{bar_w - 28}" height="3" '
        f'rx="1.5" fill="{C_INDIGO}"/>'
    )
    out.append(
        text_el(
            bar_x + 18,
            zoom_y + 26,
            "Reserved 36 MiB Boot Prefix Breakdown (reserved-gpt.bin)",
            size=14,
            weight="700",
            fill="#e0e7ff",
        )
    )
    out.append(
        text_el(
            bar_x + bar_w - 18,
            zoom_y + 25,
            "ZOOM: LBA 0 .. 73,727  ·  37,748,736 bytes",
            size=11,
            fill=C_INDIGO,
            font=FONT_MONO,
            anchor="end",
        )
    )

    prefix_items = [
        ("LBA 0 .. 33", "MBR + Primary GPT", "17 KiB · reserved1=1", "128 GPT entries", "used"),
        ("LBA 16 & 256", "boot0 SPL (×2)", "Primary & Backup", "DRAM + eMMC SPL", "used"),
        ("LBA 24,504", "sdmmc_arg", "Boot parameters", "MMC tuning & timing", "used"),
        ("LBA 24,576", "TOC1 Primary", "U-Boot 2023 + OP-TEE", "standby + DTB · 1.34M", "used"),
        ("LBA 32,800", "TOC1 Backup", "U-Boot 2025 + OP-TEE", "standby + DTB · 1.34M", "backup"),
        ("LBA 40,960", "20-MiB GPT Mirror", "17,408 B (..40,993)", "SUNXI logical offset", "backup"),
    ]
    p_pad = 16
    p_gap = 12
    p_card_w = (bar_w - 2 * p_pad - p_gap * (len(prefix_items) - 1)) / len(prefix_items)
    p_card_y = zoom_y + 42
    p_card_h = 90
    px = bar_x + p_pad
    for lba_lbl, title, sub1, sub2, usage in prefix_items:
        out.append(
            f'  <rect x="{px:.1f}" y="{p_card_y}" width="{p_card_w:.1f}" height="{p_card_h}" rx="8" '
            f'fill="{C_CARD}" stroke="#3b4269" stroke-width="1"/>'
        )
        out.append(
            text_el(
                px + 10,
                p_card_y + 20,
                lba_lbl,
                size=10,
                weight="700",
                fill=C_INDIGO,
                font=FONT_MONO,
            )
        )
        uw_est = 44.0 if usage == "used" else 56.0
        _, u_els = usage_badge(px + p_card_w - uw_est - 8, p_card_y + 8, usage, h=16, size=8.0)
        out.extend(u_els)
        out.append(
            text_el(
                px + 10,
                p_card_y + 41,
                title,
                size=12,
                weight="700",
                fill=C_TEXT,
            )
        )
        out.append(
            text_el(
                px + 10,
                p_card_y + 59,
                sub1,
                size=10,
                fill=C_TEXT_SEC,
            )
        )
        out.append(
            text_el(
                px + 10,
                p_card_y + 75,
                sub2,
                size=9.5,
                fill=C_TEXT_MUTED,
                font=FONT_MONO,
            )
        )
        px += p_card_w + p_gap

    # --- Partition Detail Cards Grid (2 rows × 4 cols) ---
    grid_y = 438
    out.append(
        text_el(
            bar_x,
            grid_y - 8,
            "GPT PARTITIONS & WHOLE-DISK TAIL DETAILS",
            size=11,
            weight="700",
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            letter_spacing="1",
        )
    )
    # Inline runtime usage legend on the right of section header
    _, leg_used = usage_badge(bar_x + bar_w - 314, grid_y - 22, "used", h=18, size=8.5)
    _, leg_bak = usage_badge(bar_x + bar_w - 216, grid_y - 22, "backup", h=18, size=8.5)
    _, leg_un = usage_badge(bar_x + bar_w - 94, grid_y - 22, "unused", h=18, size=8.5)
    out.extend(leg_used)
    out.append(text_el(bar_x + bar_w - 265, grid_y - 10, "Active", size=10, fill=C_TEXT_MUTED))
    out.extend(leg_bak)
    out.append(text_el(bar_x + bar_w - 155, grid_y - 10, "Fallback", size=10, fill=C_TEXT_MUTED))
    out.extend(leg_un)
    out.append(text_el(bar_x + bar_w - 33, grid_y - 10, "Idle", size=10, fill=C_TEXT_MUTED))

    detail_cards = [
        (
            "p1",
            "boot-resource",
            "FAT16",
            "35.3 MiB (35,264,512 B)",
            "LBA 73,728 .. 142,603",
            "Active uImage, sunxi.dtb, 8821cu.ko,",
            "splash logos & boot resources",
            C_SKY,
            "used",
        ),
        (
            "p2/p3",
            "env & redund",
            "Raw ×2",
            "1 MiB ×2 (1,048,576 B ea)",
            "LBA 142,604 .. 146,699",
            "Dual-redundant U-Boot environment",
            "blocks protected by CRC32",
            C_TEAL,
            "used",
        ),
        (
            "p4",
            "boot",
            "boot.img",
            "34.4 MiB (36,044,800 B)",
            "LBA 146,700 .. 217,099",
            "Inactive Android boot.img container;",
            "never booted by stock U-Boot",
            C_VIOLET,
            "unused",
        ),
        (
            "p5",
            "dsp0",
            "HiFi4 ELF",
            "1 MiB (1,048,576 B)",
            "LBA 217,100 .. 219,147",
            "Cadence HiFi4 FreeRTOS (261 KB);",
            "unused at runtime (audio on CPU)",
            C_ORANGE,
            "unused",
        ),
        (
            "p6",
            "rootfs",
            "ext4",
            "1.28 GiB (1,342,177,280 B)",
            "LBA 219,148 .. 2,840,587",
            "Stock-ABI Buildroot OS, Klipper v0.11,",
            "ad5m-tools & /opt/PROGRAM/firmwareExe",
            C_GREEN,
            "used",
        ),
        (
            "p7",
            "UDISK",
            "ext4",
            "6.07 GiB (6,363,784,704 B)",
            "LBA 2,840,588 .. 15,269,854",
            "Mounted at /data/ — printer configs,",
            "user G-code, logs & OTA staging",
            "#60a5fa",
            "used",
        ),
        (
            "Tail",
            "Backup GPT",
            "33 sec",
            "16.5 KiB (16,896 B)",
            "LBA 15,269,855 .. 15,269,887",
            "Mirrors 128-entry partition array +",
            "backup header with recomputed CRC32",
            C_TEXT_MUTED,
            "backup",
        ),
        (
            "IMG",
            "ad5m-stock.img",
            "Sparse",
            "7.82 GB (7,818,182,656 B)",
            "15,269,888 sectors total",
            "Rootlessly assembled & verified via",
            "build-stock-disk-image.py --verify",
            C_AMBER,
            "used",
        ),
    ]

    cols = 4
    c_gap_x = 16
    c_gap_y = 16
    c_w = (bar_w - c_gap_x * (cols - 1)) / cols  # 288
    c_h = 152

    for i, (tag, name, fs, sz, lba, d1, d2, accent, usage) in enumerate(detail_cards):
        row = i // cols
        col = i % cols
        x = bar_x + col * (c_w + c_gap_x)
        y = grid_y + 8 + row * (c_h + c_gap_y)

        card_bd = "#4b4642" if usage == "unused" else C_CARD_BORDER
        out.append(
            f'  <rect x="{x:.1f}" y="{y:.1f}" width="{c_w:.1f}" height="{c_h}" rx="10" '
            f'fill="{C_CARD}" stroke="{card_bd}" stroke-width="1"/>'
        )
        # Top accent stripe
        out.append(
            f'  <rect x="{x + 12:.1f}" y="{y:.1f}" width="{c_w - 24:.1f}" height="3" '
            f'rx="1.5" fill="{accent}"/>'
        )
        # Tag + Name
        tag_w = max(44, len(tag) * 8 + 14)
        out.extend(
            pill_badge(
                x + 14,
                y + 14,
                tag_w,
                22,
                tag,
                bg=C_TRACK,
                border=accent,
                fg=accent,
                size=10,
            )
        )
        out.append(
            text_el(
                x + 22 + tag_w,
                y + 29,
                name,
                size=13,
                weight="700",
                fill=C_TEXT,
            )
        )
        # Filesystem badge top-right
        fs_w = max(50, len(fs) * 7 + 14)
        out.extend(
            pill_badge(
                x + c_w - fs_w - 12,
                y + 14,
                fs_w,
                22,
                fs,
                bg=C_BG,
                border=C_BG_BORDER,
                fg=C_TEXT_SEC,
                size=10,
                weight="600",
            )
        )

        # Size & LBA + Runtime usage badge on the right
        out.append(
            text_el(
                x + 14,
                y + 58,
                sz,
                size=11.5,
                weight="700",
                fill=accent,
                font=FONT_MONO,
            )
        )
        out.append(
            text_el(
                x + 14,
                y + 77,
                lba,
                size=10,
                fill=C_TEXT_MUTED,
                font=FONT_MONO,
            )
        )
        uw_est = 44.0 if usage == "used" else 56.0
        _, u_els = usage_badge(x + c_w - uw_est - 12, y + 62, usage, h=18, size=8.5)
        out.extend(u_els)

        out.append(
            f'  <line x1="{x + 14:.1f}" y1="{y + 90:.1f}" x2="{x + c_w - 14:.1f}" y2="{y + 90:.1f}" '
            f'stroke="#2a3950" stroke-width="1"/>'
        )
        out.append(text_el(x + 14, y + 111, d1, size=11, fill=C_TEXT_SEC))
        out.append(text_el(x + 14, y + 129, d2, size=11, fill=C_TEXT_SEC))

    # --- Lower Strip: External N32G455 MCU Flash Maps ---
    mcu_y = 788
    mcu_h = 154
    out.append(
        f'  <rect x="{bar_x}" y="{mcu_y}" width="{bar_w}" height="{mcu_h}" rx="12" '
        f'fill="{C_PANEL}" stroke="{C_PANEL_BORDER}" stroke-width="1.2"/>'
    )
    out.append(
        text_el(
            bar_x + 18,
            mcu_y + 25,
            "External N32G455 MCU Internal Flash Maps (Cortex-M4 · Base 0x08000000)",
            size=13.5,
            weight="700",
            fill=C_TEXT,
        )
    )
    out.append(
        text_el(
            bar_x + bar_w - 18,
            mcu_y + 24,
            "Stock Klipper v0.11 · Unified #ifdef Tree",
            size=11,
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            anchor="end",
        )
    )

    m_gap = 16
    m_w = (bar_w - 32 - m_gap) / 2  # 576
    m_y = mcu_y + 38
    m_h = 102

    # Left MCU Card: Mainboard N32G455
    mx1 = bar_x + 16
    out.append(
        f'  <rect x="{mx1:.1f}" y="{m_y}" width="{m_w:.1f}" height="{m_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_INDIGO_BD}" stroke-width="1.1"/>'
    )
    out.append(text_el(mx1 + 14, m_y + 22, "Mainboard N32G455", size=13, weight="700", fill=C_TEXT))
    _, u_mb = usage_badge(mx1 + m_w - 248, m_y + 9, "used", h=18, size=8.5)
    out.extend(u_mb)
    out.extend(
        pill_badge(
            mx1 + m_w - 196,
            m_y + 8,
            182,
            20,
            "ttyS5 · 230400 8E1 ROM ISP",
            bg=C_INDIGO_BG,
            border=C_INDIGO_BD,
            fg=C_INDIGO,
            size=9.5,
        )
    )
    # Mainboard flash bar
    fb1_x = mx1 + 14
    fb1_y = m_y + 36
    fb1_w = m_w - 28  # 548
    out.append(
        f'  <rect x="{fb1_x:.1f}" y="{fb1_y}" width="318" height="32" rx="5" '
        f'fill="#312e81" stroke="{C_INDIGO}" stroke-width="1.2"/>'
    )
    out.append(
        text_el(
            fb1_x + 159,
            fb1_y + 13,
            "0x08000000 · Mainboard-20230831.bin",
            size=10,
            weight="700",
            fill="#e0e7ff",
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        text_el(
            fb1_x + 159,
            fb1_y + 26,
            "38.8 KiB (38,812 B) · Klipper v0.11 · No IAP",
            size=9.5,
            fill=C_INDIGO,
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        f'  <rect x="{fb1_x + 322:.1f}" y="{fb1_y}" width="{fb1_w - 322:.1f}" height="32" rx="5" '
        f'fill="{C_TRACK}" stroke="{C_BG_BORDER}" stroke-width="1" stroke-dasharray="3 3"/>'
    )
    out.append(
        text_el(
            fb1_x + 322 + (fb1_w - 322) / 2,
            fb1_y + 20,
            "Unused Flash (to 512 KiB)",
            size=9.5,
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        text_el(
            mx1 + 14,
            m_y + 88,
            "Flashed via nations-isp.py (factory ROM bootloader) or SWD · 100% 1:1 SHA-256",
            size=10.5,
            fill=C_TEXT_SEC,
        )
    )

    # Right MCU Card: Extruder Board N32G455
    mx2 = mx1 + m_w + m_gap
    out.append(
        f'  <rect x="{mx2:.1f}" y="{m_y}" width="{m_w:.1f}" height="{m_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_GREEN_BD}" stroke-width="1.1"/>'
    )
    out.append(text_el(mx2 + 14, m_y + 22, "Extruder Board N32G455", size=13, weight="700", fill=C_TEXT))
    _, u_eb = usage_badge(mx2 + m_w - 248, m_y + 9, "used", h=18, size=8.5)
    out.extend(u_eb)
    out.extend(
        pill_badge(
            mx2 + m_w - 196,
            m_y + 8,
            182,
            20,
            "ttyS1 · 115200 8E1 IAP",
            bg=C_AMBER_BG,
            border=C_AMBER_BD,
            fg=C_AMBER_TXT,
            size=9.5,
        )
    )
    # Eboard flash bar: 64-KiB IAP (100% 1:1 + GCC drop-in) + 33.6 KiB App (100% 1:1) + Unused
    fb2_x = mx2 + 14
    fb2_y = m_y + 36
    fb2_w = m_w - 28  # 548
    out.append(
        f'  <rect x="{fb2_x:.1f}" y="{fb2_y}" width="200" height="32" rx="5" '
        f'fill="#11333b" stroke="{C_TEAL}" stroke-width="1.2"/>'
    )
    out.append(
        text_el(
            fb2_x + 100,
            fb2_y + 13,
            "0x08000000 · 64-KiB IAP",
            size=9.5,
            weight="700",
            fill=C_TEAL,
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        text_el(
            fb2_x + 100,
            fb2_y + 26,
            "9.4 KiB 100% 1:1 + GCC drop-in",
            size=9,
            fill="#ccfbf1",
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        f'  <rect x="{fb2_x + 204:.1f}" y="{fb2_y}" width="222" height="32" rx="5" '
        f'fill="{C_GREEN_BG}" stroke="{C_GREEN}" stroke-width="1.2"/>'
    )
    out.append(
        text_el(
            fb2_x + 204 + 111,
            fb2_y + 13,
            "0x08010000 · Eboard-20231012",
            size=9.5,
            weight="700",
            fill=C_GREEN_TXT,
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        text_el(
            fb2_x + 204 + 111,
            fb2_y + 26,
            "33.6 KiB · 100% 1:1 SHA-256",
            size=9,
            fill="#bbf7d0",
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        f'  <rect x="{fb2_x + 430:.1f}" y="{fb2_y}" width="{fb2_w - 430:.1f}" height="32" rx="5" '
        f'fill="{C_TRACK}" stroke="{C_BG_BORDER}" stroke-width="1" stroke-dasharray="3 3"/>'
    )
    out.append(
        text_el(
            fb2_x + 430 + (fb2_w - 430) / 2,
            fb2_y + 20,
            "Unused Flash",
            size=9.5,
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            anchor="middle",
        )
    )
    out.append(
        text_el(
            mx2 + 14,
            m_y + 88,
            "App 100% 1:1 @ 0x08010000 · IAP 100% 1:1 (ARMCC 5.06u6) + GCC drop-in",
            size=10.5,
            fill=C_TEXT_SEC,
        )
    )

    # Footer
    out.append(
        text_el(
            40,
            H - 18,
            "Geometry matches tools/build/build-stock-reserved-gpt.py and tools/build/build-stock-disk-image.py "
            "(DISK_GUID ab6f3888-569a-4926-9668-80941dcb40bc).",
            size=11,
            fill=C_TEXT_MUTED,
        )
    )
    out.append("</svg>\n")
    return "\n".join(out)


# ---------------------------------------------------------------------------
# Diagram 3: Hardware Debug Interfaces & Unbrick Decision Map
# ---------------------------------------------------------------------------


def render_debug_and_recovery_flow() -> str:
    W, H = 1280, 876
    out = svg_header(
        W,
        H,
        "AD5M Hardware Debug Interfaces and Unbrick Decision Map",
    )

    # Header
    out.append(
        text_el(
            40,
            48,
            "Hardware Debug Interfaces & Unbrick Decision Map",
            size=24,
            weight="700",
            fill=C_TEXT,
        )
    )
    out.append(
        text_el(
            40,
            72,
            "FlashForge Adventurer 5M / 5M Pro — Host SoC (Allwinner T113-S3) & External MCUs (Nations N32G455)",
            size=13,
            fill=C_TEXT_MUTED,
        )
    )
    out.append(f'  <line x1="40" y1="88" x2="{W - 40}" y2="88" stroke="{C_CARD}" stroke-width="1.5"/>')

    # --- Top Hardware Interconnect Strip ---
    strip_y = 104
    strip_h = 98
    out.append(
        f'  <rect x="40" y="{strip_y}" width="{W - 80}" height="{strip_h}" rx="12" '
        f'fill="{C_PANEL}" stroke="{C_PANEL_BORDER}" stroke-width="1.2"/>'
    )
    out.append(
        text_el(
            58,
            strip_y + 22,
            "HARDWARE INTERCONNECT TOPOLOGY",
            size=10.5,
            weight="700",
            fill=C_TEXT_MUTED,
            font=FONT_MONO,
            letter_spacing="1",
        )
    )

    nodes = [
        (58, strip_y + 44, 224, 42, "Host PC / Lab Bench", "USB · 3.3V UART · SWD Probe", C_BG_BORDER, C_TEXT),
        (364, strip_y + 44, 240, 42, "Allwinner T113-S3 SoC", "Dual Cortex-A7 · eMMC 7.8 GiB", C_SKY_BD, C_SKY),
        (718, strip_y + 44, 226, 42, "Mainboard N32G455", "Cortex-M4 · Steppers / Bed", C_INDIGO_BD, C_INDIGO),
        (1002, strip_y + 44, 220, 42, "Extruder N32G455", "Cortex-M4 · Hotend / Loadcell", C_AMBER_BD, C_AMBER_TXT),
    ]
    for nx, ny, nw, nh, nt, ns, nbd, nfg in nodes:
        out.append(
            f'  <rect x="{nx}" y="{ny}" width="{nw}" height="{nh}" rx="8" '
            f'fill="{C_CARD}" stroke="{nbd}" stroke-width="1.3"/>'
        )
        out.append(text_el(nx + nw / 2, ny + 18, nt, size=12, weight="700", fill=nfg, anchor="middle"))
        out.append(text_el(nx + nw / 2, ny + 33, ns, size=10, fill=C_TEXT_MUTED, anchor="middle"))

    # Connecting arrows in topology strip
    # PC -> T113
    out.append(
        f'  <line x1="282" y1="{strip_y + 65}" x2="360" y2="{strip_y + 65}" '
        f'stroke="{C_SKY}" stroke-width="1.8" marker-end="url(#arrowRightSky)"/>'
    )
    out.append(text_el(321, strip_y + 57, "UART3 / FEL", size=9.5, fill=C_SKY, font=FONT_MONO, anchor="middle"))

    # T113 -> Mainboard
    out.append(
        f'  <line x1="604" y1="{strip_y + 65}" x2="714" y2="{strip_y + 65}" '
        f'stroke="{C_INDIGO}" stroke-width="1.8" marker-end="url(#arrowRightIndigo)"/>'
    )
    out.append(text_el(659, strip_y + 57, "ttyS5 · 230400", size=9.5, fill=C_INDIGO, font=FONT_MONO, anchor="middle"))

    # T113 -> Eboard (routed cleanly via top arc with matching amber arrowhead)
    out.append(
        f'  <path d="M 556 {strip_y + 44} L 556 {strip_y + 26} L 1112 {strip_y + 26} L 1112 {strip_y + 40}" '
        f'fill="none" stroke="{C_AMBER}" stroke-width="1.6" stroke-dasharray="4 3" marker-end="url(#arrowDownAmber)"/>'
    )
    out.append(
        text_el(
            845,
            strip_y + 19,
            "UART ttyS1 · 230400 (Toolhead Umbilical)",
            size=9.5,
            fill=C_AMBER_TXT,
            font=FONT_MONO,
            anchor="middle",
        )
    )

    # --- 3 Columns ---
    col_y = 220
    col_h = 612
    col_gap = 20
    col_w = (W - 80 - 2 * col_gap) / 3  # 386.67

    columns = [
        {
            "x": 40,
            "title": "Allwinner T113-S3 SoC",
            "subtitle": "Host Linux / U-Boot / BROM",
            "accent": C_SKY,
            "accent_bg": C_SKY_BG,
            "accent_bd": C_SKY_BD,
            "badge": "HOST SOC",
            "interfaces": [
                (
                    "1. UART3 Serial Console",
                    "115200 8N1 · 3.3V",
                    [
                        "ttyS3 (PG8/PG9) — 3.3V TTL only (UART0 off)",
                        "boot0 key '2' → BROM FEL · U-Boot bootdelay=3",
                        "Live Linux root shell for diagnostics & recovery",
                    ],
                ),
                (
                    "2. USB FEL Mode",
                    "sunxi-fel / xfel",
                    [
                        "Trigger: short eMMC CLK/CMD to GND on boot",
                        "BROM falls back to USB FEL (VID 1f3a:efe8)",
                        "Load SPL + U-Boot to RAM without eMMC",
                    ],
                ),
                (
                    "3. U-Boot ums & USB OTA",
                    "ums 0 mmc 0",
                    [
                        "Exposes full 7.8 GiB eMMC as USB drive",
                        "Write partitions or full ad5m-stock.img",
                        "Healthy host: standard USB stick OTA update",
                    ],
                ),
            ],
            "warning": None,
            "decisions": [
                ("Linux boots?", "USB OTA or dd partition"),
                ("U-Boot shell?", "Run ums 0 mmc 0 over USB"),
                ("Dead boot0?", "Short eMMC CLK→GND → xfel"),
            ],
        },
        {
            "x": 40 + col_w + col_gap,
            "title": "Mainboard N32G455 MCU",
            "subtitle": "Steppers · Heaters · Endstops",
            "accent": C_INDIGO,
            "accent_bg": C_INDIGO_BG,
            "accent_bd": C_INDIGO_BD,
            "badge": "MCU · ttyS5",
            "interfaces": [
                (
                    "1. UART ttyS5 ROM ISP",
                    "nations-isp.py",
                    [
                        "230400 8E1 via host /dev/ttyS5",
                        "Uses GPIO BOOT0 + NRST sequencing",
                        "Enters factory N32G455 ROM bootloader",
                    ],
                ),
                (
                    "2. SWD Debug Header",
                    "OpenOCD / SWD",
                    [
                        "Pins: PA13 (SWDIO) · PA14 (SWCLK)",
                        "Pins: NRST · GND (3.3V logic)",
                        "Full flash read/write & live GDB debug",
                    ],
                ),
                (
                    "3. Stock Firmware Layout",
                    "0x08000000",
                    [
                        "Target: Mainboard-20230831.bin (38,812 B)",
                        "Flashed directly at 0x08000000 (no IAP)",
                        "Stock Klipper v0.11 (100% 1:1 SHA-256)",
                    ],
                ),
            ],
            "warning": None,
            "decisions": [
                ("Host Linux up?", "nations-isp.py on /dev/ttyS5"),
                ("ISP/GPIO dead?", "Flash 0x08000000 via SWD"),
                ("Verify state?", "Check Klippy handshake ttyS5"),
            ],
        },
        {
            "x": 40 + 2 * (col_w + col_gap),
            "title": "Extruder Board N32G455",
            "subtitle": "Hotend · Extruder · Load Cell",
            "accent": C_AMBER,
            "accent_bg": C_AMBER_BG,
            "accent_bd": C_AMBER_BD,
            "badge": "MCU · ttyS1",
            "interfaces": [
                (
                    "1. UART ttyS1 64-KiB IAP",
                    "eboard-iap.py",
                    [
                        "115200 8E1 (IAP) / 230400 8N1 (App) ttyS1",
                        "Custom 1,030 B XMODEM-1K framed protocol",
                        "Writes app to 0x08010000 (above IAP)",
                    ],
                ),
                (
                    "2. SWD Debug Header",
                    "OpenOCD / SWD",
                    [
                        "Pins: PA13 (SWDIO) · PA14 (SWCLK)",
                        "Pins: NRST · GND (3.3V logic)",
                        "Required if 64-KiB IAP is erased/corrupt",
                    ],
                ),
            ],
            "warning": (
                "IAP RECOVERY: 100% 1:1 SHA-256 + GCC DROP-IN",
                "Factory 64-KiB IAP 1:1 SHA-256 (ARMCC 5.06u6,",
                "9,356/9,356 B, 0 diffs) + clean-room GCC 64 KiB.",
                "Back up 0x08000000..FFFF via SWD before erase.",
            ),
            "decisions": [
                ("IAP alive?", "eboard-iap.py → 0x08010000"),
                ("SWD access?", "Back up 0x08000000..FFFF"),
                ("IAP bricked?", "SWD flash eboard_iap_64k.bin"),
            ],
        },
    ]

    for col in columns:
        x = col["x"]
        acc = col["accent"]

        # Column container
        out.append(
            f'  <rect x="{x:.1f}" y="{col_y}" width="{col_w:.1f}" height="{col_h}" rx="12" '
            f'fill="{C_PANEL}" stroke="{col["accent_bd"]}" stroke-width="1.3"/>'
        )
        # Top accent strip
        out.append(
            f'  <rect x="{x + 14:.1f}" y="{col_y}" width="{col_w - 28:.1f}" height="3.5" '
            f'rx="1.75" fill="{acc}"/>'
        )
        # Column header
        out.append(text_el(x + 16, col_y + 30, col["title"], size=15, weight="700", fill=C_TEXT))
        out.append(text_el(x + 16, col_y + 48, col["subtitle"], size=11, fill=C_TEXT_MUTED))

        badge_w = 88
        out.extend(
            pill_badge(
                x + col_w - badge_w - 14,
                col_y + 16,
                badge_w,
                22,
                col["badge"],
                bg=col["accent_bg"],
                border=col["accent_bd"],
                fg=acc if acc != C_AMBER else C_AMBER_TXT,
                size=10,
            )
        )

        # Interface cards
        iy = col_y + 64
        card_w = col_w - 32
        for title, tag, bullets in col["interfaces"]:
            ch = 110
            out.append(
                f'  <rect x="{x + 16:.1f}" y="{iy}" width="{card_w:.1f}" height="{ch}" rx="9" '
                f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
            )
            out.append(text_el(x + 28, iy + 23, title, size=12.5, weight="700", fill=C_TEXT))
            tag_w = max(72, len(tag) * 6.8 + 14)
            out.extend(
                pill_badge(
                    x + 16 + card_w - tag_w - 10,
                    iy + 9,
                    tag_w,
                    20,
                    tag,
                    bg=C_TRACK,
                    border=C_BG_BORDER,
                    fg=acc if acc != C_AMBER else C_AMBER_TXT,
                    size=9.5,
                    weight="600",
                )
            )
            by = iy + 46
            for b in bullets:
                out.append(f'  <circle cx="{x + 32:.1f}" cy="{by - 3.5}" r="2.2" fill="{acc}"/>')
                out.append(text_el(x + 41, by, b, size=11, fill=C_TEXT_SEC))
                by += 21
            iy += ch + 12

        # Optional amber caution/info box (Eboard IAP recovery note)
        if col["warning"] is not None:
            w_title, w1, w2, w3 = col["warning"]
            wh = 110
            out.append(
                f'  <rect x="{x + 16:.1f}" y="{iy}" width="{card_w:.1f}" height="{wh}" rx="9" '
                f'fill="{C_AMBER_BG}" stroke="{C_AMBER}" stroke-width="1.4"/>'
            )
            out.append(
                text_el(
                    x + 28,
                    iy + 24,
                    w_title,
                    size=11.5,
                    weight="700",
                    fill=C_AMBER_TXT,
                    font=FONT_MONO,
                )
            )
            out.append(text_el(x + 28, iy + 47, w1, size=11, fill="#fde68a"))
            out.append(text_el(x + 28, iy + 67, w2, size=11, fill="#fde68a"))
            out.append(text_el(x + 28, iy + 87, w3, size=11, fill="#fde68a"))
            iy += wh + 12

        # Unbrick Decision Box at bottom of column
        dec_y = col_y + col_h - 156
        dec_h = 140
        out.append(
            f'  <rect x="{x + 16:.1f}" y="{dec_y}" width="{card_w:.1f}" height="{dec_h}" rx="9" '
            f'fill="#0c1526" stroke="{col["accent_bd"]}" stroke-width="1" stroke-dasharray="4 2"/>'
        )
        out.append(
            text_el(
                x + 28,
                dec_y + 22,
                "UNBRICK DECISION PATH",
                size=10.5,
                weight="700",
                fill=acc if acc != C_AMBER else C_AMBER_TXT,
                font=FONT_MONO,
                letter_spacing="0.8",
            )
        )
        dy = dec_y + 44
        for cond, action in col["decisions"]:
            out.append(
                f'  <rect x="{x + 24:.1f}" y="{dy - 13}" width="106" height="22" rx="5" '
                f'fill="{C_CARD}" stroke="{C_BG_BORDER}" stroke-width="1"/>'
            )
            out.append(
                text_el(
                    x + 77,
                    dy + 1.5,
                    cond,
                    size=10,
                    weight="600",
                    fill=C_TEXT,
                    anchor="middle",
                )
            )
            out.append(
                f'  <line x1="{x + 132:.1f}" y1="{dy - 2}" x2="{x + 150:.1f}" y2="{dy - 2}" '
                f'stroke="{C_SLATE_ACCENT}" stroke-width="1.5" marker-end="url(#arrowRight)"/>'
            )
            out.append(
                text_el(
                    x + 158,
                    dy + 1.5,
                    action,
                    size=10,
                    weight="600",
                    fill=C_TEXT_SEC,
                    font=FONT_MONO,
                )
            )
            dy += 31

    # Footer
    out.append(
        text_el(
            40,
            H - 18,
            "Reference: docs/FLASHING-AND-RECOVERY.md · All UART & SWD interfaces operate at 3.3V TTL — never apply 5V to T113-S3 or N32G455 pins.",
            size=11,
            fill=C_TEXT_MUTED,
        )
    )
    out.append("</svg>\n")
    return "\n".join(out)


# ---------------------------------------------------------------------------
# Diagram 4: System Memory & MMIO Address Space Map (T113-S3 + N32G455)
# ---------------------------------------------------------------------------


def render_memory_mmio_map() -> str:
    W, H = 1280, 1106
    out = svg_header(
        W,
        H,
        "AD5M System Memory and MMIO Address Space Map (Allwinner T113-S3 and Nationstech N32G455)",
    )

    # Header
    out.append(
        text_el(
            40,
            46,
            "System Memory & MMIO Address Space Map",
            size=23,
            weight="700",
            fill=C_TEXT,
        )
    )
    out.append(
        text_el(
            40,
            71,
            "Verified physical addresses from kernel.dts, OP-TEE, Forge-X Extra RAM, T113-S4 256 MB mod & n32g45x_regs.h",
            size=13,
            fill=C_TEXT_MUTED,
        )
    )
    out.extend(
        pill_badge(
            W - 268,
            30,
            228,
            26,
            "Forge-X Reclaimable: +7,232 kB",
            bg=C_AMBER_BG,
            border=C_AMBER_BD,
            fg=C_AMBER_TXT,
            size=10.5,
        )
    )
    out.append(f'  <line x1="40" y1="88" x2="{W - 40}" y2="88" stroke="{C_CARD}" stroke-width="1.5"/>')

    col_y = 104
    col_h = 958
    col_gap = 20
    left_x = 40
    left_w = 620
    right_x = left_x + left_w + col_gap  # 680
    right_w = W - right_x - 40  # 560

    # =========================================================================
    # LEFT COLUMN: Allwinner T113-S3 (ARM Cortex-A7 + HiFi4 DSP)
    # =========================================================================
    out.append(
        f'  <rect x="{left_x}" y="{col_y}" width="{left_w}" height="{col_h}" rx="12" '
        f'fill="{C_PANEL}" stroke="{C_SKY_BD}" stroke-width="1.3"/>'
    )
    out.append(
        f'  <rect x="{left_x + 14}" y="{col_y}" width="{left_w - 28}" height="3.5" '
        f'rx="1.75" fill="{C_SKY}"/>'
    )
    out.append(text_el(left_x + 18, col_y + 30, "Allwinner T113-S3 SoC (sun8iw20)", size=15.5, weight="700", fill=C_TEXT))
    out.append(text_el(left_x + 18, col_y + 48, "Dual ARM Cortex-A7 + Cadence HiFi4 DSP0 · 32-bit Physical Space", size=11, fill=C_TEXT_MUTED))
    out.extend(
        pill_badge(
            left_x + left_w - 118,
            col_y + 16,
            102,
            22,
            "HOST SOC",
            bg=C_SKY_BG,
            border=C_SKY_BD,
            fg=C_SKY,
            size=10,
        )
    )

    # --- T113 Section 1: On-Chip SRAM & BROM ---
    s1_y = col_y + 64
    s1_h = 134
    in_w = left_w - 32  # 588
    out.append(
        f'  <rect x="{left_x + 16}" y="{s1_y}" width="{in_w}" height="{s1_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(left_x + 28, s1_y + 22, "1. On-Chip BROM & SRAM", size=12.5, weight="700", fill=C_SKY))
    out.append(text_el(left_x + 16 + in_w - 12, s1_y + 21, "0x00000000 .. 0x004FFFFF", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    sram_rows = [
        ("0x00000000", "Mask BROM", "Primary boot ROM & USB0 FEL fallback", "used"),
        ("0x00020000", "SRAM A1", "boot0 SPL & OP-TEE standby.bin (8,400 B)", "used"),
        ("0x00045000", "FEL Scratchpad", "BROM USB FEL scratchpad (xfel ver)", "debug"),
        ("0x00400000", "DSP0 Local SRAM", "HiFi4 IRAM / DRAM (idle on stock)", "unused"),
    ]
    ry = s1_y + 44
    for addr, name, desc, usage in sram_rows:
        out.append(text_el(left_x + 28, ry, addr, size=10.5, weight="700", fill=C_INDIGO, font=FONT_MONO))
        out.append(text_el(left_x + 118, ry, name, size=11, weight="700", fill=C_TEXT))
        out.append(text_el(left_x + 232, ry, desc, size=10, fill=C_TEXT_SEC))
        uw_est = 44.0 if usage == "used" else (56.0 if usage == "unused" else 48.0)
        _, u_els = usage_badge(left_x + 16 + in_w - uw_est - 10, ry - 12, usage, h=16, size=8.0)
        out.extend(u_els)
        ry += 23

    # --- T113 Section 2: MMIO Peripherals (2-col compact table) ---
    s2_y = s1_y + s1_h + 12
    s2_h = 202
    out.append(
        f'  <rect x="{left_x + 16}" y="{s2_y}" width="{in_w}" height="{s2_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(left_x + 28, s2_y + 22, "2. MMIO Peripherals (verified from kernel.dts)", size=12.5, weight="700", fill=C_SKY))
    out.append(text_el(left_x + 16 + in_w - 12, s2_y + 21, "0x02000000 .. 0x07090320", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    mmio_left = [
        ("0x02000000", "PIO / GPIO", "pinctrl@2000000"),
        ("0x02000C00", "PWM", "Buzzer & CPU reg"),
        ("0x02001000", "CCU", "Clock Control Unit"),
        ("0x02500400", "UART1 (ttyS1)", "Eboard 230400"),
        ("0x02500C00", "UART3 (ttyS3)", "Console PG8/PG9"),
        ("0x02501400", "UART5 (ttyS5)", "Mainboard 230400"),
    ]
    mmio_right = [
        ("0x03006000", "SID / eFuse", "Chip ID & keys"),
        ("0x03021000", "GIC-400", "GICD / GICC"),
        ("0x03040000", "Crypto Engine", "CE NS/S (+0x800)"),
        ("0x04022000", "SMHC2 (eMMC)", "7.8 GiB eMMC"),
        ("0x04100000", "USB0 OTG", "FEL / ums gadget"),
        ("0x05000000", "DE / TCON", "LCD / TCON0"),
    ]
    my = s2_y + 45
    mid_x = left_x + 16 + in_w / 2 + 2
    out.append(f'  <line x1="{mid_x - 6:.1f}" y1="{s2_y + 34}" x2="{mid_x - 6:.1f}" y2="{s2_y + s2_h - 12}" stroke="#2a3950" stroke-width="1"/>')
    for i in range(len(mmio_left)):
        la, ln, ld = mmio_left[i]
        ra, rn, rd = mmio_right[i]
        out.append(text_el(left_x + 26, my, la, size=10, weight="700", fill=C_TEAL, font=FONT_MONO))
        out.append(text_el(left_x + 106, my, ln, size=10.5, weight="700", fill=C_TEXT))
        out.append(text_el(left_x + 196, my, ld, size=10, fill=C_TEXT_MUTED))

        out.append(text_el(mid_x + 6, my, ra, size=10, weight="700", fill=C_TEAL, font=FONT_MONO))
        out.append(text_el(mid_x + 86, my, rn, size=10.5, weight="700", fill=C_TEXT))
        out.append(text_el(mid_x + 180, my, rd, size=10, fill=C_TEXT_MUTED))
        my += 25

    # --- T113 Section 3: DDR3 DRAM Map (128 MB Stock + 256 MB T113-S4) ---
    s3_y = s2_y + s2_h + 12
    s3_h = 516
    out.append(
        f'  <rect x="{left_x + 16}" y="{s3_y}" width="{in_w}" height="{s3_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(left_x + 28, s3_y + 22, "3. DDR3 DRAM Map (128 MB Stock + 256 MB Mod)", size=12.5, weight="700", fill=C_SKY))
    out.append(text_el(left_x + 16 + in_w - 12, s3_y + 21, "0x40000000 .. 0x4FFFFFFF", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    dram_blocks = [
        # (addr_range, title, detail, bg, border, fg, badge_txt, badge_fg, dashed)
        (
            "0x40008000",
            "Linux Kernel (zImage / uImage entry)",
            "Stock BSP Linux 5.4.61 · kernel_addr = 0x40008000",
            "#102a43",
            C_SKY,
            "#e0f2fe",
            "USED · LINUX",
            C_SKY,
            False,
        ),
        (
            "0x41000000",
            "Ramdisk Load Address",
            "boot.img ramdisk_addr — unused (boots p6 ext4 directly)",
            "#172536",
            "#475569",
            C_TEXT,
            "UNUSED · BOOT",
            C_TEXT_MUTED,
            False,
        ),
        (
            "0x41900000..41AFFFFF",
            "OP-TEE Shared Memory (SHM · 2 MiB)",
            "No OP-TEE client in kernel — Forge-X reclaims (+2,048 kB)",
            C_AMBER_BG,
            C_AMBER,
            C_AMBER_TXT,
            "UNUSED · +2M",
            C_AMBER_TXT,
            False,
        ),
        (
            "0x41B00000..41BFFFFF",
            "OP-TEE TEE_RAM (1 MiB · Secure World)",
            "optee.bin carrier (300,248 B) — REQUIRED for PSCI & reboot",
            C_GREEN_BG,
            C_GREEN,
            C_GREEN_TXT,
            "USED · KEEP 1M",
            C_GREEN_TXT,
            False,
        ),
        (
            "0x41C00000..41FFFFFF",
            "OP-TEE Trusted App RAM (TA · 4 MiB)",
            "No TAs loaded on stock — Forge-X reclaims (+4,096 kB)",
            C_AMBER_BG,
            C_AMBER,
            C_AMBER_TXT,
            "UNUSED · +4M",
            C_AMBER_TXT,
            False,
        ),
        (
            "0x42000000..4210FFFF",
            "HiFi4 DSP0 + Share (1.06 MiB)",
            "dsp0 /memreserve/ — skip boot_dsp0 to reclaim (+1,088 kB)",
            C_AMBER_BG,
            C_AMBER,
            C_AMBER_TXT,
            "UNUSED · +1.1M",
            C_AMBER_TXT,
            False,
        ),
        (
            "0x43000000",
            "U-Boot Staging (uImage & dsp0 load)",
            "fatload mmc 0:1 0x43000000 uImage · sunxi_flash read dsp0",
            "#1e1b4b",
            C_INDIGO,
            "#e0e7ff",
            "USED · U-BOOT",
            C_INDIGO,
            False,
        ),
        (
            "0x44864E70",
            "Flattened Device Tree (sunxi.dtb)",
            "bootm 0x43000000 - 0x44864e70 · Linux heap to 0x47FFFFFF",
            "#172536",
            "#475569",
            C_TEXT,
            "USED · DTB/RAM",
            C_TEXT_SEC,
            False,
        ),
        (
            "0x48000000..4FFFFFFF",
            "T113-S4 256 MB Hardware Mod (+128 MB)",
            "Pin-compatible T113M4020DC0 SoC swap + 256 MB boot0 SPL",
            "#13263a",
            C_TEAL,
            C_TEAL,
            "HW MOD · +128M",
            C_TEAL,
            True,
        ),
    ]

    dy = s3_y + 34
    bh = 46
    bgap = 7
    bx = left_x + 28
    bw = in_w - 24  # 564
    for addr, title, desc, fill_c, bd_c, fg_c, b_txt, b_fg, is_dashed in dram_blocks:
        dash_attr = ' stroke-dasharray="5 3"' if is_dashed else ""
        out.append(
            f'  <rect x="{bx}" y="{dy}" width="{bw}" height="{bh}" rx="6" '
            f'fill="{fill_c}" stroke="{bd_c}" stroke-width="1.1"{dash_attr}/>'
        )
        out.append(text_el(bx + 10, dy + 17, addr, size=10, weight="700", fill=fg_c, font=FONT_MONO))
        out.append(text_el(bx + 156, dy + 17, title, size=11, weight="700", fill=C_TEXT))
        out.append(text_el(bx + 10, dy + 35, desc, size=10, fill=C_TEXT_SEC))
        b_w = max(78, len(b_txt) * 6.4 + 16)
        out.extend(
            pill_badge(
                bx + bw - b_w - 8,
                dy + 13,
                b_w,
                20,
                b_txt,
                bg=C_TRACK,
                border=bd_c,
                fg=b_fg,
                size=8.8,
            )
        )
        dy += bh + bgap

    # =========================================================================
    # RIGHT COLUMN: Nationstech N32G455 (ARM Cortex-M4F)
    # =========================================================================
    out.append(
        f'  <rect x="{right_x}" y="{col_y}" width="{right_w}" height="{col_h}" rx="12" '
        f'fill="{C_PANEL}" stroke="{C_INDIGO_BD}" stroke-width="1.3"/>'
    )
    out.append(
        f'  <rect x="{right_x + 14}" y="{col_y}" width="{right_w - 28}" height="3.5" '
        f'rx="1.75" fill="{C_INDIGO}"/>'
    )
    out.append(text_el(right_x + 18, col_y + 30, "Nationstech N32G455 MCUs", size=15.5, weight="700", fill=C_TEXT))
    out.append(text_el(right_x + 18, col_y + 48, "ARM Cortex-M4F · Mainboard (ttyS5) & Extruder Board (ttyS1)", size=11, fill=C_TEXT_MUTED))
    out.extend(
        pill_badge(
            right_x + right_w - 118,
            col_y + 16,
            102,
            22,
            "DUAL MCU",
            bg=C_INDIGO_BG,
            border=C_INDIGO_BD,
            fg=C_INDIGO,
            size=10,
        )
    )

    r_in_w = right_w - 32  # 528

    # --- N32G455 Section 1: Internal Flash ---
    r1_y = col_y + 64
    r1_h = 196
    out.append(
        f'  <rect x="{right_x + 16}" y="{r1_y}" width="{r_in_w}" height="{r1_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(right_x + 28, r1_y + 22, "1. Internal Flash (512 KiB)", size=12.5, weight="700", fill=C_INDIGO))
    out.append(text_el(right_x + 16 + r_in_w - 12, r1_y + 21, "0x08000000 .. 0x0807FFFF", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    # Mainboard Flash sub-box
    mb_y = r1_y + 36
    out.append(
        f'  <rect x="{right_x + 28}" y="{mb_y}" width="{r_in_w - 24}" height="62" rx="7" '
        f'fill="#1e1b4b" stroke="{C_INDIGO}" stroke-width="1.1"/>'
    )
    out.append(text_el(right_x + 38, mb_y + 19, "Mainboard (ttyS5 · ROM ISP)", size=11.5, weight="700", fill="#e0e7ff"))
    out.append(text_el(right_x + r_in_w - 6, mb_y + 18, "VTOR = 0x08000000", size=9.5, fill=C_INDIGO, font=FONT_MONO, anchor="end"))
    out.append(text_el(right_x + 38, mb_y + 38, "0x08000000..0x0800979B  Mainboard-20230831.bin (38.8 KiB)", size=10, fill=C_TEXT_SEC, font=FONT_MONO))
    out.append(text_el(right_x + 38, mb_y + 53, "Direct boot (no custom IAP) · Stock Klipper v0.11 (100% 1:1)", size=10, fill=C_GREEN_TXT))

    # Eboard Flash sub-box
    eb_y = mb_y + 72
    out.append(
        f'  <rect x="{right_x + 28}" y="{eb_y}" width="{r_in_w - 24}" height="74" rx="7" '
        f'fill="#261812" stroke="{C_AMBER}" stroke-width="1.1"/>'
    )
    out.append(text_el(right_x + 38, eb_y + 19, "Extruder Board (ttyS1 · 64-KiB IAP)", size=11.5, weight="700", fill=C_AMBER_TXT))
    out.append(text_el(right_x + r_in_w - 6, eb_y + 18, "App VTOR = 0x08010000", size=9.5, fill=C_AMBER_TXT, font=FONT_MONO, anchor="end"))
    out.append(text_el(right_x + 38, eb_y + 39, "0x08000000..0x0800FFFF  64-KiB IAP (63/63 C 100% + GCC drop-in)", size=9.5, fill=C_GREEN_TXT, font=FONT_MONO))
    out.append(text_el(right_x + 38, eb_y + 57, "0x08010000..0x08018347  Eboard-20231012.hex (33.6 KiB · 100%)", size=9.5, fill=C_GREEN_TXT, font=FONT_MONO))

    # --- N32G455 Section 2: Internal SRAM ---
    r2_y = r1_y + r1_h + 12
    r2_h = 104
    out.append(
        f'  <rect x="{right_x + 16}" y="{r2_y}" width="{r_in_w}" height="{r2_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(right_x + 28, r2_y + 22, "2. Internal SRAM (128 KiB)", size=12.5, weight="700", fill=C_INDIGO))
    out.append(text_el(right_x + 16 + r_in_w - 12, r2_y + 21, "0x20000000 .. 0x20020000", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    # Visual SRAM bar
    sb_x = right_x + 28
    sb_y = r2_y + 36
    sb_w = r_in_w - 24
    out.append(f'  <rect x="{sb_x}" y="{sb_y}" width="{sb_w}" height="32" rx="6" fill="#132e2e" stroke="{C_TEAL}" stroke-width="1.1"/>')
    out.append(text_el(sb_x + 12, sb_y + 20, "0x20000000  .data / .bss / Klipper Heap / DMA", size=10, weight="600", fill="#ccfbf1", font=FONT_MONO))
    out.append(text_el(sb_x + sb_w - 10, sb_y + 20, "← MSP 0x20020000", size=10, weight="700", fill=C_TEAL, font=FONT_MONO, anchor="end"))
    out.append(text_el(sb_x, r2_y + 88, "Vector table word[0] sets initial SP = 0x20020000 (top of 128-KiB SRAM)", size=10.5, fill=C_TEXT_MUTED))

    # --- N32G455 Section 3: Peripherals (APB1 / APB2 / AHB) ---
    r3_y = r2_y + r2_h + 12
    r3_h = 376
    out.append(
        f'  <rect x="{right_x + 16}" y="{r3_y}" width="{r_in_w}" height="{r3_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(right_x + 28, r3_y + 22, "3. Peripherals (verified from n32g45x_regs.h)", size=12.5, weight="700", fill=C_INDIGO))
    out.append(text_el(right_x + 16 + r_in_w - 12, r3_y + 21, "0x40000000 .. 0x40024000", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    periph_groups = [
        (
            "APB1 Bus (0x40000000)",
            C_SKY,
            [
                ("0x40000000", "TIM2 / TIM3 / TIM4", "PWM & Klipper step timers"),
                ("0x40003000", "IWDG", "Independent watchdog timer"),
                ("0x40003800", "SPI2 / SPI3", "Peripheral SPI buses"),
                ("0x40004C00", "UART4 / UART5 (+0x400)", "Mainboard / TMC serial"),
                ("0x40005400", "I2C1/2 · PWR (+0x1C00)", "Sensors & power control"),
            ],
        ),
        (
            "APB2 Bus (0x40010000)",
            C_VIOLET,
            [
                ("0x40010000", "AFIO / EXTI (+0x400)", "Pin remap & external IRQs"),
                ("0x40010800", "GPIOA .. GPIOE", "Port A–E banks (+0x400 ea)"),
                ("0x40012C00", "TIM1 / SPI1 (+0x400)", "Advanced PWM & SPI1"),
                ("0x40013800", "USART1", "Primary host UART link"),
            ],
        ),
        (
            "AHB Bus (0x40020000)",
            C_TEAL,
            [
                ("0x40020000", "DMA1 / DMA2 (+0x400)", "UART & ADC DMA channels"),
                ("0x40020800", "ADC1 / ADC2 (+0x400)", "Thermistors & load cell"),
                ("0x40021000", "RCC", "Reset & Clock Control"),
                ("0x40022000", "FLASH", "Flash controller & wait states"),
            ],
        ),
    ]

    py = r3_y + 42
    for g_title, g_col, rows in periph_groups:
        out.append(text_el(right_x + 28, py, g_title, size=10.5, weight="700", fill=g_col, font=FONT_MONO))
        py += 18
        for p_addr, p_name, p_desc in rows:
            out.append(text_el(right_x + 36, py, p_addr, size=10, weight="700", fill=C_TEXT_SEC, font=FONT_MONO))
            out.append(text_el(right_x + 122, py, p_name, size=10.5, weight="700", fill=C_TEXT))
            out.append(text_el(right_x + 300, py, p_desc, size=10, fill=C_TEXT_MUTED))
            py += 20
        py += 8

    # --- N32G455 Section 4: Cortex-M4 PPB ---
    r4_y = r3_y + r3_h + 12
    r4_h = 164
    out.append(
        f'  <rect x="{right_x + 16}" y="{r4_y}" width="{r_in_w}" height="{r4_h}" rx="9" '
        f'fill="{C_CARD}" stroke="{C_CARD_BORDER}" stroke-width="1"/>'
    )
    out.append(text_el(right_x + 28, r4_y + 22, "4. Cortex-M4 Private Peripheral Bus (PPB)", size=12.5, weight="700", fill=C_INDIGO))
    out.append(text_el(right_x + 16 + r_in_w - 12, r4_y + 21, "0xE0000000 .. 0xE00FFFFF", size=10, fill=C_TEXT_MUTED, font=FONT_MONO, anchor="end"))

    ppb_rows = [
        ("0xE0001000", "DWT", "CYCCNT cycle counter (Klipper timer_read_time)"),
        ("0xE000E010", "SysTick", "24-bit system tick timer (CTRL / LOAD / VAL)"),
        ("0xE000E100", "NVIC", "Nested Vectored Interrupt Controller"),
        ("0xE000ED00", "SCB / VTOR", "System Control Block & Vector Table Offset"),
        ("0xE000ED88", "CPACR", "Cortex-M4F FPU coprocessor access control"),
    ]
    ky = r4_y + 46
    for addr, name, desc in ppb_rows:
        out.append(text_el(right_x + 28, ky, addr, size=10.5, weight="700", fill=C_PINK, font=FONT_MONO))
        out.append(text_el(right_x + 124, ky, name, size=11, weight="700", fill=C_TEXT))
        out.append(text_el(right_x + 220, ky, desc, size=10.5, fill=C_TEXT_SEC))
        ky += 23

    # Footer
    out.append(
        text_el(
            40,
            H - 18,
            "Sources: br-external/board/ad5m/stock/kernel.dts, docs/board-notes/forge-x-overclock-and-ram-mods.md, "
            "t113-s4-256mb-ram-upgrade.md, lab/mcu-rebrew/src/mcu/n32g45x_regs.h.",
            size=10.5,
            fill=C_TEXT_MUTED,
        )
    )
    out.append("</svg>\n")
    return "\n".join(out)


DIAGRAMS = {
    "stack-architecture.svg": render_stack_architecture,
    "emmc-partition-map.svg": render_emmc_partition_map,
    "debug-and-recovery-flow.svg": render_debug_and_recovery_flow,
    "memory-mmio-map.svg": render_memory_mmio_map,
}


def validate_svg_xml(svg_text: str, filename: str) -> None:
    try:
        root = ET.fromstring(svg_text)
    except ET.ParseError as exc:
        raise SystemExit(f"ERROR: {filename} is not well-formed XML: {exc}") from exc
    if not root.tag.endswith("svg"):
        raise SystemExit(f"ERROR: {filename} root tag is {root.tag!r}, expected <svg>")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Render AD5M documentation SVG diagrams."
    )
    repo_root = Path(__file__).resolve().parents[2]
    parser.add_argument(
        "-o",
        "--output-dir",
        type=Path,
        default=repo_root / "docs" / "assets",
        help="Destination directory for SVG files (default: docs/assets)",
    )
    parser.add_argument(
        "--check",
        action="store_true",
        help="Verify existing SVGs match generator output without overwriting.",
    )
    args = parser.parse_args(argv)

    if not args.check:
        args.output_dir.mkdir(parents=True, exist_ok=True)
    mismatches: list[str] = []

    for filename, builder in DIAGRAMS.items():
        svg_text = builder()
        validate_svg_xml(svg_text, filename)
        target = args.output_dir / filename
        if args.check:
            if not target.exists() or target.read_text(encoding="utf-8") != svg_text:
                mismatches.append(str(target))
        else:
            target.write_text(svg_text, encoding="utf-8")
            print(f"wrote {target} ({len(svg_text):,} bytes)")

    if args.check:
        if mismatches:
            print("ERROR: Out-of-date SVG diagrams:", file=sys.stderr)
            for m in mismatches:
                print(f"  - {m}", file=sys.stderr)
            return 1
        print(f"OK: {len(DIAGRAMS)} SVG diagrams are up to date and well-formed XML.")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
