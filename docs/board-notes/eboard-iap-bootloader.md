# Eboard 64-KiB IAP Bootloader (`0x08000000`) & N32G455 Reference

Research dossier for the AD5M / AD5M Pro Extruder Board (Eboard) resident 64-KiB IAP bootloader (`0x08000000..0x0800FFFF`) on **Nationstech N32G455**, official datasheets/manuals, and SWD dump guide.

> [!IMPORTANT]
> - **Factory SWD dump (`ad5mpro_eboard_bootloader.bin`, 65,536 B, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`):** staged via `ad5m-decomp-deps` at `original/mcu-rebrew/ad5mpro_eboard_bootloader.{bin,elf}`. Built with **Keil MDK 5.29 / ARMCC 5.06u6 (build 750)** (`--cpu=Cortex-M4.fp -O0 --c99 -D__MICROLIB`): active bootloader `0x08000000..0x0800248C` (`9,356 B`, SP `0x20002908`, Reset `0x080001ad`), `0xFF` pad to `0x08002800`, and leftover wafer-test firmware (`HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`) in `0x08002800..0x0800FFFF`.
> - **100% Factory Reconstruction (`lab/eboard-iap-rebrew/`):** 63/63 C funcs (30 FlashForge + 9 SDK v1.x overrides + 24 SDK v2.2), 16/16 microlib RT objects, 64/64 B `.constdata`, 164/164 B compressed `.data` (`ER_RW` `0x2e0` B) link **9,356/9,356 B (100.00%, 0 diffs, SHA-256 `8b28b92a…`)** via `make test-eboard-iap` (`src/factory_vec23.s` reproduces `vec[23] = 0x085C01C7`; `--clean-vectors` uses `Default_Handler`).
> - **Clean-room GCC drop-in:** [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c), built/verified via `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify` (`1,220 B` raw → `65,536 B` `0xFF`-padded `eboard_iap_64k.bin` + `eboard_iap.hex`).

## 1. Binary Availability & Factory Dump

- `original/mcu-rebrew/ad5mpro_eboard_bootloader.bin` (`65,536 B`, SHA-256 `f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db`):
  - `0x08000000..0x0800248B` (`9,356 B`): active IAP (Keil MDK / ARMCC 5 + N32G45x StdPeriph: `USART1_IRQHandler` + DMA RX, `FLASH_EraseOnePage` × 80 = 160 KiB, `FLASH_ProgramWord`, `BKP_ReadBkpData(4) == 0x1234`).
  - `0x0800248C..0x080027FF` (`884 B`): `0xFF` erased flash to 2-KiB boundary.
  - `0x08002800..0x0800FFFF` (`55,296 B`): un-erased wafer-test image (`HELLO NZ3601 FT/CP COS V1.09`, `May 18 2020`).
- **Absent from OTAs:** stock USB/cloud OTAs ship only the `0x08010000` app (`Eboard-20231012.hex`).
- **SWD capture:** dump `0x08000000..0x0800FFFF` or 512 KiB via `PA13`/`PA14`/`NRST`/`GND` ([`FLASHING-AND-RECOVERY.md`](../FLASHING-AND-RECOVERY.md#dumping-flash-via-swd-capturing-the-missing-64-kib-eboard-iap)).

---

## 2. Verified Bootloader Architecture & Memory Map

| Property | Verified Value | Provenance |
|---|---|---|
| **Target MCU** | Nationstech **N32G455** (`N32G455xC` / `N32G455xE`, ARM Cortex-M4F, 144 MHz, 12 MHz HSE, 512 KiB Flash, 144 KiB SRAM) | Stock `Eboard-20231012.hex` + PCB scans (`g992`) |
| **Bootloader Region** | `0x08000000 .. 0x0800FFFF` (64 KiB, Flash pages 0–31 @ 2 KiB/page) | `Eboard-20231012.hex` load address + `kiln-os` |
| **Application Region** | `0x08010000 .. 0x0807FFFF` (up to 448 KiB; `SCB->VTOR = 0x08010000`) | [`lab/mcu-rebrew/linker/eboard.ld`](../../lab/mcu-rebrew/linker/eboard.ld) |
| **App Validation Check** | Factory: `(initial_SP & 0x2FFE0000) == 0x20020000` (stack pointer at `0x08010000`). `kiln-os` documents `0x20000000`. | [`main.c`](../../lab/eboard-iap-rebrew/src/main.c#L18) (byte-identical); `djvalic/kiln-os` (`docs/mcu-flashing.md`) |
| **Host UART Link (AD5M)** | MCU `USART1` (`PA9` TX / `PA10` RX) ↔ Allwinner T113-S3 **`/dev/ttyS1`** (`uart1`, `PG6`/`PG7`) | Stock `kernel.dts` + `xblax` `boot_eboard_mcu.c` |
| **Serial Framing** | **`115200 8E1`** (even parity, `INPCK` clear) in IAP mode; **`230400 8N1`** once Klipper runs | `sterling5241/free-ad5x` `IAPCommand.c` + `kiln-os` `tools/flash_iap.py`. **Unresolved:** the byte-identical factory source sets `USART_PE_NO` (8N1, [`bsp_uart.c`](../../lab/eboard-iap-rebrew/src/bsp_uart.c#L131)); keep `8E1`, the hardware-tested host setting, until this is measured. |
| **Warm-Reset Bypass Flag** | **`BKP_DAT1` (`BKP_DR1`) @ `0x40006C04` == `0x1234`** | **Directly verified in our own Eboard decomp**: [`armcm_reset()`](../../lab/mcu-rebrew/src/mcu_boot/cmsis_irq.c#L74-L84) enables `RCC_APB1_PERIPH_PWR \| RCC_APB1_PERIPH_BKP` (`0x18000000`), calls `PWR_BackupAccessEnable(ENABLE)`, writes `BKP_WriteBkpData(4, 0x1234U)`, and triggers `SCB->AIRCR = 0x05FA0004`. |

### Reset vs. Power-On Decision Tree

1. **Cold Power-On (or reset with `BKP_DR1 != 0x1234`):**
   - Backup domain register `BKP_DR1` (`0x40006C04`) is `0x0000` (not `0x1234`).
   - Bootloader stays **resident** on `USART1` at `115200 8E1` and repeatedly transmits `"Ready."` (or `"Ready\r\n"`).
   - Waits indefinitely for either `'A'` (`0x41`, start app) or `'C'` (`0x43`, enter flash upload).
2. **Warm Software Reset (`FIRMWARE_RESTART` from Klipper):**
   - Stock Eboard `armcm_reset()` writes `0x1234` to `BKP_DR1` before `NVIC_SystemReset()`.
   - Bootloader checks `BKP_DR1 == 0x1234`, skips the `"Ready."` wait loop, sets `SCB->VTOR = 0x08010000`, and jumps directly to the application reset handler.
3. **Entering IAP from a Running Klipper App (without Power-Cycle):**
   - Host sends Klipper's serial bootloader request string at `230400 8N1`:
     ```sh
     stty 230400 < /dev/ttyS1
     printf '~ \x1c Request Serial Bootloader!! ~' > /dev/ttyS1
     ```
   - On modded Klipper builds (xblax / Kiln OS / OpenCreator `c5_reset_bootloader`), the MCU performs `NVIC_SystemReset()` **without** setting `BKP_DR1 = 0x1234` (or clears `BKP_DR1` first), causing the bootloader to stay resident and emit `"Ready."`.
   - On stock FlashForge Eboard firmware, a cold power-cycle is used by `app_startup.sh` when the `/opt/PROGRAM/control/<ver>/Update` flag file is present.

---

## 3. Verified Wire Protocol (`IAPCommand` — Custom XMODEM-1K Derivative)

Proven directly from Ghidra decompilation of FlashForge's `IAPCommand` (`sterling5241/free-ad5x`: `ifs/iap/IAPCommand.c`) and hardware-verified on live N32G455 toolhead boards by `djvalic/kiln-os` (`tools/flash_iap.py`).

### 3.1 Serial Port Configuration
- **Baud:** `115200`
- **Framing:** **8 data bits, Even parity, 1 stop bit (`8E1`)**, raw mode (`iflag = 0` with `INPCK` clear, `oflag = 0`, `cflag = CS8 | CREAD | CLOCAL | PARENB`).

### 3.2 Control Bytes
| Byte | Hex | Direction | Meaning |
|---|---|---|---|
| `SOH` | `0x01` | Host → MCU | Start of 1030-byte firmware data frame |
| `EOT` | `0x04` | Host → MCU | End of transmission |
| `ACK` | `0x06` | MCU → Host | Command / frame accepted |
| `HD` | `0x07` | MCU → Host | `"Update :HD"` — no update / skip |
| `NAK` | `0x15` | MCU → Host | Frame CRC or framing error; resend frame |
| `'A'` | `0x41` | Host → MCU | Jump to application at `0x08010000` |
| `'C'` | `0x43` | Host → MCU | Sync / request firmware download mode |

### 3.3 Handshake & Transfer Sequence

1. **Boot-Only Path (normal printer startup, e.g. `boot_eboard_mcu.c`):**
   - Wait for `"Ready."` on `/dev/ttyS1` @ `115200`.
   - Send `'A'` (`0x41`).
   - Receive `0x06` (`ACK`). Application begins executing at `0x08010000` and reconfigures `USART1` to `230400 8N1`.

2. **Firmware Flash Path (`IAPCommand <file.hex> /dev/ttyS1` / `flash_iap.py`):**
   - **Sync:** Host sends `'C'` (`0x43`) once per second at `115200 8E1`.
     - Bootloader replies `0x06` (`ACK`) when ready to accept frames (or `0x07` for `"Update :HD"`).
   - **Data Frames (1,030 bytes each, sequential from `0x08010000`):**
     ```
     Offset   Size   Field
     ------   ----   ---------------------------------------------------------
     0        1 B    0x01 (SOH)
     1        1 B    seq (uint8, 0-indexed, wraps mod 256)
     2..3     2 B    valid_len (uint16 LE: 1..1024; 0x0400 for full blocks,
                     remaining unpadded byte count on the final block)
     4..1027  1024 B firmware data block (padded with 0xFF to 1024 bytes)
     1028..1029 2 B  CRC-16-CCITT / XMODEM (uint16 LE, poly 0x1021, init 0x0000,
                     computed over all 1024 payload bytes including 0xFF padding)
     ```
   - **Per-Frame Reply:**
     - `0x06` (`ACK`): block written to `0x08010000 + block_index * 1024`.
     - `0x15` (`NAK`): CRC error — resend the same frame (up to 10 retries).
     - **Important safety rule (from `kiln-os` hardware testing):** Only resend on an explicit `NAK` (`0x15`). Never resend on a timeout/lost `ACK`, because the stock bootloader advances its write pointer on every accepted frame and a resent frame will be written twice. On timeout, abort before `EOT` and power-cycle to retry cleanly.
   - **End of Transmission:**
     - Host sends `0x04` (`EOT`) → bootloader replies `0x06` (`ACK`).
     - Host sends `'A'` (`0x41`) → bootloader replies `0x06` (`ACK`) and starts the newly flashed application.
   - **Stock Post-Flash Side Effects (`IAPCommand`):**
     - `touch /root/N32`, removes `./Update` in `$PWD`, calls `sync()`, prints `STM32iap finished NA.`.

> [!NOTE]
> **Aligned open-source flasher:** [`br-external/package/ad5m-tools/src/eboard-iap.py`](../../br-external/package/ad5m-tools/src/eboard-iap.py) has been updated to implement this exact `115200 8E1` 1,030-byte XMODEM-1K protocol (verified by unit tests in [`tests/release/test_ad5m_tools.py`](../../tests/release/test_ad5m_tools.py)), including the `0x08010000` base-address safety guard, explicit-`NAK`-only retry, `0x07` (`HD`) skip, and `EOT` + `'A'` boot sequence.

---

## 4. Official Nationstech / NSING N32G455 Datasheets, Manuals & SDKs

### Official Product Resource Portals
- **NSING Technologies (English):** https://www.nsing.com.sg/product/General/cortexm4/N32G455/
- **Nationstech (Chinese):** https://www.nationstech.com/product/general/n32g/n32g45x/n32g455/

### Chip Documentation & Reference Manuals
| Document | Latest Version | Notes & Links |
|---|---|---|
| **N32G455 Series Datasheet** (`EN_DS_N32G455`) | V2.6.0 | Pinouts, memory map, electrical specs, clock tree, Flash/SRAM specs. [Direct PDF Mirror](https://285624.selcdn.ru/syms1/iblock/48e/48e6965fa8f787f7127b9b8bf0a2ed5b/57f1e237509bd5eacc484c99a5833fb7.pdf) · [NSING Portal](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) |
| **N32G455 Series Product Brief** | V1.4.0 | High-level peripheral & package matrix. [Direct PDF (NSING)](https://www.nsing.com.sg/uploads/packs/1662453005463021.pdf) |
| **N32G455 Series User Manual (`UM_N32G45x`)** | V3.5.0 | Full register reference: `FLASH` controller (`0x40022000`, 2-KiB page erase & 32-bit word programming), `BKP` backup registers (`0x40006C00`, `BKP_DAT1`), `PWR` (`0x40007000`), `RCC` (`0x40021000`), `USART1` (`0x40013800`), `AFIO`, boot modes (`BOOT0`/`BOOT1`), RDP L0/L1/L2. Available on [NSING Portal → Chip Documents](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) |
| **N32G455 Series Errata Sheet** (`ES_N32G455`) | V1.5.0 | Silicon errata & workarounds. Available on [NSING Portal → Chip Documents](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) |

### Bootloader, IAP & Hardware Application Notes
| Document | Version | Notes & Links |
|---|---|---|
| **N32G45x / N32G4FR / N32WB452 Series BOOT Interface Instruction User Guide** | V1.2.0 | **Mask ROM bootloader (`System Memory`, `BOOT0=1, BOOT1=0`)** USART & USB-DFU command protocol (`0xAA 0x55` framing, `CMD_SET_BR`, `CMD_GET_INF`, erase/download/CRC32 — used by Mainboard `NationsCommand`). [Direct PDF (EN)](https://www.nationstech.com/uploads/Microcontrollers/N32G4FRxx_V3.2.0/8-User_Guide/EN_UG_N32G45x&N32G4FR&N32WB452_Series_BOOT_interface_instruction_use_guide_V1.2.pdf) · [Direct PDF (CN)](https://www.nationstech.com/uploads/%E9%80%9A%E7%94%A8MCU/N32G4FR/%E8%8A%AF%E7%89%87%E6%96%87%E6%A1%A3/%E4%BD%BF%E7%94%A8%E6%8C%87%E5%8D%97/UG_N32G45x&N32G4FR&N32WB452%E7%B3%BB%E5%88%97BOOT%E6%8E%A5%E5%8F%A3%E6%8C%87%E4%BB%A4%E4%BD%BF%E7%94%A8%E6%8C%87%E5%8D%97.pdf) |
| **N32G455 Series Chip IAP Application Note** | V1.1.0 | Official Nationstech serial IAP upgrade architecture, flash erasing/writing sequence, and jump-to-app reference code (`AN_N32G45x&N32G4FR&N32WB452系列芯片串口IAP升级应用笔记.7z`). [NSING Portal → Application Note](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) · [EEWorld Thread](https://en.eeworld.com.cn/bbs/thread-1202623-1-1.html) |
| **N32G455 Series Jump to BOOT Application Note** | V1.2.0 | Jumping from user flash into System Memory ROM BOOT without toggling `BOOT0` (`HSI+PLL` 72 MHz setup & ROM API). [NSING Portal](https://www.nsing.com.sg/product/General/cortexm4/N32G455/) · [Scribd PDF](https://www.scribd.com/document/748423124/AN-N32G45x-N32G4FR-N32WB452%E7%B3%BB%E5%88%97BOOT%E8%B7%B3%E8%BD%AC%E5%BA%94%E7%94%A8%E7%AC%94%E8%AE%B0V1) · [GitHub Code Mirror (`Nations.N32G45X_bootjump`)](https://github.com/zxf1023818103/Nations.N32G45X_bootjump) |
| **N32G45x / N32G4FR Hardware Design Guide** | V1.1.0 | Power supply decoupling, `BOOT0`/`BOOT1` strapping, HSE crystal (`4–32 MHz`), SWD/JTAG debug pins. [Direct PDF (NSING)](https://www.nsing.com.sg/uploads/EN_UG_N32G45X_N32G4FR_Series_Hardware_Design_Guide.pdf) |
| **N32G45x GCC Development Environment App Note** | V3.0 | GCC linker scripts, startup `.s`, J-Link/SWD flashing setup for N32G45x. [Direct PDF (NSING)](https://www.nsing.com.sg/uploads/EN_AN_N32A455_N32G45x_N32G4FR_N32WB452_N32G43x_N32L43x_N32L40x_GCCDevelopmentEnvironmentApplicationNote_V3.0.pdf) |
| **N32G45x Low Power Application Note** | V1.1.0 | Power domains (`VDD`, `VDDA`, `VBAT`) and backup domain (`BKP_DATx`) retention across software resets vs. power-on. [Direct PDF (NSING)](https://nsing.com.sg/uploads/MCUProducts/N32G451/Chip_Documentation/Application_Note/EN_AN_N32G45x_N32G4FR_N32WB452_Series_Low_Power_Application_Note.pdf) |
| **N32G45x ADC User Guide** | V1.1.0 | ADC clock tree (`ADC_CLK <= 72 MHz`), calibration, and thermistor sampling behavior. [Direct PDF (NSING)](https://www.nsing.com.sg/uploads/Microcontrollers/N32G455xx_V3.5.0/8-User_Guide/EN_UG_N32G4x_N32L4x_Series_ADC_User_Guide_V1.1.0.pdf) |

### SDKs, Open-Source Flashers & Alternative Bootloaders
- **Nationstech N32G45x StdPeriph SDK Mirrors:**
  - [NSING-Community/N32G45x-SDK](https://github.com/NSING-Community/N32G45x-SDK)
  - [NationsTechCoreLib/N32G455xx](https://github.com/NationsTechCoreLib/N32G455xx)
  - [axfnull/N32G45x_CodeLib](https://github.com/axfnull/N32G45x_CodeLib) (V2.1.0)
- **Open-Source Host Flashers (Hardware-Verified):**
  - [djvalic/kiln-os `tools/flash_iap.py`](https://github.com/djvalic/kiln-os/blob/main/tools/flash_iap.py) (GPLv3)
  - [`br-external/package/ad5m-tools/src/eboard-iap.py`](../../br-external/package/ad5m-tools/src/eboard-iap.py) (MIT, aligned to the verified `115200 8E1` XMODEM-1K protocol)
  - [xblax/flashforge_ad5m_klipper_mod `device_tools/mcu/boot_eboard_mcu.c`](https://github.com/xblax/flashforge_ad5m_klipper_mod/blob/master/device_tools/mcu/boot_eboard_mcu.c)
- **Alternative Open-Source N32G45x Bootloader (Katapult):**
  - [loss-and-quick/katapult (`n32g45x` branch)](https://github.com/loss-and-quick/katapult/tree/n32g45x)

---

## 5. Clean-Room Drop-In Bootloader

Wire-compatible clean-room drop-in (`USART1` `PA9`/`PA10` `115200 8E1` `WL=1`, `BKP_DR1 == 0x1234` bypass, 2-KiB page erase / 32-bit word write):
- **Source:** [`lab/mcu-rebrew/src/eboard_iap/eboard_iap.c`](../../lab/mcu-rebrew/src/eboard_iap/eboard_iap.c) + [`eboard_iap.ld`](../../lab/mcu-rebrew/linker/eboard_iap.ld).
- **Build:** `python3 lab/mcu-rebrew/build-stock-mcu.py --target eboard_iap --verify` → `build/mcu-rebrew/out/`:
  - `eboard_iap.bin` (`1,156 B`, `SP = 0x20020000`, `Reset_Handler = 0x08000141`)
  - `eboard_iap_64k.bin` (`65,536 B`, `0xFF`-padded for SWD @ `0x08000000`)
  - `eboard_iap.hex` (`3,312 B` Intel HEX @ `0x08000000`)
- Functional replacement compatible with `IAPCommand`, `boot_eboard_mcu`, `eboard-iap.py`, `flash_iap.py`, and `Eboard-20231012.hex` (**not** byte-identical to factory ARMCC binary).

## 6. SWD Dump Guide

### 6.1 Target Files

| File | Range | Size | Purpose |
|---|---|---:|---|
| **`eboard_iap_64k.bin`** *(required)* | `0x08000000..0x0800FFFF` | `65,536 B` | Factory 64-KiB IAP bootloader |
| **`eboard_full_512k.bin`** *(recommended)* | `0x08000000..0x0807FFFF` | `524,288 B` | Full flash backup (cross-check `0x08010000` vs stock `Eboard-20231012.bin`) |
| **`eboard_optbytes.bin`** *(optional)* | `0x1FFFF800..0x1FFFF80F` | `16 B` | Option bytes (RDP/WRP/user config) |
| **`eboard_sysmem.bin`** *(optional)* | `0x1FFFF000..0x1FFFF7FF` | `2,048 B` | Factory info / system memory header |

### 6.2 Hardware & Wiring (3.3 V ONLY — NEVER 5 V)

Probe: ST-Link V2 (`interface/stlink.cfg`), CMSIS-DAP/Picoprobe (`interface/cmsis-dap.cfg` or `pyocd`), or J-Link (`JLinkExe` / `interface/jlink.cfg`). Power off printer, open extruder shroud, wire directly to N32G455:
- `SWDIO` → `PA13` (LQFP48 pin 34 / LQFP64 pin 46 / LQFP100 pin 72)
- `SWCLK` → `PA14` (LQFP48 pin 37 / LQFP64 pin 49 / LQFP100 pin 76)
- `NRST` → `NRST` (LQFP48/64 pin 7 / LQFP100 pin 14; for `connect_assert_srst`)
- `GND` → GND; `3.3V` → sense only (**do NOT** supply probe 3.3 V if toolhead cable powers the board).

> [!CAUTION]
> **RDP Safety:** If reads fault or return all `0x00`/`0xFF` (RDP Level 1), **NEVER** `unlock`, `mass_erase`, or clear RDP in Option Bytes — clearing RDP automatically mass-erases all 512 KiB and destroys the 64-KiB factory IAP.

### 6.3 Option A — Dump with OpenOCD (ST-Link V2 / CMSIS-DAP)

Install OpenOCD (`sudo apt-get install -y openocd`), connect your probe, and run:

```bash
# For ST-Link V2 (for CMSIS-DAP replace interface/stlink.cfg with interface/cmsis-dap.cfg
# and replace 'transport select hla_swd' with 'transport select swd'):
openocd \
  -f interface/stlink.cfg \
  -c "transport select hla_swd" \
  -c "set WORKAREASIZE 0x4000" \
  -c "source [find target/stm32f1x.cfg]" \
  -c "reset_config srst_only srst_nogate connect_assert_srst" \
  -c "init" \
  -c "halt" \
  -c "dump_image eboard_iap_64k.bin 0x08000000 0x10000" \
  -c "dump_image eboard_full_512k.bin 0x08000000 0x80000" \
  -c "dump_image eboard_optbytes.bin 0x1FFFF800 0x10" \
  -c "resume" \
  -c "exit"
```

*(If `stm32f1x.cfg` complains about the N32G455 DBGMCU `CPUTAPID`, pass `-c "set CPUTAPID 0x2ba01477"` before `source [find target/stm32f1x.cfg]` — `0x2ba01477` is the standard Cortex-M4 SW-DP IDCODE.)*

### 6.4 Option B — Dump with `pyocd` (CMSIS-DAP / ST-Link)

```bash
pip install pyocd
pyocd pack install n32g455

# Confirm the exact chip suffix printed on the N32G455 package (e.g. n32g455ccl7, n32g455rel7, n32g455vel7):
pyocd cmd -t n32g455rel7 -c "halt" \
  -c "savemem 0x08000000 0x10000 eboard_iap_64k.bin" \
  -c "savemem 0x08000000 0x80000 eboard_full_512k.bin" \
  -c "savemem 0x1FFFF800 0x10 eboard_optbytes.bin" \
  -c "go"
```

### 6.5 Option C — Dump with SEGGER J-Link Commander

```bash
JLinkExe -device Cortex-M4 -if SWD -speed 1000 -autoconnect 1 <<'EOF'
h
savebin eboard_iap_64k.bin 0x08000000 0x10000
savebin eboard_full_512k.bin 0x08000000 0x80000
savebin eboard_optbytes.bin 0x1FFFF800 0x10
g
exit
EOF
```

### 6.6 Verify the Dump Before Uploading / Archiving

Run these quick checks locally on the dumped files to guarantee the capture is valid and not RDP-zeroed:

```bash
# 1. Inspect the first 64 bytes (Cortex-M4 vector table):
#    - Word 0 (initial SP): must be in 0x20000000..0x20020000 (e.g. 00 00 02 20 -> 0x20020000)
#    - Word 1 (Reset_Handler): must be odd Thumb addr in 0x08000040..0x0800FFFF
hexdump -C -n 64 eboard_iap_64k.bin

# 2. Check for the resident "Ready" banner string inside the 64-KiB bootloader:
strings -t x eboard_iap_64k.bin | head -n 30

# 3. Cross-check offset 0x10000 in eboard_full_512k.bin against stock Eboard-20231012.bin (33,608 B):
#    Expected stock SHA-256: fd56bf0baa636e254a5db4124b95f5416e9b6dbae54472a4d0a17b0d6979b3a8
dd if=eboard_full_512k.bin bs=1 skip=65536 count=33608 status=none | sha256sum

# 4. Record SHA-256 digests of all captured files:
sha256sum eboard_iap_64k.bin eboard_full_512k.bin eboard_optbytes.bin
```

### 6.7 Feeding the Dump Into `ad5m-decomp`

- **Do NOT commit proprietary dumps to this public repo.** Upload `eboard_iap_64k.bin` + `SHA256SUMS` to your private reference repo (e.g. `maci0/reforge-dsp-inputs`) and copy locally to `build/mcu-rebrew/eboard_iap_64k.bin`.
- Once staged, we can fingerprint its exact compiler/SDK, wrap it into `build/mcu-rebrew/eboard_iap_64k.elf`, and add `eboard_iap` as a third Rebrew target in [`lab/mcu-rebrew/rebrew-project.toml`](../../lab/mcu-rebrew/rebrew-project.toml) to reconstruct it **100% byte-identically**!

