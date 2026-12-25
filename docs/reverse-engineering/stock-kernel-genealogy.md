# Stock kernel genealogy: mainline Linux to AD5M

> Scope: this traces the lineage of the shipped artifacts. It is not a current inventory of SDK availability or licensing. Later reconstruction produced `boot0`/OP-TEE candidates and a byte-identical delivered kernel (explicit 20-B build-ID patch; the ELF/debug inputs are unrecovered). Gap ledger: [`byte-identical-bringup-gaps.md`](../board-notes/byte-identical-bringup-gaps.md).

Companions: [`stock-rootfs-provenance.md`](../board-notes/stock-rootfs-provenance.md) (userland split) · [`stock-kernel-byte-identical-build.md`](stock-kernel-byte-identical-build.md) (`uImage` build). The evidence was extracted from the shipped `8821cu.ko`, `uImage`, and `/proc/config.gz`.

## Lineage chain

```
Linux 5.4 (mainline)
  └─ Allwinner sun8iw20 (T113) BSP linux-5.4 (DISP2, G2D, VIN, Cedar/VE, CAN, arisc, SPI-NAND)
       └─ Tina-Linux (Buildroot distro; "KunoOS Platform")
            └─ T113-Linux-Auto-v1.1
                 └─ FlashForge AD5M/Pro → uImage, Linux 5.4.61
```

- SoC: Allwinner T113-S3 (`sun8iw20`), dual Cortex-A7 ARMv7 + 128 MB SiP DDR3 (ARM sibling of RISC-V D1/D1-H; [datasheet v1.6](https://linux-sunxi.org/File:T113-s3_datasheet_v1.6.pdf)).
- Kernel: Allwinner `linux-5.4` BSP tagged `5.4.61` (`CONFIG_ARCH_SUN8IW20=y`, `CONFIG_SUNXI_SOC_NAME="sun8iw20"`), built with Tina's `arm-linux-gnueabi-gcc (Linaro GCC 5.3-2016.05) 5.3.1`.
- Evidence for `T113-Linux-Auto-v1.1`: (1) the `8821cu.ko` build path `/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/kernel/linux-5.4/drivers/staging/rtl8821cu/...`; (2) `CONFIG_CAN=y`, `CONFIG_CAN_RAW/BCM/GW=y` and `CONFIG_CAN_SUN8I=y`, which were left enabled. Public AWOL mirror family: [`Allwinner-Homlet`](https://github.com/Allwinner-Homlet) (`T113-Linux-Auto-v1.1`).

## Wi-Fi driver (`/lib/modules/5.4.61/8821cu.ko`)

| Field (`modinfo`) | Value |
|---|---|
| Chip / License | Realtek RTL8821CU (USB Wi-Fi + BT), GPL, Realtek Semiconductor Corp. |
| Version | `v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151` (2021-01-18 snapshot, COEX 2020-07-30, chip 5151) |
| Vermagic / Path | `5.4.61 SMP preempt mod_unload ARMv7 p2v8` · `drivers/staging/rtl8821cu/` |

The driver is bit-identical across stock releases 3.1.3 to 5.1.7 (`kernel-2.1.6`; `fw-archive/analysis/stock-fw-changelog.md`).

## Non-mainline sunxi subsystems

| Subsystem | Config | Notes |
|---|---|---|
| Display Engine 2.0 | `CONFIG_DISP2_SUNXI=y` (+SMBL/ENHANCE) | `/dev/disp` LCD pipeline |
| 2D Accelerator | `CONFIG_SUNXI_G2D[_MIXER/_ROTATE]=y` | HW blit/rotate |
| Video Capture / CAN | `CONFIG_VIDEO_SUNXI_VIN=y`, `CONFIG_CAN_SUN8I=y` | Unused on AD5M (USB-UVC camera, UART MCUs) |
| Cedar / VE | sunxi VE | Kernel driver GPL; userspace `libcedarc`/VE firmware proprietary (NDA) |
| Peripherals | `SUNXI_*` | arisc/cpus, SPI-NAND, DMA, TWI, PWM |

These subsystems establish the Tina-Auto lineage, not who wrote the changes ([`stock-bringup-rebuild.md`](../board-notes/stock-bringup-rebuild.md)).

## Public and NDA parts

- Public (GPL / AWOL): the `sun8iw20` `linux-5.4` kernel BSP (`Allwinner-Homlet/T113-Linux-Auto-v1.1`), Realtek `rtl8821cu` GPL source, Tina/Buildroot packages, T113-S3 datasheet v1.6, shipped image configs/DTB/modules.
- NDA / Closed (`allwinnertech` partner portal): full NDA Tina SDK, `boot0`/SPL blobs, CedarX VPU userspace (`libcedarc`), full T113 register manual and TF-A/secure-boot docs, prebuilt HiFi4 DSP firmware (FreeRTOS C core reproduced from public source; see [`lab/dsp-rebrew/README.md`](../../lab/dsp-rebrew/README.md)).

The kernel and the RTL8821CU driver are stock GPL Tina-Auto. The closed pieces are standard Allwinner components that ReForge does not need when it keeps the stock kernel and replaces userland.

Evidence and links: `8821cu.ko` `modinfo`/path · `stock-kernel-config-5.4.61.txt.gz` · `/etc/issue` · [CNX T113-S3](https://www.cnx-software.com/2022/02/13/allwinner-t113-s3-dual-core-cortex-a7-soc-features-128mb-ddr3-targets-automotive-and-industrial-applications/) · [linux-sunxi T113-s3](https://linux-sunxi.org/T113-s3) · [datasheet v1.6](https://linux-sunxi.org/File:T113-s3_datasheet_v1.6.pdf) · [Allwinner-Homlet](https://github.com/Allwinner-Homlet).
