# Stock Linux 5.4.61 Kernel GNU Build ID Provenance & Link-Time Reproduction

**Target:** FlashForge Adventurer 5M / 5M Pro stock kernel (`Linux 5.4.61`, ARM32)
**Stock `NT_GNU_BUILD_ID`:** `07002ca89d308edcf17b1bdca56d38bc46972263` (20 bytes at raw `Image` offset `0xacc154..0xacc167`)
**Stock raw `Image` SHA-256:** `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6` (12,970,156 B)
**Stock `uImage` SHA-256:** `13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79` (5,195,072 B)

---

## 1. Executive Summary

All 12,970,156 bytes of the reconstructed stock kernel `Image` match factory **100% byte-for-byte** outside the 20-byte `NT_GNU_BUILD_ID` (`0xacc154..0xacc167`).

1. **Link-time GNU Build ID (`KERNEL_BUILD_ID_MODE=link`, default):** `tools/build/build-bsp-kernel-stock.sh` passes `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` via extracted top-level `Makefile` (`LDFLAGS_vmlinux += --build-id=0x...`), eliminating post-build patching (`patch-stock-kernel-build-id.py` kept only for `KERNEL_BUILD_ID_MODE=patch`), preserving `arch/arm/Makefile` (`--no-undefined -X --pic-veneer`), `arch/arm/boot/compressed/Makefile`, `sortextable`, and `KBUILD_LDFLAGS_MODULE` (`8821cu.ko`), and yielding **0 diffs** directly through `make Image` → `make zImage` → `uImage`.
2. **Natural SHA-1 (`KERNEL_BUILD_ID_MODE=natural`):** GNU `ld 2.25` hashes **138,771,303 B** of pre-sort `vmlinux`, of which **128,172,763 B (92.36%)** are stripped DWARF `.debug_*` sections absent from `Image`/`uImage`. Because patches `0001..0006` contain clean-room C compiled with `CONFIG_DEBUG_INFO=y`, natural SHA-1 requires the original NDA-gated `T113-Linux-Auto-v1.1` kernel source or original unstripped `vmlinux`.

---

## 2. Link-Time `--build-id=0x...` Mechanism & Verification

### 2.1 Why Top-Level `Makefile` Override Instead of Command-Line `LDFLAGS_vmlinux=...`

In Linux 5.4.61's Kbuild system:
- `arch/arm/Makefile` line 13 sets:
  ```makefile
  LDFLAGS_vmlinux := --no-undefined -X --pic-veneer
  ```
- Top-level `Makefile` line 1008 appends:
  ```makefile
  LDFLAGS_vmlinux += --build-id
  ```
- `arch/arm/boot/compressed/Makefile` defines its own `LDFLAGS_vmlinux` (including `-T arch/arm/boot/compressed/vmlinux.lds`) for linking the `zImage` decompressor `arch/arm/boot/compressed/vmlinux`.

Passing `LDFLAGS_vmlinux=...` on the `make` command line overrides **both** `arch/arm/Makefile` and `arch/arm/boot/compressed/Makefile` (breaking `zImage` linking with `did you forget -T? / invalid data statement`). Instead, in `KERNEL_BUILD_ID_MODE=link`, `tools/build/build-bsp-kernel-stock.sh` replaces the single exact line in the extracted `$out/source-tree/Makefile`:

```diff
-LDFLAGS_vmlinux += --build-id
+LDFLAGS_vmlinux += --build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263
```

This keeps:
- `arch/arm/Makefile`'s `--no-undefined -X --pic-veneer` intact;
- `arch/arm/boot/compressed/Makefile`'s decompressor `LDFLAGS_vmlinux` intact;
- `scripts/link-vmlinux.sh` + `sortextable` layout identical (`0` byte delta across all sections);
- `KBUILD_LDFLAGS_MODULE += --build-id` untouched (so `8821cu.ko` keeps its natural SHA-1 and byte-identity `7c0a0367...`);
- `make zImage` Kbuild `.vmlinux.cmd` up-to-date so `Image` is never regenerated.

### 2.2 Build Modes in `tools/build/build-bsp-kernel-stock.sh`

| `KERNEL_BUILD_ID_MODE` | Linker Flag (`vmlinux`) | Post-Build Binary Patch | Resulting `Image` / `uImage` |
|---|---|---|---|
| `link` (**default**) | `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` | **None (0 bytes)** | **100% byte-identical** (`902f44fe...` / `13c17296...`) |
| `natural` | `--build-id` (GNU `ld` SHA-1) | **None (0 bytes)** | 0 payload diffs; differs only in the 20-B build ID (`0xacc154..0xacc167`) |
| `patch` (legacy) | `--build-id` (GNU `ld` SHA-1) | `patch-stock-kernel-build-id.py` (20 B) | **100% byte-identical** (`902f44fe...` / `13c17296...`) |

### 2.3 End-to-End Link-Mode Verification

Verified on Linaro GCC 5.3.1-2016.05 (`arm-linux-gnueabi-ld` 2.25.0 Linaro 2016_02) inside `bwrap` with zero post-build patching:

| Artifact | Size (B) | SHA-256 | Diffs vs Stock |
|---|---:|---|---:|
| `vmlinux` (`NT_GNU_BUILD_ID`) | — | Note at `0x00984144`: `07002ca89d308edcf17b1bdca56d38bc46972263` | 0 (note matches) |
| `Image` (direct from `make Image`) | 12,970,156 | `902f44fe517aedd9424fa14adbf4f7c6212f372cfed10b19d479044a53111fa6` | **0** |
| `zImage` (direct from `make zImage`) | 5,195,008 | `dd7fbccace45bbea6862597b86db12644480024ff6e276b93b6014123b9c5a34` | **0** |
| `uImage` (`stock-kernel-wrappers.py pack`) | 5,195,072 | `13c17296c9ed34cff1c355dc717ab76803410bd872a495bdefaca07cdaf89c79` | **0** |

Unit tests in `tests/release/test_stock_kernel_build_id.py` validate:
- `bash -n` syntax and `KERNEL_BUILD_ID_MODE` / `KERNEL_BUILD_ID` input validation;
- GNU `ld 2.25` `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` note emission vs natural `--build-id` using `tools/build/calculate-stock-build-id.py` (confirming identical file size and that only the 20-byte `NT_GNU_BUILD_ID` descriptor differs).

---

## 3. Exact Anatomy of GNU `ld 2.25`'s 138,771,303-Byte SHA-1 Stream

`tools/build/calculate-stock-build-id.py` models GNU binutils 2.25 BFD's exact write-time checksum pass on pre-`sortextable` `vmlinux` (verified to match the linker's emitted SHA-1 on all 64 trial builds in `docs/board-notes/stock-kernel-input-trials.json` and on the control ELF `6ef4fefd...` -> `a776534a8692e21511f8b66c56519f62013e9a44`).

### 3.1 Hash Stream Composition

| Category | Bytes Hashed | Share of Stream | Directly Verifiable in Stock `Image`? | Status vs Stock |
|---|---:|---:|:---:|---|
| ELF headers (`Elf32_Ehdr` 52 B + 9 `Phdr` 288 B + 39 `Shdr` 1,560 B; `e_phoff`/`e_shoff`/`sh_offset` zeroed) | 1,900 | 0.0014% | No (stripped by `objcopy -O binary`) | Unverified for original ELF |
| **Loaded sections** (24 allocated `PROGBITS`/note sections: `.head.text`, `.text`, `.rodata`, `.modinfo`, `__ksymtab*`, `__param`, `__modver`, `__ex_table`, `.ARM.unwind_*`, `.notes`, `.vectors`, `.stubs`, `.init.*`, `.exit.text`, `.data..percpu`, `.data`, `__bug_table`) | **10,596,544** | **7.6360%** | **Yes** | **0 diffs** (outside 36-B zeroed GNU note & 1-B `sortextable` flag at `0xb2a174`) |
| Non-loaded non-debug metadata (`.comment` 45 B + `.ARM.attributes` 51 B) | 96 | 0.00007% | No (corroborated by stock `.ko` modules) | Compatible; not directly observed in stock `vmlinux` |
| **Stripped DWARF debug sections** (8 `.debug_*` sections) | **128,172,763** | **92.3626%** | **No** (stripped by `objcopy -O binary`) | **Unrecoverable from delivered binary** |
| **Total SHA-1 input stream** | **138,771,303** | **100.0000%** | 7.64% checkable | 0 diffs in all checkable bytes |

*Excluded by BFD 2.25 (headers hashed, contents skipped):* `.bss` (`SHT_NOBITS`, 187,152 B), `.shstrtab` (415 B), `.symtab` (2,296,928 B), `.strtab` (1,514,183 B).

### 3.2 Breakdown of the 128,172,763-Byte Stripped DWARF Stream

| Section | Size (B) | What It Encodes (All Hashed Into SHA-1) |
|---|---:|---|
| `.debug_info` | 108,555,503 | All 1,836 CU DIE trees: every function, inline helper, local variable name, parameter name, type definition, and declaration line/column number |
| `.debug_line` | 7,557,562 | Directory tables (`DW_AT_comp_dir`, source dirs, compiler `<stdarg.h>` include dir) + line-number programs for every statement (270,681 file entries; all `mtime=0`, `length=0`) |
| `.debug_loc` | 4,446,836 | Variable register/stack location lists across basic blocks |
| `.debug_abbrev` | 2,609,530 | DIE abbreviation tables |
| `.debug_str` | 2,438,456 | Deduplicated string table of identifiers, `DW_AT_producer`, `DW_AT_comp_dir`, filenames, and compiler include paths |
| `.debug_frame` | 1,371,468 | Call-frame unwind information |
| `.debug_ranges` | 1,120,352 | Non-contiguous code address ranges per lexical block / inline |
| `.debug_aranges` | 73,056 | Address-range lookup tables |

---

## 4. Forensic Audit of Factory Build Inputs

### 4.1 Recovered & Verified Factory Inputs

| Input | Recovered Value | Forensic Evidence |
|---|---|---|
| Kernel source tree (`__FILE__`) | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/kernel/linux-5.4` | 737 unique `/home/` paths embedded in stock `Image` |
| Earlier checkout source / `O=` | `/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/kernel/linux-5.4` & `.../out/kernel/build` | `DW_AT_comp_dir` & `include_directory` in stock `8821cu.ko` (`7c0a0367...`) and `xr829.ko` (`407b0013...`) |
| Factory SDK target / Buildroot layout | `board/config`: `t113` / `evb1_auto` / `longan`; Buildroot root `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot` | Newly recovered from stock rootfs files (`ghzserg/FF`: `stock/usr/bin/mysqlbug`, `stock/lib/bash/Makefile.inc`, `stock/usr/lib/python3.7/config-3.7m-arm-linux-gnueabi/Makefile`, `stock/usr/lib/xml2Conf.sh`) |
| Userspace vs Kernel toolchains | Userspace Buildroot: Linaro GCC `7.3.1 20180425` (`.../buildroot/host/bin/arm-linux-gnueabi-gcc`); **Kernel:** Linaro GCC `5.3.1 20160412` (`Linaro GCC 5.3-2016.05`) + GNU `ld 2.25` | `mysqlbug` vs Linux-version banner & `8821cu.ko` `DW_AT_producer` |
| Kernel `.config` | SHA-256 `096f50196b283a2922639e777a4315a75f1a680c77eec61bb0400c95c0f68f6a` | Extracted from embedded `IKCONFIG.gz` (26,144 B, byte-identical) |
| Build metadata | `KBUILD_BUILD_USER=root`, `KBUILD_BUILD_HOST=linux-virtual-machine`, `KBUILD_BUILD_VERSION=52`, `KBUILD_BUILD_TIMESTAMP='Wed Aug 23 15:33:33 CST 2023'`, `SOURCE_DATE_EPOCH=1692776013`, `uImage` timestamp `1692776025` | Stock Linux-version banner & legacy `uImage` header |
| Other factory binaries audited | `boot0.bin`, `u-boot-backup.bin`, `optee.bin`, `uImage`, `md5.ko`, `sha1_generic.ko`, `sunxi-ce.ko`, `gt9xxnew_ts.ko`, `xr819s.ko`, `vf-test.ko` | 0 `/home/` paths in `boot0.bin`/`u-boot-backup.bin`/`optee.bin`; only `8821cu.ko` and `xr829.ko` retain `.mod.c` DWARF |
| Public upstream Linux 5.4 mirrors | `guanglun/longan-t113-linux-5.4@d51ad00c` (pinned base), `iLotusK9/linux_kernel_aw_t113@349a0b9` (4 backport files), `open-cores/tina-t113-linux-5.4-new` | Both `guanglun` and `open-cores` omit `drivers/net/can/sunxi_can*`; `T113-Linux-Auto-v1.1` remains NDA-gated |

### 4.2 Natural-SHA1 Trial Matrices

1. **Prior 64-case matrix (`docs/board-notes/stock-kernel-input-trials.json`):**
   - Tested 2 `O=` directories (`.../out/kernel/build` vs earlier checkout `.../hard_t113/.../out/kernel/build`) × 4 toolchain paths (`out/gcc-linaro-5.3.1...`, `out/toolchain/gcc-linaro-5.3.1...`, `out/external-toolchain/gcc-arm`, earlier checkout) × 8 `sunxi_can` debug/assembly profiles (`canonical`, `native-helper`, `helper-g0`, `both-g0`, `caller-g0`, `native-helper-caller-g0`, `generated-S`, `vendor-producer-S`).
   - Result: **64/64** produced exact 12,970,156-B `Image` with **0 diffs outside the 20-byte build ID**, and **64/64** matched `calculate-stock-build-id.py`, with **0/64** matching `07002ca89d308edcf17b1bdca56d38bc46972263`.
2. **Newly discovered Longan Buildroot layout trial (2026-12-12):**
   - Tested `O=/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/kernel/build` with `STOCK_TOOLCHAIN_DIR=/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot/host/opt/ext-toolchain` in `KERNEL_BUILD_ID_MODE=natural`.
   - *(Trial result recorded in Section 4.3 below.)*
   - Note: inspecting the compiled object tree showed that **43–44 `.o` files** out of 1,880 embed the toolchain's `<toolchain>/lib/gcc/arm-linux-gnueabi/5.3.1/include` directory path into `.debug_line` / `.debug_str` (via `#include <stdarg.h>` / `<stddef.h>`).

### 4.3 Newly Executed Natural-Mode Factory Path Trial

Clean `KERNEL_BUILD_ID_MODE=natural` build with the newly recovered `t113/evb1_auto/longan` factory paths (Linaro GCC 5.3.1, `bwrap` namespace, zero post-build patching):

| Parameter / Result | Value |
|---|---|
| `O=` (`STOCK_OUT_DIR`) | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/kernel/build` |
| `STOCK_TOOLCHAIN_DIR` | `/home/linux/work/hard_t113_s3/t113/T113/T113-Linux-Auto-v1.1/out/t113/evb1_auto/longan/buildroot/host/opt/ext-toolchain` |
| Natural `NT_GNU_BUILD_ID` | `f5108dc75c862bea4642a5cdeab87549a2f560c9` (`matches_stock_build_id: false`) |
| `Image` size | `12,970,156 B` (0-byte delta) |
| Diffs outside `0xacc154..0xacc167` | **`0`** |
| `Image` SHA-256 | `55071a3c1abf74b70b4ba5b23b7b78e9c4e3cad80129a93eacd5c19f0d4960ae` |

---

## 5. Honest Accounting of Unrecovered DWARF-Sensitive Unknowns

Even if the exact factory `O=` directory and Linaro 5.3.1 toolchain install path were known with 100% certainty, **every single one of the following unrecovered inputs directly mutates the 128,172,763-byte DWARF stream** hashed by GNU `ld 2.25`:

1. **Clean-room / reconstructed C sources in `vendor/kernels/stock-patches/0001..0006` (compiled with `-g`):**
   - `0006-stock-can.patch` (`drivers/net/can/sunxi_can_asm.c`, 456 lines): clean-room C reconstruction with inferred helper function names (`arithmetic_before`, `start_before`, `timing_before`, `transmit_identifier_arithmetic`, etc.), local variable names (`pre_a`, `pre_b`, `common_a`, etc.), comments, and line numbers — all emitted into `.debug_info`, `.debug_line`, and `.debug_str`.
   - `0001-source-integration.patch` (`drivers/net/can/sunxi_can_asm.h`, 149 lines): reconstructed header macros, prototypes, and line numbers.
   - `0002-stock-display.patch` (`dev_fb.c`, `dev_disp.c`, `dev_disp.h`): reconstructed 109-line `fb_free_bootlogo_buffer()` with inferred `enum` tags, local variable names, commented-out block, and line numbers.
   - `0003-stock-gmac-spi.patch` (`sunxi-gmac.c`, `spi-sunxi.c`): reconstructed `u32 value`, `u32 poll_time`, and explicit `#line 909` / `#line 1394` directives to match runtime diagnostic lines (intermediate DWARF line entries and local names remain reconstructed).
   - `0004-stock-goodix-mmc.patch` (`gt9xx.c`, `gt9xxnew/Makefile`, `sunxi-mmc.c`): reconstructed debug prints and `CFLAGS_gt9xx.o += -DDEBUG`.
   - `0005-stock-tail.patch` (`sun6i-dma.c`, `sun4i-ts.c`, `sunxi-iommu.c`, `fs/fuse/dir.c`, `disp_lcd.c`): reconstructed `qa_addr`, `ic_ver_addr`, `disp_cfg_addr` locals and line offsets.
2. **Exact factory Linaro 5.3.1 toolchain directory:** `mysqlbug`/`Makefile.inc` establish the Buildroot host path for userspace GCC 7.3.1, not the separate Linaro 5.3.1 kernel toolchain path embedded in 43–44 kernel `.o` files.
3. **Unretained original ELF metadata:** pre-`sortextable` `__ex_table` ordering, original ELF/program/section headers (1,900 B), and original `.comment`/`.ARM.attributes` bytes (96 B) are stripped before `Image`/`uImage` delivery.

### Conclusion

- **What IS proven:** The reconstructed kernel source + Linaro 5.3.1 build reproduces **100% of the runtime kernel** (all 12,970,156 B of `Image`, 5,195,008 B of `zImage`, and 5,195,072 B of `uImage`) with **zero post-build binary patching** when GNU `ld 2.25` is given `--build-id=0x07002ca89d308edcf17b1bdca56d38bc46972263` at link time (`KERNEL_BUILD_ID_MODE=link`).
- **What would be required for a natural SHA-1 match:** Obtaining the original NDA-gated Allwinner `T113-Linux-Auto-v1.1` + FlashForge kernel source tree (exact comments, blank lines, local variable spellings, and `sunxi_can_asm` source) plus the exact factory Linaro 5.3.1 install path — or the original unstripped `vmlinux` ELF.
