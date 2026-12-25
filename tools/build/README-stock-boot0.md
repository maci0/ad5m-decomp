# Stock boot0 source reconstruction

Clean source build reproducing all executable code, board config, initialized data, and packing bytes of the 49,152-byte AD5M `boot0.bin`.

## Build Modes & Provenance (G01, 2026-12-11)

- **Default archive-only mode** (empty commit label; local Tina SDK archive lacked `brandy-2.0/spl/.git` and upstream commit `5224261` remains unrecovered): **11 bytes differ** — 7-char commit label at `0x2f8` (`""` vs `5224261`) and 4-byte additive checksum at `0x0c`. Candidate SHA-256: `dcc60dce4700e9658f3f8c5d25ccdde1d5424b5cbeed16910ea1200779f45cc4`.
- **Opt-in byte-identical packaging** (`BOOT0_COMMIT_LABEL=5224261` or `--commit-label 5224261`, CLI overrides env): `pack-stock-boot0.py` writes the ASCII label into the 16-byte header field at `0x2f8` before computing checksum `0x778af875` at `0x0c`, matching stock `boot0.bin` byte-identically (49,152 B, 0 diffs, SHA-256 `f9397c286a0faba8cf19d7583b8f508470ce5e2ea1e6c53621d77d9f9b66093e`). **Provenance:** `5224261` is an explicit build-version input from factory `boot0`; original Git commit `5224261` remains unrecovered.

When a reference binary is passed as the 4th positional argument, it is read only after packing; the recipe exits non-zero unless the whole file matches, and writes `manifest.json` (diffs, label bytes, compiler hashes, checksum validity). Passing 4 arguments without `STOCK_BOOT0_BIN` performs a reference-free clean build. No hardware is flashed or tested.

## Source Inputs & Toolchains

- **Base:** [szemzoa/sun8iw20_spl @ `aedc18e734ecc71262fb64f962f485a12e56981c`](https://github.com/szemzoa/sun8iw20_spl/tree/aedc18e734ecc71262fb64f962f485a12e56981c), archive SHA-256 `2cb993eb5218ec53c9f35f8aa2435cc9e3fbee5873203149b2159509e9ef775b`.
- **Board & efuse units:** [DongshanPI/100ASK_T113-Pro_TinaSDK @ `a4ec2a23d82a3ee0adcead212c0cb4cf472178d8`](https://github.com/DongshanPI/100ASK_T113-Pro_TinaSDK/tree/a4ec2a23d82a3ee0adcead212c0cb4cf472178d8/lichee/brandy-2.0/spl) (SHA-256 `e23fe799401693a0c93d1e595c2587208a96a231fa7c694bc9ab1ee0bc31b770` and `ceabd84839f88e73ee73a16bd07205fde9e08d576da519139b9722e5eeeaf402`; efuse uses `drivers/sid.c`).
- **Bit-delay & tables:** [smaeul/sun20i_d1_spl @ `d21a737da79521923e2f235891dab7b7fe5692ff` `mctl_hal.c`](https://github.com/smaeul/sun20i_d1_spl/blob/d21a737da79521923e2f235891dab7b7fe5692ff/drivers/dram/sun20iw1p1/lib-dram/mctl_hal.c) (SHA-256 `b89cdc4c78736e0e626906116e680e3567b0c519064141363a088ba4de20f377`; address-access and two reset/indexing fixes; unused code discarded naturally).
- **`nboot/main/boot0_main.c`:** held SDK archive (SHA-256 `6ed0f793436067c694bcec3538b24861b48f8d914c603f48aa5939c26f158197`) with stock UART/control-flow changes.
- **DRAM algorithms:** readable Thumb assembly with named registers, labels, tables, real relocations (does not claim original C spelling; one C routine uses an explicit register preference; plaintext diagnostic strings preserve stock messages/order).
- **Toolchains:** local Linaro GCC **7.2.1 2017.11** (all C/asm except the 92-byte legacy chip-ID C unit) and **4.6.3 2012.02** (chip-ID unit). Compiler binaries are external tools (not bootstrapped); compiler `libgcc.a` is not linked.

```sh
# Archive-only mode (empty label; exits 1 on the 11 provenance bytes)
tools/build/build-stock-boot0.sh \
  /path/to/sun8iw20_spl-aedc18e734ecc71262fb64f962f485a12e56981c.tar.gz \
  /path/to/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi- \
  /path/to/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi- \
  /path/to/original-boot0.bin /tmp/new-boot0-build

# Opt-in byte-identical packaging (reference-free clean build; or pass --commit-label 5224261)
BOOT0_COMMIT_LABEL=5224261 tools/build/build-stock-boot0.sh \
  /path/to/sun8iw20_spl-aedc18e734ecc71262fb64f962f485a12e56981c.tar.gz \
  /path/to/gcc-linaro-7.2.1-2017.11-x86_64_arm-linux-gnueabi/bin/arm-linux-gnueabi- \
  /path/to/gcc-linaro-arm-linux-gnueabi-2012.02-20120222_linux/bin/arm-linux-gnueabi- \
  /tmp/new-boot0-build-clean
```

The bundled extensionless `libdram` ELF is never extracted or linked. The packer implements the deterministic default-seed glibc random stream and additive checksum (no copied stock tail bytes). Git discovery stops at the output directory. Recovered MMC diagnostics use explicit integer IDs; no `#line` overrides or line padding.

```sh
python3 -m unittest discover -s tests/release -p test_stock_boot0_packer.py
```

## Runtime Source Closure (2026-10-28)

The three target runtime routines (`_udivsi3` 632 B, `_divsi3` 688 B, `_dvmd_lnx` 12 B) are compiled from unmodified [GNU GCC 7.2.0 ARM sources](../../vendor/runtime/gcc-7.2.0-arm/README.md) with pinned Linaro 7.2.1 and archived deterministically. Relinking reproduces all 34,592 raw and 49,152 packed bytes ([proof](../../docs/board-notes/stock-boot0-runtime-proof.json)); `manifest.json` records runtime source and archive hashes. This closes the prebuilt target-runtime dependency, not compiler bootstrap or the unrecovered commit label.

With pinned GCC 4.6.3 restored and hash-checked, a fresh build at `build/stock-boot0-runtime/fresh-source-runtime` reproduces candidate SHA-256 `dcc60dce4700e9658f3f8c5d25ccdde1d5424b5cbeed16910ea1200779f45cc4` (exits 1 on the 11 provenance bytes in strict stock comparison). QEMU ARM verifies 6 unsigned divisions, 6 signed divisions, and SIGFPE divide-by-zero dispatch freestanding without libc:

```sh
BOOT0_RUNTIME_CROSS=/path/to/linaro72/bin/arm-linux-gnueabi- \
  python3 tests/release/test_stock_boot0_runtime.py
```
