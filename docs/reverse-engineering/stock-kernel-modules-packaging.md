# Stock Kernel-Module Packaging on the AD5M Pro

> **Current status:** Flat `/lib/modules/8821cu.ko` now reproduces byte-for-byte from pinned public source ([build audit](../board-notes/stock-bringup-rebuild.md)), superseding the earlier "not feasible without NDA SDK" note in §12. Two-path packaging and ELF facts below remain historical evidence; absence of vendor strings does not alone prove unmodified source history.

**Date:** 2026-06-04 · **See also:** [`../board-notes/README.md`](../board-notes/README.md) · [`boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4 · [`2026-06-04-bsp-kernel-rebuild-findings.md`](https://github.com/maci0/reforge/blob/main/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md).

## Summary

- **Channel separation:** Standard kbuild `/lib/modules/5.4.61/` holds factory `make modules_install` + `depmod` inventory for hotplug (`request_module()`) drivers (cameras, touchscreen, crypto, alt Wi-Fi); flat `/lib/modules/8821cu.ko` is the fixed OTA-owned slot that `/opt/auto_run.sh` explicitly `insmod`s (no `uname -r`, no on-device `depmod`).
- **Bit-equivalent code/metadata:** Both `8821cu.ko` copies share identical `.text`/`.data`/`.rodata`/`.modinfo`/`__param`/`.symtab` (`v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151`, `intree:Y`, `vermagic`). The flat copy is 36,200 B larger solely because its install bypassed `strip --strip-debug`.
- **Inert DWARF:** Retained `.debug_*` covers only `8821cu.mod.c` (empty `debug_aranges`; `addr2line` returns `?` for all driver functions because Realtek's Makefile stripped `-g` on driver `.c` files). Zero runtime memory cost and zero gdb/kgdb/addr2line tools on rootfs.
- **Vanilla Realtek:** Zero FF strings/symbols; only Allwinner-Auto-SDK Kconfig/Makefile wiring and `MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver)` (for `CONFIG_LOAD_PHY_PARA_FROM_FILE=y` → `vfs_getattr`), matching `morrownr/8821cu-20210916` lineage.
- **Never hotfixed:** `kernel-2.1.6.tar` payloads across `pro-3.1.3`, `5.0.3`, `5.1.2`, and `5.1.4` have identical MD5s (tar owner shifted `larry/larry` → `wsl/wsl`).

## 1. Two-Path Rootfs Layout (`Adventurer5M-factory.tar.xz`)

```
lib/modules/                                         ← flat path
├── 8821cu.ko                                       (2,441,368 B, with .debug_*)
└── 5.4.61/                                          ← standard kbuild layout
    ├── 8821cu.ko                                   (2,405,168 B, stripped)
    ├── modules.dep / modules.dep.bin               (depmod output)
    ├── modules.alias / modules.alias.bin           (MODALIAS → name index)
    ├── modules.symbols / modules.symbols.bin
    ├── modules.devname
    ├── modules.order
    ├── modules.builtin / modules.builtin.bin
    ├── modules.softdep
    ├── Module.symvers                              (CRCs for symbol versioning)
    │
    ├── xr829.ko                                    (602 KB, with .debug_*)
    ├── xr829_wep.ko                                (780 KB, stripped)
    ├── xr819s.ko                                   (546 KB, stripped)
    ├── xradio_btlpm.ko                             ( 22 KB, stripped)
    │
    ├── gc030a_mipi.ko / gc0310_mipi.ko / gc2385_mipi.ko / gc5025_mipi.ko
    ├── imx278_mipi.ko / imx278_2lane_mipi.ko / imx386_mipi.ko / imx386_2lane_mipi.ko
    ├── ov2680_mipi.ko / ov5640.ko / ov8858_r2a_4lane.ko
    ├── c2590_mipi.ko / sp5409_mipi.ko / nvp6158.ko    (all stripped)
    │
    ├── gt9xxnew_ts.ko                              (Goodix touchscreen, stripped)
    ├── md5.ko / sha1_generic.ko                    (crypto, stripped)
    ├── sunxi-ce.ko                                 (Allwinner Crypto Engine, stripped)
    └── vf-test.ko                                  (Allwinner test, stripped)
```

The standard `5.4.61/` layout is a complete kbuild `make modules_install`
output. The flat `/lib/modules/8821cu.ko` sits on top.

## 2. The two `8821cu.ko` copies — byte-level diff

| Property | `/lib/modules/8821cu.ko` (flat) | `/lib/modules/5.4.61/8821cu.ko` (standard) |
|---|---|---|
| Size | 2,441,368 B | 2,405,168 B (−36,200 B) |
| MD5 | `609e66d877c7bdb89e9bc826fea42c59` | `9eef6f1a1af4a9f6bea5488320350749` |
| Build-ID | `1b43ea87f9b4edd2fd9b48de9c8050a0013855ba` | `f7c284a28abb198174b3a16157d2c3ce0f10869c` |
| ELF sections | 48 | 41 (= 48 − 7 debug sections) |
| `.text` size | `0x11ec74` (1,174,132 B) | `0x11ec74` — **identical** |
| `.data` size | `0x375f0` | `0x375f0` — **identical** |
| `.rodata` size | `0x191ac` | `0x191ac` — **identical** |
| `.modinfo` size | `0x23fa` | `0x23fa` — **identical** |
| `__param` size | `0x974` | `0x974` — **identical** |
| `.debug_info` | present | **absent** |
| `.debug_abbrev` | present | **absent** |
| `.debug_aranges` | present | **absent** |
| `.debug_line` | present | **absent** |
| `.debug_str` | present | **absent** |
| `.rel.debug_*` (relocations) | present | **absent** |

All shared modinfo fields match exactly: `version`, `srcversion`, `vermagic`,
`license`, `author`, `intree:Y`, `staging:Y`, `import_ns` (×2). They are
**bit-equivalent in code, data, and metadata**; the only delta is debug-info
presence and the build-ID that comes with it.

## 3. The OTA refresh path — only the flat copy is touched

From the stock 3.1.3 OTA tarball (`fw-analysis/pro-3.1.3.tgz`, the
kernel-update component `k-3.1.3/`), the install script `run.sh` shows:

```sh
# upgrade 8821cu (flat-path install — no uname -r in the target)
if [ -f $WORK_DIR/$WIFI_DRIVER ]; then
    echo "update 8821cu.ko"
    cp_file $WORK_DIR/$WIFI_DRIVER /lib/modules/8821cu.ko
    sync
    sleep 1
fi
```

And the OTA-shipped `k-3.1.3/8821cu.ko` MD5 = `609e66d877…` — **byte-identical
to the flat copy on disk**. So OTAs roll forward the flat copy and never
touch `/lib/modules/5.4.61/`. The standard-path copy never changes from its
factory state.

## 4. The runtime loader — `auto_run.sh` against the flat path

Per [`../boot.md`](https://github.com/maci0/reforge/blob/main/docs/boot.md) §4, the stock `/opt/auto_run.sh` runs at
`rcS:50` and includes:

```sh
insmod /lib/modules/8821cu.ko
sleep 2
```

i.e. it `insmod`s the **flat copy** explicitly, by absolute path. It does
**not** use `modprobe` (which would consult `modules.dep` / `modules.alias`
and load from `/lib/modules/5.4.61/...`).

## 5. The DWARF — what's actually in the debug info (spoiler: nothing useful)

DWARF analysis of the flat `8821cu.ko`:

| Field | Value |
|---|---|
| Compilation units | **1** (exactly one `DW_TAG_compile_unit` in the whole `.debug_info` section) |
| Source file | `drivers/staging/rtl8821cu/8821cu.mod.c` (the **modpost wrapper**) |
| Compiler producer | `GNU C89 5.3.1 20160412 -mlittle-endian -mabi=aapcs-linux -mfpu=vfp -marm -march=armv7-a -mfloat-abi=soft -mtune=cortex-a9 -mtls-dialect=gnu -g -Os -std=gnu90 ...` |
| `DW_AT_comp_dir` | `/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/out/kernel/build` |
| **`debug_aranges` content** | **empty** — raw bytes are a 20-byte header + the terminator (`00 00 00 00 00 00 00 00`); **zero address ranges**, i.e. the DWARF declares it covers **no executable code at all** |
| **`debug_line` files** | **only `int-ll64.h`** (a kernel header of type aliases like `typedef __u8 = unsigned char`) — no `.c` source file appears |

The DWARF covers **only `8821cu.mod.c`** — the file that `scripts/Makefile.modpost`
auto-generates AFTER the main driver build, to emit:

- `MODULE_INFO(intree, "Y")`, `MODULE_INFO(staging, "Y")`, `MODULE_INFO(vermagic, "...")`
- `MODULE_LICENSE("GPL")`, `MODULE_AUTHOR(...)`, `MODULE_DESCRIPTION(...)`
- `MODULE_ALIAS(...)` × N (one per USB device ID the driver supports)
- `__module_init` / `__module_exit` linkage
- `__ksymtab_*` / `__kcrctab_*` entries for any `EXPORT_SYMBOL` in the module
- Per-arch `.modinfo` blob

Type information in the DWARF is the kernel's standard primitives only
(`__u8`, `__s32`, `long unsigned int`, etc.) — exactly what `.mod.c` needs to
reference. **No driver function symbols, no source-line tables for
`rtw_cmd.c` / `rtw_io.c` / etc.** appear in the DWARF.

Same story for `xr829.ko`: DWARF has 1 CU, source = `…/auto/kernel/xr829/xr829.mod.c`.

### Empirical proof: `addr2line` cannot resolve a single line

Taking the very first real driver function in the `.symtab` and asking
`addr2line` to resolve it:

```
$ arm-linux-gnueabi-addr2line -e 8821cu.ko -fp 0x00000008
rtw_mp_cmd_hdl at rtw_cmd.c:?
```

The **function name** comes from `.symtab` (which both copies preserve — that's
what keeps `file` reporting both as "not stripped"). The **`.c` filename** comes
from the `FILE` symbol that the linker preserves in `.symtab` from each `.o`.
But the **source line is `?`** — there is no `.debug_line` entry for *any* `.c`
source file in the entire DWARF. Every real driver function decodes to
`?` for the line number.

**Conclusion:** the flat copy isn't "shipping debug info" in any actionable
sense. It's shipping 36 KB of inert ELF sections that describe one wrapper
file which itself has zero executable code (`debug_aranges` is literally
empty). It can't be used for gdb-stepping anything, it can't decode panic
backtraces to source lines, it can't be consumed by `crash` or any kernel
debugger. The 36 KB is dead bytes — vestigial DWARF that survived the
flat-copy install path because nothing in that path runs `strip --strip-debug`.
For anything an off-device engineer might *actually* want from a crash log
(function name + offset → source line), the bare `.symtab` already does as
much as the bare `.ko` allows, because the real driver `.c` files have no
`.debug_*` either way.

## 6. The "T113-Linux-Auto-v1.1" SDK hint

The `comp_dir` path reveals the build environment FF used:

```
/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/out/kernel/build
└─ user: linux
└─ workspace: hard_t113
└─ SDK: T113-Linux-Auto-v1.1     ← Tina SDK, "Auto" = the eMMC-boot board template
└─ build dir: out/kernel/build
```

> **Correction (see [`stock-kernel-byte-identical-build.md`](stock-kernel-byte-identical-build.md) §9.1):**
> "Auto" here is **not** "automotive". It is the Allwinner Tina board template
> name (`evb1_auto`) — the **eMMC-boot** configuration of the T113 EVB — not an
> automotive-Linux SDK variant. The earlier "automotive" reading below is
> superseded; keep it only as the original transcription. It carries the same
> kernel base
(`iLotusK9/linux_kernel_aw_t113`-equivalent BSP) plus an "Auto" overlay that
adds the `drivers/staging/rtl8821cu/` source tree and friends (`platform/framework/auto/kernel/xr829/` etc., as seen in the `xr829.ko` `comp_dir`).

This SDK is **not** the public DongshanPI/100ASK Tina4/Tina5 SDKs — those are
"general embedded Linux" variants. T113-Linux-Auto-v1.1 is a separate
Allwinner-distributed package, typically available only to commercial T113
licensees. FF presumably licensed it (or obtained it through their OEM
chain).

## 7. Why the Flat Copy Is Unstripped

Kernel `.config` enables `CONFIG_DEBUG_INFO=y`, `CONFIG_DEBUG_KERNEL=y`, `CONFIG_KALLSYMS_ALL=y`, `CONFIG_MAGIC_SYSRQ=y`, `CONFIG_UNWINDER_ARM=y` (`KGDB`/`KDB` disabled; no `gdb`/`addr2line`/`crash` on rootfs). Realtek's Makefile strips `-g` from driver `.c` files, while `Makefile.modpost` compiles `8821cu.mod.c` with kernel `-g` (~36 KB empty-range DWARF). `make modules_install` (`INSTALL_MOD_STRIP=1`) strips 23/25 modules in `/lib/modules/5.4.61/`; flat `/lib/modules/8821cu.ko` (copied pre-strip) and out-of-tree `xr829.ko` (`platform/framework/auto/kernel/xr829/`, bypassing `INSTALL_MOD_STRIP`) retain wrapper DWARF. `insmod` ignores non-`SHF_ALLOC` sections, so the 36 KB costs 0 runtime RAM.

## 8. Channel-Separation Design & OTA Freeze

- **Why flat path instead of `/lib/modules/5.4.61/`:** avoids hardcoding `uname -r`, avoids `depmod` (not shipped on rootfs), and matches `auto_run.sh`'s literal `insmod /lib/modules/8821cu.ko` so OTA writes take effect immediately. Standard `/lib/modules/5.4.61/` stays for `make modules_install` and kernel `request_module()` hotplug (cameras, Goodix touch, crypto, alt Wi-Fi/BT via BusyBox `modprobe`).
- **Hotfix channel never used:** `kernel-2.1.6.tar` across `pro-3.1.3`, `5.0.3`, `5.1.2`, and `5.1.4` carries bit-identical payloads (`8821cu.ko` `609e66d877…`, `uImage` `9f145b0b10…`, `sunxi.dtb` `c4aabbae50…`, `run.sh` `8eef8d43a0…`, `rcS` `a25c992521…`; zero Wi-Fi files in `software`/`library`/`control` tarballs). Tar owner changed `larry/larry` (2023-08-01) → `wsl/wsl` (2025-09-28, reused verbatim in 5.0.3 & 5.1.2; repacked 2026-05-09 in 5.1.4), indicating a frozen 2023 kernel bundle. ReForge can therefore treat stock kernel parity as fixed and own kernel/driver OTAs via [`ota.md`](https://github.com/maci0/reforge/blob/main/docs/ota.md).

## 9. The corrected mental model for "in-tree" vs "out-of-tree"

The earlier wording in [`../board-notes/README.md`](../board-notes/README.md)
called `8821cu` "out-of-tree in the stock BSP". That's true in the
**source-origin** sense — the Realtek driver was never upstreamed to mainline
Linux. But it's misleading in the **build-integration** sense — the modinfo
explicitly says `intree: Y`, and the file lives at
`drivers/staging/rtl8821cu/` under the Auto SDK's kernel tree, built via the
kernel's own `make modules`. The precise breakdown:

| Question | Answer for `8821cu` |
|---|---|
| Origin of the source? | Realtek vendor (proprietary GPL, never upstreamed) |
| Where does the source live in the build tree? | `drivers/staging/rtl8821cu/` (in Allwinner Auto SDK overlay, not in our public BSP snapshot) |
| How is the source built? | `make modules` (in-tree). `modinfo`'s `intree: Y` confirms. |
| How is the resulting `.ko` installed? | **Two copies**: the standard kbuild path (`/lib/modules/5.4.61/8821cu.ko`, stripped) + a flat duplicate (`/lib/modules/8821cu.ko`, unstripped). |
| How is it loaded at runtime? | `auto_run.sh` runs `insmod /lib/modules/8821cu.ko` explicitly. |
| Does our rebuilt kernel reproduce it? | **No** — our BSP snapshot lacks the `drivers/staging/rtl8821cu/` source. The captured `.config` symbol `CONFIG_RTL8821CU=m` silently drops at `olddefconfig` time. |
| Will the stock `.ko` load on our rebuilt kernel? | **Yes** — `vermagic` matches byte-for-byte (`5.4.61 SMP preempt mod_unload ARMv7 p2v8`); GPL license; all referenced kernel symbols are present (verified via Tier 3 export coincidence at 99.99 %). |

## 10. What ReForge already does the same way

ReForge's own kernel modules (`modules/zram-bsp/` and `modules/f2fs-bsp/`)
follow exactly the FF flat-path + explicit-insmod pattern, for the same
reasons (no depmod runtime, no udev hotplug auto-load, predictable load
order). Concretely:

- Build: out-of-band against the BSP kernel headers (per the
  `modules/.../build.sh` scripts) → produces `dist/*.ko`
- Install: copied into ReForge's `/mod/modules/` directly — no
  `modules_install`, no `depmod`
- Load: explicit `insmod` from `S35zram` (for `zram.ko` + `zsmalloc.ko`) and
  from `packaging/live/flashforge_init.sh` (for `crc32_generic.ko` +
  `f2fs.ko`; the earlier loop-mounted layout also loaded `loop.ko`, dropped
  with the 2-partition USB layout)
- Vermagic: built against the **stock 5.4.61 BSP** so the resulting `.ko`
  carries `5.4.61 SMP preempt mod_unload ARMv7 p2v8` and loads on the stock
  device unchanged

The lesson reinforces our existing design choice: we don't need depmod /
udev / modprobe for the small set of modules ReForge ships. Explicit
`insmod` at known absolute paths is more robust against partial filesystem
corruption, doesn't require maintaining `modules.dep` after OTA updates, and
matches how the stock device already works.

## 11. Is FF's `8821cu.ko` patched on top of vanilla Realtek? — No, never

The natural follow-up to "FF never uses the hotfix mechanism" (§8) is: did
FF ever do *any* customization to the WiFi driver source in the first place,
or are they shipping pure vanilla Realtek? Empirical answer from binary
inspection: **vanilla Realtek with only Allwinner-SDK build-integration
scaffolding** — zero FF-side source changes.

### What FF's binary corresponds to

From modinfo: `version: v5.12.0-16-g5229e7f95.20210118_COEX20200730-5151`. This
is the Realtek vendor release `v5.12.0` + 16 commits past it (HEAD
`g5229e7f95`), released 2021-01-18, bundled with Realtek's COEX (WiFi/BT
coexistence) stack version `20200730-5151`. This is the **exact same
upstream lineage** as the actively-maintained community fork
[`morrownr/8821cu-20210916`](https://github.com/morrownr/8821cu-20210916)
— both versions trace to the same Realtek `v5.12.0` base. The 5-year-old
binary FF still ships is essentially "the upstream Realtek source as of
20210118".

### Source-tree layout (from FILE symbols + DWARF strings)

`readelf -s` + `strings` show the driver was compiled from a tree at
`/home/linux/work/hard_t113/T113-Linux-Auto-v1.1/kernel/linux-5.4/drivers/staging/rtl8821cu/`
with the **standard Realtek layout** intact:

```
drivers/staging/rtl8821cu/
├── core/                 (rtw_cmd, rtw_mlme, rtw_ap, rtw_p2p, rtw_xmit, ...)
├── core/crypto/          (aes-*, ccmp, gcmp, sha256-*)
├── hal/                  (hal_com, hal_dm, hal_btcoex, halmac_*)
├── hal/rtl8821c/         (rtl8821c_cmd, rtl8821c_halinit, rtl8821c_ops, ...)
├── hal/btc/              (halbtc8821c1ant, halbtc8821c2ant, halbtc8821cwifionly)
├── hal/efuse/            (HalEfuseMask8821C_USB)
├── os_dep/linux/         (ioctl_cfg80211, ioctl_mp)
└── 8821cu.mod.c          (modpost-generated)
```

**No FF-added subdirectories**, no `ff_*.c`, no `ad5m_*.c`, no `flashforge_*.c`.
No `sunxi_rtl_*.c` or `t113_*.c` either — the Allwinner integration didn't
add source files, just Kconfig/Makefile wiring.

### Strings + symbols sweep

| Probe | Hits in `8821cu.ko` |
|---|---|
| `strings 8821cu.ko \| grep -iE 'flash\|adventurer\|ff5m\|forge\|ad5m'` | **0** |
| Symbols matching `^(ff_\|fforge_\|sunxi_rtl_\|t113_\|aw_)` | **0** |
| Symbols matching `^(sunxi_can\|sunxi_pwm_\|sunxi_ir_)` (other Allwinner drivers) | **0** — driver doesn't touch other Allwinner subsystems |
| `download_flash_88xx` / `read_flash_88xx` | present, but **these are stock Realtek functions** (88xx is the Realtek chip family) — not FF-related |
| Source paths starting with `drivers/staging/rtl8821cu/` | every `.c` file in the build (per FILE symbols), all standard Realtek paths |

### The three deltas from "pure vanilla"

All three are Allwinner-Auto-SDK build-integration scaffolding, not
functional source changes:

| Delta | What it does | Origin | Functional effect |
|---|---|---|---|
| `MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver)` ×2 | Declares the module imports kernel symbols from this namespace, satisfying the kernel-side check when the driver references `vfs_getattr`. | **Allwinner Auto SDK** — Tina-Auto's kernel exports `vfs_getattr` in this namespace (Android-GKI-style backport, same reason our `modules/f2fs-bsp/build.sh` patches `loop.c`). NOT in upstream Realtek source. | None at runtime; satisfies the kernel's namespace-check at module load. The double occurrence is modpost collecting the pragma from multiple `.o` files in the link set. |
| `CONFIG_LOAD_PHY_PARA_FROM_FILE=y` | Activates `filp_open` + `kernel_read` from `/lib/firmware/` for PHY parameter loading (instead of `request_firmware()`). | **Vanilla Realtek default** — confirmed in morrownr's Makefile (`CONFIG_LOAD_PHY_PARA_FROM_FILE = y` in the default config block). | This is what causes the driver to need the VFS namespace import. Not an FF choice. |
| No `CONFIG_PLATFORM_*` block | Uses `CONFIG_PLATFORM_AUTODETECT=y`. | Vanilla — Realtek's upstream Makefile already defaults to AUTODETECT and has no T113 platform block (the closest are `PLATFORM_ARM_SUN6I/SUN7I/SUN8I_W3P1/W5P1` for older Allwinner SoCs, all years older than T113-S3). | None — autodetect mode covers what the T113 needs (little-endian, cfg80211, USB HCI). |

### The provenance chain

```
Realtek vendor source (v5.12.0 + 16 commits + COEX 20200730-5151)
  release date: 2021-01-18
  layout: drivers/staging/rtl8821cu/{core,hal,os_dep,platform,...}
  ↓  no FF / Allwinner patches

Allwinner Auto SDK imports it verbatim at drivers/staging/rtl8821cu/
  T113-Linux-Auto-v1.1 SDK (the comp_dir we extracted from DWARF)
  ↓  adds 3 integration items:
     1. Kconfig: "config RTL8821CU tristate ..."
     2. Makefile: "obj-$(CONFIG_RTL8821CU) += 8821cu.o"
     3. MODULE_IMPORT_NS pragma in (one of the) .c files
  ↓  NO source-level patches to the Realtek driver

FlashForge builds the Tina-Linux-Auto kernel with the above
  Linaro GCC 5.3.1 20160412 + GNU ld 2.25.0 Linaro 2016_02
  Result: 8821cu.ko (in-tree built per `intree: Y` in modinfo)
  ↓  NO FF-side source patches
  ↓  NO FF-side build customizations beyond the kernel `.config`

FF OTA packages and re-ships unchanged in pro-3.1.3.tgz / 5.0.3 / 5.1.2 / 5.1.4
  (4 OTAs, bit-identical kernel payload — §8 verified)
```

### Why it matters

1. **FF is not maintaining the driver in any sense.** They imported it once
   via the Allwinner Auto SDK and have not touched it since. Any Realtek
   fixes from 2021-01-18 onward are absent from the shipped binary.

2. **Plug-compatibility with community forks.** The morrownr fork
   (`8821cu-20210916`) shares the exact same Realtek base. A binary built
   from morrownr against our rebuilt BSP kernel would be functionally
   equivalent to the FF binary, plus 5 years of community fixes for newer
   kernel API (vfs_getattr namespace handling, kernel_read signature
   changes, etc.).

3. **Zero proprietary FF code is in the binary.** Nothing to clean-room
   replicate, nothing to license around. Pure GPL Realtek + GPL Allwinner
   integration scaffolding.

4. **The earlier finding that FF never shipped a kernel-OTA hotfix (§8)
   has a stronger reading**: they're not just *not using* the hotfix
   mechanism — they don't have any source to ship as a hotfix in the
   first place. The Auto SDK build environment that originally produced
   the binary is presumably gone (per the `larry/larry` → `wsl/wsl` tar
   owner change in §8), and the Realtek-supplied source they used is
   long since superseded upstream.

## 12. Practical implications for ReForge

| Scenario | Action |
|---|---|
| Need WiFi to work under ReForge today | Use the stock `8821cu.ko` as-is. `vermagic` matches our rebuilt kernel; just copy the `.ko` and `insmod` it (forge-x's chroot model already does this on the live device). |
| Want to rebuild `8821cu.ko` from public source | Drop `morrownr/8821cu-20210916` (or equivalent community fork of the same Realtek `v5.12.0` base) into our BSP at `drivers/net/wireless/rtl8821cu/`, add the Kconfig + Makefile wiring, set `CONFIG_RTL8821CU=m`. Build will produce a functionally equivalent `.ko`. |
| Want Plan-5-style mainline WiFi | Use `CONFIG_RTW88_8821CU=m` (mainline 6.2+, solid 6.12+). Different driver entirely (rtw88 family, not the Realtek vendor source). Station-mode-solid; AP/monitor weaker but irrelevant for a printer. Already documented in `../board-notes/README.md`. |
| Need byte-identical reproduction of stock's `.ko` | Requires the **T113-Linux-Auto-v1.1 SDK** (Allwinner Auto distribution; not publicly available) + matching Linaro `arm-linux-gnueabi-gcc 5.3.1 20160412` + the SDK's strip-bypass-cp pipeline that produces the flat copy. **Not feasible** without acquiring the proprietary SDK. |

---

## Sources

### Internal evidence
- `reforge/tools/recovery/archive/Adventurer5M-factory.tar.xz` — factory
  rootfs (extracted file listing, `/lib/modules/` layout)
- `fw-analysis/pro-3.1.3.tgz` → `k-3.1.3/` — stock 3.1.3 OTA kernel-update
  component (`run.sh`, `8821cu.ko`, `sunxi.dtb`, `uImage`)
- `fw-analysis/k-3.1.3/8821cu.ko` — extracted OTA copy of the flat `.ko`
- `reforge/docs/board-notes/stock-kernel-config-5.4.61.txt.gz` — running
  `/proc/config.gz` (the `CONFIG_DEBUG_INFO=y` + `CONFIG_MAGIC_SYSRQ=y`
  evidence)
- `reforge/docs/boot.md` §4 — the `auto_run.sh` flow that does `insmod
  /lib/modules/8821cu.ko`
- `reforge/docs/research/kernel/2026-06-04-bsp-kernel-rebuild-findings.md` — vermagic
  match between our rebuilt kernel and stock

### Analysis commands run for this finding

Illustrative command transcript; angle brackets and `...` stand for selected
artifact paths. This is not a copy-and-run shell script.

```text
# extract every module + classify by debug-info presence
tar -tJf Adventurer5M-factory.tar.xz | grep lib/modules
tar -xJf Adventurer5M-factory.tar.xz -C /tmp/ff-modules \
    lib/modules/8821cu.ko lib/modules/5.4.61/{8821cu,xr829,...}.ko
for m in /tmp/ff-modules/lib/modules/**/*.ko; do
    arm-linux-gnueabi-readelf -SW "$m" | grep -c '\.debug_info'
done

# modinfo + section sizes
modinfo /tmp/ff-modules/lib/modules/8821cu.ko
arm-linux-gnueabi-readelf -SW <both copies>
diff <(readelf-decode flat) <(readelf-decode standard)

# DWARF inspection
arm-linux-gnueabi-readelf --debug-dump=info <flat-copy> \
    | grep -E "DW_AT_(producer|comp_dir|name)"
```

### External
- Linux kernel `scripts/Makefile.modpost` — generates `.mod.c` wrappers
- Linux kernel `scripts/Makefile.modinst` + `INSTALL_MOD_STRIP` — module
  strip-on-install behavior
- Realtek RTL8821CU driver `v5.12.0-16-g5229e7f95` (vendor tarball lineage)
- Community fork of the same driver:
  <https://github.com/morrownr/8821cu-20210916>
