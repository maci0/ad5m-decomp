#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>
#include <QtGui/QLineEdit>
#include <QtGui/QMainWindow>
#include <QtGui/QToolButton>
#include <QtGui/QTabWidget>
#include <QtGui/QFrame>
#include <QtCore/QTimer>
#include <QtCore/QMutex>
#include <QtCore/QDebug>
#include <unistd.h>
// TU layout: class-owned blocks in firmwareExe .symtab VA order
// (Settings 0x75674-0x7bcb4, Keyboard 0xe53c0-0xe6d58, SetTempDialog
// 0x11662c-0x117670, CustomTemp 0x17d094-0x17d8a0, ExtruderTypeInfo
// 0x1e53e4-0x1e5850). All blocks share the per-function -O2 Qt flags
// recorded in rebrew-functions.toml; moc_* units stay separate.
// Consolidation audit (2026-12-13, flags re-checked; updated
// 2026-12-15 lane 15, re-probed): probe `rebrew source rehome
// 0x00075674=src/firmwareexe/ff_batch11_kb_temp.cpp --dry-run`
// (rebrew 6.154.0) is refused (`does not define
// Settings::doTranslationLabel`), confirming rehome cannot
// resolve C++ qualified definitions even to the current file;
// explicit-name form 0x00075674=<this file>:_ZN8Settings18doTranslationLabelEv
// is refused identically, and `rebrew source binding rebind
// 0x00075674 src/firmwareexe/ff_batch11_kb_temp.cpp --dry-run`
// refuses .cpp replacements (`outside the target/shared source
// discovery roots`; C control in lib_batch7_paho_mqtt.c binds).
// With rebrew-functions.toml outside this lane, no VA bound here
// can move to a stock-named TU (settings.cpp/keyboard.cpp/
// setTempDialog.cpp/customTemp.cpp/extruderTypeInfo.cpp per
// tu-coverage.txt milestones) -- bodies stay class-owned here.
// Settings::showStepDetail 0x79b20 (ff_batch8_final_o2.cpp,
// VA-interior to Settings block above; -O2 stub-Qt flags there vs
// real-Qt -ffunction-sections here, so not flag-compatible) and
// Keyboard::on_hidePasswd_{pressed,released} 0xe56b8/0xe56bc
// (flashforge_ui.cpp, VA-interior to Keyboard block) belong to these
// class TUs by VA contiguity, but their rebrew-functions.toml file
// bindings are owned outside this lane and rebrew rehome discovery
// does not resolve C++ qualified definitions there, so the bodies
// stay in their current TUs until a binding-owned lane rehomes them;
// do not hand-edit toml or duplicate the ADDRESS anchors here.
// Keyboard::on_hidePasswd_clicked 0xe5498 (544B, .symtab) is the
// exception already in this TU: its body sits between the anchored
// on_toolButton_del_pressed 0xe53c0 and slot_click_btn_file 0xe6644
// below; toml row is size/cflags-only (RELOC, no kind/file/symbol)
// pending binding-owner backfill (see its own comment).
// Attribution: 93 of 95 anchored rows are bound first-party
// FUNCTION in rebrew-functions.toml (RELOC, 23760B bound), never
// LIBRARY; Qt 4.8.6 is DT_NEEDED (staged headers in
// build/upstream-libs/qt-4.8.6/include emit no LIBRARY rows here)
// and QString/QIcon helpers stay LIBRARY/DT_NEEDED in their own
// TUs. Two sourceless anchors pending toml file=/kind=FUNCTION
// backfill (never match-lib or retag LIBRARY):
// Settings::on_tabWidget_currentChanged 0x785d4 (38B RELOC) and
// Keyboard::on_hidePasswd_clicked 0xe5498 (544B RELOC).
// Settings::on_tabWidget_currentChanged 0x785d4 is the exception:
// its sole ADDRESS anchor is here (the former settings_ui.cpp
// duplicate body was removed; see settings_ui.cpp header), and
// the separate-case body below measures RELOC 38/38B. Its toml
// row promoted STUB -> RELOC via `rebrew test` with explicit
// --va/--symbol (whole-file test only covers bound rows); the
// row remains size/cflags-only (no kind/file/symbol) until a
// binding-owned lane rehomes it here.
#include <stdint.h>

// Stock TUs each own a file-local ICON_PATH (_ZL9ICON_PATH, 4B in
// .bss; 173 such copies in .symtab, no GLOBAL _Z9ICON_PATH exists).
// Keep this TU's copy file-local too, not extern (see
// ff_batch11_moreinfo.cpp, ff_batch11_dialogs.cpp,
// ff_batch11_print_wifi.cpp).
static QString ICON_PATH;
// on_hidePasswd_clicked stock reaches its file-local ICON_PATH
// GOT-relative via the _ZN8Keyboard12LowerKeyCodeE anchor at
// 0x6a1e38 (+0x13c = _ZL9ICON_PATH @0x6a1f74, 4B ldr.w per site),
// not the .LANCHOR0 absolute this TU's ICON_PATH earns when it is
// the first .bss object (2B ldr per site, -4B total -> 540B vs
// stock 544B; -fPIC overshoots via a GOT prologue). Giving the
// hidePasswd sites a second QString exactly 0x13c past a zero-initial
// anchor reproduces the stock ldr.w [anchor,#0x13c] encoding with
// no flag change; neighbours keep using ICON_PATH at anchor+0 and
// are byte-unchanged (verified: all 93 bound sizes unchanged).
struct KbIconAnchor {
    uint8_t pad_000[0x138];
    QString icon; // +0x138 == stock _ZL9ICON_PATH slot (anchor at
                  // .LANCHOR0+4: ICON_PATH word precedes it)
};
static KbIconAnchor kb_icon_anchor;

enum APIType {
    APIType_0 = 0,
    APIType_1 = 1,
    APIType_5 = 5
};

// Canonical Icon_Type (ff_batch11_dialogs.cpp, same 0/1/2 set as
// SelectDialog; _ZN13ConfirmDialogC1E9Icon_Type7QStringS1_P7QWidget
// @0xd06ac, setLabelText @0xd0294). Only Icon_Type_1 is passed in
// this TU (checkGoHome @0x77304); values 0/2 pinned so the type
// matches sibling TUs, no body emits them here.
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

// _ZTI12SerialObject @0x3d820c (12B, .rodata) base word 0x6a14d8 =
// _ZTI7QObject; staticMetaObject @0x3d7bc0 superdata 0x6a14b8 =
// _ZN7QObject16staticMetaObjectE; _ZTV12SerialObject @0x3d8218 (56B)
// slots metaObject/qt_metacast/qt_metacall/D1/D0 then QObject
// timerEvent... -- stock SerialObject:public QObject, not a plain
// class. Declaration-only base: this TU only calls non-virtual
// methods through m_serial, so mangling/offsets are unchanged.
class SerialObject : public QObject {
public:
    // +0x72 m_buildPaused (canonical serial_object.cpp tail:
    // m_hostHappendError +0x70, m_stopBuild +0x71, m_buildPaused
    // +0x72); Load/Unload D1 below gates setNozzleHeat(0) on it.
    // Pad-only here: no body in this TU allocates a SerialObject,
    // so extending sizeof past QObject is codegen-neutral.
    uint8_t pad_08[0x72 - 0x08];
    bool m_buildPaused; // +0x72
    void setNozzleHeat(int temp);
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType api = APIType_0, bool b2 = false, bool b3 = false);
    QString cmdShaperCalibration();
    void setSaveConfig(bool flag);
    int apiClientOpen();
    void closeLoopFan();
    void openInternalLoopFan();
    void openExternalLoopFan();
};

class Config {
public:
    void setCameraStatus(bool status);
    bool getInternalFilter();
    void setInternalFilter(bool status);
    bool getExternalFilter();
    void setExternalFilter(bool status);
};

class GetConfigFile {
public:
    // Stock singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (4B OBJECT LOCAL sec26, .bss); ctor @0xf8358 stores Config*
    // at [this+0] (`str r0,[r0]`), configFile() @0xf8374 loads it
    // (canonical ff_batch11_mainwindow.cpp). Empty class was 1B.
    Config *m_cfg; // +0x00 (4B; declaration-only here)
    Config *configFile();
};

// _Z13getConfigFilev @0xf8301 (FUNC GLOBAL sec13), return verified
// in .symtab; singleton guard _ZGVZ13getConfigFilevE13getConfigFile
// @0x6a1fa4 (4B OBJECT LOCAL sec26).
GetConfigFile *getConfigFile();

// _ZTI10MainWindow @0x3d47fc (12B, .rodata) base word 0x6a12f8 =
// _ZTI11QMainWindow; staticMetaObject @0x3d2c20 superdata 0x6a1260 =
// _ZN11QMainWindow16staticMetaObjectE. Stock MainWindow:public
// QMainWindow (cf. ff_batch8_settings_ui.cpp). Declaration-only:
// this TU only dereferences instMainWindow (pointer-sized), so
// codegen is unchanged.
class MainWindow : public QMainWindow {
public:
    // _ZN10MainWindow14instMainWindowE @0x6a1878, 4B OBJECT GLOBAL
    // sec26 (.bss); no g_mainWindow symbol exists.
    static MainWindow *instMainWindow;
    bool getHomeCompleted();
};

// _ZTI5Print @0x3ddd2c (12B, .rodata) base word 0x6a17f0 =
// _ZTI7QDialog; staticMetaObject @0x3dcca8 superdata 0x6a14c8 =
// _ZN7QDialog16staticMetaObjectE. Stock Print:public QDialog.
// Declaration-only here (only instPrint NULL-test, pointer-sized).
class Print : public QDialog {
public:
    // _ZN5Print9instPrintE @0x6a20fc, 4B OBJECT GLOBAL sec26 (.bss).
    static Print *instPrint;
};

namespace Ui {
// UiLabel4 (ff_batch7_ui.cpp): widget @+0x00, label @+0x04; AutoCloseDialog::setLabelText @0x198a64.
struct AutoCloseDialog {
    QWidget *widget;
    QLabel *label;
};
struct ConfirmDialog; // canonical Ui::ConfirmDialog* member (ff_batch11_dialogs.cpp void *ui +0x14); never dereferenced here
}

class AutoCloseDialog : public QDialog {
public:
    // _ZN15AutoCloseDialog19instAutoCloseDialogE @0x6a226c, 4B
    // OBJECT GLOBAL sec26 (.bss); _ZTI15AutoCloseDialog @0x3e16b4
    // (12B, .rodata) base _ZTI7QDialog @0x6a17f0.
    static AutoCloseDialog *instAutoCloseDialog;
    Ui::AutoCloseDialog *ui; // +0x14 (ff_batch7_ui.cpp UiLabel4* ui +0x14)
    // +0x18 QString m_text (ctor @0x198c54 str shared_null @0x6a1598 +
    // ldrex-inc @0x198c8c; dtor @0x198a70 ldrex-dec/free via
    // [this,#0x18] @0x198b8a/@0x198ba0); ctor QString arg (sb=r1)
    // stored there; verified 4B Qt4 d-pointer type at this offset,
    // sizeof 0x1c preserved. Renamed from opaque m_field_18.
    QString m_text;          // +0x18 QString (4B d-pointer; sizeof 0x1c)
    AutoCloseDialog(QString msg, int sec, QWidget *parent = 0);
};

class ConfirmDialog : public QDialog {
public:
    // instConfirmDialog @0x6a1de0 (.bss); _ZTI @0x3d864c, base _ZTI7QDialog @0x6a17f0.
    static const QMetaObject staticMetaObject; // @0x3d8598 (.rodata)
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    Ui::ConfirmDialog *ui; // +0x14 (ff_batch11_dialogs.cpp canonical; sizeof 0x18)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

struct MeshPoint {
    float x;
    float y;
    float z;
};

static void showMoveBoundaryWarning();

enum ShowCameraImageVideo {
    ShowCameraImageVideo_Picture = 0,
    ShowCameraImageVideo_Video = 1
};

// _ZTI17ShowCameraPicture @0x3deba4 (12B, .rodata) base word 0x6a17f0
// = _ZTI7QDialog; staticMetaObject @0x3de8f8 superdata 0x6a14c8 =
// _ZN7QDialog16staticMetaObjectE. QDialog adds no data members, so
// pad14 offsets below are unchanged; show() still resolves to
// QWidget::show via QDialog.
class QCheckBox;
namespace Ui {
// Ui_ShowCameraPicture per Ui_ShowCameraPicture::setupUi @0x174da0
// (verified 2026-12-15: 22 str [r4,#off] stores; each store pairs
// with the identifier movw/movt immediately before it feeding
// setObjectName @0x32344 -- dataWidget +0x00, label_3 +0x04,
// widget +0x08, label +0x0c, up +0x10, down +0x14, back +0x18,
// tbtn1 +0x1c, label1 +0x20, tbtn3 +0x24, tbtn2 +0x28,
// label3 +0x2c, box3 +0x30, box1 +0x34, box2 +0x38, label2 +0x3c,
// label4 +0x40, tbtn4 +0x44, box4 +0x48, widgetTip +0x4c,
// groupBox2 +0x50, selectCancel +0x54, deleteBtn +0x58,
// copyBtn +0x5c). QCheckBox fwd-declared at global scope before
// this namespace (pointer member suffices).
// Earlier kb_temp spelling collapsed heads into
// pads and used +0x4c widgetTip/+0x50 groupBox2/+0x60
// selectAllBtn/+0x64 groupBox (canonical-header offsets from
// camera_ui.cpp, where the same widgets sit 4B later; kb_temp
// bodies touch none of these slots, so carving the evidenced
// setupUi list here is codegen-neutral for this TU). Ctor PLTs:
// 0x313e8 QWidget (dataWidget), 0x30cd8 QLabel (label_*/label*),
// 0x2efc8 QPushButton (tbtn*/up/down/selectCancel/deleteBtn/
// copyBtn), 0x308a8 QCheckBox (box*), 0x322c8 QWidget root child
// (widgetTip block), 0x2ece4 widget ctor obj (groupBox2 block).
struct ShowCameraPicture {
    QWidget *dataWidget;     // +0x00 "dataWidget" (0x313e8)
    QLabel *label_3;         // +0x04 "label_3" (0x30cd8)
    QWidget *widget;         // +0x08 "widget" (0x2efc8 block)
    QLabel *label;           // +0x0c "label" (0x30cd8 via +0x10 block)
    QPushButton *up;         // +0x10 "up" (0x2efc8)
    QPushButton *down;       // +0x14 "down" (0x2efc8)
    QWidget *back;           // +0x18 "back" (0x2efc8 block; name 0x39dcb8)
    QPushButton *tbtn1;      // +0x1c "tbtn1" (0x2efc8)
    QLabel *label1;          // +0x20 "label1" (0x30cd8)
    QPushButton *tbtn3;      // +0x24 "tbtn3" (0x2efc8)
    QPushButton *tbtn2;      // +0x28 "tbtn2" (0x2efc8)
    QLabel *label3;          // +0x2c "label3" (0x30cd8)
    QCheckBox *box3;         // +0x30 "box3" (0x308a8)
    QCheckBox *box1;         // +0x34 "box1" (0x308a8)
    QCheckBox *box2;         // +0x38 "box2" (0x308a8)
    QLabel *label2;          // +0x3c "label2" (0x30cd8)
    QLabel *label4;          // +0x40 "label4" (0x30cd8)
    QPushButton *tbtn4;      // +0x44 "tbtn4" (0x2efc8)
    QCheckBox *box4;         // +0x48 "box4" (0x308a8)
    QPushButton *widgetTip;  // +0x4c "widgetTip" (0x322c8 block)
    QWidget *groupBox2;      // +0x50 "groupBox2" (0x2ece4 block)
    QPushButton *selectCancel; // +0x54 "selectCancel" (0x2efc8)
    QPushButton *deleteBtn;  // +0x58 "deleteBtn" (0x2efc8)
    QPushButton *copyBtn;    // +0x5c "copyBtn" (0x2efc8)
};
}
struct CameraFileItem { uint8_t data[20]; }; // canonical 20B element (camera_ui.cpp/ff_batch11_print_wifi.cpp)

class ShowCameraPicture : public QDialog {
public:
    // _ZN17ShowCameraPicture21instShowCameraPictureE @0x6a2160, 4B
    // OBJECT GLOBAL sec26 (.bss).
    static ShowCameraPicture *instShowCameraPicture;
    // Layout per canonical camera_ui.cpp/ff_batch11_print_wifi.cpp ShowCameraPicture (real QDialog base 0x14 here; total sizeof 0x80 preserved):
    uint8_t pad_14[0x18 - 0x14];
    QList<QString> m_selectedList;              // +0x18 (canonical QList<QString>; initWidgetShow add r0,#0x18 -> QList::clear)
    uint8_t pad_1c[4];
    Ui::ShowCameraPicture *ui;                  // +0x20
    std::vector<CameraFileItem> m_files;        // +0x24 (12B vector header)
    ShowCameraImageVideo m_mode;                // +0x30
    uint8_t pad_34[4];
    QPushButton *m_picBtns[4];                  // +0x38
    QCheckBox *m_checkBoxes[4];                 // +0x48
    uint8_t pad_58[0x6c - 0x58];
    int m_page;                                 // +0x6c
    uint8_t pad_70[0x7c - 0x70];
    bool m_bSelectMode;                         // +0x7c
    ShowCameraPicture(ShowCameraImageVideo type, QWidget *parent = 0);
    void showPicturePage();
    void showVideoPage();
};

namespace Ui {
// Ui_Settings objectNames/offsets/types are Ui_Settings::setupUi
// @0x834c4 (settings_ui.cpp / ff_batch9_app_o2b.cpp canonical
// Ui_Settings, same offsets). Members below use those canonical
// names/types (+0x6c network_eth .. +0x90 network_mode, +0x7c..
// +0x8c network_*_icon, +0x9c boxPrinterOs / +0xa0 boxFlashCloud,
// +0xbc start, +0xc8 boxLevel / +0xcc boxVitration / +0xd0 boxPid
// -- binary on_btnBox*_clicked loads ui+0xc8/+0xcc/+0xd0 and
// ui+0xbc -- +0x108 remain, +0x1a4 tabCamera -- binary passes
// ui+0x1a4 as ShowCameraPicture parent @0x78774 -- +0x1b0
// cameraSwitch, +0x1c4 pictureIcon / +0x1c8 videoIcon). Former
// invented spellings held correct offsets but wrong names/types;
// renamed to setupUi names, pointer-sized only, so codegen is
// unchanged (verified by rebrew test). All slots below use the
// canonical settings_ui.cpp types (setupUi @0x834c4 ctor PLTs);
// pointer-sized only, none dereferenced through the new types
// here, so codegen is unchanged (verified by rebrew test).
class Settings {
public:
    QTabWidget *tabWidget;      // +0x00 "tabWidget"
    QWidget *tabManual;      // +0x04 "tabManual"
    QWidget *moveWidget;     // +0x08 "moveWidget"
    QPushButton *move_y_up;      // +0x0c "move_y_up"
    QPushButton *move_x_left;    // +0x10 "move_x_left"
    QPushButton *move_x_right;   // +0x14 "move_x_right"
    QPushButton *move_y_down;    // +0x18 "move_y_down"
    QPushButton *move_z_up;      // +0x1c "move_z_up"
    QPushButton *move_z_down;    // +0x20 "move_z_down"
    QToolButton *xyIcon;         // +0x24 "xyIcon"
    QToolButton *move_10;           // +0x28 "move_10"
    QToolButton *move_50;           // +0x2c "move_50"
    QToolButton *move_100;          // +0x30 "move_100"
    QToolButton *move_home;      // +0x34 "move_home"
    QToolButton *zIcon;          // +0x38 "zIcon"
    QToolButton *xyzMutex;       // +0x3c "xyzMutex" (widget, not QMutex)
    QPushButton *pos; // +0x40 canonical pos slot
    QPushButton *yAxis;     // +0x44 canonical yAxis slot
    QPushButton *zAxis;     // +0x48 canonical zAxis slot
    QPushButton *xAxis;     // +0x4c canonical xAxis slot
    QPushButton *xAxis_2;        // +0x50 "xAxis_2"
    QPushButton *yAxis_2;        // +0x54 "yAxis_2"
    QPushButton *zAxis_2;        // +0x58 "zAxis_2"
    QToolButton *move_test;      // +0x5c "move_test"
    QToolButton *move_1;            // +0x60 "move_1"
    QWidget *tabNetwork;     // +0x64 "tabNetwork"
    QWidget *widget_3;       // +0x68 "widget_3"
    QToolButton *network_eth;       // +0x6c "network_eth"
    QToolButton *network_wifi;      // +0x70 "network_wifi"
    QToolButton *network_host;      // +0x74 "network_host"
    QToolButton *network_static;    // +0x78 "network_static"
    QLabel *network_wifi_icon;      // +0x7c "network_wifi_icon"
    QLabel *network_eth_icon;       // +0x80 "network_eth_icon"
    QLabel *network_host_icon;      // +0x84 "network_host_icon"
    QLabel *network_static_icon;    // +0x88 "network_static_icon"
    QLabel *network_mode_icon;      // +0x8c "network_mode_icon"
    QToolButton *network_mode;      // +0x90 "network_mode"
    QWidget *tabCloud;       // +0x94 "tabCloud"
    QWidget *widget_10;      // +0x98 "widget_10"
    QLabel *boxPrinterOs;           // +0x9c "boxPrinterOs"
    QLabel *boxFlashCloud;          // +0xa0 "boxFlashCloud"
    QToolButton *btnPrinterOs;      // +0xa4 "btnPrinterOs"
    QToolButton *btnFlashCloud;     // +0xa8 "btnFlashCloud"
    QToolButton *btnApp;            // +0xac "btnApp"
    QWidget *tabCalibration;    // +0xb0 "tabCalibration"
    QWidget *readyWidget;       // +0xb4 "readyWidget"
    QLabel *readyTip;          // +0xb8 "readyTip"
    QToolButton *start;             // +0xbc "start"
    // Interior/tail carved per canonical settings_ui.cpp Ui_Settings (setupUi @0x834c4 objectNames; pointer slots only, unused here except named head/tail already present):
    QPushButton *btnBoxLevel;       // +0xc0 "btnBoxLevel"
    QPushButton *btnBoxVitration;   // +0xc4 "btnBoxVitration" (stock spelling)
    QToolButton *boxLevel;          // +0xc8 "boxLevel"
    QToolButton *boxVitration;      // +0xcc "boxVitration"
    QToolButton *boxPid;            // +0xd0 "boxPid"
    QPushButton *btnBoxPid;         // +0xd4 "btnBoxPid"
    QWidget *calibrateWidget;       // +0xd8 "calibrateWidget"
    QLabel *stepTip;                // +0xdc "stepTip"
    QFrame *framePrePrint;         // +0xe0 "framePrePrint"
    QLabel *step2_tip;              // +0xe4 "step2_tip"
    QToolButton *step1;             // +0xe8 "step1"
    QToolButton *step3;             // +0xec "step3"
    QLabel *step3_tip;              // +0xf0 "step3_tip"
    QToolButton *step2;             // +0xf4 "step2"
    QLabel *step1_tip;              // +0xf8 "step1_tip"
    QLabel *line;                   // +0xfc "line"
    QToolButton *step4;             // +0x100 "step4"
    QLabel *step4_tip;              // +0x104 "step4_tip"
    QLabel *remain;                 // +0x108 "remain"
    QWidget *dataWidget;            // +0x10c "dataWidget"
    QLabel *point4;                 // +0x110 "point4"
    QLabel *point5;                 // +0x114 "point5"
    QLabel *point1;                 // +0x118 "point1"
    QLabel *point3;                 // +0x11c "point3"
    QLabel *point2;                 // +0x120 "point2"
    QLabel *point9;                 // +0x124 "point9"
    QLabel *point6;                 // +0x128 "point6"
    QLabel *point10;                // +0x12c "point10"
    QLabel *point8;                 // +0x130 "point8"
    QLabel *point7;                 // +0x134 "point7"
    QLabel *point11;                // +0x138 "point11"
    QLabel *point12;                // +0x13c "point12"
    QLabel *point13;                // +0x140 "point13"
    QLabel *point14;                // +0x144 "point14"
    QLabel *point15;                // +0x148 "point15"
    QLabel *point18;                // +0x14c "point18"
    QLabel *point17;                // +0x150 "point17"
    QLabel *point19;                // +0x154 "point19"
    QLabel *point16;                // +0x158 "point16"
    QLabel *point20;                // +0x15c "point20"
    QLabel *point23;                // +0x160 "point23"
    QLabel *point25;                // +0x164 "point25"
    QLabel *point24;                // +0x168 "point24"
    QLabel *point21;                // +0x16c "point21"
    QLabel *point22;                // +0x170 "point22"
    QWidget *errorWidget;           // +0x174 "errorWidget"
    QToolButton *zAutoStop;         // +0x178 "zAutoStop"
    QLabel *warn;                   // +0x17c "warn"
    QToolButton *zAutoAgain;        // +0x180 "zAutoAgain"
    QLabel *warnRed;                // +0x184 "warnRed"
    QWidget *pidWidget;             // +0x188 "pidWidget"
    QWidget *doWidget;              // +0x18c "doWidget"
    QLabel *pidTip;                 // +0x190 "pidTip"
    QLabel *tempTip;                // +0x194 "tempTip"
    QWidget *comWidget;             // +0x198 "comWidget"
    QLabel *comIcon;                // +0x19c "comIcon"
    QLabel *comTip;                 // +0x1a0 "comTip"
    QWidget *tabCamera;             // +0x1a4 "tabCamera"
    QWidget *widget_11;      // +0x1a8 "widget_11"
    QToolButton *cameraVideo;       // +0x1ac "cameraVideo"
    QToolButton *cameraSwitch;      // +0x1b0 "cameraSwitch" (binary ui+0x1b0 @0x78f84)
    QToolButton *videoSwitch;       // +0x1b4 "videoSwitch"
    QToolButton *camera;            // +0x1b8 "camera"
    QToolButton *cameraPicture;     // +0x1bc "cameraPicture"
    QToolButton *video;             // +0x1c0 "video"
    QLabel *pictureIcon;            // +0x1c4 "pictureIcon"
    QLabel *videoIcon;              // +0x1c8 "videoIcon"
    QWidget *tabFilter;             // +0x1cc "tabFilter"
    QLabel *levelTip1;              // +0x1d0 "levelTip1"
    QWidget *widget;                // +0x1d4 "widget"
    QToolButton *internal;          // +0x1d8 "internal"
    QLabel *internalTip;            // +0x1dc "internalTip"
    QWidget *widget_2;              // +0x1e0 "widget_2"
    QLabel *externalTip;            // +0x1e4 "externalTip"
    QToolButton *external;          // +0x1e8 "external"
    QLabel *levelTip1_2;            // +0x1ec "levelTip1_2" (canonical tail; ui never allocated here)
    QLabel *hideFilter;             // +0x1f0 "hideFilter"
    QLabel *hideCamera;             // +0x1f4 "hideCamera"
};
}

// _ZTI8Settings @0x3d5f00 (12B, .rodata) base word 0x6a17f0 =
// _ZTI7QDialog; staticMetaObject @0x3d5370 superdata 0x6a14c8 =
// _ZN7QDialog16staticMetaObjectE. QDialog adds no data members, so
// m_serial/ui offsets below are unchanged.
class Settings : public QDialog {
public:
    // _ZN8Settings16staticMetaObjectE @0x3d5370, 16B OBJECT GLOBAL
    // sec15 (.rodata): superdata/stringdata/data/extradata =
    // QDialog::staticMetaObject / qt_meta_stringdata_Settings
    // @0x3d5380 (1550B) / qt_meta_data_Settings @0x3d5990 (1380B,
    // methods=66) / staticMetaObjectExtraData @0x3d6018.
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    // _ZN8Settings12instSettingsE @0x6a190c, 4B OBJECT GLOBAL sec26 (.bss).
    static Settings *instSettings;

    SerialObject *m_serial;
    Ui::Settings *ui;
    QTimer *m_timer;            // +0x1c (canonical Settings.h: ctor new(24) @0x80d5e, connect timeout->doRemainTime)
    int m_moveStep;
    bool m_cameraStatus;
    bool m_cameraVideoStatus; // +0x25: cached getCameraVideoStatus() (settings_ui.cpp @0x75b14)
    uint8_t pad_26[2];
    float m_xPos;
    float m_yPos;
    float m_zPos;
    float m_xLimit;
    float m_yLimit;
    float m_zLimit;
    float m_recommendX;           // +0x40: zeroed in preAutoCalibration (0x7ac32); named after doRecommendX slot (ff_batch9_app_o2b.cpp)
    float m_recommendY;           // +0x44: zeroed in preAutoCalibration (0x7ac34); named after doRecommendY slot (ff_batch9_app_o2b.cpp)
    int m_remainSeconds;          // +0x48: countdown decremented/formatted mm:ss in doRemainTime (0x7935e), set 140 in on_start_clicked
    MeshPoint m_mesh[25];
    QLabel *m_meshLabels[25];
    bool m_levelChecked;
    bool m_vitrationChecked;
    bool m_pidChecked;
    uint8_t pad_1df[0x1e8 - 0x1df];
    bool m_calibrating;
    uint8_t pad_1e9[0x1f0 - 0x1e9];
    bool m_cameraWidgetInited;    // +0x1f0: set only by initSettingCameraWidget (0x75b2c), cleared by other init*Widget, gates changeCameraPage (0x78f56)
    // Tail per canonical Settings (include/classes/Settings.h,
    // settings_ui.cpp; ctor @0x80934 QMutex this+0x1f4, alloc
    // mov.w r0,#0x1f8 @0x80924): sizeof 0x1f8, not 0x1f1.
    bool m_isCameraInit;          // +0x1f1: tested @0x75db4, set @0x75de4
    bool m_cameraOpenRequested;   // +0x1f2: set @0x75ddc before openCamera
    uint8_t pad_1f3;              // +0x1f3 alignment pad to QMutex
    QMutex m_cameraMutex;         // +0x1f4 (4B d-pointer; lock/unlock @0x78984)

    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void showNetworkWifi();
    void showNetworkEth();
    void showNetworkHotspot();
    void showNetworkStatic();
    void showNetworkMode();
    void showFlashCloud();
    void showPrinterOsCloud();
    void sig_shapeComplete();
    void sig_saveCfg();

    void doTranslationLabel();
    void on_btnFlashCloud_clicked();
    void on_btnPrinterOs_clicked();
    void on_move_1_clicked();
    void on_move_10_clicked();
    void on_move_50_clicked();
    void on_move_100_clicked();
    void calibrateMoveLimit();
    bool checkGoHome();
    void on_network_wifi_clicked();
    void on_network_eth_clicked();
    void on_network_host_clicked();
    void on_network_static_clicked();
    void on_network_mode_clicked();
    void on_tabWidget_currentChanged(int index);
    void on_cameraPicture_clicked();
    void on_cameraVideo_clicked();
    void changeCameraPage(bool status);
    bool checkAllowOperation();
    void on_move_y_up_clicked();
    void on_move_y_down_clicked();
    void on_move_x_left_clicked();
    void on_move_x_right_clicked();
    void on_move_z_up_clicked();
    void on_move_z_down_clicked();
    void on_xyzMutex_clicked();
    void saveCfg();
    void doStartShaper();
    void on_internal_clicked();
    void on_external_clicked();
    void on_btnBoxLevel_clicked();
    void on_btnBoxVitration_clicked();
    void on_btnBoxPid_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00075674
// SYMBOL: _ZN8Settings18doTranslationLabelEv
void Settings::doTranslationLabel()
{
    ui->pos->setText(tr("Position:"));
}

// ADDRESS: FIRMWAREEXE 0x000761c8
// SYMBOL: _ZN8Settings24on_btnFlashCloud_clickedEv
void Settings::on_btnFlashCloud_clicked()
{
    ui->boxFlashCloud->show();
    ui->boxPrinterOs->hide();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud_c.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showFlashCloud();
}

// ADDRESS: FIRMWAREEXE 0x000763a4
// SYMBOL: _ZN8Settings23on_btnPrinterOs_clickedEv
void Settings::on_btnPrinterOs_clicked()
{
    ui->boxFlashCloud->hide();
    ui->boxPrinterOs->show();
    ui->btnFlashCloud->setIcon(QIcon(":/res/icon/settings/cloud/flashcloud.png"));
    ui->btnFlashCloud->setIconSize(QSize(28, 28));
    ui->btnFlashCloud->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->btnPrinterOs->setIcon(QIcon(":/res/icon/settings/cloud/polarcloud_c.png"));
    ui->btnPrinterOs->setIconSize(QSize(28, 28));
    ui->btnPrinterOs->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showPrinterOsCloud();
}

// ADDRESS: FIRMWAREEXE 0x00076568
// SYMBOL: _ZN8Settings17on_move_1_clickedEv
void Settings::on_move_1_clicked()
{
    m_moveStep = 1;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
}

// ADDRESS: FIRMWAREEXE 0x00076674
// SYMBOL: _ZN8Settings18on_move_10_clickedEv
void Settings::on_move_10_clicked()
{
    m_moveStep = 10;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// ADDRESS: FIRMWAREEXE 0x00076780
// SYMBOL: _ZN8Settings18on_move_50_clickedEv
void Settings::on_move_50_clicked()
{
    m_moveStep = 50;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// ADDRESS: FIRMWAREEXE 0x0007688c
// SYMBOL: _ZN8Settings19on_move_100_clickedEv
void Settings::on_move_100_clicked()
{
    m_moveStep = 100;
    ui->move_10->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_50->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
    ui->move_100->setStyleSheet("font:20px;border:1px solid;background-color: #328DF8;color:#FFFFFF;");
    ui->move_1->setStyleSheet("font:20px;border:1px solid;background-color: #343434;color:#FFFFFF;");
}

// ADDRESS: FIRMWAREEXE 0x0007699c
// SYMBOL: _ZN8Settings18calibrateMoveLimitEv
void Settings::calibrateMoveLimit()
{
    if (qAbs(m_xPos) > m_xLimit) {
        m_xLimit = qAbs(m_xPos);
    }
    if (qAbs(m_yPos) > m_yLimit) {
        m_yLimit = qAbs(m_yPos);
    }
}

// ADDRESS: FIRMWAREEXE 0x00077304
// SYMBOL: _ZN8Settings11checkGoHomeEv
bool Settings::checkGoHome()
{
    bool isHome = MainWindow::instMainWindow->getHomeCompleted();
    if (!isHome) {
        if (ConfirmDialog::instConfirmDialog == NULL) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please go home first"), ConfirmDialog::tr("Ok"));
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, tr("Please go home first"));
        }
        ConfirmDialog::instConfirmDialog->show();
    }
    return isHome;
}

// ADDRESS: FIRMWAREEXE 0x00077424
// SYMBOL: _ZN8Settings23on_network_wifi_clickedEv
void Settings::on_network_wifi_clicked()
{
    ui->network_wifi_icon->show();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi_c.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkWifi();
}

// ADDRESS: FIRMWAREEXE 0x00077790
// SYMBOL: _ZN8Settings22on_network_eth_clickedEv
void Settings::on_network_eth_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->show();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth_c.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkEth();
}

// ADDRESS: FIRMWAREEXE 0x00077afc
// SYMBOL: _ZN8Settings23on_network_host_clickedEv
void Settings::on_network_host_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->show();
    ui->network_static_icon->hide();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot_c.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkHotspot();
}

// ADDRESS: FIRMWAREEXE 0x00077e68
// SYMBOL: _ZN8Settings25on_network_static_clickedEv
void Settings::on_network_static_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->show();
    ui->network_mode_icon->hide();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static_c.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    showNetworkStatic();
}

// ADDRESS: FIRMWAREEXE 0x00078268
// SYMBOL: _ZN8Settings23on_network_mode_clickedEv
void Settings::on_network_mode_clicked()
{
    ui->network_wifi_icon->hide();
    ui->network_eth_icon->hide();
    ui->network_host_icon->hide();
    ui->network_static_icon->hide();
    ui->network_mode_icon->show();
    ui->network_wifi->setIcon(QIcon(":/res/icon/settings/network/wifi.png"));
    ui->network_wifi->setIconSize(QSize(28, 28));
    ui->network_wifi->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_eth->setIcon(QIcon(":/res/icon/settings/network/eth.png"));
    ui->network_eth->setIconSize(QSize(28, 28));
    ui->network_eth->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_host->setIcon(QIcon(":/res/icon/settings/network/hotspot.png"));
    ui->network_host->setIconSize(QSize(28, 28));
    ui->network_host->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_static->setIcon(QIcon(":/res/icon/settings/network/static.png"));
    ui->network_static->setIconSize(QSize(28, 28));
    ui->network_static->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->network_mode->setIcon(QIcon(":/res/icon/settings/network/mode_c.png"));
    ui->network_mode->setIconSize(QSize(28, 28));
    ui->network_mode->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    showNetworkMode();
}

// ADDRESS: FIRMWAREEXE 0x000785d4
// SYMBOL: _ZN8Settings27on_tabWidget_currentChangedEi
void Settings::on_tabWidget_currentChanged(int index)
{
    switch (index) {
    case 0:
        m_cameraWidgetInited = false;
        break;
    case 1:
        m_cameraWidgetInited = false;
        break;
    case 2:
        initSettingCloudWidget();
        break;
    case 3:
        initSettingCalibrationWidget();
        break;
    case 4:
        initSettingCameraWidget();
        break;
    case 5:
        initSettingFilterWidget();
        break;
    default:
        m_cameraWidgetInited = false;
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x000785fc
// SYMBOL: _ZN8Settings24on_cameraPicture_clickedEv
void Settings::on_cameraPicture_clicked()
{
    ui->pictureIcon->show();
    ui->videoIcon->hide();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture_c.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showPicturePage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Picture, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x000787c0
// SYMBOL: _ZN8Settings22on_cameraVideo_clickedEv
void Settings::on_cameraVideo_clicked()
{
    ui->pictureIcon->hide();
    ui->videoIcon->show();
    ui->cameraPicture->setIcon(QIcon(":/res/icon/settings/camera/picture.png"));
    ui->cameraPicture->setIconSize(QSize(28, 28));
    ui->cameraPicture->setStyleSheet("border-top:1px solid;border-color:#343434;color:#BBBBBB;font:20px;");
    ui->cameraVideo->setIcon(QIcon(":/res/icon/settings/camera/video2_c.png"));
    ui->cameraVideo->setIconSize(QSize(28, 28));
    ui->cameraVideo->setStyleSheet("border-top:1px solid;border-bottom:1px solid;border-color:#343434;color:#FFFFFF;font:20px;");
    if (ShowCameraPicture::instShowCameraPicture != NULL) {
        ShowCameraPicture::instShowCameraPicture->showVideoPage();
    } else {
        ShowCameraPicture::instShowCameraPicture = new ShowCameraPicture(ShowCameraImageVideo_Video, ui->tabCamera);
        ShowCameraPicture::instShowCameraPicture->show();
        update();
    }
}

// ADDRESS: FIRMWAREEXE 0x00078f54
// SYMBOL: _ZN8Settings16changeCameraPageEb
void Settings::changeCameraPage(bool status)
{
    if (status && m_cameraWidgetInited) {
        m_cameraStatus = true;
        getConfigFile()->configFile()->setCameraStatus(true);
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "ON.png"));
    }
}

// ADDRESS: FIRMWAREEXE 0x00079bc0
// SYMBOL: _ZN8Settings19checkAllowOperationEv
bool Settings::checkAllowOperation()
{
    if (Print::instPrint != NULL) {
        QString msg = tr("Printing,operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2);
        AutoCloseDialog::instAutoCloseDialog->show();
        return false;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x00079c90
// SYMBOL: _ZN8Settings20on_move_y_up_clickedEv
void Settings::on_move_y_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos + m_moveStep > m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, APIType_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x00079ec8
// SYMBOL: _ZN8Settings22on_move_y_down_clickedEv
void Settings::on_move_y_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_yPos - m_moveStep < -m_yLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_yPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Y" + QString().number(m_yPos) + " F2000", true, APIType_0, false, false);
    ui->yAxis->setText(QString().number(m_yPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x0007a104
// SYMBOL: _ZN8Settings22on_move_x_left_clickedEv
void Settings::on_move_x_left_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos - m_moveStep < -m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, APIType_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x0007a340
// SYMBOL: _ZN8Settings23on_move_x_right_clickedEv
void Settings::on_move_x_right_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_xPos + m_moveStep > m_xLimit) {
        showMoveBoundaryWarning();
        return;
    }
    m_xPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 X" + QString().number(m_xPos) + " F2000", true, APIType_0, false, false);
    ui->xAxis->setText(QString().number(m_xPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x0007a578
// SYMBOL: _ZN8Settings20on_move_z_up_clickedEv
void Settings::on_move_z_up_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos - m_moveStep < -0.5f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos -= m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, APIType_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x0007a7b4
// SYMBOL: _ZN8Settings22on_move_z_down_clickedEv
void Settings::on_move_z_down_clicked()
{
    if (!checkAllowOperation()) return;
    if (!checkGoHome()) return;
    if (m_zPos + m_moveStep > 220.0f) {
        showMoveBoundaryWarning();
        return;
    }
    m_zPos += m_moveStep;
    m_serial->sendGcodeCmd("G1 Z" + QString().number(m_zPos) + " F800", true, APIType_0, false, false);
    ui->zAxis->setText(QString().number(m_zPos, 'f', 2));
}

// ADDRESS: FIRMWAREEXE 0x0007a9f0
// SYMBOL: _ZN8Settings19on_xyzMutex_clickedEv
void Settings::on_xyzMutex_clicked()
{
    if (!checkAllowOperation()) {
        return;
    }
    m_serial->sendGcodeCmd("M18", true, APIType_0, false, false);
}

// ADDRESS: FIRMWAREEXE 0x0007acb0
// SYMBOL: _ZN8Settings7saveCfgEv
void Settings::saveCfg()
{
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, APIType_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->setSaveConfig(false);
    sync();
    sig_saveCfg();
}

// ADDRESS: FIRMWAREEXE 0x0007b610
// SYMBOL: _ZN8Settings13doStartShaperEv
void Settings::doStartShaper()
{
    m_serial->cmdShaperCalibration();
    sig_shapeComplete();
}

// ADDRESS: FIRMWAREEXE 0x0007b650
// SYMBOL: _ZN8Settings19on_internal_clickedEv
void Settings::on_internal_clicked()
{
    if (getConfigFile()->configFile()->getInternalFilter()) {
        m_serial->closeLoopFan();
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
    } else {
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setInternalFilter(true);
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->openInternalLoopFan();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007b898
// SYMBOL: _ZN8Settings19on_external_clickedEv
void Settings::on_external_clicked()
{
    if (getConfigFile()->configFile()->getExternalFilter()) {
        m_serial->closeLoopFan();
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setExternalFilter(false);
    } else {
        ui->external->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setExternalFilter(true);
        ui->internal->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setInternalFilter(false);
        m_serial->openExternalLoopFan();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007bae0
// SYMBOL: _ZN8Settings22on_btnBoxLevel_clickedEv
void Settings::on_btnBoxLevel_clicked()
{
    if (m_levelChecked) {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = false;
    } else {
        ui->boxLevel->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_levelChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007bbd0
// SYMBOL: _ZN8Settings26on_btnBoxVitration_clickedEv
void Settings::on_btnBoxVitration_clicked()
{
    if (m_vitrationChecked) {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = false;
    } else {
        ui->boxVitration->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_vitrationChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x0007bcb4
// SYMBOL: _ZN8Settings20on_btnBoxPid_clickedEv
void Settings::on_btnBoxPid_clicked()
{
    if (m_pidChecked) {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/unchecked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = false;
    } else {
        ui->boxPid->setStyleSheet("background-image: url(:/res/icon/settings/checked.png);background-color: #3E3E3E;border:0px;background-repeat: no-repeat;background-position: center;");
        m_pidChecked = true;
    }
    if (!m_levelChecked && !m_vitrationChecked && !m_pidChecked) {
        ui->start->hide();
    } else {
        ui->start->show();
    }
}

// ===== keyboard.cpp (Keyboard::* 0xe53c0..0xe6d58) =====
namespace Ui {
class Keyboard {
public:
    uint8_t pad0[0xfc];
    QPushButton *specialUp;   // +0xfc (setupUi store; on_specialUp_clicked [ui,#0xfc])
    QPushButton *specialDown; // +0x100
    // Carved per canonical keyboard_ui.cpp Ui::Keyboard (setupUi @0xe859c stores; pointer slots only):
    QPushButton *backSpecial;       // +0x104 "backSpecial"
    QPushButton *special_digital;   // +0x108 "special_digital"
    QPushButton *specialSpace;      // +0x10c "specialSpace"
    QWidget *widget;                // +0x110 "widget" (container parent)
    QToolButton *hidePasswd; // +0x114: QToolButton ctor in Ui_Keyboard::setupUi (canonical keyboard_ui.cpp Ui::Keyboard spells QToolButton*); on_hidePasswd_clicked (0xe5498) setIcon target [ui,#0x114]
    QLineEdit *lineEdit;            // +0x118 (setupUi objectName "pinyin"; Enter text() @0xe5af8)
    QPushButton *back2;             // +0x11c "back2" (canonical tail; ui never allocated here)
    QPushButton *pushButton_Enter;  // +0x120 "pushButton_Enter"
    QLabel *tip;                    // +0x124 "tip" (QLabel ctor in setupUi; canonical keyboard_ui.cpp Ui::Keyboard QLabel*)
};
}

// Stock spelling Table_Diaplay_Mode (keyboard_ui.cpp canonical enum;
// MODE_DIGITAL=0, MODE_UPPER=1, MODE_LOWER=2, MODE_SIGN=3).
enum Table_Diaplay_Mode {
    MODE_DIGITAL = 0,
    MODE_UPPER = 1,
    MODE_LOWER = 2,
    MODE_SIGN = 3
};

class Keyboard : public QDialog {
public:
    // _ZN8Keyboard16staticMetaObjectE @0x3d9770, 16B OBJECT GLOBAL
    // sec15 (.rodata); _ZTI8Keyboard @0x3d9e98 (12B) / _ZTV8Keyboard
    // @0x3d9ea8 (264B), base _ZTI7QDialog @0x6a17f0.
    static const QMetaObject staticMetaObject;
    // _ZN8Keyboard12instKeyboardE @0x6a1f78, 4B OBJECT GLOBAL sec26 (.bss).
    static Keyboard *instKeyboard;
    // _ZN8Keyboard12LowerKeyCodeE @0x6a1e38, 104B OBJECT GLOBAL sec26
    // (.bss); _ZN8Keyboard10CapKeyCodeE @0x6a1ea0, 104B sec26.
    static QString LowerKeyCode[26];
    static QString CapKeyCode[26];
    // _ZN8Keyboard11SpecialCodeE @0x6a1f08, 108B OBJECT GLOBAL sec26 (.bss).
    static QString SpecialCode[3][9];

    Ui::Keyboard *ui;
    Table_Diaplay_Mode m_displayMode; // +0x18: passed to displayMode(); 0=digital/2=letter/3=sign slots (0xe538c-0xe53a0); type per keyboard_ui.cpp
    int m_specialPage;
    QToolButton *m_letterBtns[26];
    QToolButton *m_specialBtns[9];
    QString m_text;               // +0xac
    QString m_initText;           // +0xb0: ctor QString arg2, released in ~Keyboard (0xe6e04/0xe597c; keyboard_ui.cpp canonical)
    uint32_t m_unkB4;             // +0xb4: zero-init in ctor (0xe6f7a); sealed/dormant (canonical keyboard_ui.cpp/Keyboard.h spelling)
    bool m_unkB8;                 // +0xb8: zero-init in ctor (0xe70be); sealed/dormant (canonical keyboard_ui.cpp/Keyboard.h spelling)
    bool m_hidePasswd;            // +0xb9: ctor bool arg1, read in del/get_key_letter (0xe53e4/0xe64b4)
    bool m_hidePasswdVisible;     // +0xba: inverse of m_hidePasswd toggled in on_hidePasswd_clicked (0xe5498 ldrb/strb [r0,#0xba] + [r0,#0xb9])
    bool m_notEmpty;              // +0xbb: ctor bool arg3 (0xe6e22); Enter (0xe5a68): ldrb [r7,#0xbb] @0xe5c64, if set and trimmed length [r2,#8]==0 shows ConfirmDialog "Can not is empty." (0x3ad61c @0xe5f76)
    bool m_checkLength;           // +0xbc: ctor bool arg4 (0xe6e2c); Enter: ldrb [r7,#0xbc] @0xe5c6e gates range check, if set shows "The range of characters is: " (0x3ad630) + bounds
    uint8_t pad_bd[3];
    int m_minLength;              // +0xc0: ctor int arg1 (0xe6e26); Enter: ldr [r7,#0xc0] @0xe5ce4 vs trimmed length, @0xe5d3c printed as range lower bound (keyboard_ui.cpp canonical name)
    int m_maxLength;              // +0xc4: ctor int arg2 (0xe6e30); Enter: ldr [r7,#0xc4] @0xe5dce printed as range upper bound, @0xe60b0 vs trimmed length

    void get_key_letter(QString str);
    void on_hidePasswd_clicked();
    void on_toolButton_del_pressed();
    void on_specialUp_clicked();
    void on_specialDown_clicked();
    void slot_click_btn_file();
    void slot_special_clicked();
    void on_toolButton_space_pressed();
    void on_toolButton_1_clicked();
    void on_toolButton_2_clicked();
    void on_toolButton_3_clicked();
    void on_toolButton_4_clicked();
    void on_toolButton_5_clicked();
    void on_toolButton_6_clicked();
    void on_toolButton_7_clicked();
    void on_toolButton_8_clicked();
    void on_toolButton_9_clicked();
    void on_toolButton_0_clicked();
    void on_spaceNumber_clicked();
    void on_pointNumber_clicked();
    void on_specialSpace_clicked();
    void on_point_clicked();
};

// Offset-verified layout pins (real Qt 4.8.6 bases): fail compile
// if any evidenced offset drifts. Evidence: Settings stores
// @0x75b2c (m_cameraStatus)/0x7ac32-0x7ac34/0x7935e and Ui loads;
// Keyboard ctor @0xe6e04-0xe6e30, Enter @0xe5c64-0xe60b0, Ui loads
// [ui,#0xfc/#0x100/#0x118] (canonical: keyboard_ui.cpp pins).
typedef char kb11_assert_set_ui[(offsetof(Settings, ui) == 0x18) ? 1 : -1];
typedef char kb11_assert_set_moveStep[(offsetof(Settings, m_moveStep) == 0x20) ? 1 : -1];
typedef char kb11_assert_set_camStatus[(offsetof(Settings, m_cameraStatus) == 0x24) ? 1 : -1];
typedef char kb11_assert_set_xPos[(offsetof(Settings, m_xPos) == 0x28) ? 1 : -1];
typedef char kb11_assert_set_recommendY[(offsetof(Settings, m_recommendY) == 0x44) ? 1 : -1];
typedef char kb11_assert_set_remain[(offsetof(Settings, m_remainSeconds) == 0x48) ? 1 : -1];
typedef char kb11_assert_set_mesh[(offsetof(Settings, m_mesh) == 0x4c) ? 1 : -1];
typedef char kb11_assert_set_meshLabels[(offsetof(Settings, m_meshLabels) == 0x178) ? 1 : -1];
typedef char kb11_assert_set_level[(offsetof(Settings, m_levelChecked) == 0x1dc) ? 1 : -1];
typedef char kb11_assert_set_calibrating[(offsetof(Settings, m_calibrating) == 0x1e8) ? 1 : -1];
typedef char kb11_assert_set_camInited[(offsetof(Settings, m_cameraWidgetInited) == 0x1f0) ? 1 : -1];
typedef char kb11_assert_set_isCameraInit[(offsetof(Settings, m_isCameraInit) == 0x1f1) ? 1 : -1];
typedef char kb11_assert_set_camMutex[(offsetof(Settings, m_cameraMutex) == 0x1f4) ? 1 : -1];
typedef char kb11_assert_set_sizeof[(sizeof(Settings) == 0x1f8) ? 1 : -1];
typedef char kb11_assert_acd_text_sizeof[(sizeof(AutoCloseDialog) == 0x1c) ? 1 : -1];
typedef char kb11_assert_acd_text[(offsetof(AutoCloseDialog, m_text) == 0x18) ? 1 : -1];
typedef char kb11_assert_set_timer[(offsetof(Settings, m_timer) == 0x1c) ? 1 : -1];
typedef char kb11_assert_ui_set_boxLevel[(offsetof(Ui::Settings, boxLevel) == 0xc8) ? 1 : -1];
typedef char kb11_assert_ui_set_tabCamera[(offsetof(Ui::Settings, tabCamera) == 0x1a4) ? 1 : -1];
typedef char kb11_assert_ui_set_cameraSwitch[(offsetof(Ui::Settings, cameraSwitch) == 0x1b0) ? 1 : -1];
typedef char kb11_assert_ui_set_pictureIcon[(offsetof(Ui::Settings, pictureIcon) == 0x1c4) ? 1 : -1];
typedef char kb11_assert_ui_set_internal[(offsetof(Ui::Settings, internal) == 0x1d8) ? 1 : -1];
typedef char kb11_assert_ui_specialUp[(offsetof(Ui::Keyboard, specialUp) == 0xfc) ? 1 : -1];
typedef char kb11_assert_ui_kb_specialDown[(offsetof(Ui::Keyboard, specialDown) == 0x100) ? 1 : -1];
typedef char kb11_assert_ui_lineEdit[(offsetof(Ui::Keyboard, lineEdit) == 0x118) ? 1 : -1];
typedef char kb11_assert_ui_hidePasswd[(offsetof(Ui::Keyboard, hidePasswd) == 0x114) ? 1 : -1];
typedef char kb11_assert_kb_ui[(offsetof(Keyboard, ui) == 0x14) ? 1 : -1];
typedef char kb11_assert_kb_displayMode[(offsetof(Keyboard, m_displayMode) == 0x18) ? 1 : -1];
typedef char kb11_assert_kb_letterBtns[(offsetof(Keyboard, m_letterBtns) == 0x20) ? 1 : -1];
typedef char kb11_assert_kb_specialBtns[(offsetof(Keyboard, m_specialBtns) == 0x88) ? 1 : -1];
typedef char kb11_assert_kb_text[(offsetof(Keyboard, m_text) == 0xac) ? 1 : -1];
typedef char kb11_assert_kb_initText[(offsetof(Keyboard, m_initText) == 0xb0) ? 1 : -1];
typedef char kb11_assert_kb_unkB4[(offsetof(Keyboard, m_unkB4) == 0xb4) ? 1 : -1];
typedef char kb11_assert_kb_unkB8[(offsetof(Keyboard, m_unkB8) == 0xb8) ? 1 : -1];
typedef char kb11_assert_kb_hidePasswd[(offsetof(Keyboard, m_hidePasswd) == 0xb9) ? 1 : -1];
typedef char kb11_assert_kb_notEmpty[(offsetof(Keyboard, m_notEmpty) == 0xbb) ? 1 : -1];
typedef char kb11_assert_kb_checkLength[(offsetof(Keyboard, m_checkLength) == 0xbc) ? 1 : -1];
typedef char kb11_assert_kb_minLength[(offsetof(Keyboard, m_minLength) == 0xc0) ? 1 : -1];
typedef char kb11_assert_kb_maxLength[(offsetof(Keyboard, m_maxLength) == 0xc4) ? 1 : -1];
typedef char kb11_assert_kb_size[(sizeof(Keyboard) == 0xc8) ? 1 : -1];
// Carved interiors (setupUi objectNames, canonical sibling TUs):
typedef char kb11_assert_ui_set_btnBoxLevel[(offsetof(Ui::Settings, btnBoxLevel) == 0xc0) ? 1 : -1];
typedef char kb11_assert_ui_set_videoSwitch[(offsetof(Ui::Settings, videoSwitch) == 0x1b4) ? 1 : -1];
typedef char kb11_assert_ui_set_hideCamera[(offsetof(Ui::Settings, hideCamera) == 0x1f4) ? 1 : -1];
typedef char kb11_assert_ui_kb_backSpecial[(offsetof(Ui::Keyboard, backSpecial) == 0x104) ? 1 : -1];
typedef char kb11_assert_ui_kb_tip[(offsetof(Ui::Keyboard, tip) == 0x124) ? 1 : -1];
typedef char kb11_assert_scp_ui[(offsetof(ShowCameraPicture, ui) == 0x20) ? 1 : -1];
typedef char kb11_assert_scp_mode[(offsetof(ShowCameraPicture, m_mode) == 0x30) ? 1 : -1];
typedef char kb11_assert_scp_selectMode[(offsetof(ShowCameraPicture, m_bSelectMode) == 0x7c) ? 1 : -1];
typedef char kb11_assert_acd_ui[(offsetof(AutoCloseDialog, ui) == 0x14) ? 1 : -1];
typedef char kb11_assert_cd_ui[(offsetof(ConfirmDialog, ui) == 0x14) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x000e53c0
// SYMBOL: _ZN8Keyboard25on_toolButton_del_pressedEv
void Keyboard::on_toolButton_del_pressed()
{
    int pos = ui->lineEdit->cursorPosition();
    if (pos > 0) {
        m_text.remove(pos - 1, 1);
        if (m_hidePasswd) {
            QString mask;
            mask.fill('*', m_text.length());
            ui->lineEdit->setText(mask);
        } else {
            ui->lineEdit->setText(m_text);
        }
        ui->lineEdit->setCursorPosition(pos - 1);
    } else {
        ui->lineEdit->setCursorPosition(0);
    }
}

// ADDRESS: FIRMWAREEXE 0x000e5498
// SYMBOL: _ZN8Keyboard21on_hidePasswd_clickedEv
void Keyboard::on_hidePasswd_clicked()
{
    if (m_hidePasswdVisible) {
        m_hidePasswdVisible = false;
        m_hidePasswd = false;
        ui->lineEdit->setText(m_text);
        ui->hidePasswd->setIcon(QIcon(kb_icon_anchor.icon + "hide_c.png"));
    } else {
        m_hidePasswdVisible = true;
        m_hidePasswd = true;
        QString mask;
        mask.fill('*', m_text.length());
        ui->lineEdit->setText(mask);
        ui->hidePasswd->setIcon(QIcon(kb_icon_anchor.icon + "hide.png"));
    }
}

// ADDRESS: FIRMWAREEXE 0x000e6644
// SYMBOL: _ZN8Keyboard19slot_click_btn_fileEv
void Keyboard::slot_click_btn_file()
{
    QToolButton *btn = (QToolButton *)sender();
    for (int i = 0; i < 26; i++) {
        if (btn == m_letterBtns[i]) {
            QString text = btn->text();
            if (text == "&&") {
                text = "&";
            }
            get_key_letter(text);
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000e679c
// SYMBOL: _ZN8Keyboard20slot_special_clickedEv
void Keyboard::slot_special_clicked()
{
    QToolButton *btn = (QToolButton *)sender();
    for (int i = 0; i < 9; i++) {
        if (btn == m_specialBtns[i]) {
            QString text = btn->text();
            if (text == "&&") {
                text = "&";
            }
            get_key_letter(text);
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x000e68f8
// SYMBOL: _ZN8Keyboard27on_toolButton_space_pressedEv
void Keyboard::on_toolButton_space_pressed()
{
    get_key_letter(" ");
}

// ADDRESS: FIRMWAREEXE 0x000e6948
// SYMBOL: _ZN8Keyboard23on_toolButton_1_clickedEv
void Keyboard::on_toolButton_1_clicked()
{
    get_key_letter("1");
}

// ADDRESS: FIRMWAREEXE 0x000e6998
// SYMBOL: _ZN8Keyboard23on_toolButton_2_clickedEv
void Keyboard::on_toolButton_2_clicked()
{
    get_key_letter("2");
}

// ADDRESS: FIRMWAREEXE 0x000e69e8
// SYMBOL: _ZN8Keyboard23on_toolButton_3_clickedEv
void Keyboard::on_toolButton_3_clicked()
{
    get_key_letter("3");
}

// ADDRESS: FIRMWAREEXE 0x000e6a38
// SYMBOL: _ZN8Keyboard23on_toolButton_4_clickedEv
void Keyboard::on_toolButton_4_clicked()
{
    get_key_letter("4");
}

// ADDRESS: FIRMWAREEXE 0x000e6a88
// SYMBOL: _ZN8Keyboard23on_toolButton_5_clickedEv
void Keyboard::on_toolButton_5_clicked()
{
    get_key_letter("5");
}

// ADDRESS: FIRMWAREEXE 0x000e6ad8
// SYMBOL: _ZN8Keyboard23on_toolButton_6_clickedEv
void Keyboard::on_toolButton_6_clicked()
{
    get_key_letter("6");
}

// ADDRESS: FIRMWAREEXE 0x000e6b28
// SYMBOL: _ZN8Keyboard23on_toolButton_7_clickedEv
void Keyboard::on_toolButton_7_clicked()
{
    get_key_letter("7");
}

// ADDRESS: FIRMWAREEXE 0x000e6b78
// SYMBOL: _ZN8Keyboard23on_toolButton_8_clickedEv
void Keyboard::on_toolButton_8_clicked()
{
    get_key_letter("8");
}

// ADDRESS: FIRMWAREEXE 0x000e6bc8
// SYMBOL: _ZN8Keyboard23on_toolButton_9_clickedEv
void Keyboard::on_toolButton_9_clicked()
{
    get_key_letter("9");
}

// ADDRESS: FIRMWAREEXE 0x000e6c18
// SYMBOL: _ZN8Keyboard23on_toolButton_0_clickedEv
void Keyboard::on_toolButton_0_clicked()
{
    get_key_letter("0");
}

// ADDRESS: FIRMWAREEXE 0x000e6c68
// SYMBOL: _ZN8Keyboard22on_spaceNumber_clickedEv
void Keyboard::on_spaceNumber_clicked()
{
    get_key_letter(" ");
}

// ADDRESS: FIRMWAREEXE 0x000e6cb8
// SYMBOL: _ZN8Keyboard22on_pointNumber_clickedEv
void Keyboard::on_pointNumber_clicked()
{
    get_key_letter(".");
}

// ADDRESS: FIRMWAREEXE 0x000e6d08
// SYMBOL: _ZN8Keyboard23on_specialSpace_clickedEv
void Keyboard::on_specialSpace_clicked()
{
    get_key_letter(" ");
}

// ADDRESS: FIRMWAREEXE 0x000e6d58
// SYMBOL: _ZN8Keyboard16on_point_clickedEv
void Keyboard::on_point_clicked()
{
    get_key_letter(".");
}

// ===== setTempDialog.cpp (SetTempDialog::* 0x11662c..0x117670) =====
// Ui::SetTempDialog partial per setupUi @0x113d54 objectNames
// (canonical Include/classes/SetTempDialog.h Ui::SetTempDialog):
// "label" +0x10, "temp" +0x1c, numberClear +0x54
// (on_numberClear_{pressed,released} ldr [ui,#0x54]; on_decrease/
// on_ok ldr [ui,#0x1c] is the temp readout, formerly misnamed
// `label` here). Only temp/numberClear accessed in this TU.
namespace Ui {
class SetTempDialog {
public:
    uint8_t pad0[0x10];
    QLabel *label;             // +0x10 "label" (setupUi; unused here)
    uint8_t pad1[8];
    QLabel *temp;              // +0x1c "temp" (editable readout)
    uint8_t pad2[0x54 - 0x20];
    QPushButton *numberClear;  // +0x54
};
}

class SetTempDialog : public QDialog {
public:
    Ui::SetTempDialog *ui;
    int m_maxTemp;
    int m_minTemp;
    int m_curTemp;

    void sig_sendValue(int val);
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
    void on_numberClear_pressed();
    void on_numberClear_released();
};

// ADDRESS: FIRMWAREEXE 0x0011662c
// SYMBOL: _ZN13SetTempDialog19on_decrease_clickedEv
void SetTempDialog::on_decrease_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    m_curTemp--;
    if (m_curTemp <= m_minTemp) {
        m_curTemp = m_minTemp;
    }
    ui->temp->setText(QString().number(m_curTemp));
}

// ADDRESS: FIRMWAREEXE 0x001166fc
// SYMBOL: _ZN13SetTempDialog19on_increase_clickedEv
void SetTempDialog::on_increase_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    m_curTemp++;
    if (m_curTemp >= m_maxTemp) {
        m_curTemp = m_maxTemp;
    }
    ui->temp->setText(QString().number(m_curTemp));
}

// ADDRESS: FIRMWAREEXE 0x001167cc
// SYMBOL: _ZN13SetTempDialog13on_ok_clickedEv
void SetTempDialog::on_ok_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    sig_sendValue(m_curTemp);
    close();
}

// ADDRESS: FIRMWAREEXE 0x00116838
// SYMBOL: _ZN13SetTempDialog18on_number0_clickedEv
void SetTempDialog::on_number0_clicked()
{
    ui->temp->setText(ui->temp->text() + "0");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("0");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011697c
// SYMBOL: _ZN13SetTempDialog18on_number1_clickedEv
void SetTempDialog::on_number1_clicked()
{
    ui->temp->setText(ui->temp->text() + "1");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("1");
    }
}

// ADDRESS: FIRMWAREEXE 0x00116ac0
// SYMBOL: _ZN13SetTempDialog18on_number2_clickedEv
void SetTempDialog::on_number2_clicked()
{
    ui->temp->setText(ui->temp->text() + "2");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("2");
    }
}

// ADDRESS: FIRMWAREEXE 0x00116c04
// SYMBOL: _ZN13SetTempDialog18on_number3_clickedEv
void SetTempDialog::on_number3_clicked()
{
    ui->temp->setText(ui->temp->text() + "3");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("3");
    }
}

// ADDRESS: FIRMWAREEXE 0x00116d48
// SYMBOL: _ZN13SetTempDialog18on_number4_clickedEv
void SetTempDialog::on_number4_clicked()
{
    ui->temp->setText(ui->temp->text() + "4");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("4");
    }
}

// ADDRESS: FIRMWAREEXE 0x00116e8c
// SYMBOL: _ZN13SetTempDialog18on_number5_clickedEv
void SetTempDialog::on_number5_clicked()
{
    ui->temp->setText(ui->temp->text() + "5");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("5");
    }
}

// ADDRESS: FIRMWAREEXE 0x00116fd0
// SYMBOL: _ZN13SetTempDialog18on_number6_clickedEv
void SetTempDialog::on_number6_clicked()
{
    ui->temp->setText(ui->temp->text() + "6");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("6");
    }
}

// ADDRESS: FIRMWAREEXE 0x00117114
// SYMBOL: _ZN13SetTempDialog18on_number7_clickedEv
void SetTempDialog::on_number7_clicked()
{
    ui->temp->setText(ui->temp->text() + "7");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("7");
    }
}

// ADDRESS: FIRMWAREEXE 0x00117258
// SYMBOL: _ZN13SetTempDialog18on_number8_clickedEv
void SetTempDialog::on_number8_clicked()
{
    ui->temp->setText(ui->temp->text() + "8");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("8");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011739c
// SYMBOL: _ZN13SetTempDialog18on_number9_clickedEv
void SetTempDialog::on_number9_clicked()
{
    ui->temp->setText(ui->temp->text() + "9");
    if (ui->temp->text().toInt() > m_maxTemp) {
        ui->temp->setText("9");
    }
}

// ADDRESS: FIRMWAREEXE 0x001174e0
// SYMBOL: _ZN13SetTempDialog23on_numberDelete_clickedEv
void SetTempDialog::on_numberDelete_clicked()
{
    QString text = ui->temp->text();
    ui->temp->setText(text.mid(0, text.size() - 1));
}

// ADDRESS: FIRMWAREEXE 0x0011755c
// SYMBOL: _ZN13SetTempDialog22on_numberClear_clickedEv
void SetTempDialog::on_numberClear_clicked()
{
    ui->temp->setText("");
}

// ADDRESS: FIRMWAREEXE 0x001175ac
// SYMBOL: _ZN13SetTempDialog22on_numberClear_pressedEv
void SetTempDialog::on_numberClear_pressed()
{
    ui->numberClear->setIconSize(QSize(64, 64));
    ui->numberClear->setIcon(QIcon(ICON_PATH + "main/clear_c.png"));
}

// ADDRESS: FIRMWAREEXE 0x00117670
// SYMBOL: _ZN13SetTempDialog23on_numberClear_releasedEv
void SetTempDialog::on_numberClear_released()
{
    ui->numberClear->setIconSize(QSize(64, 64));
    ui->numberClear->setIcon(QIcon(ICON_PATH + "main/clear.png"));
}

// ===== customTemp.cpp (CustomTemp::* 0x17d094..0x17d8a0) =====
// Ui::CustomTemp full layout per Ui_CustomTemp::setupUi @0x17e310
// (4716B, 21 stores str [r4,#off] before setObjectName; verified
// 2026-12-15 against binary: +0x18 store pairs with "temp" VA
// 0x397c34, +0x0c with "label" 0x39ed8c, +0x04/+0x08 with
// "title" 0x398a84/"ok" 0x39881c):
// widget/title/ok/label/decrease/increase/temp/cancel/
// widgetNumber/number1...number9/number0/numberDelete/numberClear
// at +0x00..+0x50. Binary on_decrease_clicked @0x17d094 loads
// [ui,#0x18] (ldr r1,[r3,#0x18] @0x17d09e), the "temp" QLabel
// slot -- the editable readout, cf. SetTempDialog ui->temp above.
// Bodies formerly spelled that slot `label`; renamed to the
// setupUi-evidenced `temp` (rename only, offset unchanged).
// QPushButton ctor PLT 0x2efc8 for ok/decrease/increase/cancel/
// number* (cf. ff_batch7_ui.cpp QToolButton note: same PLT stub,
// distinct Qt type QPushButton here per appendDigit/on_number*
// setText-free button slots).
namespace Ui {
class CustomTemp {
public:
    QWidget *widget;           // +0x00 "widget"
    QLabel *title;             // +0x04 "title"
    QPushButton *ok;           // +0x08 "ok"
    QLabel *label;             // +0x0c "label" (setupUi display slot)
    QPushButton *decrease;     // +0x10 "decrease"
    QPushButton *increase;     // +0x14 "increase" (0x3b0004)
    QLabel *temp;              // +0x18 "temp" (editable readout; ex-`label`)
    QPushButton *cancel;       // +0x1c "cancel"
    QWidget *widgetNumber;     // +0x20 "widgetNumber"
    QPushButton *number1;      // +0x24 "number1"
    QPushButton *number2;      // +0x28 "number2"
    QPushButton *number3;      // +0x2c "number3"
    QPushButton *number6;      // +0x30 "number6"
    QPushButton *number4;      // +0x34 "number4"
    QPushButton *number5;      // +0x38 "number5"
    QPushButton *number9;      // +0x3c "number9"
    QPushButton *number7;      // +0x40 "number7"
    QPushButton *number8;      // +0x44 "number8"
    QPushButton *number0;      // +0x48 "number0"
    QPushButton *numberDelete; // +0x4c "numberDelete"
    QPushButton *numberClear;  // +0x50 "numberClear"
};
}

class CustomTemp : public QDialog {
public:
    Ui::CustomTemp *ui;
    int m_maxTemp;
    int m_minTemp;
    int m_curTemp;

    void sig_sendValue(int val);
    void appendDigit(const QString &digit);
    void on_decrease_clicked();
    void on_increase_clicked();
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
    void on_ok_clicked();
    void on_numberClear_pressed();
    void on_numberClear_released();
};

// ADDRESS: FIRMWAREEXE 0x0017d094
// SYMBOL: _ZN10CustomTemp19on_decrease_clickedEv
void CustomTemp::on_decrease_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    m_curTemp--;
    if (m_curTemp <= m_minTemp) {
        m_curTemp = m_minTemp;
    }
    ui->temp->setText(QString().number(m_curTemp));
}

// ADDRESS: FIRMWAREEXE 0x0017d164
// SYMBOL: _ZN10CustomTemp19on_increase_clickedEv
void CustomTemp::on_increase_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    m_curTemp++;
    if (m_curTemp >= m_maxTemp) {
        m_curTemp = m_maxTemp;
    }
    ui->temp->setText(QString().number(m_curTemp));
}

// ADDRESS: FIRMWAREEXE 0x0017d234
// SYMBOL: _ZN10CustomTemp11appendDigitERK7QString
void CustomTemp::appendDigit(const QString &digit)
{
    QString newText = ui->temp->text() + digit;
    int val = newText.toInt();
    if (val > m_maxTemp) {
        ui->temp->setText(QString::number(m_maxTemp));
        return;
    }
    if (val < m_minTemp && newText.length() > 2) {
        ui->temp->setText(QString::number(m_minTemp));
        return;
    }
    ui->temp->setText(newText);
}

// ADDRESS: FIRMWAREEXE 0x0017d384
// SYMBOL: _ZN10CustomTemp18on_number0_clickedEv
void CustomTemp::on_number0_clicked()
{
    appendDigit("0");
}

// ADDRESS: FIRMWAREEXE 0x0017d3d4
// SYMBOL: _ZN10CustomTemp18on_number1_clickedEv
void CustomTemp::on_number1_clicked()
{
    appendDigit("1");
}

// ADDRESS: FIRMWAREEXE 0x0017d424
// SYMBOL: _ZN10CustomTemp18on_number2_clickedEv
void CustomTemp::on_number2_clicked()
{
    appendDigit("2");
}

// ADDRESS: FIRMWAREEXE 0x0017d474
// SYMBOL: _ZN10CustomTemp18on_number3_clickedEv
void CustomTemp::on_number3_clicked()
{
    appendDigit("3");
}

// ADDRESS: FIRMWAREEXE 0x0017d4c4
// SYMBOL: _ZN10CustomTemp18on_number4_clickedEv
void CustomTemp::on_number4_clicked()
{
    appendDigit("4");
}

// ADDRESS: FIRMWAREEXE 0x0017d514
// SYMBOL: _ZN10CustomTemp18on_number5_clickedEv
void CustomTemp::on_number5_clicked()
{
    appendDigit("5");
}

// ADDRESS: FIRMWAREEXE 0x0017d564
// SYMBOL: _ZN10CustomTemp18on_number6_clickedEv
void CustomTemp::on_number6_clicked()
{
    appendDigit("6");
}

// ADDRESS: FIRMWAREEXE 0x0017d5b4
// SYMBOL: _ZN10CustomTemp18on_number7_clickedEv
void CustomTemp::on_number7_clicked()
{
    appendDigit("7");
}

// ADDRESS: FIRMWAREEXE 0x0017d604
// SYMBOL: _ZN10CustomTemp18on_number8_clickedEv
void CustomTemp::on_number8_clicked()
{
    appendDigit("8");
}

// ADDRESS: FIRMWAREEXE 0x0017d654
// SYMBOL: _ZN10CustomTemp18on_number9_clickedEv
void CustomTemp::on_number9_clicked()
{
    appendDigit("9");
}

// ADDRESS: FIRMWAREEXE 0x0017d6a4
// SYMBOL: _ZN10CustomTemp23on_numberDelete_clickedEv
void CustomTemp::on_numberDelete_clicked()
{
    QString text = ui->temp->text();
    ui->temp->setText(text.mid(0, text.size() - 1));
}

// ADDRESS: FIRMWAREEXE 0x0017d720
// SYMBOL: _ZN10CustomTemp22on_numberClear_clickedEv
void CustomTemp::on_numberClear_clicked()
{
    ui->temp->setText("");
}

// ADDRESS: FIRMWAREEXE 0x0017d770
// SYMBOL: _ZN10CustomTemp13on_ok_clickedEv
void CustomTemp::on_ok_clicked()
{
    m_curTemp = ui->temp->text().toInt();
    if (m_curTemp < m_minTemp) {
        m_curTemp = m_minTemp;
    }
    if (m_curTemp > m_maxTemp) {
        m_curTemp = m_maxTemp;
    }
    sig_sendValue(m_curTemp);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0017d7dc
// SYMBOL: _ZN10CustomTemp22on_numberClear_pressedEv
void CustomTemp::on_numberClear_pressed()
{
    ui->numberClear->setIconSize(QSize(64, 64));
    ui->numberClear->setIcon(QIcon(ICON_PATH + "main/clear_c.png"));
}

// ADDRESS: FIRMWAREEXE 0x0017d8a0
// SYMBOL: _ZN10CustomTemp23on_numberClear_releasedEv
void CustomTemp::on_numberClear_released()
{
    ui->numberClear->setIconSize(QSize(64, 64));
    ui->numberClear->setIcon(QIcon(ICON_PATH + "main/clear.png"));
}

// ===== extruderTypeInfo.cpp (ExtruderTypeInfo::* 0x1e53e4..0x1e5850) =====
// Ui::ExtruderTypeInfo partial: btnType1..4 at +0x04/+0x08/+0x0c/+0x10
// in btnType1,2,4,3 declaration order (on_btnType*_ bodies ldr
// those slots); slot bodies use ui->btnTypeN names, so the
// 4-before-3 order is evidenced, not a typo to reorder.
namespace Ui {
class ExtruderTypeInfo {
public:
    uint8_t pad0[0x4];
    QPushButton *btnType1; // +0x04
    QPushButton *btnType2; // +0x08
    QPushButton *btnType4; // +0x0c
    QPushButton *btnType3; // +0x10
};
}

class ExtruderTypeInfo : public QDialog {
public:
    Ui::ExtruderTypeInfo *ui;

    void confirmTypeInfo(QString type);
    void on_btnType1_clicked();
    void on_btnType2_clicked();
    void on_btnType3_clicked();
    void on_btnType4_clicked();
    void on_btnType1_pressed();
    void on_btnType2_pressed();
    void on_btnType3_pressed();
    void on_btnType4_pressed();
};

// ADDRESS: FIRMWAREEXE 0x001e53e4
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType1_clickedEv
void ExtruderTypeInfo::on_btnType1_clicked()
{
    confirmTypeInfo("0.25mm");
    close();
}

// ADDRESS: FIRMWAREEXE 0x001e5438
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType2_clickedEv
void ExtruderTypeInfo::on_btnType2_clicked()
{
    confirmTypeInfo("0.4mm");
    close();
}

// ADDRESS: FIRMWAREEXE 0x001e548c
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType3_clickedEv
void ExtruderTypeInfo::on_btnType3_clicked()
{
    confirmTypeInfo("0.6mm");
    close();
}

// ADDRESS: FIRMWAREEXE 0x001e54e0
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType4_clickedEv
void ExtruderTypeInfo::on_btnType4_clicked()
{
    confirmTypeInfo("0.8mm");
    close();
}

// ADDRESS: FIRMWAREEXE 0x001e5538
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType1_pressedEv
void ExtruderTypeInfo::on_btnType1_pressed()
{
    ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001e5640
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType2_pressedEv
void ExtruderTypeInfo::on_btnType2_pressed()
{
    ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001e5748
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType3_pressedEv
void ExtruderTypeInfo::on_btnType3_pressed()
{
    ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
    ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
}

// ADDRESS: FIRMWAREEXE 0x001e5850
// SYMBOL: _ZN16ExtruderTypeInfo19on_btnType4_pressedEv
void ExtruderTypeInfo::on_btnType4_pressed()
{
    ui->btnType1->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType2->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType3->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;");
    ui->btnType4->setStyleSheet("font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;");
}

// --- Appended dialog D1 candidates (skeletons errorDialog.cpp/
// loadFilament.cpp/unloadFilament.cpp; unbound, no ADDRESS anchor,
// cf. ff_batch7_extra.cpp dialog D1 pattern). File strings verified
// in .rodata (__func__ objects @0x3cc790/~ErrorDialog,
// 0x3b0724/~LoadFilament, 0x3b0d74/~UnloadFilament); inst globals
// @0x6a24d0/@0x6a207c/@0x6a2090,
// ui@+0x14. Load/Unload D1 also
// disconnects m_timer @0x32114 (QObject::disconnect PLT) before
// deleting it; the m_serial slot at this+0x10 is the timer's own
// virtual disconnect in both VAs. Empty ~Class() stubs in
// moc_metacall.cpp are vtable-only; these are the real bodies
// pending toml-owner binding. ---
// Canonical Ui types (scoped headers): Ui::ErrorDialog 20B
// (include/classes/ErrorDialog.h: widget/title/close/label/icon
// +0x00..+0x10, setupUi @0x236d60); Ui::LoadFilament /
// Ui::UnloadFilament complete tails per include/classes/
// LoadFilament.h (ui +0x14..m_filType +0x40, sizeof 0x44) and
// ff_batch11_dialogs.cpp UnloadFilament twin (ui +0x14,
// m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20,
// m_retryCount +0x24, m_elapsedSec +0x28, m_isIdle +0x2c,
// pad_2d +0x2d..+0x33, m_state +0x34; UnloadFilament.h carries
// no data members, tail from canonical dialogs TU). Former
// `struct Ui_* {}` empty stubs + pad0 hid these offsets; bodies
// below touch only ui/m_timer/inst* (all already at evidenced
// offsets), so the spelling change is layout-identical.
namespace Ui {
struct ErrorDialog {
    QWidget *widget;     // +0x00 "widget" (setupUi @0x236d60)
    QLabel *title;       // +0x04 "title"
    QToolButton *close;  // +0x08 "close"
    QLabel *label;       // +0x0c "label"
    QLabel *icon;        // +0x10 "icon"
};
struct LoadFilament {
    uint8_t pad_00[0x08];
    QWidget *close;              // +0x08 (setupUi @0x11bdf0)
    QLabel *description;         // +0x0c
    QPushButton *showFilamentType; // +0x10
    QPushButton *start;          // +0x14
    QWidget *labelImage;         // +0x18
    QWidget *step1;              // +0x1c "step1"
    QWidget *step2;              // +0x20 "step2"
    QWidget *step3;              // +0x24 "step3"
    QWidget *again;              // +0x28
};
struct UnloadFilament {
    uint8_t pad_00[0x08];
    QWidget *close;              // +0x08 (setupUi @0x120768)
    QLabel *description;         // +0x0c
    QWidget *showFilamentType;   // +0x10
    QPushButton *start;          // +0x14
    QWidget *labelImage;         // +0x18
    QWidget *tipFilament;        // +0x1c
    QWidget *filamentWidget;     // +0x20
    QPushButton *btnPA_CF;       // +0x24 "btnPA_CF"
    QPushButton *btnPETG;        // +0x28 "btnPETG"
    QPushButton *btnPA;          // +0x2c "btnPA"
    QPushButton *btnPAHT;        // +0x30 "btnPAHT"
    QPushButton *btnPLA;         // +0x34 "btnPLA"
    QPushButton *btnPET_CF;      // +0x38 "btnPET_CF"
    QPushButton *btnPETG_CF;     // +0x3c "btnPETG_CF"
    QPushButton *btnPLA_CF;      // +0x40 "btnPLA_CF"
    QPushButton *btnABS;         // +0x44 "btnABS"
    QWidget *defineType;         // +0x48 "defineType"
    QWidget *step;               // +0x4c
};
}
class ErrorDialog : public QDialog {
public:
    void *pad0[(0x14 - sizeof(QDialog)) / sizeof(void *)];
    Ui::ErrorDialog *ui; // +0x14
    // _ZN11ErrorDialog15instErrorDialogE @0x6a24d0, 4B OBJECT GLOBAL
    // sec26 (.bss); _ZTI11ErrorDialog @0x3e63a0 (12B, .rodata sec15)
    // base _ZTI7QDialog @0x6a17f0; _ZTV11ErrorDialog @0x3e63b0 (264B);
    // _ZN11ErrorDialog16staticMetaObjectE @0x3e62f0 (16B) superdata
    // _ZN7QDialog16staticMetaObjectE @0x6a14c8; qt_meta_stringdata_
    // ErrorDialog @0x3e6300 (44B) / qt_meta_data_ErrorDialog
    // @0x3e632c (100B) / staticMetaObjectExtraData @0x3e64b8 (8B).
    static ErrorDialog *instErrorDialog;
    static const QMetaObject staticMetaObject;
    virtual ~ErrorDialog();
};
class LoadFilament : public QWidget {
public:
    void *pad0[(0x14 - sizeof(QWidget)) / sizeof(void *)];
    Ui::LoadFilament *ui;    // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20 (LoadFilament.h; ctor store)
    int m_retryCount;       // +0x24 (doLoadProgress ++,>2)
    int m_elapsedSec;       // +0x28 (doLoadProgress ++/s)
    bool m_isIdle;          // +0x2c
    uint8_t pad_2d[0x34 - 0x2d]; // +0x2d..+0x33 alignment pad
    int m_state;            // +0x34
    int m_stateCountdown;   // +0x38 (initWidget=40 @0x11abb8)
    int m_extrudeAmount;    // +0x3c (=0x12c @0x11a638)
    int m_filType;          // +0x40 Filament_Type (showFilamentType store; int-sized here, no enum needed for D1)
    // _ZN12LoadFilament16instLoadFilamentE @0x6a207c, 4B OBJECT GLOBAL
    // sec26 (.bss); _ZTI12LoadFilament @0x3db8f0 (12B, .rodata sec15)
    // base _ZTI7QWidget @0x6a1188; _ZTV12LoadFilament @0x3db900 (252B);
    // _ZN12LoadFilament16staticMetaObjectE @0x3db738 (16B) superdata
    // _ZN7QWidget16staticMetaObjectE @0x6a1820; qt_meta_stringdata_
    // LoadFilament @0x3db748 (187B) / qt_meta_data_LoadFilament
    // @0x3db804 (220B) / staticMetaObjectExtraData @0x3db9fc (8B).
    static LoadFilament *instLoadFilament;
    static const QMetaObject staticMetaObject;
    virtual ~LoadFilament();
};
class UnloadFilament : public QWidget {
public:
    void *pad0[(0x14 - sizeof(QWidget)) / sizeof(void *)];
    Ui::UnloadFilament *ui;  // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20 (ff_batch11_dialogs.cpp twin)
    int m_retryCount;       // +0x24 (doLoadProgress @0x11e91c ++,>2)
    int m_elapsedSec;       // +0x28 (doLoadProgress @0x11e91c ++/s)
    bool m_isIdle;          // +0x2c
    uint8_t pad_2d[0x34 - 0x2d]; // +0x2d..+0x33 alignment pad
    int m_state;            // +0x34
    // _ZN14UnloadFilament18instUnloadFilamentE @0x6a2090, 4B OBJECT
    // GLOBAL sec26 (.bss); _ZTI14UnloadFilament @0x3dbd6c (12B,
    // .rodata sec15) base _ZTI7QWidget @0x6a1188; _ZTV14UnloadFilament
    // @0x3dbd78 (252B); _ZN14UnloadFilament16staticMetaObjectE
    // @0x3dba08 (16B) superdata _ZN7QWidget16staticMetaObjectE
    // @0x6a1820; qt_meta_stringdata_UnloadFilament @0x3dba18 (410B) /
    // qt_meta_data_UnloadFilament @0x3dbbb4 (420B) /
    // staticMetaObjectExtraData @0x3dbe74 (8B).
    static UnloadFilament *instUnloadFilament;
    static const QMetaObject staticMetaObject;
    virtual ~UnloadFilament();
};
// ~ErrorDialog @0x002366e8 (416B, _ZN11ErrorDialogD1Ev, unbound).
ErrorDialog::~ErrorDialog()
{
    qDebug() << "../source/dialog/errorDialog.cpp" << "~ErrorDialog";
    instErrorDialog = 0;
    delete ui;
}
// ~LoadFilament @0x0011b968 (476B, _ZN12LoadFilamentD1Ev, unbound).
// Stock: m_timer->stop() (QTimer::stop PLT @0x32114, single-arg;
// former QObject::disconnect(m_timer,0,0,0) emitted a spurious
// 4-arg call), then if (!Print::instPrint || m_serial->m_buildPaused)
// m_serial->setNozzleHeat(0) (ldrb [m_serial,#0x72] @0x11ba86,
// bl setNozzleHeat @0xbda4c), delete timer + null it, inst=0,
// delete ui (verified by instruction-level rebrew diff 2026-12-15).
LoadFilament::~LoadFilament()
{
    qDebug() << "../source/UI/loadFilament.cpp" << "~LoadFilament";
    m_timer->stop();
    if (Print::instPrint == 0 || m_serial->m_buildPaused) {
        m_serial->setNozzleHeat(0);
    }
    delete m_timer;
    m_timer = 0;
    instLoadFilament = 0;
    delete ui;
}
// ~UnloadFilament @0x0011f830 (476B, _ZN14UnloadFilamentD1Ev, unbound).
UnloadFilament::~UnloadFilament()
{
    qDebug() << "../source/UI/unloadFilament.cpp" << "~UnloadFilament";
    m_timer->stop();
    if (Print::instPrint == 0 || m_serial->m_buildPaused) {
        m_serial->setNozzleHeat(0);
    }
    delete m_timer;
    m_timer = 0;
    instUnloadFilament = 0;
    delete ui;
}
