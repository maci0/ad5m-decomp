#include <stdint.h>
#include <stddef.h>
#include <string>

// Canonical Qt 4.8.6 layout stubs for this TU, cross-checked against
// QMetaObject supers (_ZN<..>16staticMetaObjectE), Ui_*::setupUi
// setObjectName stores, and the asm offsets consumed below:
// MainWindow:QMainWindow; Home/Print/ShowFileList/SetTempDialog/
// NetworkWifi/NetworkEth/NetworkHot/NetworkStatic/NetworkMode/
// CloudDecompressingDialog(Settings):QDialog; SerialObject:QObject.
// Ui_MainWindow (Ui::MainWindow offsets shared with
// ff_batch10_ui_core/ff_batch11_mainwindow): +0x00 centralWidget
// (setupUi @0x5e390), +0x04 guiderWidget
// (setupUi @0x5e305 setObjectName "guiderWidget", QWidget ctor;
// ff_batch11_mainwindow.cpp), +0x08 btnNext08 ("Next" setText in
// doGuiderTranlate), +0x0c..+0x40 languageWidget/btnChinese..
// btnPolish (sibling Ui::MainWindow), +0x44 btnSkip44 ("Skip"),
// +0x48 selectLan (setupUi setObjectName "selectLan", QLabel ctor;
// "Select the language" setText), +0x4c mainWidget (setupUi
// setObjectName "mainWidget", QWidget ctor). showGuiderWidget asm
// @0x46b6c loads ui+0x4c/+0x04/+0x44/+0x48/+0x08 in that spelling;
// only setVisible/move are called here, so QWidget* suffices
// (canonical narrowing per ff_batch11_mainwindow.cpp Ui_MainWindow:
// btnNext08 QToolButton* @+0x08 "Next", language buttons QToolButton*
// @+0x10..+0x40, btnSkip44 QPushButton* @+0x44 "drop", selectLan
// QLabel* @+0x48; +0x0c QWidget* "languageWidget" -- same offsets).
// Ui_Settings: +0x64 "tabNetwork" (QTabWidget*, parent of every
// network page). See ff_batch9_moc14.cpp (NetworkEth moc).

// TU layout: -O2 Qt UI TU (RELOC rows, default project cflags).
// Original TUs (.symtab FILE symbols, VA-contiguous FUNC ranges):
// mainWindow.cpp (MainWindow::showGuiderWidget 0x00046b6c), home.cpp
// (Home::* 0x00062180/0x00062204), showFileList.cpp (ShowFileList::*
// 0x00067ce0..), settings.cpp (Settings::showNetwork* 0x00075ef0..),
// SerialObject.cpp (SerialObject::setVSInfoFilament 0x000b6628),
// networkWifi.cpp (NetworkWifi::connectedEapWifi 0x000e09e4),
// print.cpp (Print::* 0x0012f024..), nimManager.cpp
// (NimManager::registerNimCallBack 0x00254f44),
// uncompressPrint.cpp (CloudDecompressingDialog::closeDialog
// 0x00265d3c). All share -O2 Qt flags (never merge -O0 ffsdk TUs).
// Definitions VA-ordered within each class block (see bodies below).
// Settings::showNetwork* consolidated into settings_ui.cpp (see block
// below); remaining bodies are grouped class-owned within this TU.
// do not merge -O0 here.
// Consolidation boundary: every block below is -O2 Qt (default
// project cflags, RELOC rows), flag-compatible with the others and
// never with -O0 ffsdk TUs. rebrew-functions.toml binds each VA to
// THIS filename, so splitting into the stock names above must go
// through `rebrew source rehome` (destination must define each
// moved VA), never hand moves or hand-editing the toml. Verified runs:
//   MainWindow::showGuiderWidget   0x00046b6c        mainWindow.cpp
//   Home::*                        0x00062180/0x00062204 home.cpp
//   ShowFileList::*                0x00067ce0/0x00067d2c showFileList.cpp
//   SerialObject::setVSInfoFilament 0x000b6628       SerialObject.cpp
//   NetworkWifi::connectedEapWifi  0x000e09e4        networkWifi.cpp
//   Print::*                       0x0012f024..0x001301e8 print.cpp
//   NimManager::registerNimCallBack 0x00254f44       nimManager.cpp
//   CloudDecompressingDialog::closeDialog 0x00265d3c uncompressPrint.cpp
// Blocks stay grouped class-owned (MainWindow declaration first:
// Print and Home blocks use it) and VA-ascending within each class.
// LIBRARY audit 2026-12-15 lane 16 (rebrew 6.154.0, --dry-run
// only): self `match-lib --source-dir <this TU>` (project
// -O2 cflags) matches 12 RELOC/1240B -- exactly the 12
// first-party FUNCTION rows below, 0 LIBRARY rows; never
// --apply from this TU. OrcaServer signals consumed here
// (Print::connectOrcaServer @0x0012f024) are first-party
// FlashForge code (OrcaServer.h contract), not LIBRARY.
// Consolidation probe 2026-12-15 (lane 15, re-probed,
// rebrew 6.154.0): same-file `rebrew source rehome 0x00046b6c=
// src/firmwareexe/ff_batch8_settings_ui.cpp --dry-run` is refused
// (`does not define MainWindow::showGuiderWidget`); explicit-name
// form ...:_ZN10MainWindow16showGuiderWidgetEv is refused
// identically, and `rebrew source binding rebind 0x00046b6c
// src/firmwareexe/ff_batch8_settings_ui.cpp --dry-run` refuses
// .cpp replacements (`outside the target/shared source
// discovery roots`; C control in lib_batch7_paho_mqtt.c binds).
// Splitting blocks into stock-named TUs (mainWindow/home/
// showFileList/settings/SerialObject/networkWifi/print/
// nimManager/uncompressPrint) therefore needs binding-owned
// destinations + toml rehome (out of scope here); blocks stay
// grouped class-owned as above, VA-ascending within each class.

struct QMetaObject {
    // Binary staticMetaObject objects are 16B .rodata (e.g.
    // _ZN10OrcaServer16staticMetaObjectE @0x3e5410 sz16,
    // _ZN10MainWindow16staticMetaObjectE @0x3d2c20 sz16 =
    // {superdata, stringdata, data, extradata}); empty stub was 1B.
    // Same 4-word shape as ff_batch9_moc17.cpp; codegen-neutral
    // here (only QMetaObject::Call + pointers are used).
    const QMetaObject *d_superdata;
    const char *d_stringdata;
    const uint32_t *d_data;
    const void *d_extradata;
    enum Call { InvokeMetaMethod = 0 };
};

namespace Qt {
enum ConnectionType { AutoConnection = 0 };
}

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

class QEvent;
class QTimerEvent;
class QChildEvent;

class QObject {
public:
    // Binary _ZTV10NetworkEth/_ZTV24CloudDecompressingDialog first slots
    // (address point, _ZTV+8): metaObject, qt_metacast, qt_metacall,
    // ~QObject D1, D0, then event/eventFilter/timerEvent/childEvent/
    // customEvent/connectNotify/disconnectNotify/devType, with
    // (QDialog::)setVisible at AP slot 13 = vptr+0x34 (file word 15,
    // _ZTV+0x3c; binary callers load [vptr,#0x34], e.g.
    // showGuiderWidget @0x46b7e). Declaring ~QObject first (previous
    // stub) put qt_metacall/setVisible callers at the right offsets
    // by luck (13 slots either way) but with wrong slot identities.
    // Slots 5..11 are QObject virtuals in binary (e.g. _ZTV10OrcaServer
    // @0x3e5bb8, 56B, AP5 _ZN7QObject5eventEP6QEvent @0x317e4, AP6
    // _ZN7QObject11eventFilterEPS_P6QEvent @0x313c4, AP7..11
    // timerEvent/childEvent/customEvent/connectNotify/disconnectNotify);
    // declaring them here (not on QWidget) keeps their manglings and
    // the QObject-derived stub vtables (SerialObject/OrcaServer/
    // NimManager below) faithful. QWidget only overrides event and
    // adds devType (AP12) / setVisible (AP13).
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
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member,
                        Qt::ConnectionType type = Qt::AutoConnection);
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QCoreApplication {
public:
    static void processEvents(QFlags<QEventLoop::ProcessEventsFlag> flags = QEventLoop::AllEvents);
};

class QMutex {
public:
    // Qt 4.8.6 qmutex.h: QMutexData *d (4B on ARM32). Empty stub was
    // 1B, shifting Print::m_mutex's successor by alignment luck only.
    void *d;
    void lock();
    void unlock();
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QString {
public:
    void *d;
    static void *fromAscii_helper(const char *str, int size);
    QString(const char *s) : d(fromAscii_helper(s, -1)) {}
    ~QString();
};

class QWidget : public QObject {
public:
    // Slots 5..12 in the binary tables above (PLT-resolvable in
    // _ZTV10NetworkEth @0x3da930, 264B: slot5 _ZN7QWidget5eventEP6QEvent
    // @0x2f33c, slot6 _ZN7QDialog11eventFilterEP7QObjectP6QEvent
    // @0x31f34, slot7 _ZN7QObject10timerEventEP11QTimerEvent @0x2f490,
    // slot8 _ZN7QObject10childEventEP11QChildEvent @0x2f04c, slot9
    // _ZN7QObject11customEventEP6QEvent @0x2f728, slot10
    // _ZN7QObject13connectNotifyEPKc @0x2fe9c, slot11
    // _ZN7QObject16disconnectNotifyEPKc @0x31cc8, slot12
    // _ZNK7QWidget7devTypeEv @0x2f668); setVisible is AP slot 13
    // at vptr+0x34 (file word 15, _ZTV+0x3c), matching
    // _ZN7QDialog10setVisibleEb @0x31c1c in _ZTV10NetworkEth.
    // Signatures carry the binary manglings (void* spellings above
    // mangled to nonexistent _ZN7QWidget5eventEPv etc.); slot order
    // unchanged, declaration-only here (no vtable emitted in TU).
    // eventFilter/timerEvent/childEvent/customEvent/connectNotify/
    // disconnectNotify are declared on QObject above (binary slots
    // 6..11; QWidget does not override them, QDialog overrides
    // eventFilter); only the QWidget overrides/new slots remain here.
    virtual bool event(QEvent *e);
    virtual int devType() const;
    virtual void setVisible(bool visible); // AP slot 13, vptr+0x34 (_ZTV+0x3c)
    bool close();
    void update();
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
};

class QDialog : public QWidget {
public:
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    // Binary slot 6 in QDialog-derived vtables is
    // _ZN7QDialog11eventFilterEP7QObjectP6QEvent
    // (e.g. _ZTV10NetworkEth slot6 @0x31f34), not QObject's.
    // Declaration-only here, as the setVisible override below.
    virtual bool eventFilter(QObject *watched, QEvent *event);
    // Binary AP slot 13 in QDialog-derived vtables (_ZTV10NetworkEth
    // word 15, _ZTV24CloudDecompressingDialog word 15) is
    // _ZN7QDialog10setVisibleEb (0x31c1c), not QWidget's (0x30cb4,
    // seen in _ZTV10MainWindow via QMainWindow). Redeclaring the
    // override keeps the stub faithful; call offset vptr+0x34
    // (AP slot 13) is unchanged.
    virtual void setVisible(bool visible);
};

class QMainWindow : public QWidget {
};

class QTabWidget : public QWidget {
public:
    void addTab(QWidget *page, const QString &label);
};

// Canonical Ui::MainWindow widget types (ff_batch11_mainwindow.cpp
// Ui_MainWindow setupUi @0x5e304 ctor PLTs). Forward stubs only:
// Ui members below are pointers, never dereferenced through these
// types in this TU (only QWidget::setVisible/move are called), so
// mangling/codegen is unchanged.
class QLabel : public QWidget {};
class QPushButton : public QWidget {};
class QToolButton : public QWidget {};
class QTimer;
class SerialObject;
class QMovie;
struct Ui_Print;
namespace Ui {
struct Home;
struct SetTempDialog;
} // namespace Ui


// TU layout (class-owned clusters, VA-ascending by body; Settings
// network sub-pages live in settings_ui.cpp, not here):
// MainWindow 0x00046b6c, Home 0x00062180/0x00062204,
// ShowFileList 0x00067ce0/0x00067d2c, SerialObject 0x000b6628,
// NetworkWifi 0x000e09e4, Print 0x0012f024..0x001301e8,
// NimManager 0x00254f44, CloudDecompressingDialog 0x00265d3c.
// Class bodies stay TU-local because their mangled signatures are
// already pinned by rebrew verdicts. MainWindow + OrcaServer decls
// stay above Home/Print bodies that use them; PrintSetInfo sits
// directly above class Print (its only user); all bodies stay in
// this -O2 TU.

// ============================================================
// MainWindow::showGuiderWidget (mainWindow.cpp, 0x00046b6c)
// ============================================================

// _ZTI10OrcaServer @0x3e5bac (12B, .rodata) base _ZTI7QObject
// @0x6a14d8; staticMetaObject @0x3e5410 superdata == QObject's
// @0x6a14b8; _ZTV10OrcaServer @0x3e5bb8 (56B) = QObject slots only.
// Canonical interior: include/classes/OrcaServer.h (signal/slot +
// progress contract) over orca_server.cpp (httplib::Server@+0x08,
// m_downloadProgress@+0x218). Pointer-only here (MainWindow::
// m_orcaServer@+0x148; connectOrcaServer uses string-based
// connect/disconnect only), so the empty stub keeps this TU's
// recorded no-Qt cflags codegen; do not spell the interior here.
class OrcaServer : public QObject {};

// _ZTI10MainWindow @0x3d47fc (12B, .rodata) base _ZTI11QMainWindow
// @0x6a12f8; staticMetaObject @0x3d2c20 superdata ==
// _ZN11QMainWindow16staticMetaObjectE @0x6a1260; _ZTV10MainWindow
// @0x3d4808 (256B).
class MainWindow : public QMainWindow {
public:
    struct Ui {
        QWidget *centralWidget; // +0x00 "centralWidget" (setupUi @0x5e390)
        QWidget *guiderWidget;  // +0x04 "guiderWidget" (setupUi @0x5e305)
        QToolButton *btnNext08; // +0x08 "Next" QToolButton C1 @0x5e436 (ff_batch11_mainwindow.cpp)
        // +0x0c..+0x40 canonical Ui::MainWindow per ff_batch11_mainwindow.cpp
        // (setupUi @0x5e304 ctor/setObjectName): languageWidget QWidget*
        // +0x0c, language QToolButton* +0x10..+0x40 btnChinese..btnPolish
        // (ff_batch10_ui_core spells QPushButton*; pointer-sized either way).
        // Named here (not void* pad) so offsets are evidenced in-TU; only
        // +0x44/+0x48/+0x4c are dereferenced in this TU.
        QWidget *languageWidget; // +0x0c "languageWidget"
        // Language buttons: QToolButton C1 PLT 0x2efc8 per
        // ff_batch11_mainwindow.cpp Ui_MainWindow (setupUi @0x5e304,
        // e.g. +0x10 @0x5e524, +0x40 @0x5eab8); canonical QToolButton*.
        QToolButton *btnChinese;        // +0x10
        QToolButton *btnEnglish;        // +0x14
        QToolButton *btnJapanese;       // +0x18
        QToolButton *btnGerman;         // +0x1c
        QToolButton *btnFrence;         // +0x20 (stock spelling)
        QToolButton *btnSpanish;        // +0x24
        QToolButton *btnKorean;         // +0x28
        QToolButton *btnItaliano;       // +0x2c
        QToolButton *btnPortuguese;     // +0x30
        QToolButton *btnTurkish;        // +0x34
        QToolButton *btnRussian;        // +0x38
        QToolButton *btnChineseTra;     // +0x3c
        QToolButton *btnPolish;         // +0x40 "btnPolish"
        QPushButton *drop;        // +0x44 "drop" QPushButton C1 @0x5eb2e (canonical ff_batch11_mainwindow; was btnSkip44)
        QLabel *selectLan;        // +0x48 "selectLan" QLabel C1 @0x5eba2
        QWidget *mainWidget;    // +0x4c "mainWidget" (setupUi QWidget ctor)
    };
    // Head splits per canonical ff_batch11_mainwindow.cpp MainWindow:
    // SerialObject *m_serial +0x14, QString m_videoFile +0x18 visible
    // only via stub QString (4B) -- named here with offsets evidenced
    // there; pad0 end unchanged so +0x148/+0x198 are identical.
    // +0x28 m_machineStatus split per same canonical TU (Machine_Status
    // enum there, values 0/16; 4B slot, layout-only here, pad ends
    // unchanged so +0x148/+0x198 are identical).
    uint8_t pad_head[0x10];
    SerialObject *m_serial; // +0x14 (canonical; fwd-declared pointer, layout-only here)
    QString m_videoFile;    // +0x18 (stub QString 4B, canonical)
    uint8_t pad_1c[0x28 - 0x1c];
    int m_machineStatus;    // +0x28 (canonical Machine_Status slot, ff_batch11_mainwindow.cpp)
    uint8_t pad0[0x148 - 0x2c];
    OrcaServer *m_orcaServer; // +0x148
    uint8_t pad1[0x4c];
    Ui *ui;                   // +0x198

    // float: binary Home handlers call __aeabi_f2iz (PLT 0x32120) on the
    // result before SetTempDialog ctor (asm 0x621ae/0x62232).
    float getNozzleRightTargetTemp();
    float getBedTargetTemp();
    // firmwareExe .symtab: _ZN10MainWindow14instMainWindowE @0x6a1878,
    // 4B OBJECT GLOBAL sec26 (.bss). No g_mainWindow symbol exists.
    static MainWindow *instMainWindow;
    void guiderInitLanguage();
    void showGuiderWidget();
};


// ADDRESS: FIRMWAREEXE 0x00046b6c
// SYMBOL: _ZN10MainWindow16showGuiderWidgetEv
void MainWindow::showGuiderWidget()
{
    ui->mainWidget->setVisible(false);
    ui->guiderWidget->setVisible(true);
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->setVisible(false);
    ui->selectLan->setVisible(true);
    ui->btnNext08->setVisible(true);
    guiderInitLanguage();
    update();
}

// ============================================================
// Home::on_extruderL_clicked / on_platform_clicked
// ============================================================

enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

// _ZTI13SetTempDialog @0x3db280 (12B, .rodata) base _ZTI7QDialog.
class SetTempDialog : public QDialog {
public:
    // ff_batch11_kb_temp.cpp SetTempDialog: Ui::SetTempDialog* ui
    // (real QDialog base 0x14), int m_maxTemp/m_minTemp/m_curTemp
    // consecutive after it. Stub QDialog base here is vptr-only
    // (4B), so the same members sit pad+0x10/+0x14/+0x18/+0x1c;
    // total pad size unchanged (0x20), offsets preserved.
    uint8_t pad_ui[0x10];
    Ui::SetTempDialog *ui; // stub+0x14 (real +0x14; ff_batch11_kb_temp.cpp Ui::SetTempDialog*)
    int m_maxTemp;  // stub+0x18 (real +0x18)
    int m_minTemp;  // stub+0x1c (real +0x1c)
    int m_curTemp;  // stub+0x20 (real +0x20); pad ends here
    // firmwareExe .symtab: _ZN13SetTempDialog17instSetTempDialogE @0x6a2054,
    // 4B OBJECT GLOBAL sec26 (.bss); ctor _ZN13SetTempDialogC1E11SetTempTypeiP7QWidget.
    static SetTempDialog *instSetTempDialog;
    SetTempDialog(SetTempType type, int temp, QWidget *parent = 0);
};

// _ZTI4Home @0x3d4bac (12B, .rodata) base _ZTI7QDialog; _ZTV4Home
// @0x3d4bb8 (264B).
class Home : public QDialog {
public:
    // ui +0x14 per canonical Ui::Home* (ff_batch11_dialogs.cpp
    // Ui_Home::setupUi @0x65780, Home::ui; ff_batch11_mainwindow.cpp).
    // m_serial @+0x18 / m_tempType @+0x1c per Home.h (ctor getInstance
    // store @0x648a4; on_extruderL/on_platform stores below asm
    // this+0x1c); m_movie @+0x20 + TVOC shown flags @+0x24/+0x25
    // per Home.h canonical (ctor new+store @0x648e6; getTemperature
    // gif toggle @0x6171e/@0x61ade/@0x61cfc). Stub base is
    // vptr-only (4B), so pad[0x10] lands ui at +0x14 (pad[0x14]
    // previously masked m_serial and shifted ui); tail named
    // 1:1 at identical offsets (sizeof installed 0x28 alloc,
    // untouched handlers access only m_tempType).
    uint8_t pad[0x10];
    Ui::Home *ui;           // +0x14
    SerialObject *m_serial; // +0x18 (ctor getInstance store @0x648a4; Home.h)
    SetTempType m_tempType; // +0x1c
    QMovie *m_movie;        // +0x20 (Home.h canonical; ctor store @0x648e6, delete @0x623d8; unaccessed here)
    bool m_tvocOrangeShown; // +0x24 (Home.h canonical)
    bool m_tvocGreenShown;  // +0x25 (Home.h canonical)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)

    bool checkNozzleTemperature();
    bool checkBedTemperature();
    void on_extruderL_clicked();
    void on_platform_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00062180
// SYMBOL: _ZN4Home20on_extruderL_clickedEv
void Home::on_extruderL_clicked()
{
    if (!checkNozzleTemperature())
        return;
    m_tempType = TEMP_EXTRUDER_L;
    if (!SetTempDialog::instSetTempDialog) {
        int temp = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
        SetTempDialog::instSetTempDialog->setVisible(true);
        QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x00062204
// SYMBOL: _ZN4Home19on_platform_clickedEv
void Home::on_platform_clicked()
{
    if (!checkBedTemperature())
        return;
    m_tempType = TEMP_PLATFORM;
    if (!SetTempDialog::instSetTempDialog) {
        int temp = (int)MainWindow::instMainWindow->getBedTargetTemp();
        SetTempDialog::instSetTempDialog = new SetTempDialog(m_tempType, temp, 0);
        SetTempDialog::instSetTempDialog->setVisible(true);
        QObject::connect(SetTempDialog::instSetTempDialog, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ============================================================
// ShowFileList::currentRootPath / copyDestRoot
// ============================================================

enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};

// _ZTI12ShowFileList @0x3d5250 (12B, .rodata) base _ZTI7QDialog.
class ShowFileList : public QDialog {
public:
    // Canonical head per ff_batch11_print_wifi.cpp ShowFileList:
    // QList<QString> m_selectedList +0x14 (4B), pad +0x18 (8B),
    // vector m_queue +0x20 (12B) -> m_fromWhere +0x2c. Stub base is
    // vptr-only here, so pad to +0x14 keeps absolute offsets; named
    // slots are pointer/word-sized stubs (layout-only, untouched).
    uint8_t pad_head[0x10];
    void *m_selectedList;   // +0x14 (QList<QString>* header stub)
    uint8_t pad_18[0x08];   // +0x18
    void *m_queue;          // +0x20 (vector stub, one ptr of 12B)
    uint8_t pad_24[0x08];   // +0x24..+0x2b
    // +0x2c: ctor stores ShowFilesFromWhere arg here (ff_batch10_ui_core.cpp
    // ShowFileList(ShowFilesFromWhere) / flashforge_app_extra.cpp
    // m_fromWhere spelling; currentRootPath/copyDestRoot asm loads
    // [this+0x2c] and tests 0/1/2). Typed ShowFilesFromWhere as in
    // ff_batch10_ui_core.cpp; only =1 (LOCAL) is evidenced in-tree,
    // so no enum values are invented for 0/2.
    ShowFilesFromWhere m_fromWhere; // +0x2c

    QString currentRootPath();
    QString copyDestRoot();
};

// ADDRESS: FIRMWAREEXE 0x00067ce0
// SYMBOL: _ZN12ShowFileList15currentRootPathEv
QString ShowFileList::currentRootPath()
{
    if (m_fromWhere == 2)
        return QString("/data/queue");
    if (m_fromWhere == 0)
        return QString("/media");
    return QString("/data");
}

// ADDRESS: FIRMWAREEXE 0x00067d2c
// SYMBOL: _ZN12ShowFileList12copyDestRootEv
QString ShowFileList::copyDestRoot()
{
    if (m_fromWhere == 1)
        return QString("/media");
    if (m_fromWhere == 0)
        return QString("/data");
    return QString("");
}

// ============================================================
// SerialObject::setVSInfoFilament
// ============================================================

// Layout proven by setVSInfoFilament @0xb6628 / getVSInfoFilament
// @0xb6670 (ff_batch7_extra.cpp, serial_object.cpp): mutex lock at
// this+0x1c8, strb b1->+0x1b5, strb b0->+0x1b4, string assign at
// this+0x1b8, f8->+0x1bc, i12->+0x1c0, i16->+0x1c4. Member names
// b0/b1/f8/i12/i16 are the sibling-TU spellings (no public-name
// evidence in metaObject/.symtab for this plain struct; kept).
struct VirtualSdcardInfo {
    bool b0;                  // +0x00 (strb [this+0x1b4])
    bool b1;                  // +0x01 (strb [this+0x1b5])
    uint8_t pad[2];           // +0x02
    std::string name;         // +0x04 (assign at this+0x1b8)
    float f8;                 // +0x08 (str [this+0x1bc])
    int i12;                  // +0x0c (str [this+0x1c0])
    int i16;                  // +0x10 (str [this+0x1c4])
};
class SerialObject : public QObject {
public:
    // Head splits per canonical serial_object.cpp: m_homedStatus
    // bool +0x1b0 (setHomedStatus). Named here so the +0x1b4 tail
    // offset is evidenced in-TU; pad end unchanged.
    uint8_t pad0[0x1b0 - 0x04];
    bool m_homedStatus;     // +0x1b0 (serial_object.cpp)
    uint8_t pad0b[0x03];    // +0x1b1..+0x1b3
    VirtualSdcardInfo m_vsInfo; // +0x1b4 (20B -> +0x1c8; ff_batch7_extra.cpp)
    QMutex m_vsMutex;           // +0x1c8 (canonical spelling: ff_batch7_extra.cpp getVSInfoFilament, serial_object.cpp)

    void setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s);
};

// ADDRESS: FIRMWAREEXE 0x000b6628
// SYMBOL: _ZN12SerialObject17setVSInfoFilamentEbbfiiSs
void SerialObject::setVSInfoFilament(bool b1, bool b2, float f1, int i1, int i2, std::string s)
{
    m_vsMutex.lock();
    m_vsInfo.b1 = b2;
    m_vsInfo.f8 = f1;
    m_vsInfo.i12 = i1;
    m_vsInfo.i16 = i2;
    m_vsInfo.b0 = b1;
    m_vsInfo.name = s;
    m_vsMutex.unlock();
}

// ============================================================
// NetworkWifi::connectedEapWifi
// ============================================================

namespace WIFINAMESPACE {
// Canonical WifiInfo layout (wifi_info.cpp, ff_batch11_print_wifi.cpp):
// QString m_ssid +0x00, m_password +0x04, m_identity +0x08,
// eap_method +0x0c, eap_phase_authentication +0x10, WifiLockFlag
// +0x14, WifiSignalLevel +0x18, WI_FI_key_mgmt +0x1c, m_connect
// +0x20; sizeof 0x24 on ARM32 (ptr-sized QString stub). Previous
// pad[0x20] truncated m_connect and put m_wifi at +0x5c, not +0x64.
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };

class WifiInfo {
public:
    ::QString m_ssid;                      // +0x00
    ::QString m_password;                  // +0x04
    ::QString m_identity;                  // +0x08
    eap_method m_eapMethod;              // +0x0c
    eap_phase_authentication m_eapPhase2;// +0x10
    WifiLockFlag m_locked;               // +0x14
    WifiSignalLevel m_signalLevel;       // +0x18
    WI_FI_key_mgmt m_wifiMgmt;           // +0x1c
    ::QString m_connect;                   // +0x20
};
class Wifi {
public:
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
};
}

// _ZTI11NetworkWifi @0x3d94c4 (12B, .rodata) base _ZTI7QDialog;
// _ZTV11NetworkWifi @0x3d94d0 (264B).
class NetworkWifi : public QDialog {
public:
    // .symtab _ZN11NetworkWifi15instNetworkWifiE @0x6a1e2c, 4B sec26 (.bss).
    static NetworkWifi *instNetworkWifi;
    // Head per canonical ff_batch11_print_wifi.cpp NetworkWifi:
    // Ui *ui +0x14 (stub QDialog base vptr-only, so pad to +0x14);
    // m_wifiStationStatusCache int +0x24 (ctor stores
    // getWifiStationStatus). Only m_wifi/m_info touched below.
    struct Ui {
        uint8_t pad_00[0x14];
        QWidget *widgetPage; // +0x14 "widgetPage" (Ui_NetworkWifi::setupUi @0xe3acc; hideOneLableDialog @0xdf9fc loads [this+0x14] then [ui+0x14])
    };
    uint8_t pad0[0x10];
    Ui *ui;                 // +0x14 (Ui_NetworkWifi* canonical)
    // +0x18/+0x1c: two QString members per ctor @0xdd068 (canonical
    // ff_batch11_print_wifi.cpp keeps pad: real QString regresses
    // hideOneLableDialog; here unnamed, layout-only, size preserved).
    uint8_t pad_18[0x0c];   // +0x18..+0x23 (two QString slots, kept pad per print_wifi note)
    int m_wifiStationStatusCache; // +0x24 (Config::getWifiStationStatus cache, ctor @0xdd038)
    uint8_t pad_28[0x14];   // +0x28..+0x3b
    WIFINAMESPACE::WifiInfo m_info; // +0x3c (sizeof 0x24 -> +0x60)
    QTimer *m_wifiTimer;    // +0x60 (print_wifi: ctor new QTimer)
    WIFINAMESPACE::Wifi *m_wifi;    // +0x64 (connectedEapWifi asm)
    // Tail per canonical ff_batch11_print_wifi.cpp NetworkWifi (ctor-zeroed bools @0xdd302.. + paging ints):
    bool m_flag68;          // +0x68 (closeMovieDialog @0xdfa5c early-out while set)
    bool m_flag69;          // +0x69 (startSearchWifi @0xdd634 bails while set)
    bool m_flag6a;          // +0x6a (timerOut @0xe1418 clears while stopping m_wifiTimer)
    bool m_flag6b;          // +0x6b (timerOut @0xe1420: if set, clear and return)
    bool m_flag6c;          // +0x6c (set after list refresh; itemClicked @0xe0a16 bails while set)
    uint8_t pad_6d[0x70 - 0x6d];
    int m_curPage;          // +0x70 (on_up_pressed @0xe00be / on_down_pressed @0xe15ce)
    int m_perPage;          // +0x74 (ctor stores 6 @0xdd1dc; getShowList page size)
    int m_wifiListSize;     // +0x78 (getShowList @0xddcc2 stores scan-list size)
    int m_pageCount;        // +0x7c (ctor 1; getShowList size/perPage+1)
    void *m_showList;       // +0x80 (QList<WifiInfo*> canonical; void* stub keeps connectedEapWifi codegen)
    int m_connectState;     // +0x84 (handleReceiveData @0xe2106 branches on 1/2; canonical sizeof end 0x88)

    NetworkWifi(QWidget *parent = 0);
    void changeUIForWIFIConnecting();
    void connectedEapWifi();
};

// ADDRESS: FIRMWAREEXE 0x000e09e4
// SYMBOL: _ZN11NetworkWifi16connectedEapWifiEv
void NetworkWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_info);
}

// ============================================================
// Print::connectOrcaServer / getPrintSetInfo / setPrintSetInfo
// (print.cpp, 0x0012f024..0x001301e8; PrintSetInfo decl here,
// adjacent to its only user; MainWindow decl above)
// ============================================================
// Canonical spelling per ff_batch11_print_wifi.cpp/print_ui.cpp:
// s_0 +0x00, u0..u10 +0x04..+0x2c, s_1 +0x30, s_2 +0x34 (0x38 total).
// EXCLUDE_OBJECT + Print::m_exclude per include/classes/
// DrawWidget.h canonical (same spellings/offsets, dtor
// @0x150340): print_ui canonical Print carries
// QList<EXCLUDE_OBJECT> m_exclude at +0x424 (one QListData*
// header word on ARM32). Spelled here layout-only (no member
// touched in this TU, so codegen is unchanged) so Print's tail
// past m_printSetInfo (+0x3ec..+0x423) is not opaque; pad_3e9
// sized to m_printSetInfo start is unchanged. The full
// DrawWidget.h header is not included: it pulls real
// <QtCore/QList>/<QtGui/QDialog> and would collide with this
// TU's stub Qt bases under the recorded no-Qt cflags.
struct EXCLUDE_OBJECT {
    std::string s_0;    // +0x00 (DrawWidget.h canonical; dtor refcount @0x150358)
    bool b_04;          // +0x04 (strb @0x13ca58/@0x13ba2a)
    uint32_t pair_08[0x02]; // +0x08..+0x0f copied as one 8B block
                           // (ldmia/stmia {r0,r1} @0x13ca48/@0x13ba1a);
                           // dtor @0x150340 touches only +0x00/+0x14,
                           // so no string member here (DrawWidget.h)
    bool b_10;          // +0x10 (strb @0x13ca62/@0x13ba34)
    uint8_t reserved_11[0x03]; // +0x11..+0x13 (no access evidenced)
    std::string s_1;    // +0x14 (dtor refcount first @0x150340)
};

// QList header stub (one Data* word, 4B on ARM32; same shape as
// print_ui.cpp QListData/QList). No list operation is called in
// this TU, so mangling/codegen is unchanged.
struct QListData_Ptr { void *d; };
template <typename T>
struct QList_Small {
    QListData_Ptr *d;
};
typedef QList_Small<EXCLUDE_OBJECT> PrintExcludeList;

struct PrintSetInfo {
    std::string s_0;    // +0x00 (4B pre-C++11 ABI string head)
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..+0x2c
    std::string s_1;    // +0x30
    std::string s_2;    // +0x34
};

// _ZTI5Print @0x3ddd2c (12B, .rodata) base _ZTI7QDialog;
// _ZTV5Print @0x3ddd38 (264B).
class Print : public QDialog {
public:
    // Splits per canonical ff_batch11_print_wifi.cpp Print
    // (m_recoveryTimer +0x14, Ui_Print* ui +0x2c, QMutex +0x50;
    // stub-base pads above keep absolute offsets identical).
    uint8_t pad_head[0x10];
    QTimer *m_recoveryTimer;      // +0x14 (QTimer* in print_wifi/print_ui.cpp)
    uint8_t pad_18[0x14];
    Ui_Print *ui;                 // +0x2c (Ui_Print* in print_wifi/print_ui.cpp)
    uint8_t pad_30[0x20];
    QMutex m_mutex;               // +0x50
    // Splits per canonical print_ui.cpp Print (offsets identical;
    // no added member touched in this TU): m_serial +0x60,
    // m_bPrepared +0x65, calib/detail flags +0x98/+0x99, m_dataReply
    // +0xa5, m_autoCalibClose_a6/a7/a8 +0xa6..+0xa8, m_tvocMovie
    // +0xb0 + orange/green +0xb4/+0xb5, m_speed +0xb8, m_zOffset
    // +0xbc, m_zOffsetBase +0xc0, m_progressValue +0x100,
    // m_printStatus +0x110, m_tempType +0x118 (Print.h/print_ui.cpp
    // canonical), m_coolFan/m_chamberFan region +0x3dc.
    uint8_t pad_54[0x0c];
    SerialObject *m_serial;       // +0x60 (canonical)
    uint8_t pad_64[0x01];
    bool m_bPrepared;             // +0x65
    uint8_t pad_66[0x32];
    bool m_autoCalibEveryPrint;   // +0x98
    bool m_detailShown;           // +0x99
    uint8_t pad_9a[0x0b];
    bool m_dataReply;             // +0xa5
    bool m_autoCalibClose_a6;     // +0xa6
    bool m_autoCalibClose_a7;     // +0xa7
    bool m_autoCalibClose_a8;     // +0xa8
    uint8_t pad_a9[0x07];
    QMovie *m_tvocMovie;          // +0xb0 (canonical)
    bool m_tvocOrangeShown;       // +0xb4
    bool m_tvocGreenShown;        // +0xb5
    uint8_t pad_b6[0x02];
    int m_speed;                  // +0xb8
    float m_zOffset;              // +0xbc
    float m_zOffsetBase;          // +0xc0
    uint8_t pad_c4[0x3c];
    int m_progressValue;          // +0x100
    uint8_t pad_104[0x0c];
    int m_printStatus;            // +0x110
    uint8_t pad_114[4];           // +0x114..+0x117 (Print.h canonical)
    SetTempType m_tempType;       // +0x118 (Print.h/print_ui.cpp canonical; on_extruderL str.w 2/on_platform str.w 3)
    uint8_t pad_11c[0x3dc - 0x11c];
    float m_coolFan;              // +0x3dc
    uint8_t pad_3e0[0x01];
    bool m_coolFanFlag;           // +0x3e1
    uint8_t pad_3e2[0x02];
    float m_chamberFan;           // +0x3e4
    bool m_chamberFanFlag;        // +0x3e8
    uint8_t pad_3e9[0x03];
    PrintSetInfo m_printSetInfo;  // +0x3ec (0x38 -> +0x424)
    PrintExcludeList m_exclude;   // +0x424 (QList<EXCLUDE_OBJECT> header word; print_ui.cpp Print tail)

    void getPrintSetInfo(PrintSetInfo &info);
    void setPrintSetInfo(PrintSetInfo &info);
    void connectOrcaServer(bool enable);
};
// Print tail pins (print_ui.cpp canonical Print offsets; stub-base
// pads keep absolute offsets): fail compile if the tail drifts.
// ILP32-only: std::string heads are 4B pre-C++11 ABI on ARM32 but
// 8B on LP64 hosts; offsets below are ARM32 evidence (cf. the
// __SIZEOF_POINTER__==4 guards in ff_batch10_ui_core.cpp).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char batch8_assert_printSetInfo[(offsetof(Print, m_printSetInfo) == 0x3ec) ? 1 : -1];
typedef char batch8_assert_printExclude[(offsetof(Print, m_exclude) == 0x424) ? 1 : -1];
typedef char batch8_assert_printExcludeObject_b04[(offsetof(EXCLUDE_OBJECT, b_04) == 0x04) ? 1 : -1];
typedef char batch8_assert_printExcludeObject_pair08[(offsetof(EXCLUDE_OBJECT, pair_08) == 0x08) ? 1 : -1];
typedef char batch8_assert_printExcludeObject_b10[(offsetof(EXCLUDE_OBJECT, b_10) == 0x10) ? 1 : -1];
typedef char batch8_assert_printExcludeObject_s1[(offsetof(EXCLUDE_OBJECT, s_1) == 0x14) ? 1 : -1];
typedef char batch8_assert_printExcludeObject_size[(sizeof(EXCLUDE_OBJECT) == 0x18) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x0012f024
// SYMBOL: _ZN5Print17connectOrcaServerEb
void Print::connectOrcaServer(bool enable)
{
    if (enable) {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sig_printAction(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::connect(MainWindow::instMainWindow->m_orcaServer, "2sig_printStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    } else {
        if (MainWindow::instMainWindow->m_orcaServer) {
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sig_printAction(std::string)", this, "1doAppPrintAction(std::string)");
            QObject::disconnect(MainWindow::instMainWindow->m_orcaServer, "2sig_printStateClear(std::string)", this, "1doPrintStateClear(std::string)");
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x00130168
// SYMBOL: _ZN5Print15getPrintSetInfoER12PrintSetInfo
void Print::getPrintSetInfo(PrintSetInfo &info)
{
    m_mutex.lock();
    info = m_printSetInfo;
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x001301e8
// SYMBOL: _ZN5Print15setPrintSetInfoER12PrintSetInfo
void Print::setPrintSetInfo(PrintSetInfo &info)
{
    m_mutex.lock();
    m_printSetInfo = info;
    m_mutex.unlock();
}

// ============================================================
// NimManager::registerNimCallBack
// ============================================================

// Real symbols in firmwareExe .symtab (no nim_reg_cb*/nim_cb* exist):
// registers are extern "C" nim_talk_reg_receive_cb, nim_talk_reg_ack_cb,
// nim_data_sync_reg_complete_cb, nim_client_reg_disconnect_cb,
// nim_client_reg_auto_relogin_cb, nim_client_reg_kickout_cb,
// nim_client_reg_multispot_login_notify_cb,
// nim_subscribe_event_reg_batch_push_event_cb (tail call),
// nim_subscribe_event_reg_push_event_cb. Callbacks are mangled free
// functions NimReceiveMsgCB/NimSendMsgCB/NimSyncDataCB/NimDisconnectCB/
// NimAutoReloginCB/NimKickOutCB/NimMultispotCB/NimSubscribeBathPushCB/
// NimSubscribePushCB — declared with their real signatures so the
// relocations name the binary's symbols (registerNimCallBack @0x254f44).
enum NIMDataSyncType {};
enum NIMDataSyncStatus {};
extern "C" {
void nim_talk_reg_receive_cb(const char *, void (*)(const char *, const char *, const void *), void *);
void nim_talk_reg_ack_cb(const char *, void (*)(const char *, const void *), void *);
void nim_data_sync_reg_complete_cb(void (*)(NIMDataSyncType, NIMDataSyncStatus, const char *, const void *), void *);
void nim_client_reg_disconnect_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_auto_relogin_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_kickout_cb(const char *, void (*)(const char *, const void *), void *);
void nim_client_reg_multispot_login_notify_cb(const char *, void (*)(const char *, const void *), void *);
void nim_subscribe_event_reg_batch_push_event_cb(const char *, void (*)(int, const char *, const char *, const void *), void *);
void nim_subscribe_event_reg_push_event_cb(const char *, void (*)(int, const char *, const char *, const void *), void *);
}
void NimReceiveMsgCB(const char *, const char *, const void *);
void NimSendMsgCB(const char *, const void *);
void NimSyncDataCB(NIMDataSyncType, NIMDataSyncStatus, const char *, const void *);
void NimDisconnectCB(const char *, const void *);
void NimAutoReloginCB(const char *, const void *);
void NimKickOutCB(const char *, const void *);
void NimMultispotCB(const char *, const void *);
void NimSubscribeBathPushCB(int, const char *, const char *, const void *);
void NimSubscribePushCB(int, const char *, const char *, const void *);

// firmwareExe .symtab: _ZTI10NimManager @0x3e7948 (12B, .rodata)
// base _ZTI7QObject @0x6a14d8 -- stock NimManager derives QObject
// (vptr at +0x00; no members used here, so codegen is unchanged).
class NimManager : public QObject {
public:
    // _ZN10NimManager14instNimManagerE @0x6a2574, 4B OBJECT GLOBAL
    // sec26 (.bss); _ZTI10NimManager @0x3e7948 (12B, .rodata) base
    // _ZTI7QObject @0x6a14d8 (8B OBJECT GLOBAL sec26, not 56B);
    // _ZTV10NimManager @0x3e7958 (56B, .rodata sec15);
    // _ZN10NimManager16staticMetaObjectE @0x3e7788 (16B, .rodata)
    // superdata _ZN7QObject16staticMetaObjectE @0x6a14b8;
    // qt_meta_stringdata_NimManager @0x3e7798 (173B) /
    // qt_meta_data_NimManager @0x3e7848 (240B) /
    // _ZN10NimManager25staticMetaObjectExtraDataE @0x3e7990 (8B).
    static NimManager *instNimManager;
    void registerNimCallBack();
private:
    // Declared-only meta-object evidence (no odr-use in this TU;
    // registerNimCallBack dispatches via nim_*_reg_* PLT registers
    // above, not QMetaObject::activate). Keeps the singleton/VT
    // cluster typed: inst pointer is NimManager*, SMO is 16B.
    static const QMetaObject staticMetaObject;
};

// ADDRESS: FIRMWAREEXE 0x00254f44
// SYMBOL: _ZN10NimManager19registerNimCallBackEv
void NimManager::registerNimCallBack()
{
    nim_talk_reg_receive_cb(0, NimReceiveMsgCB, this);
    nim_talk_reg_ack_cb(0, NimSendMsgCB, this);
    nim_data_sync_reg_complete_cb(NimSyncDataCB, this);
    nim_client_reg_disconnect_cb(0, NimDisconnectCB, this);
    nim_client_reg_auto_relogin_cb(0, NimAutoReloginCB, this);
    nim_client_reg_kickout_cb(0, NimKickOutCB, this);
    nim_client_reg_multispot_login_notify_cb(0, NimMultispotCB, this);
    nim_subscribe_event_reg_batch_push_event_cb(0, NimSubscribeBathPushCB, this);
    nim_subscribe_event_reg_push_event_cb(0, NimSubscribePushCB, this);
}
// ============================================================
// CloudDecompressingDialog::closeDialog
// ============================================================

// _ZTI24CloudDecompressingDialog @0x3e8214 (12B, .rodata) base
// _ZTI7QDialog @0x6a17f0; _ZTV24CloudDecompressingDialog
// @0x3e8220 (264B); staticMetaObject @0x3e8190 superdata ==
// _ZN7QDialog16staticMetaObjectE @0x6a14c8.
class CloudDecompressingDialog : public QDialog {
public:
    // firmwareExe .symtab: _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE
    // @0x6a25c8, 4B OBJECT GLOBAL sec26 (.bss); _ZTI base == _ZTI7QDialog.
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    static void closeDialog();
};

// ADDRESS: FIRMWAREEXE 0x00265d3c
// SYMBOL: _ZN24CloudDecompressingDialog11closeDialogEv
void CloudDecompressingDialog::closeDialog()
{
    if (instCloudDecompressingDialog) {
        instCloudDecompressingDialog->close();
        instCloudDecompressingDialog = 0;
        QCoreApplication::processEvents();
    }
}

// ============================================================
// Settings::showNetwork* -- consolidated into settings_ui.cpp
// ============================================================
// Settings::showNetworkWifi/Eth/Hotspot/Static/Mode
// (0x00075ef0/0x00075f88/0x0007601c/0x000760b0/0x000781d4) are bound and
// defined in settings_ui.cpp (settings.cpp block, same -O2 Qt flags,
// contiguous 0x00075xxx-0x0007bxxx; rebrew-functions.toml rows updated_by
// "rehome"). Duplicate definitions previously here shadowed that TU and
// made `rebrew test ff_batch8_settings_ui.cpp` fail with an address-anchor
// conflict; removed here. Network sub-page singletons stay declared
// in settings_ui.cpp. This TU now holds no Settings::* body; the
// filename is retained only for the toml binding (12 RELOC rows).
// Splitting per original TU needs one destination per block plus
// `rebrew source rehome` per VA (toml updated only via rebrew).

