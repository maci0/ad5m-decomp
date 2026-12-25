# Stock Rootfs Provenance — Tina SDK vs. FlashForge

Breakdown of `mmcblk0p6` (~1.3 GB ext4) between **Allwinner Tina SDK** ([`T113-Linux-Auto-v1.1`](https://github.com/Allwinner-Homlet/T113-Linux-Auto-v1.1), HTTP 404 on 2026-11-13; Buildroot-derived "Allwinner KunoOS Platform") and **FlashForge** additions, for Mode 3 rootfs design. Kernel lineage: [`stock-kernel-genealogy.md`](../reverse-engineering/stock-kernel-genealogy.md).

**Source:** `tools/recovery/forge-x-20260531-152104.img.gz` (`p6`, via `debugfs`). This is a modded capture (forge-x adds/patches `/opt`, `/bin`, `/etc` — [install footprint](forge-x-boot-architecture.md#install-footprint--which-stock-files-it-touches)); use clean-stock hashes from [stock-bringup-rebuild.md](stock-bringup-rebuild.md) for strict provenance.

## Tina / Buildroot Indicators

| Signal | Meaning |
|---|---|
| `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM` (1,336 B) | Buildroot `target/` warning file copied verbatim by FF |
| `/init`, `/linuxrc` → `/bin/busybox` | Buildroot BusyBox PID 1 default |
| `/etc/issue`: `Welcome to Allwinner KunoOS Platform` | Allwinner Tina distro banner |
| `/etc/inittab` (`Copyright (C) 2001 Erik Andersen`) | Vanilla Buildroot template |
| `/system/`, `/Settings/`, `/data/` | Vestigial Android-style Tina mountpoints |
| `/lib/modules/5.4.61/8821cu.ko` | Single captured Wi-Fi module (inventory alone does not establish build provenance) |
| `/usr/bin` (600+ entries: PostgreSQL, can-utils, BlueZ, GStreamer, csslint, alsamixer) | Unstripped Tina `BR2_PACKAGE_ALL=y` bloat |

## Top-level layout

| Path | Origin | Notes |
|---|---|---|
| `/bin/` | **Tina** | busybox + symlinks |
| `/sbin/` | **Tina** | busybox + symlinks |
| `/usr/bin/`, `/usr/sbin/`, `/usr/lib/`, `/usr/share/` | **Tina** | Mostly Buildroot package output; lots of unused tools |
| `/lib/`, `/lib32/` | **Tina** | base libs; `/lib32 → lib` symlink |
| `/lib/modules/5.4.61/` | **Tina** (kernel module) | only `8821cu.ko` (Realtek WiFi). Compiled from Tina's `drivers/staging/rtl8821cu/` during the BSP kernel build. |
| `/etc/` | **mostly Tina**, a few FF additions (`/etc/wpa_supplicant.conf`, `/etc/wifi/`, `/etc/MAC`) | See "**`/etc` breakdown**" below |
| `/dev/`, `/proc/`, `/sys/`, `/run/`, `/tmp/`, `/var/` | **Tina** | standard runtime mountpoints |
| `/media/`, `/mnt/`, `/root/` | **Tina** | empty mountpoints; `/mnt` is where `auto_run.sh` mounts USB sticks |
| `/init` (symlink → `/bin/busybox`), `/linuxrc` (same) | **Tina** | BusyBox PID 1 |
| `/system/`, `/Settings/`, `/data/` (mountpoints) | **Tina/Allwinner** | Android-flavoured mountpoints; `/data` is where mmcblk0p7 mounts |
| `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM` | **Tina/Buildroot artifact** | (shipped accidentally; literal warning file from BR's target/ stage) |
| **`/opt/`** | **Mixed captured tree** (uid=501, gid=20 does not establish account identity) | The entire FF product lives here; see "**`/opt` breakdown**" below |

## `/etc` breakdown

| Path | Origin |
|---|---|
| `/etc/issue`, `/etc/os-release`, `/etc/hostname`, `/etc/passwd`, `/etc/group`, `/etc/shadow`, `/etc/profile`, `/etc/protocols`, `/etc/services` | **Tina** (Buildroot defaults; hostname is `kunos`) |
| `/etc/inittab` | **Tina** |
| `/etc/init.d/rcS`, `/etc/init.d/rcK` | **Tina** — BUT FF appended customisations to the tail of `rcS`: `tinymix` audio routing, libcrypto/libssl 1.0.0 → 1.1 symlinks, and the final `/opt/auto_run.sh &`. (Forge-x adds `S55boot S60dropbear S98camera S98zssh S99root` symlinks in `/etc/init.d/`; ReForge would add `S01reforge`.) |
| `/etc/init.d/S01syslogd S02klogd S10udev S20urandom S30dbus S40network S50postgresql S50telnet S80dnsmasq` | **Tina** (Buildroot defaults for each package) |
| `/etc/init.d/S00init` | **Unverified origin** in the modded capture; installer/recovery policy treats any `S00init` as mod residue. A pristine factory comparison is needed before calling it stock. |
| `/etc/adb_conf.sh` | **Tina/Allwinner** — Android Debug Bridge daemon launcher (Tina supports adb-over-usb even on Linux builds) |
| `/etc/preinit` (absent on stock) | **Tina** — the slot is wired into inittab (`::sysinit:/etc/preinit`) but the file is not shipped. Designed as an Allwinner-specific early-boot hook — see [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §2 row #6 |
| `/etc/wpa_supplicant.conf`, `/etc/wifi/` | **FlashForge** (WiFi creds + Realtek/Allwinner wlan-connect.sh wrapper) |
| `/etc/MAC` | **FlashForge** — a per-unit MAC address used by `rcS:2` to set `ifconfig eth0 hw ether` |
| `/etc/udev/rules.d/`, `/etc/network/`, `/etc/dbus-1/`, `/etc/dnsmasq.conf` | **Tina** |
| `/etc/fw_env.config` | **Tina/Allwinner** — `fw_setenv`/`fw_printenv` config for U-Boot env access from userspace |
| `/etc/qtenv.sh` | **FlashForge/Allwinner** — QT environment setup (referenced commented-out in rcS: `#. /etc/qtenv.sh && Launcher &`) |

## `/opt` breakdown — captured components

The capture records `/opt` as `0700`, uid 501 / gid 20. Those inode values do not
establish the account identity or factory origin of every child. The entries below
include FlashForge components and probable mod additions; a pristine factory
comparison has not established every attribution.

### Printer host stack (Klipper)

| Path | Size | What |
|---|---:|---|
| `/opt/klipper/` | ~50 MB | Klipper host (v0.11 baseline; see `docs/research/2026-06-04-klipper-v0.11-fork-deltas.md`) and `start.sh` (sets `LD_LIBRARY_PATH=/opt/openssl-1.0.2d/lib:/opt/libffi-3.4.4/lib`, `PATH=$PATH:/opt/Python-3.7.11/bin`, then `python3.7 /opt/klipper/klippy/klippy.py /opt/config/printer.cfg`) |
| `/opt/config/` | a few KB | `printer.cfg`, `printer.base.cfg` — the canonical factory config the live unit runs. Same files we extracted to `reference/ad5m-factory-config/`. |
| `/opt/Python-3.7.11/` | ~25 MB | Python 3.7.11 interpreter + stdlib (FF built; not Tina's) |
| `/opt/openssl-1.0.2d/`, `/opt/libffi-3.4.4/` | a few MB each | Python's OpenSSL and libffi (FF built; ancient versions) |

### Stock UI (QT firmwareExe)

| Path | Size | What |
|---|---:|---|
| `/opt/PROGRAM/` | ~100 MB | The stock UI binaries: `ffstartup-arm` + `firmwareExe` (the QT touchscreen UI launched by `auto_run.sh`'s last line), plus `control/<version>/run.sh` + MCU firmware images (`Mainboard-20230831.bin`, `Eboard-20231012.hex`) used by the MCU-update path |
| `/opt/qt-4.8.6/` | ~50 MB | QT 4.8 runtime libs used by firmwareExe |
| `/opt/tslib-1.12/` | a few MB | Touchscreen library for QT |

### Camera + video

| Path | Size | What |
|---|---:|---|
| `/opt/mjpg-streamer/` | a few MB | MJPEG over HTTP for the print camera (forge-x replaces with its own; ReForge can replace with v4l2 + nginx-equivalent) |
| `/opt/ffmpeg-4.0.2/` | ~30 MB | FFmpeg (probably for camera transcode) |
| `/opt/x264/`, `/opt/mencoder` (20 MB binary), `/opt/AD4/` | varies | Video encoding bits used by the camera path |

### Cloud / OTA / auth

| Path | Size | What |
|---|---:|---|
| `/opt/cloud/` | varies | NetEase / FF cloud SDK (the "shenzhenbest" cloud connection; this is the bit ReForge explicitly does NOT ship per the spec) |
| `/opt/cacert.pem` | 218 KB | CA bundle for the cloud TLS connection |
| `/opt/key.pub`, `/opt/key.priv`, `/opt/private.pem` | <2 KB | Per-unit cloud auth keypair |
| `/opt/ntpclient` | 18 KB | NTP client (used for the cloud connection to need accurate time) |

### Vestigial / debug

| Path | What |
|---|---|
| `/opt/screwflag` | Empty zero-byte file. Possibly an internal QC flag for "screws torqued at factory". |
| `/opt/nim/` | Unclear; possibly Nim-language tooling FF dev included for debugging? Likely unused at runtime. |
| `/opt/manualEnv.sh` | A 936-byte env-var setup script. Looks like a dev convenience. |
| `/opt/boot.img` | 3 MB copy of the boot partition's image. Commented-out line in `auto_run.sh` reads `#cat /opt/boot.img > /dev/fb0` — was probably used as a splash screen during dev. |
| `/opt/pycmd.py` | 644 bytes. Referenced by `start.sh` only in a commented-out line. Dev leftover. |
| `/opt/logFiles/` | empty dir; intended as a log destination, but actual klippy logs go to `/data/logFiles/` |
| `/opt/home/`, `/opt/usr/`, `/opt/bin/`, `/opt/lib/`, `/opt/etc/`, `/opt/share/`, `/opt/var/`, `/opt/root/`, `/opt/tmp/`, `/opt/sbin/`, `/opt/libexec/` (dated 2024-01) | Captured `0755 uid=501 gid=20` directories. Installer and recovery scripts treat this set as Forge-X/Entware additions. Factory origin and current use are unverified; their presence in this modded capture is not evidence of a FlashForge secondary rootfs. |

## `/opt/auto_run.sh`

79-line FF script backgrounded at the end of `/etc/init.d/rcS` (not in clean Tina; see [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4): (1) mounts `/data` (`mmcblk0p7`), (2) loads Wi-Fi module, (3) scans `/dev/sda*` for `Adventurer5MPro-*.tgz` or bare `flashforge_init.sh`, (4) runs MCU update if `/opt/PROGRAM/control/<latest>/Update` exists, (5) launches `ffstartup-arm`.

## Implications for Mode 3 (Full-Replacement Rootfs)

| FF Artifact | Mode 3 Equivalent | Action |
|---|---|---|
| `/opt/klipper/` v0.11 | `/opt/klipper/` v0.11.0 + 6 patches (upstream) | Replace |
| `/opt/Python-3.7.11/`, `/opt/openssl-1.0.2d/`, `/opt/libffi-3.4.4/` | System `/usr/bin/python3.14`, `libssl`, `libffi` (Buildroot) | Replace |
| `/opt/PROGRAM/` (`firmwareExe`) | GuppyScreen + Mainsail | Drop `firmwareExe`; keep `/opt/PROGRAM/control/<ver>/` for MCU updates |
| `/opt/qt-4.8.6/`, `/opt/tslib-1.12/` | LVGL (GuppyScreen) | Drop |
| `/opt/mjpg-streamer/`, `ffmpeg-4.0.2`, `x264`, `mencoder`, `AD4` | `mjpg-streamer` or `ustreamer` (Buildroot) | Replace |
| `/opt/cloud/`, `cacert.pem`, `key.*`, `private.pem`, `ntpclient` | None | **Drop (spec requirement)** |
| `/opt/auto_run.sh` | ReForge init chain | Replace, **preserving USB `Adventurer5MPro-*.tgz` recovery hook** |
| `/opt/{screwflag,boot.img,nim,manualEnv.sh,pycmd.py}`, Tina bloat, `/system/`, `/Settings/`, `/THIS_IS_NOT_YOUR_ROOT_FILESYSTEM` | n/a | Drop |

**Tina elements kept:** BusyBox `/bin`/`/sbin`, trimmed `/etc/init.d/S??*` (drop postgresql/dnsmasq/telnet), rebuilt `8821cu.ko`, Wi-Fi config (`net-up.sh`), `/etc/MAC` (`ifconfig eth0 hw ether $MAC`), `/etc/fw_env.config`, and the USB `.tgz` `/data/update/flashforge_init.sh` emergency recovery hook ([Mode 3 definition](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md#mode-3--full-replacement-own-kernel--rootfs)).

## See Also

[`partition-map.md`](partition-map.md) · [`README.md`](README.md) · `stock-kernel-config-5.4.61.txt.gz` · [`stock-kernel-modules-packaging.md`](../reverse-engineering/stock-kernel-modules-packaging.md) · [`2026-06-04-klipper-v0.11-fork-deltas.md`](https://github.com/maci0/reforge/blob/main/docs/research/2026-06-04-klipper-v0.11-fork-deltas.md) · [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4 · [`deployment-modes.md`](https://github.com/maci0/reforge/blob/main/docs/deployment-modes.md)
