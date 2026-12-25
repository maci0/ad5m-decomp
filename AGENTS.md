# Repository Instructions

## Core Invariants

- **Clean-room source only:** NEVER commit proprietary/stock binaries, toolchains, or build outputs (`original/`, `build/`, `vendor/toolchains/`, `lab/spike-stockui/extracted/`). NEVER use raw opcode / `.word` blobs or unauthorized inline assembly in C/C++ reconstructions (only CMSIS instructions in MCU boot/GPIO and the allowlisted `firmwareExe` exceptions enforced by `tests/release/test_ad5m_tools.py`).
- **Rebrew format=3 & TOML:** Rebrew sources under `lab/*-rebrew/src/` MUST use only `// ADDRESS:`, `// SYMBOL:`, and `// DEMANGLED:` annotations (plus documented `LIBRARY` address anchors). NEVER add deprecated status/metadata tags or hand-edit `rebrew-functions.toml`; mutate TOML metadata exclusively via the `rebrew` CLI.
- **Byte-pinned C/C++/asm gate:** NEVER modify C/C++/asm under `lab/{mcu,eboard-iap,firmwareexe,optee,dsp}-rebrew/src/` or `vendor/optee/` unless the required cross-toolchain, stock reference binary, and `rebrew` (or whole-image verifier) are available to verify zero regressions. Preserve line numbers in files using `__LINE__`, `#line`, `assert*`, or OP-TEE `EMSG`/`IMSG`/`DMSG`/`FMSG` macros.
- **Submodules & generated artifacts:** NEVER drift `third_party/*` gitlink commits unintentionally. Regenerate diagrams with `python3 tools/docs/render-diagrams.py` (`make check-diagrams`) and `firmwareExe` scaffolds with `make import-firmwareexe-meta`. Preserve machine-parsed documentation tables (e.g., `docs/board-notes/partition-map.md`, parsed by `tests/release/test_stock_disk_image.py`).
- **Verification:** Run `make test-release` (and `make check-diagrams` for diagram/doc changes) before completing tasks.

## Documentation & Code Comment Condensation Rules

All future Markdown documentation and code comment additions or modifications MUST be evaluated against these rules before task completion. Restrict evaluation strictly to affected content and directly relevant cross-references or dependencies; do NOT trigger repository-wide reviews.

- Minimize wording without altering meaning, intent, or technical precision; remove redundancy, filler, unnecessary qualifiers, and verbose phrasing.
- Consolidate overlapping statements within and across affected files without changing meaning, scope, applicability, or precedence.
- Preserve all constraints, invariants, requirements, prohibitions, exceptions, verification steps, paths, commands, hashes, addresses, references, statuses, and decisions.
- Preserve normative distinctions (`MUST`, `SHOULD`, `MAY`) and meaningful qualifiers, conditions, ordering, and dependencies.
- Prefer concise, unambiguous language and compact structures (tables/lists over repetitive prose).
- Preserve functional code, machine-readable directives, annotations (SPDX, `noqa`, `pragma`, `shellcheck`, Rebrew `// ADDRESS:`/`// SYMBOL:`/`// DEMANGLED:`), CLI help strings (`__doc__` passed to `argparse`, line-indexed help headers such as `tools/setup.sh`), and tooling-sensitive comments unchanged.
- Do not introduce assumptions, alter behavior, weaken requirements, or omit actionable information.
- Leave content unchanged when it already satisfies these rules, when semantic equivalence cannot be established confidently, or when further condensation yields negligible benefit.
- Prioritize semantic accuracy, completeness, and clarity over brevity.
