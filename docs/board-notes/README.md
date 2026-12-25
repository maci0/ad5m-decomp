# Board notes: FlashForge AD5M Pro (Allwinner T113-S3)

Platform reference captured from a running printer, `root@192.168.0.158` (`kunos`): hardware inventory, forge-x boot stack, and raw kernel artifacts for the Plan 5 kernel/U-Boot/genimage work. For reference only, not shipped.

## Captured artifacts (this directory)

- [`partition-map.md`](partition-map.md): canonical eMMC GPT layout (`mmcblk0p1`..`p7`), sizes, filesystems, mountpoints, brick-safety tiers.
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md): what in `p6` comes from the Allwinner Tina SDK and what FlashForge added (reference for the Mode 3 rootfs).
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md): the five stock upgrade triggers (USB `.tgz`, bare `flashforge_init.sh`, MCU `Update`, software, kernel/library), the cloud OTA, and the ReForge equivalents.
- [`device-overview.md`](device-overview.md): SoC, DRAM, peripherals, and security summary.
- `stock-kernel-config-5.4.61.txt.gz`: exact stock `/proc/config.gz` (1,017 `CONFIG_` lines; slim-down baseline for `reforge_t113_defconfig`).
- `running-unit-probe.txt`: `uname`, cmdline, `lsmod`.

## Kernel cmdline (stock)

```
earlycon=uart8250,mmio32,0x05000000 clk_ignore_unused initcall_debug=0
console=ttyS3,115200 loglevel=4 root=/dev/mmcblk0p6 init=/init
partitions=boot-resource@mmcblk0p1:env@mmcblk0p2:env-redund@mmcblk0p3:boot@mmcblk0p4:dsp0@mmcblk0p5:rootfs@mmcblk0p6:UDISK@mmcblk0p7
cma=16M snum= mac_addr= wifi_mac= bt_mac= specialstr= gpt=1
androidboot.hardware=sun8iw20p1 boot_type=1 androidboot.boot_type=1
uboot_message=2018.05-g2a24076-dirty(04/18/2025-11:25:23)
disp_reserve=1536000,0x448ee000 androidboot.dramsize=128
```

## Derived facts

| Fact | Value | Relevant to |
|---|---|---|
| Console UART | `ttyS3` @ 115200, base `0x05000000` | kernel console, U-Boot stdout |
| Root / Data | `mmcblk0p6` (`rootfs`, ext4) / `mmcblk0p7` (`UDISK`, `/data`) | genimage, fstab |
| Reserved | `p5 = dsp0` (HiFi4 DSP firmware) | partition map; leave it intact |
| CMA / DRAM | 16 MB CMA / 128 MB DRAM | display/DMA, U-Boot DRAM init, RAM budget |
| Display reserve | `1536000 @ 0x448ee000` | framebuffer / DRM |
| SoC / U-Boot | `sun8iw20p1` / vendor 2018.05 fork | DT compatible; mainline planned ([rebuild audit](stock-bringup-rebuild.md)) |
| Loaded modules | `8821cu` only (RTL8821CU WiFi/BT) | mainline `CONFIG_RTW88_8821CU` replaces it |

## Notes

- The stock kernel is monolithic except for `8821cu`. Take the driver list for `reforge_t113_defconfig` from the captured `.config`, not from the generic sunxi defconfig.
- `8821cu` is Realtek's GPL vendor driver (distinct from mainline `rtw88`), imported by Allwinner T113-Linux-Auto at `drivers/staging/rtl8821cu/` (`CONFIG_RTL8821CU=m`, `intree:Y`). FlashForge installs a stripped copy at `/lib/modules/5.4.61/8821cu.ko` and a flat copy that keeps its debug info at `/lib/modules/8821cu.ko` (`auto_run.sh` loads the flat copy with `insmod`; OTAs refresh only the flat copy). The public iLotusK9 BSP omits `drivers/staging/rtl8821cu/`, but the pinned reconstruction builds the flat module byte-identically ([build audit](stock-bringup-rebuild.md), [packaging](../reverse-engineering/stock-kernel-modules-packaging.md)). The mainline build used as a size proxy enables `CONFIG_RTW88_8821CU` (Wi-Fi only, no BT; AD5M board/AP validation is still open, see the [mainline build study](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-10-27-mainline-board-kernel.md)).
- `dsp0@p5`: both `dsp0.elf` (261,240 B) and `dsp0.part` (1 MiB) build byte-identically from source ([`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md)).

---

## Documentation index

This directory holds the device reference, rebuild tracking, and proof JSONs. The stock reverse engineering reports are in [`../reverse-engineering/`](../reverse-engineering/README.md).

- [`full-firmware-rebuild-tracker.md`](full-firmware-rebuild-tracker.md): current rebuild status and toolchain of each component, L0 to L4.
- [`stock-bringup-rebuild.md`](stock-bringup-rebuild.md): historical stock bring-up build audit and reference hashes.
- [`byte-identical-bringup-gaps.md`](byte-identical-bringup-gaps.md): list of byte-identity gaps (G01..G12) and what closes each one.
- [`partition-map.md`](partition-map.md): canonical eMMC GPT layout (`mmcblk0p1`..`p7`).
- [`stock-rootfs-provenance.md`](stock-rootfs-provenance.md): Tina SDK base and FlashForge additions in `p6`.
- [`fw-upgrade-mechanisms.md`](fw-upgrade-mechanisms.md): five stock firmware-upgrade paths.
- [`device-overview.md`](device-overview.md): hardware and software inventory, security summary.
- [`forge-x-boot-architecture.md`](forge-x-boot-architecture.md): boot, chroot and service stack of the forge-x mod.
- [`forge-x-camera.md`](forge-x-camera.md): the mod's camera (`mjpg_streamer` MJPEG passthrough) and its config.
- [`forge-x-overclock-and-ram-mods.md`](forge-x-overclock-and-ram-mods.md): CPU/eMMC overclocking and `+7,232 kB` Extra RAM.
- [`eboard-iap-bootloader.md`](eboard-iap-bootloader.md): Eboard 64-KiB IAP (`0x08000000`), `115200 8E1` XMODEM-1K protocol, `BKP_DR1 == 0x1234` bypass, N32G455 datasheets/manuals.
- [`usb-serial-kmod.md`](usb-serial-kmod.md): out-of-tree USB-serial kmods (`ftdi_sio`/`ch341`/`pl2303`) for the 5.4.61 BSP.
- [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md): SoC swap from T113-S3 (128 MB) to T113-S4 (256 MB), FEL wiring, 256 MB `boot0`.
- `stock-kernel-config-5.4.61.txt.gz`, `running-unit-probe.txt`, `stock-*.json`: kernel config, unit probe, verification proofs.

Related: [`../REBUILDING-FROM-SOURCE.md`](../REBUILDING-FROM-SOURCE.md) · [`../reverse-engineering/ad5m-mcu-firmware-and-config.md`](../reverse-engineering/ad5m-mcu-firmware-and-config.md).
