# Factory AD5M Pro Eboard 64-KiB IAP bootloader (`lab/eboard-iap-rebrew/`, ARMCC 5.06u6)

Clean-room decompilation of the 64-KiB IAP bootloader on the FlashForge Adventurer 5M Pro extruder board (Eboard) (`0x08000000..0x0800FFFF` on the Nationstech N32G455 Cortex-M4F MCU), rebuilt with Keil MDK / ARMCC 5.06u6.

- Reference SWD dump: `original/mcu-rebrew/ad5mpro_eboard_bootloader.bin` (`65,536 B`, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`), staged from [`maci0/ad5m-decomp-deps`](https://github.com/maci0/ad5m-decomp-deps) and wrapped to ELF32 (`original/mcu-rebrew/ad5mpro_eboard_bootloader.elf`, active region `0x08000000..0x0800248C`, `9,356 B`).
- Compiler: Keil MDK 5.29 ARM Compiler 5.06u6 (build 750) in free MDK-Lite mode (`ARM_TOOL_VARIANT=mdk_lite`) running via Wine (`build/toolchains/armcc-5.06u6/`, packaged in `ad5m-decomp-deps`).
- SDK: Pinned Nationstech [`third_party/n32g45x-sdk/`](../../third_party/n32g45x-sdk/) (`N32G45x` CMSIS + StdPeriph drivers) plus 9 N32G45x SDK v1.x overrides in [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c).

---

## Reconstruction summary

| Component | Source | Functions | Match status |
|---|---|---:|---|
| First-party FlashForge IAP | [`src/main.c`](src/main.c), [`src/bsp_uart.c`](src/bsp_uart.c), [`src/n32g45x_it.c`](src/n32g45x_it.c), [`src/ringbuf.c`](src/ringbuf.c), [`src/crc16.c`](src/crc16.c) | 30 / 30 | Byte-identical (zero code, relocation or literal diffs) |
| N32G45x SDK v1.x overrides | [`src/n32g45x_sdk_v1.c`](src/n32g45x_sdk_v1.c) (`DMA_DeInit`, `FLASH_*`, `SetSysClock`, `SystemInit`, `TIM_ClrIntPendingBit`, `USART_Init`) | 9 / 9 | Byte-identical |
| N32G45x SDK v2.2, unmodified | `third_party/n32g45x-sdk/` (`BKP_*`, `DMA_*`, `GPIO_*`, `NVIC_*`, `PWR_*`, `RCC_*`, `TIM_*`, `USART_*`) | 24 / 24 | Byte-identical |
| ARMCC Microlib (`mc_w.l` / `mf_w.l`) | `memcpya`, `memseta`, `strlen`, `uidiv`, `uldiv`, `printfa`, FP helpers, `init`, `__dclz77c` via [`eboard_iap.sct`](eboard_iap.sct) | 16 / 16 | Byte-identical |
| Initialized `.data` and `.constdata` | [`src/globals.c`](src/globals.c) + `n32g45x_rcc.c` (`ER_RW` `0x2e0` B compressed to `164 B` for `__decompress1`, `64 B` `.constdata`, `ER_ZI` `0x2628` B, `SP = 0x20002908`) | n/a | Byte-identical (`164/164 B` compressed `.data`, `64/64 B` `.constdata`) |
| **Full active image (`0x08000000..0x0800248C`)** | [`build-eboard-iap.py`](build-eboard-iap.py) (`9,356 B`, `delta = +0 B`) | **63 / 63 C + 16 / 16 RT** | **9,356/9,356 B (100.00%, 0 diffs), same SHA-256 `8b28b92a…`** |

> [!NOTE]
> Vector slot 23 (`factory_vec23.s`): The captured factory SWD dump contains `0x085C01C7` in unused IRQ slot `vec[23]` (`EXTI1_IRQHandler @ 0x0800005c`, byte `0x5e = 0x5c` vs `Default_Handler = 0x080001c7`). [`src/factory_vec23.s`](src/factory_vec23.s) overrides the `[WEAK]` `EXTI1_IRQHandler` from `startup_n32g45x.s` so the rebuilt active image matches 9,356/9,356 B (100.00%, SHA-256 `8b28b92a190e34fa48e2d886052350c450ec44a4b1a4a3658c8c328342e6845e`). Pass `--clean-vectors` to `build-eboard-iap.py` to omit the override and use `Default_Handler`.
>
> For an open-source functional drop-in replacement built with GCC, which requires no Wine/ARMCC, see [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../mcu-rebrew/src/eboard_iap/eboard_iap.c) (`1,260 B`, padded to `64 KiB`).

---

## Reverse-engineering findings

1. Factory dump layout (`65,536 B`):
   - `0x08000000..0x0800248B` (`9,356 B`): Active FlashForge Eboard IAP bootloader compiled with Keil ARMCC 5.06 (`--cpu=Cortex-M4.fp --thumb -O0 -g --c99 --split_sections -D__MICROLIB -DHSE_VALUE=12000000`).
   - `0x0800248C..0x080027FF` (`884 B`): `0xFF` erased flash to the 2-KiB page boundary.
   - `0x08002800..0x0800FFFF` (`55,296 B`): Un-erased Nationstech factory wafer-test image (`HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`).
2. Warm-reset bypass and XMODEM-1K protocol:
   - If `BKP_ReadBkpData(BKP_DAT1) == 0x1234`, clears `BKP_DAT1`, waits 2,000,000 loop iterations, and jumps to `0x08010000` (`iap_load_app`).
   - Otherwise initializes `USART1` (`PA9`/`PA10`, `115200 8N1`, DMA1 CH4 TX + CH5 RX circular `1035 B`) and emits `"Ready.\r\n"` every `0x002BB14C` iterations.
   - `USART1_IRQHandler` (`IDLEF`) handles `'A'` (boot app), `'C'` (unlock flash and erase 80 × 2 KiB = 160 KiB starting at `0x08010000`), `0x01` (`SOH`, 1,030-byte frame with 1,024-byte payload + little-endian XMODEM CRC-16), and `0x04` (`EOT`, lock flash and `NVIC_SystemReset()`).
3. Leftovers kept so that SRAM matches 1:1:
   - `.data` (`0x2000001c..0x200002b3`) contains 8 unused FlashForge Finder/Creator bed-leveling G-code string arrays (`G90\nG28\nM132 X Y Z A B\n`, etc.) left over from an older FlashForge project template.
   - `g_printf_len` is defined as 1-byte `uint8_t` at `0x200002c1` in `.data` while `bsp_uart.c` accesses it via a 32-bit `extern uint32_t` store/load.

---

## Setup and verification

1. Install reference binaries and Keil MDK 5.29 ARMCC 5.06u6 (from the private `ad5m-decomp-deps` repo, with `wine`/`wine32`):
   ```bash
   sudo apt-get install -y wine wine32:i386
   ../ad5m-decomp-deps/install.sh .
   ```
2. Run per-function Rebrew verification, the full ARMCC link and the byte-level check:
   ```bash
   make test-eboard-iap
   ```
   Or directly:
   ```bash
   python3 lab/eboard-iap-rebrew/build-eboard-iap.py --verify
   ```
