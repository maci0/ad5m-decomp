# eMMC partition map: FlashForge AD5M / AD5M Pro

Canonical `/dev/mmcblk0` layout: GPT offsets, sizes, filesystems, mountpoints, and brick-safety tiers.

Source of truth: the GPT from `tools/recovery/golden.img.gz` (clean stock dump of unit `kunos`; `golden.img.gz.sha256`, `golden.size`), verified against `tools/recovery/forge-x-20260531-152104.partitions.txt` (`/proc/partitions` on the same unit).

**Boot-path correction (2026-10-25):** The partition geometry and the `p4` Android image remain captured evidence, but the validated redundant envs run `boot_uImage`, which loads `uImage` and `sunxi.dtb` from FAT `p1`, not `p4` ([boot reference](https://github.com/maci0/reforge/blob/main/docs/boot.md#1-the-boot-chain-verified), [rebuild evidence](stock-bringup-rebuild.md#reference-identity-and-configured-boot-path), [artifact hashes](stock-boot-artifacts.json)). Earlier claims that `p4` is the active kernel source are superseded.

## Disk geometry

- Device: Allwinner T113-S3 onboard eMMC, 7,634,944 KiB = 7,456 MiB ≈ 7.28 GiB (8 GB nominal), 512 B sectors.
- Partition table: protective MBR + GPT (`gpt=1`). The cmdline `partitions=NAME@mmcblkPART:…` defines the names used by init, `auto_run.sh`, and forge-x.

## The seven partitions

| # | Cmdline name | Start (LBA) | Size (LBA) | Start (MiB) | Size (MiB) | FS | Mount | Contents | Brick tier |
|---|---|---:|---:|---:|---:|---|---|---|---|
| **p1** | `boot-resource` | 73 728 | 68 876 | 36.0 | 33.6 | vfat | `/mnt/UDISK/p1` (read-only by U-Boot) | U-Boot resources, active `uImage` and `sunxi.dtb`, vendor splash images, MCU firmware staging, RTOS resource bundle | ⚠ **BOOT-CRITICAL** — corruption of the selected kernel/DTB can prevent userspace startup and USB recovery |
| **p2** | `env` | 142 604 | 2 048 | 69.6 | 1.0 | U-Boot env | n/a (raw block) | U-Boot environment (primary copy). `fw_setenv` writes here. | ⛔ **HARD-BRICK TIER** — invalid environments can prevent U-Boot from selecting a working boot path; **no FEL on this unit (USB0 pads internal, no UART) → eMMC-reader-only recovery** (RUNBOOK Path B). |
| **p3** | `env-redund` | 144 652 | 2 048 | 70.6 | 1.0 | U-Boot env (redundant) | n/a (raw block) | U-Boot environment, redundant copy | ⛔ **HARD-BRICK TIER** — same protection boundary as p2; redundancy may tolerate one invalid copy, but fallback is not a substitute for a rehearsed recovery path |
| **p4** | `boot` | 146 700 | 70 400 | 71.6 | 34.4 | Android boot.img | n/a (not selected by the validated boot environment) | Captured Android kernel/DTB/initramfs image (`mkbootimg`); its presence does not establish the active boot path. | ⚠ **MEDIUM** — a bad boot image can stop startup if selected by the environment; do not assume a USB `.tgz` restores p4. The [captured stock kernel updater](fw-upgrade-mechanisms.md#path-5-in-detail--kernel--library-update) writes p1 instead; without working userspace, use Path B. |
| **p5** | `dsp0` | 217 100 | 2 048 | 106.0 | 1.0 | raw (HiFi4 binary) | n/a (loaded by U-Boot) | HiFi4 DSP firmware. The T113-S3 has an audio DSP core; this is its boot image. | ⚠ **MEDIUM** — corruption blocks the DSP but not the AP; AP-only boot still works (DSP would be silent). |
| **p6** | `rootfs` | 219 148 | 2 621 440 | 107.0 | 1 280.0 | ext4 | `/` | The stock Buildroot rootfs. Contains `/opt/klipper`, `/opt/PROGRAM` (firmwareExe + MCU updater), `/etc/init.d/`, the QT UI assets, etc. ReForge live mode creates `/reforge` here; the installer adds `/etc/init.d/S01reforge`. The installed chroot is on p7. | ⚠ **CONDITIONAL** — file-level changes are revertible only while SSH or the stock updater remains reachable. Breaking init or recovery files can require Path B. |
| **p7** | `UDISK` | 2 840 588 | 12 429 267 | 1 387.0 | 6 069.0 | ext4 | `/data` | User data partition. **All user gcodes, klippy logs, moonraker SQLite DB**, forge-x's `/data/.mod/.forge-x/` chroot, ReForge install's `/data/.mod/.reforge/`, the eMMC swapfile (if any), `wpa_supplicant.conf` for WiFi creds. | ✅ **SAFE TIER** — file-level changes avoid the boot chain, but deletion or corruption can still lose user data |

## Allocated space and unused tail

- Partitions span LBA 73 728 to 15 269 854 inclusive (~36.0 to 7,456.0 MiB).
- The first 36 MiB (LBA 0 to 73 727) are reserved for `boot0` (BROM SPL), GPT, and pad.
- `p7` ends at LBA 15 269 854; the final 33 sectors (of 15 269 888) hold the Backup GPT, so there is no unused tail.

## Brick-safety boundary

| Revertible while SSH or stock updater reachable | Recovery = eMMC-reader-only on this unit |
|---|---|
| **p6 rootfs** (file edits, overlays, mods) | **p2/p3 U-Boot env** (and anything earlier) |
| **p7 /data** (user data, configs, swap) | **active kernel/DTB on p1** (or selected boot image) if userspace becomes unreachable (no SSH, no FEL) |
| | **p6 critical-path files:** broken `/init`, `/etc/inittab`, `rcS`, or hanging `/etc/preinit` |

**This unit has neither FEL (internal USB0 pads) nor UART (no 3.3 V adapter).** Without opening the case for an eMMC reader (RUNBOOK Path B), recovery relies on Path A: a stock-format `.tgz` on USB, flashed by `/opt/auto_run.sh` (`rcS:50`). Path A requires reaching `rcS`, which needs a working `p1` kernel/DTB and init.
- A change is safe if it keeps `auto_run.sh` running and SSH reachable.
- A change is a hard brick if it prevents reaching `auto_run.sh` (Path B eMMC reader required).

## ReForge footprint

- Live mode skips the install, creates `/reforge` on `p6` and binds `/data` (`p7`) into the chroot ([write topology](https://github.com/maci0/reforge/blob/main/docs/live-mode.md#write-topology)).
- Install mode (USB `.tgz`, Plan 3) writes `/data/.mod/.reforge/` on `p7`, adds the `/etc/init.d/S01reforge` boot hook on `p6` (forge-x uses `S00`), and creates the `/reforge` mountpoint on first boot. It leaves bootloader, env, kernel, and DSP untouched ([boot.md](https://github.com/maci0/reforge/blob/main/docs/boot.md), [`flashforge_init.sh`](https://github.com/maci0/reforge/blob/main/packaging/flashforge_init.sh)):

```
/data/.mod/.reforge/
├── .shell/                 active boot hook and chroot helpers
├── config/screen.conf      created by installer
├── mod/                    service scripts, runtime config, modules
├── lkg/                    last-known-good copy of mod/
├── opt/                    Klipper, Moonraker, GuppyScreen
├── state/trial.count       boot trial counter
└── var/www/mainsail/       Mainsail web assets
```

The rootfs ships the initial `lkg/` (the installer creates it if absent). `S99ok` refreshes `lkg/` and resets `trial.count` ([OTA rollback](https://github.com/maci0/reforge/blob/main/docs/ota.md#safety--boot-trial--last-known-good-lkg)).

## Capturing and verifying the layout

Over SSH:
```sh
cat /proc/partitions
cat /proc/cmdline
sfdisk -d /dev/mmcblk0        # full GPT + UUIDs (on device or host)
```

From a captured dump (on the host, rootless; the GPT fits in the first ~50 KB after the protective MBR):
```sh
gzip -dc tools/recovery/golden.img.gz | dd bs=1M count=2 of=/tmp/golden-head.img
sfdisk -d /tmp/golden-head.img
```

## See also

- [`docs/boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) · [`tools/recovery/RUNBOOK.md`](https://github.com/maci0/reforge/blob/main/tools/recovery/RUNBOOK.md) · [`docs/board-notes/README.md`](README.md) · [`device-overview.md`](device-overview.md) · [`forge-x-20260531-152104.partitions.txt`](https://github.com/maci0/reforge/blob/main/tools/recovery/forge-x-20260531-152104.partitions.txt) · `tools/recovery/golden.img.gz` ([recovery source notes](https://github.com/maci0/reforge/blob/main/tools/recovery/recovery-sources.md))
