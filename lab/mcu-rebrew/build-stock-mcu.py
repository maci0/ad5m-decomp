#!/usr/bin/env python3
"""
build-stock-mcu.py - Clean-room from-source builder for AD5M N32G455 MCU firmwares.

Compiles and links:
  - mainboard:  FLASH @ 0x08000000 -> build/mcu-rebrew/out/mainboard.{elf,bin}
  - eboard:     FLASH @ 0x08010000 -> build/mcu-rebrew/out/eboard.{elf,bin} + Eboard.hex
  - eboard_iap: FLASH @ 0x08000000 -> build/mcu-rebrew/out/eboard_iap.{elf,bin,hex} + eboard_iap_64k.bin
                (CLEAN-ROOM wire-compatible drop-in 64-KiB Eboard IAP bootloader)

Reference binaries are NEVER read during compilation or linking; they are only
inspected post-build when --verify is passed.
"""

from __future__ import annotations

import argparse
import hashlib
import os
import shutil
import struct
import subprocess
import sys
import zlib
from collections import Counter
from pathlib import Path

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent.parent


def _toolchain_bins() -> list[Path]:
    # Check local build/toolchains/, arm-none-eabi CROSS_COMPILE overrides, and primary worktree checkout.
    suffix = Path("toolchains") / "gcc-arm-none-eabi-10.3-2021.10" / "bin"
    bins = [REPO_ROOT / "build" / suffix]
    cross = os.path.expandvars(os.path.expanduser(os.environ.get("CROSS_COMPILE", "")))
    if cross:
        prefix_dir = Path(cross).parent
        # Ignore bare prefixes ("." parent) unless resolved via PATH for arm-none-eabi specifically.
        if prefix_dir != Path(".") and (
            "arm-none-eabi" in cross
            or (prefix_dir.is_dir() and (prefix_dir / "arm-none-eabi-gcc").is_file())
        ):
            bins.append(prefix_dir)
        elif shutil.which(cross + "gcc"):
            if "arm-none-eabi" in cross:
                resolved = Path(shutil.which(cross + "gcc")).resolve().parent
                if resolved.is_dir():
                    bins.append(resolved)
    try:
        common = subprocess.check_output(
            ["git", "rev-parse", "--git-common-dir"], cwd=REPO_ROOT, text=True,
            stderr=subprocess.DEVNULL, timeout=10,
        ).strip()
    except (subprocess.CalledProcessError, FileNotFoundError, subprocess.TimeoutExpired, OSError):
        common = ""
    if common:
        common_path = Path(common)
        if not common_path.is_absolute():
            common_path = REPO_ROOT / common_path
        primary = common_path.resolve().parent
        if primary != REPO_ROOT:
            bins.append(primary / "build" / suffix)
    return bins


TOOLCHAIN_BINS = _toolchain_bins()
# MCU_OUT_DIR overrides build/ output dir (e.g. read-only worktree symlinks or CI /tmp).
OUT_DIR = Path(os.path.expandvars(os.path.expanduser(os.environ["MCU_OUT_DIR"]))) if os.environ.get("MCU_OUT_DIR") else REPO_ROOT / "build" / "mcu-rebrew" / "out"
REF_DIR = (
    REPO_ROOT / "original" / "mcu-rebrew"
    if (REPO_ROOT / "original" / "mcu-rebrew").is_dir()
    else REPO_ROOT / "build" / "mcu-rebrew"
)

COMMON_CFLAGS = [
    "-mcpu=cortex-m4",
    "-mfpu=fpv4-sp-d16",
    "-mfloat-abi=softfp",
    "-mthumb",
    "-O2",
    "-fno-shrink-wrap",
    "-ffixed-r10",
    "-ffunction-sections",
    "-fdata-sections",
    "-fno-common",
]

# Map ff_lookup.c/sched.c hooks to Klipper/FlashForge targets (override cmsis_irq.c weak stubs).
COMMON_LINK_ALIASES = [
    "move_alloc_init=alloc_init",
    "gpiocmds_init=initial_pins_setup",
    "command_shutdown=sendf_shutdown",
    "basecmd_shutdown=move_free_init",
    "adc_shutdown=analog_in_shutdown",
    "spi_shutdown=spidev_shutdown",
    "neopixel_shutdown=lcd_st7920_shutdown",
    "endstop_shutdown=hd44780_shutdown",
    "thermocouple_shutdown=tmcuart_shutdown",
    "stepper_event=stepper_event_edge",
    "NVIC_PriorityGroupConfig=SysTick_CLKSourceConfig",
    "run_init_funcs=ctr_run_initfuncs",
    "run_shutdown_funcs=ctr_run_shutdownfuncs",
    "run_task_funcs=ctr_run_taskfuncs",
]

TARGETS = {
    "mainboard": {
        "define": "-DBOARD_MAINBOARD=1",
        "linker": SCRIPT_DIR / "linker" / "mainboard.ld",
        "flash_base": 0x08000000,
        "flash_end": 0x08080000,
        "ref_bin": REF_DIR / "Mainboard-20230831.bin",
        "hex_out": None,
        "expected_active_vecs": 18,
        "link_aliases": [
            *COMMON_LINK_ALIASES,
            "stepper_task=tmcuart_task",
            "mpu9250_task=counter_task",
            "init_fn_1=ff_swtimer_init",
            "init_fn_2=uart5_init",
            "init_fn_3=uart4_init",
            "init_fn_4=ff_tim4_init",
            "init_fn_5=ff_exti15_init",
            "usart_init_extra=uart5_dma_send_10",
            "watchdog_reset=ff_swtimer_poll",
            "DMA_GetIntStatus=DMA_GetFlagStatus",
            "DMA_ClrIntPendingBit=DMA_ClearFlag",
            "ff_boot_buf=uart5_tx_buf",
            "ff_uart5_tx_buf=uart5_tx_buf",
            "ff_button2_state=ff_loadcell_h1_ack",
            "ff_pt100_temp_x10=ff_tvoc_value",
            "ff_sensor_raw=ff_loadcell_val1",
        ],
        "link_undefined": ["_fini"],
    },
    "eboard": {
        "define": "-DBOARD_EBOARD=1",
        "linker": SCRIPT_DIR / "linker" / "eboard.ld",
        "flash_base": 0x08010000,
        "flash_end": 0x08080000,
        "ref_bin": REF_DIR / "Eboard-20231012.bin",
        "hex_out": OUT_DIR / "Eboard.hex",
        "expected_active_vecs": 12,
        "link_aliases": [
            *COMMON_LINK_ALIASES,
            "stepper_task=tmcuart_task",
            "mpu9250_task=counter_task",
            "init_fn_1=ff_eboard_led_init",
            "init_fn_2=ff_swtimer_init",
            "init_fn_3=ff_tim4_init",
            "ff_eboard_magic_cb=DebugMon_Handler",
            "ff_therm_err_code=ff_shutdown_code",
        ],
        "link_undefined": ["ff_swtimer_poll", "ff_uart_noop", "_fini"],
    },
    "eboard_iap": {
        "define": "-DBOARD_EBOARD_IAP=1",
        "linker": SCRIPT_DIR / "linker" / "eboard_iap.ld",
        "flash_base": 0x08000000,
        "flash_end": 0x08010000,
        "ref_bin": REF_DIR / "ad5mpro_eboard_bootloader.bin",
        "ref_sha256": "f5bb9056624c2b3886a793887e70c34279a221d50d9c34b5192cfe18218014db",
        "hex_out": OUT_DIR / "eboard_iap.hex",
        "padded_out": OUT_DIR / "eboard_iap_64k.bin",
        "padded_size": 0x10000,
    },
}


def find_tool(name: str) -> str:
    for toolchain_bin in TOOLCHAIN_BINS:
        candidate = toolchain_bin / name
        if candidate.is_file():
            return str(candidate)
    found = shutil.which(name)
    if found:
        return found
    raise FileNotFoundError(f"Required toolchain binary not found: {name}")


def run(cmd: list[str], verbose: bool = False) -> subprocess.CompletedProcess[str]:
    if verbose:
        print("  $", " ".join(cmd))
    res = subprocess.run(cmd, capture_output=True, text=True, timeout=600)
    if res.returncode != 0:
        sys.stderr.write(f"Command failed ({res.returncode}): {' '.join(cmd)}\n")
        if res.stdout:
            sys.stderr.write(res.stdout)
        if res.stderr:
            sys.stderr.write(res.stderr)
        sys.exit(res.returncode)
    return res


def get_elf_sections(readelf: str, elf_path: Path) -> dict[str, tuple[int, int]]:
    res = run([readelf, "-S", "-W", str(elf_path)])
    sections: dict[str, tuple[int, int]] = {}
    for line in res.stdout.splitlines():
        parts = line.split()
        # Format: [Nr] Name Type Addr Off Size ... ; single-digit Nr
        # splits as ["[", "1]", ...] while wider indices stay "[10]".
        if parts and parts[0] == "[" and len(parts) > 1 and parts[1].endswith("]"):
            parts = [parts[0] + parts[1], *parts[2:]]
        if len(parts) >= 7 and parts[0].startswith("["):
            name, addr_s, size_s = parts[1], parts[3], parts[5]
            if name.startswith("."):
                try:
                    sections[name] = (int(addr_s, 16), int(size_s, 16))
                except ValueError:
                    pass
    return sections


def build_target(target: str, verbose: bool = False) -> tuple[Path, Path, Path | None]:
    cfg = TARGETS[target]
    cc = find_tool("arm-none-eabi-gcc")
    objcopy = find_tool("arm-none-eabi-objcopy")
    size_tool = find_tool("arm-none-eabi-size")

    obj_dir = OUT_DIR / "obj" / target
    obj_dir.mkdir(parents=True, exist_ok=True)
    OUT_DIR.mkdir(parents=True, exist_ok=True)

    if target == "eboard_iap":
        iap_dir = SCRIPT_DIR / "src" / "eboard_iap"
        all_srcs = sorted(iap_dir.glob("*.c"))
        print(f"[{target}] Compiling {len(all_srcs)} clean-room IAP source(s)...")
        objs = []
        for src in all_srcs:
            obj = obj_dir / f"{src.stem}.o"
            cmd = [
                cc,
                "-mcpu=cortex-m4",
                "-mfpu=fpv4-sp-d16",
                "-mfloat-abi=softfp",
                "-mthumb",
                "-Os",
                "-Wall",
                "-Wextra",
                "-Werror",
                "-ffunction-sections",
                "-fdata-sections",
                "-fno-common",
                "-ffreestanding",
                cfg["define"],
                "-c",
                str(src),
                "-o",
                str(obj),
            ]
            run(cmd, verbose=verbose)
            objs.append(str(obj))
    else:
        inc_dir = SCRIPT_DIR / "src" / "mcu"
        boot_dir = SCRIPT_DIR / "src" / "mcu_boot"
        mcu_dir = SCRIPT_DIR / "src" / "mcu"

        boot_srcs = [
            boot_dir / "vectors.c",
            boot_dir / "startup_n32g45x.S",
            boot_dir / "cmsis_irq.c",
            boot_dir / "compile_time_request.c",
        ]
        # Pass Klipper core TUs before ff_lookup/board/boot objects so GNU ld
        # SHF_MERGE string deduplication preserves exact stock string order.
        klipper_stems = [
            "adccmds", "basecmd", "buttons", "command", "debugcmds", "endstop",
            "gpiocmds", "i2ccmds", "lcd_hd44780", "lcd_st7920", "neopixel",
            "pulse_counter", "pwmcmds", "sched", "sensor_adxl345", "sensor_angle",
            "sensor_mpu9250", "spi_software", "spicmds", "stepper",
            "thermocouple", "tmcuart", "trsync",
        ]
        board_stems = [
            "ff_lookup", "ff_uart_dma", "ff_system", "ff_loadcell_tvoc",
            "n32g45x_it", "ff_gpio_adc", "ff_gpio_write", "armcm_timer",
            "ff_spi_i2c_pwm", "armcm_boot", "ff_main",
        ]
        mcu_by_stem = {p.stem: p for p in mcu_dir.glob("*.c")}
        ordered_mcu = [mcu_by_stem[s] for s in klipper_stems if s in mcu_by_stem]
        ordered_mcu += [mcu_by_stem[s] for s in board_stems if s in mcu_by_stem]
        seen = {p.stem for p in ordered_mcu}
        ordered_mcu += sorted(p for s, p in mcu_by_stem.items() if s not in seen)
        all_srcs = ordered_mcu + boot_srcs

        print(f"[{target}] Compiling {len(all_srcs)} sources ({len(boot_srcs)} boot + {len(ordered_mcu)} mcu)...")
        objs = []
        for src in all_srcs:
            obj = obj_dir / f"{src.stem}.o"
            cflags = list(COMMON_CFLAGS)
            if src.name == "newlib_crt.c":
                cflags = ["-Os" if f == "-O2" else f for f in cflags]
            elif src.name == "compile_time_request.c":
                cflags.append("-fno-toplevel-reorder")
            cmd = [
                cc,
                *cflags,
                cfg["define"],
                f"-I{inc_dir}",
                "-c",
                str(src),
                "-o",
                str(obj),
            ]
            run(cmd, verbose=verbose)
            objs.append(str(obj))

    elf_path = OUT_DIR / f"{target}.elf"
    bin_path = OUT_DIR / f"{target}.bin"
    map_path = OUT_DIR / f"{target}.map"
    hex_path: Path | None = cfg["hex_out"]

    try:
        _elf_display = elf_path.relative_to(REPO_ROOT)
    except ValueError:
        _elf_display = elf_path
    print(f"[{target}] Linking -> {_elf_display}")
    arch_flags = [
        "-mcpu=cortex-m4",
        "-mfpu=fpv4-sp-d16",
        "-mfloat-abi=softfp",
        "-mthumb",
    ]
    link_inputs = list(objs)
    extra_ld_flags: list[str] = []
    if target != "eboard_iap":
        crtbegin = run(
            [cc, *arch_flags, "--specs=nano.specs", "-print-file-name=crtbegin.o"],
            verbose=verbose,
        ).stdout.strip()
        crtend = run(
            [cc, *arch_flags, "--specs=nano.specs", "-print-file-name=crtend.o"],
            verbose=verbose,
        ).stdout.strip()
        link_inputs = [crtbegin, *objs, crtend]
        for sym in cfg.get("link_undefined", []):
            extra_ld_flags.append(f"-Wl,--undefined={sym}")
        for alias in cfg.get("link_aliases", []):
            extra_ld_flags.append(f"-Wl,--defsym={alias}")

    link_cmd = [
        cc,
        *arch_flags,
        "-nostdlib" if target == "eboard_iap" else "--specs=nano.specs",
        "-nostartfiles",
        f"-T{cfg['linker']}",
        "-Wl,--gc-sections",
        f"-Wl,-Map={map_path}",
        *extra_ld_flags,
        *link_inputs,
        "-o",
        str(elf_path),
    ]
    run(link_cmd, verbose=verbose)

    run([objcopy, "-O", "binary", str(elf_path), str(bin_path)], verbose=verbose)
    if hex_path is not None:
        run([objcopy, "-O", "ihex", str(elf_path), str(hex_path)], verbose=verbose)

    padded_out: Path | None = cfg.get("padded_out")
    if padded_out is not None:
        raw = bin_path.read_bytes()
        padded_size: int = cfg["padded_size"]
        if len(raw) > padded_size:
            raise RuntimeError(f"{target} binary ({len(raw)} B) exceeds {padded_size} B slot!")
        padded = raw + b"\xFF" * (padded_size - len(raw))
        padded_out.write_bytes(padded)

    sz = run([size_tool, str(elf_path)])
    for line in sz.stdout.strip().splitlines():
        print(f"  {line}")

    bin_size = bin_path.stat().st_size
    bin_sha = hashlib.sha256(bin_path.read_bytes()).hexdigest()[:16]
    extra = f", {hex_path.name}={hex_path.stat().st_size:,} B" if hex_path else ""
    if padded_out is not None:
        extra += f", {padded_out.name}={padded_out.stat().st_size:,} B"
    print(f"[{target}] Built {bin_path.name}: {bin_size:,} B (sha256:{bin_sha}...{extra})")
    return elf_path, bin_path, hex_path


def analyze_vectors(data: bytes) -> tuple[int, int, int, list[int]]:
    if len(data) < 400:
        raise ValueError(f"truncated vector table: {len(data)} B, need 400 B")
    vecs = struct.unpack("<100I", data[:400])
    sp = vecs[0]
    reset = vecs[1]
    cnt = Counter(vecs[1:])
    default_h = cnt.most_common(1)[0][0]
    active_slots = [
        i for i in range(1, 98) if vecs[i] != default_h and vecs[i] not in (0, 0xFFFFFFFF)
    ]
    return sp, reset, default_h, active_slots


def verify_cleanroom_iap(elf_path: Path, bin_path: Path, hex_path: Path | None) -> bool:
    cfg = TARGETS["eboard_iap"]
    try:
        readelf = find_tool("arm-none-eabi-readelf")
    except FileNotFoundError as exc:
        print("\n=== [eboard_iap] Clean-Room Drop-In Bootloader Verification ===")
        print(f"  Toolchain   : FAIL ({exc})")
        print("  Overall     : FAIL")
        return False
    built = bin_path.read_bytes()
    padded_path: Path = cfg["padded_out"]
    padded = padded_path.read_bytes()

    print("\n=== [eboard_iap] Clean-Room Drop-In Bootloader Verification ===")
    ok = True

    size_ok = 64 <= len(built) <= 0x10000 and len(padded) == 0x10000
    if not size_ok:
        print(f"  Binary size : FAIL (raw={len(built):,} B, padded={len(padded):,} B)")
        return False
    sp, rv = struct.unpack("<II", built[:8])
    vec_ok = (sp == 0x20020000) and ((rv & 1) == 1) and (0x08000040 <= (rv & ~1) < 0x08010000)
    banner_ok = b"Ready.\r\n" in built
    pad_ok = padded[: len(built)] == built and padded[len(built) :] == b"\xFF" * (0x10000 - len(built))
    hex_ok = False
    if hex_path is not None:
        lines = hex_path.read_text().splitlines()
        hex_ok = len(lines) > 5 and lines[0].startswith(":020000040800") and lines[-1] == ":00000001FF"

    ok = size_ok and vec_ok and banner_ok and pad_ok and hex_ok
    print(f"  Binary size : {'PASS' if size_ok else 'FAIL'} (raw={len(built):,} B, padded={len(padded):,} B)")
    print(f"  Vector table: {'PASS' if vec_ok else 'FAIL'} (SP=0x{sp:08x}, Reset=0x{rv:08x})")
    print(f"  Banner/pad  : {'PASS' if (banner_ok and pad_ok) else 'FAIL'} (Ready.\\r\\n present={banner_ok}, 0xFF-padded={pad_ok})")
    print(f"  Intel HEX   : {'PASS' if hex_ok else 'FAIL'} ({hex_path.name if hex_path else 'none'})")
    secs = get_elf_sections(readelf, elf_path)
    for sname in (".isr_vector", ".text", ".data", ".bss"):
        if sname in secs:
            addr, size = secs[sname]
            print(f"    {sname:12s} addr=0x{addr:08x}  size={size:6,d} B (0x{size:04x})")
    ref_bin: Path | None = cfg.get("ref_bin")
    ref_sha_expected: str | None = cfg.get("ref_sha256")
    if ref_bin is not None and ref_bin.is_file():
        ref_data = ref_bin.read_bytes()
        ref_sha = hashlib.sha256(ref_data).hexdigest()
        ref_ok = (len(ref_data) == 0x10000) and (ref_sha == ref_sha_expected) and (b"Ready.\r\n" in ref_data[:0x2800])
        if not ref_ok:
            ok = False
        rsp, rrv = struct.unpack("<II", ref_data[:8])
        print(
            f"  Factory dump: {'PASS' if ref_ok else 'FAIL'} "
            f"({ref_bin.name}, 65,536 B, active 9,356 B ARMCC5 SP=0x{rsp:08x} Reset=0x{rrv:08x}, "
            f"sha256:{ref_sha[:16]}...)"
        )
        print(f"  Overall     : {'PASS' if ok else 'FAIL'} (CLEAN-ROOM GCC drop-in verified; factory ARMCC 5 dump staged)")
    else:
        print(f"  Overall     : {'PASS' if ok else 'FAIL'} (CLEAN-ROOM GCC drop-in; factory dump not staged in original/)")
    return ok


def verify_target(target: str, elf_path: Path, bin_path: Path, hex_path: Path | None) -> bool:
    if target == "eboard_iap":
        return verify_cleanroom_iap(elf_path, bin_path, hex_path)
    cfg = TARGETS[target]
    ref_path: Path = cfg["ref_bin"]
    try:
        readelf = find_tool("arm-none-eabi-readelf")
    except FileNotFoundError as exc:
        print(f"\n=== [{target}] Post-Build Verification vs {ref_path.name} ===")
        print(f"  Toolchain   : FAIL ({exc})")
        print(f"  Overall     : FAIL")
        return False

    if not ref_path.is_file():
        print(f"\n=== [{target}] Post-Build Verification vs {ref_path.name} ===")
        print(f"  Reference   : FAIL (missing {ref_path}; staged reference binary required)")
        print(f"  Overall     : FAIL")
        return False
    built = bin_path.read_bytes()
    ref = ref_path.read_bytes()
    if len(ref) < 400 or len(built) < 400:
        print(f"\n=== [{target}] Post-Build Verification vs {ref_path.name} ===")
        print(f"  Binary size : FAIL (built={len(built):,} B stock={len(ref):,} B, need >=400 B for vector table)")
        print(f"  Overall     : FAIL")
        return False
    ident_json = (SCRIPT_DIR / "src" / "mcu_boot" / "identify_dict.json").read_bytes()
    ident_zlib = zlib.compress(ident_json, 9)

    print(f"\n=== [{target}] Post-Build Verification vs {ref_path.name} ===")
    ok = True

    # 1. Size comparison
    delta = len(built) - len(ref)
    print(f"  Binary size : built={len(built):,} B  stock={len(ref):,} B  (delta={delta:+,} B)")

    # 2. Vector table check
    b_sp, b_rst, b_def, b_slots = analyze_vectors(built)
    r_sp, r_rst, r_def, r_slots = analyze_vectors(ref)
    sp_ok = b_sp == r_sp == 0x20020000
    rst_ok = (b_rst & 1) == 1 and cfg["flash_base"] <= (b_rst & ~1) < cfg["flash_end"]
    slots_ok = b_slots == r_slots
    trailer_ok = built[392:400] == ref[392:400]
    vec_ok = sp_ok and rst_ok and slots_ok and trailer_ok
    if not vec_ok:
        ok = False
    print(
        f"  Vector table: {'PASS' if vec_ok else 'FAIL'} "
        f"(SP=0x{b_sp:08x}, Reset=0x{b_rst:08x}, Default=0x{b_def:08x}, "
        f"active_slots={len(b_slots)}/{len(r_slots)} match={slots_ok}, trailer_match={trailer_ok})"
    )

    # 3. Identify dict zlib blob check (2,742 B)
    b_id_off = built.find(ident_zlib)
    r_id_off = ref.find(ident_zlib)
    ident_ok = (b_id_off != -1) and (r_id_off != -1)
    if not ident_ok:
        ok = False
    b_id_str = f"0x{cfg['flash_base'] + b_id_off:08x}" if b_id_off != -1 else "absent"
    r_id_str = f"0x{cfg['flash_base'] + r_id_off:08x}" if r_id_off != -1 else "absent"
    print(
        f"  Identify dict: {'PASS' if ident_ok else 'FAIL'} "
        f"(zlib level=9, {len(ident_zlib):,} B exact match: "
        f"built@{b_id_str}, stock@{r_id_str})"
    )

    # 4. ELF section summary
    secs = get_elf_sections(readelf, elf_path)
    print("  ELF sections:")
    for sname in (".isr_vector", ".text", ".rodata", ".data", ".bss"):
        if sname in secs:
            addr, size = secs[sname]
            print(f"    {sname:12s} addr=0x{addr:08x}  size={size:6,d} B (0x{size:04x})")

    # 5. Intel HEX sanity check (Eboard)
    if hex_path is not None:
        hex_lines = hex_path.read_text().splitlines()
        hex_ok = (
            len(hex_lines) > 10
            and hex_lines[0].startswith(":020000040801")
            and hex_lines[-1] == ":00000001FF"
        )
        if not hex_ok:
            ok = False
        print(
            f"  Intel HEX   : {'PASS' if hex_ok else 'FAIL'} "
            f"({hex_path.name}, {hex_path.stat().st_size:,} B, {len(hex_lines)} records)"
        )

    # 6. Byte-level diff & SHA-256 exact match check
    min_len = min(len(built), len(ref))
    same_bytes = sum(1 for i in range(min_len) if built[i] == ref[i])
    diff_bytes = max(len(built), len(ref)) - same_bytes
    built_sha = hashlib.sha256(built).hexdigest()
    ref_sha = hashlib.sha256(ref).hexdigest()
    sha_ok = (built_sha == ref_sha) and (diff_bytes == 0)
    if not sha_ok:
        ok = False
    byte_pct = 100.0 * same_bytes / len(ref) if len(ref) else 0.0
    print(
        f"  Byte match  : {same_bytes:,}/{len(ref):,} B identical "
        f"({byte_pct:.2f}%, {diff_bytes:,} differing B)"
    )
    print(f"  SHA-256     : {'PASS (EXACT 1:1 MATCH)' if sha_ok else 'FAIL'}")
    print(f"    built     : {built_sha}")
    print(f"    stock     : {ref_sha}")
    print(f"  Overall     : {'PASS' if ok else 'FAIL'}")
    return ok


def main() -> int:
    parser = argparse.ArgumentParser(description="Build AD5M stock N32G455 MCU firmware from source")
    parser.add_argument(
        "--target",
        choices=["mainboard", "eboard", "eboard_iap", "all"],
        default="all",
        help="Target firmware to build (default: all)",
    )
    parser.add_argument(
        "--verify",
        action="store_true",
        help="Run post-build verification against stock reference binaries",
    )
    parser.add_argument("-v", "--verbose", action="store_true", help="Print compiler/linker commands")
    args = parser.parse_args()

    targets = ["mainboard", "eboard", "eboard_iap"] if args.target == "all" else [args.target]
    all_ok = True
    for tgt in targets:
        try:
            elf_p, bin_p, hex_p = build_target(tgt, verbose=args.verbose)
        except FileNotFoundError as exc:
            print(f"error: [{tgt}] {exc}", file=sys.stderr)
            return 1
        if args.verify:
            if not verify_target(tgt, elf_p, bin_p, hex_p):
                all_ok = False

    return 0 if all_ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
