# AD5M Pro — Device Overview

Hardware/software map of FlashForge Adventurer 5M Pro (`root@192.168.0.158`, `kunos`). Index: [README.md](README.md).

## Hardware
- **SoC:** Allwinner **T113** (`sun8iw20`, D1-class), dual Cortex-A7 ARMv7, soft-float userland.
- **RAM:** 128 MB DDR (107 MB usable). Swap: **zram0 256 MB** (zstd, forge-x) + eMMC swapfile overflow.
- **eMMC:** 8 GB (`mmcblk0`, 7456 M): `p1` 33M, `p2/p3` 1M (redundant env), `p5` 1M (DSP), `p4` 34M, `p6` 1280M, **`p7` 6068M → `/data`**.
- **Kernel:** stock **5.4.61** (`sun8iw20p1` BSP). Loaded modules: `8821cu` (RTL8821CU USB WiFi), `zram`, `zsmalloc`. Mainline drivers cover main peripherals incl. RTL8821CU (`rtw88`/`rtw8821cu`); the [7.3 build study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md) is a size proxy (board DTS, display, runtime validation open; [`2026-06-01-t113-mainline-kernel-support.md`](../research/kernel/2026-06-01-t113-mainline-kernel-support.md)).
- **Video Engine (Cedar)** @ `0x01C0E000`, ver `0x1667` — **JPEG/MJPEG encode works; no H.264 encoder** ([investigation](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md)); stock uses x264 software H.264.
- **Camera:** USB-UVC, **MJPEG-native** 640×480 / 1280×720.
- **MCUs:** 2× **Nationstech N32G455** (GD32/STM32-F4 work-alike) — mainboard `/dev/ttyS5` + toolhead `eboard` `/dev/ttyS1`, Klipper @ 230400. Stock = Klipper 0.11; mods flash 0.13 ([`ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md)).
- **Display:** SPI/RGB LCD via `dispdbg` backlight + GPIO203; touch via `libts`.
- **Network:**
  - **WiFi (`wlan0`):** Realtek **RTL8821CU** (USB, 802.11ac 1×1) via `8821cu` (primary link on this unit).
  - **Ethernet (`eth0`):** On-SoC EMAC (`allwinner,sunxi-gmac`, `/soc@3000000/eth@4500000`), external PHY (`phy-rst` GPIO) + RJ45, **100 Mbit/s** (`phy-mode = rmii` caps speed at 10/100 despite T113 GMAC supporting RGMII 10/100/1000). Built into kernel (not in `lsmod`, not USB). Link-down when unplugged; enable via `ifconfig eth0 up` + `udhcpc`.

## Software Stack
- **Stock:** Buildroot Linux + Qt 4 UI `firmwareExe` (`/opt/PROGRAM/software/5.1.4/`) + Klipper (`/opt/klipper`) + cloud (FlashForge/Alibaba/NetEase/Polar). H.264 via libx264 (CPU).
- **forge-x mod:** Buildroot chroot at `/data/.mod/.forge-x` adding Moonraker (:7125), Mainsail, optional guppyscreen, `z*` CLI; keeps (`STOCK`) or replaces (`GUPPY`) `firmwareExe` ([`forge-x-boot-architecture.md`](forge-x-boot-architecture.md)).
- **Captured codec demos** (H.264 failed; JPEG worked): `demoVdecoder`, `demoVencVdec`, `encoderTest`, `vdecoderdemo`, `vencoderDemo`.

## Related
[`../reverse-engineering/`](../reverse-engineering/) · [README.md](README.md) · [forge-x-boot-architecture.md](forge-x-boot-architecture.md) · `../../lab/venc-scratch/README.md` (Cedar VE H.264/JPEG) · `../../lab/ve-kmod/` (VE/IOMMU/MBUS diag kmod).

## Consolidated Security Findings (Stock)

*Digest of the canonical **15** findings in [`security-findings.md`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md) (keep in sync).*

1. **Unsigned OTA** (MD5-only) → root RCE via `run.sh`; dev HTTP update server shipped.
2. **Unauthenticated LAN:** TCP 8899 (take-control, gcode upload/print, identity leak), UDP 225.0.0.9 (cleartext serial/MAC/IP/cloud-bind).
3. **Plaintext cloud control:** MQTT over `ws://:8083` (no TLS), unsigned commands.
4. **Embedded secrets:** default RSA private key (qrc/Polar), hardcoded HMAC log-upload secrets, zip password `FFP0286&*%root`, default UI creds `admin`/`ff123456`.
5. **`curl -k`** (no TLS verify); shell-injectable crypto/wifi/SSID paths; cleartext Wi-Fi creds.
6. **No TLS pinning;** writable `/opt/cacert.pem`; **telnetd** shipped (`myBin`).
7. **Telemetry** to FlashForge, Alibaba OSS, **NetEase IM (China)**, Polar (gcode, thumbnails, RTMP camera, full logs, status).

Closure status and exposure vary by deployment mode ([security-findings.md](https://github.com/maci0/reforge/blob/main/docs/security-findings.md)); signed OTA and per-device keys are proposals, not current release guarantees.
