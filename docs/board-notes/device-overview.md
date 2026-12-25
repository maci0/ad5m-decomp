# AD5M Pro device overview

Hardware and software of the FlashForge Adventurer 5M Pro (`root@192.168.0.158`, `kunos`). Index: [README.md](README.md).

## Hardware
- SoC: Allwinner T113 (`sun8iw20`, D1-class), dual Cortex-A7 ARMv7, soft-float userland.
- RAM: 128 MB DDR (107 MB usable). Swap: 256 MB zram0 (zstd, forge-x), with an eMMC swapfile for overflow.
- eMMC: 8 GB (`mmcblk0`, 7456 M): `p1` 33M, `p2/p3` 1M (redundant env), `p5` 1M (DSP), `p4` 34M, `p6` 1280M, `p7` 6068M (mounted at `/data`).
- Kernel: stock 5.4.61 (`sun8iw20p1` BSP). Loaded modules: `8821cu` (RTL8821CU USB WiFi), `zram`, `zsmalloc`. Mainline drivers cover the main peripherals, including the RTL8821CU (`rtw88`/`rtw8821cu`); the [7.3 build study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md) is a size proxy (board DTS, display and runtime validation are still open).
- Video Engine (Cedar) at `0x01C0E000`, version `0x1667`: JPEG/MJPEG encoding works, but there is no H.264 encoder ([investigation](https://github.com/maci0/reforge/blob/main/docs/research/ui-camera/2026-06-04-cedar-ve-encode-and-camera-fw.md)). The stock firmware encodes H.264 in software with x264.
- Camera: USB-UVC with native MJPEG, 640×480 / 1280×720.
- MCUs: 2× Nationstech N32G455 (GD32/STM32-F4 work-alike), the mainboard on `/dev/ttyS5` and the toolhead `eboard` on `/dev/ttyS1`, both running Klipper at 230400. Stock uses Klipper 0.11; mods flash 0.13 ([`ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md)).
- Display: SPI/RGB LCD, backlight through `dispdbg` and GPIO203; touch through `libts`.
- Network:
  - WiFi (`wlan0`): Realtek RTL8821CU (USB, 802.11ac 1×1) with the `8821cu` driver (primary link on this unit).
  - Ethernet (`eth0`): on-SoC EMAC (`allwinner,sunxi-gmac`, `/soc@3000000/eth@4500000`) with an external PHY (`phy-rst` GPIO) and RJ45, 100 Mbit/s (`phy-mode = rmii` caps the speed at 10/100, although the T113 GMAC supports RGMII 10/100/1000). The driver is built into the kernel (not in `lsmod`, not USB). The link is down when unplugged; bring it up with `ifconfig eth0 up` and `udhcpc`.

## Software stack
- Stock: Buildroot Linux, the Qt 4 UI `firmwareExe` (`/opt/PROGRAM/software/5.1.4/`), Klipper (`/opt/klipper`) and cloud services (FlashForge/Alibaba/NetEase/Polar). H.264 through libx264 (CPU).
- forge-x mod: a Buildroot chroot at `/data/.mod/.forge-x` that adds Moonraker (:7125), Mainsail, optional guppyscreen and the `z*` CLI. It keeps (`STOCK`) or replaces (`GUPPY`) `firmwareExe` ([`forge-x-boot-architecture.md`](forge-x-boot-architecture.md)).
- Captured codec demos (H.264 failed, JPEG worked): `demoVdecoder`, `demoVencVdec`, `encoderTest`, `vdecoderdemo`, `vencoderDemo`.

## Related
[`../reverse-engineering/`](../reverse-engineering/) · [README.md](README.md) · [forge-x-boot-architecture.md](forge-x-boot-architecture.md) · `../../lab/venc-scratch/README.md` (Cedar VE H.264/JPEG) · `../../lab/ve-kmod/` (VE/IOMMU/MBUS diag kmod).

## Consolidated security findings (stock)

Summary of the 15 findings in [`security-findings.md`](https://github.com/maci0/reforge/blob/main/docs/security-findings.md), the canonical list (keep in sync).

1. OTA packages are unsigned (MD5 only), which allows root RCE through `run.sh`; a dev HTTP update server is shipped.
2. The LAN services need no authentication: TCP 8899 (take control, upload and print gcode, identity leak) and UDP 225.0.0.9 (serial, MAC, IP and cloud binding in cleartext).
3. Cloud control is plaintext: MQTT over `ws://:8083` (no TLS) with unsigned commands.
4. Embedded secrets: default RSA private key (qrc/Polar), hardcoded HMAC log-upload secrets, zip password `FFP0286&*%root`, default UI creds `admin`/`ff123456`.
5. `curl -k` (no TLS verification); crypto, Wi-Fi and SSID paths open to shell injection; Wi-Fi credentials in cleartext.
6. No TLS pinning; `/opt/cacert.pem` is writable; telnetd is shipped (`myBin`).
7. Telemetry goes to FlashForge, Alibaba OSS, NetEase IM (China) and Polar (gcode, thumbnails, RTMP camera, full logs, status).

Whether a finding is closed, and how exposed it is, varies by deployment mode ([security-findings.md](https://github.com/maci0/reforge/blob/main/docs/security-findings.md)); signed OTA and per-device keys are proposals, not current release guarantees.
