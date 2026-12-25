# `vendor/kernels/patches/`

This directory holds a historical out-of-band patch from an early stock-kernel attempt. It was applied to `vendor/kernels/tina-bsp-kernel` at `349a0b9fe63a03ea21198d104e5e9e01e7c068a6` and reverted on `EXIT`. The current build supersedes it.

## Current stock build

[`tools/build/build-bsp-kernel-stock.sh`](../../../tools/build/build-bsp-kernel-stock.sh) does not touch the submodule. It verifies the hash-pinned kernel and Wi-Fi archives and the original `Image` and Wi-Fi module, extracts into a fresh directory, applies [`../stock-patches/`](../stock-patches/), and builds inside `bwrap` for historical SDK paths. See the [`stock bringup recipe`](../../../docs/board-notes/stock-bringup-rebuild.md#current-kernel-and-wi-fi-reproduction-command).

## `0001-byte-identical-reproduction.patch` (historical)

The June 2026 attempt reached +128 B (+0.00099 %) against the stock `Image`; this is not the current builder's result. The patch was generated with `git diff` + `git diff --no-index /dev/null` and checked with `git apply --check` against `349a0b9fe63a03ea21198d104e5e9e01e7c068a6`. It contains 5 items:

1. Wires `CONFIG_CAN_SUN8I` (Kconfig + Makefile) for `drivers/net/can/sunxi_can.c` + `sunxi_can_asm.S`.
2. Adds reconstructed `drivers/net/can/sunxi_can_asm.h` (30 `SUNXI_*` defines from mainline `sun4i_can.c`, 12 `can_asm_*` prototypes).
3. Adds stub `drivers/staging/rtl8821cu/Kconfig` so `CONFIG_RTL8821CU=m` resolves at the stock IKCONFIG position (no Makefile target/module).
4. Hides 14 newer iLotusK9 BSP Kconfig symbols (BT/wireless/audio-V2/pinctrl/rpmsg) via `depends on FORCE_HIDE_NEWER_BSP` (undefined = false).
5. Forces `CONFIG_PLUGIN_HOSTCC=""` so `CONFIG_GCC_PLUGINS` disappears (matching the stock host, which had no g++).

Full analysis: [`2026-06-04-byte-identical-kernel-reproduction.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-byte-identical-kernel-reproduction.md).
