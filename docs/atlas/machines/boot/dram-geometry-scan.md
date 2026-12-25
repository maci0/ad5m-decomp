# Memory layout scan

Generated from [`data/boot/dram-geometry-scan.json`](../../data/boot/dram-geometry-scan.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [boot0 main program](boot0-main.md) / [Memory setup](boot0-dram-init.md)

Finds the size of an unknown memory chip by looking for the address where it starts to repeat itself. The scan tries row counts, then banks, then columns. The stock header switches this scan off, so it only runs with other boot0 parameters.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/dram-geometry-scan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (flag or counter) | 7 | 13 |  |

![State diagram: Memory layout scan](../../svg/boot/dram-geometry-scan.svg)

```mermaid
stateDiagram-v2
    state "Start controller" as s0
    state "Try rows" as s1
    state "Try banks" as s2
    state "Try columns" as s3
    state "More ranks?" as s4
    state "Layout stored" as s5
    state "Controller failed" as s6
    [*] --> s0
    s0 --> s6: probe [!controller_ok]
    s0 --> s1: probe
    s1 --> s2: probe [rows ≥ chip_rows]
    s1 --> s2: probe [rows ≥ 16]
    s1 --> s1: probe
    s2 --> s3: probe [chip_has_8_banks]
    s2 --> s3: probe
    s3 --> s4: probe [columns ≥ chip_columns && columns == 9]
    s3 --> s4: probe [columns ≥ chip_columns]
    s3 --> s4: probe [columns ≥ 13]
    s3 --> s3: probe
    s4 --> s1: [rank + 1 ＜ ranks]
    s4 --> s5
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Start controller |  | initial | The memory controller is started before the search. |  |
| Try rows |  | normal | A match means that the address wrapped around, so the chip has no more rows. |  |
| Try banks |  | normal | One comparison decides between four and eight banks. |  |
| Try columns |  | normal | The same wrap test is used for column bits. |  |
| More ranks? |  | choice | The result for one rank has been stored. |  |
| Layout stored |  | final | The layout is written into the memory parameters. |  |
| Controller failed |  | final | The scan reports failure. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Start controller | probe | `!controller_ok` | Controller failed | Without a working controller there is nothing to scan. |  |  | [`stock-boot0-reconstruction.patch:3095`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3095) |
| 1 | Start controller | probe |  | Try rows | A pattern is written at the start of the rank, and the search begins at 11 row bits. | `rows = 11` |  | [`stock-boot0-reconstruction.patch:3144`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3144) |
| 2 | Try rows | probe | `rows >= chip_rows` | Try banks | The pattern shows up again at the higher address, so the row count is known. |  |  | [`stock-boot0-reconstruction.patch:3171`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3171) |
| 3 | Try rows | probe | `rows >= 16` | Try banks | There is no match up to the last candidate, and the code settles for 16 row bits. | `rows = 16` |  | [`stock-boot0-reconstruction.patch:3353`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3353) |
| 4 | Try rows | probe |  | Try rows | The pattern does not repeat yet, so one more row bit is tried. | `rows++` |  | [`stock-boot0-reconstruction.patch:3350`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3350) |
| 5 | Try banks | probe | `chip_has_8_banks` | Try columns | The pattern does not repeat, so the chip has eight banks. | `banks = 8`<br>`columns = 9` |  | [`stock-boot0-reconstruction.patch:3342`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3342) |
| 6 | Try banks | probe |  | Try columns | The pattern repeats after four banks. | `banks = 4`<br>`columns = 9` |  | [`stock-boot0-reconstruction.patch:3221`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3221) |
| 7 | Try columns | probe | `columns >= chip_columns && columns == 9` | More ranks? | Nine column bits are stored as the smallest page size. | `page_kb = 0` |  | [`stock-boot0-reconstruction.patch:3346`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3346) |
| 8 | Try columns | probe | `columns >= chip_columns` | More ranks? | The page size follows from the column count and is stored. | `page_kb = 1 << (columns - 10)` |  | [`stock-boot0-reconstruction.patch:3287`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3287) |
| 9 | Try columns | probe | `columns >= 13` | More ranks? | There is no match up to the last candidate, and the code settles for 13 column bits. | `columns = 13`<br>`page_kb = 8` |  | [`stock-boot0-reconstruction.patch:3360`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3360) |
| 10 | Try columns | probe |  | Try columns | The pattern does not repeat yet, so one more column bit is tried. | `columns++` |  | [`stock-boot0-reconstruction.patch:3357`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3357) |
| 11 | More ranks? | automatic | `rank + 1 < ranks` | Try rows | The second rank is scanned in the same way. | `rank++`<br>`rows = 11` |  | [`stock-boot0-reconstruction.patch:3339`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3339) |
| 12 | More ranks? | automatic |  | Layout stored | All ranks are done and the layout is complete. |  |  | [`stock-boot0-reconstruction.patch:3321`](../../../../tools/build/patches/stock-boot0-reconstruction.patch#L3321) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `probe` | Compare pattern | 64 words are read from a higher address and compared with the pattern at the start. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `controller_ok` | input | bool | 1 |  | The memory controller comes up. |
| `ranks` | input | int | 1 | 1 to 2 | Number of memory ranks, taken from the parameters. |
| `chip_rows` | input | int | 13 | 11 to 17 | Row address bits of the fitted chip. This is an example value; try others. |
| `chip_has_8_banks` | input | bool | 1 |  | The fitted chip has eight banks. Clear it for a chip with four. |
| `chip_columns` | input | int | 10 | 9 to 14 | Column address bits of the fitted chip. This is an example value; try others. |
| `rank` | internal | int | 0 |  | The rank being scanned, starting at 0. |
| `rows` | output | int | 0 |  | Row address bits tried or found. |
| `banks` | output | int | 0 |  | Number of banks found. |
| `columns` | internal | int | 0 |  | Column address bits being tried. |
| `page_kb` | output | int | 0 |  | Page size in KB that is stored. 0 stands for the smallest page. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `auto_scan_dram_size` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |
| `auto_scan_dram_config` |  | code | [`stock-boot0-reconstruction.patch`](../../../../tools/build/patches/stock-boot0-reconstruction.patch) |

## Open questions and notes

- The stock option word has bit 0 set, and that bit skips this scan. The rank and width scan is skipped by bit 14.
