// Consolidation re-verified 2026-12-15 (rebrew --no-promote = pass,
// 40/40 RELOC): class-grouped -O2 dialog cluster, 40 anchored bodies
// in strict VA order 0x000cd4bc..0x0023b348 (HotPlug/
// PrintCompleteDialog/NetworkStatic/UnloadFilament/CustomTemp/
// GuiderLevelPrint/SetFanDialog/CompletePrintDialog/GuiderWifi
// sections below). The 4 real-Qt bodies (NetworkStatic/SetFanDialog
// destructors 0x00112750/0x0019a7ec and CompletePrintDialog
// setLabelText/D1 0x002352dc/0x002354e0) sit in per-section
// #if QtGui/QDialog-guarded blocks at their VA slots (single
// file-local ICON_PATH defined in the NetworkStatic block, reused
// by the SetFanDialog/CompletePrintDialog blocks); the stub-branch
// unloadFilament/customTemp group is untouched. Residual: the
// CompletePrintDialog stub bodies (0x002354a4..0x002354cc, no-Qt
// cflags) precede setLabelText 0x002352dc in file order -- ordering
// them by VA would interleave the two #if branches; both branches
// verified, no VA moved.
// Single-body
// CustomTemp slot (0x0017d7d8) stays here: its sibling bodies live
// in ff_batch11_kb_temp.cpp (out of writable scope this run) and
// moving it would need a rebrew rehome per VA (never hand-edited
// toml). Do not merge with -O0 TUs. Bodies stay put, no VA moved,
// no duplicate VA created.
// TU layout (consolidated): -O2 dialog cluster, blocks in file order
// (forward declarations for UnloadFilament/CustomTemp precede their
// anchored bodies; both classes + Ui heads + SelectFilament form one
// contiguous unloadFilament.cpp/customTemp.cpp group below):
// hotPlug.cpp HotPlug (0x000cd4bc),
// printCompleteDialog.cpp PrintCompleteDialog (0x000d146c),
// networkStatic.cpp NetworkStatic::~NetworkStatic (0x00112750,
// real-Qt block), unloadFilament.cpp UnloadFilament (0x0011f6a4) +
// customTemp.cpp CustomTemp::on_cancel_clicked 0x0017d7d8,
// guiderLevelPrint.cpp GuiderLevelPrint (0x00191704),
// setFanDialog.cpp SetFanDialog::~SetFanDialog (0x0019a7ec,
// real-Qt block), completePrintDialog.cpp CompletePrintDialog
// (stub 0x002354a4 + real-Qt setLabelText/D1 0x002352dc/0x002354e0),
// guiderWifi.cpp GuiderWifi (0x0023773c). Shared Qt stubs above are
// per-TU copies bound to this file; canonical singleton/layout notes stay
// at each class. Bodies unchanged; do not merge with -O0 TUs.
// Class-owned sectioning (2026-12-14): each original-TU section below is
// bannered == <original> == with its VA span + STT_FILE provenance
// (metadata/tu-coverage.txt) and groups decl+bodies contiguously, VA-
// sorted. Cross-file moves to ff_batch11_* would need a rebrew rehome
// per VA (never hand-edited toml) and a destination edit outside this
// run's writable scope, so bodies stay bound here; the sectioning makes
// that future split a cut-paste of whole sections. No VA moved.
// The NetworkStatic/SetFanDialog destructors are bound here
// in rebrew-functions.toml (file= this TU, FUNCTION RELOC); the
// skeleton notes saying "pending binding" are stale.
// Library-attribution audit 2026-12-14 (re-verified 2026-12-15):
// all 40 bodies here are first-party bodies (FlashForge
// dialogs); Qt 4.8.6 symbols are dynamically linked (DT_NEEDED
// libQtCore/Gui.so.4) and the stub QWidget/QDialog/QString below
// only reproduce stock vtable/member offsets (slot 13
// setVisible, QString single Data*). No VA in this TU is a
// statically-linked third-party bit; project-wide Qt 4.8.6
// template matches (32 LIBRARY entries in toml, all sourceless:
// 2 EXACT + 30 RELOC) are not file-bound here. Dry-run toolchain
// match-lib (libstdc++.a 5 matches/170B already recorded,
// libgcc.a 0; libc_nonshared.a 5 eglibc matches/96B at
// 0x003975d0..0x0039762c pending toml-owner --apply, toml outside
// this run's writable scope) touches no VA in this TU.
// Source-dir dry-runs add nothing new (zlib 29 matched/0 new,
// libqrencode 32/0, librtmp 56/0, paho-mqtt-c 156/0).
// All 38 toml rows with file= binding here are FUNCTION (RELOC),
// zero LIBRARY (setLabelText/D1 rows carry no file= binding).

#include <stdint.h>
#include <pthread.h>
#include <stdio.h>
#include <string>
#include <list>

// Stock _ZTV* slot 13 (+0x34): QDialog-derived vtables hold
// _ZN7QDialog10setVisibleEb (PLT 0x31c1c -> GOT 0x69fd54), e.g.
// PrintCompleteDialog 264B @0x3d88c8; QWidget-derived
// UnloadFilament 252B @0x3dbd78 holds _ZN7QWidget10setVisibleEb
// (PLT 0x30cb4 -> GOT 0x69f84c). Stub QDialog override below
// (same slot) makes setVisible on QDialog receivers dispatch
// to QDialog::setVisible, on QWidget receivers to QWidget's.
// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc02.cpp/moc_serial_object.cpp);
// stub fallback preserves EXACT/RELOC matches under the default no-Qt
// cflags recorded in rebrew-functions.toml. Stub QWidget sizes the
// object as vptr-only (4B) and pads below are sizeof-relative
// (0x14 - sizeof(QDialog) etc., cf. ff_batch11_mainwindow.cpp), so
// member offsets agree under both. Stub setVisible is slot 13
// (vtable +0x34): stock slot 13 in every derived QDialog vtable
// here (_ZTV* .rodata, e.g. PrintCompleteDialog 264B) is
// _ZN7QDialog10setVisibleEb (QWidget::setVisible is UND in
// firmwareExe, slot numbering identical); QDialog stub adds no
// virtuals/data, so the chain QDialog->QWidget->QObject keeps
// that slot. Real QString is a single Data* (4B ARM32),
// matching the stub member at GuiderWifi +0x38.
#ifndef QT_NO_EXCEPTIONS
#define QT_NO_EXCEPTIONS
#endif
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QObject>) && __has_include(<QtGui/QWidget>) && __has_include(<QtGui/QDialog>)
#include <QtCore/QString>
#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QtCore/QCoreApplication>
#include <QtGui/QWidget>
#include <QtGui/QDialog>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QLabel>
#include <QtCore/QDebug>
enum APIType { APIType_0 = 0, APIType_1 = 1, APIType_5 = 5 };
class SerialObject {
public:
    void setNozzleHeat(int temp);
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};
extern void qDebug(const char *, ...);
#else
// Stub branch only: both UND in firmwareExe (.dynsym); the Qt branch gets them from qglobal.h.
extern void qDebug(const char *, ...);
extern void qWarning(const char *, ...);

namespace Qt {
enum ConnectionType {
    AutoConnection = 0
};
} // namespace Qt

class QObject {
public:
    // Stock Qt4 QObject slots (firmwareExe _ZTV* .rodata, e.g.
    // _ZTV7HotPlug @0x3d8380, _ZTV19PrintCompleteDialog @0x3d88c8):
    // slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall,
    // slot3 ~QObject D1/D2, slot4 ~QObject D0. The destructor-first
    // spelling put D1/D0 at slots 0/1 and setVisible at slot 11
    // (+0x2c) instead of stock slot 13 (+0x34) -- latent wrong-slot
    // virtual dispatch; no body here calls metaObject/qt_metacall/
    // delete through QObject, so codegen is unchanged (verified
    // rebrew --no-promote). Pad virtuals named for the stock slots.
    virtual const void *metaObject() const;
    virtual void *qt_metacast(const char *name);
    virtual int qt_metacall(int call, int id, void **args);
    virtual ~QObject();
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        Qt::ConnectionType type = Qt::AutoConnection);
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    // Slots 5-12 are unnamed pad virtuals so setVisible lands on
    // stock slot 13 (+0x34).
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // vtable +0x34 (slot 13)

    bool close();
    void setEnabled(bool enable);
};

class QDialog : public QWidget {
public:
    QDialog(QWidget *parent = 0);
    // Stock slot 13 override (QWidget::setVisible slot retained);
    // see header comment (_ZTV* .rodata PLT/GOT evidence).
    virtual void setVisible(bool visible);
};

class QLabel; // pointer-only below; real QtGui/QLabel when __has_include path taken (fwd decl harmless there)
class QToolButton; // pointer-only below; void* slots typed from setupUi ctor PLTs (see Ui::CustomTemp/GuiderFilament/UnloadFilament)
class QPushButton; // pointer-only below; canonical type for numberClear/filamentType*/start slots (ff_batch11_kb_temp.cpp/ff_batch11_dialogs.cpp)

class QString {
public:
    struct Data {
        int ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1]; // Qt 4.8.6 qstring.h Data tail; sizeof(Data)==20 matches _ZN7QString11shared_nullE @0x6a1598 OBJECT 20 .bss (canonical moc_serial_object.cpp; was void* d)
    };
    Data *d;
    ~QString();
    QString &operator=(const QString &other);
    bool isEmpty() const;
};

// Canonical APIType (ff_batch11_kb_temp.cpp/ff_batch11_dialogs.cpp/
// serial_object.cpp: APIType_0/1/5; sendGcodeCmd mangled type is this
// enum, not int). Declared here so the stub SerialObject signature
// below matches the canonical spelling; enum has no codegen effect
// (pointer-only member m_serial in this TU, no call emitted here).
enum APIType {
    APIType_0 = 0,
    APIType_1 = 1,
    APIType_5 = 5
};

class SerialObject {
public:
    void setNozzleHeat(int temp);
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

class QEventLoop {
public:
    enum ProcessEventsFlag { AllEvents = 0x00 };
};

template <typename Enum>
class QFlags {
public:
    int i;
    QFlags(Enum f) : i(f) {}
    QFlags(const QFlags &f) : i(f.i) {}
};

class QCoreApplication {
public:
    static void processEvents(QFlags<QEventLoop::ProcessEventsFlag> flags = QEventLoop::AllEvents);
};

class QTimer {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};
#endif

// ============================================================
// HotPlug
// ============================================================
// == hotPlug.cpp: HotPlug 0x000cd4bc..0x000ce668 (STT_FILE hotPlug.cpp)

// Canonical per ff_batch11_print_wifi.cpp / moc_main_window.cpp:
// third value 2 evidenced by HotPlug::emitUsbNotifyEvent immediates
// (movs r2,#2 @0xce9d0) and slot_mountfailed (movs r2,#2 @0xcd514);
// stock name for 2 unattested, kept neutral. Mangling carries only
// the enum name (12dev_action_t), so this is codegen-neutral here.
enum dev_action_t {
    DEV_ADD = 0,
    DEV_REMOVE = 1,
    DEV_ACTION_2 = 2
};

// Stock thread entry is hotPlugMonitor (@0xcea64 Thumb, symtab
// 0xcea65 1718B FUNC GLOBAL, _Z14hotPlugMonitorPv): HotPlug::start
// passes 0xcea65 as pthread start routine (@0xce672 movw/movt).
extern void *hotPlugMonitor(void *arg);

class HotPlug {
public:
    // Canonical HotPlug (QObject-derived, ff_batch11_print_wifi.cpp/
    // ff_batch11_mainwindow.cpp): QObject base 8B (vptr+d_ptr, ctor
    // @0xcd434 stores vptr [r4,#0]/thread 0 [r4,#8]/QString d
    // [r4,#12]), m_thread +0x08, m_devName +0x0c (QString, slot
    // @0xcd4dc ldr [r0,#12]/[r3,#8] isEmpty). Only m_thread accessed
    // in this TU; spelling the base as bytes keeps codegen identical.
    // Canonical HotPlug : QObject (ff_batch11_print_wifi.cpp/
    // ff_batch11_mainwindow.cpp): QObject base (vptr+d_ptr) then
    // m_thread/m_devName. Spelled as the 8B base bytes here (not
    // derived) so this TU's vtable/codegen is unchanged; the
    // m_thread stays at +0x08 (absolute base size, cf. canonical +8).
    uint8_t m_qobjectBase[8]; // QObject base bytes (vptr+d_ptr; canonical : QObject in siblings, non-derived here)
    pthread_t m_thread; // +0x08
    QString m_devName;  // +0x0c (ff_batch11_print_wifi.cpp QString m_devName; stub/real both 4B)

    void cameraNotifyEvent(dev_action_t action);
    void StartSearchUdisk();
    bool stop();
    void emitCameraNotifyEvent(dev_action_t action);
    bool start();
};

// ADDRESS: FIRMWAREEXE 0x000cd4bc
// SYMBOL: _ZN7HotPlug4stopEv
bool HotPlug::stop()
{
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        m_thread = 0;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000cd4d8
// SYMBOL: _ZN7HotPlug21emitCameraNotifyEventE12dev_action_t
void HotPlug::emitCameraNotifyEvent(dev_action_t action)
{
    cameraNotifyEvent(action);
}

// ADDRESS: FIRMWAREEXE 0x000ce668
// SYMBOL: _ZN7HotPlug5startEv
bool HotPlug::start()
{
    if (m_thread != 0) {
        return true;
    }
    if (pthread_create(&m_thread, 0, hotPlugMonitor, this) != 0) {
        qWarning("start hotplug thread failed"); // .rodata @0x3a9078 (movw/movt @0xce69e)
        return false;
    }
    StartSearchUdisk();
    qDebug("start hotplug thread successfully"); // .rodata @0x3a9094 (movw/movt @0xce68e)
    return true;
}

// ============================================================
// PrintCompleteDialog & CompletePrintDialog
// ============================================================
// == printCompleteDialog.cpp: PrintCompleteDialog 0x000d146c..0x000d14a4

// Stock base is QDialog (_ZTI19PrintCompleteDialog base _ZTI7QDialog,
// ff_batch9_qwidget_thunks.cpp), not QWidget.
class PrintCompleteDialog : public QDialog {
public:
    void sig_confirm();
    void sig_next();
    void sig_close();

    void on_confirm_clicked();
    void on_next_clicked();
    void on_close_clicked();
};

// ADDRESS: FIRMWAREEXE 0x000d146c
// SYMBOL: _ZN19PrintCompleteDialog18on_confirm_clickedEv
void PrintCompleteDialog::on_confirm_clicked()
{
    setVisible(false);
    sig_confirm();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d1488
// SYMBOL: _ZN19PrintCompleteDialog15on_next_clickedEv
void PrintCompleteDialog::on_next_clicked()
{
    setVisible(false);
    sig_next();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d14a4
// SYMBOL: _ZN19PrintCompleteDialog16on_close_clickedEv
void PrintCompleteDialog::on_close_clicked()
{
    setVisible(false);
    sig_close();
    close();
}


// ============================================================
// NetworkStatic (STT_FILE networkStatic.cpp; real-Qt dtor, VA-sorted slot)
// Stock -O2 under QT_NO_EXCEPTIONS (cleanup-only landing pads, Stream type=2 qCritical).
// Real QDialog head ends at +0x14 (ui first member). Singleton slot sits 16B after
// the TU file-local ICON_PATH (_ZL9ICON_PATH @0x6a203c; inst @0x6a204c), canonical
// ff_batch11_print_wifi.cpp. Bound here in rebrew-functions.toml (FUNCTION RELOC).
// ============================================================
// == networkStatic.cpp: NetworkStatic::~NetworkStatic 0x00112750 (real-Qt body, VA-sorted here)
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
class QToolButton; // pointer-only in Ui::SetFanDialog below (no <QtGui/QToolButton> in this TU's Qt branch)
static QString ICON_PATH;

namespace Ui {
// Typed Ui heads per canonical ff_batch11_dialogs.cpp (the
// setDisable/setEnable bodies there access editIp/editDns/
// editGateway/editNetmask/switchStatic through this struct;
// setupUi @0x115400 objectNames). Worker ctor PLTs prove the
// QPushButton/QToolButton spellings; ff_batch11_dialogs.cpp keeps
// QLabel spellings for the four edit* slots whose bodies call
// QLabel-only methods (see its note) -- pointer slot sizes are
// identical (4B), so destructor codegen in this TU (delete ui,
// no member access) is unchanged in either spelling.
// +0x00 widget slot is unnamed in that canonical view (pad_00);
// kept as pad here, not guessed.
struct NetworkStatic {
    uint8_t pad_00[0x04];
    QLabel *labelIp;         // +0x04
    QLabel *labelDns;        // +0x08
    QLabel *editIp;          // +0x0c "editIp" (setupUi @0x115400)
    QLabel *editDns;         // +0x10 "editDns"
    QLabel *labelNetmask;    // +0x14
    QLabel *editGateway;     // +0x18 "editGateway"
    QLabel *editNetmask;     // +0x1c "editNetmask"
    QLabel *labelGateway;    // +0x20 "labelGateway"
    QWidget *help;           // +0x24 "help"
    QPushButton *switchStatic; // +0x28
};
} // namespace Ui

class NetworkStatic : public QDialog {
public:
    static NetworkStatic *instNetworkStatic;
    Ui::NetworkStatic *ui; // +0x14
    virtual ~NetworkStatic();
};

// ADDRESS: FIRMWAREEXE 0x00112750
// SYMBOL: _ZN13NetworkStaticD1Ev
NetworkStatic::~NetworkStatic()
{
    qCritical() << "../source/UI/networkStatic.cpp" << "~NetworkStatic";
    NetworkStatic **instSlot = reinterpret_cast<NetworkStatic **>(reinterpret_cast<char *>(&ICON_PATH) + 16);
    if (*instSlot) {
        Ui::NetworkStatic *oldUi = ui;
        *instSlot = 0;
        delete oldUi;
    }
}
#endif
// ============================================================
// UnloadFilament (+ SelectFilament/CustomTemp companions;
// NetworkStatic dtor in its VA-sorted real-Qt block above,
// SetFanDialog dtor in its VA-sorted real-Qt block below)
// ============================================================
// == unloadFilament.cpp: UnloadFilament 0x0011f6a4..0x0011f800 (+ SelectFilament decl)

enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};

// Stock base is QDialog (_ZTI14SelectFilament base _ZTI7QDialog,
// ff_batch9_qwidget_thunks.cpp / ff_batch8_ui_dialogs.cpp).
class SelectFilament : public QDialog {
public:
    // firmwareExe .symtab: _ZN14SelectFilament18instSelectFilamentE
    // @0x6a2068, OBJECT GLOBAL sec26 (.bss), size 4 (declared here via
    // the static member; defined in the owning TU, never here);
    // UnloadFilament::on_showFilamentType_clicked loads 0x6a2068 (0x11f6aa).
    static SelectFilament *instSelectFilament;
    // Stock sizeof 0x20 (movs r0,#0x20 before _Znwj @0x11f6c4 in
    // UnloadFilament::on_showFilamentType_clicked); pad sized from
    // the absolute total so stub and real-Qt totals both match.
    uint8_t pad0[0x20 - sizeof(QDialog)];
    SelectFilament(QWidget *parent = 0);
};

namespace Ui {
struct CustomTemp {
    uint8_t pad0[0x18];
    QLabel *label;             // +0x18 (ff_batch11_kb_temp.cpp Ui::CustomTemp)
    uint8_t pad1[0x50 - 0x1c];
    // +0x50 "numberClear" (VA 0x3b03a0) via QToolButtonC1 PLT
    // 0x2efc8 in Ui_CustomTemp::setupUi @0x17e311 store [ui,#0x50]
    // @0x17f242; canonical ff_batch11_kb_temp.cpp spells QPushButton*.
    QPushButton *numberClear;  // +0x50 (canonical ff_batch11_kb_temp.cpp QPushButton*)
};
struct GuiderFilament {
    QLabel *title;      // +0x00 (ff_batch11_dialogs.cpp Ui::GuiderFilament title)
    QWidget *drop;         // +0x04 (ff_batch11_dialogs.cpp Ui::GuiderFilament drop)
    QWidget *heatWidget;         // +0x08 (ff_batch11_dialogs.cpp Ui::GuiderFilament heatWidget)
    QWidget *cancel;         // +0x0c (ff_batch11_dialogs.cpp Ui::GuiderFilament cancel)
    QLabel *stepMsg;      // +0x10 (ff_batch11_dialogs.cpp Ui::GuiderFilament stepMsg)
    // +0x14 "filamentType" (VA 0x3bbbb8) via QToolButtonC1 PLT
    // 0x2efc8 in Ui_GuiderFilament::setupUi @0x18ef14 store
    // [ui,#0x14] @0x18f456; canonical spells QPushButton*.
    QPushButton *filamentType; // +0x14 (canonical ff_batch11_dialogs.cpp QPushButton*)
    QWidget *load;         // +0x18 (ff_batch11_dialogs.cpp Ui::GuiderFilament load)
    QWidget *labelImage;         // +0x1c (ff_batch11_dialogs.cpp Ui::GuiderFilament labelImage)
    QWidget *step1;         // +0x20 "step1" (ff_batch11_dialogs.cpp Ui::GuiderFilament, setupUi @0x18ef14)
    QWidget *step2;         // +0x24 "step2" (ff_batch11_dialogs.cpp Ui::GuiderFilament)
    QWidget *step3;         // +0x28 "step3" (ff_batch11_dialogs.cpp Ui::GuiderFilament)
    QWidget *back;         // +0x2c (ff_batch11_dialogs.cpp Ui::GuiderFilament back)
    QWidget *completeWidget;         // +0x30 (ff_batch11_dialogs.cpp Ui::GuiderFilament completeWidget)
    QWidget *completeMsg;         // +0x34 "completeMsg" (ff_batch11_dialogs.cpp Ui::GuiderFilament)
    QPushButton *filamentType2; // +0x38 "filamentType2" (VA 0x3bbd08; canonical ff_batch11_dialogs.cpp QPushButton*)
};
struct UnloadFilament {
    // +0x00/+0x04 per Ui_UnloadFilament::setupUi @0x120768:
    // QWidgetC1 PLT 0x313e8 (r2=#0x14 parent) + setObjectName
    // "widget" (VA 0x39e884) -> str [ui] @0x120830; second
    // QWidgetC1 (parent [ui]) + "heatWidget" (VA 0x3abc5c)
    // -> str [ui,#4] @0x1208d0. Former pad_00[0x08] hid both.
    QWidget *widget;      // +0x00 "widget" (setupUi @0x120830)
    QWidget *heatWidget;  // +0x04 "heatWidget" (setupUi @0x1208d0)
    QWidget *close;       // +0x08 (ff_batch11_dialogs.cpp Ui::UnloadFilament close)
    QLabel *description;    // +0x0c (ff_batch11_dialogs.cpp Ui::UnloadFilament description)
    QPushButton *showFilamentType;   // +0x10 (canonical ff_batch11_dialogs.cpp QPushButton*)
    // +0x14 "start" (VA 0x3988c4) via QToolButtonC1 PLT 0x2efc8
    // in Ui_UnloadFilament::setupUi @0x120769 store [ui,#0x14]
    // @0x120cae; canonical spells QPushButton*.
    QPushButton *start;        // +0x14 (canonical ff_batch11_dialogs.cpp QPushButton*)
    QWidget *labelImage;       // +0x18 (ff_batch11_dialogs.cpp Ui::UnloadFilament labelImage)
    QWidget *tipFilament;       // +0x1c (ff_batch11_dialogs.cpp Ui::UnloadFilament tipFilament)
    QWidget *filamentWidget;       // +0x20 (ff_batch11_dialogs.cpp Ui::UnloadFilament filamentWidget)
    QPushButton *btnPA_CF;    // +0x24 "btnPA_CF" (ff_batch11_dialogs.cpp Ui::UnloadFilament, setupUi @0x120768)
    QPushButton *btnPETG;     // +0x28 "btnPETG" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPA;       // +0x2c "btnPA" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPAHT;     // +0x30 "btnPAHT" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPLA;      // +0x34 "btnPLA" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPET_CF;   // +0x38 "btnPET_CF" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPETG_CF;  // +0x3c "btnPETG_CF" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnPLA_CF;   // +0x40 "btnPLA_CF" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QPushButton *btnABS;      // +0x44 "btnABS" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QWidget *defineType;      // +0x48 "defineType" (ff_batch11_dialogs.cpp Ui::UnloadFilament)
    QWidget *step;       // +0x4c (ff_batch11_dialogs.cpp Ui::UnloadFilament step)
};
} // namespace Ui

// Complete declaration before UnloadFilament (definition of
// on_cancel_clicked stays in the customTemp.cpp block below, VA order):
// UnloadFilament's slots reference the CustomTemp singleton.
// Stock base is QDialog (_ZTI10CustomTemp base _ZTI7QDialog;
// ff_batch11_kb_temp.cpp CustomTemp : QDialog, ui at +0x14).
class CustomTemp : public QDialog {
public:
    // complete-type forward copy of the singleton declaration below;
    // instCustomTemp storage/definition unchanged.
    static CustomTemp *instCustomTemp;
    // Stock sizeof 0x24 (movs r0,#0x24 before _Znwj in
    // UnloadFilament::on_defineType_clicked). Canonical head
    // (ff_batch11_kb_temp.cpp CustomTemp): ui +0x14, m_maxTemp +0x18,
    // m_minTemp +0x1c, m_curTemp +0x20 -- total 0x24 matches pad.
    uint8_t pad0_fwd[0x14 - sizeof(QDialog)];
    Ui::CustomTemp *ui; // +0x14 (ff_batch11_kb_temp.cpp Ui::CustomTemp*)
    int m_maxTemp;   // +0x18
    int m_minTemp;   // +0x1c
    int m_curTemp;   // +0x20
    CustomTemp(QWidget *parent = 0);
    void on_cancel_clicked();
};

// Stock base is QWidget (_ZTI14UnloadFilament base _ZTI7QWidget,
// ff_batch9_moc19.cpp). Head per ff_batch11_dialogs.cpp UnloadFilament:
// ui +0x14, m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20.
class UnloadFilament : public QWidget {
public:
    uint8_t pad0[0x14 - sizeof(QWidget)];
    Ui::UnloadFilament *ui; // +0x14 (ff_batch11_dialogs.cpp Ui::UnloadFilament*)
    QTimer *m_timer; // +0x18 (ff_batch11_dialogs.cpp UnloadFilament QTimer* m_timer; not called in this TU)
    SerialObject *m_serial; // +0x1c (ff_batch11_dialogs.cpp SerialObject* m_serial; pointer-only, no call here)
    int m_targetTemp; // +0x20

    void closeWidget();
    void showFilamentType(Filament_Type type);

    void on_close_clicked();
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type type, int temp);
    void on_btnPLA_clicked();
    void on_btnPLA_CF_clicked();
    void on_btnABS_clicked();
    void on_btnPETG_clicked();
    void on_btnPETG_CF_clicked();
    void on_btnPA_clicked();
    void on_btnPAHT_clicked();
    void on_btnPA_CF_clicked();
    void on_btnPET_CF_clicked();
    void on_defineType_clicked();
    void getTempValue(int temp);
};

// Offset pins for the Ui heads above (canonical ff_batch11_dialogs.cpp/
// ff_batch11_kb_temp.cpp offsets; fail compile if a type change drifts).
typedef char Ui_CustomTemp_label_at_0x18[__builtin_offsetof(Ui::CustomTemp, label) == 0x18 ? 1 : -1];
typedef char Ui_CustomTemp_numberClear_at_0x50[__builtin_offsetof(Ui::CustomTemp, numberClear) == 0x50 ? 1 : -1];
typedef char Ui_GuiderFilament_filamentType_at_0x14[__builtin_offsetof(Ui::GuiderFilament, filamentType) == 0x14 ? 1 : -1];
typedef char Ui_GuiderFilament_filamentType2_at_0x38[__builtin_offsetof(Ui::GuiderFilament, filamentType2) == 0x38 ? 1 : -1];
typedef char Ui_UnloadFilament_start_at_0x14[__builtin_offsetof(Ui::UnloadFilament, start) == 0x14 ? 1 : -1];
typedef char Ui_UnloadFilament_step_at_0x4c[__builtin_offsetof(Ui::UnloadFilament, step) == 0x4c ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0011f6a4
// SYMBOL: _ZN14UnloadFilament16on_close_clickedEv
void UnloadFilament::on_close_clicked()
{
    closeWidget();
}

// ADDRESS: FIRMWAREEXE 0x0011f6a8
// SYMBOL: _ZN14UnloadFilament27on_showFilamentType_clickedEv
void UnloadFilament::on_showFilamentType_clicked()
{
    if (!SelectFilament::instSelectFilament) {
        SelectFilament::instSelectFilament = new SelectFilament(0);
        SelectFilament::instSelectFilament->setVisible(true);
        QObject::connect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                         this, "1confirmType(Filament_Type,int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011f704
// SYMBOL: _ZN14UnloadFilament11confirmTypeE13Filament_Typei
void UnloadFilament::confirmType(Filament_Type type, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)",
                        this, "1confirmType(Filament_Type,int)");
    showFilamentType(type);
    m_targetTemp = temp;
}

// ADDRESS: FIRMWAREEXE 0x0011f738
// SYMBOL: _ZN14UnloadFilament17on_btnPLA_clickedEv
void UnloadFilament::on_btnPLA_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA);
}

// ADDRESS: FIRMWAREEXE 0x0011f744
// SYMBOL: _ZN14UnloadFilament20on_btnPLA_CF_clickedEv
void UnloadFilament::on_btnPLA_CF_clicked()
{
    m_targetTemp = 220;
    showFilamentType(Filament_PLA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f750
// SYMBOL: _ZN14UnloadFilament17on_btnABS_clickedEv
void UnloadFilament::on_btnABS_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_ABS);
}

// ADDRESS: FIRMWAREEXE 0x0011f75c
// SYMBOL: _ZN14UnloadFilament18on_btnPETG_clickedEv
void UnloadFilament::on_btnPETG_clicked()
{
    m_targetTemp = 240;
    showFilamentType(Filament_PETG);
}

// ADDRESS: FIRMWAREEXE 0x0011f768
// SYMBOL: _ZN14UnloadFilament21on_btnPETG_CF_clickedEv
void UnloadFilament::on_btnPETG_CF_clicked()
{
    m_targetTemp = 250;
    showFilamentType(Filament_PETG_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f774
// SYMBOL: _ZN14UnloadFilament16on_btnPA_clickedEv
void UnloadFilament::on_btnPA_clicked()
{
    m_targetTemp = 260;
    showFilamentType(Filament_PA);
}

// ADDRESS: FIRMWAREEXE 0x0011f780
// SYMBOL: _ZN14UnloadFilament18on_btnPAHT_clickedEv
void UnloadFilament::on_btnPAHT_clicked()
{
    m_targetTemp = 280;
    showFilamentType(Filament_PAHT);
}

// ADDRESS: FIRMWAREEXE 0x0011f78c
// SYMBOL: _ZN14UnloadFilament19on_btnPA_CF_clickedEv
void UnloadFilament::on_btnPA_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PA_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f798
// SYMBOL: _ZN14UnloadFilament20on_btnPET_CF_clickedEv
void UnloadFilament::on_btnPET_CF_clicked()
{
    m_targetTemp = 300;
    showFilamentType(Filament_PET_CF);
}

// ADDRESS: FIRMWAREEXE 0x0011f7a4
// SYMBOL: _ZN14UnloadFilament21on_defineType_clickedEv
void UnloadFilament::on_defineType_clicked()
{
    if (!CustomTemp::instCustomTemp) {
        CustomTemp::instCustomTemp = new CustomTemp(0);
        CustomTemp::instCustomTemp->setVisible(true);
        QObject::connect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                         this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011f800
// SYMBOL: _ZN14UnloadFilament12getTempValueEi
void UnloadFilament::getTempValue(int temp)
{
    m_targetTemp = temp;
    showFilamentType(Filament_Custom);
    QObject::disconnect(CustomTemp::instCustomTemp, "2sig_sendValue(int)",
                        this, "1getTempValue(int)");
}

// ============================================================
// CustomTemp (class declared above, before UnloadFilament)
// ============================================================
// == customTemp.cpp: CustomTemp::on_cancel_clicked 0x0017d7d8 (decl above, VA-sorted slot)

// Address-anchored body here, in VA order between UnloadFilament
// (0x0011f800) and GuiderLevelPrint (0x00191704).
// firmwareExe .symtab: _ZN10CustomTemp14instCustomTempE @0x6a2190,
// OBJECT GLOBAL sec26 (.bss), size 4 (declared above via the static
// member; defined in the owning TU, never here);
// UnloadFilament::on_defineType_clicked loads 0x6a2190 (0x11f7a6).

// ADDRESS: FIRMWAREEXE 0x0017d7d8
// SYMBOL: _ZN10CustomTemp17on_cancel_clickedEv
void CustomTemp::on_cancel_clicked()
{
    close();
}


// ============================================================
// GuiderLevelPrint (+ GuiderStart/GuiderFilament companions) & GuiderWifi
// ============================================================
// == guiderLevelPrint.cpp: GuiderLevelPrint 0x00191704..0x00191c24
// (decl+bodies below; completePrintDialog.cpp / guiderWifi.cpp
// sections follow at their own decls, VA-sorted -- no merged banner.)

namespace WIFINAMESPACE {
// Canonical wifi_ap_t (ff_batch11_print_wifi.cpp, parseScanResults
// @0xd4a6c / dtor @0xdb7c8 asm-verified): ssid std::string +0x00;
// signalStrength int +0x04 (clamped 0..100 from dBm @0xd4eb2: adds
// #0x64, mi/gt clamp; compare path reads node payload+4 @0xdc12a);
// pad_08 8B to s_1 +0x0c. The "bssid / frequency" string @0x3aae68 is
// a parse-time split key (@0xd4ba8), not evidence for an +0x08
// std::string member: dtor @0xdb7c8 destroys only +0x10/+0x0c/+0x00,
// so +0x08 is scalar storage (frequency int per toInt @0xd4cf6 copy
// str [r4,#0xc] in node+8-shifted copy @0xd4e20 is payload+4 here --
// kept as pad bytes, not typed, since the copy loop's node/payload
// shift makes the exact payload offset of the toInt word ambiguous
// without the list-insert code). auth std::string +0x10 (WPA2-EAP/
// WPA/none key strings @0x3aaea0/0x3aaec4/0x3aaec8 assigned @0xd4f0a).
// sizeof 0x14 for scan() ABI.
struct wifi_ap_t {
    std::string ssid;         // +0x00
    int signalStrength;       // +0x04 (clamped 0..100 @0xd4eb2)
    int frequency;            // +0x08 (toInt of frequency half @0xd4cf6; scalar, not destroyed)
    std::string s_1;          // +0x0c (dtor @0xdb7c8 destroys +0x0c; bssid parse key @0x3aae68)
    std::string auth;         // +0x10 (WPA2-EAP/WPA/none @0xd4f0a; sizeof = 0x14)
};
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
// Canonical WifiInfo (ff_batch11_print_wifi.cpp/wifi_info.cpp,
// sizeof 0x24): 9 x 4B fields in canonical order. Typed layout
// only here (no ctor/dtor anchored in this TU).
struct WifiInfo {
    QString m_ssid;                   // +0x00
    QString m_password;               // +0x04
    QString m_identity;               // +0x08
    eap_method m_eapMethod;           // +0x0c
    eap_phase_authentication m_eapPhase2; // +0x10
    WifiLockFlag m_locked;            // +0x14
    WifiSignalLevel m_signalLevel;    // +0x18
    WI_FI_key_mgmt m_wifiMgmt;        // +0x1c
    QString m_connect;                // +0x20 (sizeof = 0x24)
};
class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
    void scan(std::list<wifi_ap_t> &list);
};
} // namespace WIFINAMESPACE

// Ui::GuiderLevelPrint (ff_batch11_dialogs.cpp: warnWidget +0x08,
// calibrateWidget +0x20, remain/stepTip +0x24/+0x28). +0x00 per
// Ui_GuiderLevelPrint::setupUi _ZN19Ui_GuiderLevelPrint7setupUiEP7QDialog
// @0x195f2d: store [ui,#0] after setObjectName "drop" @0x195fee
// (movw 0x99d8/movt 0x39 -> VA 0x3999d8); on_zAutoAgain @0x19176c
// loads [ui,#0] setVisible. +0x04 "title" (VA 0x398a84) via
// QLabelC1 PLT 0x30cd8 in setupUi @0x195f2c store [ui,#4]
// @0x19608e; canonical TU has pad_00[0x08] there.
namespace Ui {
struct GuiderLevelPrint {
    QWidget *drop;    // +0x00 "drop"
    QLabel *title;    // +0x04 "title" (setupUi store @0x19608e; QLabelC1 PLT 0x30cd8)
    QWidget *warnWidget;    // +0x08 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint warnWidget)
    QWidget *warnRed;    // +0x0c "warnRed" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint, setupUi @0x195f2c)
    QWidget *warn;    // +0x10 "warn" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *zAutoStop;    // +0x14 "zAutoStop" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *zAutoAgain;    // +0x18 "zAutoAgain" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *back;    // +0x1c "back" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *calibrateWidget;    // +0x20 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint calibrateWidget)
    QLabel *remain; // +0x24 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint remain)
    QLabel *stepTip; // +0x28 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint stepTip)
    QWidget *framePrePrint;    // +0x2c "framePrePrint" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QLabel *step2_tip;     // +0x30 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *step1;    // +0x34 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *step3;    // +0x38 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QLabel *step3_tip;     // +0x3c (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *step2;    // +0x40 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QLabel *step1_tip;     // +0x44 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *line;    // +0x48 "line" (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QWidget *step4;    // +0x4c (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
    QLabel *step4_tip;     // +0x50 (ff_batch11_dialogs.cpp Ui::GuiderLevelPrint)
};
} // namespace Ui

// Offset pins for the spelled Ui::GuiderLevelPrint head above
// (canonical ff_batch11_dialogs.cpp offsets; fail compile on drift).
// Ui::CustomTemp/GuiderFilament/UnloadFilament pins live with those
// structs above (UnloadFilament section).
typedef char Ui_GuiderLevelPrint_drop_at_0x00[__builtin_offsetof(Ui::GuiderLevelPrint, drop) == 0x00 ? 1 : -1];
typedef char Ui_GuiderLevelPrint_calibrate_at_0x20[__builtin_offsetof(Ui::GuiderLevelPrint, calibrateWidget) == 0x20 ? 1 : -1];
typedef char Ui_GuiderLevelPrint_stepTip_at_0x28[__builtin_offsetof(Ui::GuiderLevelPrint, stepTip) == 0x28 ? 1 : -1];
typedef char Ui_GuiderLevelPrint_step4_tip_at_0x50[__builtin_offsetof(Ui::GuiderLevelPrint, step4_tip) == 0x50 ? 1 : -1];

// GuiderStart/GuiderFilament companions: declared here (not on their
// own TU banners) because GuiderLevelPrint slots below reference
// their inst* singletons; no bodies anchored in this TU.
// Stock base is QDialog (_ZTI11GuiderStart base _ZTI7QDialog,
// ff_batch7_app.cpp/ff_batch9_qwidget_thunks.cpp).
class GuiderStart : public QDialog {
public:
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT _ZN11GuiderStart15instGuiderStartE @0x6a2214
    // (declared here via the static member; defined in the owning TU,
    // never here); GuiderLevelPrint::on_back_clicked loads 0x6a2214 (0x191be2).
    static GuiderStart *instGuiderStart;
    // Stock sizeof 0x18 (movs r0,#0x18 before _Znwj in
    // GuiderLevelPrint::on_back_clicked).
    uint8_t pad0[0x18 - sizeof(QDialog)];
    GuiderStart(QWidget *parent = 0);
};

// Stock base is QDialog (_ZTI14GuiderFilament base _ZTI7QDialog,
// ff_batch11_dialogs.cpp/ff_batch8_ui_dialogs.cpp).
class GuiderFilament : public QDialog {
public:
    // _ZN14GuiderFilament18instGuiderFilamentE @0x6a2228, 4B .bss
    // (declared here via the static member; defined in the owning TU,
    // never here); GuiderLevelPrint::on_zAutoStop_clicked loads 0x6a2228 (0x191706).
    static GuiderFilament *instGuiderFilament;
    // Canonical head (ff_batch11_dialogs.cpp GuiderFilament): ui
    // +0x14, m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20,
    // m_retryCount/m_elapsedSec +0x24/+0x28, m_isIdle +0x2c, pad to
    // m_state +0x34, m_stateCountdown/m_extrudeAmount +0x38/+0x3c --
    // total 0x40 matches pad. Names from canonical TU, verified vs
    // stock disasm: doLoadProgress @0x18dfd8 ++[+0x28] (>0x190/>0x258
    // branches) and ++[+0x24] capped >2 @0x18dfe8; ctor @0x18e870
    // str 300,[+0x3c], showFilamentType stores 300,[+0x3c] per type
    // @0x18d4e0 (extrude amount, cf. LoadFilament "G1 E..") and
    // 40 (0x28),[+0x38] @0x18d4ee (0x3c=300 @0x18d4e0, 0x38=40
    // @0x18d4ee in PLA case). m_stateCountdown +0x38 canonical in
    // ff_batch11_dialogs.cpp:786 (showFilamentType @0x18d6e2 40/70;
    // doLoadProgress @0x18e4dc decrements to 0/state=5).
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::GuiderFilament *ui; // +0x14 (ff_batch11_dialogs.cpp Ui::GuiderFilament*, opaque here)
    QTimer *m_timer;    // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;   // +0x20
    int m_retryCount;   // +0x24 (doLoadProgress @0x18dfe8: ++,[+0x24]>2)
    int m_elapsedSec;   // +0x28 (doLoadProgress @0x18dfd8: ++/s)
    bool m_isIdle;      // +0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;        // +0x34
    int m_stateCountdown; // +0x38 (canonical ff_batch11_dialogs.cpp:786; showFilamentType str 40 @0x18d4ee)
    int m_extrudeAmount; // +0x3c (ctor/str 300 @0x18e870, showFilamentType @0x18d4e0)
    GuiderFilament(QWidget *parent = 0);
};

// Stock base is QDialog (_ZTI16GuiderLevelPrint base _ZTI7QDialog,
// ff_batch11_dialogs.cpp). Head: ui +0x14, m_serial +0x18, pad to
// m_remainTime +0x154 (ff_batch11_dialogs.cpp); this TU's pad1 hides
// it, offsets below unchanged.
class GuiderLevelPrint : public QDialog {
public:
    // firmwareExe .symtab: _ZN16GuiderLevelPrint20instGuiderLevelPrintE
    // @0x6a223c, OBJECT GLOBAL sec26 (.bss), size 4 (declared here via
    // the static member; defined in the owning TU, never here);
    // GuiderWifi::on_drop_clicked loads 0x6a223c (0x237baa).
    static GuiderLevelPrint *instGuiderLevelPrint;
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::GuiderLevelPrint *ui; // +0x14
    SerialObject *m_serial;   // +0x18 (ff_batch11_dialogs.cpp)
    // Point block per ff_batch11_dialogs.cpp GuiderLevelPrint ctor
    // @0x193b20 (25*12B floats +0x1c..+0x148, counts +0x148/+0x14c,
    // QTimer* +0x150): layout-only here, no body touches it.
    struct Point { float x, y, z; };
    Point m_points[25]; // +0x1c..+0x148
    int m_cnt1;         // +0x148
    int m_cnt2;         // +0x14c
    QTimer *m_timer;    // +0x150 (ctor new QTimer stored @0x193dc6)
    int m_remainTime;        // +0x154 (ff_batch11_dialogs.cpp)
    int m_levelingFlag158;    // +0x158 (canonical ff_batch11_dialogs.cpp:670; zeroed in doStartLeveling @0x1904d4)
    // Trailing pad to stock sizeof 0x168 (mov.w r0,#0x168 before
    // _Znwj in GuiderWifi::on_drop_clicked); 0x15c..0x167 reserved.
    uint8_t pad2[0x168 - 0x15c];

    GuiderLevelPrint(QWidget *parent = 0);
    void on_zAutoStop_clicked();
    void on_zAutoAgain_clicked();
    void on_back_clicked();
    void on_drop_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00191704
// SYMBOL: _ZN16GuiderLevelPrint20on_zAutoStop_clickedEv
void GuiderLevelPrint::on_zAutoStop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}

// ADDRESS: FIRMWAREEXE 0x0019174c
// SYMBOL: _ZN16GuiderLevelPrint21on_zAutoAgain_clickedEv
void GuiderLevelPrint::on_zAutoAgain_clicked()
{
    ui->calibrateWidget->setVisible(true);
    ui->warnWidget->setVisible(false);
    ui->drop->setVisible(false);
    QTimer::singleShot(10, this, "1doStartLeveling()"); // .rodata @0x3bc03c (movw/movt @0x191774); GuiderLevelPrint slot 6 (qt4-metaobjects.json)
}

// ADDRESS: FIRMWAREEXE 0x00191be0
// SYMBOL: _ZN16GuiderLevelPrint15on_back_clickedEv
void GuiderLevelPrint::on_back_clicked()
{
    if (!GuiderStart::instGuiderStart) {
        GuiderStart::instGuiderStart = new GuiderStart(0);
    }
    GuiderStart::instGuiderStart->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00191c24
// SYMBOL: _ZN16GuiderLevelPrint15on_drop_clickedEv
void GuiderLevelPrint::on_drop_clicked()
{
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
        GuiderFilament::instGuiderFilament->setVisible(true);
    }
    close();
}


// ============================================================
// SetFanDialog (STT_FILE setFanDialog.cpp; real-Qt dtor, VA-sorted slot)
// Stock -O2 under QT_NO_EXCEPTIONS. Real QDialog head ends at +0x14 (ui first member).
// Singleton slot sits 16B after the TU file-local ICON_PATH above (_ZL9ICON_PATH
// @0x6a2284; inst @0x6a2294), canonical ff_batch11_print_wifi.cpp. Bound here in
// rebrew-functions.toml (FUNCTION RELOC). No second ICON_PATH: this block reuses
// the definition in the NetworkStatic block above.
// ============================================================
// == setFanDialog.cpp: SetFanDialog::~SetFanDialog 0x0019a7ec (real-Qt body, VA-sorted here)
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
class QToolButton; // pointer-only in Ui::SetFanDialog below (no <QtGui/QToolButton> in this TU's Qt branch)
namespace Ui {
// Full 8-slot layout per include/classes/SetFanDialog.h
// (::Ui_SetFanDialog, setupUi @0x19ac20 per-slot str +
// setObjectName + ctor PLT; Ui::SetFanDialog typedef there).
// ff_batch11_dialogs.cpp spells only the +0x04 prefix it touches;
// spelling all eight 4B slots here is size-only (dtor deletes ui,
// no member access), codegen unchanged.
struct SetFanDialog {
    QWidget *onePagewidget;    // +0x00 "onePagewidget"
    QLabel *labelChamberFan;   // +0x04 "labelChamberFan"
    QLabel *chamberFan;        // +0x08 "chamberFan"
    QToolButton *chamberInc;   // +0x0c "chamberInc"
    QLabel *clearFan;          // +0x10 "clearFan"
    QToolButton *clearFanSwitch; // +0x14 "clearFanSwitch"
    QToolButton *chamberDec;   // +0x18 "chamberDec"
    QToolButton *toolButton;   // +0x1c "toolButton"
};
} // namespace Ui

class SetFanDialog : public QDialog {
public:
    static SetFanDialog *instSetFanDialog;
    Ui::SetFanDialog *ui; // +0x14
    virtual ~SetFanDialog();
};

// ADDRESS: FIRMWAREEXE 0x0019a7ec
// SYMBOL: _ZN12SetFanDialogD1Ev
SetFanDialog::~SetFanDialog()
{
    qCritical() << "../source/dialog/setFanDialog.cpp" << "~SetFanDialog";
    SetFanDialog **instSlot = reinterpret_cast<SetFanDialog **>(reinterpret_cast<char *>(&ICON_PATH) + 16);
    Ui::SetFanDialog *oldUi = ui;
    *instSlot = 0;
    delete oldUi;
}
#endif

// ============================================================
// CompletePrintDialog (STT_FILE completePrintDialog.cpp; class decl with bodies below)
// ============================================================
// == completePrintDialog.cpp: CompletePrintDialog 0x002352dc..0x002354e0 (stub bodies below; setLabelText/D1 in the real-Qt block after this section)
// Stock base is QDialog (_ZTI19CompletePrintDialog base _ZTI7QDialog,
// ff_batch9_qwidget_thunks.cpp), not QWidget.
enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2, Icon_Type_3 = 3 };

// Canonical Ui head (setupUi @0x235b58 stores widget/title/label/
// icon/close/next at +0x00/+0x04/+0x08/+0x0c/+0x10/+0x14; ctor PLTs
// type close/next as QToolButton -- include/classes/
// CompletePrintDialog.h). Spelled once here (stub branch); the
// tail real-Qt block reuses it instead of a second definition.
class Ui_CompletePrintDialog {
public:
    QWidget *widget;       // +0x00 "widget"
    QLabel *title;         // +0x04 "title"
    QLabel *label;         // +0x08 "label"
    QLabel *icon;          // +0x0c "icon"
    QToolButton *close;    // +0x10 "close"
    QToolButton *next;     // +0x14 "next"
};

class CompletePrintDialog : public QDialog {
public:
    void sig_next();
    void sig_close();
    Ui_CompletePrintDialog *ui; // +0x14 (ctor str [this,#20] @0x2356d2)

    void setStateClear();
    void on_close_clicked();
    void on_next_clicked();
    void setLabelText(Icon_Type type, QString text);
    virtual ~CompletePrintDialog();
};

// ADDRESS: FIRMWAREEXE 0x002354a4
// SYMBOL: _ZN19CompletePrintDialog13setStateClearEv
void CompletePrintDialog::setStateClear()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354b8
// SYMBOL: _ZN19CompletePrintDialog16on_close_clickedEv
void CompletePrintDialog::on_close_clicked()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x002354cc
// SYMBOL: _ZN19CompletePrintDialog15on_next_clickedEv
void CompletePrintDialog::on_next_clicked()
{
    sig_next();
    close();
}

// ============================================================
// CompletePrintDialog setLabelText/D1 (STT_FILE completePrintDialog.cpp; real-Qt bodies, VA-sorted slots)
// ============================================================
// == completePrintDialog.cpp: CompletePrintDialog 0x002352dc..0x002354e0 (setLabelText/D1 real-Qt bodies, VA-sorted here; stub bodies in class section below)
#if defined(__has_include) && __has_include(<QtGui/QDialog>)
// CompletePrintDialog (completePrintDialog.cpp TU), real-Qt branch
// only: setLabelText @0x2352dc / D1 @0x2354e0 in this VA-sorted
// real-Qt block below the stub section (stub-branch CompletePrintDialog at the
// VA-ordered section owns setStateClear/on_*_clicked under the
// default no-Qt cflags; these two VAs record the Qt cflags set).
// The stub-section class above already mangles as
// CompletePrintDialog, so this branch declares the Ui head +
// Icon_Type and defines the two bodies against that class via
// the QDialog-derived head: ui is the first derived member in
// the real-Qt layout (+0x14, include/classes/
// CompletePrintDialog.h); ui at +0x14 on the stub-section class
// above (stub bodies never touch it; this block's bodies load
// icon [ui,#12] / label [ui,#8]). Ui head ::Ui_CompletePrintDialog
// is spelled once with the stub-section class (void* close/next
// slots typed QToolButton* per setupUi ctor PLTs + header).
// PLT evidence (stock GOT):
// 0x314ac QWidget::move(const QPoint&) on [ui,#8] label with
// QPoint{8,90}/{8,40} by value, 0x2fce4 QString::fromAscii
// temp, 0x2fe38 QWidget::setStyleSheet, 0x300f8
// QLabel::setText. Icon_Type decl lives with the class above.
// Case->body mapping from stock tbb table @0x2352ea (entries
// 5f 75 31 02, PC 0x2352ee) + block contents: case0 hide/move(8,40)
// @0x2353ac, case1 fail-sheet @0x2353d8, case2 success @0x235350,
// case3 success @0x2352f2, default (bhi) success @0x235436. Each
// success block is duplicated in stock (not fallthrough-shared:
// GCC 4.9 emits 456B/173 insns only with per-case bodies).

// ADDRESS: FIRMWAREEXE 0x002352dc
// SYMBOL: _ZN19CompletePrintDialog12setLabelTextE9Icon_Type7QString
void CompletePrintDialog::setLabelText(Icon_Type type, QString text)
{
    switch (type) {
    case Icon_Type_0:
        ui->icon->setVisible(false);
        ui->label->move(QPoint(8, 40));
        break;
    case Icon_Type_1:
        ui->icon->setVisible(true);
        ui->label->move(QPoint(8, 90));
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/fail.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case Icon_Type_2:
        ui->icon->setVisible(true);
        ui->label->move(QPoint(8, 90));
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    case Icon_Type_3:
        ui->icon->setVisible(true);
        ui->label->move(QPoint(8, 90));
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    default:
        ui->icon->setVisible(true);
        ui->label->move(QPoint(8, 90));
        ui->icon->setStyleSheet("QLabel{background-image: url(:/res/icon/dialog/success.png);background-repeat: no-repeat;background-position: center;}");
        break;
    }
    ui->label->setText(text);
}

// ADDRESS: FIRMWAREEXE 0x002354e0
// SYMBOL: _ZN19CompletePrintDialogD1Ev
CompletePrintDialog::~CompletePrintDialog()
{
    qCritical() << "../source/dialog/completePrintDialog.cpp" << "~CompletePrintDialog";
    Ui_CompletePrintDialog *oldUi = ui;
    // instCompletePrintDialog @0x6a24c8; in this TU's layout the
    // ICON_PATH anchor sits 4B below it (stock: movw/movt
    // 0x6a24c4 then str [r3,#4]), unlike the +16 siblings.
    CompletePrintDialog **instSlot = reinterpret_cast<CompletePrintDialog **>(reinterpret_cast<char *>(&ICON_PATH) + 4);
    *instSlot = 0;
    delete oldUi;
}
#endif

// ============================================================
// GuiderWifi (STT_FILE guiderWifi.cpp; decls+bodies below)
// ============================================================
// == guiderWifi.cpp: GuiderWifi 0x0023773c..0x0023b348 (decls+bodies below)
// firmwareExe .symtab: _ZN15WaitMovieDialog19instWaitMovieDialogE
// @0x6a1dfc, OBJECT GLOBAL sec26 (.bss), size 4 (declared below via
// the static member; defined in the owning TU, never here);
// GuiderWifi::closeOneLabelDialog @0x23773c loads 0x6a1dfc
// (movw 0x1dfc / movt 0x6a). Declared via WaitMovieDialog so the
// reference emits the same anchor as sibling TUs (ff_batch8_final_o2.cpp).
// Stock base is QDialog (_ZTI15WaitMovieDialog base _ZTI7QDialog).
class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

namespace Ui {
// Ui_GuiderWifi::setupUi @0x23e188 store+setObjectName offsets
// (cf. ff_batch8_final_o2.cpp Ui): +0x04 "label_2" (QLabelC1
// 0x30cd8, store @0x23e2f2), +0x08 "tableWidget" (QTableWidgetC1
// PLT 0x2fed8, store @0x23e396), +0x0c "chooseTip" (QLabelC1,
// store @0x23e442), +0x10 "showIp" (QLabelC1, store @0x23e62a),
// +0x18 "labelPage" (QToolButtonC1 0x2efc8, store @0x23e854),
// +0x1c "up" (QToolButtonC1, store @0x23e8fe), +0x20 "down"
// (QToolButtonC1, store @0x23e9ac), +0x24 "network_wifi_icon"
// (QLabelC1, store @0x23ea7c), +0x28 "network_wifi" (QToolButtonC1,
// store @0x23eb12), +0x2c "title_2" (QLabelC1, store @0x23ec18),
// +0x30 "drop" (QPushButtonC1 0x322c8, store @0x23ecb8). Pointer
// types follow the setupUi ctor PLT per slot (canonical
// ff_batch8_final_o2.cpp spells QWidget* throughout; same size).
struct GuiderWifi {
    QWidget *heatWidget;  // +0x00 "heatWidget" (Ui_GuiderWifi::setupUi @0x23e188)
    QLabel *label_2;      // +0x04 "label_2"
    QWidget *tableWidget; // +0x08 "tableWidget"
    QLabel *chooseTip;    // +0x0c "chooseTip"
    QLabel *showIp;       // +0x10 "showIp"
    QWidget *widgetPage;  // +0x14 "widgetPage" (ff_batch8_final_o2.cpp Ui)
    QWidget *labelPage;   // +0x18 "labelPage"
    QWidget *up;          // +0x1c "up"
    QWidget *down;        // +0x20 "down"
    QLabel *network_wifi_icon; // +0x24 "network_wifi_icon"
    QWidget *network_wifi;     // +0x28 "network_wifi"
    QLabel *title_2;      // +0x2c "title_2"
    QWidget *drop;        // +0x30 "drop"
    // +0x34 per Ui_GuiderWifi::setupUi @0x23e188: store [ui,#0x34]
    // after setObjectName "switchWifi" @0x23ea80 (VA 0x3a1fac);
    // closeKeyboard/enableSwitch load ui+0x34 @0x237830. Kept
    // QWidget*: setEnabled is a QWidget stub method in this TU.
    QWidget *switchWifi; // +0x34 "switchWifi"
};
} // namespace Ui

// Stock base is QDialog (_ZTI10GuiderWifi base _ZTI7QDialog,
// ff_batch11_dialogs.cpp; ff_batch7_app.cpp notes m_scanning +0x68,
// total 0x7c). Head pad0 covers ui slot +0x14 (ff_batch10_ui_core.cpp
// GuiderWifi : QDialog ui +0x14, m_wifi +0x64; _ZTV10GuiderWifi 264B
// @0x3e6938, slot 13 _ZN7QDialog10setVisibleEb).
class GuiderWifi : public QDialog {
public:
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::GuiderWifi *ui;                          // +0x14
    uint8_t pad1[0x10];
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> 0x30)
    uint8_t pad2[0x08];
    QString m_connectedSsid;                    // +0x38 (changeUIForWIFIConnected @0x237b80: strb [r4,#0x78]=1 after assign)
    WIFINAMESPACE::WifiInfo m_wifiInfo;         // +0x3c (0x24B -> +0x60); pad3 shrinks 0x24->0x04, m_wifi stays +0x64
    uint8_t pad3[0x04];
    WIFINAMESPACE::Wifi *m_wifi;                // +0x64 (doInitWifi @0x237600)
    bool m_isScanning;                          // +0x68 (endInitWiFiListAndShow @0x237820: strb [r4,#0x68]=0; ff_batch7_app.cpp m_scanning)
    uint8_t pad4[3];
    int m_pageIndex;                            // +0x6c (page index; getShowList reads +0x70 pageSize below)
    int m_pageSize;                             // +0x70 (ctor str 7 @0x23a310; getShowList ldr [r4,#112])
    int m_showListCount;                        // +0x74 (getShowList str [r4,#116] @0x239b0a, ff_batch8_final_o2.cpp)
    bool m_isConnecting;                        // +0x78 (ff_batch11_dialogs.cpp canonical GuiderWifi)

    void sig_hideOneLableDialog();
    void changeUIForWIFIConnecting();
    void getWIFIList();
    void getShowList(int page);

    void closeOneLabelDialog();
    void endInitWiFiListAndShow();
    void closeKeyboard();
    void enableSwitch();
    void changeUIForWIFIConnected(QString ssid);
    void on_drop_clicked();
    void connectedEapWifi();
    void startInitWiFiList();
};

typedef char GuiderWifi_ui_at_0x14[__builtin_offsetof(GuiderWifi, ui) == 0x14 ? 1 : -1];
typedef char GuiderWifi_m_apList_at_0x28[__builtin_offsetof(GuiderWifi, m_apList) == 0x28 ? 1 : -1];
typedef char GuiderWifi_m_connectedSsid_at_0x38[__builtin_offsetof(GuiderWifi, m_connectedSsid) == 0x38 ? 1 : -1];
typedef char GuiderWifi_m_wifiInfo_at_0x3c[__builtin_offsetof(GuiderWifi, m_wifiInfo) == 0x3c ? 1 : -1];
typedef char GuiderWifi_m_wifi_at_0x64[__builtin_offsetof(GuiderWifi, m_wifi) == 0x64 ? 1 : -1];
typedef char GuiderWifi_m_isScanning_at_0x68[__builtin_offsetof(GuiderWifi, m_isScanning) == 0x68 ? 1 : -1];
typedef char GuiderWifi_m_isConnecting_at_0x78[__builtin_offsetof(GuiderWifi, m_isConnecting) == 0x78 ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x0023773c
// SYMBOL: _ZN10GuiderWifi19closeOneLabelDialogEv
void GuiderWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00237820
// SYMBOL: _ZN10GuiderWifi22endInitWiFiListAndShowEv
void GuiderWifi::endInitWiFiListAndShow()
{
    sig_hideOneLableDialog();
    m_isScanning = false;
}

// ADDRESS: FIRMWAREEXE 0x00237830
// SYMBOL: _ZN10GuiderWifi13closeKeyboardEv
void GuiderWifi::closeKeyboard()
{
    ui->switchWifi->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x0023783c
// SYMBOL: _ZN10GuiderWifi12enableSwitchEv
void GuiderWifi::enableSwitch()
{
    ui->switchWifi->setEnabled(true);
}

// ADDRESS: FIRMWAREEXE 0x00237b80
// SYMBOL: _ZN10GuiderWifi24changeUIForWIFIConnectedE7QString
void GuiderWifi::changeUIForWIFIConnected(QString ssid)
{
    m_connectedSsid = ssid;
    m_isConnecting = true;
    QTimer::singleShot(1000, this, "1closeMovieDialog()"); // .rodata @0x3ac420 (movw/movt @0x237b8c); GuiderWifi slot closeMovieDialog (moc_network_wifi case 1)
}

// ADDRESS: FIRMWAREEXE 0x00237ba8
// SYMBOL: _ZN10GuiderWifi15on_drop_clickedEv
void GuiderWifi::on_drop_clicked()
{
    if (!GuiderLevelPrint::instGuiderLevelPrint) {
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    }
    GuiderLevelPrint::instGuiderLevelPrint->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0023817c
// SYMBOL: _ZN10GuiderWifi16connectedEapWifiEv
void GuiderWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_wifiInfo);
}

// ADDRESS: FIRMWAREEXE 0x0023b348
// SYMBOL: _ZN10GuiderWifi17startInitWiFiListEv
void GuiderWifi::startInitWiFiList()
{
    m_wifi->scan(m_apList);
    getWIFIList();
    getShowList(m_pageIndex);
}

