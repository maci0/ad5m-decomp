// TU boundary (consolidation review): mixed-class -O2 leftover TU, NOT a
// single original class TU. Functions: Settings slots in VA order
// within the Settings block (0x00079300, 0x0007ac1c, 0x0007b234;
// QTimer decl moved with preAutoCalibration, verified RELOC
// 148/148B after the move), then downloadProgress free func
// (0x001020f0) last so anchors are VA-ordered in this TU (verified
// RELOC 2026-12-15 after the move; bodies unchanged).
// Stock STT_FILE: Settings slots belong to settings.cpp (df line 877;
// setCalibraton .part.4 clone @0x00075460 + showMoveBoundaryWarning
// static @0x000754a4 are settings.cpp locals), downloadProgress
// static clone _ZL16downloadProgressPvdddd @0x0015ee69 (Thumb bit
// set in .symtab; even code address 0x0015ee68) is a
// PolarClient.cpp local (df line 1328; global twin @0x001020f0).
// All share -O2 -ffunction-sections (rebrew-functions.toml) but no Qt
// includes, so they must not merge with the -O2 Qt-include TUs
// (ff_batch11_serial_app, settings_ui) nor with -O0 ffsdk/OSS TUs.
// Attribution: bound rows here are first-party FUNCTION, not LIBRARY
// (0x0007ac1c is sourceless pending a FUNCTION bind; see below).
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, match-lib
// --dry-run only): zero LIBRARY rows bound here (3 bound FUNCTION/
// RELOC rows, 174B, plus sourceless 0x0007ac1c pending FUNCTION
// bind, never LIBRARY; toolchain-archive probes libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B not yet tomled,
// libgcc.a/libsupc++.a 0; upstream source-dir dry-runs zlib 29/-O3
// 15392B, libqrencode 32/-O2 3350B, librtmp 56/-O2 6798B,
// paho-mqtt-c 156/-O3 -fPIC 22264B -- all already LIBRARY) touch
// none of this TU's VAs. Do not hand-edit toml.
// Consolidation attempted 2026-12-13: compiling the three Settings
// bodies verbatim inside settings_ui.cpp (Qt-include, -O2
// -std=gnu++11 -ffunction-sections) yields nm sizes 74B/20B/148B
// (setCalibraton .part.1 clone 68B, renumbered from .part.0 here /
// .part.4 in stock), so the blocker is not codegen but cflags
// identity: this TU's plain -O2 -ffunction-sections rows vs
// settings_ui's Qt-include rows, plus 0x0007ac1c is file-less
// (no file/name/kind/symbol binding; RELOC via ADDRESS anchor).
// Rehome only via `rebrew source rehome` once a mangled-symbol
// binding path exists and the lane owning settings_ui.cpp lands it.
// AppClient::appFastUpdateStatus (0x001b11a0) moved to app_client.cpp
// (canonical AppClient TU): STT_FILE appClient.cpp groups it with
// getPostStatusThreadExit (0x1b1184) / getQuickPost (0x1b11ac); the
// row keeps its -ffunction-sections cflags, name and mangled symbol
// (file-only rehome via :appFastUpdateStatus name form, then symbol
// restored to _ZN9AppClient19appFastUpdateStatusEv -- the :NAME form
// alone rewrites symbol to _appFastUpdateStatus).
// preAutoCalibration (0x0007ac1c, 148B): body below carries
// ADDRESS/SYMBOL annotations and byte-matches RELOC, but its
// rebrew-functions.toml row is file-less (no file/name/kind/symbol
// binding, measured RELOC 2026-12-13); bind it as FUNCTION via the
// rebrew metadata CLI (toml-owner work, never by hand-edit).
// Register probe (re-checked 2026-12-14, rebrew 6.154.0): `source
// register` derives symbol=_Settings::preAutoCalibration (demangled,
// absent from obj) -> EXTRACT_ERROR under `test --all`;
// `source binding rebind 0x0007ac1c <this file> --name
// Settings::preAutoCalibration --symbol
// _ZN8Settings18preAutoCalibrationEv --dry-run` fails with "replacement
// is outside the target/shared source discovery roots" (project
// source_ext unset -> discovery is .c-only; same-file rebind of
// 0x00079300 fails identically); `source rehome` refuses C++ method
// names. Correct fix is a register that derives the mangled
// _ZN8Settings18preAutoCalibrationEv from the SYMBOL annotation, or
// a mangled-symbol binding path. Row is otherwise RELOC 148/148B via
// ADDRESS anchor under this TU's -O2 -ffunction-sections cflags.

#if defined(__has_include) && __has_include(<QtCore/QBasicAtomicInt>)
#include <QtCore/QBasicAtomicInt>
#define APPO2B_QT_ATOMIC 1
#else
// No Qt include path under this TU's recorded plain -O2
// -ffunction-sections cflags: QBasicAtomicInt is then unavailable,
// so deref() below falls back to a TU-local wrapper type with the
// identical ldrex/sub/strex/teq loop (Qt 4.8.6 qatomic_armv6.h).
#define APPO2B_QT_ATOMIC 0
struct QBasicAtomicInt {
    int _q_value;
    inline bool ref();
    inline bool deref();
};
inline bool QBasicAtomicInt::ref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "add %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
inline bool QBasicAtomicInt::deref() {
    register int newValue;
    register int result;
    asm volatile("0:\n"
                 "ldrex %[newValue], [%[_q_value]]\n"
                 "sub %[newValue], %[newValue], #1\n"
                 "strex %[result], %[newValue], [%[_q_value]]\n"
                 "teq %[result], #0\n"
                 "bne 0b\n"
                 : [newValue] "=&r" (newValue),
                   [result] "=&r" (result),
                   "+m" (_q_value)
                 : [_q_value] "r" (&_q_value)
                 : "cc", "memory");
    return newValue != 0;
}
#endif

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>

struct QMetaObject {
    // Full Qt 4.8.6 Call enum (qobjectdefs.h:448-459, 10 values);
    // truncated stub disagreed with moc_metacall.cpp canonical and
    // with qt_metacall mangling (_ZN...CallE covers all enumerators).
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
    // 16B per .symtab (_ZN8Settings16staticMetaObjectE @0x3d5370 OBJECT
    // sec15 16B; fields per moc_meta_object.cpp canonical stub:
    // superdata/stringdata/data/extradata). Codegen-neutral here: this
    // TU only passes QMetaObject* (metaObject() return) around.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
};
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    // Stock slot order (_ZTV8Settings @0x3d5f10 size 264, vtable+8 is
    // the vptr: entry0/1 header = offset-to-top 0 / _ZTI8Settings,
    // then slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall,
    // slot3 D1, slot4 D0; slot5 QWidget::event, slot7 timerEvent,
    // slot11 disconnectNotify (@0x31cc8), slot13 QDialog::setVisible
    // (@0x31c1c, +0x34 from vptr -- NOT slot13 named setVisible here;
    // preAutoCalibration dispatches through the v0..v12 stub below at
    // +0x34), slot14 QDialog::sizeHint; cf. settings_ui.cpp).
    // Previous ~QObject-first stub put D1/D0 at slots 0/1. Identities
    // corrected; no data member added here, so Settings layout (vptr
    // at +0x00, m_serial at +0x14) is unchanged and
    // preAutoCalibration still loads the +0x34 slot.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    virtual void setVisible(bool visible); // slot13 +0x34 (_ZN7QDialog10setVisibleEb @0x31c1c)
};
// True Qt chain per _ZTI8Settings @0x3d5f00 base word 0x6a17f0 =
// _ZTI7QDialog and _ZN8Settings16staticMetaObjectE @0x3d5370
// superdata 0x6a14c8 = _ZN7QDialog16staticMetaObjectE (.bss, 16B;
// QDialog:QWidget:QObject): the former `Settings : public QObject`
// contradicted both. Empty intermediates (no members/virtuals
// added) keep every field offset (+0x14/+0x18/...) byte-identical.
// The standalone QWidget vtable-slot stub further below
// (v0..v12/setVisible for the remain dispatch) cannot double as
// this base -- it has no QObject base and its slot numbering
// differs from stock -- so the chain uses distinct names.
class SettingsQWidgetBase : public QObject {
};
class SettingsQDialogBase : public SettingsQWidgetBase {
};

class QString {
public:
    struct Data {
        int ref;
        // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::deref (no dmb) via
        // the real header when present; the TU-local ldrex loop is the
        // no-Qt fallback under the recorded plain -O2 cflags.
        // __atomic_* emits 16-bit subs/cmp, absent in target.
        inline bool deref() {
            return reinterpret_cast<QBasicAtomicInt *>(&ref)->deref();
        }
    };
    Data *d;
    QString(const QString &other) : d(other.d) { reinterpret_cast<QBasicAtomicInt *>(&d->ref)->ref(); }
    QString(const char *str) : d(fromAscii_helper(str, -1)) {}
    // __builtin_expect(...,0): target lays free() fallthrough after
    // the deref loop (cbnz skip), not in a cold block.
    // keep-inline-functions: stock EH landing calls out-of-line
    // _ZN7QStringD1Ev while normal path inlines ~QString.
    __attribute__((optimize("-fkeep-inline-functions"))) inline ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size = -1);
private:
    static void free(Data *data);
};

// ============================================================
// Settings::setCalibratonButtonEnable & on_zAutoStop_clicked
// ============================================================

// QWidget stub: only the vtable slot preAutoCalibration uses is
// named (slot 13, +0x34 via ldr [r3,#52] @0x7ac8c); the v0..v12
// filler slots keep setVisible at +0x34 exactly as before.
// QTabWidget/QLabel are real Qt types per Ui_Settings setupUi
// @0x834c4 (settings_ui.cpp: tabWidget QTabWidget* +0x00,
// remain QLabel* +0x108 "remain"). The +0x108 widget is `remain`
// (setupUi str.w [r4,#0x108] @0x85c52, objectName @0x3a2658),
// NOT ff_batch11_kb_temp.cpp's partial Ui::Settings calibration-
// Widget view (different struct, same offset by coincidence in
// that TU's pad layout) -- preAutoCalibration setVisible(true) on
// ui+0x108 is the remain label countdown widget. Renaming the
// member to remain is codegen-neutral (same pointer slot).
class QWidget {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)
    void setEnabled(bool enable);
};

class QTabWidget : public QWidget {
public:
    // setEnabled is QWidget's
};

class QLabel {
public:
    void setText(const QString &text);
};
class QPushButton {
};
class QToolButton {
};
class QFrame {
};

struct SettingsUi {
    // Interior carved per canonical settings_ui.cpp Ui_Settings
    // (setupUi @0x834c4 setObjectName strings). Pointer slots only;
    // this TU accesses tabWidget (+0x00) and remain (+0x108) only,
    // so declared-only widget pointers are codegen-neutral.
    QTabWidget *tabWidget;       // +0x00 "tabWidget"
    QWidget *tabManual;          // +0x04
    QWidget *moveWidget;         // +0x08
    QPushButton *move_y_up;      // +0x0c
    QPushButton *move_x_left;    // +0x10
    QPushButton *move_x_right;   // +0x14
    QPushButton *move_y_down;    // +0x18
    QPushButton *move_z_up;      // +0x1c
    QPushButton *move_z_down;    // +0x20
    QToolButton *xyIcon;         // +0x24
    QToolButton *move_10;        // +0x28
    QToolButton *move_50;        // +0x2c
    QToolButton *move_100;       // +0x30
    QToolButton *move_home;      // +0x34
    QToolButton *zIcon;          // +0x38
    QToolButton *xyzMutex;       // +0x3c
    QPushButton *pos;            // +0x40
    QPushButton *yAxis;          // +0x44
    QPushButton *zAxis;          // +0x48
    QPushButton *xAxis;          // +0x4c
    QPushButton *xAxis_2;        // +0x50
    QPushButton *yAxis_2;        // +0x54
    QPushButton *zAxis_2;        // +0x58
    QToolButton *move_test;      // +0x5c
    QToolButton *move_1;         // +0x60
    QWidget *tabNetwork;         // +0x64
    QWidget *widget_3;           // +0x68
    QToolButton *network_eth;    // +0x6c
    QToolButton *network_wifi;   // +0x70
    QToolButton *network_host;   // +0x74
    QToolButton *network_static; // +0x78
    QLabel *network_wifi_icon;   // +0x7c
    QLabel *network_eth_icon;    // +0x80
    QLabel *network_host_icon;   // +0x84
    QLabel *network_static_icon; // +0x88
    QLabel *network_mode_icon;   // +0x8c
    QToolButton *network_mode;   // +0x90
    QWidget *tabCloud;           // +0x94
    QWidget *widget_10;          // +0x98
    QLabel *boxPrinterOs;        // +0x9c
    QLabel *boxFlashCloud;       // +0xa0
    QToolButton *btnPrinterOs;   // +0xa4
    QToolButton *btnFlashCloud;  // +0xa8
    QToolButton *btnApp;         // +0xac
    QWidget *tabCalibration;     // +0xb0
    QWidget *readyWidget;        // +0xb4
    QLabel *readyTip;            // +0xb8
    QToolButton *start;          // +0xbc
    QPushButton *btnBoxLevel;    // +0xc0
    QPushButton *btnBoxVitration; // +0xc4
    QToolButton *boxLevel;       // +0xc8
    QToolButton *boxVitration;   // +0xcc
    QToolButton *boxPid;         // +0xd0
    QPushButton *btnBoxPid;      // +0xd4
    QWidget *calibrateWidget;    // +0xd8
    QLabel *stepTip;             // +0xdc
    QFrame *framePrePrint;       // +0xe0
    QLabel *step2_tip;           // +0xe4
    QToolButton *step1;          // +0xe8
    QToolButton *step3;          // +0xec
    QLabel *step3_tip;           // +0xf0
    QToolButton *step2;          // +0xf4
    QLabel *step1_tip;           // +0xf8
    QLabel *line;                // +0xfc
    QToolButton *step4;          // +0x100
    QLabel *step4_tip;           // +0x104
    // +0x108 "remain" in stock Ui_Settings (QLabel*, setupUi
    // @0x85c52): typed QWidget* here because preAutoCalibration
    // dispatches setVisible through the QWidget vtable (+0x34);
    // typing it QLabel* dropped that dispatch to a direct call
    // (110B vs 146B SIZE_MISMATCH, verified). Pointer slot only.
    QWidget *remain; // +0x108 "remain"
    // Trailing Ui_Settings slots per canonical settings_ui.cpp
    // (setupUi @0x834c4 setObjectName order, +0x10c..+0x1f4).
    // Declared-only here (bodies touch tabWidget/remain only), so
    // completing the struct is codegen-neutral; formerly the
    // projection ended at +0x108 (sizeof 0x10c vs canonical 0x1f8).
    QWidget *dataWidget;     // +0x10c "dataWidget"
    QLabel *point4;          // +0x110
    QLabel *point5;          // +0x114
    QLabel *point1;          // +0x118
    QLabel *point3;          // +0x11c
    QLabel *point2;          // +0x120
    QLabel *point9;          // +0x124
    QLabel *point6;          // +0x128
    QLabel *point10;         // +0x12c
    QLabel *point8;          // +0x130
    QLabel *point7;          // +0x134
    QLabel *point11;         // +0x138
    QLabel *point12;         // +0x13c
    QLabel *point13;         // +0x140
    QLabel *point14;         // +0x144
    QLabel *point15;         // +0x148
    QLabel *point18;         // +0x14c
    QLabel *point17;         // +0x150
    QLabel *point19;         // +0x154
    QLabel *point16;          // +0x158
    QLabel *point20;         // +0x15c
    QLabel *point23;         // +0x160
    QLabel *point25;         // +0x164
    QLabel *point24;         // +0x168
    QLabel *point21;         // +0x16c
    QLabel *point22;         // +0x170
    QWidget *errorWidget;    // +0x174
    QToolButton *zAutoStop;  // +0x178
    QLabel *warn;            // +0x17c
    QToolButton *zAutoAgain; // +0x180
    QLabel *warnRed;         // +0x184
    QWidget *pidWidget;      // +0x188
    QWidget *doWidget;       // +0x18c
    QLabel *pidTip;          // +0x190
    QLabel *tempTip;         // +0x194
    QWidget *comWidget;      // +0x198
    QLabel *comIcon;         // +0x19c
    QLabel *comTip;          // +0x1a0
    QWidget *tabCamera;      // +0x1a4
    QWidget *widget_11;      // +0x1a8
    QToolButton *cameraVideo;   // +0x1ac
    QToolButton *cameraSwitch;  // +0x1b0
    QToolButton *videoSwitch;   // +0x1b4
    QToolButton *camera;        // +0x1b8
    QToolButton *cameraPicture; // +0x1bc
    QToolButton *video;         // +0x1c0
    QLabel *pictureIcon;        // +0x1c4
    QLabel *videoIcon;          // +0x1c8
    QWidget *tabFilter;         // +0x1cc
    QLabel *levelTip1;          // +0x1d0
    QWidget *widget;            // +0x1d4
    QToolButton *internal;      // +0x1d8
    QLabel *internalTip;        // +0x1dc
    QWidget *widget_2;          // +0x1e0
    QLabel *externalTip;        // +0x1e4
    QToolButton *external;      // +0x1e8
    QLabel *levelTip1_2;        // +0x1ec
    QLabel *hideFilter;         // +0x1f0
    QLabel *hideCamera;         // +0x1f4
};

class SerialObject {
public:
    void setCanPoweroff(bool enable);
};

class MainWindow {
public:
    // _ZN10MainWindow14instMainWindowE (settings_ui.cpp, ff_batch11_*
    // ff_batch10_ui_core.cpp): class-static singleton, not g_mainWindow.
    static MainWindow *instMainWindow;
    void setPrinterStatus(bool busy, bool flag);
};

// Field offsets follow ff_batch11_kb_temp.cpp's Settings layout
// (QWidget base at +0x00..0x14, vptr incl.): m_serial +0x14, ui +0x18, mesh data +0x4c,
// m_calibrating +0x1e8. _ZTI8Settings base is _ZTI7QDialog (0x3d5f00),
// _ZTV8Settings first entries are _ZThn8 thunks: QWidget subobject +8.
// Base here is the empty SettingsQDialogBase chain above (no data
// added, so +0x14/+0x18 offsets are unchanged and the +0x34
// setVisible dispatch in preAutoCalibration is untouched).
// +0x40/+0x44 floats are zeroed by preAutoCalibration
// (str [r0,#0x40] @0x7ac32, str [r0,#0x44] @0x7ac34) and nothing
// else in this TU. They keep the m_recommendX/Y names from
// ff_batch11_kb_temp.cpp/settings_ui.cpp (canonical TUs), but the
// old provenance claim was wrong: Settings::doRecommendX/Y
// @0x7b608/0x7b60c are empty stubs (bx lr) and touch no field; the
// qt_meta strings sig_recommendX/Y name signals, not these floats.
// No .rodata field-name evidence for +0x40/+0x44 was found -- treat
// the names as provisional labels for the zeroed float pair only.
struct MeshPoint {
    float x;
    float y;
    float z;
};

// Minimal stub (this TU is plain -O2, no Qt includes): Qt 4.8.6
// QMutex is a sole 4B d-pointer on ARM32 (settings_ui.cpp canonical
// stub). Declared-only here: no body in this TU constructs/locks it.
class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
    // Real Qt 4.8.6 qmutex.h:98 `QMutexData *d;` (4B; QMutexData,
    // not QMutexPrivate per app_client.cpp/ff_batch10_net_cloud.cpp).
    QMutexData *d;
};

class Settings : public SettingsQDialogBase { // _ZTI8Settings base _ZTI7QDialog
public:
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (vptr + pad0)
    SettingsUi *ui;         // +0x18
    // Canonical interior per settings_ui.cpp/ff_batch11_kb_temp.cpp
    // (same offsets): +0x1c pad, m_moveStep +0x20, m_cameraStatus
    // +0x24, m_cameraVideoStatus +0x25, m_x/y/zPos +0x28..+0x34,
    // m_x/y/zLimit +0x34..+0x40. Untouched by this TU's bodies.
    uint8_t pad1c[0x04];          // +0x1c
    int m_moveStep;               // +0x20
    bool m_cameraStatus;          // +0x24
    bool m_cameraVideoStatus;     // +0x25
    uint8_t pad26[0x28 - 0x26];   // +0x26..+0x28
    float m_xPos;                 // +0x28
    float m_yPos;                 // +0x2c
    float m_zPos;                 // +0x30
    float m_xLimit;               // +0x34
    float m_yLimit;               // +0x38
    float m_zLimit;               // +0x3c
    float m_recommendX;     // +0x40 (ff_batch11_kb_temp.cpp m_unk40)
    float m_recommendY;     // +0x44 (ff_batch11_kb_temp.cpp m_unk44)
    int m_remainSeconds;    // +0x48 (ff_batch11_kb_temp.cpp: countdown in
    // doRemainTime, set 140 in on_start_clicked; untouched by
    // preAutoCalibration, which zeroes only +0x40/+0x44/+0x4c..)
    MeshPoint m_mesh[25];   // +0x4c (25*12B -> +0x178; ff_batch11_kb_temp.cpp)
    QLabel *m_meshLabels[25]; // +0x178
    // +0x1dc..0x1de checked flags (ff_batch11_kb_temp.cpp/settings_ui.cpp:
    // initSettingCalibrationWidget stores 1,1,0; on_btnBoxLevel/
    // Vitration/Pid_clicked toggle them). Untouched by this TU's bodies.
    bool m_levelChecked;    // +0x1dc
    bool m_vitrationChecked; // +0x1dd (stock spelling)
    bool m_pidChecked;      // +0x1de
    uint8_t pad1dc[0x1e8 - 0x1df];
    bool m_calibrating;     // +0x1e8 (ff_batch11_kb_temp.cpp)
    uint8_t pad1e9[0x1f0 - 0x1e9];
    bool m_cameraWidgetInited; // +0x1f0 (ff_batch11_kb_temp.cpp
    // m_cameraWidgetInited / ff_batch9_app_o2c.cpp m_cameraTabActive:
    // on_tabWidget_currentChanged clears it for tabs 0/1/default,
    // initSettingCameraWidget sets it, changeCameraPage gates on it)
    bool m_isCameraInit;          // +0x1f1 (settings_ui.cpp: tested
                                  // @0x75db4, set @0x75de4)
    bool m_cameraOpenRequested;   // +0x1f2 (settings_ui.cpp: set
                                  // @0x75ddc before openCamera; named
                                  // m_showTemp in ff_batch11_kb_temp.cpp)
    uint8_t pad1f3;               // +0x1f3 (align m_cameraMutex)
    QMutex m_cameraMutex;         // +0x1f4 (settings_ui.cpp canonical;
                                  // sizeof(Settings) is 0x1f8 there)

    void setMainWindowButtonEnable(bool a, bool b, bool c, bool d, bool e, bool f);
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void setCalibratonButtonEnable(bool enable, bool flag);
    void on_zAutoStop_clicked();
    void on_tabWidget_currentChanged(int index);
    void preAutoCalibration();
};

// ADDRESS: FIRMWAREEXE 0x00079300
// SYMBOL: _ZN8Settings25setCalibratonButtonEnableEbb
void Settings::setCalibratonButtonEnable(bool enable, bool flag)
{
    if (enable) {
        setMainWindowButtonEnable(true, true, true, true, true, true);
        ui->tabWidget->setEnabled(true);
        m_serial->setCanPoweroff(true);
        MainWindow::instMainWindow->setPrinterStatus(false, flag);
    } else {
        setMainWindowButtonEnable(false, false, false, false, false, false);
        ui->tabWidget->setEnabled(false);
        m_serial->setCanPoweroff(false);
        MainWindow::instMainWindow->setPrinterStatus(true, flag);
    }
}

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

// ADDRESS: FIRMWAREEXE 0x0007ac1c
// SYMBOL: _ZN8Settings18preAutoCalibrationEv
void Settings::preAutoCalibration()
{
    m_recommendX = 0;
    m_recommendY = 0;
    for (int i = 0; i < 25; ++i) {
        *reinterpret_cast<int*>(&m_mesh[i].x) = 0;
        *reinterpret_cast<int*>(&m_mesh[i].y) = 0;
        *reinterpret_cast<int*>(&m_mesh[i].z) = 0;
        m_meshLabels[i]->setText(QString("0.00"));
    }
    m_calibrating = true;
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x0007b234
// SYMBOL: _ZN8Settings20on_zAutoStop_clickedEv
void Settings::on_zAutoStop_clicked()
{
    setCalibratonButtonEnable(true, false);
    initSettingCalibrationWidget();
}

// AppClient::appFastUpdateStatus (0x001b11a0) moved to app_client.cpp
// (canonical AppClient TU, STT_FILE appClient.cpp in stock): VA sits
// between getPostStatusThreadExit (0x1b1184) and getQuickPost
// (0x1b11ac) there; same -O2 flags (row keeps -ffunction-sections).

// ============================================================
// Settings::on_tabWidget_currentChanged (0x000785d4)
// ============================================================
// TBB dispatch: index 0/1 fall through to the m_cloudFlag clear; 2 tails to
// initSettingCloudWidget, 3 to initSettingCalibrationWidget, 4 to
// initSettingCameraWidget, 5 to initSettingFilterWidget.

// Settings::on_tabWidget_currentChanged (0x000785d4) is defined in
// ff_batch11_kb_temp.cpp as _ZN8Settings27on_tabWidget_currentChangedEi
// (name is 27 chars; the former 25 prefix here truncated it). Not
// redefined here to avoid a duplicate ADDRESS definition.

// ============================================================
// downloadProgress (0x001020f0)
// ============================================================

// FlashClient head projection (polar_flash_client.cpp canonical
// FlashClient: setCurrentDownloadProgress @0x102b20 locks
// pthread_mutex_t m_dlMutex at +0xfc around int m_downloadProgress
// at +0xe0; downloadProgress @0x1020f0 here does add.w r7,r6,#0xfc
// (mutex lock) then str.w r0,[r6,#0xe0] under it). Only the two
// evidenced slots are named; +0x00..+0xdf / +0xe4..+0xfb keep pad
// names (no evidenced field names in meta strings for them --
// FlashClient qt_meta lists only signals/slots). Typed slot names
// are codegen-neutral (same offsets/types as before).
struct FlashDownloadCtx {
    uint8_t pad0[0xe0];
    int m_downloadProgress; // +0xe0 (canonical FlashClient slot)
    uint8_t pad_e4[0x18];   // +0xe4..+0xfc
    pthread_mutex_t m_dlMutex;  // +0xfc
};

// ADDRESS: FIRMWAREEXE 0x001020f0
// SYMBOL: _Z16downloadProgressPvdddd
int downloadProgress(void *ptr, double totalToDownload, double nowDownloaded,
                     double totalToUpload, double nowUploaded)
{
    (void)totalToUpload;
    (void)nowUploaded;
    if (totalToDownload > 1.0) {
        FlashDownloadCtx *ctx = static_cast<FlashDownloadCtx *>(ptr);
        pthread_mutex_lock(&ctx->m_dlMutex);
        ctx->m_downloadProgress = static_cast<int>(static_cast<float>(nowDownloaded / totalToDownload) * 100.0f);
        pthread_mutex_unlock(&ctx->m_dlMutex);
    }
    return 0;
}

