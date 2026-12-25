# Building a USB-serial kernel module for the AD5M (T113-S3, Linux 5.4.61)

How to build out-of-tree USB-serial drivers (`usbserial.ko` + `ftdi_sio.ko`/`ch341.ko`/`pl2303.ko`/`cdc-acm`) for the stock Tina 5.4.61 BSP, e.g. for a Palette 2, a second MCU or an ESP. The stock kernel has `CONFIG_USB_ACM=y` built in but `CONFIG_USB_SERIAL` disabled, so the USB-serial subdrivers must be cross-built as modules.

## Sources

- Carlos Felicio, *Enabling Serial over USB on the Flashforge Adventurer 5M (Pro)*: <https://carlosfelic.io/misc/enabling-serial-over-usb-on-the-flashforge-adventurer-5m-pro/> (kernel fork: <https://github.com/cfelicio/tina-linux-5.4>)
- xblax discussion: <https://github.com/xblax/flashforge_ad5m_klipper_mod/discussions/199>
- ff5m (forge-x) FAQ: <https://github.com/DrA1ex/ff5m/blob/main/docs/FAQ.md>

## Recipe (Carlos Felicio)

Kernel: 5.4.61 (Tina Linux). Toolchain: Linaro 7.4.1 `arm-linux-gnueabi` (soft-float).

```bash
wget https://releases.linaro.org/components/toolchain/binaries/7.4-2019.02/arm-linux-gnueabi/gcc-linaro-7.4.1-2019.02-x86_64_arm-linux-gnueabi.tar.xz
export CROSS=/root/toolchains/gcc-linaro-7.4.1-2019.02-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-

apt-get install -y build-essential git wget xz-utils bc bison flex libssl-dev rsync file python3 pkg-config

# On printer: capture exact .config
zcat /proc/config.gz > printer.config

# In matching kernel tree:
cp /path/to/printer.config .config
./scripts/config --disable CONFIG_LOCALVERSION_AUTO
./scripts/config --set-str CONFIG_LOCALVERSION ""
make ARCH=arm CROSS_COMPILE="$CROSS" olddefconfig

./scripts/config --module CONFIG_USB_SERIAL
./scripts/config --module CONFIG_USB_SERIAL_FTDI_SIO
make ARCH=arm CROSS_COMPILE="$CROSS" olddefconfig
make ARCH=arm CROSS_COMPILE="$CROSS" modules_prepare
make -j"$(nproc)" ARCH=arm CROSS_COMPILE="$CROSS" M=drivers/usb/serial modules
```

Verify the vermagic (`5.4.61 ...`), install, and load the core module first:
```bash
modinfo -F vermagic drivers/usb/serial/usbserial.ko
scp -O drivers/usb/serial/{usbserial,ftdi_sio}.ko root@<printer>:/root/
insmod usbserial.ko && insmod ftdi_sio.ko
```

To load the modules on every boot, copy the `.ko`s to `/lib/modules/5.4.61/` and add `/etc/init.d/S50usbserialmod` to `insmod` them.

### Other chips

| Chip | Symbol | Module |
|---|---|---|
| FTDI (FT232/FT230X) | `CONFIG_USB_SERIAL_FTDI_SIO` | `ftdi_sio.ko` |
| CH340/CH341 | `CONFIG_USB_SERIAL_CH341` | `ch341.ko` |
| PL2303 | `CONFIG_USB_SERIAL_PL2303` | `pl2303.ko` |
| CDC-ACM | `CONFIG_USB_ACM` (already `=y`) | `cdc-acm.ko`, built with `M=drivers/usb/class` (not needed) |

Load `usbserial.ko` before FTDI/CH341/PL2303.

## Repo mapping

- Vermagic: must match `5.4.61 SMP preempt mod_unload ARMv7 p2v8` (same as `modules/f2fs-bsp`, `modules/zram-bsp`; see [`../reverse-engineering/`](../reverse-engineering/README.md), `modules/*/build.sh`).
- BSP source and toolchains: the pinned submodule is `vendor/kernels/tina-bsp-kernel` (same 5.4.61 Tina tree). The guide above uses Linaro 7.4.1, the standalone `modules/*/build.sh` use GCC 9.5.0, and the shipping zram uses Buildroot GCC 15. Matching vermagic alone is not enough: vendor source, config, and ABI must also match ([zram findings](https://github.com/maci0/reforge/blob/main/modules/zram-bsp/README.md)).
- Brick safety: a runtime `insmod` is not persistent (`rmmod` reverts it), and `S50usbserialmod` can be removed over SSH. Boot partitions are untouched, though a faulty kmod can crash the kernel. Test on an idle printer with a recovery path.
