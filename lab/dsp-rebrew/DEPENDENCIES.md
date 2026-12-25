# Stock FreeRTOS DSP0 dependency and component inventory (Allwinner T113 / R528)

Complete component and provenance inventory for FlashForge's stock Allwinner `sun8iw20` (R528 / T113) HiFi4 DSP firmware:

- `dsp0.elf`: `261,240 B` (31 sections, 12 program headers), SHA-256 `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`
- `dsp0.part`: `1,048,576 B` (1 MiB flash partition, including 392-B 64-KiB-buffer tail), SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`

Both artifacts reproduce byte-identically from pinned upstream sources, [`stock-dsp.patch`](stock-dsp.patch) and [`cohort-candidate.config`](cohort-candidate.config) with Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`).

---

## 1. Component provenance summary

| Component | Version / Identity | Build Flags / Config | Upstream / Source |
|---|---|---|---|
| FreeRTOS Kernel C Core | `V10.2.0`-compatible (`FreeRTOS_xtensa_v1.7`, 7 modules: `tasks.c`, `queue.c`, `list.c`, `timers.c`, `heap_4.c`, `event_groups.c`, `stream_buffer.c`) | `-O3 -g3`, `CONFIG_KERNEL_FREERTOS=y`, `CONFIG_MEMMANG_HEAP_4=y` | [`pdscomp/oc-freertos-dsp-xt`](https://github.com/pdscomp/oc-freertos-dsp-xt/tree/91148809209fa0d5eb4591273fd08233cf9cc48f) and [FreeRTOS-Kernel V10.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/233285746e7280e91239d64718ef52b32ee91f68/FreeRTOS/Source) |
| FreeRTOS Xtensa Port and CLI | Xtensa XEA2 port `v1.7` (`port.c`, `portasm.S`, `xtensa_vectors.S`), FreeRTOS-Plus-CLI (`mem_rw`) | `CONFIG_PORT_XCC_XTENSA=y`, `CONFIG_PORT_XEA2=y`, `CONFIG_COMPONENTS_FREERTOS_CLI=y` | `freertos/` in [`pdscomp/oc-freertos-dsp-xt`](https://github.com/pdscomp/oc-freertos-dsp-xt/tree/91148809209fa0d5eb4591273fd08233cf9cc48f) |
| Allwinner HiFi4 DSP SDK (`rtos-hal`) | `sun8iw20` / `r528` HAL drivers: CCMU (`sunxi_ccu`), UART, INTC, DMA (+ test), GPIO, MSGBOX AMP, Sound core, HAL OSAL | `CONFIG_ARCH_SUN8IW20=y`, `CONFIG_PROJECT_R528=y`, `CONFIG_DRIVERS_CHIP=y` | `rtos-hal/` in [`pdscomp/oc-freertos-dsp-xt`](https://github.com/pdscomp/oc-freertos-dsp-xt/tree/91148809209fa0d5eb4591273fd08233cf9cc48f) + [`stock-dsp.patch`](stock-dsp.patch) |
| Allwinner DSP System Components | `oemhead` (`.oemhead.text`), JTAG debug, `memtester`, perf memory access, `bitops/fls`, `algo_common`, `notifier` | `CONFIG_OEMHEAD=y`, `CONFIG_AW_JTAG_DEBUG=y`, `CONFIG_MEMTESTER=y`, `CONFIG_BITOPS_FLS=y` | `freertos/components/aw/` + [`stock-dsp.patch`](stock-dsp.patch) |
| C Runtime (`newlib` / `libgloss`) | Cadence XCC `RI-2020.4` `newlib` + `libgloss` (`aw_axi_cfg0` LSP `default`) | `CONFIG_COMPONENTS_XTENSA_LIBGLOSS=y`, runtime library flags from XCC image | Bundled inside `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` |
| Xtensa Core HAL (`libhal` / `libgcc`) | Cadence HiFi4 `aw_axi_cfg0` core configuration (`xt-xcc 14.04`, `xt-ld`, `xt-strip`, `xt-objdump`) | `-mlongcalls`, LSP `default` (`CONFIG_LSP_NORMAL_START=y`) | Bundled inside `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` ([`xtensa-xcc-14.04-aw_axi_cfg0`](https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0)) |
| Image Packer (`dsp_pack`) | Upstream `freertos/pack/dsp_pack.c` (host C tool) + 64-KiB chunked / 512-B sector partition writer | Built natively on host during `rebuild-dsp.py` | `freertos/pack/dsp_pack.c` and [`rebuild-dsp.py`](rebuild-dsp.py) |

---

## 2. Proof and Rebrew attribution scope

- Complete ELF and partition rebuild ([`rebuild-dsp.py`](rebuild-dsp.py)): compiles the entire `oc-freertos-dsp-xt` tree (at commit `91148809209fa0d5eb4591273fd08233cf9cc48f`) with [`stock-dsp.patch`](stock-dsp.patch) and [`cohort-candidate.config`](cohort-candidate.config) inside the XCC 14.04 container and reproduces all 31 ELF sections (`261,240 / 261,240 B`) and the full 1-MiB `dsp0.part` (`1,048,576 / 1,048,576 B`). See [`dsp-proof.json`](dsp-proof.json).
- Standalone kernel C component proof ([`rebuild-kernel.py`](rebuild-kernel.py)): reproduces all 58 stock-retained FreeRTOS C core + `heap_4` functions (`10,305 B` initialized bytes + `263,152 B` BSS) with explicit external address bindings for the Xtensa port, application hooks, and `newlib` C runtime. See [`kernel-proof.json`](kernel-proof.json) and [`freertos-version-proof.json`](freertos-version-proof.json).
- Rebrew function-level workspace (`src/dsp0/`): tracks standalone function proofs (`fls` at `0x32020b10`: `FUNCTION`, `EXACT`; `main` at `0x3200bb60`: tracked in [`main-rebrew-proof.json`](main-rebrew-proof.json)).
