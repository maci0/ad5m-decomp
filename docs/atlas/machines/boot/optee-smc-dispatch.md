# OP-TEE request dispatch

Generated from [`data/boot/optee-smc-dispatch.json`](../../data/boot/optee-smc-dispatch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md)

After boot, OP-TEE only runs when Linux calls it. A call number selects the service: processor power, wake sources for standby, or a set of vendor helpers. Two of these helpers read and write any mapped register that Linux names.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/optee-smc-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 5 | 20 |  |

![State diagram: OP-TEE request dispatch](../../svg/boot/optee-smc-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Linux runs" as s0
    state "Wake service" as s1
    state "Vendor service" as s2
    state "Core power service" as s3
    state "Suspend service" as s4
    [*] --> s0
    s0 --> s1: set-wake-irq [irq ＜ 1024]
    s0 --> s1: set-wake-irq
    s0 --> s1: set-wake-timer
    s0 --> s1: clear-wake-irq
    s0 --> s1: clear-wake-timer
    s0 --> s1: standby-settings
    s0 --> s1: other-wake-call
    s1 --> s0
    s0 --> s2: read-register [address_mapped]
    s0 --> s2: read-register
    s0 --> s2: write-register [address_mapped]
    s0 --> s2: write-register
    s0 --> s2: set-resume
    s0 --> s2: protected-memory
    s0 --> s2: unknown-call
    s2 --> s0
    s0 --> s3: power-call
    s0 --> s4: suspend-call
    s3 --> s0: power-done
    s4 --> s0: power-done
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Linux runs |  | initial | The processor is in the normal world, and OP-TEE waits. |  |
| Wake service |  | normal | OP-TEE changes the wake list or the standby settings. |  |
| Vendor service |  | normal | One of the vendor helpers runs. |  |
| Core power service |  | normal | This is the standard power interface for ARM processors. | [Second core power](psci-cpu-power.md) |
| Suspend service |  | normal | This part of the same interface puts the whole system to sleep. | [Suspend to memory](psci-system-suspend.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Linux runs | set-wake-irq | `irq < 1024` | Wake service | The interrupt is added to a list of 1024 bits. | `wake_sources++`<br>`audio_wake = audio_wake \|\| irq == 35`<br>`result = 0` |  | [`arisc-wakeup.S:91`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L91) |
| 1 | Linux runs | set-wake-irq |  | Wake service | The number is too large. Nothing is stored, yet Linux gets a success code. | `result = 0` |  | [`arisc-wakeup.S:83`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L83) |
| 2 | Linux runs | set-wake-timer |  | Wake service | The time is stored for the next standby. | `wakeup_ms = timer_ms`<br>`result = 0` |  | [`arisc-wakeup.S:79`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L79) |
| 3 | Linux runs | clear-wake-irq |  | Wake service | The interrupt can no longer end standby. | `audio_wake = audio_wake && irq != 35`<br>`result = 0` |  | [`arisc-wakeup.S:58`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L58) |
| 4 | Linux runs | clear-wake-timer |  | Wake service | Standby will again wait for an interrupt. | `wakeup_ms = 0`<br>`result = 0` |  | [`arisc-wakeup.S:46`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L46) |
| 5 | Linux runs | standby-settings |  | Wake service | The switch and two more values are stored. They choose the memory block for the check. | `checksum_on = setting != 0`<br>`result = 0` |  | [`arisc-wakeup.S:33`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L33) |
| 6 | Linux runs | other-wake-call |  | Wake service | The service does not know this number. | `result = -1` |  | [`arisc-wakeup.S:94`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L94) |
| 7 | Wake service | automatic |  | Linux runs | The result goes back to Linux. |  |  | [`arisc-wakeup.S:96`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S#L96) |
| 8 | Linux runs | read-register | `address_mapped` | Vendor service | The register content is returned. No list of allowed addresses is consulted. |  |  | [`0021-source-entry-fast-vendor-smcs.patch:42`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L42) |
| 9 | Linux runs | read-register |  | Vendor service | The address has no mapping, and an error value comes back. A register that contains 4 looks the same. | `result = 4` |  | [`0021-source-entry-fast-vendor-smcs.patch:38`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L38) |
| 10 | Linux runs | write-register | `address_mapped` | Vendor service | The value is written with secure rights. | `result = 0` |  | [`0021-source-entry-fast-vendor-smcs.patch:55`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L55) |
| 11 | Linux runs | write-register |  | Vendor service | The address has no mapping and nothing is written. | `result = 4` |  | [`0021-source-entry-fast-vendor-smcs.patch:51`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L51) |
| 12 | Linux runs | set-resume |  | Vendor service | OP-TEE remembers the address and answers with its own resume address. | `resume_set = 1` |  | [`0021-source-entry-fast-vendor-smcs.patch:117`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L117) |
| 13 | Linux runs | protected-memory |  | Vendor service | The area is taken from the sizes in the OP-TEE header. | `result = 0` | `tee_entry_get_drm_info` | [`0021-source-entry-fast-vendor-smcs.patch:107`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L107) |
| 14 | Linux runs | unknown-call |  | Vendor service | Linux gets the standard answer for an unknown function. |  |  | [`0021-source-entry-fast-vendor-smcs.patch:134`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L134) |
| 15 | Vendor service | automatic |  | Linux runs | The helper is done and Linux continues. |  |  | [`0021-source-entry-fast-vendor-smcs.patch:108`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch#L108) |
| 16 | Linux runs | power-call |  | Core power service | The unchanged OP-TEE power handler picks the matching platform function. |  |  | [`0011-source-secondary-boot.patch:8`](../../../../vendor/optee/stock-patches/0011-source-secondary-boot.patch#L8) |
| 17 | Linux runs | suspend-call |  | Suspend service | The same handler starts the suspend sequence. |  | `psci_system_suspend` | [`system-suspend.c:15`](../../../../vendor/optee/standby-host-src/system-suspend.c#L15) |
| 18 | Core power service | power-done |  | Linux runs | Calls that return at all bring a status code. |  |  | [`cpu-control.S:58`](../../../../vendor/optee/standby-host-src/cpu-control.S#L58) |
| 19 | Suspend service | power-done |  | Linux runs | The printer woke up, and Linux continues where it wanted to. |  |  | [`system-suspend.c:22`](../../../../vendor/optee/standby-host-src/system-suspend.c#L22) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `set-wake-irq` | 0x83000026 interrupt | Linux names an interrupt that may end standby. |
| `set-wake-timer` | 0x83000026 timer | The same call with the two top bits set carries a time instead. |
| `clear-wake-irq` | 0x83000025 interrupt | Linux removes an interrupt from the wake list. |
| `clear-wake-timer` | 0x83000025 timer | Linux removes the wake timer. |
| `standby-settings` | 0x83000064 | Linux sets the memory check of the standby program. |
| `other-wake-call` | Other 0x83 call | A call for the same owner with an unknown number. |
| `read-register` | 0xb2000211 | Linux asks for the content of a hardware register. |
| `write-register` | 0xb2000212 | Linux asks to write a hardware register. |
| `set-resume` | 0xb2000214 | Linux stores its resume address. |
| `protected-memory` | 0xb200020f | Linux asks where the memory for protected video lies. |
| `power-call` | PSCI core call | Linux wants to start or stop a processor core, or reset the system. |
| `suspend-call` | PSCI suspend call | Linux wants to suspend the whole system to memory. |
| `power-done` | PSCI returns | The power or suspend service returns to Linux. |
| `unknown-call` | Unknown call | The number matches no service. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `irq` | input | int | 35 | 0 to 1100 | Interrupt number in a wake request. Number 35 selects audio standby later. |
| `timer_ms` | input | int | 1000 | 0 to  | Time in milliseconds for a timed wake request. |
| `setting` | input | int | 1 |  | First value of a standby settings call. Anything but 0 counts as on. |
| `address_mapped` | input | bool | 1 |  | OP-TEE has a mapping for the register address in the call. |
| `wake_sources` | internal | int | 0 |  | Wake requests accepted since the start. |
| `audio_wake` | internal | bool | 0 |  | Interrupt 35 is in the list of wake sources. |
| `wakeup_ms` | internal | int | 0 |  | Stored time for a timed wake. 0 means no timer. |
| `checksum_on` | internal | bool | 1 |  | The standby program sums up a memory block before and after sleep. |
| `resume_set` | internal | bool | 0 |  | Linux has stored the address where it wants to continue after standby. |
| `result` | output | int | 0 |  | Value returned to Linux in the first register, where the code sets a fixed one. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `sunxi_arisc_handler` |  | code | [`arisc-wakeup.S`](../../../../vendor/optee/standby-host-src/arisc-wakeup.S) |
| `tee_entry_reg_rw` |  | code | [`0021-source-entry-fast-vendor-smcs.patch`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch) |
| `tee_entry_get_drm_info` |  | code | [`0021-source-entry-fast-vendor-smcs.patch`](../../../../vendor/optee/stock-patches/0021-source-entry-fast-vendor-smcs.patch) |
| `__tee_entry_fast` |  | code | [`0017-source-arisc-wakeup.patch`](../../../../vendor/optee/stock-patches/0017-source-arisc-wakeup.patch) |

## Machines inside this one

- [Second core power](psci-cpu-power.md): The processor has two cores. Linux starts and stops the second one through OP-TEE, and restarts the whole system the same way. The model follows core 1 through on, off and suspend.
- [Suspend to memory](psci-system-suspend.md): Suspend stops the memory itself, so the code that does it cannot run from memory. OP-TEE copies a small program into the on-chip SRAM, hands it the settings and jumps there. A second path rebuilds OP-TEE after a wake through reset.

## Open questions and notes

- Further vendor calls exist for keys, fuses and hash checks. They are left out here.
- Which parts of the stock Linux kernel use the register calls was not checked.
