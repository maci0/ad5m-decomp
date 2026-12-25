# Board Notes — FlashForge AD5M Pro (Allwinner T113-S3)

Platform reference captured from live unit `root@192.168.0.158` (`kunos`): hardware inventory, forge-x boot stack, and raw kernel artifacts for Plan 5 kernel/U-Boot/genimage work. **Reference — not shipped.**

## Captured Artifacts (this dir)

- [`partition-map.md`](partition-map.md) — canonical eMMC GPT layout (`mmcblk0p1`..`p7`), sizes, filesystems, mountpoints, brick-safety tiers.
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md) — Allwinner Tina SDK base vs FlashForge additions in `p6` (reference for Mode 3 rootfs).
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md) — all five stock upgrade triggers (USB `.tgz`, bare `flashforge_init.sh`, MCU `Update`, software, kernel/library, cloud OTA) and ReForge equivalents.
- [`device-overview.md`](device-overview.md) — SoC, DRAM, peripherals, and security summary.
- `stock-kernel-config-5.4.61.txt.gz` — exact stock `/proc/config.gz` (1,017 `CONFIG_` lines; slim-down baseline for `reforge_t113_defconfig`).
- `running-unit-probe.txt` — `uname`, cmdline, `lsmod`.

## Kernel Cmdline (Stock)

```
earlycon=uart8250,mmio32,0x05000000 clk_ignore_unused initcall_debug=0
console=ttyS3,115200 loglevel=4 root=/dev/mmcblk0p6 init=/init
partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:env-redund@mmcblk0p3:boot@mmcblk0p4:dsp0@mmcblk0p5:rootfs@mmcblk0p6:UDISK@mmcblk0p7
cma=16M snum= mac_addr= wifi_mac= bt_mac= specialstr= gpt=1
androidboot.hardware=sun8iw20p1 boot_type=1 androidboot.boot_type=1
uboot_message=2018.05-g2a24076-dirty(04/18/2025-11:25:23)
disp_reserve=1536000,0x448ee000 androidboot.dramsize=128
```

## Derived Facts

| Fact | Value | Relevant To |
|---|---|---|
| Console UART | `ttyS3` @ 115200, base `0x05000000` | kernel console, U-Boot stdout |
| Root / Data | `mmcblk0p6` (`rootfs`, ext4) / `mmcblk0p7` (`UDISK`, `/data`) | genimage, fstab |
| Reserved | `p5 = dsp0` (HiFi4 DSP firmware) | partition map; leave intact |
| CMA / DRAM | 16 MB CMA / **128 MB** DRAM | display/DMA, U-Boot DRAM init, RAM budget |
| Display reserve | `1536000 @ 0x448ee000` | framebuffer / DRM |
| SoC / U-Boot | `sun8iw20p1` / vendor **2018.05** fork | DT compatible; mainline planned ([rebuild audit](stock-bringup-rebuild.md)) |
| Loaded modules | `8821cu` only (RTL8821CU WiFi/BT) | mainline `CONFIG_RTW88_8821CU` replaces it |

## Notes

- Stock kernel is monolithic except for `8821cu`. Use captured `.config` as the authoritative driver list for `reforge_t113_defconfig` rather than generic sunxi defconfig.
- `8821cu` is Realtek's GPL vendor driver (distinct from mainline `rtw88`), imported by Allwinner T113-Linux-Auto at `drivers/staging/rtl8821cu/` (`CONFIG_RTL8821CU=m`, `intree:Y`). FlashForge installs a stripped copy at `/lib/modules/5.4.61/8821cu.ko` and a debug-info-retaining flat copy at `/lib/modules/8821cu.ko` (`auto_run.sh` `insmod`s the flat copy; OTAs refresh only the flat copy). The public iLotusK9 BSP omits `drivers/staging/rtl8821cu/`, but the pinned reconstruction builds the flat module byte-identically ([build audit](stock-bringup-rebuild.md), [packaging](../reverse-engineering/stock-kernel-modules-packaging.md)). Mainline size proxy enables `CONFIG_RTW88_8821CU` (Wi-Fi only, no BT; AD5M board/AP validation open — [mainline build study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md)).
- `dsp0@p5`: both `dsp0.elf` (261,240 B) and `dsp0.part` (1 MiB) reproduce 100% byte-identically from source ([`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md)).

---

## Documentation Index

This dir holds device reference, rebuild tracking, and proof JSONs; stock RE reports live in [`../reverse-engineering/`](../reverse-engineering/README.md).

- [`full-firmware-rebuild-tracker.md`](full-firmware-rebuild-tracker.md) — live ✅/🔄/❌ status across L0→L4 with toolchains.
- [`stock-bringup-rebuild.md`](stock-bringup-rebuild.md) — historical stock bring-up build audit and reference hashes.
- [`byte-identical-bringup-gaps.md`](byte-identical-bringup-gaps.md) — byte-identity gap ledger (G01..G12) and closure criteria.
- [`partition-map.md`](partition-map.md) — canonical eMMC GPT layout (`mmcblk0p1`..`p7`).
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md) — Tina SDK base vs FlashForge additions in `p6`.
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md) — five stock firmware-upgrade paths.
- [`device-overview.md`](device-overview.md) — hardware/stack inventory + security summary.
- [`forge-x-boot-architecture.md`](forge-x-boot-architecture.md) — forge-x mod boot/chroot/service stack.
- [`forge-x-camera.md`](forge-x-camera.md) — mod camera (`mjpg_streamer` MJPEG passthrough) + config.
- [`forge-x-overclock-and-ram-mods.md`](forge-x-overclock-and-ram-mods.md) — CPU/eMMC overclocking and `+7,232 kB` Extra RAM.
- [`eboard-iap-bootloader.md`](eboard-iap-bootloader.md) — Eboard 64-KiB IAP (`0x08000000`), `115200 8E1` XMODEM-1K protocol, `BKP_DR1 == 0x1234` bypass, N32G455 datasheets/manuals.
- [`usb-serial-kmod.md`](usb-serial-kmod.md) — out-of-tree USB-serial kmods (`ftdi_sio`/`ch341`/`pl2303`) for 5.4.61 BSP.
- [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md) — T113-S3 (128 MB) → T113-S4 (256 MB) SoC swap, FEL wiring, 256 MB `boot0`.
- `stock-kernel-config-5.4.61.txt.gz`, `running-unit-probe.txt`, `stock-*.json` — kernel config, unit probe, verification proofs.

Related: [`../REBUILDING-FROM-SOURCE.md`](../REBUILDING-FROM-SOURCE.md) · [`../reverse-engineering/ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md).
