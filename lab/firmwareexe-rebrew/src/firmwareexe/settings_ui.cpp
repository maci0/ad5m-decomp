#include <stdint.h>
#include <stddef.h>
#include <memory>
// Real Qt 4.8.6 atomic header when the staged include path is
// present (recorded Settings verification cflags carry it);
// bare -O2 rows (CustomTemp) fall back to the TU-local asm loop
// below, byte-identical to qatomic_armv6.h (no dmb, add.w/teq.w;
// __sync/__atomic emit dmb+narrow forms, absent in target).
#if defined(__has_include) && __has_include(<QtCore/QBasicAtomicInt>)
#include <QtCore/QBasicAtomicInt>
#define SETTINGS_QT_ATOMIC 1
#else
#define SETTINGS_QT_ATOMIC 0
#endif

// Settings TU (settings.cpp + moc_settings.cpp consolidated): body slots
// at 0x00075xxx-0x0007bxxx followed by moc-generated meta-object methods
// (signals/qt_metacall) at 0x00267xxx-0x00268150, in .symtab VA order.
// The CustomTemp qt_static_metacall block (0x0026cd18/0x0026cdc8) sits
// first in this TU for the IPA .part.0 reason documented at its
// definition below; it is not part of the Settings VA run. Settings
// rows share the -O2 -ffunction-sections Qt flags recorded in
// rebrew-functions.toml; the two CustomTemp rows carry plain -O2
// there, so the groups are flag-distinct even though they compile
// from this one TU.
// showNetwork* bodies (0x00075ef0/0x00075f88/0x0007601c/0x000760b0/
// 0x000781d4) were rebound here from ff_batch8_settings_ui.cpp
// (moved_from in rebrew-functions.toml, RELOC preserved); that file
// no longer carries duplicate Settings::showNetwork* bodies
// (verified 2026-12-14: no definition there). Remaining Settings
// slots live in sibling batch TUs (ff_batch9/ff_batch11) outside
// this consolidation; do not merge -O0 SDK TUs here. Stock
// STT_FILE provenance (.symtab): Settings bodies 0x00075xxx-
// 0x0007bxxx from settings.cpp, meta-object methods
// 0x00267cdc-0x00268150 from moc_settings.cpp; CustomTemp block
// is stock moc_customTemp.cpp (STT_FILE @0x0026cd04), a distinct
// TU sharing this file only for the IPA .part.0 placement below.
// on_tabWidget_currentChanged (0x785d4) duplicate removed: sole
// ADDRESS anchor now in ff_batch11_kb_temp.cpp (RELOC 38/38B).
//
// Qt 4.8.6 QMetaObject is 16B: Settings::staticMetaObject
// (_ZN8Settings16staticMetaObjectE, .rodata 0x3d5370, size 16) =
// {superdata=_ZN7QDialog16staticMetaObjectE (0x6a14c8),
//  stringdata=_ZL27qt_meta_stringdata_Settings (0x3d5380, 1550B),
//  data=_ZL21qt_meta_data_Settings (0x3d5990, 1380B: revision 6,
//    66 methods, signalCount 8),
//  extradata=_ZN8Settings25staticMetaObjectExtraDataE (0x3d6018, 8B)}.
// Peer bases per typeinfo in binary: PolarConfig/WaitMovieDialog ->
// QDialog (_ZTI11PolarConfig@0x3de200, _ZTI15WaitMovieDialog@0x3d8a4c),
// FlashConfig -> QWidget (_ZTI11FlashConfig@0x3dc0e8, base TI at +8).
// Ui_Settings per-field ctor+setObjectName in Ui_Settings::setupUi
// @0x834c4; Settings flags per initSetting*Widget stores
// (0x756d8/0x7586c/0x75b14).
//
// Stub Qt surface below is the measured match for this TU: under
// upstream Qt 4.8.6 headers initSettingCalibrationWidget/
// FilterWidget/CameraWidget overshoot by 20/12/2B (410-424 vs 404,
// 692 vs 680, 988 vs 986) via duplicated EH cleanup blocks, while
// the stub surface is exact-size RELOC for all three (404/680/986)
// and keeps every other Settings function RELOC/EXACT at its
// recorded size. The real-Qt include block is therefore disabled;
// re-enable only with a header change that restores those sizes.
// Attribution: 34 file-bound rows are first-party FUNCTION in
// rebrew-functions.toml (29 RELOC + 5 EXACT; 32 Settings rows plus
// the 2 CustomTemp qt_static_metacall rows at plain -O2), never
// LIBRARY; Qt 4.8.6 is DT_NEEDED and its stub surface below is
// declaration-only. initSettingCalibrationWidget 0x756d8 (404B
// RELOC), initSettingFilterWidget 0x7586c (680B RELOC) and
// initSettingCameraWidget 0x75b14 (986B RELOC) are anchored here
// but remain sourceless verification rows (no file=/kind= binding).
// `rebrew source register src/firmwareexe/settings_ui.cpp`
// (dry-run verified 2026-12-14: 37 functions) backfills them when
// run by the toml owner via the CLI, never by hand; `rebrew source
// rehome` errors "no function row" for address-only rows. Never
// match-lib or retag as LIBRARY. Every bound row carries an
// ADDRESS anchor in this TU.
// Consolidation re-verified 2026-12-15 (rebrew 6.154.0): register
// dry-run still 37 functions; CustomTemp short-name rehome to
// moc_metacall.cpp dry-runs but that TU is outside writable scope
// and the block must stay first here for the IPA .part.0 clone
// (see definition below); Settings remainder in ff_batch9/11
// likewise outside scope. No VA moved, no duplicate anchors.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run --json): zero
// LIBRARY rows bound here (34 FUNCTION rows above). Toolchain
// archives: libstdc++.a 5/170B already LIBRARY, libgcc.a/libsupc++.a
// 0, libc_nonshared.a 5/96B untomled (CRT stubs, toml-lane only);
// upstream probes zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC, minizip 44+34+16/-O0, tinyxml2
// 357/-O0 -fPIC, jsoncpp 1189/-O0 -fPIC, paho-mqtt-cpp
// async_client.cpp 86/-O3 -fPIC -std=gnu++11 -- all already
// LIBRARY, 0 new, none touch this TU's VAs. Do not hand-edit toml.
#if 0
#include <QtCore/QString>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QFrame>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#define SETTINGS_UI_REAL_QT 1
#endif

#ifndef SETTINGS_UI_REAL_QT
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;

    // Qt 4.8.6 qobjectdefs.h enumerators in order (same set as
    // moc_serial_object.cpp/polar_flash_client.cpp stubs); was
    // InvokeMetaMethod-only. Enum size/value 0 unchanged, so
    // qt_metacall mangling (_ZN8Settings11qt_metacallEN11QMetaObject4CallEiPPv)
    // and codegen are unaffected; only the type is now complete.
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

    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
    class QString tr(const char *s, const char *c) const;
};

// Qt 4.8.6 QObjectData (qobject.h:90-108; canonical spelling in
// polar_flash_client.cpp): vptr +0x00, q_ptr +0x04, parent +0x08,
// children +0x0c (4B Qt4 QList), flags word +0x10, postedEvents
// +0x14, metaObject +0x18. Was `parent` at +0x04 + pad[0x10]:
// metaObject offset +0x18 was already correct (stock metaObject()
// @0x267cdc loads [d_ptr,#24]), so retyping is offset-identical.
class QObjectData {
public:
    void *vptr;              // +0x00 (virtual ~QObjectData)
    QObject *q_ptr;          // +0x04
    QObject *parent;         // +0x08
    void *children;          // +0x0c (QObjectList, 4B Qt4 QList)
    uint32_t flags;          // +0x10 (isWidget...unused bitfield word)
    int postedEvents;        // +0x14
    QMetaObject *metaObject; // +0x18
};

class QEvent;
class QTimerEvent;
class QChildEvent;

class QObject {
public:
    // Stock slot order (_ZTV8Settings @0x3d5f10 slot0..4 = metaObject,
    // qt_metacast, qt_metacall, D1, D0; setVisible at slot 13/+0x34):
    // previous ~QObject-first stub put D1/D0 at slots 0/1 and invented
    // v1..v11 slots. Identities corrected; slot count before
    // setVisible unchanged (13), so virtual call offsets stay exact.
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
    QObjectData *d_ptr; // +0x04
};

class QString;
class QIcon;

class QWidget : public QObject {
public:
    virtual int devType() const;
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)
    bool close();
    void update();
    void setEnabled(bool enable);
    void setStyleSheet(const QString &styleSheet);
    inline void show() { setVisible(true); }
};

class QLabel : public QWidget {
public:
    void setText(const QString &text);
};

class QAbstractButton : public QWidget {
public:
    void setIcon(const QIcon &icon);
    void setText(const QString &text);
};

class QPushButton : public QAbstractButton {
};

// QToolButton ctor _ZN11QToolButtonC1EP7QWidget in setupUi; same
// QAbstractButton surface (setIcon/setText/setEnabled) as QPushButton.
class QToolButton : public QAbstractButton {
};

class QFrame : public QWidget {
};

class QTabWidget : public QWidget {
};

class QDialog : public QWidget {
public:
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
    QMutexData *d; // Qt 4.8.6 qmutex.h:98 QMutexData *d (4B, sole member)
};

// Qt 4.8.6 qtimer.h:61 QTimer : public QObject (sizeof 0x18: QObject
// 8B + id/inter/del + single/nulltimer bitfields @+0x14; ctor new(24)
// @0xdd380/@0x10c11a in NetworkWifi/NetworkEth ctors). Canonical
// spelling per polar_flash_client.cpp/machine_info.cpp; this TU
// only stores QTimer* (+0x60/+0x18) and calls singleShot @0x79034,
// so the base/members are codegen-neutral here (pointer size 4B).
class QTimer : public QObject {
public:
    int id;    // +0x08
    int inter; // +0x0c
    int del;   // +0x10
    unsigned int single : 1;    // +0x14 bit 0
    unsigned int nulltimer : 1; // +0x14 bit 1
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QString {
public:
    struct Data {
        int ref;
        // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::ref/deref (no dmb);
        // __atomic_* emits 16-bit subs/cmp, absent in target (verified:
        // SIZE_MISMATCH 312/404B, 105/656B, 98/940B when substituted).
        inline void ref_atomic() {
#if SETTINGS_QT_ATOMIC
            reinterpret_cast<QBasicAtomicInt *>(&ref)->ref();
#else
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
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            (void)newValue;
#endif
        }
        inline bool deref() {
#if SETTINGS_QT_ATOMIC
            return reinterpret_cast<QBasicAtomicInt *>(&ref)->deref();
#else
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
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
#endif
        }
    };
    Data *d;
    QString() : d(0) {}
    QString(const QString &other) : d(other.d) { d->ref_atomic(); }
    QString(const char *str) : d(fromAscii_helper(str, -1)) {}
    // Negated form: target lays the free() call in a shared cold
    // block reached by beq when deref() hits zero (cmp/beq.w to a
    // single ldr/bl free tail), not inline at each dtor site via
    // cbnz. __builtin_expect(deref,0) forced the inline shape and
    // shrank initSettingFilterWidget/CameraWidget by 34B/40B.
    ~QString() { if (!d->deref()) free(d); }
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size);
    QString &append(const QString &other);
    QString &operator+=(const QString &other) { return append(other); }
private:
    static void free(Data *data);
};

inline const QString operator+(const QString &s1, const char *s2)
{
    QString t(s1);
    t += QString::fromAscii(s2, -1);
    return t;
}

class QIcon {
public:
    QIcon(const QString &pixmapFileName);
    ~QIcon();
};

inline const QString operator+(const QString &s1, const QString &s2)
{
    QString t(s1);
    t.append(s2);
    return t;
}
#endif // SETTINGS_UI_REAL_QT

namespace Ui {
struct FlashConfig;
struct PolarConfig;
struct NetworkEth;
struct NetworkHot;
struct NetworkStatic;
struct NetworkMode;
} // namespace Ui
// Canonical ::UiWaitMovieDialog (WaitMovieDialog.h/ff_batch11_moreinfo.cpp:
// widget+0x00,label+0x04,showMessage+0x08; ctor-inlined setupUi @0xd2320,
// setLabelText @0xd2128 ldr [ui,#8]). No Ui_*::setupUi symbol exists for
// this class, so the former Ui::WaitMovieDialog spelling here had no
// binary evidence (cf. ff_batch10_ui_core.cpp note). Forward-declared
// only: closeWaitDialog touches only the singleton + close().
struct UiWaitMovieDialog;
class QMovie;
class FlashClient; // FlashConfig.h canonical m_flashClient type

class FlashConfig : public QWidget {
public:
    // Stock sizeof 0x20 (_Znwj #32 in showFlashCloud @0x76196);
    // ctor @0x122a68: Ui alloc (new 40) stored [this+0x14]
    // @0x122a8c, int m_cloudStatus at +0x18 (str r1=0 [r4,#24]
    // @0x122be0 after getFlashCloudStatus; on_switchStatus toggles
    // [this,#24] @0x122692/@0x122738) and FlashClient* m_flashClient
    // at +0x1c (str [r4,#28] @0x122cc6 from MainWindow+0x2e0;
    // on_switchStatus ldr [this,#28] @0x1227f4 -> clouldStop call).
    // Canonical per include/classes/FlashConfig.h; former QString
    // m_registerCode/m_printerName spelling contradicted those
    // plain word stores (register-code QString is Ui-widget data,
    // not a direct member). Account QString lives at ui+0x18
    // ([r4,#20] then [r2,#24] @0x122cc0), not this+0x18.
    // Stub QWidget ends +0x08, real Qt +0x14: pad_qwidget shrinks
    // 0x0c under real Qt so ui stays +0x14 either arm. Typed fields
    // never accessed in this TU (singleton + close/show only), so
    // codegen-neutral; sizeof stays 0x20.
    uint8_t pad_qwidget[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::FlashConfig *ui; // +0x14 (ctor str [r4,#20] @0x122a8c)
    int m_cloudStatus;   // +0x18 (ctor/D1-proven plain word; no QString dtor here)
    FlashClient *m_flashClient; // +0x1c (FlashConfig.h canonical; ctor from
                                // MainWindow+0x2e0 @0x122cc6, on_switchStatus
                                // ldr [this+0x1c] -> FlashClient::clouldStop
                                // @0x1227f4; ptr-only, never derefed here)
    FlashConfig(QWidget *parent);
    static FlashConfig *instFlashConfig; // _ZN11FlashConfig15instFlashConfigE
};

class PolarConfig : public QDialog { // _ZTI11PolarConfig base _ZTI7QDialog
public:
    // Stock sizeof 0x28 (_Znwj #40 in showPrinterOsCloud @0x76372);
    // ctor @0x15da38: Ui alloc (new 44) stored [this+0x14]
    // @0x15da60, QStringData singleton refs at +0x20/+0x24
    // (str [r4,#32]/[r4,#36] @0x15da66/@0x15da7a, D1 @0x15ca28
    // destroys +0x24 then +0x20 @0x15cb52/@0x15cb6e). Names proven
    // by ctor/on_save_clicked @0x15d0b4: getPolarCloudAccount()
    // result swapped into +0x20 @0x15dc6c then
    // setPolarCloudAccount(this+0x20) @0x15d1ee (add.w r1,r6,#32
    // @0x15d1b4); getPolarCloudPINCode() into +0x24 @0x15dcbe then
    // setPolarCloudPINCode(this+0x24) @0x15d246 (add.w #36
    // @0x15d20c). Ui widgets passed to setText: [ui+0x24] with
    // this+0x24 @0x15dcfc and [ui+0x28] with this+0x20 @0x15dcf0.
    // +0x18 is int m_polarCloudStatus (full-word accesses only:
    // ctor str r1=0 [r4,#24] @0x15dbcc after getPolarCloudStatus
    // @0x15dbbc, polarSwitch ldr [r6,#24] @0x15d496 tri-state
    // cmp #0/#1, str [r6,#24] @0x15d546/@0x15d620, connected/
    // disconnectedPolarCloud str [r6,#24] @0x15cf80/@0x15cd44;
    // the former bool m_switchState spelling contradicted those
    // full-word stores).
    // +0x1c is int m_focusField (eventFilter str/strne [r7,#28]
    // @0x15c818/@0x15c920 with r7=this set @0x15c670: 2 when the
    // account widget [ui+0x1c] is focused @0x15c766, 3 when the
    // PIN widget [ui+0x20] is focused @0x15c76e; strb never used.
    // Note: canonical include/classes/PolarConfig.h still pads
    // +0x1c claiming r7=sp — that header is out of this TU scope;
    // its r7=sp claim rests on confusing r7 with the sp-derived
    // r5 (add r5,sp,#0x28 @0x15c67a). Former opaque pad tail hid
    // both proven typed words.)
    // Stub QDialog ends +0x08, real Qt +0x14: pad_qdialog shrinks
    // 0x0c under real Qt so ui stays +0x14 either arm.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::PolarConfig *ui; // +0x14 (ctor str [r4,#20] @0x15da60)
    int m_polarCloudStatus; // +0x18 (full-word cached getPolarCloudStatus(); canonical PolarConfig.h)
    int m_focusField;       // +0x1c (eventFilter focus-field word 2/3; see above)
    QString m_account; // +0x20 (get/setPolarCloudAccount, ctor/D1 above)
    QString m_pinCode; // +0x24 (sizeof = 0x28; get/setPolarCloudPINCode)
    PolarConfig(QWidget *parent);
    static PolarConfig *instPolarConfig; // _ZN11PolarConfig15instPolarConfigE
};

class WaitMovieDialog : public QDialog { // _ZTI15WaitMovieDialog base _ZTI7QDialog
public:
    // Canonical tail per ff_batch11_moreinfo.cpp (ctor @0xd2320:
    // ui str [r4,#0x14] @0xd234e, m_msg singleton [r4,#0x1c],
    // m_movie [r4,#0x18], six strb-0 bools +0x20..+0x25, sizeof
    // 0x28). Typed here (moreinfo spelling): closeWaitDialog
    // (@0x78f3c) touches only the singleton + close(), never
    // dereferences ui, so this is codegen-neutral in this TU.
    // Stub QDialog ends +0x08, real Qt +0x14: pad_qdialog shrinks
    // 0x0c under real Qt so ui stays +0x14 either arm.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    UiWaitMovieDialog *ui; // +0x14 (::UiWaitMovieDialog, WaitMovieDialog.h canonical)
    QMovie *m_movie;         // +0x18
    QString m_msg;           // +0x1c
    // +0x20..+0x25: six bool flags zeroed by ctor @0xd28d0..0xd28e6
    // (same spelling ff_batch11_moreinfo.cpp); no more specific name
    // is attested in the binary (no getter/setter/slot touches them
    // in .symtab/qt_meta for WaitMovieDialog), so keep positional.
    bool field_0x20;         // +0x20 (ctor strb 0 @0xd28d0; unnamed in binary)
    bool field_0x21;         // +0x21 (ctor strb 0; unnamed in binary)
    bool field_0x22;         // +0x22 (ctor strb 0; unnamed in binary)
    bool field_0x23;         // +0x23 (ctor strb 0; unnamed in binary)
    bool field_0x24;         // +0x24 (ctor strb 0; unnamed in binary)
    bool field_0x25;         // +0x25 (ctor strb 0; unnamed in binary)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)
    static WaitMovieDialog *instWaitMovieDialog; // _ZN15WaitMovieDialog19instWaitMovieDialogE
};

// Network sub-pages switched by Settings::showNetwork* (below): each is
// a QDialog singleton parented to ui->tabNetwork (+0x64). Sizes proven by
// the _Znwj args in showNetwork* (Wifi 0x88, Eth 0x1c, Hot 0x38,
// Static 0x24, Mode 0x18). Under real Qt 4.8.6 QDialog base is 0x14,
// so pads shrink 0x0c vs stub view; Wifi fields m_info +0x3c,
// m_wifi +0x64 (connectedEapWifi @0xe09e4 ldr/add.w). Singletons:
// NetworkEth @0x6a2024, NetworkHot @0x6a2038, NetworkStatic @0x6a204c,
// NetworkMode @0x6a239c, NetworkWifi @0x6a1e2c.
namespace WIFINAMESPACE {
// Canonical WifiInfo (ff_batch8_settings_ui.cpp): QString m_ssid
// +0x00, m_password +0x04, m_identity +0x08, enums +0x0c..0x1c,
// QString m_connect +0x20; sizeof 0x24.
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
class WifiInfo {
public:
    QString m_ssid;
    QString m_password;
    QString m_identity;
    eap_method m_eapMethod;
    eap_phase_authentication m_eapPhase2;
    WifiLockFlag m_locked;
    WifiSignalLevel m_signalLevel;
    WI_FI_key_mgmt m_wifiMgmt;
    QString m_connect;
};
class Wifi : public QObject { // _ZTI @0x3d9018 base _ZTI7QObject; WIFINAMESPACE_Wifi.h
public:
    // Qt4 Q_OBJECT overrides (vtable slots 0..2 @0x269b80/0x269f64/0x269f90);
    // declared only: this TU holds Wifi* (NetworkWifi+0x64/NetworkHot+0x14)
    // and never calls through it, so codegen unaffected.
    const QMetaObject *metaObject() const;
    void *qt_metacast(const char *name);
    int qt_metacall(QMetaObject::Call, int, void **);
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
};
} // namespace WIFINAMESPACE

namespace Ui {
struct NetworkWifi;
}

class NetworkWifi : public QDialog {
public:
    static NetworkWifi *instNetworkWifi; // _ZN11NetworkWifi15instNetworkWifiE
    // Stock sizeof 0x88 (_Znwj #136 in showNetworkWifi @0x75f52);
    // canonical interior per ff_batch11_print_wifi.cpp NetworkWifi
    // (ctor @0xdd038: Ui alloc new 48 [this+0x14] @0xdd062,
    // QStringData refs +0x18/+0x1c @0xdd068/@0xdd07c,
    // m_wifiStationStatusCache str [r4,#36]=+0x24 @0xdd41c,
    // m_info add r4,#0x3c, m_wifiTimer new 24 [this+0x60] @0xdd380,
    // m_wifi [this+0x64] @0xdd2b2, flags +0x68..+0x6c,
    // m_curPage +0x70, m_connectState +0x84). Prior note claimed
    // a named +0x14/+0x24 field regressed showNetworkWifi to
    // 145B NEAR_MATCHING; re-verified here: showNetwork* bodies
    // never access these members (alloc+ctor+setVisible only),
    // so typing is codegen-neutral (37/37 RELOC/EXACT kept).
    // Stub QDialog ends +0x08, real Qt +0x14: pad_qdialog shrinks
    // 0x0c under real Qt so ui stays +0x14 either arm.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::NetworkWifi *ui; // +0x14
    // +0x18/+0x1c: QList<WifiInfo*> heads (dtor @0xe180c: QListD1
    // on this+0x18/+0x1c @0xe19b8/@0xe19b0, element loop over
    // [this+0x18] @0xe1a44; ctor QListData shared_null stores
    // @0xdd068/@0xdd07c). Was mis-typed QString m_str18/m_str1c
    // (QStringD1 cleanup would differ in a TU defining the dtor).
    // This TU only does alloc+ctor+setVisible, so retyping is
    // codegen-neutral here; no SSID/password names evidenced.
    void *m_wifiInfoList18; // +0x18 (QList<WifiInfo*> head, 4B; QListD1 @0xe19bc)
    void *m_wifiInfoList1c; // +0x1c (QList<WifiInfo*> head, 4B; QListD1 @0xe19b4)
    uint8_t pad_20[0x04]; // +0x20..+0x23 (unattested word)
    int m_wifiStationStatusCache; // +0x24 (ctor @0xdd41c)
    void *m_wifiApList28; // +0x28 (std::list<wifi_ap_t> head; dtor _List_base clear @0xe19ac bl 0xdb9c8, ctor self-slot stores @0xdd09c/@0xdd0a0)
    uint8_t pad_2c[0x34 - 0x2c]; // +0x2c..+0x33 (second self-slot word + gap)
    QString m_qstr34; // +0x34 (ctor QStringData shared_null @0xdd0a4; dtor QString deref @0xe1988)
    QString m_qstr38; // +0x38 (ctor @0xdd0b8; dtor @0xe1968)
    WIFINAMESPACE::WifiInfo m_info; // +0x3c
    QTimer *m_wifiTimer; // +0x60 (ctor new 24 @0xdd380)
    WIFINAMESPACE::Wifi *m_wifi; // +0x64
    bool m_flag68;      // +0x68 (print_wifi canonical)
    bool m_flag69;      // +0x69
    bool m_flag6a;      // +0x6a
    bool m_flag6b;      // +0x6b
    bool m_flag6c;      // +0x6c
    uint8_t pad_6d[0x70 - 0x6d]; // +0x6d..+0x6f
    int m_curPage;      // +0x70
    int m_perPage;      // +0x74
    int m_wifiListSize; // +0x78
    int m_pageCount;    // +0x7c
    void *m_showList;   // +0x80 (QList<WifiInfo*>* in print_wifi; ptr-only here)
    int m_connectState; // +0x84 (sizeof = 0x88)
    NetworkWifi(QWidget *parent = 0);
};
class NetworkEth : public QDialog {
public:
    // Stock sizeof 0x1c (_Znwj #28 in showNetworkEth @0x75fea);
    // ctor @0x10bfac: Ui alloc (new 24) [this+0x14] @0x10bfd2,
    // QTimer alloc (new 24) [this+0x18] @0x10c11a (canonical
    // ff_batch11_dialogs.cpp: ui +0x14, m_timer +0x18).
    // Stub QDialog ends +0x08, real Qt +0x14: pad shrinks 0x0c.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::NetworkEth *ui; // +0x14
    QTimer *m_timer;    // +0x18 (sizeof = 0x1c)
    static NetworkEth *instNetworkEth; // _ZN10NetworkEth14instNetworkEthE
    NetworkEth(QWidget *parent = 0);
};
class NetworkHot : public QDialog {
public:
    // Stock sizeof 0x38 (_Znwj in showNetworkHotspot); ctor
    // @0x110478: Ui alloc (new 44) [this+0x18] @0x1104a4,
    // QStringData refs +0x1c..+0x28 (str [r4,#28]..[r4,#40]),
    // str [r4,#48] @0x110640. Same TU ff_batch9_polish.cpp spells
    // m_wifi +0x14, ui +0x18 (pointer-only). Fields below never
    // accessed in this TU (singleton + close/setVisible only).
    // Names proven outside this TU (getSSIDName @0x10fbc0 builds
    // "SSID=" + this+0x1c QList-appended arg @0x10fd98 add.w #28;
    // getPassword @0x11001c builds "psk=" + this+0x20 @0x11028e
    // add.w #32). +0x24/+0x28 are the two further ctor QStringData
    // slots (D1 @0x10e690 destroys +0x28,+0x24,+0x20,+0x1c in
    // reverse); no getter names them, kept m_str24/m_str28.
    // +0x2c is never stored by ctor @0x110478..0x11078c nor D1
    // (words stored +0x1c,+0x20,+0x24,+0x28,+0x30 @0x110640), so
    // pad_2c stays; +0x30 zero-word + pad_34 are ctor/D1-proven
    // offsets only, no evidenced name.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    WIFINAMESPACE::Wifi *m_wifi; // +0x14 (polish spelling)
    Ui::NetworkHot *ui;         // +0x18 (ctor str [r4,#24])
    QString m_ssid;     // +0x1c (getSSIDName @0x10fbc0 add.w #28 @0x10fd98)
    QString m_password; // +0x20 (getPassword @0x11001c add.w #32 @0x11028e)
    QString m_str24; // +0x24 (ctor/D1 proven offset, no getter name)
    QString m_str28; // +0x28 (ctor/D1 proven offset, no getter name)
    // +0x2c unstored in ctor/D1 (see above); +0x30 word is separate
    uint8_t pad_2c[0x04]; // +0x2c
    int m_word30;         // +0x30 (ctor str [r4,#48] @0x110640)
    uint8_t pad_34[0x04]; // +0x34..+0x37 (sizeof = 0x38)
    static NetworkHot *instNetworkHot; // _ZN10NetworkHot14instNetworkHotE
    NetworkHot(QWidget *parent = 0);
};
class NetworkStatic : public QDialog {
public:
    // Canonical (ff_batch11_dialogs.cpp): ui +0x14, m_inputEnabled
    // +0x18, m_editType +0x1c; sizeof 0x24. Ctor @0x112c4c:
    // Ui alloc [this+0x14] @0x112c70, strb [r4,#24]=+0x18
    // @0x112d9e, str [r4,#28]=+0x1c @0x112da8. Stub QDialog ends
    // +0x08, real Qt +0x14: pad_qdialog shrinks 0x0c under real Qt.
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::NetworkStatic *ui; // +0x14
    bool m_inputEnabled;   // +0x18
    uint8_t pad_19[0x1c - 0x19];
    int m_editType;        // +0x1c (sizeof = 0x20; pad to 0x24 below)
    uint8_t pad_20[0x04];  // +0x20..+0x23 (sizeof = 0x24)
    static NetworkStatic *instNetworkStatic; // _ZN13NetworkStatic17instNetworkStaticE
    NetworkStatic(QWidget *parent = 0);
};
class NetworkMode : public QDialog {
public:
    // Stock sizeof 0x18 (_Znwj #24 in showNetworkMode @0x78236);
    // ctor @0x1e6a74: Ui alloc (new 32) [this+0x14] @0x1e6a9a
    // (canonical ff_batch7_ui.cpp: ui +0x14). Stub QDialog ends
    // +0x08, real Qt +0x14: pad_qdialog shrinks 0x0c (to 0x00).
    uint8_t pad_qdialog[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    Ui::NetworkMode *ui; // +0x14 (sizeof = 0x18)
    static NetworkMode *instNetworkMode; // _ZN11NetworkMode15instNetworkModeE
    NetworkMode(QWidget *parent = 0);
};
// Layout pins (stub-Qt view; _Znwj sizes in showNetwork*): fail
// compile on drift. WifiInfo canonical per ff_batch11_print_wifi.cpp.
// ILP32-only: LP64 hosts widen pointers/strings and shift offsets.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char sui_assert_wifiInfo_size[(sizeof(WIFINAMESPACE::WifiInfo) == 0x24) ? 1 : -1];
typedef char sui_assert_wifiInfo_connect[(offsetof(WIFINAMESPACE::WifiInfo, m_connect) == 0x20) ? 1 : -1];
typedef char sui_assert_netWifi_size[(sizeof(NetworkWifi) == 0x88) ? 1 : -1];
typedef char sui_assert_netWifi_ui[(offsetof(NetworkWifi, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_netWifi_cache[(offsetof(NetworkWifi, m_wifiStationStatusCache) == 0x24) ? 1 : -1];
typedef char sui_assert_netWifi_info[(offsetof(NetworkWifi, m_info) == 0x3c) ? 1 : -1];
typedef char sui_assert_netWifi_timer[(offsetof(NetworkWifi, m_wifiTimer) == 0x60) ? 1 : -1];
typedef char sui_assert_netWifi_wifi[(offsetof(NetworkWifi, m_wifi) == 0x64) ? 1 : -1];
typedef char sui_assert_netEth_size[(sizeof(NetworkEth) == 0x1c) ? 1 : -1];
typedef char sui_assert_netEth_ui[(offsetof(NetworkEth, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_netEth_timer[(offsetof(NetworkEth, m_timer) == 0x18) ? 1 : -1];
typedef char sui_assert_netHot_size[(sizeof(NetworkHot) == 0x38) ? 1 : -1];
typedef char sui_assert_netHot_wifi[(offsetof(NetworkHot, m_wifi) == 0x14) ? 1 : -1];
typedef char sui_assert_netHot_ui[(offsetof(NetworkHot, ui) == 0x18) ? 1 : -1];
typedef char sui_assert_netStatic_size[(sizeof(NetworkStatic) == 0x24) ? 1 : -1];
typedef char sui_assert_netStatic_ui[(offsetof(NetworkStatic, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_netStatic_input[(offsetof(NetworkStatic, m_inputEnabled) == 0x18) ? 1 : -1];
typedef char sui_assert_netStatic_edit[(offsetof(NetworkStatic, m_editType) == 0x1c) ? 1 : -1];
typedef char sui_assert_netMode_size[(sizeof(NetworkMode) == 0x18) ? 1 : -1];
typedef char sui_assert_netMode_ui[(offsetof(NetworkMode, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_flashConfig_size[(sizeof(FlashConfig) == 0x20) ? 1 : -1];
typedef char sui_assert_flash_ui[(offsetof(FlashConfig, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_polarConfig_size[(sizeof(PolarConfig) == 0x28) ? 1 : -1];
typedef char sui_assert_polar_ui[(offsetof(PolarConfig, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_waitMovie_size[(sizeof(WaitMovieDialog) == 0x28) ? 1 : -1];
typedef char sui_assert_waitMovie_ui[(offsetof(WaitMovieDialog, ui) == 0x14) ? 1 : -1];
typedef char sui_assert_waitMovie_msg[(offsetof(WaitMovieDialog, m_msg) == 0x1c) ? 1 : -1];
// Global-size pins vs firmwareExe .symtab (.bss sec26 ptr singletons
// 4B; .rodata sec15 SMO 16B / extraData 8B): fail compile on drift.
// VAs in class comments above; SMO word dumps verified 2026-12-15.
typedef char sui_assert_instFlashConfig[(sizeof(FlashConfig::instFlashConfig) == 4) ? 1 : -1];
typedef char sui_assert_instPolarConfig[(sizeof(PolarConfig::instPolarConfig) == 4) ? 1 : -1];
typedef char sui_assert_instWaitMovieDialog[(sizeof(WaitMovieDialog::instWaitMovieDialog) == 4) ? 1 : -1];
typedef char sui_assert_instNetworkWifi[(sizeof(NetworkWifi::instNetworkWifi) == 4) ? 1 : -1];
typedef char sui_assert_instNetworkEth[(sizeof(NetworkEth::instNetworkEth) == 4) ? 1 : -1];
typedef char sui_assert_instNetworkHot[(sizeof(NetworkHot::instNetworkHot) == 4) ? 1 : -1];
typedef char sui_assert_instNetworkStatic[(sizeof(NetworkStatic::instNetworkStatic) == 4) ? 1 : -1];
typedef char sui_assert_instNetworkMode[(sizeof(NetworkMode::instNetworkMode) == 4) ? 1 : -1];
#endif

class Config {
public:
    bool getFlashCloudStatus();
    bool getPrinterOsStatus();
    bool getInternalFilter();
    bool getExternalFilter();
    bool getCameraVideoStatus();
};

class CameraFacade : public QObject {
public:
    // sizeof 0xa0 (operator new arg @0x75e62/0x75e82); QObject base
    // 8B in both stub and real Qt, pad brings total to 0xa0.
    // Vtable per _ZTV12CameraFacade: metaObject/qt_metacast/
    // qt_metacall/D1/D0, so unique_ptr deleter dispatches delete
    // via vtable +0x10 (ldr/ldr/blx @0x75e7a), not direct _ZdlPv.
    uint8_t pad[0xa0 - 0x08];
    CameraFacade();
    bool getCameraRunning();
    // _ZTV12CameraFacade @0x3e5f00 (56B .rodata) slots 0-4:
    // metaObject/qt_metacast/qt_metacall/D1/D0; _ZTI12CameraFacade
    // @0x3e5ef0 (12B .rodata: vptr 0x6a1508 =
    // _ZTVN10__cxxabiv120__si_class_type_infoE @0x6a1500 +8,
    // name _ZTS12CameraFacade @0x3e5ee0 15B,
    // base _ZTI7QObject @0x6a14d8 8B .bss R_ARM_COPY).
    // Declaration-only here:
    // unique_ptr delete already dispatches via inherited D0 slot
    // +0x10, and naming the overrides pins the .symtab identities
    // (staticMetaObject @0x3e5e20 16B .rodata: superdata
    // _ZN7QObject16staticMetaObjectE @0x6a14b8, stringdata
    // _ZL31qt_meta_stringdata_CameraFacade @0x3e5e30 74B, data
    // _ZL25qt_meta_data_CameraFacade @0x3e5e7c 100B rev6
    // methodCount=2, extradata
    // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38 8B;
    // 2 signals sig_mainCameraStatus(bool)/sig_cameraHappendError()).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~CameraFacade();
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN12CameraFacade25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3e5f38 (SMO word3)
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
};
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *mutex);
    ~MutexLocker();
};
template <typename T>
class Singleton {
public:
    // unique_ptr reset() inlines the old-pointer delete
    // (initSettingCameraWidget cold tails @0x75e38/0x75e56:
    // ldr/ldr/blx vslot+0x10); raw-pointer assignment leaked it
    // and shrank the function by 4B under -std=gnu++11 cflags.
    static T *instance()
    {
#if defined(__GXX_EXPERIMENTAL_CXX0X__) || __cplusplus >= 201103L
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                // reset(new T()) directly: GCC 4.9.4 evaluates
                // the argument (operator new 0xa0 + ctor, cold
                // tails @0x75e38) before reading m_instance for
                // the delete-old, matching target register use.
                // A named fresh-pointer local lets GCC reuse the
                // leftover `1` register for the size (-4B).
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
#else
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance = new T();
            }
        }
        return m_instance;
#endif
    }
    static Mutex m_mutex;
#if defined(__GXX_EXPERIMENTAL_CXX0X__) || __cplusplus >= 201103L
    static std::unique_ptr<T> m_instance;
#else
    static T *m_instance;
#endif
};
} // namespace ffsdk

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

// RTTI-verified bases (firmwareExe .rodata): _ZTI12SerialObject
// @0x3d820c base word 0x6a14d8 = _ZTI7QObject; _ZTI10MainWindow
// @0x3d47fc base word 0x6a12f8 = _ZTI11QMainWindow (cf.
// include/classes/SerialObject.h/MainWindow.h, main_window.cpp).
// Declaration-only here: Settings stores SerialObject* (+0x14) and
// calls MainWindow::instMainWindow->openCamera() via direct bl
// @0x51c28 (non-virtual, ldr [r4,#0] @0x75dec loads the singleton
// global, no member offset), so bases change no codegen.
class SerialObject : public QObject {
public:
    void setCanPoweroff(bool can);
};

class QMainWindow : public QWidget {
};

class MainWindow : public QMainWindow {
public:
    void setPrinterStatus(bool busy, bool status);
    bool isCameraOpBusy();
    void openCamera();
    static MainWindow *instMainWindow; // _ZN10MainWindow14instMainWindowE
};

// Ui_Settings layout from Ui_Settings::setupUi @0x834c4: each field's
// ctor PLT + setObjectName string immediately after its [r4,#off] store.
// Types: QWidget C1, QLabel C1, QPushButton C1, QToolButton C1, QFrame C1.
struct Ui_Settings {
    QTabWidget *tabWidget;       // +0x00 "tabWidget"
    QWidget *tabManual;          // +0x04 "tabManual"
    QWidget *moveWidget;         // +0x08 "moveWidget"
    QPushButton *move_y_up;      // +0x0c "move_y_up"
    QPushButton *move_x_left;    // +0x10 "move_x_left"
    QPushButton *move_x_right;   // +0x14 "move_x_right"
    QPushButton *move_y_down;    // +0x18 "move_y_down"
    QPushButton *move_z_up;      // +0x1c "move_z_up"
    QPushButton *move_z_down;    // +0x20 "move_z_down"
    QToolButton *xyIcon;         // +0x24 "xyIcon"
    QToolButton *move_10;        // +0x28 "move_10"
    QToolButton *move_50;        // +0x2c "move_50"
    QToolButton *move_100;       // +0x30 "move_100"
    QToolButton *move_home;      // +0x34 "move_home"
    QToolButton *zIcon;          // +0x38 "zIcon"
    QToolButton *xyzMutex;       // +0x3c "xyzMutex" (widget, not QMutex)
    QPushButton *pos;            // +0x40 "pos"
    QPushButton *yAxis;          // +0x44 "yAxis"
    QPushButton *zAxis;          // +0x48 "zAxis"
    QPushButton *xAxis;          // +0x4c "xAxis"
    QPushButton *xAxis_2;        // +0x50 "xAxis_2"
    QPushButton *yAxis_2;        // +0x54 "yAxis_2"
    QPushButton *zAxis_2;        // +0x58 "zAxis_2"
    QToolButton *move_test;      // +0x5c "move_test"
    QToolButton *move_1;         // +0x60 "move_1"
    QWidget *tabNetwork;         // +0x64 "tabNetwork"
    QWidget *widget_3;           // +0x68 "widget_3"
    QToolButton *network_eth;    // +0x6c "network_eth"
    QToolButton *network_wifi;   // +0x70 "network_wifi"
    QToolButton *network_host;   // +0x74 "network_host"
    QToolButton *network_static; // +0x78 "network_static"
    QLabel *network_wifi_icon;   // +0x7c "network_wifi_icon"
    QLabel *network_eth_icon;    // +0x80 "network_eth_icon"
    QLabel *network_host_icon;   // +0x84 "network_host_icon"
    QLabel *network_static_icon; // +0x88 "network_static_icon"
    QLabel *network_mode_icon;   // +0x8c "network_mode_icon"
    QToolButton *network_mode;   // +0x90 "network_mode"
    QWidget *tabCloud;           // +0x94 "tabCloud"
    QWidget *widget_10;          // +0x98 "widget_10"
    QLabel *boxPrinterOs;        // +0x9c "boxPrinterOs"
    QLabel *boxFlashCloud;       // +0xa0 "boxFlashCloud"
    QToolButton *btnPrinterOs;   // +0xa4 "btnPrinterOs"
    QToolButton *btnFlashCloud;  // +0xa8 "btnFlashCloud"
    QToolButton *btnApp;         // +0xac "btnApp"
    QWidget *tabCalibration;     // +0xb0 "tabCalibration"
    QWidget *readyWidget;        // +0xb4 "readyWidget"
    QLabel *readyTip;            // +0xb8 "readyTip"
    QToolButton *start;          // +0xbc "start"
    QPushButton *btnBoxLevel;    // +0xc0 "btnBoxLevel"
    QPushButton *btnBoxVitration;// +0xc4 "btnBoxVitration" (stock spelling)
    QToolButton *boxLevel;       // +0xc8 "boxLevel"
    QToolButton *boxVitration;   // +0xcc "boxVitration"
    QToolButton *boxPid;         // +0xd0 "boxPid"
    QPushButton *btnBoxPid;      // +0xd4 "btnBoxPid"
    QWidget *calibrateWidget;    // +0xd8 "calibrateWidget"
    QLabel *stepTip;             // +0xdc "stepTip" (label, setText target)
    QFrame *framePrePrint;       // +0xe0 "framePrePrint"
    QLabel *step2_tip;           // +0xe4 "step2_tip"
    QToolButton *step1;          // +0xe8 "step1"
    QToolButton *step3;          // +0xec "step3"
    QLabel *step3_tip;           // +0xf0 "step3_tip"
    QToolButton *step2;          // +0xf4 "step2"
    QLabel *step1_tip;           // +0xf8 "step1_tip"
    QLabel *line;                // +0xfc "line"
    QToolButton *step4;          // +0x100 "step4"
    QLabel *step4_tip;           // +0x104 "step4_tip"
    QLabel *remain;              // +0x108 "remain"
    QWidget *dataWidget;         // +0x10c "dataWidget"
    QLabel *point4;              // +0x110 "point4"
    QLabel *point5;              // +0x114 "point5"
    QLabel *point1;              // +0x118 "point1"
    QLabel *point3;              // +0x11c "point3"
    QLabel *point2;              // +0x120 "point2"
    QLabel *point9;              // +0x124 "point9"
    QLabel *point6;              // +0x128 "point6"
    QLabel *point10;             // +0x12c "point10"
    QLabel *point8;              // +0x130 "point8"
    QLabel *point7;              // +0x134 "point7"
    QLabel *point11;             // +0x138 "point11"
    QLabel *point12;             // +0x13c "point12"
    QLabel *point13;             // +0x140 "point13"
    QLabel *point14;             // +0x144 "point14"
    QLabel *point15;             // +0x148 "point15"
    QLabel *point18;             // +0x14c "point18"
    QLabel *point17;             // +0x150 "point17"
    QLabel *point19;             // +0x154 "point19"
    QLabel *point16;             // +0x158 "point16"
    QLabel *point20;             // +0x15c "point20"
    QLabel *point23;             // +0x160 "point23"
    QLabel *point25;             // +0x164 "point25"
    QLabel *point24;             // +0x168 "point24"
    QLabel *point21;             // +0x16c "point21"
    QLabel *point22;             // +0x170 "point22"
    QWidget *errorWidget;        // +0x174 "errorWidget"
    QToolButton *zAutoStop;      // +0x178 "zAutoStop"
    QLabel *warn;                // +0x17c "warn"
    QToolButton *zAutoAgain;     // +0x180 "zAutoAgain"
    QLabel *warnRed;             // +0x184 "warnRed"
    QWidget *pidWidget;          // +0x188 "pidWidget"
    QWidget *doWidget;           // +0x18c "doWidget"
    QLabel *pidTip;              // +0x190 "pidTip"
    QLabel *tempTip;             // +0x194 "tempTip"
    QWidget *comWidget;          // +0x198 "comWidget"
    QLabel *comIcon;             // +0x19c "comIcon"
    QLabel *comTip;              // +0x1a0 "comTip"
    QWidget *tabCamera;          // +0x1a4 "tabCamera"
    QWidget *widget_11;          // +0x1a8 "widget_11"
    QToolButton *cameraVideo;    // +0x1ac "cameraVideo"
    QToolButton *cameraSwitch;   // +0x1b0 "cameraSwitch"
    QToolButton *videoSwitch;    // +0x1b4 "videoSwitch"
    QToolButton *camera;         // +0x1b8 "camera"
    QToolButton *cameraPicture;  // +0x1bc "cameraPicture"
    QToolButton *video;          // +0x1c0 "video"
    QLabel *pictureIcon;         // +0x1c4 "pictureIcon"
    QLabel *videoIcon;           // +0x1c8 "videoIcon"
    QWidget *tabFilter;          // +0x1cc "tabFilter"
    QLabel *levelTip1;           // +0x1d0 "levelTip1"
    QWidget *widget;             // +0x1d4 "widget"
    QToolButton *internal;       // +0x1d8 "internal"
    QLabel *internalTip;         // +0x1dc "internalTip"
    QWidget *widget_2;           // +0x1e0 "widget_2"
    QLabel *externalTip;         // +0x1e4 "externalTip"
    QToolButton *external;       // +0x1e8 "external"
    QLabel *levelTip1_2;         // +0x1ec "levelTip1_2"
    QLabel *hideFilter;          // +0x1f0 "hideFilter"
    QLabel *hideCamera;          // +0x1f4 "hideCamera"
};

class Settings : public QDialog {
public:
    // Base sizes differ stub vs real Qt (see header note): stub
    // QDialog/QWidget/QObject ends at +0x08, real Qt at +0x14.
    // pad0 shrinks by 0x0c under real Qt so m_serial/ui and all
    // later fields keep binary-proven offsets (+0x14/+0x18/+0x24).
    uint8_t pad0[
#ifdef SETTINGS_UI_REAL_QT
        0x00
#else
        0x0c
#endif
    ];
    SerialObject *m_serial; // +0x14
    Ui_Settings *ui;        // +0x18
    // +0x1c QTimer* per include/classes/Settings.h canonical
    // (ctor new(24) @0x80d5e, QTimerC1 @0x80d68, store [r4,#28]
    // @0x80d6c, connect timeout->doRemainTime): was pad1[4],
    // same 4B slot, no access in this TU so codegen unchanged.
    QTimer *m_timer;        // +0x1c (was pad1)
    int m_moveStep;         // +0x20 (on_move_1_clicked @0x76568)
    // +0x24: getCameraRunning() result cached here in
    // initSettingCameraWidget @0x75b2c, cleared (false) before
    // openCamera; changeCameraPage @0x78f54 writes true here
    // (ff_batch11_kb_temp.cpp m_cameraStatus). Not a live query.
    bool m_cameraStatus;    // +0x24
    bool m_cameraVideoStatus; // +0x25: getCameraVideoStatus() @0x75b14
    uint8_t pad1a0[0x02];   // +0x26..+0x28
    // Interior split per ff_batch11_kb_temp.cpp/ff_batch9_app_o2b.cpp
    // (same offsets; no access in this TU except m_cameraStatus):
    // m_moveStep pre-dates m_cameraStatus: it sits in pad1 at +0x20
    // above (on_move_1_clicked @0x76568; kb_temp layout). Interior
    // here resumes at m_x/y/zPos +0x28..+0x34, limits +0x34..+0x40,
    // m_recommendX/Y +0x40/+0x44 (preAutoCalibration @0x7ac32 str
    // [r0,#0x40]/[#0x44]; provisional names per app_o2b note),
    // m_remainSeconds +0x48 (doRemainTime @0x7935e ldr/str [r0,#0x48]),
    // m_mesh[25] +0x4c..+0x178, m_meshLabels[25] +0x178..+0x1dc.
    float m_xPos;           // +0x28
    float m_yPos;           // +0x2c
    float m_zPos;           // +0x30
    float m_xLimit;         // +0x34
    float m_yLimit;         // +0x38
    float m_zLimit;         // +0x3c
    float m_recommendX;     // +0x40
    float m_recommendY;     // +0x44
    int m_remainSeconds;    // +0x48
    struct MeshPoint { float x; float y; float z; };
    MeshPoint m_mesh[25];   // +0x4c
    QLabel *m_meshLabels[25]; // +0x178
    // initSettingCalibrationWidget @0x756d8 stores 1,1,0 in order.
    bool m_levelChecked;    // +0x1dc (ff_batch11_kb_temp.cpp)
    bool m_vitrationChecked;// +0x1dd (stock spelling)
    bool m_pidChecked;      // +0x1de
    // +0x1e8 m_calibrating per kb_temp/app_o2b (same offsets).
    uint8_t pad1b[0x1e8 - 0x1df];
    bool m_calibrating;     // +0x1e8
    uint8_t pad1b2[0x1f0 - 0x1e9];
    // +0x1f0 cleared by every initSetting*Widget except Camera (sets
    // 1); cleared by on_tabWidget_currentChanged tabs 2/3/default.
    // Canonical name m_cameraWidgetInited (ff_batch11_kb_temp.cpp,
    // gates changeCameraPage); alias kept for sibling-TU readers.
    bool m_cameraWidgetInited; // +0x1f0
    bool m_isCameraInit;    // +0x1f1: tested @0x75db4, set @0x75de4
    bool m_cameraOpenRequested; // +0x1f2: set @0x75ddc before openCamera
    uint8_t pad_1f3;            // +0x1f3 alignment to QMutex
    // FirmwareExe .symtab/.text: Settings ctor @0x80934 adds this
    // +0x1f4 and calls _ZN6QMutexC1ENS_13RecursionModeE; D1 @0x7d386
    // calls _ZN6QMutexD1Ev at +0x1f4; on_camera_clicked @0x78984
    // locks/unlocks +0x1f4 (_ZN6QMutex4lockEv/_ZN6QMutex6unlockEv).
    // Stock sizeof 0x1f8 (_Znwj 504 @0x588c4/0x80924) ends here.
    QMutex m_cameraMutex;       // +0x1f4 (4B d-pointer)

    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN8Settings25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3d6018 (SMO word3)
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    // _ZN8Settings12instSettingsE: OBJECT GLOBAL 4B .bss @0x6a190c
    // (stock _GLOBAL__sub_I__ZN8Settings12instSettingsE @0x35c21);
    // declared Settings* here (settings.cpp owner) matching
    // ff_batch10_ui_core.cpp/ff_batch11_mainwindow.cpp spellings.
    static Settings *instSettings;

    void showNetworkWifi();
    void showNetworkNone();
    void showNetworkEth();
    void showNetworkHotspot();
    void showNetworkStatic();
    void showNetworkMode();
    void on_btnApp_clicked();
    void showFlashCloud();
    void showPrinterOsCloud();
    void on_btnFlashCloud_clicked();
    void on_btnPrinterOs_clicked();
    __attribute__((noinline)) void initSettingCloudWidget();
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void goHomeFinished();
    void on_tabWidget_currentChanged(int index);
    void closeWaitDialog();
    void on_camera_clicked();
    void on_cameraSwitch_clicked();
    void on_video_clicked();
    void on_videoSwitch_clicked();
    void setCalibratonButtonEnable(bool enable, bool status);
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_btnBoxPid_clicked();
    void on_boxPid_clicked();
    void on_btnBoxVitration_clicked();
    void on_boxVitration_clicked();
    void on_btnBoxLevel_clicked();
    void on_boxLevel_clicked();
    void initSettingMaualWidget();
    void initSettingNetworkWidget();
    void doRecommendX();
    void doRecommendY();

    // _ZTV8Settings @0x3d5f10 (264B) slots 0-4: metaObject/
    // qt_metacast/qt_metacall/D1/D0 overrides; declarations only
    // (qt_metacast/D1 bodies in moc/dtor TUs) so slot offsets
    // (+0x00/+0x04/+0x08/+0x0c/+0x10) stay exact under stub Qt.
    const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual ~Settings();
    // Signals 0..7 in qt_meta_data_Settings (flags=5), in order:
    // sig_homeFinished, sig_doAutoCalibrationMesh, setMainWindowButtonEnable,
    // sig_recommendX/Y, sig_shapeComplete, sig_PidComplete, sig_saveCfg.
    // Bodies below pass the same index to QMetaObject::activate.
    __attribute__((noinline)) void sig_homeFinished();
    void sig_doAutoCalibrationMesh(QString _t1);
    __attribute__((noinline)) void setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6);
    void sig_recommendX();
    void sig_recommendY();
    void sig_shapeComplete();
    void sig_PidComplete();
    void sig_saveCfg();
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// Offset-verified layout pins (stub-Qt bases above; offsets are
// the binary-proven canonical ones, identical under real Qt by
// the pad0 shrink above): fail compile if any evidenced offset
// drifts. Evidence: Ui_Settings::setupUi @0x834c4 ctor/setObjectName
// stores; Settings init*Widget stores @0x756d8/0x7586c/0x75b14.
// ILP32-only (see pins above).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char sui_assert_ui_tabWidget[(offsetof(Ui_Settings, tabWidget) == 0x00) ? 1 : -1];
typedef char sui_assert_ui_framePrePrint[(offsetof(Ui_Settings, framePrePrint) == 0xe0) ? 1 : -1];
typedef char sui_assert_ui_step4[(offsetof(Ui_Settings, step4) == 0x100) ? 1 : -1];
typedef char sui_assert_ui_remain[(offsetof(Ui_Settings, remain) == 0x108) ? 1 : -1];
typedef char sui_assert_ui_tabCamera[(offsetof(Ui_Settings, tabCamera) == 0x1a4) ? 1 : -1];
typedef char sui_assert_ui_external[(offsetof(Ui_Settings, external) == 0x1e8) ? 1 : -1];
typedef char sui_assert_ui_hideCamera[(offsetof(Ui_Settings, hideCamera) == 0x1f4) ? 1 : -1];
typedef char sui_assert_set_serial[(offsetof(Settings, m_serial) == 0x14) ? 1 : -1];
typedef char sui_assert_set_ui[(offsetof(Settings, ui) == 0x18) ? 1 : -1];
typedef char sui_assert_set_moveStep[(offsetof(Settings, m_moveStep) == 0x20) ? 1 : -1];
typedef char sui_assert_set_camStatus[(offsetof(Settings, m_cameraStatus) == 0x24) ? 1 : -1];
typedef char sui_assert_set_xPos[(offsetof(Settings, m_xPos) == 0x28) ? 1 : -1];
typedef char sui_assert_set_recommendY[(offsetof(Settings, m_recommendY) == 0x44) ? 1 : -1];
typedef char sui_assert_set_remain[(offsetof(Settings, m_remainSeconds) == 0x48) ? 1 : -1];
typedef char sui_assert_set_mesh[(offsetof(Settings, m_mesh) == 0x4c) ? 1 : -1];
typedef char sui_assert_set_meshLabels[(offsetof(Settings, m_meshLabels) == 0x178) ? 1 : -1];
typedef char sui_assert_set_level[(offsetof(Settings, m_levelChecked) == 0x1dc) ? 1 : -1];
typedef char sui_assert_set_calibrating[(offsetof(Settings, m_calibrating) == 0x1e8) ? 1 : -1];
typedef char sui_assert_set_camInited[(offsetof(Settings, m_cameraWidgetInited) == 0x1f0) ? 1 : -1];
typedef char sui_assert_set_isCamInit[(offsetof(Settings, m_isCameraInit) == 0x1f1) ? 1 : -1];
typedef char sui_assert_set_camOpen[(offsetof(Settings, m_cameraOpenRequested) == 0x1f2) ? 1 : -1];
typedef char sui_assert_set_camMutex[(offsetof(Settings, m_cameraMutex) == 0x1f4) ? 1 : -1];
typedef char sui_assert_set_size[(sizeof(Settings) == 0x1f8) ? 1 : -1];
// SMO/extraData/singleton pins vs .symtab: Settings SMO
// @0x3d5370 16B / extraData @0x3d6018 8B .rodata sec15;
// instSettings @0x6a190c 4B .bss sec26; MainWindow inst
// @0x6a1878 4B; CameraFacade SMO @0x3e5e20 16B / extra @0x3e5f38 8B.
typedef char sui_assert_smoSettings[(sizeof(Settings::staticMetaObject) == 16) ? 1 : -1];
typedef char sui_assert_smoSettingsX[(sizeof(Settings::staticMetaObjectExtraData) == 8) ? 1 : -1];
typedef char sui_assert_instSettings[(sizeof(Settings::instSettings) == 4) ? 1 : -1];
typedef char sui_assert_smoCameraFacade[(sizeof(CameraFacade::staticMetaObject) == 16) ? 1 : -1];
typedef char sui_assert_smoCameraFacadeX[(sizeof(CameraFacade::staticMetaObjectExtraData) == 8) ? 1 : -1];
typedef char sui_assert_instMainWindow[(sizeof(MainWindow::instMainWindow) == 4) ? 1 : -1];
// Singleton<CameraFacade> globals vs .symtab: m_mutex 24B
// @0x6a18b8, m_instance 4B @0x6a18d0 (.bss sec26, guards
// @0x6a1894/@0x6a1898; unique_ptr/raw ptr both 4B ILP32).
typedef char sui_assert_singletonMutex[(sizeof(ffsdk::Singleton<CameraFacade>::m_mutex) == 24) ? 1 : -1];
typedef char sui_assert_singletonInstance[(sizeof(ffsdk::Singleton<CameraFacade>::m_instance) == 4) ? 1 : -1];
#endif

// CustomTemp moc dispatch (stock moc_customTemp.cpp, STT_FILE
// @0x0026cd04): the two anchored rows below were bound to deleted
// ff_batch9_moc24.cpp (toml file=, status RELOC/EXACT); same body also lives
// unanchored in moc_metacast.cpp where it is load-bearing for
// the .part.0 clone -- do not re-anchor there. Placed first in
// this TU: the IPA .part.0 clone + 16B wrapper (short b.n tail
// branch) only reproduce at the plain -O2 cflags stored for
// these rows when no preceding function in the TU has consumed
// a partial-inline clone number and wrapper/clone stay within
// short-branch range (moc24-verified; in ff_batch9_moc12.cpp
// WeightAdjust consumes .part.0, leaving .part.1 here).
// The unanchored seed caller below is load-bearing: without an
// in-TU caller, -O2 no longer emits the .part.0 clone and the
// wrapper becomes a 176B SIZE_MISMATCH (moc24-verified).
namespace Ui {
class CustomTemp;
}

class CustomTemp : public QDialog {
public:
    // Stock layout (.symtab/.text): ctor @0x17db28 stores the Ui
    // allocation at [this+0x14] (@0x17db4e); canonical head
    // (ff_batch11_kb_temp.cpp/printer_dialogs.cpp): ui +0x14,
    // m_maxTemp +0x18, m_minTemp +0x1c, m_curTemp +0x20, sizeof
    // 0x24 (movs r0,#0x24 before _Znwj at callers). Pad keeps ui
    // at +0x14 under stub (sizeof(QDialog)==8) and real Qt (0x14).
    uint8_t pad_qdialog[0x14 - sizeof(QDialog)];
    Ui::CustomTemp *ui; // +0x14
    int m_maxTemp;      // +0x18
    int m_minTemp;      // +0x1c
    int m_curTemp;      // +0x20
    static const QMetaObject staticMetaObject;
    // Real Qt 4.8.6 type QMetaObjectExtraData {objects*,
    // static_metacall} (8B ARM32, qobjectdefs.h), not void*const[2];
    // decl-only. Canonical per License.h / moc_serial_object.cpp.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData; // 8B .rodata {0,qt_static_metacall} // _ZN10CustomTemp25staticMetaObjectExtraDataE 8B GLOBAL HIDDEN .rodata sec15 @0x3df6d8 (SMO word3)
    // _ZTV10CustomTemp @0x3df5d0 (264B) slots 0-4 overrides;
    // declaration-only (bodies in moc/dtor TUs). Signal index 0
    // below matches qt_meta_data_CustomTemp @0x3df3f8 (440B,
    // signalCount=1: sig_sendValue(int)).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual ~CustomTemp();
    inline void sig_sendValue(int _t1) { void *_a[] = { 0, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) }; QMetaObject::activate(this, &staticMetaObject, 0, _a); }
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_number0_clicked();
    void on_number1_clicked();
    void on_number2_clicked();
    void on_number3_clicked();
    void on_number4_clicked();
    void on_number5_clicked();
    void on_number6_clicked();
    void on_number7_clicked();
    void on_number8_clicked();
    void on_number9_clicked();
    void on_numberDelete_clicked();
    void on_numberClear_clicked();
    void on_cancel_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};
// CustomTemp SMO @0x3df238 16B / extraData @0x3df6d8 8B .rodata
// sec15 vs .symtab (pins kept here: class defined below).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char sui_assert_smoCustomTemp[(sizeof(CustomTemp::staticMetaObject) == 16) ? 1 : -1];
typedef char sui_assert_smoCustomTempX[(sizeof(CustomTemp::staticMetaObjectExtraData) == 8) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x0026cd18
// SYMBOL: _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv.part.0
// ADDRESS: FIRMWAREEXE 0x0026cdc8
// SYMBOL: _ZN10CustomTemp18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CustomTemp::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CustomTemp *_t = static_cast<CustomTemp *>(_o);
        switch (_id) {
        case 0: _t->sig_sendValue((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_number0_clicked(); break;
        case 5: _t->on_number1_clicked(); break;
        case 6: _t->on_number2_clicked(); break;
        case 7: _t->on_number3_clicked(); break;
        case 8: _t->on_number4_clicked(); break;
        case 9: _t->on_number5_clicked(); break;
        case 10: _t->on_number6_clicked(); break;
        case 11: _t->on_number7_clicked(); break;
        case 12: _t->on_number8_clicked(); break;
        case 13: _t->on_number9_clicked(); break;
        case 14: _t->on_numberDelete_clicked(); break;
        case 15: _t->on_numberClear_clicked(); break;
        case 16: _t->on_cancel_clicked(); break;
        case 17: _t->on_numberClear_pressed(); break;
        case 18: _t->on_numberClear_released(); break;
        default: ;
        }
    }
}

// Seed caller (moc13 _b9_seed_caller precedent): drives the
// .part.0 IPA split without defining CustomTemp::qt_metacall
// here (anchored in moc_metacall.cpp). Defining qt_metacall in
// this TU emits it between the .part.0 clone and the wrapper,
// widening the wrapper's b.n back-branch by 44B (NEAR_MATCHING
// 15/16B); with only this caller the wrapper bytes are exact.
void _ct_seed_caller(QObject *_o, QMetaObject::Call _c, int _id, void **_a) { CustomTemp::qt_static_metacall(_o, _c, _id, _a); }

// ADDRESS: FIRMWAREEXE 0x000756c8
// SYMBOL: _ZN8Settings22initSettingMaualWidgetEv
void Settings::initSettingMaualWidget()
{
    m_cameraWidgetInited = false;
}

// ADDRESS: FIRMWAREEXE 0x000756d0
// SYMBOL: _ZN8Settings24initSettingNetworkWidgetEv
void Settings::initSettingNetworkWidget()
{
    m_cameraWidgetInited = false;
}

// _ZL9ICON_PATH in settings.cpp FILE block: 4B OBJECT LOCAL .bss
// sec26 @0x6a18fc (QStringData* d, ILP32); pin vs drift.
static QString ICON_PATH;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char sui_assert_iconPath[(sizeof(ICON_PATH) == 4) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x000756d8
// SYMBOL: _ZN8Settings28initSettingCalibrationWidgetEv
void Settings::initSettingCalibrationWidget()
{
    m_cameraWidgetInited = false;
    ui->readyWidget->setVisible(true);
    ui->start->setVisible(true);
    ui->calibrateWidget->setVisible(false);
    ui->errorWidget->setVisible(false);
    ui->pidWidget->setVisible(false);
    ui->boxLevel->setEnabled(true);
    ui->boxVitration->setEnabled(true);
    ui->boxPid->setEnabled(true);
    ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
    // Bool stores precede the direct setText(tr(...)): orig
    // interleaves them with the tr() argument setup, and
    // Settings::tr passes comment = 0 (mov r3,r0) as in the binary.
    m_levelChecked = true;
    m_vitrationChecked = true;
    m_pidChecked = false;
    ui->stepTip->setText(tr("The printer is under self-detecting and it may take \nseveral minutes"));
}

// ADDRESS: FIRMWAREEXE 0x0007586c
// SYMBOL: _ZN8Settings23initSettingFilterWidgetEv
void Settings::initSettingFilterWidget()
{
    m_cameraWidgetInited = false;
    if (getConfigFile()->configFile()->getInternalFilter()) {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    if (getConfigFile()->configFile()->getExternalFilter()) {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
}

// ADDRESS: FIRMWAREEXE 0x00075b14
// SYMBOL: _ZN8Settings23initSettingCameraWidgetEv
void Settings::initSettingCameraWidget()
{
    m_cameraWidgetInited = 1;
    m_cameraStatus = ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning();
    if (m_cameraStatus) {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    m_cameraVideoStatus = getConfigFile()->configFile()->getCameraVideoStatus();
    if (m_cameraVideoStatus) {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    } else {
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    }
    ui->pictureIcon->setVisible(false);
    ui->videoIcon->setVisible(false);
    if (m_cameraVideoStatus) {
        if (ffsdk::Singleton<CameraFacade>::instance()->getCameraRunning()) {
            return;
        }
        if (m_isCameraInit) {
            return;
        }
        if (MainWindow::instMainWindow->isCameraOpBusy()) {
            return;
        }
        m_cameraStatus = false;
        m_cameraOpenRequested = true;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
}

// ADDRESS: FIRMWAREEXE 0x00075ef0
// SYMBOL: _ZN8Settings15showNetworkWifiEv
void Settings::showNetworkWifi()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi = new NetworkWifi(ui->tabNetwork);
        NetworkWifi::instNetworkWifi->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00075f84
// SYMBOL: _ZN8Settings15showNetworkNoneEv
void Settings::showNetworkNone()
{
    showNetworkWifi();
}

// ADDRESS: FIRMWAREEXE 0x00075f88
// SYMBOL: _ZN8Settings14showNetworkEthEv
void Settings::showNetworkEth()
{
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkEth::instNetworkEth) {
        NetworkEth::instNetworkEth = new NetworkEth(ui->tabNetwork);
        NetworkEth::instNetworkEth->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007601c
// SYMBOL: _ZN8Settings18showNetworkHotspotEv
void Settings::showNetworkHotspot()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkHot::instNetworkHot) {
        NetworkHot::instNetworkHot = new NetworkHot(ui->tabNetwork);
        NetworkHot::instNetworkHot->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000760b0
// SYMBOL: _ZN8Settings17showNetworkStaticEv
void Settings::showNetworkStatic()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkMode::instNetworkMode) { NetworkMode::instNetworkMode->close(); NetworkMode::instNetworkMode = 0; }
    if (!NetworkStatic::instNetworkStatic) {
        NetworkStatic::instNetworkStatic = new NetworkStatic(ui->tabNetwork);
        NetworkStatic::instNetworkStatic->setVisible(true);
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00076144
// SYMBOL: _ZN8Settings17on_btnApp_clickedEv
void Settings::on_btnApp_clicked()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00076170
// SYMBOL: _ZN8Settings14showFlashCloudEv
void Settings::showFlashCloud()
{
    if (PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig->close();
        PolarConfig::instPolarConfig = 0;
    }
    if (!FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig = new FlashConfig(ui->tabCloud);
        FlashConfig::instFlashConfig->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007634c
// SYMBOL: _ZN8Settings18showPrinterOsCloudEv
void Settings::showPrinterOsCloud()
{
    if (FlashConfig::instFlashConfig) {
        FlashConfig::instFlashConfig->close();
        FlashConfig::instFlashConfig = 0;
    }
    if (!PolarConfig::instPolarConfig) {
        PolarConfig::instPolarConfig = new PolarConfig(ui->tabCloud);
        PolarConfig::instPolarConfig->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00076528
// SYMBOL: _ZN8Settings22initSettingCloudWidgetEv
void Settings::initSettingCloudWidget()
{
    m_cameraWidgetInited = false;
    bool flash = getConfigFile()->configFile()->getFlashCloudStatus();
    bool polar = getConfigFile()->configFile()->getPrinterOsStatus();
    if (flash) {
        on_btnFlashCloud_clicked();
    } else if (polar) {
        on_btnPrinterOs_clicked();
    }
}

// ADDRESS: FIRMWAREEXE 0x00076998
// SYMBOL: _ZN8Settings14goHomeFinishedEv
void Settings::goHomeFinished()
{
    sig_homeFinished();
}

// ADDRESS: FIRMWAREEXE 0x000781d4
// SYMBOL: _ZN8Settings15showNetworkModeEv
void Settings::showNetworkMode()
{
    if (NetworkEth::instNetworkEth) { NetworkEth::instNetworkEth->close(); NetworkEth::instNetworkEth = 0; }
    if (NetworkWifi::instNetworkWifi) { NetworkWifi::instNetworkWifi->close(); NetworkWifi::instNetworkWifi = 0; }
    if (NetworkHot::instNetworkHot) { NetworkHot::instNetworkHot->close(); NetworkHot::instNetworkHot = 0; }
    if (NetworkStatic::instNetworkStatic) { NetworkStatic::instNetworkStatic->close(); NetworkStatic::instNetworkStatic = 0; }
    if (!NetworkMode::instNetworkMode) {
        NetworkMode::instNetworkMode = new NetworkMode(ui->tabNetwork);
        NetworkMode::instNetworkMode->setVisible(true);
        update();
    }
}

// Settings::on_tabWidget_currentChanged (0x000785d4) is bound in
// ff_batch11_kb_temp.cpp, whose separate-case body measures
// RELOC 38/38B (verified `rebrew test` there). The former duplicate
// body here mapped cases 0/1 (calibration/cloud) and measured
// STUB 15/38B; stock TBB @0x785dc targets are 0/1 clear, 2 cloud,
// 3 calibration, 4 camera, 5 filter. Kept out to zero duplicate
// VAs across TUs; the toml row for 0x785d4 promoted STUB -> RELOC
// via explicit-VA `rebrew test` and remains size/cflags-only
// (no kind/file/symbol) until a binding-owned lane rehomes it.

// ADDRESS: FIRMWAREEXE 0x00078f3c
// SYMBOL: _ZN8Settings15closeWaitDialogEv
void Settings::closeWaitDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00079034
// SYMBOL: _ZN8Settings23on_cameraSwitch_clickedEv
void Settings::on_cameraSwitch_clicked()
{
    on_camera_clicked();
}

// ADDRESS: FIRMWAREEXE 0x000792fc
// SYMBOL: _ZN8Settings22on_videoSwitch_clickedEv
void Settings::on_videoSwitch_clicked()
{
    on_video_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007b248
// SYMBOL: _ZN8Settings21on_zAutoAgain_clickedEv
void Settings::on_zAutoAgain_clicked()
{
    setCalibratonButtonEnable(false, true);
    QTimer::singleShot(10, this, "1on_start_clicked()");
}

// ADDRESS: FIRMWAREEXE 0x0007b608
// SYMBOL: _ZN8Settings12doRecommendXEv
void Settings::doRecommendX()
{
}

// ADDRESS: FIRMWAREEXE 0x0007b60c
// SYMBOL: _ZN8Settings12doRecommendYEv
void Settings::doRecommendY()
{
}

// ADDRESS: FIRMWAREEXE 0x0007bd9c
// SYMBOL: _ZN8Settings17on_boxPid_clickedEv
void Settings::on_boxPid_clicked()
{
    on_btnBoxPid_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007bda0
// SYMBOL: _ZN8Settings23on_boxVitration_clickedEv
void Settings::on_boxVitration_clicked()
{
    on_btnBoxVitration_clicked();
}

// ADDRESS: FIRMWAREEXE 0x0007bda4
// SYMBOL: _ZN8Settings19on_boxLevel_clickedEv
void Settings::on_boxLevel_clicked()
{
    on_btnBoxLevel_clicked();
}

// ADDRESS: FIRMWAREEXE 0x00267cdc
// SYMBOL: _ZNK8Settings10metaObjectEv
const QMetaObject *Settings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->metaObject : &staticMetaObject;
}

// ADDRESS: FIRMWAREEXE 0x00267cf0
// SYMBOL: _ZN8Settings16sig_homeFinishedEv
void Settings::sig_homeFinished()
{
    QMetaObject::activate(this, &staticMetaObject, 0, 0);
}

// ADDRESS: FIRMWAREEXE 0x00267d00
// SYMBOL: _ZN8Settings25sig_doAutoCalibrationMeshE7QString
void Settings::sig_doAutoCalibrationMesh(QString _t1)
{
    void *_a[] = { 0, static_cast<void*>(&_t1) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// ADDRESS: FIRMWAREEXE 0x00267d20
// SYMBOL: _ZN8Settings25setMainWindowButtonEnableEbbbbbb
void Settings::setMainWindowButtonEnable(bool _t1, bool _t2, bool _t3, bool _t4, bool _t5, bool _t6)
{
    void *_a[] = {
        0,
        static_cast<void*>(&_t1),
        static_cast<void*>(&_t2),
        static_cast<void*>(&_t3),
        static_cast<void*>(&_t4),
        static_cast<void*>(&_t5),
        static_cast<void*>(&_t6)
    };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// ADDRESS: FIRMWAREEXE 0x002680d4
// SYMBOL: _ZN8Settings14sig_recommendXEv
void Settings::sig_recommendX()
{
    QMetaObject::activate(this, &staticMetaObject, 3, 0);
}

// ADDRESS: FIRMWAREEXE 0x002680e4
// SYMBOL: _ZN8Settings14sig_recommendYEv
void Settings::sig_recommendY()
{
    QMetaObject::activate(this, &staticMetaObject, 4, 0);
}

// ADDRESS: FIRMWAREEXE 0x002680f4
// SYMBOL: _ZN8Settings17sig_shapeCompleteEv
void Settings::sig_shapeComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 5, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268104
// SYMBOL: _ZN8Settings15sig_PidCompleteEv
void Settings::sig_PidComplete()
{
    QMetaObject::activate(this, &staticMetaObject, 6, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268114
// SYMBOL: _ZN8Settings11sig_saveCfgEv
void Settings::sig_saveCfg()
{
    QMetaObject::activate(this, &staticMetaObject, 7, 0);
}

// ADDRESS: FIRMWAREEXE 0x00268150
// SYMBOL: _ZN8Settings11qt_metacallEN11QMetaObject4CallEiPPv
int Settings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 66)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 66;
    }
    return _id;
}
