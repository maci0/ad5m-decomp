# Factory N32G455 MCU firmware dependency and library inventory

Complete provenance and Rebrew attribution inventory for FlashForge's factory Nationstech N32G455 (ARM Cortex-M4F, Thumb-2) Klipper v0.11.0 MCU firmwares:

- `Mainboard-20230831.bin`: `38,812 B` (`31,144 B` `.text`), flash base `0x08000000`, SHA-256 `8b5d42a78de773c105bc037a49bf0fb5e4d30dcd378d1709b4e3ace7fac8dd3a` (identical across all 29/29 stock OTAs)
- `Eboard-20231012.hex` (`94,590 B`, SHA-256 `c8621a4279770d1c13e0e32c17d608979536bc4eb3f4516443d15c13dd65bcac`) decodes to `Eboard-20231012.bin`: `33,608 B` (`25,992 B` `.text`), flash base `0x08010000`, SHA-256 `fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8` (identical across 27 OTAs `2.4.5..5.2.0`; 1-byte delta in `finalize_config` vs `2.3.7`)

---

## 1. Rebrew attribution rules (3-way breakdown: `FUNCTION` vs `LIBRARY`)

These rules separate FlashForge's proprietary/modified code from unmodified upstream third-party frameworks, vendor SDKs, and C runtime libraries in the reconstruction metrics:

1. FlashForge custom and modified firmware (`kind = "FUNCTION"`):
   - `mainboard`: 79 functions (25 EXACT + 54 RELOC, 8,276 B) across 13 TUs.
   - `eboard`: 66 functions (25 EXACT + 41 RELOC, 6,512 B) across 13 TUs (55 shared twins + 11 `#ifdef BOARD_EBOARD` deltas).
   - Covers:
     - FlashForge N32G455 board port and proprietary drivers: `ff_lookup.c` (out-of-tree runtime `lookup_static_string_id` / `lookup_encoder` / `ctr_run_*` glue), `ff_uart_dma.c` (Mainboard-only UART4/UART5 + DMA1/DMA2 + console TX), `ff_spi_i2c_pwm.c` (N32G455 SPI/I2C/PWM drivers), `ff_system.c` (`gpio_peripheral`, `dynalloc_start`, and system helpers), `ff_gpio_adc.c` (GPIO/ADC HAL), `ff_loadcell_tvoc.c` (Mainboard EXTI15/TIM4/swtimer loadcell/TVOC drivers; Eboard EXTI11/TIM4/swtimer + PB7 heater-interlock LED), `ff_main.c` (`USART1_IRQHandler`, `serial_enable_tx_irq`, `serial_init`), `armcm_timer.c` (Cortex-M4 timer/IRQ/allocator stubs), `n32g45x_it.c` (IRQ handlers).
     - FlashForge-modified Klipper functions (4 functions with `#ifdef BOARD_EBOARD` board-specific hooks): `analog_in_event` (`adccmds.c`, Eboard hotend thermistor out-of-range interlock), `buttons_event` (`buttons.c`, `ff_button0_state` on both + `ff_button2_state` on Mainboard), `sched_main` (`sched.c`, board-specific init sequence), `command_config_thermocouple` (`thermocouple.c`, Mainboard SPI lookup vs Eboard error code).
2. Upstream Klipper v0.11.0 MCU core (`kind = "LIBRARY"`, `note = "Klipper v0.11.0"`):
   - `mainboard`: 152 functions (11 EXACT + 141 RELOC, 12,780 B) across 24 TUs.
   - `eboard`: 154 functions (13 EXACT + 141 RELOC, 12,832 B) across 25 TUs (all 152 Mainboard Klipper core twins + Eboard hardware IWDG `watchdog_init` and `watchdog_reset` in `ff_system.c`).
   - Covers unmodified upstream Klipper v0.11.0 MCU core modules (`adccmds.c`, `basecmd.c`, `buttons.c`, `command.c`, `debugcmds.c`, `endstop.c`, `gpiocmds.c`, `i2ccmds.c`, `lcd_hd44780.c`, `lcd_st7920.c`, `neopixel.c`, `pulse_counter.c`, `pwmcmds.c`, `sched.c`, `sensor_adxl345.c`, `sensor_angle.c`, `sensor_mpu9250.c`, `spi_software.c`, `spicmds.c`, `stepper.c`, `thermocouple.c`, `tmcuart.c`, `trsync.c`, `crc16_ccitt` in `armcm_timer.c`, and Eboard `watchdog_*` in `ff_system.c`).
3. Vendor SDK and C runtime libraries (`kind = "LIBRARY"`):
   - `mainboard`: 51 functions (44 EXACT + 7 RELOC, 3,606 B) across 10 TUs:
     - Nationstech N32G45x StdPeriph SDK (`note = "Nationstech N32G45x StdPeriph SDK"`): 47 functions (41 EXACT + 6 RELOC, 3,438 B) across 9 TUs (`n32g45x_adc.c`, `n32g45x_dma_bkp.c`, `n32g45x_flash_pwr.c`, `n32g45x_gpio.c`, `n32g45x_misc_exti.c`, `n32g45x_rcc.c`, `n32g45x_tim.c`, `n32g45x_usart.c`, plus `SystemInit` in `ff_system.c`).
     - `newlib-nano` (`note = "newlib-nano"`): 4 functions (3 EXACT + 1 RELOC, 168 B) in `newlib_crt.c` (`__libc_init_array`, `memcpy`, `memmove`, `memset`).
   - `eboard`: 37 functions (32 EXACT + 5 RELOC, 2,398 B) across 9 TUs:
     - Nationstech N32G45x StdPeriph SDK (`note = "Nationstech N32G45x StdPeriph SDK"`): 32 functions (28 EXACT + 4 RELOC, 2,198 B) across 8 TUs (29 shared twins + `SystemInit` with VTOR `0x08010000`, `GPIO_SetBits`, `GPIO_ResetBits`).
     - `newlib-nano` (`note = "newlib-nano"`): 5 functions (4 EXACT + 1 RELOC, 200 B) in `newlib_crt.c` (`__libc_init_array`, `memcmp`, `memcpy`, `memmove`, `memset`).

> Format=3 annotation rule: source files in `src/mcu/*.c` carry only `// ADDRESS: MCU 0x<va>` and/or `// ADDRESS: EBOARD 0x<va>` markers (with `#ifdef BOARD_EBOARD` / `#ifdef BOARD_MAINBOARD` deltas); `kind`, `note`, `size`, `symbol`, and per-function `cflags` live exclusively in `rebrew-functions.toml`.

---

## 2. `Mainboard-20230831.bin` memory and code map (`38,812 B`, `0x08000000..0x0800979c`)

| Address Range | Size | Section / Component | Rebrew Kind / Note | Notes |
|---|---:|---|---|---|
| `0x08000000..0x0800018f` | 400 B | Cortex-M4F Vector Table (`g_pfnVectors`) | `LIBRARY` (startup) | Initial SP `0x20020000`, `Reset_Handler` `0x08006c5d`, `Default_Handler` `0x08006ca5`, 18 active exception/IRQ vectors |
| `0x08000190..0x0800095f` | 2,000 B | CRT (`crtbegin.o`) + `libgcc.a` softfp + early helpers | `LIBRARY` (`libgcc`) | `frame_dummy` (`0x08000190`), `_arm_muldf3`, `_arm_addsubdf3`, `_arm_fixdfsi`, `_arm_truncdfsf2` (100% matched to GCC 10.3.1 `thumb/v7e-m+fp/softfp`) |
| `0x08000960..0x0800486f` | 16,144 B | Klipper v0.11.0 MCU core (alphabetical TUs) | `LIBRARY` (`Klipper v0.11.0`) / `FUNCTION` (4 hooks) | 23 Klipper TUs (`adccmds`..`trsync`); 4 FlashForge-modified hooks (`analog_in_event`, `buttons_event`, `sched_main`, `command_config_thermocouple`/`thermocouple_task`) |
| `0x08004870..0x08006c5b` | 9,196 B | FlashForge N32G455 platform port + `main` + IRQs | `FUNCTION` (`SystemInit`/`crc16_ccitt` `LIBRARY`) | `SystemInit` (`0x08005680`), runtime string/encoder lookup (`0x08004970`, `0x08004db4`), UART4/5+DMA, loadcell/TVOC, GPIO/ADC/SPI/I2C/PWM, `main` (`0x08006790`), `SysTick_Handler` (`0x08006b40`), `crc16_ccitt` (`0x08006c20`) |
| `0x08006c5c..0x08006ca7` | 76 B | `Reset_Handler` and `Default_Handler` | `LIBRARY` | `startup_n32g45x.s` (`.data` copy `0x0800974c -> 0x20000000` 80 B, `.bss` zero `0x20000050..0x200002dc` 652 B) |
| `0x08006ca8..0x08007a77` | 3,536 B | Nationstech N32G45x StdPeriph SDK | `LIBRARY` (`Nationstech N32G45x StdPeriph SDK`) | `GPIO_*`, `USART_*`, `RCC_*`, `NVIC_*`, `EXTI_*`, `ADC_*`, `TIM_*`, `FLASH_*`, `DMA_*` |
| `0x08007a78..0x08007b3f` | 200 B | `newlib-nano` | `LIBRARY` (`newlib-nano`) | `__libc_init_array` (`0x08007a78`), `memchr`, `setjmp`, `strcmp`, `memcpy`, `memmove`, `memset` |
| `0x08007b40..0x0800974b` | 7,180 B | `.rodata` (strings, `command_index`, identify dict) | Data | Zlib Klipper identify dict @ `0x080086a0..0x08009156` (2,742 B), `command_index` (75 entries × 12 B) @ `0x08009168` |
| `0x0800974c..0x0800979b` | 80 B | `.data` initializers (LMA -> `0x20000000`) | Data | Copied to SRAM by `Reset_Handler` |
| **Total** | **38,812 B** | **Complete `Mainboard-20230831.bin`** | n/a | **334 functions, 31,014 B of code in `31,144 B` `.text`, all matched** |

---

## 3. Component provenance summary

| Component | Version / Identity | License | Upstream / Source |
|---|---|---|---|
| FlashForge N32G455 Board Port and Extensions | Proprietary AD5M / AD5M Pro HAL + Loadcell/TVOC | Proprietary (clean-room reconstructed here) | Reverse-engineered from `Mainboard-20230831.bin` and `Eboard-20231012.hex` |
| Klipper MCU Core | `v0.11.0` era (identify dict generated `2023-03-17`, compiled out-of-tree) | GPL-3.0 | [`Klipper3d/klipper` (`v0.11.0`)](https://github.com/Klipper3d/klipper/tree/v0.11.0) (`src/*.c`) |
| Nationstech N32G45x StdPeriph SDK | N32G45x Firmware Library (`n32g45x_*.c`, `system_n32g45x.c`) | BSD-3-Clause | Nationstech N32G45x SDK |
| `newlib-nano` and `libgcc` | GNU Arm Embedded `10.3-2021.10` (GCC `10.3.1 20210824` + Binutils `2.36.1`) | BSD / GPL-3.0-with-GCC-exception | [ARM Developer (`gcc-arm-none-eabi-10.3-2021.10`)](https://developer.arm.com/-/media/Files/downloads/gnu-rm/10.3-2021.10/gcc-arm-none-eabi-10.3-2021.10-x86_64-linux.tar.bz2) |

> Both `Klipper v0.11.0` (`third_party/klipper`) and `Nationstech N32G45x SDK` (`third_party/n32g45x-sdk`) are pinned as shallow Git submodules under [`../../third_party/`](../../third_party/README.md) (`git submodule update --init --depth 1`).
