# Gauntlet review and autonomous matching prompts

These [`gauntlet`](https://github.com/maci0/gauntlet) prompts for `maci0/ad5m-decomp` drive `lab/firmwareexe-rebrew/` (`firmwareExe`, 9.95 MB ARM32 Thumb-2 Qt 4.8.6 / C++11) from 52.36% to 100% while protecting the verified L0 to L4 deliverables (`boot0`, U-Boot, OP-TEE, Linux 5.4.61, HiFi4 `dsp0`, Buildroot rootfs, 100%-matched N32G455 MCUs).
They are adapted from [`maci0/guild-rebrew`](https://github.com/maci0/guild-rebrew/tree/main/docs/gauntlet-prompts) and [`maci0/holidaydecomp`](https://github.com/maci0/holidaydecomp/tree/main/docs/gauntlet-prompts).

## Prompt inventory

| Prompt | Ownership | Primary goal |
|---|---|---|
| [`firmwareexe-firstparty-matching-review.md`](firmwareexe-firstparty-matching-review.md) | Unmatched first-party `FUNCTION`s (`src/firmwareexe/`) | Decompile & match new C++/Qt 4.8.6 methods to `RELOC`/`EXACT` |
| [`firmwareexe-near-miss-and-exact-review.md`](firmwareexe-near-miss-and-exact-review.md) | Existing `STUB`, `NEAR_MATCHING`, `SIZE_MISMATCH` | Close Thumb-2 codegen diffs; promote to `RELOC`/`EXACT` |
| [`firmwareexe-library-attribution-review.md`](firmwareexe-library-attribution-review.md) | Static/weak third-party `LIBRARY` (`third_party/` + Qt 4.8.6) | Attribute & match Qt/OSS/Paho/zlib/qrencode/rtmpdump/STL via `rebrew match-lib` |
| [`firmwareexe-qt-and-types-review.md`](firmwareexe-qt-and-types-review.md) | C++ class layouts, headers, vtables, `QObject` moc | Replace ad-hoc stubs with shared offset-verified headers |
| [`firmwareexe-tu-consolidation-review.md`](firmwareexe-tu-consolidation-review.md) | TU boundaries (`ff_batch*_*.cpp` into class TUs) | Consolidate fragmented batch TUs into class-owned `.cpp` files |
| [`firmwareexe-data-and-globals-review.md`](firmwareexe-data-and-globals-review.md) | `.rodata` tables, `qt_meta_data_*`, global singletons | Verify global/vtable/string-table ownership and symbol addresses |
| [`hygiene-and-gate-review.md`](hygiene-and-gate-review.md) | Repo-wide hygiene, format=3, tests, gates | Enforce zero regressions across `firmwareExe`, MCUs, diagrams, release tests |

## Prerequisites

Run this once in the primary checkout:

```bash
make setup                  # init submodules, stage Qt 4.8.6 headers, install lab toolchains & rebrew
./lab/firmwareexe-rebrew/extract-firmwareexe.py /path/to/Adventurer5MPro-5.2.0.tgz
```

In `gauntlet --jobs N` worktrees, `build/` is gitignored; every prompt runs `python3 tools/link-worktree-build.py` to symlink `build/` (reference `firmwareExe`, toolchains, staged Qt 4.8.6 headers) from the primary checkout.

## Example commands

`gauntlet` discovers all `*-review.md` files under `-r project`:

```bash
gauntlet -r project --tui                                              # all 7 reviews with TUI
gauntlet --jobs 3 --tui \
  -r firmwareexe-firstparty-matching,firmwareexe-library-attribution,firmwareexe-near-miss-and-exact,hygiene-and-gate
gauntlet -r firmwareexe-firstparty-matching --once                     # single first-party pass
gauntlet -r project --stacked-prs                                      # stacked PRs (main untouched)
```

## Non-negotiable invariants

- **Clean-room C/C++ only:** Never emit inline raw opcodes, `.word` blobs, or `__attribute__((naked))` stubs. Standard Qt 4.8.6 headers in `build/upstream-libs/qt-4.8.6/include` emit exact ARMv7 `QBasicAtomicInt` / `QMutexLocker` sequences without inline asm.
- **Rebrew format=3 annotations only:** `lab/firmwareexe-rebrew/src/firmwareexe/` may carry only `// ADDRESS:` (and `// SYMBOL:` when needed); never `// STATUS:`, `// SIZE:`, `// CFLAGS:`, `// ORIGIN:`, `// FUNCTION:`, `// STUB:`, or `// LIBRARY:`.
- **Never hand-edit `rebrew-functions.toml`:** Update only via `rebrew test`, `rebrew match-lib --apply`, or `rebrew metadata`.
- **Never commit proprietary binaries or `build/`:** `firmwareExe`, `Mainboard-20230831.bin`, `Eboard-20231012.hex`, toolchains, and `build/` stay untracked.
- **No regressions:** Run `REBREW_TOOLCHAIN_OVERLAY_DIR="$PWD/toolchains" rebrew test --all --no-promote` (or per-file `rebrew test <file>`) in `lab/firmwareexe-rebrew/` before finishing.
