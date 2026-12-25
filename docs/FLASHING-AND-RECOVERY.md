# Flashing, Hardware Debug & Unbrick Recovery Guide

Hardware reference for flashing, debugging, and unbricking the **FlashForge Adventurer 5M / 5M Pro** (**Allwinner T113-S3 / `sun8iw20`**, optional **T113-S4** 256 MB swap, 8 GB onboard eMMC `/dev/mmcblk0`, and **2× Nationstech N32G455** Cortex-M4F MCUs on Mainboard and Extruder Board).

> [!CAUTION]
> **Read before flashing:**
> 1. All `ad5m-decomp` build scripts are **host-only**; on-hardware boot verification of from-source images is tracked as **G12** in [`board-notes/full-firmware-rebuild-tracker.md`](board-notes/full-firmware-rebuild-tracker.md).
> 2. **Stock units have NO external FEL USB connector and NO soldered UART header.** Without soldering those internal pads, any failure preventing Linux from reaching `/opt/auto_run.sh` requires opening the enclosure and using an external eMMC reader.
> 3. **NEVER mass-erase or overwrite `0x08000000..0x0800ffff` on the Extruder Board (Eboard) N32G455** without a verified SWD dump — the 64-KiB Eboard IAP bootloader is **absent from all stock OTAs**.

![Hardware Debug Interfaces & Unbrick Recovery Flow](assets/debug-and-recovery-flow.svg)

![7.8 GiB eMMC & External N32G455 MCU Firmware Layout](assets/emmc-partition-map.svg)

---

## Table of Contents

1. [Safety & Pre-Flight Backup](#1-safety--pre-flight-backup)
2. [Flashing Methods (Normal & Partition-Level)](#2-flashing-methods-normal--partition-level)
   - [2.1 USB OTA Flash (`Adventurer5MPro-*.tgz` & `flashforge_init.sh`)](#21-usb-ota-flash-adventurer5mpro-tgz--flashforge_initsh)
   - [2.2 Live Linux / SSH / U-Boot Partition Flashing (eMMC Layout & Offsets)](#22-live-linux--ssh--u-boot-partition-flashing-emmc-layout--offsets)
   - [2.3 Flashing the Mainboard N32G455 MCU (`ttyS5` ROM ISP)](#23-flashing-the-mainboard-n32g455-mcu-ttys5-rom-isp)
   - [2.4 Flashing the Extruder Board (Eboard) N32G455 MCU (`ttyS1` 64-KiB IAP)](#24-flashing-the-extruder-board-eboard-n32g455-mcu-ttys1-64-kib-iap)
3. [Hardware Debug Interfaces & Pinouts](#3-hardware-debug-interfaces--pinouts)
   - [3.1 Allwinner T113-S3 Debug UART (`UART3` / `ttyS3`)](#31-allwinner-t113-s3-debug-uart-uart3--ttys3)
   - [3.2 Allwinner T113-S3 USB FEL Mode (`USB0` OTG)](#32-allwinner-t113-s3-usb-fel-mode-usb0-otg)
   - [3.3 Nationstech N32G455 SWD Debug Pins (Mainboard & Eboard)](#33-nationstech-n32g455-swd-debug-pins-mainboard--eboard)
4. [Unbrick & Recovery Playbook (By Failure Scenario)](#4-unbrick--recovery-playbook-by-failure-scenario)
   - [Scenario A: Broken Rootfs (`p6`) / `firmwareExe` Bootloop](#scenario-a-broken-rootfs-p6--firmwareexe-bootloop)
   - [Scenario B: Broken Kernel / DTB (`p1`), Bad U-Boot `env` (`p2`/`p3`), or Broken `/init`](#scenario-b-broken-kernel--dtb-p1-bad-u-boot-env-p2p3-or-broken-init)
   - [Scenario C: Hard Brick — Corrupted `boot0` / TOC1 / U-Boot / OP-TEE / GPT](#scenario-c-hard-brick--corrupted-boot0--toc1--u-boot--op-tee--gpt)
   - [Scenario D: Bricked Mainboard N32G455 MCU](#scenario-d-bricked-mainboard-n32g455-mcu)
   - [Scenario E: Bricked Extruder Board (Eboard) N32G455 MCU / Corrupted IAP](#scenario-e-bricked-extruder-board-eboard-n32g455-mcu--corrupted-iap)

---

## 1. Safety & Pre-Flight Backup

Complete all four checks before modifying boot-critical partitions (`boot0`, TOC1, `p1`, `p2`/`p3`, or `/init`/`rcS` on `p6`).

### 1.1 Capture & Verify a Full eMMC Backup

The 8 GB eMMC (`/dev/mmcblk0`) is **7,818,182,656 bytes** (`15,269,888` × 512 B = `7,456 MiB`).

**Option 1 — Over SSH (Forge-X / ReForge / stock telnet/SSH):**

```bash
# On host PC (stop heavy writers first; ~880 MB compressed):
ssh root@<printer-ip> "sync; dd if=/dev/mmcblk0 bs=4M" | gzip -1 > ad5m-emmc-backup.img.gz

# Verify exact uncompressed size (7,818,182,656 B) and record SHA-256:
gzip -dc ad5m-emmc-backup.img.gz | wc -c
sha256sum ad5m-emmc-backup.img.gz > ad5m-emmc-backup.img.gz.sha256
```

> [!NOTE]
> Live SSH dumps can capture dirty `p6`/`p7` ext4 journals. ReForge's [`tools/recovery/dump_golden.sh`](https://github.com/maci0/reforge/blob/main/tools/recovery/RUNBOOK.md) runs `e2fsck -fy` on carved ext4 slices and validates size + SHA-256 via `verify_dump.sh`. For a byte-exact cold capture, use an external eMMC reader or U-Boot `ums 0 mmc 0` over FEL.

**Option 2 — External eMMC reader (cold capture):**

```bash
lsblk -d -o NAME,SIZE,MODEL,TRAN   # DOUBLE-CHECK device node!
sudo dd if=/dev/<reader-dev> bs=4M status=progress | gzip -1 > ad5m-emmc-cold.img.gz
```

**Option 3 — FEL (`xfel_t113_ds` or U-Boot `ums 0 mmc 0`):** see [§3.2](#32-allwinner-t113-s3-usb-fel-mode-usb0-otg) and [Scenario C](#scenario-c-hard-brick--corrupted-boot0--toc1--u-boot--op-tee--gpt).

### 1.2 Preserve Per-Unit State (`p7` `/data/`, `printer.cfg`, `fw_printenv`)

```bash
# On printer over SSH:
mkdir -p /tmp/unit-backup
fw_printenv > /tmp/unit-backup/fw_printenv.txt                  # snum, mac, wifi_mac, bt_mac, bootcmd
cp -a /opt/config/printer.cfg /opt/config/printer.base.cfg /tmp/unit-backup/ 2>/dev/null || true
cp -a /etc/wpa_supplicant.conf /data/wpa_supplicant.conf /tmp/unit-backup/ 2>/dev/null || true
tar -czf /tmp/unit-backup.tar.gz -C /tmp unit-backup
```

- **`p7` (`UDISK`, `/data`):** User G-code, Klipper logs, Moonraker DB, Wi-Fi creds, `/data/logFiles/firmwareExe` overlay, mod chroots (`/data/.mod/.forge-x/`, `/data/.mod/.reforge/`). Leave `p7` (`LBA 2,840,588..15,269,854`) untouched when flashing `reserved-gpt.bin` or `p1`–`p6` unless wiping.
- **`printer.cfg` / `printer.base.cfg`:** Stock OTAs after `3.1.3` (`5.0.3`, `5.1.2`, `5.1.4`, `5.2.0`) omit `printer.cfg` and expect it on eMMC ([`ad5m-mcu-firmware-and-config.md`](reverse-engineering/ad5m-mcu-firmware-and-config.md)).

### 1.3 Never Erase the Eboard 64-KiB IAP Bootloader Without an SWD Dump

| Flash Range | Size | Contents | In Stock OTAs? |
|---|---:|---|---|
| `0x08000000..0x0800ffff` | **64 KiB** | FlashForge serial IAP bootloader (`Ready.` @ 115200 → `'A'` boot / `IAPCommand` flash) | **NO** |
| `0x08010000..0x0807ffff` | 448 KiB | Klipper app (`Eboard-20231012.hex`, `33,608 B`, VTOR `0x08010000`) | Yes (`control-2.2.3.tar.xz`) |

> [!WARNING]
> **NEVER** SWD mass-erase or write `0x08000000` on the Eboard without a verified SWD dump of `0x08000000..0x0800ffff` ([§3.3](#33-nationstech-n32g455-swd-debug-pins-mainboard--eboard)). UART flashing via `IAPCommand`/`eboard-iap.py` writes only from `0x08010000`.

### 1.4 Revert Hardware Tuning Before Flashing Stock Firmware

Disable **Forge-X** CPU/eMMC overclocking and **Extra RAM** (`+7,232 kB`, which edits U-Boot `bootcmd` to skip `boot_dsp0` and patches `/memreserve/` in `sunxi.dtb`) before flashing stock ([`forge-x-overclock-and-ram-mods.md`](board-notes/forge-x-overclock-and-ram-mods.md)).

---

## 2. Flashing Methods (Normal & Partition-Level)

### 2.1 USB OTA Flash (`Adventurer5MPro-*.tgz` & `flashforge_init.sh`)

Per [`board-notes/fw-upgrade-mechanisms.md`](board-notes/fw-upgrade-mechanisms.md), `/etc/init.d/rcS` launches `/opt/auto_run.sh &`, which scans FAT32 USB drives (`/dev/sda1`..`/dev/sda4`, then `/dev/sda`) mounted at `/mnt` in priority order:

1. **Path #1 — Stock Tarball (`Adventurer5MPro-*.tgz` / `Adventurer5M-*.tgz`):**
   - Copies newest matching tarball to `/data/`, extracts to `/data/update/`, runs `/data/update/flashforge_init.sh Adventurer5MPro 0024`.
   - **No cryptographic signature check** (only internal `md5sum.list`).
   - Subpackage `run.sh` effects:
     - `software-<ver>.tar.xz` → `/opt/auto_run.sh`, `/etc/init.d/rcS`, `/bin/zip`, `/sbin/iwlist`, `/bin/wifi_reconnect`, `/opt/ntpclient`, `/data/logFiles/firmwareExe`.
     - `kernel-<ver>.tar.xz` → mounts `/dev/mmcblk0p1` at `/media`, copies `uImage`, `sunxi.dtb`, `bootlogo.bmp`, `fastbootlogo.bmp` to **FAT `p1`** (not `p4`), plus `/lib/modules/8821cu.ko`, `/etc/udhcpd.conf`, `/etc/init.d/rcS`.
     - `library-<ver>.tar.xz` → `/opt/openssl-1.0.2d/`, `/opt/libffi-3.4.4/`, etc.
     - `control-<ver>.tar.xz` → MCU files (`Mainboard-20230831.bin`, `Eboard-20231012.hex`, `NationsCommand`, `IAPCommand`, `mcu.img`) + `/opt/PROGRAM/control/<ver>/Update`.
   - **Two-reboot sequence:** Exit `0` parks `auto_run.sh` (`sleep 100000`, blocking `firmwareExe`). Next boot sees `Update` (Path #3), flashes both N32G455 MCUs, calls `reboot -f`, then boots normally.
2. **Path #2 — Bare USB Script (`flashforge_init.sh` at USB root):**
   - Runs `/mnt/flashforge_init.sh Adventurer5MPro 0024` directly when no `.tgz` matches (used by ReForge live mode and rescue scripts). Exit `0` preempts stock UI; non-zero falls through to `ffstartup-arm`.

**Procedure:** Format USB drive FAT32 (MBR) → copy model-matching `Adventurer5MPro-<ver>.tgz` to root → power off → insert in front **USB-A (`USB1`)** → power on → wait for splash + automatic reboot(s) → remove drive.

> [!NOTE]
> Stock USB OTA **never touches** `boot0`, TOC1 (U-Boot/OP-TEE), `p2`/`p3` env, `p4` `boot.img`, or `p5` `dsp0`.

---

### 2.2 Live Linux / SSH / U-Boot Partition Flashing (eMMC Layout & Offsets)

Canonical 8 GB eMMC geometry (`15,269,888` sectors × `512` B = `7,818,182,656` B), verified against [`board-notes/partition-map.md`](board-notes/partition-map.md), [`tools/build/build-stock-reserved-gpt.py`](../tools/build/build-stock-reserved-gpt.py), and [`tools/build/build-stock-disk-image.py`](../tools/build/build-stock-disk-image.py):

#### Raw Reserved Prefix (`reserved-gpt.bin`, LBA `0..73,727` = `36 MiB` / `37,748,736 B`)

| Region / Artifact | Start LBA (Dec) | Start LBA (Hex) | Sectors (Dec / Hex) | Byte Offset | Exact Size | Notes |
|---|---:|---:|---:|---:|---:|---|
| Protective MBR + Primary GPT | `0` | `0x000000` | `34` / `0x22` | `0x000000000` | `17,408 B` | MBR @ LBA `0`, GPT hdr @ `1`, 7 entries @ `2` |
| **`boot0` Primary** (`boot0.bin`) | `16` | `0x000010` | `96` / `0x60` | `0x000002000` | `49,152 B` | Allwinner `eGON.BT0` SPL (DRAM init) |
| **`boot0` Backup** (`boot0.bin`) | `256` | `0x000100` | `96` / `0x60` | `0x000020000` | `49,152 B` | BROM fallback copy of `boot0` |
| `sdmmc_arg` (`MMC_PRIV_INFO`) | `24,504` | `0x005fb8` | `1` / `0x01` | `0x000bf7000` | `124 B` (1 sector) | Allwinner eMMC timing/width record |
| **TOC1 Primary** (`sunxi-package.bin`) | `24,576` | `0x006000` | `2,624` / `0xa40` | `0x000c00000` | `1,343,488 B` | U-Boot 2023 + OP-TEE + Primary DTB |
| **TOC1 Backup** (`sunxi-package-backup.bin`) | `32,800` | `0x008020` | `2,624` / `0xa40` | `0x001004000` | `1,343,488 B` | U-Boot 2025 + OP-TEE + Backup DTB |
| Logical MBR + GPT Mirror | `40,960` | `0x00a000` | `34` / `0x22` | `0x001400000` | `17,408 B` | `SUNXI_MMC_LOGICAL_OFFSET` (20 MiB) |
| **Full Prefix (`reserved-gpt.bin`)** | `0` | `0x000000` | `73,728` / `0x12000` | `0x000000000` | `37,748,736 B` | All of the above combined |

#### GPT Partitions (`p1..p7`) & Backup GPT

| Part | Name | Start LBA (Dec / Hex) | Sectors (Dec / Hex) | Exact Size | FS / Format | Active Role & Brick Tier |
|---|---|---:|---:|---:|---|---|
| **`p1`** | `boot-resource` | `73,728` / `0x012000` | `68,876` / `0x010d0c` | `35,264,512 B` (33.6 MiB) | FAT16 (`vfat`) | **Active kernel (`uImage`) + `sunxi.dtb`** + splash BMPs (`boot_uImage`). ⚠ Boot-critical |
| **`p2`** | `env` | `142,604` / `0x022d0c` | `2,048` / `0x000800` | `1,048,576 B` (1.0 MiB) | Raw U-Boot env | Primary U-Boot env (`0x20000` CRC32 slot). ⛔ Hard-brick tier without UART/FEL |
| **`p3`** | `env-redund` | `144,652` / `0x02350c` | `2,048` / `0x000800` | `1,048,576 B` (1.0 MiB) | Raw U-Boot env | Redundant U-Boot env copy. ⛔ Hard-brick tier without UART/FEL |
| **`p4`** | `boot` | `146,700` / `0x023d0c` | `70,400` / `0x011300` | `36,044,800 B` (34.4 MiB) | Android `boot.img` | **Inactive** under stock `bootcmd` (`boot_uImage` boots `p1`). ⚠ Medium |
| **`p5`** | `dsp0` | `217,100` / `0x03500c` | `2,048` / `0x000800` | `1,048,576 B` (1.0 MiB) | Raw HiFi4 ELF/bin | HiFi4 FreeRTOS DSP (`dsp0.part`). ⚠ Medium (AP still boots if bad) |
| **`p6`** | `rootfs` | `219,148` / `0x03580c` | `2,621,440` / `0x280000` | `1,342,177,280 B` (1,280 MiB) | `ext4` (`/`) | Stock Buildroot rootfs (`rootfs.ext4`). ⚠ Conditional |
| **`p7`** | `UDISK` | `2,840,588` / `0x2b580c` | `12,429,267` / `0xbda7d3` | `6,363,784,704 B` (6,069 MiB) | `ext4` (`/data`) | User data, G-code, logs, mod chroots (`udisk.ext4`). ✅ Safe tier |
| — | Backup GPT | `15,269,855` / `0xe8ffdf` | `33` / `0x000021` | `16,896 B` | GPT tail | 32 entry sectors + 1 header sector @ LBA `15,269,887` |

#### Flashing Individual Partitions from Linux / SSH (or External eMMC Reader)

> [!WARNING]
> **Never `dd` directly over a mounted `ext4` partition (`p6` `/` or `p7` `/data`) while Linux is running from it.** Flash `p6`/`p7` only from an external eMMC reader, U-Boot `ums`, or an initramfs/USB live root where the target partition is unmounted.

```bash
# Replace TARGET=/dev/mmcblk0 (on device) or TARGET=/dev/<reader-dev> (on host PC).
# Always verify with `lsblk` first!

# --- Raw early boot components (ONLY with verified backup + rehearsed recovery!) ---
dd if=boot0.bin                of="$TARGET" bs=512 seek=16    conv=fsync,notrunc   # boot0 primary
dd if=boot0.bin                of="$TARGET" bs=512 seek=256   conv=fsync,notrunc   # boot0 backup
dd if=sunxi-package.bin        of="$TARGET" bs=512 seek=24576 conv=fsync,notrunc   # TOC1 primary
dd if=sunxi-package-backup.bin of="$TARGET" bs=512 seek=32800 conv=fsync,notrunc   # TOC1 backup

# Or write the entire 36-MiB reserved prefix + primary GPT at once:
dd if=reserved-gpt.bin         of="$TARGET" bs=512 seek=0 count=73728 conv=fsync,notrunc

# --- Individual GPT partitions (by partition node or raw LBA) ---
dd if=boot-resource.part of="${TARGET}p1" bs=1M conv=fsync   # or seek=73728  bs=512
dd if=env.bin            of="${TARGET}p2" bs=1M conv=fsync   # or seek=142604 bs=512
dd if=env-redund.bin     of="${TARGET}p3" bs=1M conv=fsync   # or seek=144652 bs=512
dd if=boot.part          of="${TARGET}p4" bs=1M conv=fsync   # or seek=146700 bs=512
dd if=dsp0.part          of="${TARGET}p5" bs=1M conv=fsync   # or seek=217100 bs=512

# Only when p6 / p7 are UNMOUNTED (eMMC reader / U-Boot UMS / USB live rescue):
dd if=rootfs.ext4        of="${TARGET}p6" bs=4M conv=fsync status=progress
dd if=udisk.ext4         of="${TARGET}p7" bs=4M conv=fsync status=progress

# --- Full 7.8 GiB rebuilt sparse image (from docs/REBUILDING-FROM-SOURCE.md) ---
# (Only on an external eMMC reader or U-Boot UMS — overwrites p7 user data too!)
dd if=build/stock-os/ad5m-stock-emmc.img of="$TARGET" bs=4M conv=fsync status=progress
```

#### Flashing from the U-Boot Serial Console (`mmc write`)

From a U-Boot prompt (UART3, `115200 8N1`), load a file from a FAT32 USB stick into DRAM (`0x43000000`) and write it to eMMC (`mmc dev 0`) using **hexadecimal** LBA and sector counts:

```text
=> usb start
=> mmc dev 0

# Example 1: Restore p1 boot-resource.part (35,264,512 B = 0x10d0c sectors @ LBA 0x12000)
=> fatload usb 0 0x43000000 boot-resource.part
=> mmc write 0x43000000 0x12000 0x10d0c

# Example 2: Restore p2 env.bin & p3 env-redund.bin (1 MiB = 0x800 sectors each)
=> fatload usb 0 0x43000000 env.bin
=> mmc write 0x43000000 0x22d0c 0x800
=> mmc write 0x43000000 0x2350c 0x800

# Example 3: Restore p5 dsp0.part (1 MiB = 0x800 sectors @ LBA 0x3500c)
=> fatload usb 0 0x43000000 dsp0.part
=> mmc write 0x43000000 0x3500c 0x800

# Example 4: Restore Primary TOC1 (1,343,488 B = 0xa40 sectors @ LBA 0x6000)
=> fatload usb 0 0x43000000 sunxi-package.bin
=> mmc write 0x43000000 0x6000 0xa40

# Example 5: Restore Primary & Backup boot0 (49,152 B = 0x60 sectors @ LBA 0x10 & 0x100)
=> fatload usb 0 0x43000000 boot0.bin
=> mmc write 0x43000000 0x10 0x60
=> mmc write 0x43000000 0x100 0x60
```

> [!TIP]
> On a stock 128 MB T113-S3, DRAM cannot hold the entire 1.28 GiB `rootfs.ext4` at once. To flash `p6` (`rootfs.ext4`) or the whole disk from U-Boot, use `ums 0 mmc 0` (if enabled in your U-Boot build) over USB0, or boot into a Linux/USB rescue environment and use `dd`.

---

### 2.3 Flashing the Mainboard N32G455 MCU (`ttyS5` ROM ISP)

Mainboard **N32G455** connects via **`/dev/ttyS5`** (`uart5`, `PG4`/`PG5`) at `230400` baud. `Mainboard-20230831.bin` (`38,812 B`, Klipper v0.11.0) starts at **`0x08000000`**; flashing uses Nationstech's immutable silicon **USART ROM bootloader** (STM32 AN3155-compatible: `8E1` even parity, `0x7F` sync, `0x79` ACK / `0x1F` NACK, 256 B pages, hardware CRC-32 poly `0x04C11DB7`).

**Pre-condition:** Stop `klippy` and `firmwareExe` before touching `/dev/ttyS5`.

**Method A — Stock Path #3 (boot-time `Update` flag):** place `Mainboard-20230831.bin` + `NationsCommand` in `/opt/PROGRAM/control/<latest>/`, then `touch /opt/PROGRAM/control/<latest>/Update && sync && reboot`. On boot, `auto_run.sh` runs `/opt/PROGRAM/control/<latest>/run.sh` (`./NationsCommand -c -d --fn Mainboard-20230831.bin --v -r`).

**Method B — Open-Source [`nations-isp.py`](../br-external/package/ad5m-tools/src/nations-isp.py)** (installed as `/usr/bin/nations-isp`, symlinked as `/usr/bin/NationsCommand`):

```sh
# Dry-run: validate image & compute STM32/N32 CRC-32 without UART
nations-isp --dry-run --fn Mainboard-20230831.bin

# Flash: BOOT0=1, NRST pulse, sync @ 230400 8E1, mass-erase (-c), write 0x08000000 (-d), verify (--v), reset (-r)
nations-isp \
  -p /dev/ttyS5 -b 230400 --parity even \
  --boot0-gpio <BOOT0_GPIO> --reset-gpio <RESET_GPIO> \
  -c -d --fn Mainboard-20230831.bin --v -r
```

`GpioController` sequence (`delay_s = 0.05` / 50 ms per step):
- **Enter ISP:** `BOOT0=1` → 50 ms → `NRST=0` → 50 ms → `NRST=1` → 50 ms → `0x7F` sync.
- **Exit to app (`-r`):** `BOOT0=0` → 50 ms → `NRST=0` → 50 ms → `NRST=1` → 50 ms (or `CMD_GO 0x08000000` if no GPIOs passed).

> [!IMPORTANT]
> **Verify `--boot0-gpio` / `--reset-gpio`:** Linux sysfs GPIO numbers for Mainboard `BOOT0`/`NRST` are not in `kernel.dts` or hardcoded in `nations-isp.py`. Confirm for your board revision (inspect `NationsCommand` or trace `/sys/class/gpio`) before passing them, or use stock `NationsCommand` / manual strapping.

> [!NOTE]
> **Klipper v0.11 ↔ v0.13 coupling:** Flashing v0.13 MCU firmware requires aligned host Klipper and `printer.cfg` (`max_accel_to_decel` vs `minimum_cruise_ratio`, loadcell/TVOC). Downgrade both MCUs to v0.11 before returning to stock ([`ad5m-mcu-firmware-and-config.md`](reverse-engineering/ad5m-mcu-firmware-and-config.md)).

---

### 2.4 Flashing the Extruder Board (Eboard) N32G455 MCU (`ttyS1` 64-KiB IAP)

The Extruder Board (toolhead) **Nationstech N32G455** connects to the T113-S3 via **`/dev/ttyS1`** (`uart1`, T113 pins `PG6`/`PG7`).

- **Power-on behavior:** Unlike the Mainboard, the Eboard powers up into FlashForge's resident **64-KiB IAP bootloader (`0x08000000..0x0800ffff`)**, which loops emitting `Ready.` (or `Ready\r\n`) at **`115200 8E1`** (even parity) until the host either:
  - Sends **`A` (`0x41`)** and receives `ACK` (`0x06`) to jump to the Klipper application at **`0x08010000`** (which then communicates at **`230400 8N1`**), **or**
  - Sends **`C` (`0x43`)** to initiate an IAP firmware transfer (`IAPCommand` / `flash_iap.py`).
- **Warm-reset bypass (`BKP_DR1 == 0x1234`):** On `FIRMWARE_RESTART`, stock Eboard [`armcm_reset()`](../lab/mcu-rebrew/src/mcu_boot/cmsis_irq.c#L74-L84) writes `0x1234` to `BKP_DAT1` (`0x40006C04`) before `NVIC_SystemReset()`, causing the bootloader to skip waiting and jump directly to `0x08010000`. A cold power-cycle (or reset without `0x1234`) leaves the bootloader resident.
- **Stock firmware:** `Eboard-20231012.hex` (`94,590 B` Intel HEX → `33,608 B` decoded binary at **`0x08010000`**, Klipper v0.11.0).
- **Full specification & N32G455 datasheets:** See [`docs/board-notes/eboard-iap-bootloader.md`](board-notes/eboard-iap-bootloader.md).

> [!CAUTION]
> **NEVER flash an image linked at `0x08000000` or erase `0x08000000..0x0800ffff` on the Eboard without a verified SWD backup of the 64-KiB IAP bootloader.** Always verify with `--dry-run` that the Intel-HEX `base` address is `0x08010000`.

**Pre-condition:** Stop Klipper (`klippy`) and `firmwareExe` so `/dev/ttyS1` is free, and ensure the Eboard is in its IAP bootloader (cold power-on, or reset into IAP).

**Method A — Stock `IAPCommand`:**
```sh
/opt/PROGRAM/control/<latest>/IAPCommand /opt/PROGRAM/control/<latest>/Eboard-20231012.hex /dev/ttyS1
```

**Verified stock `IAPCommand` wire protocol** *(from Ghidra decompilation of `IAPCommand` + hardware-verified `djvalic/kiln-os` `tools/flash_iap.py`; see [`eboard-iap-bootloader.md`](board-notes/eboard-iap-bootloader.md))*:**
- **Serial:** `115200 8E1` (even parity, `INPCK` clear).
- **Sync:** Host sends `'C'` (`0x43`) once/sec → MCU replies `0x06` (`ACK`, ready) or `0x07` (`"Update :HD"`, skip).
- **1,030-byte XMODEM-1K frames** (written sequentially from `0x08010000`; flasher sends no addresses):
  `0x01 (SOH) | seq(1) | valid_len(2 LE, 1..1024) | data(1024, 0xFF-padded) | crc16_ccitt_xmodem(2 LE, poly 0x1021 init 0x0000)` → MCU replies `0x06` (`ACK`) or `0x15` (`NAK`, retry only on explicit `NAK`).
- **Finish:** Host sends `0x04` (`EOT`) → `0x06` (`ACK`), then `'A'` (`0x41`) → `0x06` (`ACK`) to boot `0x08010000`.

**Method B — Open-Source [`eboard-iap.py`](../br-external/package/ad5m-tools/src/eboard-iap.py) (installed as `/usr/bin/eboard-iap` and symlinked as `/usr/bin/IAPCommand` in the stock-ABI rootfs):**

```sh
# 1. Dry-run: parse Intel-HEX and confirm base=0x08010000 + CRC16-CCITT
eboard-iap --dry-run Eboard-20231012.hex
# Expect: base=0x08010000 size=33608 ...

# 2. Flash over /dev/ttyS1 @ 115200 8E1 (verified 1,030-byte XMODEM-1K IAPCommand protocol)
eboard-iap Eboard-20231012.hex /dev/ttyS1
```

> [!IMPORTANT]
> **1:1 factory Eboard IAP rebuild & clean-room GCC drop-in available:** If an Eboard's `0x08000000..0x0800FFFF` bootloader slot is ever erased, you can now rebuild either the **1:1 byte-identical factory bootloader** (`build/eboard-iap-rebrew/out/eboard_iap_factory_64k.bin`, `9,356/9,356 B` SHA-256 `8b28b92a…`, via `make test-eboard-iap` in [`lab/eboard-iap-rebrew/`](../lab/eboard-iap-rebrew/README.md)) or the **clean-room GCC drop-in** (`build/mcu-rebrew/out/eboard_iap_64k.bin`, `1,220 B` → `64 KiB`, via `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify`) and flash it via SWD at `0x08000000` — see [`eboard-iap-bootloader.md`](board-notes/eboard-iap-bootloader.md).

---

## 3. Hardware Debug Interfaces & Pinouts

### 3.1 Allwinner T113-S3 Debug UART (`UART3` / `ttyS3`)

Verified directly from [`br-external/board/ad5m/stock/kernel.dts`](../br-external/board/ad5m/stock/kernel.dts), [`br-external/board/ad5m/stock/environment.txt`](../br-external/board/ad5m/stock/environment.txt), and [`tools/build/patches/stock-uboot-2023.patch`](../tools/build/patches/stock-uboot-2023.patch):

| T113-S3 UART | MMIO Base | SoC Pins | Linux Device | Stock DTB Status | Function on AD5M / 5M Pro |
|---|---|---|---|---|---|
| `UART0` | `0x02500000` | `PF2`, `PF4` | `/dev/ttyS0` | `disabled` | Unused in stock firmware |
| **`UART1`** | `0x02500400` | `PG6`, `PG7` | **`/dev/ttyS1`** | **`okay`** | Extruder Board (Eboard) N32G455 (`115200` IAP / `230400` Klipper) |
| `UART2` | `0x02500800` | `PE2`, `PE3` | `/dev/ttyS2` | `disabled` | Unused |
| **`UART3`** | `0x02500c00` | **`PG8`, `PG9`** | **`/dev/ttyS3`** | **`okay`** | **Debug Console** (`115200 8N1` — `boot0`, U-Boot `uart_port=3`, Linux `console=ttyS3,115200`, BusyBox `getty`) |
| `UART4` | `0x02501000` | — | `/dev/ttyS4` | `disabled` | Unused |
| **`UART5`** | `0x02501400` | `PG4`, `PG5` | **`/dev/ttyS5`** | **`okay`** | Mainboard N32G455 (`230400` Klipper / `8E1` ROM ISP) |

> [!NOTE]
> Some community guides informally refer to the mainboard debug header as "UART0". Electrically and in stock `boot0` / U-Boot (`uart_port = 3`) / Linux (`console=ttyS3,115200`), the active console is **`UART3` (`PG8` / `PG9`)**.

**Hardware connection & safety:**
- **Logic level:** **3.3 V TTL ONLY.** **NEVER connect 5 V** — 5 V on `PG8`/`PG9` can destroy the T113-S3.
- **Serial:** `115200 8N1`, no flow control (`screen /dev/ttyUSB0 115200` or `picocom -b 115200 /dev/ttyUSB0`).
- **Location:** Unpopulated pads near T113-S3, adjacent to internal `USB0` pads.
- **Wiring:** `Adapter RX → Board TX`, `Adapter TX → Board RX`, `Adapter GND → Board GND`; leave `VCC`/`3V3` disconnected. Verify `GND` continuity (power off) and silkscreen before powering on.

**Boot-time console keys** (`stock-boot0-reconstruction.patch`, `environment.txt`):
- **`boot0` (first ~0.5 s):** `2` → BROM FEL (`goto _BOOT_ERROR`); `d` → verbose (`debug_mode = 8`); `q` → quiet (`debug_mode = 0`).
- **U-Boot (`bootdelay=3`):** Enter or `s` → `=>` shell.

---

### 3.2 Allwinner T113-S3 USB FEL Mode (`USB0` OTG)

FEL is Allwinner's mask-ROM USB recovery protocol (`VID:PID = 1f3a:efe8`, chip ID `0x00185900`). As documented in [`board-notes/t113-s4-256mb-ram-upgrade.md`](board-notes/t113-s4-256mb-ram-upgrade.md) and [`reforge`'s brick-safe kernel test paths](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-brick-safe-kernel-test-paths.md):

#### Hardware Prerequisites
1. **Solder internal `USB0` pads:** BROM routes FEL only to **`USB0` (MUSB OTG)**; front USB-A is **`USB1` (host-only)**. `USB0` is broken out only to unpopulated pads near T113-S3 (community uses JST PH2.0 5-pin or 4-pin PBS2-04).
2. **Safe USB-FEL cable:** wire **`D−`**, **`D+`**, **`GND`** to USB-A; **leave `5V` (red) DISCONNECTED** when powered by printer PSU (reversing `5V`/`GND` or back-powering can destroy the board). Verify `GND` continuity (power off) and silkscreen before soldering.

#### Three Ways to Enter FEL Mode

| Method | Requires UART? | Works if `boot0` is Corrupt? | Procedure |
|---|:---:|:---:|---|
| **1. U-Boot `efex`** | Yes | No | Interrupt U-Boot (`bootdelay=3`) on UART3, then run `=> efex`. |
| **2. `boot0` key `'2'`** | Yes | No | Hold/spam **`2`** on UART3 immediately at power-on (`boot0` jumps to BROM FEL). |
| **3. eMMC CMD/CLK-to-GND** | **No** | **Yes** (or automatic) | Hold a momentary button shorting the **eMMC `CMD` line to `GND`** (per Dark Simpson's T113-S4 manual in [`t113-s4-256mb-ram-upgrade.md`](board-notes/t113-s4-256mb-ram-upgrade.md)) — or the standard Allwinner **eMMC `CLK`-to-`GND`** fallback — during power-on. BROM fails to read `boot0` and falls through to FEL. Release the button once enumerated. *(Verify the exact eMMC trace/resistor on your board revision with a multimeter before probing!)* |

*(If `boot0` in both eMMC slots is already corrupted/erased, BROM automatically enters FEL at power-on without any button.)*

#### Host Verification (`xfel` / `sunxi-fel`)

On Linux, install [`xboot/xfel`](https://github.com/xboot/xfel) (`v1.2+`, which includes `chips/r528_t113.c`) or `sunxi-tools` (`sunxi-fel`). On Windows, bind `1f3a:efe8` to **WinUSB** via Zadig.

```bash
# 1. Confirm USB enumeration
lsusb | grep -i 1f3a:efe8
# Expect: Bus ... Device ...: ID 1f3a:efe8 Allwinner Technology

# 2. Verify FEL communication (chip ID 0x00185900 = R528/T113)
sudo xfel ver
# Expect: AWUSBFEX ID=0x00185900(R528/T113) dflag=0x44 dlength=0x08 scratchpad=0x00045000

# (Equivalent with sunxi-tools if T113 support is built in:)
sudo sunxi-fel ver

# 3. Initialize 128 MB SiP DRAM (stock T113-S3) and verify RAM access
sudo xfel ddr t113-s3
sudo xfel hexdump 0x40000000 0x10
```

> [!NOTE]
> For **T113-S4 (256 MB RAM swap)** units, see [`board-notes/t113-s4-256mb-ram-upgrade.md`](board-notes/t113-s4-256mb-ram-upgrade.md) for `xfel_t113_ds` direct-eMMC flashing (`0x00002000` / `0x00020000` for 256 MB `boot0`, `0x01004000` for the buzzer-fix TOC1).

---

### 3.3 Nationstech N32G455 SWD Debug Pins (Mainboard & Eboard)

Both the Mainboard MCU and the Extruder Board (Eboard) MCU are **Nationstech N32G455** (ARM Cortex-M4F, Thumb-2, 512 KiB internal Flash starting at `0x08000000`, SRAM at `0x20000000`, **3.3 V logic**).

#### Verified N32G455 Silicon SWD Pinout

| Signal | N32G455 Pin | Function | Connection to Debugger (ST-Link / J-Link / CMSIS-DAP) |
|---|---|---|---|
| **`SWDIO`** | **`PA13`** | Serial Wire Data I/O | `SWDIO` |
| **`SWCLK`** | **`PA14`** | Serial Wire Clock | `SWCLK` |
| **`NRST`** | **`NRST`** | Hardware Reset (active-low) | `NRST` *(strongly recommended for connect-under-reset)* |
| **`3V3`** | `VDD` | 3.3 V logic reference | `VTref` *(sense only — do NOT dual-power the board if printer PSU is on!)* |
| **`GND`** | `VSS` | Ground reference | `GND` |
| **`BOOT0`** | `BOOT0` | Boot mode (`0` = Flash, `1` = ROM ISP) | Tie HIGH + reset if firmware disables SWD or enters low-power sleep |

> [!IMPORTANT]
> **PCB Header Verification Required:** The physical pin order and connector/test-pad layout of the SWD headers on the Mainboard and Extruder Board PCBs vary by hardware revision and are **not** pin-mapped in this repository. With power **OFF**, use a multimeter in continuity mode to identify `GND`, `3V3`, and trace `PA13` (`SWDIO`), `PA14` (`SWCLK`), and `NRST` directly to the N32G455 package pins before attaching a debug probe.

#### Dumping Flash via SWD (Capturing the Missing 64-KiB Eboard IAP!)

Because ARM Cortex-M4F SWD memory reads (`dump_image`) go directly through the standard CoreSight AHB-AP, **stock upstream OpenOCD can dump flash from either N32G455 without needing a Nationstech-specific flash write driver**:

```bash
# Using ST-Link V2/V3 (swap interface/stlink.cfg for interface/cmsis-dap.cfg or interface/jlink.cfg).
# Connect SWDIO (PA13), SWCLK (PA14), NRST, GND (+ VTref if required by probe).

# 1. Dump the missing 64-KiB Eboard IAP bootloader (0x08000000..0x0800ffff)
openocd \
  -f interface/stlink.cfg \
  -c "transport select hla_swd" \
  -c "source [find target/swj-dp.tcl]" \
  -c "swj_newdap n32g455 cpu -irlen 4" \
  -c "dap create n32g455.dap -chain-position n32g455.cpu" \
  -c "target create n32g455.cpu cortex_m -dap n32g455.dap" \
  -c "adapter speed 1000" \
  -c "reset_config srst_only connect_assert_srst" \
  -c "init; halt" \
  -c "dump_image eboard_iap_64k.bin 0x08000000 0x10000" \
  -c "dump_image eboard_full_512k.bin 0x08000000 0x80000" \
  -c "resume; shutdown"

# 2. Verify the dump is NOT blank (0xFF) or read-out-protected (0x00):
hexdump -C -n 64 eboard_iap_64k.bin
# Word 0 (0x00..0x03) should be a valid SRAM initial SP (0x2000xxxx..0x2002xxxx),
# Word 1 (0x04..0x07) should be a Thumb Reset_Handler in 0x0800xxxx (odd address)!
sha256sum eboard_iap_64k.bin eboard_full_512k.bin
```

*(Note: For CMSIS-DAP or J-Link, replace `transport select hla_swd` with `transport select swd`. If FlashForge enabled N32G455 RDP / flash read protection on a given board, `dump_image` will either fail with AHB-AP fault or read all zeros — do NOT disable RDP blindly, as clearing RDP on Cortex-M4 chips triggers a **mass erase** that destroys the 64-KiB IAP!)*

#### Flashing / Unbricking N32G455 via SWD (`pyocd` / OpenOCD / J-Link)

Writing internal flash requires an N32G455 flash programming algorithm (not just raw AHB-AP reads). The cleanest open-source workflow is **`pyocd`** with Nationstech's official CMSIS-Pack:

```bash
# One-time setup: install pyocd + Nationstech N32G45x CMSIS-Pack
pipx install pyocd
pyocd pack update
pyocd pack install Nationstech.N32G45x_DFP

# Always dump first before writing!
pyocd cmd -t n32g455vel7 -c "savemem 0x08000000 0x10000 eboard_iap_64k.bin"

# Flash Mainboard MCU at 0x08000000:
pyocd load -t n32g455vel7 --base-address 0x08000000 Mainboard-20230831.bin

# Flash Eboard Klipper app at 0x08010000 (preserves 64-KiB IAP at 0x08000000!):
pyocd load -t n32g455vel7 Eboard-20231012.hex

# Restore Eboard 64-KiB IAP from a previously captured SWD dump:
pyocd load -t n32g455vel7 --base-address 0x08000000 eboard_iap_64k.bin
```

*(If using a Nationstech-patched OpenOCD build with `target/n32g45x.cfg`, use `flash read_bank 0 dump.bin 0 0x10000` to dump and `program Mainboard-20230831.bin 0x08000000 verify reset exit` or `program Eboard-20231012.hex verify reset exit` to flash. Confirm the exact N32G455 package/flash suffix printed on your chip — e.g., `N32G455VEL7` / `N32G455REL7` — when selecting the `pyocd` target.)*

---

## 4. Unbrick & Recovery Playbook (By Failure Scenario)

### Quick Triage Table

| Symptom | Most Likely Cause | Jump To |
|---|---|---|
| Splash appears, network/SSH up (or USB drive LED blinks), UI crashes/loops or Klipper fails | Broken `p6` rootfs, bad mod hook, or corrupt `firmwareExe` | **[Scenario A](#scenario-a-broken-rootfs-p6--firmwareexe-bootloop)** |
| U-Boot prints on UART3, then hangs/panics loading kernel, DTB, or `/init`; no SSH, USB OTA never runs | Corrupt `p1` `uImage`/`sunxi.dtb`, bad `p2`/`p3` U-Boot env, or broken `/init` | **[Scenario B](#scenario-b-broken-kernel--dtb-p1-bad-u-boot-env-p2p3-or-broken-init)** |
| Completely dead / black screen / silent UART3 (or `boot0` error), no U-Boot prompt | Corrupt `boot0`, TOC1 (U-Boot/OP-TEE), or GPT | **[Scenario C](#scenario-c-hard-brick--corrupted-boot0--toc1--u-boot--op-tee--gpt)** |
| Linux boots fine, Klipper reports `mcu 'mcu': Unable to connect` on `/dev/ttyS5` | Bad/erased Mainboard N32G455 firmware | **[Scenario D](#scenario-d-bricked-mainboard-n32g455-mcu)** |
| Linux boots fine, Klipper reports `mcu 'eboard': Unable to connect` on `/dev/ttyS1` (toolhead dark) | Eboard stuck in IAP, corrupt app (`0x08010000`), or erased 64-KiB IAP | **[Scenario E](#scenario-e-bricked-extruder-board-eboard-n32g455-mcu--corrupted-iap)** |

---

### Scenario A: Broken Rootfs (`p6`) / `firmwareExe` Bootloop

**Precondition:** Bootloader (`boot0` + U-Boot) and `p1` kernel/DTB still boot into Linux userspace (`rcS` / `auto_run.sh` or SSH).

1. **Try SSH or UART3 `getty` first (fastest):**
   - If Forge-X or ReForge is installed, bypass the mod overlay by creating its failsafe marker and rebooting:
     ```sh
     # ReForge:
     touch /data/.mod/.reforge/SKIP_MOD && sync && reboot
     # Forge-X (revert bad /etc/preinit or S00init hook):
     rm -f /etc/preinit && sync && reboot
     ```
   - If `/data/logFiles/firmwareExe` is corrupt (stock UI bootloop), remove the overlay copy so stock falls back to `/opt/PROGRAM/software/<ver>/firmwareExe`:
     ```sh
     rm -f /data/logFiles/firmwareExe && sync && reboot
     ```
2. **USB Stock OTA Recovery (RUNBOOK Path A — works without SSH or UART):**
   - Put a known-good stock `Adventurer5MPro-<ver>.tgz` (matching your model) on a FAT32 USB drive.
   - Power off, insert into the front USB-A port, and power on. `/opt/auto_run.sh` extracts and runs `flashforge_init.sh` before `firmwareExe` ever starts.
3. **Bare USB Rescue Script (Path #2):**
   - If you need to repair a single broken file on `p6` without SSH, place a minimal executable `flashforge_init.sh` at the root of a FAT32 USB drive (returning `0` after copying/fixing the file and calling `sync; reboot`).
4. **Full `p6` (`rootfs.ext4`) Reflash:**
   - If `p6` ext4 is severely corrupted, do **not** `dd` over a mounted `/`. Boot via an external eMMC reader (or FEL → U-Boot `ums`) and write a clean `rootfs.ext4` to `p6` (`LBA 219,148`, `2,621,440` sectors), leaving `p7` (`/data`) untouched.

---

### Scenario B: Broken Kernel / DTB (`p1`), Bad U-Boot `env` (`p2`/`p3`), or Broken `/init`

**Symptom:** U-Boot runs on UART3 (`115200 8N1`), but Linux panics, hangs, or never starts userspace (e.g., bad `fw_setenv init=...`, bad `bootcmd`, or corrupted `uImage`/`sunxi.dtb` on `p1`).

> [!IMPORTANT]
> **No UART mod installed?** Without UART3 access, you cannot reach the U-Boot prompt — skip directly to **[Scenario C](#scenario-c-hard-brick--corrupted-boot0--toc1--u-boot--op-tee--gpt)** (FEL or external eMMC reader).

1. **Interrupt U-Boot on UART3 (`115200 8N1`):**
   - Power on and press **Enter** / **`s`** during `bootdelay=3` to reach `=>`.
2. **Fix a bad U-Boot environment (`p2`/`p3`):**
   ```text
   => printenv bootcmd boot_uImage init mmc_root
   # Restore stock compiled-in defaults (or fix the specific bad variable):
   => env default -a
   => setenv init /init
   => setenv bootcmd "run setargs_mmc boot_dsp0 boot_uImage"
   => saveenv
   => reset
   ```
   *(Remember: `p3` `env-redund` only triggers fallback on a **CRC32 error**; a validly saved bad `init=` or `bootcmd` must be corrected manually at the U-Boot prompt or overwritten with `env.bin`.)*
3. **Test-boot a known-good `uImage` + `sunxi.dtb` from USB (zero eMMC writes):**
   - Copy known-good `uImage` and `sunxi.dtb` onto a FAT32 USB drive in the front USB-A port:
   ```text
   => usb start
   => run setargs_mmc
   => fatload usb 0 0x43000000 uImage
   => fatload usb 0 0x44864e70 sunxi.dtb
   => fdt resize
   => bootm 0x43000000 - 0x44864e70
   ```
   *(If your network + TFTP server are configured on `eth0`, `tftp 0x43000000 uImage` and `tftp 0x44864e70 sunxi.dtb` work identically.)*
4. **Permanently restore `p1` (`boot-resource.part`) or `p2`/`p3` (`env.bin`) from U-Boot:**
   ```text
   => usb start
   => mmc dev 0
   => fatload usb 0 0x43000000 boot-resource.part
   => mmc write 0x43000000 0x12000 0x10d0c
   => reset
   ```
   Alternatively, once booted into Linux via step 3, mount `/dev/mmcblk0p1` and copy clean `uImage` and `sunxi.dtb` directly into it, then `sync && reboot`.

---

### Scenario C: Hard Brick — Corrupted `boot0` / TOC1 / U-Boot / OP-TEE / GPT

**Symptom:** Printer does not reach U-Boot at all (silent UART3, `boot0` checksum error, or completely wiped eMMC).

#### Recovery Path C1 — Allwinner USB FEL Mode (Requires `USB0` Solder Mod)

1. **Enter FEL mode:**
   - Connect your USB-FEL cable (`D−`, `D+`, `GND` — **NO 5V!**) to the internal `USB0` header.
   - If `boot0` is still partially alive, hold the **eMMC `CMD`-to-`GND`** (or `CLK`-to-`GND`) button while powering on, then release once `lsusb` shows `1f3a:efe8`. (If both `boot0` slots are corrupt, BROM enters FEL automatically.)
   - Confirm with `sudo xfel ver` → `AWUSBFEX ID=0x00185900(R528/T113)`.

2. **Restore `boot0` and TOC1 directly via `xfel_t113_ds` (Dark Simpson's direct-eMMC fork):**
   ```bash
   xfel_t113_ds extra sdmmc um3 sm0 detect
   # Restore primary & backup boot0 (49,152 B each)
   xfel_t113_ds extra sdmmc um3 sm0 write 0x00002000 boot0.bin
   xfel_t113_ds extra sdmmc um3 sm0 write 0x00020000 boot0.bin
   # Restore primary & backup TOC1 (1,343,488 B each)
   xfel_t113_ds extra sdmmc um3 sm0 write 0x00c00000 sunxi-package.bin
   xfel_t113_ds extra sdmmc um3 sm0 write 0x01004000 sunxi-package-backup.bin
   ```

3. **Alternative — Boot U-Boot over FEL into RAM (`xfel` / `sunxi-fel`) and restore via `ums` / `fastboot` / `mmc write`:**
   ```bash
   # Initialize DRAM and boot a FEL-capable U-Boot SPL+U-Boot image over USB0:
   sudo xfel ddr t113-s3
   sudo xfel uboot u-boot-sunxi-with-spl.bin
   # (Or with sunxi-fel: sudo sunxi-fel -p uboot u-boot-sunxi-with-spl.bin)
   ```
   Then, on the UART3 U-Boot prompt:
   - **USB Mass Storage mode** (if `CONFIG_CMD_USB_MASS_STORAGE` is enabled): run `=> ums 0 mmc 0`. The entire eMMC appears as `/dev/sdX` on your host PC — restore `reserved-gpt.bin` (36 MiB @ LBA `0`, preserving `p1..p7`) or the full `ad5m-stock-emmc.img` / `golden.img.gz` with `dd`.
   - **Fastboot mode** (stock U-Boot defines `boot_fastboot=fastboot`): run `=> fastboot` and flash partitions over USB0.
   - **Direct `mmc write`:** Load `reserved-gpt.bin` / `boot0.bin` / `sunxi-package.bin` from USB1 via `usb start; fatload usb 0 ...` and write using the hex LBAs in [Section 2.2](#22-live-linux--ssh--u-boot-partition-flashing-emmc-layout--offsets).

#### Recovery Path C2 — External eMMC Reader (RUNBOOK Path B — No `USB0` / UART Mod)

If your unit has no `USB0` or UART solder mods, this is the canonical recovery path from [`reforge/tools/recovery/RUNBOOK.md`](https://github.com/maci0/reforge/blob/main/tools/recovery/RUNBOOK.md):

1. Power off and **unplug mains power**. Open the enclosure and attach an external eMMC reader/adapter to the eMMC chip or reader pads.
2. Connect the reader to your host PC and identify its block device (**triple-check** to avoid overwriting your host OS drive!):
   ```bash
   lsblk -d -o NAME,SIZE,MODEL,TRAN
   ```
3. Write your verified backup (`ad5m-emmc-backup.img.gz` / `golden.img.gz`) or rebuilt whole-disk image (`ad5m-stock-emmc.img` from [`REBUILDING-FROM-SOURCE.md`](REBUILDING-FROM-SOURCE.md)):
   ```bash
   # From a compressed golden backup (7,818,182,656 B uncompressed):
   gzip -dc ad5m-emmc-backup.img.gz | sudo dd of=/dev/<reader-dev> bs=4M conv=fsync status=progress

   # Or from a rebuilt sparse image:
   sudo dd if=build/stock-os/ad5m-stock-emmc.img of=/dev/<reader-dev> bs=4M conv=fsync status=progress

   # Or restore ONLY the 36-MiB boot+GPT prefix (preserving p1..p7 data!):
   sudo dd if=build/stock-os/reserved-gpt.bin of=/dev/<reader-dev> bs=512 seek=0 count=73728 conv=fsync,notrunc
   ```
4. Safely unmount/eject the reader, reassemble the printer, and power on.

---

### Scenario D: Bricked Mainboard N32G455 MCU

**Good news:** Because the Mainboard N32G455 boots into Nationstech's **mask-ROM USART ISP bootloader** whenever `BOOT0 = 1` at reset, it **cannot be permanently bricked by a bad flash image**.

1. **Primary Recovery — Reflash via Linux `/dev/ttyS5` ROM ISP:**
   - Stop Klipper (`klippy`) and `firmwareExe`.
   - Run `nations-isp.py` (with verified `--boot0-gpio` / `--reset-gpio`, or stock `NationsCommand`):
     ```sh
     nations-isp -p /dev/ttyS5 -b 230400 --parity even \
       --boot0-gpio <BOOT0_GPIO> --reset-gpio <RESET_GPIO> \
       -c -d --fn Mainboard-20230831.bin --v -r
     ```
   - Alternatively, trigger stock Path #3 (`touch /opt/PROGRAM/control/<latest>/Update && reboot`).
2. **Fallback — SWD Reflash (if `/dev/ttyS5` or T113-S3 BOOT0/NRST GPIOs are damaged):**
   - Attach ST-Link / J-Link / CMSIS-DAP to Mainboard N32G455 `PA13` (`SWDIO`), `PA14` (`SWCLK`), `NRST`, `GND` (see [Section 3.3](#33-nationstech-n32g455-swd-debug-pins-mainboard--eboard)) and flash `Mainboard-20230831.bin` at `0x08000000`:
     ```bash
     pyocd load -t n32g455vel7 --base-address 0x08000000 Mainboard-20230831.bin
     ```

---

### Scenario E: Bricked Extruder Board (Eboard) N32G455 MCU / Corrupted IAP

First, **check whether the Eboard is actually bricked or simply waiting in its IAP bootloader** after a cold power-on!

1. **Check 1 — Is the Eboard just waiting for the `'A'` boot handshake?**
   - Stop Klipper / `firmwareExe` and listen on `/dev/ttyS1` at **115200 8N1**:
     ```sh
     stty -F /dev/ttyS1 115200 raw -echo
     timeout 3 cat /dev/ttyS1 | hexdump -C
     ```
   - If you see `Ready.\r\n` repeating, the **64-KiB IAP bootloader is healthy**! Send `'A'` (`0x41`) — e.g. via `reforge-boot-eboard`, Forge-X `boot_mcu`, or `eboard_run` — and confirm the Eboard replies `0x01`/`0x06` and starts Klipper at `230400` baud.
2. **Check 2 — IAP intact (`Ready.` seen), but Klipper app (`0x08010000`) is corrupt:**
   - Reflash `Eboard-20231012.hex` over `/dev/ttyS1` (preserving the 64-KiB IAP at `0x08000000`):
     ```sh
     eboard-iap --dry-run Eboard-20231012.hex   # confirm base=0x08010000
     eboard-iap Eboard-20231012.hex /dev/ttyS1
     ```
     *(Or use stock `IAPCommand Eboard-20231012.hex /dev/ttyS1`.)*
3. **Check 3 — 64-KiB IAP (`0x08000000..0x0800ffff`) is erased or corrupted (no `Ready.` at 115200, no Klipper at 230400):**
   - Attach an SWD debugger (ST-Link / J-Link / CMSIS-DAP) to the Eboard N32G455 `PA13` (`SWDIO`), `PA14` (`SWCLK`), `NRST`, `GND` (see [Section 3.3](#33-nationstech-n32g455-swd-debug-pins-mainboard--eboard); hold `BOOT0 = 1` + reset if SWD is locked out).
   - **If you have a previously captured SWD dump of the 64-KiB IAP (`eboard_iap_64k.bin`):**
     ```bash
     # 1. Restore the 64-KiB IAP bootloader at 0x08000000
     pyocd load -t n32g455vel7 --base-address 0x08000000 eboard_iap_64k.bin
     # 2. Restore the Klipper app at 0x08010000
     pyocd load -t n32g455vel7 Eboard-20231012.hex
     ```
   - **If you do NOT have an SWD backup:** You can rebuild the **1:1 byte-identical factory 64-KiB IAP** (`build/eboard-iap-rebrew/out/eboard_iap_factory_64k.bin` via `make test-eboard-iap` in [`lab/eboard-iap-rebrew/`](../lab/eboard-iap-rebrew/README.md)) or the **clean-room GCC drop-in** (`build/mcu-rebrew/out/eboard_iap_64k.bin` via `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify`) and flash it at `0x08000000` via SWD. Alternatively, you can compile a Klipper N32G455 Eboard image linked at **`0x08000000`** and flash it directly via SWD (boots straight into Klipper at `230400` baud without the `Ready.`/`A` handshake).

---

## See Also

- [`REBUILDING-FROM-SOURCE.md`](REBUILDING-FROM-SOURCE.md) — Building every L0–L4 component and the 7.8 GiB eMMC image from source
- [`board-notes/partition-map.md`](board-notes/partition-map.md) — Canonical eMMC partition map and brick-safety boundary
- [`board-notes/fw-upgrade-mechanisms.md`](board-notes/fw-upgrade-mechanisms.md) — Detailed teardown of all 5 stock upgrade paths
- [`board-notes/t113-s4-256mb-ram-upgrade.md`](board-notes/t113-s4-256mb-ram-upgrade.md) — T113-S4 256 MB SoC swap, USB0/FEL wiring, and `xfel_t113_ds` flashing
- [`board-notes/forge-x-overclock-and-ram-mods.md`](board-notes/forge-x-overclock-and-ram-mods.md) — CPU/eMMC overclocking, Extra RAM, and trial-boot rollback contract
- [`reverse-engineering/ad5m-mcu-firmware-and-config.md`](reverse-engineering/ad5m-mcu-firmware-and-config.md) — Stock Klipper v0.11 vs v0.13 MCU firmware and `printer.cfg` baselines
- [`lab/mcu-rebrew/README.md`](../lab/mcu-rebrew/README.md) — N32G455 Mainboard & Eboard decompilation workspace
- [`maci0/reforge` `tools/recovery/RUNBOOK.md`](https://github.com/maci0/reforge/blob/main/tools/recovery/RUNBOOK.md) — ReForge golden dump & Path A / Path B recovery runbook
