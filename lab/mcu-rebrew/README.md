# Factory N32G455 Stock Klipper MCU Rebrew Lab (FlashForge AD5M / AD5M Pro)

Tracked [Rebrew](https://github.com/maci0/rebrew) workspace and toolchain fingerprint for factory **Nationstech N32G455 (ARM Cortex-M4F, Thumb-2)** Klipper v0.11.0 MCU firmwares (`Mainboard-20230831.bin`, `Eboard-20231012.hex`; **Adventurer 5M Pro 5.2.0** `control-2.2.3.tar.xz`).

> **Important:** Never commit stock binaries. Extract and wrap both images into gitignored `../../build/mcu-rebrew/` via [`extract-mcu.py`](extract-mcu.py).
> **Dependencies & Attribution:** [`DEPENDENCIES.md`](DEPENDENCIES.md) lists the memory map, provenance, and 3-way Rebrew `FUNCTION` vs `LIBRARY` rules.

## Reconstruction Metrics

Both targets build from one unified Rebrew tree ([`src/mcu/`](src/mcu/), `shared_dir = "src/mcu"`) with `BOARD_MAINBOARD=1` / `BOARD_EBOARD=1` defines and dual `// ADDRESS: MCU` + `// ADDRESS: EBOARD` anchors on shared twins. Clean-room C (zero raw opcode / `.word` blobs; standard CMSIS ARM instructions in `armcm_boot.c` / `ff_gpio_write.c` only), compiled with GNU Arm Embedded GCC `10.3-2021.10` (`10.3.1 20210824`, `-O2 -fno-shrink-wrap -ffixed-r10 -mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=softfp -mthumb`).

### Target 1: `mainboard` (`Mainboard-20230831.bin`, `module = "MCU"`)

| Metric | Value | Notes |
|---|---|---|
| **Target binary (`Mainboard-20230831.bin`)** | **38,812 B** (`31,144 B` `.text`, `0x08000000`) | Wrapped as `Mainboard-20230831.elf` (`arch = "arm32-thumb"`), SHA-256 `8b5d42a7…`, 334 functions (`31,014 B` code + `130 B` alignment padding = `31,144 B` `.text`) |
| **FlashForge Custom & Modified (`FUNCTION`)** | **96 functions — 33 EXACT + 63 RELOC (100.0%)** | **9,842 B** across 16 TUs (`ff_lookup.c`, `ff_uart_dma.c`, `ff_spi_i2c_pwm.c`, `ff_system.c`, `ff_gpio_adc.c`, `ff_gpio_write.c`, `ff_loadcell_tvoc.c`, `ff_main.c`, `armcm_boot.c`, `armcm_timer.c`, `n32g45x_it.c`, plus 5 FlashForge-modified Klipper hooks: `sched_main`, `buttons_event`, `analog_in_event`, `command_config_thermocouple`, `command_finalize_config` 1024-move cap) |
| **Upstream Klipper v0.11.0 Core (`LIBRARY`)** | **169 functions — 12 EXACT + 157 RELOC (100.0%)** | **15,186 B** across 25 TUs (`note = "Klipper v0.11.0"`) |
| **Vendor SDK & C Runtime (`LIBRARY`)** | **69 functions — 60 EXACT + 9 RELOC (100.0%)** | **5,986 B**: **Nationstech N32G45x StdPeriph SDK** (48 / `42 EXACT + 6 RELOC` / 3,814 B across 9 TUs, incl. `GPIO_ConfigPinRemap`) + **`newlib-nano`** (8 / `7 EXACT + 1 RELOC` / 374 B: 4 in `newlib_crt.c` + 4 via `rebrew match-lib --archive libc_nano.a`: `memchr`, `setjmp`, `longjmp`, `strcmp`) + **`libgcc`** (9 / `9 EXACT` / 1,710 B via `rebrew match-lib --archive libgcc.a`: `__muldf3`, `__aeabi_drsub`, `__subdf3`, `__floatunsidf`, `__floatsidf`, `__extendsfdf2`, `__floatundidf`, `__fixdfsi`, `__truncdfsf2`) + **`crtbegin.o`** (2 / `2 RELOC` / 64 B: `__do_global_dtors_aux`, `frame_dummy`) + **`crti.o`/`crtn.o`** (2 / `2 EXACT` / 24 B: `_init`, `_fini` in `armcm_boot.c`) |
| **Total Matched (`mainboard`)** | **334 / 334 (100.0%) — 105 EXACT + 229 RELOC** | **31,014 / 31,014 B code (100.0% of executable code; 99.58% of `31,144 B` `.text` + `130 B` alignment padding = 100.0% of `.text`; 79.91% of `38,812 B` flash)** across 43 C TUs (`319` functions) + 15 archive-verified `LIBRARY` entries (`1,980 B`) |
| **Rebrew CLI verification** | **Pass (`rebrew 6.149.0`)** | `rebrew test --target mainboard --all --no-promote`: `319 functions tested across 43 file(s)`, `EXACT 92 (28.8%)`, `RELOC 227 (71.1%)`, `No status changes.`; `rebrew status --target mainboard`: `80.1% of virtual .text (31,098B / 38,812B)` (`96/96` Game + `238` Libraries + `84 B` padding) |
| **Full-image link (`build-stock-mcu.py`)** | **Pass — 100.00% 1:1 SHA-256 (`38,812 / 38,812 B`, `0` diff)** | SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`; `.isr_vector` `400 B`, `.text` `31,144 B`, `.rodata` `7,180 B`, `.data` `80 B`, `.bss` `652 B`; **334/334 (100.0%)** symbols linked; vectors `18/18` PASS, identify dict `2,742 B` exact PASS |

### Target 2: `eboard` (`Eboard-20231012.hex`, `module = "EBOARD"`)

| Metric | Value | Notes |
|---|---|---|
| **Target binary (`Eboard-20231012.hex`)** | **33,608 B** (`25,992 B` `.text`, `0x08010000`) | `94,590 B` Intel HEX (`c8621a42…`) -> decoded `33,608 B` (`fd56bf0b…`), wrapped as `Eboard-20231012.elf`, 300 functions (`25,904 B` code + `88 B` alignment padding = `25,992 B` `.text`) |
| **FlashForge Custom & Modified (`FUNCTION`)** | **85 functions — 33 EXACT + 52 RELOC (100.0%)** | **8,118 B** across 16 TUs (shared twins + `#ifdef BOARD_EBOARD` deltas: `main`, `gpio_out_write`, `gpio_adc_setup`, `analog_in_event` hotend thermistor safety interlock, `buttons_event`, `sched_main`, `command_finalize_config` 2048-move cap, `command_config_thermocouple`, `thermocouple_task`, `console_task` 32-byte magic callback, `ctr_run_initfuncs`, `ctr_run_taskfuncs`, `EXTI15_10_IRQHandler`, `ff_swtimer_init`, `ff_swtimer_poll`, `ff_eboard_led_init`, `serial_init`) |
| **Upstream Klipper v0.11.0 Core (`LIBRARY`)** | **170 functions — 14 EXACT + 156 RELOC (100.0%)** | **15,094 B** across 25 TUs (`note = "Klipper v0.11.0"`; 168 shared twins + Eboard IWDG `watchdog_init` & `watchdog_reset`) |
| **Vendor SDK & C Runtime (`LIBRARY`)** | **45 functions — 38 EXACT + 7 RELOC (100.0%)** | **2,692 B**: **Nationstech N32G45x StdPeriph SDK** (32 / `28 EXACT + 4 RELOC` / 2,198 B across 8 TUs, incl. `SystemInit` VTOR `0x08010000`, `GPIO_SetBits`, `GPIO_ResetBits`) + **`newlib-nano`** (9 / `8 EXACT + 1 RELOC` / 406 B: 5 in `newlib_crt.c`, incl. `memcmp`, + 4 via `rebrew match-lib --archive libc_nano.a`: `memchr`, `setjmp`, `longjmp`, `strcmp`) + **`crtbegin.o`** (2 / `2 RELOC` / 64 B: `__do_global_dtors_aux`, `frame_dummy`) + **`crti.o`/`crtn.o`** (2 / `2 EXACT` / 24 B: `_init`, `_fini` in `armcm_boot.c`) |
| **Total Matched (`eboard`)** | **300 / 300 (100.0%) — 85 EXACT + 215 RELOC** | **25,904 / 25,904 B code (100.0% of executable code; 99.66% of `25,992 B` `.text` + `88 B` alignment padding = 100.0% of `.text`; 77.08% of `33,608 B` flash)** across 42 C TUs (`294` functions) + 6 archive-verified `LIBRARY` entries (`270 B`) |
| **Rebrew CLI verification** | **Pass (`rebrew 6.149.0`)** | `rebrew test --target eboard --all --no-promote`: `294 functions tested across 42 file(s)`, `EXACT 81 (27.5%)`, `RELOC 213 (72.4%)`, `No status changes.`; `rebrew status --target eboard`: `77.2% of virtual .text (25,951B / 33,608B)` (`85/85` Game + `215` Libraries + `47 B` padding) |
| **Full-image link (`build-stock-mcu.py`)** | **Pass — 100.00% 1:1 SHA-256 (`33,608 / 33,608 B`, `0` diff)** | SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`; `.isr_vector` `400 B`, `.text` `25,992 B`, `.rodata` `7,152 B`, `.data` `56 B`, `.bss` `564 B`; **300/300 (100.0%)** symbols linked; vectors `12/12` PASS, identify dict `2,742 B` exact PASS, `Eboard.hex` (`94,606 B`, 2,106 records, decoded == `eboard.bin`) PASS |

### Target 3: `eboard_iap` — Clean-Room Drop-In 64-KiB Eboard IAP Bootloader (`0x08000000`)

> [!IMPORTANT]
> **Clean-room functional drop-in (NOT 1:1 byte-matched):** FlashForge's factory 64-KiB Eboard IAP bootloader (`0x08000000..0x0800FFFF`) is never shipped in OTAs and no public dump exists online. [`src/eboard_iap/eboard_iap.c`](src/eboard_iap/eboard_iap.c) is a **clean-room, wire-compatible drop-in replacement** (`1,156 B` raw → `65,536 B` `0xFF`-padded `eboard_iap_64k.bin` + `eboard_iap.hex`, compiled with `gcc-arm-none-eabi 10.3-2021.10`, `-Os -nostdlib -Wall -Wextra -Werror`) implementing the verified `115200 8E1` XMODEM-1K `IAPCommand` protocol, `"Ready.\r\n"` banner, `'A'`/`'C'`/`EOT` handshake, and `BKP_DR1 == 0x1234` warm-reset bypass. Build & verify via:
> ```bash
> python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify
> ```
> To capture the factory 64-KiB binary for 1:1 Rebrew decompilation, see the **Step-by-Step SWD Dump Guide** in [`docs/board-notes/eboard-iap-bootloader.md`](../../docs/board-notes/eboard-iap-bootloader.md#6-step-by-step-swd-dump-guide-capturing-what-we-need-for-11-recovery).

## Setup

Run from repository root:

### 1. Host Prerequisites & `rebrew` (`>= 6.149.0`)
```bash
sudo apt-get update && sudo apt-get install -y python3 python3-pip curl tar bzip2 xz-utils
pipx install "git+https://github.com/maci0/rebrew.git"   # Python 3.11+
rebrew --version   # expect >= 6.149.0
```

### 2. GNU Arm Embedded `10.3-2021.10` (GCC 10.3.1)
Install into gitignored `build/toolchains/`:

```bash
mkdir -p build/toolchains
curl -fSL -o build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 \
  https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2
echo "97dbb4f019ad1650b732faffcc881689cedc14e2b7ee863d390e0a41ef16c9a3  build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2" | sha256sum -c -
tar -xjf build/toolchains/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2 -C build/toolchains/

# Absolute host_path required by rebrew
TOOLCHAIN_BIN="$PWD/build/toolchains/gcc-arm-none-eabi-10.3-2021.10/bin"
sed -i "s|^host_path = .*|host_path = \"$TOOLCHAIN_BIN\"|" lab/mcu-rebrew/toolchains/arm-none-eabi-10.3.1.toml
```

### 3. Extract & Wrap Stock MCU Firmwares
Obtain `Adventurer5MPro-5.2.0.tgz` from [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive) (`blobs/stock/Adventurer5MPro-5.2.0.tgz`) or official FlashForge OTA (`5.2.0`, containing `control-2.2.3.tar.xz`). [`extract-mcu.py`](extract-mcu.py) stages both images, decodes the Eboard Intel HEX, verifies pinned SHA-256 digests (`8b5d42a7…`, `c8621a42…` / `fd56bf0b…`), and wraps both as ELF32 ARM Thumb-2 executables in `build/mcu-rebrew/`:

```bash
./lab/mcu-rebrew/extract-mcu.py /path/to/Adventurer5MPro-5.2.0.tgz
```

### 4. Upstream Reference Sources (Optional)
Not required for `rebrew test` (all TUs under [`src/mcu/`](src/mcu/) are self-contained). For extending coverage, see [`DEPENDENCIES.md`](DEPENDENCIES.md):
- **Klipper `v0.11.0`:** <https://github.com/Klipper3d/klipper/tree/v0.11.0> (`src/*.c`)
- **Nationstech N32G45x StdPeriph SDK:** `n32g45x_*.c`, `system_n32g45x.c`, `startup_n32g45x.s`
- **`newlib-nano` & `libgcc`:** bundled in `gcc-arm-none-eabi-10.3-2021.10`

### 5. Verify & Run Rebrew
```bash
cd lab/mcu-rebrew
export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
rebrew toolchain status arm-none-eabi-10.3.1 --json
rebrew test --target mainboard --all --no-promote   # 319/319: 92 EXACT + 227 RELOC
rebrew test --target eboard --all --no-promote      # 294/294: 81 EXACT + 213 RELOC
python3 build-stock-mcu.py --target all --verify    # full-image build & verify (all 3 targets)
./map-mcu-twins.py --no-stock-scan                  # optional twin-overlap inspection
```

Omit `--no-promote` to write verified statuses and digests back to `rebrew-functions.toml`.

## Target Binaries & Mainboard ↔ Eboard Shared Source Analysis

Both firmwares are built from a **single unified source tree with `#ifdef BOARD_MAINBOARD` / `#ifdef BOARD_EBOARD` board selection** (confirmed by [`map-mcu-twins.py`](map-mcu-twins.py) and verified natively in `rebrew-project.toml` via `shared_dir = "src/mcu"`):

- **Mainboard (`Mainboard-20230831.bin`):** `38,812 B` (`31,144 B` `.text`, flash base `0x08000000`, `Reset_Handler` `0x08006c5d`, initial SP `0x20020000`, SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a`). Identical across all **29/29** stock OTAs.
- **Extruder Board (`Eboard-20231012.hex`):** `94,590 B` Intel HEX (`c8621a42…`) -> decoded `33,608 B` (`25,992 B` `.text`, flash base `0x08010000`, `Reset_Handler` `0x08015e7d`, SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8`). Identical across **27** OTAs (`2.4.5..5.2.0`); the first 64 KiB (`0x08000000..0x0800ffff`) is the retained Nationstech/FlashForge IAP bootloader, absent from stock OTA archives.
- **Twin Overlap:** **277 twin pairs** (**88 EXACT + 189 RELOC**) totaling **23,394 B** of shared `.text` (**90.00%** of Eboard `.text`, **75.12%** of Mainboard `.text`), with **257/257** strictly monotonic link order (**0 inversions**), byte-identical 2,742 B zlib Klipper identify dicts (`0x080086a0` vs `0x08017280`), and 75/75 identical `command_index` descriptors (73/75 twin handlers; only `finalize_config` and `config_thermocouple` differ).

## Inferred Toolchain & ABI

Full machine-readable audit: [`toolchain-fingerprint.json`](toolchain-fingerprint.json).

| Property | Inferred Value | Primary Evidence |
|---|---|---|
| **Compiler** | **GNU Arm Embedded `10.3-2021.10` (GCC `10.3.1 20210824`)** | 13-toolchain sweep (`5.4..12.3`): GCC `<= 8.3` fails `libgcc`/`libc_nano`; GCC `>= 11.2` adds `register_tm_clones` to `crtbegin.o` and breaks 14 Wave 1 functions; GCC `9.2.1/9.3.1` score `0/19` on `struct gpio_out` codegen (`ldrd` vs `adds+ldmia`); GCC `10.3.1` uniquely matches `command_neopixel_send` (`0x08002610`/`0x08002630`) and `GPIO_InitPeripheral` (`0x08006ca8`) |
| **Binutils & Runtime** | **GNU Binutils `2.36.1`, `newlib-nano`, `libgcc`** | **12/12** runtime objects (`crtbegin.o`, `libgcc.a` `_arm_muldf3`/`_arm_addsubdf3`/`_arm_fixdfsi`/`_arm_truncdfsf2`, `libc_nano.a` `memchr`/`setjmp`/`strcmp`/`memcpy-stub`/`memmove`/`memset`/`lib_a-init`) match **100%** in `thumb/v7e-m+fp/softfp` on both Mainboard and Eboard |
| **Why `build_versions` says `9.2.1`** | Pre-generated `compile_time_request.c` | FlashForge ran Klipper's `compile_time_request.py` once on an Ubuntu 20.04 VM on `2023-03-17` (`?-20230317_182329-ubuntu20-virtual-machine`, Ubuntu `15:9-2019-q4-0ubuntu1`), froze the generated `compile_time_request.c` (identical in both Mainboard and Eboard), and compiled the out-of-tree Nationstech SDK project with GCC `10.3-2021.10` |
| **CPU / ISA** | Cortex-M4F, **Thumb-2** (`-mcpu=cortex-m4 -mthumb`) | Vector table + Thumb-2 codegen + `SystemInit` enabling CPACR CP10/CP11 |
| **Floating-Point ABI** | **FPv4-SP-D16 `softfp`** (`-mfpu=fpv4-sp-d16 -mfloat-abi=softfp`) | `vdiv.f32` in `thermocouple.c` (`0x080040c4`) passing float in `r0`; `vmov s16, r3` integer spill in `neopixel.c` |
| **Optimization & Codegen Flags** | **`-O2 -fno-shrink-wrap -ffixed-r10`** (no LTO; `-Os` for `libc_nano.a`) | Zero shrink-wrapped functions in stock `.text`; register histogram across ALL `.text` in both Mainboard (`r8=268, r9=187, r10=0, fp=113, ip=144`) and Eboard (`r8=224, r9=164, r10=0, fp=92, ip=108`) proves `r10` is never allocated; **319/319** (`mainboard`) and **294/294** (`eboard`) byte-exact/reloc-exact Rebrew matches |
| **Build System** | Out-of-tree Nationstech N32G45x StdPeriph SDK project | Unified Mainboard/Eboard source tree with `#ifdef` board selection + runtime `lookup_static_string_id` (`0x08004970`) / `lookup_encoder` (`0x08004db4`) helpers |
