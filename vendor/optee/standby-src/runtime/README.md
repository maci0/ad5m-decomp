# Standalone ARM division runtime

This directory reproduces the 420-byte runtime block at SRAM `0x21b44..0x21ce8` (OP-TEE carrier `0x5b44..0x5ce8`) byte-identically, including resolved branches, with no excluded bytes.

Upstream input: [U-Boot v2018.05 `arch/arm/lib/lib1funcs.S`](https://github.com/u-boot/u-boot/blob/v2018.05/arch/arm/lib/lib1funcs.S) (SHA-256 `f7a729a1f16ce16de2e2a55781be5c8609fb71556eb96e0b1545af3842649097`), byte-identical to the copy in the held SDK. It retains the Nicolas Pitre/FSF attribution and SPDX GPL-2.0+. The file is kept unmodified; `standby-div0.patch` carries the single change:

- The minimal `abi/` headers declare ARM-state returns and word-aligned entries (for this standalone build only; not a general U-Boot config).
- `standby-div0.patch` removes the `__div0` callback. The handler saves LR, returns quotient 0, and restores PC, preserving remainder == dividend for divisor 0.

`runtime.lds` links these sections in the observed order: 12-B zero handler, 156-B unsigned divider, 204-B signed divider, two 24-B AAPCS quotient/remainder wrappers. It omits unused modulo-only sections and uses no fixed addresses, padding, or imported bytes. The original upstream package identity is not established.

```sh
standby_cross="$PWD/vendor/toolchains/gcc-linaro-5.3.1-2016.05-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi-"
standby_runtime="$PWD/vendor/optee/standby-src/runtime"
standby_out=$(mktemp -d)
cp "$standby_runtime/lib1funcs.S" "$standby_out/"
patch --batch --fuzz=0 -d "$standby_out" -p1 -i "$standby_runtime/standby-div0.patch"
"${standby_cross}gcc" -c -marm -march=armv7-a -D__ASSEMBLY__ -D__UBOOT__ \
  -D__LINUX_ARM_ARCH__=7 -I"$standby_runtime/abi" \
  "$standby_out/lib1funcs.S" -o "$standby_out/runtime.o"
"${standby_cross}ld" -T "$standby_runtime/runtime.lds" \
  "$standby_out/runtime.o" -o "$standby_out/runtime.elf"
"${standby_cross}objcopy" -O binary -j .text \
  "$standby_out/runtime.elf" "$standby_out/runtime.bin"
python3 tests/release/test_stock_optee_standby_runtime.py
```

Two builds from copied sources reproduce SHA-256 `cc0b4d9fa3eae69b01e64d454781d3e3f13de1dc691cfa919b4615d0cbea31b4` with no undefined symbols or imported compiler runtime. Sixteen ARM QEMU cases verify quotient and AAPCS quotient/remainder (zero, smaller/equal, powers of 2, general divisors, unsigned max, negatives, signed-min overflow, zero-divisor). See the [proof](../../../../docs/board-notes/stock-optee-standby-runtime-proof.json). This is only part of the SRAM image; no suspend/resume or hardware execution was performed.
