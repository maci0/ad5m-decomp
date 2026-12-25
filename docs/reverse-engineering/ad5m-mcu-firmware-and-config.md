# AD5M MCU Firmware (v11 / v13) & Config Baselines

**Date:** 2026-06-02 (rev. 2026-06-04: stock config sourced from 3.1.3 OTA tar root; 5.0.3/5.1.2/5.1.4 OTAs omit it).
**See also:** [`ad5m-pro-klipper-hardware-config.md`](ad5m-pro-klipper-hardware-config.md) (complete 3-source pin map).

**Sources (in order of authority):**
1. **`pro-3.1.3.tgz` tar root** (`./printer.cfg` + `./printer.base.cfg`, alongside `software-3.1.3`/`control-2.2.3`/`kernel-2.1.6`/`library-2.3.0`) — **only** self-contained stock OTA carrying the config (`pro-5.0.3`, `pro-5.1.2`, `ff-pro-5.1.2-factory`, `pro-5.1.4` omit it).
2. `tools/recovery/archive/Adventurer5M-factory.tar.xz` (`opt/config/{printer.cfg,printer.cfg.tmp,printer.base.cfg}`), `tools/recovery/golden.img.gz` (`p6:/opt/config/`), and `reference/ad5m-factory-config/` — all byte-identical to (1).
3. Live forge-x (`192.168.0.158:/opt/config`), `xblax/flashforge_ad5m_klipper_mod`, `ghzserg/zmod`, Klipper `docs/Config_Changes.md` @ `v0.13.0`.

---

## 1. MCU Firmware Versions: v11 vs v13

- Dual **Nationstech N32G455** MCUs @ 230400: `mcu` (`/dev/ttyS5`), `eboard` (`/dev/ttyS1`).
- Native Klipper versions: **FF5M/Pro → v0.11** (`?-20230317_182329-ubuntu20-virtual-machine`), **AD5X → v0.12**; mods offer **v0.13**.
- **`query_adxl345` protocol note (corrected 2026-06-04, `2026-06-04-klipper-v0.11-fork-deltas.md` §3):** `clock=%u` was inserted between v0.10 and **v0.11.0** (`query_adxl345 oid=%c clock=%u rest_ticks=%u`), so a v0.13 host and v0.11 MCU do **not** mismatch on `query_adxl345` (historical mismatch came from a v0.10-era host); all 105 MCU commands match across v0.11→v0.13.
- **Held stock MCU bundle (`control-2.2.3.tar.xz`):** `Mainboard-20230831.bin`, `Eboard-20231012.hex` (packaging dates; embedded build is `20230317`), `NationsCommand`, `IAPCommand`, `mcu.img`.

| | **xblax** (`flashforge_ad5m_klipper_mod`) | **ZMod** (`ghzserg/zmod`) |
|---|---|---|
| MCU / Host | Auto-flashes v0.13 (auto-downgrades on uninstall/dual-boot); host `v0.13.0-285` | Native v11/v12 default; v13 opt-in (`UPDATE_MCU [FORCE=11/12/13]`, `klipper13=1` in `mod_data/variables.cfg`) |
| Config / Risk | Single v13 config; auto MCU downgrade | Single config for both; revert = delete `klipper13=1` + power-cycle; `FIX_UPDATE_MCU`/`FIX_KLIPPER` |

**Coupling rule:** Run `UPDATE_MCU` before flashing stock or removing a v13 mod so MCU and host versions stay aligned.

---

## 2. Stock Config Location

Extract standalone without an eMMC reader: `tar -xf pro-3.1.3.tgz ./printer.cfg ./printer.base.cfg` (byte-identical to `p6:/opt/config/`, `Adventurer5M-factory.tar.xz`, and `reference/ad5m-factory-config/`). `ff-pro-unbrick.tgz:img/factory-config.raw` is a proprietary per-unit calibration blob, not Klipper. The tarball also has `printer.cfg.tmp`; USB-serial `printer111.cfg` exists only in the factory rootfs (`reference/ad5m-factory-config/printer111.cfg`). On-device `printer.cfg` includes `printer.base.cfg`, `./mod/config/stock.cfg`, bed/extruder overrides, `./mod_data/user.cfg`, and `SAVE_CONFIG`.

---

## 3. The loadcell / TVOC implementation — the crux for ReForge

This is where the two mods **diverge**, and where ReForge took the wrong fork:

- **Stock (v11) and ZMod** read the load-cell and air sensors as **standard Klipper
  sensor types** that vanilla Klipper supports out of the box, plus three leveling H-pins:
  ```
  [temperature_sensor weightValue]   # the load cell amplifier
  sensor_type: MAX31856
  sensor_pin: PD5
  spi_software_sclk_pin: PD6
  spi_software_mosi_pin: PD7
  spi_software_miso_pin: PD8
  gcode_id: W
  [temperature_sensor tvocValue]
  sensor_type: MAX31865
  sensor_pin: PD4
  spi_software_sclk_pin: PE3
  spi_software_mosi_pin: PE4
  spi_software_miso_pin: PE5
  gcode_id: V
  [output_pin level_h1] / [level_h2] / [level_h3] / [level_clear]
  [probe]
  pin: !PB4
  z_offset: -0.25
  ```
- **xblax (v13)** instead uses **custom out-of-tree Klipper modules**:
  ```
  [flashforge_loadcell]
  mcu: mcu
  [temperature_sensor Load_Cell]
  sensor_type: flashforge_loadcell
  [flashforge_tvoc]
  mcu: mcu
  [temperature_sensor TVOC_Value]
  sensor_type: flashforge_tvoc
  ```

**ReForge's `printer.base.cfg` inherited the xblax form** (`flashforge_loadcell` /
`flashforge_tvoc`), which vanilla Klipper lacks → the "Unknown temperature sensor" error we
hit, which we worked around by **stripping** the sections. The correct fix is to **base
ReForge's config on the stock / ZMod form** (`MAX31856` + `MAX31865` + `[adxl345]` +
`[probe] pin:!PB4`) — all vanilla-supported — so the loadcell Z-probe, TVOC readout, and
bed-mesh come back **without any custom module**, against the native v11 MCU.

> The Z-probe is a plain `[probe] pin: !PB4` in **all three** (stock, xblax, ZMod). The
> "probe = the loadcell, dead without the module" assumption in the earlier strip was wrong:
> `!PB4` is the loadcell comparator's digital trigger and works as a standard probe pin; it
> only needed `z_offset` (stock: `-0.25`), which the FlashForge fork defaulted.

---

## 4. Authoritative stock AD5M config (3.1.3 OTA, cross-validated)

Verbatim key values (`printer.base.cfg` unless noted; `printer.cfg` = the override layer).
Extracted from `pro-3.1.3.tgz` (root-level `printer.cfg` + `printer.base.cfg`) and
cross-checked against the eMMC dump (`p6:/opt/config/`) and the factory rootfs
(`Adventurer5M-factory.tar.xz:opt/config/`) — all three byte-identical.

| Section | Stock value |
|---|---|
| `[mcu]` / `[mcu eboard]` | serial `/dev/ttyS5` / `/dev/ttyS1`, baud `230400`, `restart_method: command` |
| `[stepper_x]` | step `PC1` dir `PC0` en `!PA1`, microsteps `16`, **rotation_distance 40**, endstop `!eboard:PA15`, pos_endstop `110`, max `125` min `-125`, homing_speed `50`, retract `10`@`25` |
| `[stepper_y]` | step `PA3` dir `PA2` en `!PA6`, rotation `40`, endstop `!eboard:PB11`, pos_endstop `110`, max `125` min `-125`, homing_speed `50`, retract `10`@`25` |
| `[stepper_z]` | step `PC4` dir `PA7` en `!PB1`, rotation `8`, endstop `PB15`, pos_endstop `220`, max `230` min `-10`, homing_speed `20`, retract `5`@`10` |
| `[extruder]` (printer.cfg) | step `eboard:PB14` dir `!eboard:PB15` en `!eboard:PB12`, microsteps `16`, **rotation_distance 4.7**, `Generic 3950` @ `eboard:PA0`, heater `eboard:PA8`, min_extrude_temp `100`, PA `0.035`/`0.040`, max_extrude_only `1500`, max_cross_section `1000`; **PID (SAVE_CONFIG) Kp 38.331 Ki 6.084 Kd 60.372** |
| `[heater_bed]` (printer.cfg) | heater `PB9`, `Generic 3950` @ `PC3`, pullup `4700`, **PID Kp 32.79 Ki 4.970 Kd 54.118**, max_temp `130` |
| `[tmc2209 stepper_x/y]` | uart `PC2`/`PA4`, run_current **0.9**, sense `0.10`, interpolate True |
| `[tmc2209 stepper_z]` | uart `PC5`, run **0.6** hold **0.6**, sense `0.10` |
| `[tmc2209 extruder]` (printer.cfg) | uart `eboard:PB10`, run **0.8** hold **0.8**, sense `0.10` |
| `[adxl345]` | cs `eboard:PA4`, software SPI sclk `eboard:PA5` mosi `eboard:PA7` miso `eboard:PA6`, axes_map `x,y,z`, **rate 800** |
| `[resonance_tester]` | accel_chip `adxl345`, freq `5..100`, probe_points `0,0,100` |
| `[probe]` | pin `!PB4`, **z_offset -0.25**, speed `5`, samples `3`, average, tolerance `0.100`, retries `2` |
| `[bed_mesh]` | speed `300`, horizontal_move_z `5`, move_check `8`, mesh `±105`, 5×5, pps 3×3, bicubic `0.2` |
| `[printer]` | **corexy**, max_velocity `600`, max_accel `20000`, **max_accel_to_decel 5000**, max_z_velocity `25`, max_z_accel `500`, square_corner_velocity `25` |
| loadcell/TVOC | `MAX31856 weightValue` (PD5 + sw-SPI PD6/7/8, gcode_id W); `MAX31865 tvocValue` (PD4 + sw-SPI PE3/4/5, gcode_id V) |
| leveling | `level_h1/h2/h3` = `PG2/PG3/PG4`, `level_clear` = `PD10`, `check_level_pin` = `!PE0` |
| misc | `servo my_servo` `PC9` (**factory `initial_angle: 90`**; forge-x/ZMod use 115), `idle_timeout 600`, `pause_resume recover_velocity 50`, fans: `heat_fan eboard:PB4`, `fanM106 eboard:PB5`, `chamber_fan PC6/PC7 hw_pwm`, `internal_fan PB8`, `external_fan PB6`, **`fan_generic pcb_fan PB7`** (factory; forge-x renames it `controller_fan driver_fan`); M106/M107/M900 macros |

---

## 5. Parameter diff: stock(v11) vs xblax(v13) vs ZMod(v11) vs ReForge

`[mcu]`, `[mcu eboard]`, all four `[tmc2209]`, `[adxl345]`, `[resonance_tester]`, and the
X/Y/Z **pin** assignments are **identical** across stock / xblax / ZMod. Real differences:

| Parameter | Stock (v11) | xblax (v13) | ZMod (v11) | ReForge (current, post-strip) |
|---|---|---|---|---|
| X/Y position_max / min | 125 / −125 | **110.1 / −110** | 125 / −125 | 125 / −125 |
| X/Y homing_speed | 50 | **25** | 50 | 50 |
| Z homing_speed | 20 | 25 | 20 | 20 |
| second_homing_speed | — | **2.5** | — | — |
| extruder rotation_distance | 4.7 | **4.4** | 4.7 | 4.7 (tuning.cfg on device → 4.4) |
| extruder PID (Kp/Ki/Kd) | 38.331/6.084/60.372 | 33.443/4.372/63.961 | 20.109/1.943/52.031 | 38.331/6.084/60.372 |
| heater_bed PID (Kp/Ki/Kd) | 32.79/4.970/54.118 | **74.793/1.619/863.863** | 32.79/4.970/54.118 | 32.79/4.970/54.118 |
| min_extrude_temp | 100 | default 170 | 100 | (inherits) |
| `[printer]` cruise | `max_accel_to_decel 5000` | **`minimum_cruise_ratio 0.5`** | `max_accel_to_decel 5000` | `max_accel_to_decel 5000` |
| probe samples | 3 (avg, tol) | **1** | 3 (avg, tol) | **disabled** |
| bed_mesh horizontal_move_z / move_check | 5 / 8 | **1 / 5** | 5 / 8 | **disabled** |
| input_shaper x/y | (SAVE_CONFIG 52.2/48.2 mzv) | mzv 52.5 / **zv 50** | mzv 47.4 / mzv 46.2 | **disabled** |
| loadcell / TVOC | MAX31856 / MAX31865 | **flashforge_loadcell / flashforge_tvoc** | MAX31856 / MAX31865 | **stripped** (was xblax-form) |
| firmware_retraction | — | present (0.8/35) | — | present |

**Reading:** ReForge's numeric values track **stock/ZMod (v11)**, but its loadcell/TVOC
sections were the **xblax (v13)** custom-module form — the mismatch that forced the strips.
The `[printer]` cruise spelling (`max_accel_to_decel` vs `minimum_cruise_ratio`) is the one
purely version-correlated config knob (see §6, 20240313).

---

## 6. Upstream Klipper v0.11 → v0.13 config-affecting changes

From `Klipper3d/klipper` `docs/Config_Changes.md` @ `v0.13.0` (v0.11.0 = 2022-11-29,
v0.12.0 = 2023-10-13, v0.13.0 = 2025-04-10). AD5M-relevant entries:

- **20230201** `[bed_mesh]` no longer auto-loads the `default` profile at startup — add
  `BED_MESH_PROFILE LOAD=default` to `START_PRINT`.
- **20230525** `SHAPER_CALIBRATE` applies shaper params immediately if `[input_shaper]` is
  already enabled.
- **20240215** `SET_EXTRUDER_STEP_DISTANCE` / `SYNC_STEPPER_TO_EXTRUDER` removed; extruder
  `shared_heater` removed.
- **20240313** ⭐ `[printer] max_accel_to_decel` **deprecated** → use `minimum_cruise_ratio`.
  (This is exactly stock/ZMod-v11 `max_accel_to_decel:5000` vs xblax-v13
  `minimum_cruise_ratio:0.5`. v0.13 still accepts the old key with a deprecation warning.)
- **20240415** `[virtual_sdcard] on_error_gcode` now defaults to `TURN_OFF_HEATERS`.
- **20240912** `[output_pin]` `maximum_mcu_duration`/`static_value` removed; `SET_PIN`/
  `SET_SERVO`/`SET_FAN_SPEED`/`M106`/`M107` are now collated (only the latest rapid update
  may apply).
- **20241112** `CHIPS=` in `TEST_RESONANCES`/`SHAPER_CALIBRATE` needs the full chip name.
- **20241203** ⭐ resonance test now does slow sweeping moves — test point(s) need ±30 mm
  X/Y clearance; restore old behavior with `sweeping_period: 0` + `accel_per_hz: 75` in
  `[resonance_tester]`. (`probe_points: 0,0,100` is centered, so it's fine.)
- **20250131** `SAVE_VARIABLE` requires lowercase `VARIABLE=` value.

(Per-version printer.cfg for the AD5M is otherwise unchanged — ZMod ships one config for
both v11 and v13; only the MCU firmware + host Klipper binary swap.)

---

## 7. Recommendations for ReForge

- **A. v11 path (lowest risk, no MCU flash):** rebase `printer.base.cfg` on stock (`MAX31856`, `MAX31865`, `[adxl345]`, `[probe] pin:!PB4 z_offset:-0.25`, `level_h*`), pin host Klipper to v0.11 (proven on-unit: `shaper_freq_x 52.2 / y 48.2`), use `max_accel_to_decel: 5000`.
- **B. v13 path (upstream parity):** flash both MCUs to v0.13 via IAP, run v0.13 host with `minimum_cruise_ratio: 0.5`, and keep xblax-style auto-downgrade-to-stock on uninstall/dual-boot.
- **v11↔v13 switching:** mirror ZMod — single config + flag (like `klipper13=1`) that swaps MCU firmware, host Klipper, and the cruise parameter atomically.
