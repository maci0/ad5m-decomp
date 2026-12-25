# Authoring atlas machines

One JSON file per machine: `docs/atlas/data/<slice>/<id>.json`. The site, simulator, SVG and Markdown pages are generated from it. Check with `bun run validate <slice>` in `tools/atlas`.

## Slices

| Slice | Covers | Overview machine |
| --- | --- | --- |
| `boot` | Boot ROM hand-off, boot0, U-Boot, environment, OP-TEE, kernel, init, OTA scripts, recovery | `boot-overview` |
| `mcu` | Klipper MCU firmware, extruder board IAP, ISP and IAP flash tools, buzzer and serial tools | `mcu-overview` |
| `printer` | `SerialObject`, `ClientAPI`, print jobs, temperature, leveling, filament, `Config` | `printer-overview` |
| `ui` | `MainWindow`, settings, dialogs, keyboard, file list, setup guide | `ui-overview` |
| `cloud` | `AppClient`, `FlashClient`, `PolarClient`, MQTT, NIM, OSS, update client | `cloud-overview` |
| `network` | Wi-Fi, Ethernet, `OrcaServer`, `ServerListener`, camera and streaming | `network-overview` |

`ad5m` is the single level 0 root. Each overview has level 1 and parent `ad5m`.

## What counts

| `kind` | Evidence |
| --- | --- |
| `fsm` | A field or global is compared and reassigned across calls |
| `sequence` | Fixed phases run in order |
| `dispatcher` | A switch or table routes a command, signal or opcode |
| `lifecycle` | Create, use and release of an object or connection |
| `protocol` | An exchange between two parties |
| `flags` | Independent toggles gate behavior |

Model only what the cited lines show. A pure value lookup is not a machine. Put unknowns in `notes`; never invent a state, constant or meaning.

## Fields

| Field | Rule |
| --- | --- |
| `id` | Unique kebab-case, equal to the file name |
| `level` | 0 root, 1 overview, 2 feature, 3 component, 4 single flag or counter |
| `parent` | Enclosing machine, with a lower level |
| `sources[]` | `function`, `file` (repository path), optional `va` (`0x...`), `basis`: `source` for code and scripts, `doc` for verified notes under `docs/` |
| `variables[]` | `name`, `role` (`input`, `internal`, `output`), `type` (`int`, `bool`), integer `init`, optional `min`, `max`, `values`, required `doc` |
| `events[]` | `id`, `label`, `doc` |
| `states[]` | `id`, `label`, `doc`, optional `value`, `kind` (`normal`, `final`, `choice`), `machine` (child id), `entry` actions |
| `transitions[]` | `from` (`*` means any non-final state), `to`, `doc`, `src`, optional `event`, `guard`, `actions`, `calls`, `returns` |
| `notes[]` | Open questions and unverified parts |
| `src` | `repository/path:line`, one line, pointing at the statement that causes the transition |

`doc` text says what happens on the printer in one or two plain sentences. It does not restate the guard. Keep state labels under about 25 characters. Use one term per thing in every slice: the user, the touchscreen application, Klipper, the motion boards (mainboard and extruder board), the boot ROM, a USB stick, a dialog, and tap for the touchscreen.

## Simulation

An event takes the first transition in file order whose state, event and guard match, runs its actions and the target's `entry` actions, then follows eventless transitions (at most 64). A `choice` state has only eventless exits. Guards and actions are C integer expressions over declared variables, with `min`, `max` and `abs`. Model outside conditions as `input` variables.

## Curiosities and glossary

`docs/atlas/curiosities/<slice>.json` holds `[{title, category, machine, text, evidence[], basis}]`; category is `bug`, `dead`, `odd` or `security`, evidence is `path:line` or an address, basis is `source` or `doc`. The title says what happens. `docs/atlas/glossary/<slice>.json` holds `[{term, meaning}]`.
