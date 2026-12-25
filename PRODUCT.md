# Product

<!-- impeccable:product-schema 1 -->

## Platform

web

## Stack

Delegated: static HTML, CSS and TypeScript built with Bun, hosted on GitHub Pages at `https://maci0.github.io/ad5m-decomp/`. No framework and no backend. Diagrams come from Python standard library scripts.

## Users

Inferred from the repository; not confirmed in an interview.

- Reverse engineers and firmware modders working on the FlashForge Adventurer 5M and 5M Pro, looking up a function, address, partition or protocol.
- Decompilation contributors deciding what to match next.
- Curious printer owners who want to know what their machine runs.

## Product Purpose

Rebuild the stock firmware of a 3D printer from source until every byte matches, and explain how it works. The atlas makes that work explorable: what runs, where it lives, how it behaves, and what is still unmatched.

## Positioning

Every claim traces to a function, an address or a file in the repository. The main application shipped with its symbol table, so all 18,989 of its functions have names.

## Capabilities and Constraints

- Clean-room source only. No stock binaries, extracted vendor images, vendor logos or FlashForge artwork may be committed or published.
- Match status comes from `lab/*/rebrew-functions.toml`; class and signal data from `lab/firmwareexe-rebrew/metadata/`. The site must generate its numbers from these files.
- `EXACT` means identical bytes. `RELOC` means identical instructions with relocated operands ignored, so a call target or string address can still differ; known cases exist (`0x49744`, `0x1a999c`).
- `firmwareExe` is unfinished: 347 of 18,989 functions remain unmatched as of 2026-12-25.
- The project is independent and not affiliated with FlashForge.

## Evidence on Hand

Function ledgers, RTTI class catalog, Qt signal and slot catalog, partition map, kernel device tree, memory map, protocol notes and proof files under `docs/`. There are no testimonials, user counts or press.

## Product Principles

1. Show the evidence next to the claim.
2. Unfinished work stays visible.
3. A visitor with no reverse engineering background can still follow the boot story.
4. Any item can be linked to directly.

## Accessibility & Inclusion

Keyboard operable, reduced motion respected, WCAG 2.1 AA contrast, status never shown by color alone.
