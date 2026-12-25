# From signal to slot

Generated from [`data/ui/ui-qt-dispatch.json`](../../data/ui/ui-qt-dispatch.json) by `make atlas`. Do not edit.

[Atlas](../../README.md) / [Touchscreen](README.md) / [Adventurer 5M firmware](../root/ad5m.md) / [Touchscreen application](ui-overview.md)

How Qt runs a method by its number. Every button tap and signal passes through generated code that subtracts the methods of each class in turn. The main window alone has 149 of them.

[Open in the simulator](https://maci0.github.io/ad5m-decomp/#/m/ui-qt-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (feature) | 5 | 15 |  |

![State diagram: From signal to slot](../../svg/ui/ui-qt-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Nothing to do" as s0
    state "Signal handed to Qt" as s1
    state "Base class has looked" as s2
    state "Switch over 149 methods" as s3
    state "Method runs" as s4
    [*] --> s0
    s0 --> s1: emit-signal
    s1 --> s2: call-by-number
    s1 --> s3: call-direct
    s2 --> s0: [methodId ＜ 0]
    s2 --> s0: [!isInvoke]
    s2 --> s3: [methodId ＜ 149]
    s2 --> s0
    s3 --> s0: [!isInvoke]
    s3 --> s4: [methodId == 0]
    s3 --> s4: [methodId == 2]
    s3 --> s4: [methodId == 20]
    s3 --> s4: [methodId ≥ 0 && methodId ＜ 149]
    s3 --> s0
    s4 --> s0: slot-returns [byNumber]
    s4 --> s0: slot-returns
```

## States

| State | Value | Kind | Meaning | Machine |
| --- | --- | --- | --- | --- |
| Nothing to do |  | initial | No call is in progress. |  |
| Signal handed to Qt |  | normal | QMetaObject::activate looks for connected methods. That code is in the Qt library. |  |
| Base class has looked |  | choice | The base class was asked first and returned a number. |  |
| Switch over 149 methods |  | choice | There is one case per method, signals first and slots after them. |  |
| Method runs |  | normal | This is an ordinary C++ call with arguments taken from the pointer array. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing to do | emit-signal |  | Signal handed to Qt | A signal has no hand-written body. The generated one passes the number of the signal, here 0, to Qt. |  | `QMetaObject::activate` | [`moc_main_window.cpp:142`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window.cpp#L142) |
| 1 | Signal handed to Qt | call-by-number |  | Base class has looked | The base class QMainWindow gets the request first and takes its own methods off the number. | `byNumber = 1` | `QMainWindow::qt_metacall` | [`moc_metacall.cpp:136`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L136) |
| 2 | Signal handed to Qt | call-direct |  | Switch over 149 methods | The number already counts from the first method of this class. | `byNumber = 0` |  | [`moc_main_window_metacall.cpp:168`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L168) |
| 3 | Base class has looked | automatic | `methodId < 0` | Nothing to do | The number is negative, so a base class has run the method already. | `returned = methodId` |  | [`moc_metacall.cpp:138`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L138) |
| 4 | Base class has looked | automatic | `!isInvoke` | Nothing to do | The request is not a method call. The number goes back unchanged. | `returned = methodId` |  | [`moc_metacall.cpp:144`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L144) |
| 5 | Base class has looked | automatic | `methodId < 149` | Switch over 149 methods | The number is below 149 and belongs to MainWindow. |  | `qt_static_metacall` | [`moc_metacall.cpp:141`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L141) |
| 6 | Base class has looked | automatic |  | Nothing to do | The number is too high for this class. 149 is taken off, so that a derived class could go on counting. | `returned = methodId - 149` |  | [`moc_metacall.cpp:142`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L142) |
| 7 | Switch over 149 methods | automatic | `!isInvoke` | Nothing to do | The request is not a method call, so the function does nothing. |  |  | [`moc_main_window_metacall.cpp:168`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L168) |
| 8 | Switch over 149 methods | automatic | `methodId == 0` | Method runs | Number 0 is a signal. Calling it sends that signal again, which is how signals can be chained. | `ran = 0` | `emitShowLcdProtect` | [`moc_main_window_metacall.cpp:171`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L171) |
| 9 | Switch over 149 methods | automatic | `methodId == 2` | Method runs | Number 2 takes an argument. It is read as an int from the second entry of the pointer array. | `ran = 2` | `emitDebugMemInfo` | [`moc_main_window_metacall.cpp:173`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L173) |
| 10 | Switch over 149 methods | automatic | `methodId == 20` | Method runs | Number 20 opens the cover of the idle screen. | `ran = 20` | `showLcdProtect` | [`moc_main_window_metacall.cpp:191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L191) |
| 11 | Switch over 149 methods | automatic | `methodId >= 0 && methodId < 149` | Method runs | One of the other cases runs. | `ran = methodId` |  | [`moc_main_window_metacall.cpp:170`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L170) |
| 12 | Switch over 149 methods | automatic |  | Nothing to do | No case has this number. The default branch is empty. |  |  | [`moc_main_window_metacall.cpp:323`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L323) |
| 13 | Method runs | slot-returns | `byNumber` | Nothing to do | The number minus 149 goes back. It is negative and tells the caller that the method was found. | `returned = methodId - 149` |  | [`moc_metacall.cpp:142`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp#L142) |
| 14 | Method runs | slot-returns |  | Nothing to do | The case ends with a break and the function returns nothing. |  |  | [`moc_main_window_metacall.cpp:191`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp#L191) |

## Events

| Event | Label | Meaning |
| --- | --- | --- |
| `emit-signal` | Signal is sent | Application code calls a signal function such as emitShowLcdProtect. |
| `call-by-number` | qt_metacall | Qt calls the virtual function of the receiver with a method number. |
| `call-direct` | qt_static_metacall | Qt uses the function pointer stored in the class description. |
| `slot-returns` | Slot returns | The method that ran has finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Meaning |
| --- | --- | --- | ---: | --- | --- |
| `isInvoke` | input | bool | 1 |  | The request asks for a method to run. The generated code ignores every other kind. |
| `methodId` | input | int | 20 | -1 to 200 | Method number after the base class has taken off its own methods. A negative number means that the base class has run it. |
| `byNumber` | internal | bool | 0 |  | The request came in through qt_metacall, so a number is handed back. |
| `ran` | output | int | -1 | -1 to 148 | Number of the method that ran last, -1 for none. |
| `returned` | output | int | 0 | -149 to 200 | Number handed back to the caller of qt_metacall. |

## Sources

| Function | Address | Evidence | File |
| --- | --- | --- | --- |
| `MainWindow::emitShowLcdProtect` | `0x2666b4` | code | [`moc_main_window.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window.cpp) |
| `MainWindow::qt_metacall` | `0x267944` | code | [`moc_metacall.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_metacall.cpp) |
| `MainWindow::qt_static_metacall` | `0x266894` | code | [`moc_main_window_metacall.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/moc_main_window_metacall.cpp) |
| `GlobalApplication::qt_metacall` | `0x26e054` | code | [`ff_batch7_moc.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_moc.cpp) |
| `LcdProtect::qt_static_metacall` | `0x26e090` | code | [`ff_batch7_moc.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/ff_batch7_moc.cpp) |
| `Keyboard::sendData` | `0x26a420` | code | [`keyboard_ui.cpp`](../../../../lab/firmwareexe-rebrew/src/firmwareexe/keyboard_ui.cpp) |

## Open questions and notes

- Every window class has the same two generated functions with its own count: 149 methods in MainWindow, 93 in Print, 39 in Keyboard, 1 in LcdProtect (lab/firmwareexe-rebrew/metadata/qt4-metaobjects.json).
- Which of the two entries Qt picks is decided inside the Qt library, which is not part of this repository.
- Buttons are connected by name: setupUi ends with connectSlotsByName, which pairs the button btnClose with the slot on_btnClose_clicked (lab/firmwareexe-rebrew/src/firmwareexe/lcd_protect.cpp:27).
