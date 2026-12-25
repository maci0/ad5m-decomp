# Forge-X hardware tuning: CPU/eMMC overclocking and extra RAM

Hardware-tuning mods in Forge-X ([`DrA1ex/ff5m`](https://github.com/DrA1ex/ff5m), `t113-profilectl` / `fgx-fdt`) and [`mlengle/ad5m-extra-ram`](https://github.com/mlengle/ad5m-extra-ram). The 256 MB SoC swap is in [`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md).

## 1. CPU overclocking (`1008` to `1392 MHz`)
Stock `sunxi.dtb` (`27501dc48c5ad4c71e3a12742e3ef2a162d6a2d8285bbbac82488c7fade79e21`) never registers `vdd-cpu`. That leaves no `cpufreq` policy and pins the dual Cortex-A7 at U-Boot's 1008 MHz (see `cpux` in `/sys/kernel/debug/clk/clk_summary`). `t113-profilectl` and `fgx-fdt` patch `sunxi.dtb` to use `sunxi-pwm-regulator`, which enables `cpufreq` with a 1008 MHz thermal floor:

| Profile | Aliases | Clock | Notes |
|---|---|---:|---|
| `stock` | none | 1008 MHz | U-Boot clock; no `cpufreq` |
| `1.1` / `1.15` / `1.2` | `1.10`/`1104`, `1152`, `1.20`/`1200` | 1104 / 1152 / 1200 MHz | Managed OPPs (`1200` = T113-S3 nominal max) |
| `1.25` / `1.3` / `1.35` | `1248`, `1.30`/`1296`, `1344` | 1248 / 1296 / 1344 MHz | Overclock |
| `1.4` | `1.40`, `1392` | 1392 MHz | **Experimental** (`experimental-known-unstable-on-one-sample`) |

## 2. eMMC overclocking (`25` to `150 MHz`, `6×`)
Stock caps `sdc2` at 25 MHz (`1×`). Forge-X detects `hs2001v8` (1.8 V) or `legacy3v3` (3.3 V) eMMC and patches the DTB `max-frequency`, `mmc-hs200-1_8v`, and `mmc-ddr-1_8v`:

`hs2001v8` (1.8 V HS200):
| Profile | Mode | Clock | Gain | Removed DTB caps | Timing |
|---|---|---:|---:|---|---|
| `stock` (`25`) | HS200 | 25 MHz | 1× | *(none)* | `9` (1.8 V) |
| `hs52` | HS52 | 50 MHz | 2× | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `1` (1.8/3.3 V) |
| `50` | HS200 | 50 MHz | 2× | *(none)* | `9` (1.8 V) |
| `ddr52` | DDR52 | 50 MHz DDR | 4× | `mmc-hs200-1_8v` | `8` (1.8/3.3 V) |
| `100` / `150` | HS200 | 100 / 150 MHz | 4× / 6× | *(none)* | `9` (1.8 V) |

`legacy3v3` (3.3 V):
| Profile | Mode | Clock | Gain | Removed DTB caps | Timing |
|---|---|---:|---:|---|---|
| `stock` (`25`) | Legacy | 25 MHz | 1× | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `0` (3.3 V) |
| `50` | HS52 | 50 MHz | 2× | `mmc-hs200-1_8v`, `mmc-ddr-1_8v` | `1` (3.3 V) |
| `ddr52` | DDR52 | 50 MHz DDR | 4× | `mmc-hs200-1_8v` | `8` (3.3/1.8 V) |

## 3. Software extra RAM (`+7,232 kB` / `~7.06 MiB`)
From [`mlengle/ad5m-extra-ram`](https://github.com/mlengle/ad5m-extra-ram) (Forge-X `t113-profilectl` EXTRA RAM, zmod 1.7+). It reclaims unused `/memreserve/` regions from stock `sunxi.dtb`:

| Region | Stock | Needed? | Action |
|---|---:|---|---|
| HiFi4 DSP0 (`boot_dsp0`) | 1,088 kB (1 MiB + 64 KiB) | No (Linux handles audio) | Skip `boot_dsp0`, drop `/memreserve/` |
| OP-TEE `TEE_RAM` | 1,024 kB (1 MiB) | **Yes** (PSCI CPU on/off and reboot; removing it freezes the board) | **Kept** (boot-verified) |
| OP-TEE SHM / TA RAM | 2,048 + 4,096 kB | No (no client driver / TAs) | Reclaimed |

Measured `MemTotal`: `110,404 → 117,636 kB` on the 128 MB T113-S3 (`+7,232 kB`, +24–35% `MemAvailable` during a print) and `240,352 → 247,584 kB` on the 256 MB T113-S4 (`+7,232 kB`).

> **Safety:** Disable Extra RAM and restore stock tuning before flashing stock firmware.

## 4. 256 MB hardware swap and trial-boot rollback
- T113-S3 to T113-S4 (`T113M4020DC0`): pin-compatible 256 MB TQFP swap, with a 256 MB `boot0` and a buzzer PWM DTB fix ([`t113-s4-256mb-ram-upgrade.md`](t113-s4-256mb-ram-upgrade.md)).
- `t113-profilectl` rollback (`openwiki/workflows/recovery-tuning-contract.md`):
  1. Before the first change, it snapshots `fw_printenv` and the raw boot/env partitions to `/data/.forge-x-overclocking/profile/original/` (`SHA256SUMS`).
  2. It arms a one-shot U-Boot trial that restores the prior bootcmd before booting the candidate, so a power cycle reverts automatically after a crash or hang.
  3. `verify` checks `cpufreq`, eMMC `ios` timing/voltage/clock, `MemTotal`/reservations, and `dmesg` MMC/I/O errors before confirmation.
