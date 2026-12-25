# Second core power

Generated from [`data/boot/psci-cpu-power.json`](../../data/boot/psci-cpu-power.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Boot, system start and recovery](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Boot chain](boot-overview.md) / [OP-TEE request dispatch](optee-smc-dispatch.md)

The processor has two cores. Linux starts and stops the second one through OP-TEE, and restarts the whole system the same way. This machine follows core 1 through on, off and suspend.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/psci-cpu-power)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (component) | 5 | 11 |  |

![State diagram: Second core power](../../svg/boot/psci-cpu-power.svg)

```mermaid
stateDiagram-v2
    state "Core 1 off" as s0
    state "Core 1 on" as s1
    state "Core 1 stopping" as s2
    state "Core 1 suspended" as s3
    state "Restarting" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: cpu-on [(target & 0xff) == 1]
    any_state --> any_state: cpu-on [(target & 0xff) != 1]
    s1 --> s1: cpu-on
    s1 --> s2: cpu-off
    s1 --> s1: cpu-off-core-0
    s2 --> s0: query
    s1 --> s1: query
    s1 --> s3: cpu-suspend [(state_id & 0xffff) == 0]
    s1 --> s1: cpu-suspend
    s3 --> s1: core-reset
    any_state --> s4: system-reset
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Core 1 off |  | initial | Only core 0 runs. This is the state after power on. |  |
| Core 1 on |  | normal | Both cores run Linux. |  |
| Core 1 stopping |  | normal | Core 1 has left Linux, switched its caches off and waits in a loop inside OP-TEE. |  |
| Core 1 suspended |  | normal | The start address for the wake is stored in the real-time clock block, and the core waits. |  |
| Restarting |  | final | The watchdog is armed and the processor waits for it to fire. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Core 1 off | cpu-on | `(target & 0xff) == 1` | Core 1 on | The entry address is saved. Then a control bit of core 1 is cleared for 20 microseconds and set again, and the core starts. | `result = 0` | `generic_boot_set_core_ns_entry`<br>`udelay` | [`cpu-control.S:52`](../../../../vendor/optee/standby-host-src/cpu-control.S#L52) |
| 1 | any state | cpu-on | `(target & 0xff) != 1` | same state | Only core 1 can be started. | `result = -2` |  | [`cpu-control.S:55`](../../../../vendor/optee/standby-host-src/cpu-control.S#L55) |
| 2 | Core 1 on | cpu-on |  | Core 1 on | The code does not check whether the core already runs. It goes through the same start sequence again. | `result = 0` |  | [`cpu-control.S:43`](../../../../vendor/optee/standby-host-src/cpu-control.S#L43) |
| 3 | Core 1 on | cpu-off |  | Core 1 stopping | Core 1 empties its caches, blocks interrupts and waits. It never returns from this call. |  | `psci_armv7_cpu_off`<br>`thread_mask_exceptions` | [`cpu-off.S:30`](../../../../vendor/optee/standby-host-src/cpu-off.S#L30) |
| 4 | Core 1 on | cpu-off-core-0 |  | Core 1 on | Core 0 cannot be switched off this way. | `result = -2` |  | [`cpu-off.S:33`](../../../../vendor/optee/standby-host-src/cpu-off.S#L33) |
| 5 | Core 1 stopping | query |  | Core 1 off | The status bit shows a waiting core, so the answer is off. The same call also clears the control bit that the start call sets. | `result = 1` |  | [`cpu-control.S:105`](../../../../vendor/optee/standby-host-src/cpu-control.S#L105) |
| 6 | Core 1 on | query |  | Core 1 on | The status bit is clear, so the answer is on. | `result = 0` |  | [`cpu-control.S:100`](../../../../vendor/optee/standby-host-src/cpu-control.S#L100) |
| 7 | Core 1 on | cpu-suspend | `(state_id & 0xffff) == 0` | Core 1 suspended | The start address for the next reset is stored, a power bit is set and the core waits. |  | `standby_gic_cpuif_disable`<br>`psci_armv7_cpu_off` | [`cpu-suspend.S:70`](../../../../vendor/optee/standby-host-src/cpu-suspend.S#L70) |
| 8 | Core 1 on | cpu-suspend |  | Core 1 on | A request with a state number is refused. | `result = -2` |  | [`cpu-suspend.S:39`](../../../../vendor/optee/standby-host-src/cpu-suspend.S#L39) |
| 9 | Core 1 suspended | core-reset |  | Core 1 on | The core starts at the stored address and finds its way back to Linux. |  |  | [`cpu-suspend.S:66`](../../../../vendor/optee/standby-host-src/cpu-suspend.S#L66) |
| 10 | any state | system-reset |  | Restarting | OP-TEE writes two watchdog registers and waits. The whole processor restarts. |  |  | [`system-reset.S:19`](../../../../vendor/optee/standby-host-src/system-reset.S#L19) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `cpu-on` | CPU_ON | Linux asks to start a core. |
| `cpu-off` | CPU_OFF on core 1 | Core 1 asks to be switched off. |
| `cpu-off-core-0` | CPU_OFF on core 0 | Core 0 asks to be switched off. |
| `query` | AFFINITY_INFO | Core 0 asks whether core 1 is off. |
| `cpu-suspend` | CPU_SUSPEND | Core 1 asks to sleep and keep its place. |
| `core-reset` | Core restarts | The sleeping core leaves reset and reads its start address. |
| `system-reset` | SYSTEM_RESET | Linux asks for a restart of the printer's processor. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `target` | input | int | 1 | 0 to 3 | Core number in a start request. |
| `state_id` | input | int | 0 | 0 to 65535 | Low 16 bits of a suspend request. Only 0 is accepted. |
| `result` | output | int | 0 |  | Status returned to Linux. -2 means that the values were not accepted. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `psci_cpu_on` |  | code | [`cpu-control.S`](../../../../vendor/optee/standby-host-src/cpu-control.S) |
| `psci_affinity_info` |  | code | [`cpu-control.S`](../../../../vendor/optee/standby-host-src/cpu-control.S) |
| `psci_cpu_off` |  | code | [`cpu-off.S`](../../../../vendor/optee/standby-host-src/cpu-off.S) |
| `psci_cpu_suspend` |  | code | [`cpu-suspend.S`](../../../../vendor/optee/standby-host-src/cpu-suspend.S) |
| `psci_system_reset` |  | code | [`system-reset.S`](../../../../vendor/optee/standby-host-src/system-reset.S) |

## Open questions and notes

- The names of the control registers are not in this repository. The model describes what the code writes and tests.
- For core 0 the suspend call also writes a magic number into the real-time clock block. OP-TEE looks for it at its next start and resumes instead of booting.
- The code advertises only version, reset, feature query and system suspend. The other functions work but are reported as not supported.
