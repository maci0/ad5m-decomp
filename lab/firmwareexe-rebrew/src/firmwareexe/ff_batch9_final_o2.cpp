// TU layout (final -O2 batch): 8 first-party FUNCTION rows bound
// here + 6 WeightAdjust bodies below (4 RELOC + getWeightValue/
// on_H1_clicked SIZE_MISMATCH, see WeightAdjust block)
// (-O2 -std=gnu++11 over project-default cflags; no LIBRARY rows
// bound here — ffsdk/QObject/QTimer stubs below are decl-only).
// LIBRARY attribution (re-probed 2026-12-14, rebrew 6.154.0):
// toolchain libstdc++.a dry-run matches 5 rows (3 EXACT + 2 RELOC,
// 170B: _M_dispose part.2/3, _Sp_counted_base _M_destroy, std::ctype
// do_widen/do_narrow @0x0005dbd0/0x001f3370), ctype pair still
// toml-noted "Qt 4.8.6" (belongs to libstdc++ (GCC 4.9.4); toml
// outside scope, fix via `rebrew match-lib --archive libstdc++.a
// --apply`). libgcc.a matches 0. <functional> below requires
// -std=gnu++11
// (toml cflags carry it; bare project cflags lack it and fail on
// std::function/std::bind in UpdateManager cluster).
// Note: compiling this TU also emits one weak libstdc++ template,
// _ZNSt14_Function_base13_Base_managerISt5_BindIFSt7_Mem_fnIM13UpdateManagerFvN10ffupserver17PackageUpdateInfoEEEPS3_St12_PlaceholderILi1EEEEE10_M_managerERSt9_Any_dataRKSF_St18_Manager_operation
// @0x0015a2ac (72B, RELOC under -O2 -std=gnu++11; verified by
// `rebrew match-lib --source-dir <this> --dry-run`, 9 matched incl. the
// 8 FUNCTION rows above). Now registered LIBRARY (libstdc++ 4.9.4,
// no file= binding) via `rebrew match-lib --source-dir <this>
// --note "libstdc++ 4.9.4" --apply` (8 FUNCTION rows skipped as
// existing); not first-party — do not anchor it here.
// Attribution re-probed 2026-12-14 (rebrew 6.154.0): archive dry-run
// against Linaro 4.9.4 libstdc++.a (note "libstdc++ (GCC 4.9.4)")
// matched 5 rows incl. std::ctype do_widen/do_narrow @0x0005dbd0/
// 0x001f3370, which toml still tags note="Qt 4.8.6" (toml outside
// this TU — do not rebind here; see ff_batch9_polish.cpp header).
// libgcc.a matched 0; libc_nonshared.a matched 5 CRT rows
// 0x003975d0..0x0039762c (96B) with no toml row yet (match-lib
// --apply, toml outside TU).
// ADDRESS/SYMBOL annotations in VA order: MoreInfo
// 0x0008ca3c..0x00090b0c, Config 0x000ec878, UpdateManager 0x00152de0,
// WeightAdjust 0x001896e0..0x0018a098 (6 bodies, see block
// below), GlobalApplication 0x001a9c20, CameraFacade 0x00230e60).
// Do not merge with -O0 ffsdk/OSS library TUs.
// Consolidated layout: single -O2 (-std=gnu++11) batch TU; decls
// grouped by cluster in original-TU order below, bodies in VA order
// under per-class headers. Consolidation (2026-12-14, AUTO_FIX;
// decl order completed 2026-12-15): MoreInfo cluster leads the
// body block (4 bodies 0x8ca3c..0x90b0c, all STT_FILE
// moreInfo.cpp, -O2 -std=gnu++11) and its decl block
// (MoreInfoUi/QDialog/MoreInfo + Qt widget stubs) follows the
// common stubs directly. Config/GetConfigFile decls now sit
// after the MoreInfo decl (body-VA order; was between MoreInfoUi
// and MoreInfo), ahead of the UpdateManager/GlobalApplication/
// CameraFacade singletons. No VA, body, or flag moved across
// files.
// STT_FILE provenance (cpp_elf_import.py tus, .symtab/$t ownership):
// MoreInfo x4 -> moreInfo.cpp (../source/UI/moreInfo.cpp per
// `rebrew source units`); Config::initWebConsoleInfo ->
// Config.cpp; UpdateManager::checkUpdateFromUpdateSever ->
// UpdateManager.cpp (../source/common/UpdateManager.cpp);
// GlobalApplication ctor -> GlobalApplication.cpp;
// CameraFacade ctor -> CameraFacade.cpp. The 4 singleton rows
// (Config/UpdateManager/GlobalApplication/CameraFacade) are
// already individually grouped under per-class section headers
// below (MoreInfo cluster first, then the 4 singletons) in VA
// order with shared stubs hoisted once. Consolidation
// 2026-12-15: duplicate QString/QMetaObject include removed
// (included once in common stubs); Config keeps its required
// fwd-decl + single full definition. Cross-file split
// into class-owned
// TUs (moreInfo.cpp etc.) needs `rebrew source rehome`: re-probed
// 2026-12-14 (rebrew 6.154.0) -- rehome dry-run refuses C++
// methods ("does not define <Class>::<method>"; qualified
// `:Class::method` parses as path, short `:method` truncates
// name/symbol) and `source binding rebind` refuses every .cpp
// ("outside the target/shared source discovery roots"; root cause
// per ff_batch7_app.cpp: missing source_ext in project config,
// owned outside this TU). Moving bodies without rebind would
// duplicate ADDRESS annotations and break --all counts. Bodies/
// flags unchanged; do not merge with -O0 ffsdk/OSS TUs.
#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <functional>
#if defined(__cplusplus) && __cplusplus < 201103L
// Bare file-level compiles fall back to project default -O2 (gnu++98),
// where <functional> has no std::function/std::bind. Toml pins this TU
// to -O2 -std=gnu++11 per function (authoritative); this parse-only
// shim (inactive under C++11, cf. ff_batch10_o0_sdk.cpp) lets the TU
// compile standalone without changing gnu++11 codegen or mangled names.
namespace std {
template <typename S> class function;
template <typename R, typename A1>
class function<R(A1)> {
public:
    function();
    template <typename F> function(F);
    R operator()(A1) const;
private:
    void *storage_[2];
};
namespace placeholders {
struct _Placeholder1 {};
static const _Placeholder1 _1 = _Placeholder1();
}
template <typename R, typename C, typename A1>
function<R(const A1 &)> bind(R (C::*mp)(A1), C *obj, placeholders::_Placeholder1 ph);
} // namespace std
#endif

// ============================================================
// Common stubs
// ============================================================

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
}

// Qt::ConnectionType stub only in no-Qt mode; in Qt mode the
// <QtCore/QString> include below pulls qnamespace.h defining it.
#if !(defined(__has_include) && __has_include(<QtCore/QString>))
namespace Qt { enum ConnectionType { AutoConnection = 0 }; }
#else
#include <QtCore/QString>
#include <QtCore/qobjectdefs.h>
#endif
class QObject {
public:
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
    // Real Qt 4.8.6: connect(..., Qt::ConnectionType) UND
    // _ZN7QObject7connectEPKS_PKcS1_S3_N2Qt14ConnectionTypeE
    // (GOT 0x69f5f0, GlobalApplication ctor @0x1a9c76 PLT);
    // nested QObject::ConnectionType (former spelling) mangled to
    // phantom _ZN7QObject7connect...NS_14ConnectionTypeE absent
    // from firmwareExe. Mirrors ff_batch7_extra.cpp. Enum passes
    // as int (default 0=Auto), codegen unchanged.
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        Qt::ConnectionType type = Qt::AutoConnection);
};

class QTimer : public QObject {
public:
    uint8_t pad[0x10];
    QTimer(QObject *parent = 0);
    void setInterval(int msec);
    void start();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QApplication : public QObject {
public:
    QApplication(int &argc, char **argv, int version = 0x040806);
    virtual ~QApplication();
};

// Config is fully defined below beside GetConfigFile (no fwd-decl
// needed: GetConfigFile holds Config* only). Former split
// (fwd here + late singleton-block definition) consolidated
// 2026-12-15; Config body stays VA-ordered after MoreInfo.

// ============================================================
// MoreInfo (moreInfo.cpp cluster)
// ============================================================

// Real Qt 4.8.6 QString when built with the Qt include path; stub
// fallback preserves RELOC matches under the default no-Qt cflags.
// Stub `void *d` matches real QString layout (single Data*, 4B on
// ARM32), so operator+ codegen in on_zStart_clicked is unchanged.
#if defined(__has_include) && __has_include(<QtCore/QString>)
// QString (above) + QMetaObject (qobjectdefs.h above) already
// included in common stubs; do not re-include here. QString alone
// does not declare QMetaObject (WeightAdjust::tr uses it).
#else
class QString;
// Qt 4.8.6 QMetaObject is 16B on ARM32 (qobjectdefs.h: {superdata,
// stringdata, data, extradata}); _ZN12WeightAdjust16staticMetaObjectE
// @0x3e0318 is 16B OBJECT GLOBAL .rodata sec15 (superdata word
// 0x6a14c8=_ZN7QDialog16staticMetaObjectE, stringdata 0x3e0328,
// data 0x3e03dc (rev6, signalCount=0), extradata 0x3e05f0). The
// former memberless stub was 1B, misstating staticMetaObject size
// for WeightAdjust::tr below; only its address is taken, so
// wired-body codegen is unchanged (rebrew test verified).
class QMetaObject {
public:
    enum Call { InvokeMetaMethod = 0 };
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    QString tr(const char *s, const char *c) const;
};
class QString {
public:
    void *d;
    static void *fromAscii_helper(const char *str, int size);
    QString(const char *s) : d(fromAscii_helper(s, -1)) {}
    ~QString();
    static QString fromAscii(const char *str, int size = -1);
    QString &append(const QString &s);
    static QString number(double d, char format, int precision);
    float toFloat() const;
};
#endif

class QWidget : public QObject {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void setVisible(bool visible); // +0x34
    void setStyleSheet(const QString &);
    void close(); // UND _ZN7QWidget5closeEv
    void repaint(); // UND _ZN7QWidget7repaintEv (PLT 0x31d2c)
};

// Stock QDialog: QDialog-derived classes below (_ZTI<cls> base slot
// -> _ZTI7QDialog @0x6a17f0, 12B .bss; e.g. MoreInfo, WaitMovieDialog,
// WeightAdjust). Empty stub adds no data members, so derived member
// offsets (+0x14 ui etc., QWidgetData prefix modelled in owning TUs)
// are unchanged. Defined here, before WaitMovieDialog/MainWindow,
// so both singletons can name their stock bases.
class QDialog : public QWidget {};
class QMainWindow : public QWidget {};

// Stock MoreInfo updateEnvButtonText/updateEnvLockButtonText calls:
// setText via QAbstractButton (UND _ZN15QAbstractButton7setTextERK7QString,
// GOT 0x69fb90, PLT 0x316b0 @0x8ca6e) and setStyleSheet via QWidget
// (UND _ZN7QWidget13setStyleSheetERK7QString, GOT 0x69f388, PLT
// 0x2fe38 @0x8ca92). Qt 4.8.6 declares neither on QPushButton;
// former QPushButton::{setText,setStyleSheet} decls mangled to
// phantoms absent from firmwareExe. Declare on stock bases here;
// call sites unchanged (pointer passed as base*), codegen unchanged.
class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};
class QPushButton : public QAbstractButton {
public:
    using QWidget::setStyleSheet;
};

class QLineEdit {
public:
    QString text() const;
};

class QToolButton : public QWidget {};
class QLabel : public QWidget {
public:
    void setText(const QString &text); // UND _ZN6QLabel7setTextERK7QString
};
class QGroupBox : public QWidget {};
class QTextEdit : public QWidget {};

enum APIType { API_0 = 0, API_1 = 1, API_5 = 5 };

class SerialObject : public QObject { // _ZTI12SerialObject base _ZTI7QObject @0x6a14d8 (include/classes/SerialObject.h); pointer-only use here, mangling unchanged
public:
    void setSaveConfig(bool v);
    // Canonical _ZN12SerialObject13apiClientOpenEv @0xb6750 is void
    // (SerialObject.h/serial_object.cpp: 6B tail thunk to
    // ClientAPI::clientOpen). This TU declares int deliberately:
    // stock on_pidSave_clicked @0x90b66 does `bl apiClientOpen;
    // cmp r0,#0; blt`, i.e. it consumes clientOpen's forwarded r0,
    // so the int spelling is required for exact codegen here.
    int apiClientOpen();
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool a, bool b);
    void homeManager(bool a, bool b, bool c);
    // Stock _ZN12SerialObject19checkLevelPinStatusEv @0xbb9c0 mangles
    // void but returns a value in r0 consumed by on_H1_clicked
    // (`bl checkLevelPinStatus; cbz r0` @0x189982/986; body tail
    // `mov r0,r6; pop {pc}` with r6=countdown 10..0). Declared int
    // here (same pattern as apiClientOpen above) for that caller;
    // mangling still emits the void symbol (return type not mangled).
    int checkLevelPinStatus();
};

// Stock base is QMainWindow: _ZTI10MainWindow @0x3d47fc (12B
// .rodata) base slot -> _ZTI11QMainWindow @0x6a12f8 (12B .bss);
// _ZN10MainWindow16staticMetaObjectE @0x3d2c20 (16B) superdata is
// QMainWindow's; _ZTV10MainWindow 256B is QMainWindow-derived.
// Pointer-only use here (instMainWindow load + non-virtual calls),
// so codegen is unchanged; former baseless stub misstated _ZTI/SMO.
class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow; // _ZN10MainWindow14instMainWindowE @0x6a1878, 4B OBJECT GLOBAL .bss sec26
    bool getHomeCompleted();
    int getWeightValue();
};
// Decl-only (no definition here, as in camera_ui.cpp /
// ff_batch11_*.cpp / main_window.cpp): storage is owned by the
// stock MainWindow TU; defining both singletons here makes GCC
// 4.9.4 fold their addresses into one .LANCHOR pair under Qt
// cflags, coding WeightAdjust::goMove @0x1896e0 loads as
// [anchor,#4]/[anchor] instead of stock movw/movt pairs
// (0x6a1878 / 0x6a1dfc). Pointer-only use here, so no other
// codegen changes.
// Stock base is QDialog: _ZTI15WaitMovieDialog @0x3d8a4c (12B
// .rodata) base slot -> _ZTI7QDialog @0x6a17f0;
// _ZN15WaitMovieDialog16staticMetaObjectE @0x3d89d8 (16B) superdata
// is QDialog's; _ZTV15WaitMovieDialog 264B is QDialog-derived.
// Pointer-only use here (close() is the inherited non-virtual
// _ZN7QWidget5closeEv), so codegen is unchanged; former QWidget
// base misstated _ZTI/SMO (all other TUs spell QDialog).
class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog; // _ZN15WaitMovieDialog19instWaitMovieDialogE @0x6a1dfc, 4B OBJECT GLOBAL .bss sec26
};

// _Z15ParseXYZEFField7QStringS_ (free helper; name len 15)
QString ParseXYZEFField(QString str, QString field);

struct MoreInfoUi {
    // Canonical per ff_batch11_moreinfo.cpp Ui::MoreInfo, verified
    // against Ui_MoreInfo::setupUi @0x950e8 (objectName strings):
    // +0x48..+0x17f/+0x184..+0x1af pads replaced by named pointer
    // slots (all 4B; offsets of switchEnv/envLock/z_val/pidSave
    // unchanged). Types follow setupUi ctor PLTs (0x322c8 QPushButton,
    // 0x2efc8 QToolButton, 0x2f01c QLineEdit, 0x30cd8 QLabel,
    // 0x313e8 QWidget, 0x2ece4 QGroupBox, 0x2f52c QTextEdit).
    // +0x00..+0x3f slots (tabWidget..pid) keep pad0: outside this
    // TU's used range and canonical TU spells them identically.
    uint8_t pad0[0x40];
    QPushButton *switchEnv; // +0x40 "switchEnv" (updateEnvButtonText setText/setStyleSheet)
    QPushButton *envLock;   // +0x44 "envLock" (updateEnvLockButtonText)
    QPushButton *zOffset;   // +0x48 "zOffset"
    QPushButton *setOffset; // +0x4c "setOffset"
    QPushButton *offset1;   // +0x50 "offset1"
    QPushButton *offset2;   // +0x54 "offset2"
    QPushButton *offset3;   // +0x58 "offset3"
    QGroupBox *box_extruderTest_2; // +0x5c "box_extruderTest_2"
    QToolButton *h_nozzle_start; // +0x60 "h_nozzle_start"
    QLineEdit *h_nozzle_t;    // +0x64 "h_nozzle_value"
    QToolButton *h_nozzle_dec_t; // +0x68 "h_nozzle_dec_t"
    QToolButton *h_nozzle_inc_t; // +0x6c "h_nozzle_inc_t"
    QToolButton *h_nozzle_stop; // +0x70 "h_nozzle_stop"
    QWidget *manual;          // +0x74 "manual"
    QPushButton *btn0;        // +0x78 "btn0"
    QPushButton *btn1;        // +0x7c "btn1"
    QPushButton *btn3;        // +0x80 "btn3"
    QPushButton *btn2;        // +0x84 "btn2"
    QPushButton *btn5;        // +0x88 "btn5"
    QPushButton *btn4;        // +0x8c "btn4"
    QPushButton *btnPoint;    // +0x90 "btnPoint"
    QPushButton *btn8;        // +0x94 "btn8"
    QPushButton *btn7;        // +0x98 "btn7"
    QPushButton *btn6;        // +0x9c "btn6"
    QPushButton *btn9;        // +0xa0 "btn9"
    QLineEdit *lineEdit;      // +0xa4 "cmdlineEdit"
    QLabel *cmdLabel;         // +0xa8 "cmdLabel"
    QTextEdit *textEdit2;     // +0xac "textEditManual"
    QPushButton *remove;      // +0xb0 "remove"
    QPushButton *negative;    // +0xb4 "negative"
    QPushButton *send;        // +0xb8 "send"
    QPushButton *btnSpace;    // +0xbc "btnSpace"
    QPushButton *btnE;        // +0xc0 "btnE"
    QPushButton *btnF;        // +0xc4 "btnF"
    QPushButton *btnM;        // +0xc8 "btnM"
    QPushButton *btnG;        // +0xcc "btnG"
    QPushButton *btnS;        // +0xd0 "btnS"
    QPushButton *btnT;        // +0xd4 "btnT"
    QPushButton *btnY;        // +0xd8 "btnY"
    QPushButton *btnX;        // +0xdc "btnX"
    QPushButton *btnZ;        // +0xe0 "btnZ"
    QWidget *test;            // +0xe4 "test"
    QGroupBox *box_platformTest; // +0xe8 "box_platformTest"
    QLabel *bed_tip;          // +0xec "bed_tip"
    QToolButton *bed_start;   // +0xf0 "bed_start"
    QLabel *bed_count;        // +0xf4 "bed_count"
    QToolButton *bed_stop;    // +0xf8 "bed_stop"
    QToolButton *bed_dec;     // +0xfc "bed_dec"
    QToolButton *bed_inc;     // +0x100 "bed_inc"
    QLineEdit *bed_val;       // +0x104 "bed_value"
    QLineEdit *bed_t;         // +0x108 "bed_value_t"
    QToolButton *bed_dec_t;   // +0x10c "bed_dec_t"
    QToolButton *bed_inc_t;   // +0x110 "bed_inc_t"
    QGroupBox *box_extruderTest; // +0x114 "box_extruderTest"
    QLabel *nozzle_tip;       // +0x118 "nozzle_tip"
    QToolButton *nozzle_start; // +0x11c "nozzle_start"
    QLabel *nozzle_count;     // +0x120 "nozzle_count"
    QToolButton *nozzle_stop; // +0x124 "nozzle_stop"
    QToolButton *nozzle_dec;  // +0x128 "nozzle_dec"
    QToolButton *nozzle_inc;  // +0x12c "nozzle_inc"
    QLineEdit *nozzle_val;    // +0x130 "nozzle_value"
    QLineEdit *nozzle_t;      // +0x134 "nozzle_value_t"
    QToolButton *nozzle_dec_t; // +0x138 "nozzle_dec_t"
    QToolButton *nozzle_inc_t; // +0x13c "nozzle_inc_t"
    QLabel *tempLabel;        // +0x140 "temperature"
    QGroupBox *box_changeCfg; // +0x144 "box_changeCfg"
    QPushButton *getCfg;      // +0x148 "getCfg"
    QPushButton *putCfg;      // +0x14c "putCfg"
    QGroupBox *box_XYTest;    // +0x150 "box_XYTest"
    QPushButton *xyStart;     // +0x154 "xyStart"
    QLabel *xyTip;            // +0x158 "xyTip"
    QLabel *xyCount;          // +0x15c "xyCount"
    QLineEdit *xy_val;        // +0x160 "xyValue"
    QToolButton *xyDec;       // +0x164 "xyDec"
    QToolButton *xyInc;       // +0x168 "xyInc"
    QPushButton *xyStop;      // +0x16c "xyStop"
    QGroupBox *box_ZTest;     // +0x170 "box_ZTest"
    QPushButton *zStart;      // +0x174 "zStart"
    QLabel *zTip;             // +0x178 "zTip"
    QLabel *zCount;           // +0x17c "zCount"
    QLineEdit *z_val;         // +0x180 "zValue" (on_zStart_clicked text())
    QToolButton *zDec;        // +0x184 "zDec"
    QToolButton *zInc;        // +0x188 "zInc"
    QPushButton *zStop;       // +0x18c "zStop"
    QGroupBox *box_filterFan; // +0x190 "box_filterFan"
    QPushButton *internelFan; // +0x194 "internelFan"
    QPushButton *external;    // +0x198 "external"
    QLineEdit *filter_val;    // +0x19c "filter_value"
    QToolButton *filter_inc;  // +0x1a0 "filter_inc"
    QToolButton *filter_dec;  // +0x1a4 "filter_dec"
    QGroupBox *box_PID;       // +0x1a8 "box_PID"
    QPushButton *pidStart;    // +0x1ac "pidStart"
    QPushButton *pidSave;     // +0x1b0 "pidSave" (on_pidSave_clicked setVisible)
};

// Stock base is QDialog: _ZTI8MoreInfo @0x3d727c (12B, .rodata sec15)
// bases to _ZTI7QDialog @0x6a17f0; _ZN8MoreInfo16staticMetaObjectE
// @0x3d6218 (16B) superdata is QDialog's (cf. canonical
// ff_batch11_moreinfo.cpp). Empty stub adds no data members, so
// MoreInfo member offsets below (ui +0x14, m_serial +0x18) are unchanged.
// (QDialog stub now defined above beside QWidget, before
// WaitMovieDialog; not redefined here.)
class MoreInfo : public QDialog {
public:
    uint8_t pad0[0x0c];
    MoreInfoUi *ui;         // +0x14
    SerialObject *m_serial; // +0x18
    // +0x1c chamber-fan toggle: on_chamberFan_clicked ldrb/strb
    // [r0,#0x1c] paired with SET_FAN_SPEED FAN=chamber_fan strings;
    // ctor strb 1 @0x92f5c (ff_batch11_moreinfo.cpp canonical).
    bool m_chamberFanOn;    // +0x1c
    // Canonical bool block (ff_batch11_moreinfo.cpp/ff_batch10_ui_core.cpp
    // MoreInfo; offsets agree across TUs):
    bool m_extruderHeaterFanOff; // +0x1d
    bool m_testPin;              // +0x1e
    bool m_filter0Fan;           // +0x1f
    bool m_filter1Fan;           // +0x20
    bool m_pcbFanOn;             // +0x21
    bool m_field22;              // +0x22 (ctor strb 0 @0x92f6a; unnamed)
    bool m_xyStop;               // +0x23
    bool m_zStop;                // +0x24 (flashforge_ui.cpp MoreInfo::m_zStop)
    uint8_t pad_25[3];           // +0x25..+0x27 (tail pad before m_servoAngle)
    int m_servoAngle;            // +0x28 (on_servo_clicked; ff_batch11_moreinfo.cpp)

    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void on_pidSave_clicked();
    void on_zStart_clicked();
};

// --- Config (Config.cpp decl; GetConfigFile/MoreInfo cluster) ---
// Consolidated 2026-12-15 (AUTO_FIX): full Config decl beside its
// GetConfigFile holder (pointer member needs no complete type, but
// the split fwd+late-def was fragmentation); ffsdk::Mutex/<string>
// precede it. Decl block now sits after the MoreInfo decl, matching
// body VA order (MoreInfo bodies @0x8ca3c.. lead, Config body
// @0xec878 follows); MoreInfo decl needs no Config type (bodies use
// getConfigFile()->configFile()). No VA/body/flag moved.
class Config {
public:
    // Head/tail typed per canonical ff_batch8_config_set.cpp Config
    // (Json::Value m_root +0x00 .. m_cloudSliceProgressDialogClosed
    // +0x2ec, raw[0x2f0] .. +0x2ef, then ffsdk::Mutex m_mutex
    // +0x2f0, sizeof 0x308). Stock evidence: getInstance @0xf74ea
    // `movw #776` (0x308) for `new Config`; getManualEnvLock
    // @0xecb86 locks mutex at this+0x2f0. This TU only calls Config methods through
    // GetConfigFile::configFile(), so the verified +0x1e0 block map
    // from initWebConsoleInfo @0xec878 is recorded here without
    // respelling members (respelling is codegen-neutral but churns
    // every Config-using TU; canonical spelling lives in
    // ff_batch8_config_set.cpp):
    //   +0x1e0/+0x1e4/+0x1e8 std::string ("Nozzle 0-280" 16B /
    //     "Bed 0-100" 13B / "50-300 microns" 14B assigns @0xec88a-8b8)
    //   +0x1ec..+0x204 int[7] zeroed (@0xec8c0-ec8dc)
    //   +0x208 int zeroed (@0xec918), +0x20c/+0x210/+0x214 std::string
    //     ("success") @0xec8e8-ec8f8, +0x218 int =200 (@0xec902),
    //     +0x21c std::string ("idle") @0xec910, +0x220 int zeroed
    //     (@0xec91c), +0x224 std::string @0xec92e
    // No .symtab getter/setter names these slots (web-console
    // user/pass are at +0x1bc/+0x1c0 per getWebConsoleUser
    // @0xeee08 add.w #444); members below use offset names only.
    // Typed members replace the former raw+offset reinterpret_cast
    // punning in initWebConsoleInfo (byte-identical codegen verified).
    uint8_t raw[0x1e0];
    std::string m_info_str_1e0; // +0x1e0
    std::string m_info_str_1e4; // +0x1e4
    std::string m_info_str_1e8; // +0x1e8
    int m_info_int_1ec[7]; // +0x1ec..+0x204
    int m_info_int_208; // +0x208
    std::string m_info_str_20c; // +0x20c
    std::string m_info_str_210; // +0x210
    std::string m_info_str_214; // +0x214
    int m_info_int_218; // +0x218
    std::string m_info_str_21c; // +0x21c
    int m_info_int_220; // +0x220
    std::string m_info_str_224; // +0x224
    uint8_t raw2[0x2f0 - 0x228];
    ffsdk::Mutex m_mutex; // +0x2f0 (sizeof(Config)==0x308, see above)
    void initWebConsoleInfo();
    bool getUpdateTestEnv();
    bool getManualEnvLock(); // _ZN6Config16getManualEnvLockEv @0x000ecb84 (no getEnvLock symbol)
    bool getCameraVideoStatus();
    void setCameraVideoStatus(bool v);
};

class GetConfigFile {
public:
    // Canonical layout (ff_batch7_extra.cpp): sole member Config* m_cfg;
    // configFile() @0xf8374 is `ldr r0,[r0,#0]; bx lr`. Memberless stub
    // here was 1B vs stock 4B (pointer-only use, no codegen change).
    Config *m_cfg;
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

// --- WeightAdjust (weightAdjust.cpp cluster) ---
// _ZTI12WeightAdjust @0x3e04dc base _ZTI7QDialog @0x6a17f0;
// staticMetaObject @0x3e0318 superdata QDialog. Layout per
// include/classes/WeightAdjust.h (ctor @0x18a798: ui +0x14,
// m_serial +0x18, m_zPosition +0x1c, timer +0x20, sizeof 0x24). This TU
// spells only the members its bodies touch; QDialog stub above
// adds no data members, so offsets match MoreInfo's spelling.
// Ui::WeightAdjust slots per Ui_WeightAdjust::setupUi @0x18ab4c
// (objdump-verified stores [r4,#off] + fromAscii objectNames:
// +0x00 "widget", +0x04 "close", +0x08 "label", +0x0c "H1",
// +0x10 "H2S500", +0x14 "H3S200", +0x18 "moveUp", +0x1c "moveDown",
// +0x20 "Point", +0x24 "labelM114"). getWeightValue @0x18987c
// ldr [ui,#8]; goMove @0x189756 ldr [ui,#36] -- both
// QLabel::setText @0x300f8 targets. Remaining slots spelled
// typed (widget/close/H1/H2S500/H3S200/moveUp/moveDown/Point)
// per setupUi above; offsets/size unchanged, m_timer+0x20
// added (sizeof 0x24 per WeightAdjust.h, stub-QDialog head
// pads it implicitly: pad0 0x0c + ui/serial/z/timer = 0x24).
struct WeightAdjustUi {
    // Canonical Ui::WeightAdjust (include/classes/WeightAdjust.h,
    // Ui_WeightAdjust::setupUi @0x18ab4c objdump-verified): all
    // 4B pointer slots; former pad0/pad_c hid widget..Point.
    QWidget *widget;        // +0x00 "widget"
    QPushButton *close;     // +0x04 "close"
    QLabel *label;          // +0x08 "label" (getWeightValue setText)
    QPushButton *H1;        // +0x0c "H1"
    QPushButton *H2S500;    // +0x10 "H2S500"
    QPushButton *H3S200;    // +0x14 "H3S200"
    QPushButton *moveUp;    // +0x18 "moveUp"
    QPushButton *moveDown;  // +0x1c "moveDown"
    QPushButton *Point;     // +0x20 "Point"
    QLabel *labelM114;      // +0x24 "labelM114" (goMove/on_Point setText)
};

class WeightAdjust : public QDialog {
public:
    uint8_t pad0[0x0c];
    WeightAdjustUi *ui;     // +0x14
    SerialObject *m_serial; // +0x18
    float m_zPosition;      // +0x1c (goMove/on_Point store parsed Z: toFloat bits)
    QTimer *m_timer;        // +0x20 (WeightAdjust.h canonical; ctor new/connect/start, no body here touches it)
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN12WeightAdjust25staticMetaObjectExtraDataE @0x3e05f0 8B .rodata sec15 {0,qt_static_metacall@0x26d2c5} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)

    // Q_OBJECT tr spelling (_ZN12WeightAdjust16staticMetaObjectE
    // @0x3e0318 passed as r1 to QMetaObject::tr, PLT 0x303f4).
    static QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    void goMove();
    void getWeightValue();
    void on_H1_clicked();
    void on_H2S500_clicked();
    void on_H3S200_clicked();
    void on_Point_clicked();
};

// QLabel::setText UND _ZN6QLabel7setTextERK7QString (PLT 0x300f8).

// ConfirmDialog cluster (on_H1_clicked @0x189978): stock
// _ZN13ConfirmDialog17instConfirmDialogE @0x6a1de0, ctor
// _ZN13ConfirmDialogC1E9Icon_Type7QStringS1_P7QWidget @0xd06ac,
// setLabelText _ZN13ConfirmDialog12setLabelTextE9Icon_Type7QString
// @0xd0294. Icon_Type_1=1 passed as r1=1 @0x1899ce/9f4.
// show() virt slot +0x34 via QWidget stub.
enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };
namespace Ui { struct ConfirmDialog; }
class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog; // @0x6a1de0
    Ui::ConfirmDialog *ui; // +0x14 (never dereferenced here)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static QString tr(const char *s, const char *c = 0);
};

class QCoreApplication : public QObject {
public:
    static void processEvents(int flags = 0);
};

// ============================================================
// Singleton declarations (UpdateManager.cpp / GlobalApplication.cpp /
// CameraFacade.cpp clusters; Config decl consolidated above beside
// GetConfigFile. Bodies below in VA order after the MoreInfo cluster.
// MoreInfo bodies call Config getters via getConfigFile()->configFile().)
// ============================================================

// --- UpdateManager (UpdateManager.cpp) ---
namespace ffupserver {
struct CheckParam {
    uint8_t pad[0x3c];
};
struct PackageUpdateInfo {
    uint8_t pad[0x18]; // canonical ff_batch10_o0_sdk2.cpp PackageUpdateInfo (0x18)
};
class UpdateServer {
public:
    int checkUpdate(const CheckParam &param, const std::function<void(const PackageUpdateInfo &)> &cb);
};
}

// _ZTI13UpdateManager @0x3de018 base=_ZTI7QObject (0x6a14d8);
// _ZTV13UpdateManager @0x3de028 slots meta/cast/call/D1/D0 (slot3
// raw word names D1; D2 is the same-VA alias @0x1553dd);
// ctor @0x155a89 calls QObjectC2. QObject layout (vptr+0, d_ptr+4)
// occupies head of pad0; member offsets unchanged.
// Field names/types canonical per mqtt_update_mgr.cpp UpdateManager:
// +0x6c is update_firmware_process m_process (set/getCurrentFirmware-
// UpdateProcess lock m_processMutex at +0x70 @0x152d68/0x152d84),
// +0x88..+0xd7 are m_progressMutex/+0xa0 m_checkMutex/+0xb8
// m_infoMutex (pthread_mutex_t 0x18 each), +0xd0 m_checkTid,
// +0xd4 m_checkStatus, +0xd5 m_stopFlag, +0xd8 m_progress (int),
// +0xdc is ffupserver::UpdateServer m_updateServer. +0x30 CheckParam
// slot has no named accessor in canonical TU (m_pkgUpdateInfo +0x14
// there is a different member); kept.
enum update_firmware_process { UPDATE_IDLE = 0 };
class UpdateManager : public QObject {
public:
    uint8_t pad0[0x30 - 8];
    ffupserver::CheckParam m_checkParam; // +0x30
    update_firmware_process m_process;   // +0x6c (mqtt_update_mgr.cpp m_process)
    pthread_mutex_t m_processMutex;      // +0x70 (24B -> +0x88; mqtt_update_mgr.cpp)
    pthread_mutex_t m_progressMutex;     // +0x88 (24B -> +0xa0; mqtt_update_mgr.cpp)
    pthread_mutex_t m_checkMutex;        // +0xa0 (24B -> +0xb8; mqtt_update_mgr.cpp)
    pthread_mutex_t m_infoMutex;         // +0xb8 (24B -> +0xd0; mqtt_update_mgr.cpp)
    pthread_t m_checkTid;                // +0xd0 (mqtt_update_mgr.cpp)
    bool m_checkStatus;                  // +0xd4 (mqtt_update_mgr.cpp)
    bool m_stopFlag;                     // +0xd5 (mqtt_update_mgr.cpp)
    uint8_t pad_d6[0x02];                // +0xd6..+0xd7 (mqtt_update_mgr.cpp)
    int m_progress;                      // +0xd8 (mqtt_update_mgr.cpp)
    ffupserver::UpdateServer m_updateServer; // +0xdc (mqtt_update_mgr.cpp m_updateServer)

    // Stock callback is checkCB(PackageUpdateInfo) by value
    // (_ZN13UpdateManager7checkCBEN10ffupserver17PackageUpdateInfoE
    // @0x158088); std::bind handler @0x15a6b0 is _Mem_fn<void
    // (UpdateManager::*)(PackageUpdateInfo)>. Former
    // onCheckUpdateCallback(const PackageUpdateInfo&) mangled to a
    // phantom absent from firmwareExe .symtab.
    void checkCB(ffupserver::PackageUpdateInfo info);
    int checkUpdateFromUpdateSever();
};

// --- GlobalApplication (GlobalApplication.cpp) ---
class GlobalApplication : public QApplication {
public:
    // QApplication stub above is empty (QObject 8B); m_timer at +0x08
    // proves the +0x04 slot is inherited d_ptr (sibling TUs spell it
    // m_dptr) -- not a new member: adding one shifts m_mutex to +0x10
    // and breaks ctor @0x1a9c20 (verified). Keep offsets only.
    QTimer *m_timer;        // +0x08 (new QTimer(0) in ctor below)
    ffsdk::Mutex m_mutex;   // +0x0c

    GlobalApplication(int &argc, char **argv);
    virtual ~GlobalApplication();
};

// --- CameraFacade (CameraFacade.cpp) ---
class CameraControl : public QObject { // _ZTI13CameraControl @0x3e5dd4 base _ZTI7QObject @0x6a14d8 (include/classes/CameraControl.h; camera_ui.cpp canonical layout tail)
public:
    uint8_t pad[0xc8 - sizeof(QObject)]; // stub QObject here is 8B (vptr+d_ptr); sizeof kept 0xc8
    CameraControl();
};

class CameraFacade : public QObject {
public:
    // Canonical member map per ff_batch8_singletons.cpp (stock ctor
    // @0x230e60 six Mutex ctors + D1; names from camera_ui.cpp
    // accessors plus locker sites in this file's sibling TU):
    // m_shotMutex +0x38 (MutexLocker(&this+0x38) @0x231f1e in
    // doShotPicture @0x231f18), m_shotThreadMutex +0x80 (MutexLocker
    // @0x231a0e in startShotPictureThread @0x231a08, then ldrb +0x9b
    // @0x231a18), m_shotThreadStarted +0x9b. +0x08/+0x50 have no
    // locker in any CameraFacade method; kept as pads, not renames.
    ffsdk::Mutex m_mutex0;      // +0x08 (unnamed Mutex slot; canonical camera_ui.cpp m_mutex0)
    ffsdk::Mutex m_openMutex;   // +0x20 (camera_ui.cpp openCamera)
    ffsdk::Mutex m_shotMutex;   // +0x38 (doShotPicture locker @0x231f1e)
    ffsdk::Mutex m_mutex3;      // +0x50 (unnamed Mutex slot; canonical camera_ui.cpp m_mutex3)
    ffsdk::Mutex m_runningMutex; // +0x68 (camera_ui.cpp set/getCameraRunning)
    ffsdk::Mutex m_shotThreadMutex; // +0x80 (startShotPictureThread @0x231a0e)
    bool m_cameraRunning;   // +0x98 (camera_ui.cpp m_cameraRunning)
    uint8_t pad_99[0x02];
    bool m_shotThreadStarted;          // +0x9b (checked @0x231a18, ctor-cleared)
    CameraControl *m_control; // +0x9c (camera_ui.cpp m_control)

    CameraFacade();
    virtual ~CameraFacade();
    bool getCameraRunning();
};

// ============================================================
// Bodies in VA order (one block per class cluster)
// ============================================================

// --- MoreInfo (moreInfo.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0008ca3c
// SYMBOL: _ZN8MoreInfo19updateEnvButtonTextEv
void MoreInfo::updateEnvButtonText()
{
    // .rodata @0x3a50f0/@0x3a513c text, @0x3a50fc/@0x3a4a54 styles (0x8ca3c).
    if (getConfigFile()->configFile()->getUpdateTestEnv()) {
        ui->switchEnv->setText("ENV: TEST");
        ui->switchEnv->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->switchEnv->setText("ENV: RELEASE");
        ui->switchEnv->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// ADDRESS: FIRMWAREEXE 0x0008cb00
// SYMBOL: _ZN8MoreInfo23updateEnvLockButtonTextEv
void MoreInfo::updateEnvLockButtonText()
{
    // .rodata @0x3a514c/@0x3a5158 text, @0x3a50fc/@0x3a4a54 styles (0x8cb00).
    if (getConfigFile()->configFile()->getManualEnvLock()) {
        ui->envLock->setText("LOCK: ON");
        ui->envLock->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->envLock->setText("LOCK: OFF");
        ui->envLock->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// Stub-mode only: real QtCore/QString declares both operator+
// overloads (qstring.h), so defining them here breaks Qt-mode
// builds. In stub mode helpers inline into callers either way
// (QString+QString used by getWeightValue @0x189850).
#if !(defined(__has_include) && __has_include(<QtCore/QString>))
static inline QString operator+(const char *s1, const QString &s2)
{
    QString t = QString::fromAscii(s1, -1);
    t.append(s2);
    return t;
}
static inline QString operator+(const QString &s1, const QString &s2)
{
    QString t = s1;
    t.append(s2);
    return t;
}
#endif

// ADDRESS: FIRMWAREEXE 0x0008f798
// SYMBOL: _ZN8MoreInfo17on_zStart_clickedEv
void MoreInfo::on_zStart_clicked()
{
    m_zStop = false;
    // .rodata @0x3a53f8/@0x3a5400 prefixes, @0x3a540c slot (0x8f798).
    m_serial->sendGcodeCmd("G1 Z0 F" + ui->z_val->text(), true, API_0, false, false);
    m_serial->sendGcodeCmd("G1 Z220 F" + ui->z_val->text(), true, API_0, false, false);
    QTimer::singleShot(1000, this, "1slot_zTest()");
}

// ADDRESS: FIRMWAREEXE 0x00090b0c
// SYMBOL: _ZN8MoreInfo18on_pidSave_clickedEv
void MoreInfo::on_pidSave_clicked()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, API_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, API_1, false, false);
    m_serial->setSaveConfig(false);
    ui->pidSave->setVisible(false);
    sync();
}


// --- Config ---
// ADDRESS: FIRMWAREEXE 0x000ec878
// SYMBOL: _ZN6Config18initWebConsoleInfoEv
void Config::initWebConsoleInfo()
{
    // .rodata @0x3ad734/0x3ad744/0x3ad754 (verified in firmwareExe).
    // Pre-C++11 std::string is a single pointer (4B on ARM32): the
    // 0x1e0/0x1e4/0x1e8 slots are consecutive string members, packed
    // at 4B stride -- not a single string with subfield offsets.
    m_info_str_1e0.assign("50-300 microns", 14);
    m_info_str_1e4.assign("Bed 0-100 \xe2\x84\x83", 13);
    m_info_str_1e8.assign("Nozzle 0-280 \xe2\x84\x83", 16);
    m_info_int_1ec[0] = 0;
    m_info_int_1ec[1] = 0;
    m_info_int_1ec[2] = 0;
    m_info_int_1ec[3] = 0;
    m_info_int_1ec[4] = 0;
    m_info_int_1ec[5] = 0;
    m_info_int_1ec[6] = 0;
    m_info_str_20c.assign("", 0);
    m_info_str_210.assign("", 0);
    m_info_str_214.assign("", 0);
    m_info_int_218 = 200;
    // .rodata @0x3ad768: \"idle\\0\\0\\0\\0general\"; n=7 reads \"idle\\0\\0\\0\" (0xec910).
    m_info_str_21c.assign("idle\0\0\0general\0flashcloud", 7);
    m_info_int_208 = 0;
    m_info_int_220 = 0;
    m_info_str_224.assign("1234", 4);
}

// --- UpdateManager (UpdateManager.cpp) ---
// ADDRESS: FIRMWAREEXE 0x00152de0
// SYMBOL: _ZN13UpdateManager26checkUpdateFromUpdateSeverEv
int UpdateManager::checkUpdateFromUpdateSever()
{
    pthread_mutex_lock(&m_processMutex);
    m_process = UPDATE_IDLE;
    pthread_mutex_unlock(&m_processMutex);
    int ret = m_updateServer.checkUpdate(
        m_checkParam,
        std::bind(&UpdateManager::checkCB, this, std::placeholders::_1));
    if (ret != 0) {
        printf("checkUpdate error: %d\n", ret);
    }
    return ret;
}

// --- WeightAdjust (weightAdjust.cpp cluster, VA order) ---
// 4 bodies RELOC under Qt-include cflags; getWeightValue/
// on_H1_clicked SIZE_MISMATCH under both flag sets (re-probed
// 2026-12-15, --va/--size override, --no-promote; toml rows now
// bind all 6 with Qt cflags below):
// on_H2S500/on_H3S200 324B RELOC, on_Point 512B RELOC, goMove 366B
// RELOC 366/366B with -O2 -std=gnu++11 -ffunction-sections
// -I../../build/upstream-libs/qt-4.8.6/include{,/Qt{Core,Gui,
// Network}} (qobjectdefs.h now included in-TU for QMetaObject;
// without it Qt-mode compile fails at WeightAdjust::tr). goMove was NEAR_MATCHING 346/366B while the
// MainWindow/WaitMovieDialog singletons were defined in this TU
// (.LANCHOR pair); decl-only singletons above restore stock
// movw/movt pairs. Under this TU's bound stub-QString flags the
// 8 bound rows RELOC and the 4 RELOC WeightAdjust rows above
// also RELOC; getWeightValue (0x189850, stock 292B, candidate
// 230B) and on_H1_clicked (0x189978, stock 368B, candidate 264B)
// SIZE_MISMATCH under both flag sets -- named-temp/cache variants
// probed 2026-12-15 all stay SIZE_MISMATCH (see per-body notes).
// Do not merge with -O0 ffsdk TUs. Remaining
// weightAdjust.cpp rows (on_moveUp/Down, dtor/ctor/setupUi)
// stay in skeletons/weightAdjust.cpp. getWeightValue
// @0x189850 + on_H1_clicked @0x189978 added 2026-12-15 below
// (VA-ordered between goMove and on_H2S500).
// ADDRESS: FIRMWAREEXE 0x001896e0
// SYMBOL: _ZN12WeightAdjust6goMoveEv
void WeightAdjust::goMove()
{
    if (!MainWindow::instMainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    // .rodata @0x3a3164 "M114", @0x3b4a4c "Z:" (verified).
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    ui->labelM114->setText(resp);
    m_zPosition = ParseXYZEFField(resp, "Z:").toFloat();
}

// UNPROMOTED: former SIZE_MISMATCH for FIRMWAREEXE 0x00189850 (promoted in weight_adjust_w12.cpp)
void WeightAdjust::getWeightValue()
{
    // Stock: MainWindow::instMainWindow->getWeightValue() (bl
    // 0x4513c, @0x189860), int in r4; WeightAdjust::tr("Weight: ")
    // @0x3baf94, QString::number((double)v,'f',1) (PLT 0x3256c
    // @0x1898b2: stmia {r4=0x66='f', r6=1}), operator+(tr,number)
    // (copy-ctor ref-inc @0x1898a6 + append PLT 0x3185c @0x1898cc),
    // label->setText(result) (PLT 0x300f8 @0x1898dc). Candidate
    // 230/292B under both flag sets (stock is 292B, 97 insns;
    // candidate 79 insns): stock materializes a default QString()
    // temp (shared_null ref-inc @0x18987c) between tr() and
    // number() whose dtor runs after setText (@0x1898c8 block);
    // GCC folds it. Named-result/append/two-temp variants probed
    // 2026-12-15 stay SIZE_MISMATCH — near-miss lane item.
    int v = MainWindow::instMainWindow->getWeightValue();
    ui->label->setText(tr("Weight: ") + QString::number((double)v, 'f', 1));
}

// UNPROMOTED: FIRMWAREEXE 0x00189978 (superseded by weightadj_h1_w62.cpp Wave 62 RELOC match)
// UNPROMOTED_SYMBOL: _ZN12WeightAdjust13on_H1_clickedEv
void WeightAdjust::on_H1_clicked()
{
    // Stock: checkLevelPinStatus consumed in r0 (cbz @0x189986);
    // nonzero -> return. Else ConfirmDialog branch on
    // instConfirmDialog @0x6a1de0: setLabelText(1,tr(...)) or
    // new ConfirmDialog(1,tr("Level probe..."),tr("Ok"),0);
    // then show() via vtbl+0x34, repaint(), processEvents(0).
    // Candidate 264/368B under both flag sets (stock is 368B,
    // 127 insns; candidate 94 insns): stock loads
    // instConfirmDialog into r5 and keeps tr() temp in sp+0xc
    // across setLabelText (copy @0x18998c + ref-inc) with
    // early-return prologue; candidate defers load to r4.
    // Named-msg/cache-inst/negated variants probed 2026-12-15
    // stay SIZE_MISMATCH — near-miss lane item.
    if (m_serial->checkLevelPinStatus())
        return;
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            Icon_Type_1,
            ConfirmDialog::tr("Level probe can not clear.\nPlease check the level probe."),
            ConfirmDialog::tr("Ok"), 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(
            Icon_Type_1,
            ConfirmDialog::tr("Level probe can not clear.\nPlease check the level probe."));
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
    repaint();
    QCoreApplication::processEvents(0);
}

// ADDRESS: FIRMWAREEXE 0x00189ae8
// SYMBOL: _ZN12WeightAdjust17on_H2S500_clickedEv
void WeightAdjust::on_H2S500_clicked()
{
    // .rodata @0x3bafa0/@0x3bafc0 (verified in firmwareExe).
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h2 VALUE=1", true, API_0, false, false);
    sleep(1);
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h2 VALUE=0", true, API_0, false, false);
    sleep(1);
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h2 VALUE=1", true, API_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x00189c2c
// SYMBOL: _ZN12WeightAdjust17on_H3S200_clickedEv
void WeightAdjust::on_H3S200_clicked()
{
    // .rodata @0x3bafe0/@0x3bb000 (verified in firmwareExe).
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h3 VALUE=1", true, API_0, false, false);
    sleep(1);
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h3 VALUE=0", true, API_0, false, false);
    sleep(1);
    m_serial->sendGcodeCmd("SET_PIN PIN=level_h3 VALUE=1", true, API_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x0018a098
// SYMBOL: _ZN12WeightAdjust16on_Point_clickedEv
void WeightAdjust::on_Point_clicked()
{
    // .rodata @0x3a3388 "G1 Z5 F3000", @0x3a3394 "M400",
    // @0x3a3164 "M114", @0x3b4a4c "Z:" (verified).
    m_serial->sendGcodeCmd("G1 Z5 F3000", true, API_0, false, false);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    QString resp = m_serial->sendGcodeCmd("M114", true, API_0, false, false);
    ui->labelM114->setText(resp);
    m_zPosition = ParseXYZEFField(resp, "Z:").toFloat();
}

// --- GlobalApplication (GlobalApplication.cpp) ---

// ADDRESS: FIRMWAREEXE 0x001a9c20
// SYMBOL: _ZN17GlobalApplicationC1ERiPPc
GlobalApplication::GlobalApplication(int &argc, char **argv)
    : QApplication(argc, argv, 0x01040806), m_mutex()
{
    m_timer = new QTimer(0);
    m_timer->setInterval(900000);
    // .rodata @0x39a678/@0x3bfa64 (0x1a9c20); no slot_timeout symbol exists.
    QObject::connect(m_timer, "2timeout()", this, "1onTimeOut()", Qt::AutoConnection);
    m_timer->start();
}

// --- CameraFacade (CameraFacade.cpp) ---
// ADDRESS: FIRMWAREEXE 0x00230e60
// SYMBOL: _ZN12CameraFacadeC1Ev
CameraFacade::CameraFacade()
    : QObject(0), m_mutex0(), m_openMutex(), m_shotMutex(), m_mutex3(), m_runningMutex(), m_shotThreadMutex()
{
    m_shotThreadStarted = false;
    m_control = new CameraControl();
    m_runningMutex.lock();
    m_cameraRunning = false;
    m_runningMutex.unlock();
}
