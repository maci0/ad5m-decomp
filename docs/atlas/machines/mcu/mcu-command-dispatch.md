# Command dispatch

Generated from [`data/mcu/mcu-command-dispatch.json`](../../data/mcu/mcu-command-dispatch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Motion boards and their tools](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Motion boards](mcu-overview.md)

One checked block can hold several commands. The board looks each one up in a table of 75, reads its arguments and runs it. In shutdown it refuses most of them.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/mcu-command-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 4 | 11 |  |

![State diagram: Command dispatch](../../svg/mcu/mcu-command-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No block" as s0
    state "Working through a block" as s1
    state "Shutdown raised" as s2
    state "Chip restarted" as s3
    [*] --> s0
    s0 --> s1: block
    s1 --> s2: command [cmd == 0 || cmd ≥ 76]
    s1 --> s2: command [!args_ok]
    s1 --> s1: command [in_shutdown && !((cmd ≥ 1 && cmd ≤ 5) || cmd …]
    s1 --> s3: command [cmd == 75]
    s1 --> s2: command [cmd == 3]
    s1 --> s2: command [cmd == 2 && !in_shutdown]
    s1 --> s1: command [cmd == 2]
    s1 --> s1: command
    s1 --> s0: [left ≤ 0]
    s2 --> s0: restart-loop
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| No block |  | initial | The board waits for the next block. |  |
| Working through a block |  | normal | Commands run one after the other in the order they were packed. |  |
| Shutdown raised |  | normal | A command stopped the board. The rest of the block is never read. |  |
| Chip restarted |  | final | The reset command never returns. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No block | block |  | Working through a block | The board starts with the first command in the block. | `left = block_commands` | `command_dispatch` | [`ff_main.c:102`](../../../../lab/mcu-rebrew/src/mcu/ff_main.c#L102) |
| 1 | Working through a block | command | `cmd == 0 \|\| cmd >= 76` | Shutdown raised | The number is not in the table. The board stops with "Invalid command". | `left--` | `sched_shutdown` | [`command.c:273`](../../../../lab/mcu-rebrew/src/mcu/command.c#L273) |
| 2 | Working through a block | command | `!args_ok` | Shutdown raised | The arguments run past the end of the block. The board stops with "Command parser error". | `left--` | `sched_shutdown` | [`command.c:120`](../../../../lab/mcu-rebrew/src/mcu/command.c#L120) |
| 3 | Working through a block | command | `in_shutdown && !((cmd >= 1 && cmd <= 5) \|\| cmd == 7 \|\| (cmd >= 9 && cmd <= 12) \|\| cmd == 75)` | Working through a block | The board is shut down and this command is not marked as safe. It reports the shutdown reason and goes on. | `left--`<br>`refused++` | `sched_report_shutdown` | [`command.c:289`](../../../../lab/mcu-rebrew/src/mcu/command.c#L289) |
| 4 | Working through a block | command | `cmd == 75` | Chip restarted | The chip restarts. The block is never acknowledged. |  | `armcm_reset` | [`armcm_boot.c:100`](../../../../lab/mcu-rebrew/src/mcu/armcm_boot.c#L100) |
| 5 | Working through a block | command | `cmd == 3` | Shutdown raised | The host asked for an emergency stop. | `left--` | `command_emergency_stop` | [`basecmd.c:300`](../../../../lab/mcu-rebrew/src/mcu/basecmd.c#L300) |
| 6 | Working through a block | command | `cmd == 2 && !in_shutdown` | Shutdown raised | The host tried to clear a shutdown that is not there. The board stops because of it. | `left--` | `command_clear_shutdown` | [`sched.c:209`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L209) |
| 7 | Working through a block | command | `cmd == 2` | Working through a block | The shutdown ends. Later commands in the same block already run normally. | `left--`<br>`ran++`<br>`in_shutdown = 0` | `command_clear_shutdown` | [`sched.c:213`](../../../../lab/mcu-rebrew/src/mcu/sched.c#L213) |
| 8 | Working through a block | command |  | Working through a block | The command handler runs to its end before the next command is read. | `left--`<br>`ran++` |  | [`command.c:293`](../../../../lab/mcu-rebrew/src/mcu/command.c#L293) |
| 9 | Working through a block | automatic | `left <= 0` | No block | The block is removed from the buffer and acknowledged. | `acks++` | `command_send_ack` | [`ff_main.c:111`](../../../../lab/mcu-rebrew/src/mcu/ff_main.c#L111) |
| 10 | Shutdown raised | restart-loop |  | No block | The old block is still in the buffer but its number is now out of date, so it is dropped and answered with the next number. | `in_shutdown = 1`<br>`skipped += left`<br>`left = 0`<br>`acks++` |  | [`command.c:241`](../../../../lab/mcu-rebrew/src/mcu/command.c#L241) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `block` | Checked block arrives | The receive code hands over a block with a good checksum and the right number. |
| `command` | Next command | The next command number in the block is read. |
| `restart-loop` | Task loop starts again | The shutdown hooks are done and the board returns to its task loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `block_commands` | input | int | 3 | 1 to 20 | Commands packed into the next block. |
| `cmd` | input | int | 22 | 1 = identify, 2 = clear_shutdown, 3 = emergency_stop, 5 = get_clock, 7 = get_config, 12 = debug_read, 13 = set_digital_out, 22 = queue_step, 75 = reset | Number of the next command. |
| `args_ok` | input | bool | 1 |  | The argument bytes fit inside the block. |
| `in_shutdown` | internal | bool | 0 |  | The board is shut down. |
| `left` | internal | int | 0 |  | Commands of this block still to do. |
| `ran` | output | int | 0 |  | Commands that were run. |
| `refused` | output | int | 0 |  | Commands answered with is_shutdown instead of being run. |
| `skipped` | output | int | 0 |  | Commands lost because an earlier one in the block stopped the board. |
| `acks` | output | int | 0 |  | Acknowledge frames sent to the host. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `command_dispatch` | `0x08001610` | code | [`command.c`](../../../../lab/mcu-rebrew/src/mcu/command.c) |
| `command_parsef` | `0x0800131c` | code | [`command.c`](../../../../lab/mcu-rebrew/src/mcu/command.c) |
| `command_lookup_parser` |  | code | [`command.c`](../../../../lab/mcu-rebrew/src/mcu/command.c) |
| `console_task` | `0x080068f0` | code | [`ff_main.c`](../../../../lab/mcu-rebrew/src/mcu/ff_main.c) |
| `command_index` |  | code | [`compile_time_request.c`](../../../../lab/mcu-rebrew/src/mcu_boot/compile_time_request.c) |

## Open questions and notes

- The commands allowed in shutdown are the rows with 1 in the third column of command_index (compile_time_request.c:573-647).
