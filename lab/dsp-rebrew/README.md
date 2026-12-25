# Stock FreeRTOS DSP reconstruction with Rebrew

This project targets the original Xtensa `aw_axi_cfg0` ELF, SHA-256
`61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1` (**261,240
bytes**, all 31 sections) and the full 1-MiB `dsp0.part` flash partition,
SHA-256 `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`
(**1,048,576 bytes**). Both the **complete packed DSP0 ELF and the full 1-MiB
`dsp0.part` partition now reproduce 100% byte-identically** from pristine
`pdscomp/oc-freertos-dsp-xt` + [`stock-dsp.patch`](stock-dsp.patch) +
[`cohort-candidate.config`](cohort-candidate.config) as documented in
[Complete byte-identical DSP0 ELF](#complete-byte-identical-dsp0-elf).

> **Dependencies & Component Inventory:** See [`DEPENDENCIES.md`](DEPENDENCIES.md) for the complete breakdown of FreeRTOS v10.x, Allwinner HiFi4 DSP SDK (`rtos-hal`), `newlib`/`libgloss`, and Cadence Xtensa HAL components.

## Reconstruction Metrics

| Metric | Value | Notes |
|---|---|---|
| **Whole-binary match (`dsp0.elf`)** | **261,240 / 261,240 B (100.00%)** | `0` differing bytes (`61ed4f19…`) |
| **Flash partition match (`dsp0.part`)** | **1,048,576 / 1,048,576 B (100.00%)** | `0` differing bytes (`3ce7c4ff…`, incl. 392-B tail) |
| **ELF sections matched** | **31 / 31 (100.00%)** | ELF header, 12 phdrs, all 31 sections + shdrs |
| **Kernel C component proof** | **58 / 58 functions (100.00%)** | 10,305 / 10,305 init B, 263,152 B BSS (`cca2466d…`) |
| **Rebrew standalone function proofs** | **2 / 2 verified** | `fls` (`0x32020b10`, 95 B, `EXACT`) + `main` (`0x3200bb60`, 28 B) |
| **Dual-build determinism** | **Pass (12 / 12 checks)** | Clean reference-free rebuilds via Docker & `unshare` |
| **Toolchain** | **Cadence Xtensa XCC 14.04 (`RI-2020.4`)** | `aw_axi_cfg0`, `-O3 -g3` (`reforge/xtensa-xcc`) |

## Setup Instructions

Follow these steps from the root of a fresh `ad5m-decomp` checkout:

### 1. Install Host Prerequisites & `rebrew` (`>= 6.147.0`)
Requires Python 3.11+, a host C compiler (`gcc`, used to build upstream `freertos/pack/dsp_pack.c`), and either **Docker** (default) or Linux rootless **`unshare`** (`util-linux` + user-namespace overlayfs, `--backend unshare`, merged in `maci0/rebrew` PR #86):

```bash
# Ubuntu / Debian host packages
sudo apt-get update && sudo apt-get install -y \
  python3 python3-pip curl tar git gcc util-linux

# Install Rebrew (>= 6.147.0)
pipx install "git+https://github.com/maci0/rebrew.git"
rebrew --version   # expect >= 6.147.0
```

### 2. Download & Load Cadence Xtensa XCC 14.04 (`RI-2020.4`, `aw_axi_cfg0`)
The pinned Xtensa XCC 14.04 toolchain container image (`reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0`, release image ID `sha256:3764bd12e1d4d26147146decdc18ef744486e3550b13e9bb9bc006e953faa0d9`) is distributed as a GitHub release asset on the private inputs repository:

- **Release URL:** <https://github.com/maci0/reforge-dsp-inputs/releases/tag/xtensa-xcc-14.04-aw_axi_cfg0>

Download the release tarball and load it into Docker (or stage it for Rebrew's `--backend unshare` image cache):

```bash
mkdir -p build/toolchains
gh release download xtensa-xcc-14.04-aw_axi_cfg0 \
  -R maci0/reforge-dsp-inputs \
  -D build/toolchains

docker load -i build/toolchains/xtensa-xcc-14.04-aw_axi_cfg0.tar.gz
docker images --digests reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0
```

The overlay profile in [`toolchains/xtensa-xcc.toml`](toolchains/xtensa-xcc.toml) already references `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` — no path edits are needed.

### 3. Clone Upstream FreeRTOS DSP Source (Pinned Commit)
```bash
git clone https://github.com/pdscomp/oc-freertos-dsp-xt.git build/oc-freertos-dsp-xt
git -C build/oc-freertos-dsp-xt checkout 91148809209fa0d5eb4591273fd08233cf9cc48f
```

### 4. Obtain & Stage Stock Reference Inputs (Optional, Verification Only)
Stock binaries are **never committed** and are **never read during compilation, linking, stripping, or packing**. To run byte-identical verification or `rebrew test --all --no-promote`, obtain `dsp0.elf` and `dsp0.part` from one of:

- **Private inputs repository:** `maci0/reforge-dsp-inputs` (`dsp0.elf` / `dsp0.part`)
- **Stock eMMC dump (`golden.img.gz`):** extract the boot partitions yourself (the `dsp0` partition is 1 MiB `p5`, and the packed ELF is its leading `261,240` bytes)
- **Stock FlashForge OTA archive:** [`maci0/ff5adm-fw-archive`](https://github.com/maci0/ff5adm-fw-archive)

Stage `stock.elf` where [`rebrew-project.toml`](rebrew-project.toml) expects it (`original/dsp-rebrew/stock.elf`, relative to the repository root) and verify both SHA-256 digests:

```bash
mkdir -p original/dsp-rebrew build/stock-dsp-rebuild
cp /path/to/dsp0.elf  original/dsp-rebrew/stock.elf
cp /path/to/dsp0.part build/stock-dsp-rebuild/dsp0.part

# Verify stock SHA-256 digests
echo "61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1  original/dsp-rebrew/stock.elf" | sha256sum -c -
echo "3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1  build/stock-dsp-rebuild/dsp0.part" | sha256sum -c -
```

### 5. Verify Toolchain, Rebrew Function Proofs & Full Byte-Identical Rebuild
```bash
# 1. Verify Rebrew overlay, doctor, and standalone function proofs
(
  cd lab/dsp-rebrew
  export REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains"
  rebrew toolchain status xtensa-xcc-14.04-aw_axi_cfg0 --json
  rebrew doctor --json
  rebrew test --all --no-promote
)

# 2. Dual clean reference-free rebuild & 100% byte-identical check
#    (add --backend unshare to both rebuild-dsp.py calls for rootless unshare)
uv run --script lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/dsp-full-a \
  --reference original/dsp-rebrew/stock.elf \
  --reference-part build/stock-dsp-rebuild/dsp0.part
uv run --script lab/dsp-rebrew/rebuild-dsp.py build/oc-freertos-dsp-xt build/dsp-full-b
uv run --script lab/dsp-rebrew/check-dsp-rebuild.py \
  build/dsp-full-a build/dsp-full-b \
  original/dsp-rebrew/stock.elf \
  --reference-part build/stock-dsp-rebuild/dsp0.part
cmp build/dsp-full-b/dsp0.elf  original/dsp-rebrew/stock.elf
cmp build/dsp-full-b/dsp0.part build/stock-dsp-rebuild/dsp0.part
```

---

## Compiler Profile & Rebrew Integration

- **Docker image:** `reforge/xtensa-xcc:14.04-ri2020.4-aw_axi_cfg0` (ID `sha256:3764bd12e1d4d26147146decdc18ef744486e3550b13e9bb9bc006e953faa0d9`, originally `sha256:c398e497143e99013d9dd5e677cbc2f06e1ad446d74ab37eb9961c0fb5222165`); app `.comment` records `-O3 -g3` (runtime libs use their own flags). Upstream Xtensa support merged in `maci0/rebrew` PRs #56 & #86 (13,338 tests / 40 skips; see upstream `docs/XTENSA.md`).
- **Local investigation artifacts (`../../build/stock-dsp-rebuild/`):** `stock.i64`, `ida.log`, `ida-stock.json`, `baseline-O2.elf`, `candidate-O3.elf`, `candidate-cohort.elf` (`.text` 87,232 vs 92,784; `.rodata` 23,912 vs 24,384; `.data` 16,680 vs 16,948; BSS 281,840 vs 281,832; stock includes `notifier.c` and `sunxi_dma_core.c`; stock `main` at `0x3200bb60` unconditionally starts sound card, UART console, scheduler), and `source/`.
- **Standalone function proofs (`src/dsp0/`):** `fls` (`0x32020b10`, 95 B, `EXACT`) and `main` (`0x3200bb60`, 28 B after 4 call relaxations; wrong-callee control rejected; [`main-rebrew-proof.json`](main-rebrew-proof.json)). No firmware was flashed.

## Complete byte-identical DSP0 ELF

The complete 261,240-byte stock DSP0 ELF now reproduces 100% byte-identically
from pristine `https://github.com/pdscomp/oc-freertos-dsp-xt` at commit
`91148809209fa0d5eb4591273fd08233cf9cc48f` with
[`cohort-candidate.config`](cohort-candidate.config) and
[`stock-dsp.patch`](stock-dsp.patch).

[`rebuild-dsp.py`](rebuild-dsp.py) stages an isolated copy of the pristine
source tree, applies `stock-dsp.patch`, invokes `xt-make` and `xt-strip` inside
the XCC 14.04 Docker image via Rebrew's `run_toolchain`, and packs the stripped
ELF with the upstream `freertos/pack/dsp_pack.c` tool. The stock ELF is never
mounted or read during compilation, linking, stripping, or packing.

From the repository root, with `OC_DSP_ROOT` pointing to the pristine
`oc-freertos-dsp-xt` checkout root (containing `freertos/` and `rtos-hal/`) and
`STOCK_DSP` pointing to `stock.elf`:

```sh
uv run --script lab/dsp-rebrew/rebuild-dsp.py "$OC_DSP_ROOT" build/dsp-full-a --reference "$STOCK_DSP" --reference-part "$STOCK_PART"
uv run --script lab/dsp-rebrew/rebuild-dsp.py "$OC_DSP_ROOT" build/dsp-full-b
uv run --script lab/dsp-rebrew/check-dsp-rebuild.py build/dsp-full-a build/dsp-full-b "$STOCK_DSP" --reference-part "$STOCK_PART"
cmp build/dsp-full-b/dsp0.elf "$STOCK_DSP"
cmp build/dsp-full-b/dsp0.part "$STOCK_PART"
```

Pass `--backend unshare` to run `xt-make` and `xt-strip` via Rebrew's rootless
`unshare` runner instead of Docker (requires Linux user-namespace overlayfs on a
non-overlay cache/tmp filesystem and `maci0/rebrew` PR #86).

Two independent clean builds produce identical 261,240-byte ELFs and 1,048,576-byte
`dsp0.part` partitions matching stock byte-for-byte:
- **`dsp0.elf`:** 261,240 bytes, all 31 sections, ELF header, 12 program headers,
  and section header table — SHA-256
  `61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`.
- **`dsp0.part`:** 1,048,576 bytes (1 MiB) — SHA-256
  `3ce7c4ff5b9953986c63193acde1ca8783fe6a0a1ef12df9f8983cbdc018efb1`. The 392
  non-zero tail bytes at `0x3fc78..0x3fe00` come from the stock 64-KiB unzeroed
  transfer buffer rounded up to a 512-byte sector write (repeating
  `dsp0.elf[0x2fc78:0x2fe00]`), followed by zeroes through 1 MiB.

Twelve verification checks confirm dual-build determinism and reject 1-byte flips
in `.oemhead.text`, `.rodata`, `.text`, `.data`, `.comment`, the 392-byte
partition tail, and truncated ELF/partition files. See
[full DSP proof](dsp-proof.json).

## Complete kernel C component

The stock-retained FreeRTOS C core and `heap_4` now reproduce byte-identically:
58 functions, 10,305 initialized bytes (code, padding, literals and read-only
data), and the placement/size of 263,152 bytes of BSS including its padding.
The seven source modules are compiled fresh; event groups and stream buffers
have no retained allocation in this stock component. The Xtensa port, application
hooks and C runtime remain external dependencies with explicit address bindings
in this component proof; their implementations are part of the complete
byte-identical rebuild above, not of this component-scoped match.

`kernel-layout.json` preserves recovered placement and external bindings, and
pins all 25 source inputs plus the compiler image and candidate configuration.
The recipe pins Rebrew 6.156.0. The tracked [kernel proof](kernel-proof.json)
and [comparison](comparison.json) record a run with Rebrew 6.9.0.
The image runner mounts source read-only. It
never reads the reference during compilation/linking and never copies reference
bytes into the build. Literal sharing follows the original native input order.
External function anchors are link context and are excluded from component bytes.

Use a checkout of `https://github.com/pdscomp/oc-freertos-dsp-xt` at
`91148809209fa0d5eb4591273fd08233cf9cc48f`. No prebuilt objects or generated
headers are needed. The stock verification ELF must have SHA-256
`61ed4f199ca3b15f96c245a709282e1a4798b14d0f23a5e2930577487ebd20d1`.
From the repository root, with `DSP_SOURCE` pointing to that checkout's
`freertos` directory and `STOCK_DSP` pointing to the stock ELF:

```sh
uv run --script lab/dsp-rebrew/rebuild-kernel.py "$DSP_SOURCE" build/dsp-kernel-a --reference "$STOCK_DSP"
uv run --script lab/dsp-rebrew/rebuild-kernel.py "$DSP_SOURCE" build/dsp-kernel-b
uv run --script lab/dsp-rebrew/check-kernel-rebuild.py "$DSP_SOURCE" build/dsp-kernel-a build/dsp-kernel-b "$STOCK_DSP"
cmp build/dsp-kernel-a/kernel-component.bin build/dsp-kernel-a/reference-component.bin
```

Each build directory must be new. `kernel.elf` includes external address anchors
and unused address-space gaps; its whole file is not the stock firmware.
`kernel-component.bin` concatenates the complete file-backed component ranges
in ascending address order; `kernel-proof.json` records those ranges and hashes.
BSS has no file payload and is checked separately as zero-fill allocation.
The component binary SHA-256 is
`cca2466dabfe9baad47f8aa090eceeda017f5e0339041db86833f693a8572a50`.

Two independent pristine-source builds produce identical ELFs. Nine checks
verify reproducibility and reject modified bytes in every file-backed range,
a changed component binary, a wrong function length, and a freshly recompiled
component with the `sprintf` binding shifted by four bytes. Hardware behavior
remains unverified; the complete firmware and partition tail are verified by
the full-DSP proof above.

## Kernel version evidence

The candidate's seven kernel implementation files and `task.h` match upstream
V10.2.0 after line-ending normalization; the candidate declares Xtensa port 1.7.
The complete retained C component now matches stock, but that does not uniquely
identify its historical patch/vendor revision. The stock ELF retains no version
string or debug/symbol table. Compiling upstream V10.2.0 and V10.2.1 `tasks.c`
with their matching headers, the supplied compiler and candidate port/config
produced identical allocated sections and relocation records. The port README
still mentions kernel 10.0.0 and its release notes include 2.0 entries, so those
labels alone are not stock-version evidence.

See [version evidence](freertos-version-proof.json) and the exact
[upstream V10.2.0 source](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/233285746e7280e91239d64718ef52b32ee91f68/FreeRTOS/Source).
An original SDK/build manifest or another version-discriminating artifact is
still needed to identify the exact stock patch/vendor revision.
