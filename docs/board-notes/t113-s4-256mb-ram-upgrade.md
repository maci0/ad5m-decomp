# T113-S4 256 MB RAM upgrade (AD5M SoC swap)

A community hot-air swap that replaces the stock Allwinner T113-S3 (`sun8iw20`, 128 MB DDR3 SiP, TQFP) with the pin-compatible T113-S4 (`T113M4020DC0`, 256 MB SiP DDR). It removes the out-of-memory pressure of 128 MB (input-shaper FFT, matplotlib plots).

Source kit: `Переделка на T113-S4 08-01-25.zip`, manual v2 by Dark Simpson (`@darksimpson`, 2024), bootloader by @xplayerx_d, reference dump by AceOfBase. Companion to [`stock-kernel-genealogy.md`](../reverse-engineering/stock-kernel-genealogy.md) and [`partition-map.md`](partition-map.md).

## Firmware changes
Only the DRAM init (`boot0`) changes, plus an optional DTB buzzer fix. Kernel, rootfs, MCUs, and other eMMC partitions stay untouched.

## Enabling FEL
The stock AD5M has internal USB0 pads and no exposed UART ([`partition-map.md`](partition-map.md)). To flash `boot0`:
1. Solder a USB header (e.g., neokt593 PBS2-04) to the internal `USB0` pads.
2. Solder a momentary button between `GND` and eMMC `CMD`. Holding it at power-on blocks the BROM eMMC read and enters FEL.
3. Wire a 3.3 V UART adapter (crossed TX/RX, GND) for logs.
4. Build a USB-FEL cable: `white=RX`, `green=TX`, `black=GND`, **`red=5V` disconnected** (reversing 5V/GND destroys the board).
5. Hold the button while plugging in USB-FEL. LEDs on with a silent UART means FEL. Windows requires WinUSB via Zadig.

## Flashing (`xfel_t113_ds.exe`)
This is a Windows binary: an `xfel` fork with direct-eMMC access, shipped with `libusb-1.0.dll`. On Linux, mainline [`xfel`](https://github.com/xboot/xfel) has `sdmmc` commands, though direct-eMMC `write` may need Dark Simpson's fork.

```
xfel_t113_ds version   # expect: AWUSBFEX ID=0x00185900(R528/T113) dflag=0x44 dlength=0x08 scratchpad=0x00045000
xfel_t113_ds extra sdmmc um3 sm0 detect
xfel_t113_ds extra sdmmc um3 sm0 write 0x00002000 ad5m_bt0_t113m4_emmc.bin   # primary boot0
xfel_t113_ds extra sdmmc um3 sm0 write 0x00020000 ad5m_bt0_t113m4_emmc.bin   # backup boot0
```

Writing both `boot0` slots overwrites both fallback copies. Have a rehearsed eMMC restore path first.

Optional buzzer fix: the stock DTB swaps the buzzer and display PWM channels. The S3 resets PWMs on DTB reload; the S4 does not, which silences the buzzer. Flash the corrected TOC1:
```
xfel_t113_ds extra sdmmc um3 sm0 write 0x01004000 ad5m_sunxi-package_dtb_fix.bin
```

## Kit binaries and companion tool

| File | Type | Role |
|---|---|---|
| `ad5m_bt0_t113m4_emmc.bin` | Allwinner `eGON.BT0` SPL (48 KB) | 256 MB DRAM auto-scan init + sunxi NAND/eMMC |
| `ad5m_sunxi-package_dtb_fix.bin` | Allwinner `TOC1` | `u-boot` (`0xec000`) + `optee` (`0x494d8`) + buzzer-fixed `dtb` (`0xe800`) |
| `xfel_t113_ds.exe` + `libusb-1.0.dll` | Windows binary | Direct-eMMC `xfel` flasher (ds-mods available from `@darksimpson` on request) |
| `eboard_run.zip` | Static ARM (`main.c` + Makefile, `arm-...-gnueabihf`) | Boots Eboard Klipper over `/dev/ttyS1` @ 115200: waits for `Ready.\r\n`, sends `'A'`, expects `0x06` ACK |

## Software and swap comparisons
- OOM mitigations that are no longer essential: forge-x `shaper_calibrate.py` (`poll()` drain, 150 MB `RLIMIT_AS`, `oom_score_adj`, `EOFError`; PR #70), `zshaper.sh` matplotlib victim priority, klippy `oom_score_adj=-1000`.
- USB-NVMe swap is not worth it. The board is USB 2.0 only (`sunxi_ehci`/`sunxi_ohci`/MUSB OTG; no XHCI/USB 3.0), which caps any USB-NVMe at ~30–40 MB/s sequential with poor 4 KB random IOPS, worse than the existing ~320 MB zram.
- NBD over 100 Mbit Ethernet has worse latency, and any network blip hangs the kernel uninterruptibly in D-state (freezing prints). It is usable at best as a low-priority overflow behind zram. Measured reference (`dram-clk` = 1584 MHz → DDR3-1584, ~1 GB/s memcpy / ~3 GB/s theoretical 16-bit peak):

| Swap tier | Bandwidth | Per-page latency | Failure mode |
|---|---|---|---|
| zram (present) | ~50–150 MB/s (zstd/A7-bound) | tens of ns (RAM) | none |
| eMMC / USB-2.0 | ~10–30 MB/s random | ms, local | flash wear / adapter |
| NBD / 100 Mbit | ~10–11 MB/s | hundreds of µs–ms (TCP) | **a network blip freezes the kernel in D-state mid-print** |

## Reference eMMC dump
The kit includes `emmc_backup_AceOfBase_dump.bin` (zip password `123`; FW 2.7.2, kernel 5.4.61, layout matching [`partition-map.md`](partition-map.md); teardown in `fw-archive/analysis/stock-emmc-dump-2.7.2-aceofbase.md`).
