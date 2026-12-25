#include <QtCore/QCoreApplication>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtCore/QTranslator>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>

// TU ownership (consolidated view; see rebrew-functions.toml for per-VA
// flags/status bindings -- do not move bodies without `rebrew source
// rehome`, never by hand-editing the toml):
//   MoreInfo     moreInfo.cpp      VA 0x0008cbc4-0x00091288  -O2 Qt
//   MachineInfo  machineInfo.cpp   VA 0x0019c4a4-0x0019fc54  -O2 Qt
// Ranges are disjoint (non-contiguous), so the two classes are kept as
// separate sections of this file only until their bindings can be split
// with rebrew tooling; they must not be merged with -O0 (ffsdk/OSS)
// TUs. Moc bodies for these classes live in moc_*.cpp TUs.
// Verified in firmwareExe .symtab (numeric VA order): MoreInfo bodies
// anchored here are the 0x0008cbc4 (slot_temp) .. 0x00091288
// (on_tempDec_clicked) run; the two leading helpers
// (updateEnvButtonText @0x0008ca3c/194B, updateEnvLockButtonText
// @0x0008cb00/194B) are already file=-bound in ff_batch9_final_o2.cpp
// (verified there; duplicating their anchors here conflicts --
// rebrew refuses "address anchor conflicts with the stored source
// binding", so they stay declared-only in this TU, bodies elsewhere);
// MachineInfo bodies are one run 0x0019c4a4
// (on_btnUpdate_pressed) .. 0x0019fc54 (on_btnLcd_clicked). The runs
// are disjoint, i.e. distinct original .o files (moreInfo.cpp /
// machineInfo.cpp), so each class below is a self-contained section
// (Ui struct, class declaration, bodies VA-ascending) and the two
// classes are never interleaved. Both runs are -O2 Qt and thus
// flag-compatible with each other, but rebrew-functions.toml binds
// every VA here to THIS filename: splitting into stock-named
// moreinfo.cpp + machine_info.cpp (machine_info.cpp already exists
// for the thin forwarding wrappers at 0x0019c570..) must go through
// `rebrew source rehome`, never hand moves or hand-editing the toml
// (and rehome requires the destination file to define each moved
// VA, so the split is a rebind-plus-move, not a rebind alone).
// Moc bodies stay in moc_*.cpp TUs. Never merge -O0 ffsdk/OSS TUs.
// Attribution note (re-verified 2026-12-15): slot_xyTest 0x0008f530 +
// slot_zTest 0x0008f878 carry ADDRESS+SYMBOL anchors below and
// verify RELOC (216B each) in this TU, but their rebrew-functions.toml
// rows still have no file=/kind binding (verification-only orphans:
// only size/cflags/status + verification, kind=None); `rebrew source
// rehome` refuses them with "no function row at
// FIRMWAREEXE.0x8f530" (no function row to rehome), so the binding
// needs a rebrew-tooling fix, not a hand-edited toml change. All bound
// rows here stay first-party FUNCTION (MoreInfo/MachineInfo app
// code), never LIBRARY -- the two orphans included: slot_xyTest/
// slot_zTest are FlashForge app slots (0x0008f530/0x0008f878, 216 B
// each, toml rows carry only size/cflags/status+verification, no
// kind LIBRARY), so LIBRARY attribution must not claim them;
// emitted Qt/std weak helpers in this TU likewise stay unanchored
// LIBRARY candidates for match-lib, never FUNCTION anchors here.
// Verified 2026-12-14: `rebrew library
// bind-source` refuses these C++ orphans ("requires a supported
// C symbol and .c source") and `rebrew source register --dry-run`
// on this TU reports 101 functions without creating file=/kind
// rows, so a toml-writing rebrew fix is still required.
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0): 99
// file=-bound rows here (MoreInfo + MachineInfo above) plus the
// two orphan anchors = 101 anchored bodies, all RELOC in
// `rebrew test` below; full symtab runs hold 24 further MoreInfo
// (0x0008cca0..0x00090b0c) and 44 further MachineInfo
// (0x0019c570..0x0019fb04) FUNCs bound in sibling TUs -- joining
// them, or splitting this file into stock moreinfo.cpp /
// machine_info.cpp, needs rebind-plus-move through rebrew
// tooling (destination files moreinfo.cpp/moreInfo.cpp do not
// exist; machine_info.cpp holds only the 26 thin wrappers) and
// writes outside this lane's writable scope, so none executed.
// AUTO_FIX consolidation (this lane, in-file only): file already
// groups each class as a self-contained section (Ui struct +
// class decl + VA-ascending bodies, MoreInfo 0x8cbc4..0x91288 then
// MachineInfo 0x19c4a4..0x19fc54, no interleaving, no -O0 merge);
// the only missing decl parity was the two leading MoreInfo
// helpers (updateEnvButtonText/updateEnvLockButtonText @0x8ca3c/
// 0x8cb00, bound in ff_batch9_final_o2.cpp) plus their Config
// getters -- added declared-only here. Duplicating their bodies/
// anchors here was tried and reverted: rebrew errors "address
// anchor conflicts with the stored source binding
// 'src/firmwareexe/ff_batch9_final_o2.cpp'", so no cross-file
// move is possible without a toml rebind (outside scope).
// 101 RELOC verified after the decl-only change.
// LIBRARY audit 2026-12-14 (rebrew 6.154.0, --dry-run only --apply
// writes rebrew-functions.toml, outside this lane): self
// match-lib at the recorded flags (-O2 -std=gnu++11
// -ffunction-sections + staged Qt 4.8.6 -I, see orphan cflags
// above) matches 3 RELOC / 468B: _ZN7QStringD1Ev @0x0003ca10
// (already kind=LIBRARY Qt 4.8.6, emitted weak twin -- no new
// row) + the 2 orphans slot_xyTest/slot_zTest (<none> kind, first-
// party FUNCTION candidates, never LIBRARY). At plain -O2 without
// the Qt -I this TU fails to compile (QtCore/QCoreApplication not
// found) and matches 0. The 99 bound FUNCTION rows are untouched:
// no first-party symbol is tagged LIBRARY here and no Qt/std weak
// helper is anchored as FUNCTION.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, this lane,
// --dry-run only, recorded -O2 Qt flags): self match-lib 3 RELOC /
// 468B unchanged (see audit above). Attribution unchanged: 99
// FUNCTION bound, 0 LIBRARY anchored here. Toml binding of the 2
// orphans still needs a toml-writing rebrew lane (out of scope).
// Consolidation re-probed 2026-12-15 (rebrew 6.154.0, --dry-run):
// `source rehome 0x0008f530=src/.../ff_batch11_moreinfo.cpp` still
// reports "no function row at FIRMWAREEXE.0x8f530" (orphans have
// no row to rebind) and `rebrew test` on this TU still verifies
// 101 RELOC -- so the MoreInfo/MachineInfo split into stock
// moreinfo.cpp + machine_info.cpp remains blocked on a
// toml-writing rehome (rebrew-functions.toml out of scope here),
// not on layout or compiler flags (both runs -O2 Qt).

// Stock moreInfo.cpp/machineInfo.cpp each own a file-local ICON_PATH
// (_ZL9ICON_PATH, 4B in .bss sec26; 173 such copies in .symtab, no global
// _Z9ICON_PATH). QString stub is one pointer (4B), so the type/size
// agree -- stock copy initialised from ":/res/icon/" by each TU's
// _GLOBAL__sub_I (QString rep pointer in .bss). Keep this TU's copy
// file-local too, not extern.
static QString ICON_PATH;

enum APIType {
    APIType_0 = 0
};

// firmwareExe .symtab: _ZTI12SerialObject @0x3d820c (12B, .rodata)
// base _ZTI7QObject @0x6a14d8 -- stock SerialObject derives QObject
// (moc_serial_object.cpp SMO superdata agrees). Only method calls
// through SerialObject* occur here, so codegen is unchanged.
class SerialObject : public QObject {
public:
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    void setSaveConfig(bool v);
    // _ZN12SerialObject13apiClientOpenEv @0xb6750 returns int in
    // stock (on_restart_clicked cmp r0,#0/blt after call); mangling
    // is return-type-insensitive, other TUs spell void.
    int apiClientOpen();
    QString getTemperatureStr();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType type = APIType_0, bool a = false, bool b = false);
};

class Config {
public:
    bool getPowerStatus();
    void setPowerStatus(bool status);
    bool getBuzzerStatus();
    void setBuzzerStatus(bool status);
    bool getLcdProtect();
    void setLcdProtect(bool status);
    // updateEnvButtonText @0x0008ca3c / updateEnvLockButtonText
    // @0x0008cb00: getConfigFile()->configFile()->getUpdateTestEnv()
    // / getManualEnvLock() calls (PLT @0xecb68/@0xecb84).
    bool getUpdateTestEnv();
    bool getManualEnvLock();
};

class GetConfigFile {
public:
    // Stock 4B, non-polymorphic (no _ZTI/_ZTV13GetConfigFile):
    // ctor _ZN13GetConfigFileC1Ev @0xf8358 stores Config::getInstance()
    // at [this,#0], configFile() @0xf8374 loads [this,#0]; function-local
    // singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8 (4B .bss).
    // Empty class was 1B; canonical spelling ff_batch8_ui_dialogs.cpp/
    // ff_batch11_mainwindow.cpp. Codegen-neutral here (only the
    // getConfigFile()->configFile() chain is called; m_cfg unaccessed).
    Config *m_cfg; // +0x00
    Config *configFile();
};

GetConfigFile *getConfigFile();

// Canonical header (include/classes/WaitMovieDialog.h): identical
// offsets/types (ui +0x14 UiWaitMovieDialog*, m_movie +0x18 QMovie*,
// m_msg +0x1c QString, field_0x20..0x25 bools, pad_26, sizeof 0x28;
// ctor @0xd2320 evidence in header). Replaces the former local
// duplicate declaration (same spelling ff_batch11_qt_core.cpp);
// only on_Home_clicked new/show/close uses it here.
#include "../../include/classes/WaitMovieDialog.h"

// ============================================================
// MoreInfo section (moreInfo.cpp, VA 0x0008cbc4-0x00091288, -O2 Qt)
// ============================================================
namespace Ui {

// Every slot below is stored by Ui_MoreInfo::setupUi @0x950e8
// (str [this+off] after ctor + setObjectName(off-string)); types
// are the ctor targets (PLT QTabWidget/QGroupBox/QPushButton/
// QToolButton/QLineEdit/QTextEdit/QWidget/QLabel ctors). Handler
// spellings used in this TU are kept where they differ from the
// objectName: h_nozzle_t=0x64 "h_nozzle_value",
// bed_val=0x104 "bed_value", bed_t=0x108 "bed_value_t",
// nozzle_val=0x130 "nozzle_value", nozzle_t=0x134
// "nozzle_value_t", tempLabel=0x140 "temperature",
// xy_val=0x160 "xyValue", z_val=0x180 "zValue",
// filter_val=0x19c "filter_value", pid_val=0x1b4 "pid_value",
// temp_val=0x1c8 "tempValue", shaperTextEdit=0x1e4
// "textEditShaper", xLineEdit=0x1f4 "lineEditX",
// yLineEdit=0x1f8 "lineEditY".
struct MoreInfo {
    QTabWidget *tabWidget;       // 0x00
    QWidget *debug;              // 0x04
    QTextEdit *textEdit;         // 0x08
    QPushButton *restart;        // 0x0c
    QPushButton *M112;           // 0x10
    QPushButton *restart2;       // 0x14
    QPushButton *chamberFan;     // 0x18
    QPushButton *clearScreen;    // 0x1c
    QPushButton *extruderHeaterFan; // 0x20
    QPushButton *saveconfig;     // 0x24
    QPushButton *filter0Fan;     // 0x28
    QPushButton *filter1Fan;     // 0x2c
    QPushButton *filament;       // 0x30
    QPushButton *pcbFan;         // 0x34
    QPushButton *servo;          // 0x38
    QPushButton *pid;            // 0x3c
    QPushButton *switchEnv;      // 0x40
    QPushButton *envLock;        // 0x44
    QPushButton *zOffset;        // 0x48
    QPushButton *setOffset;      // 0x4c
    QPushButton *offset1;        // 0x50
    QPushButton *offset2;        // 0x54
    QPushButton *offset3;        // 0x58
    QGroupBox *box_extruderTest_2; // 0x5c
    QToolButton *h_nozzle_start; // 0x60
    QLineEdit *h_nozzle_t;       // 0x64 "h_nozzle_value"
    QToolButton *h_nozzle_dec_t; // 0x68
    QToolButton *h_nozzle_inc_t; // 0x6c
    QToolButton *h_nozzle_stop;  // 0x70
    QWidget *manual;             // 0x74
    QPushButton *btn0;           // 0x78
    QPushButton *btn1;           // 0x7c
    QPushButton *btn3;           // 0x80
    QPushButton *btn2;           // 0x84
    QPushButton *btn5;           // 0x88
    QPushButton *btn4;           // 0x8c
    QPushButton *btnPoint;       // 0x90
    QPushButton *btn8;           // 0x94
    QPushButton *btn7;           // 0x98
    QPushButton *btn6;           // 0x9c
    QPushButton *btn9;           // 0xa0
    QLineEdit *lineEdit;         // 0xa4 "cmdlineEdit"
    QLabel *cmdLabel;            // 0xa8
    QTextEdit *textEdit2;        // 0xac "textEditManual"
    QPushButton *remove;         // 0xb0
    QPushButton *negative;       // 0xb4
    QPushButton *send;           // 0xb8
    QPushButton *btnSpace;       // 0xbc
    QPushButton *btnE;           // 0xc0
    QPushButton *btnF;           // 0xc4
    QPushButton *btnM;           // 0xc8
    QPushButton *btnG;           // 0xcc
    QPushButton *btnS;           // 0xd0
    QPushButton *btnT;           // 0xd4
    QPushButton *btnY;           // 0xd8
    QPushButton *btnX;           // 0xdc
    QPushButton *btnZ;           // 0xe0
    QWidget *test;               // 0xe4
    QGroupBox *box_platformTest; // 0xe8
    QLabel *bed_tip;             // 0xec
    QToolButton *bed_start;      // 0xf0
    QLabel *bed_count;           // 0xf4
    QToolButton *bed_stop;       // 0xf8
    QToolButton *bed_dec;        // 0xfc
    QToolButton *bed_inc;        // 0x100
    QLineEdit *bed_val;          // 0x104 "bed_value"
    QLineEdit *bed_t;            // 0x108 "bed_value_t"
    QToolButton *bed_dec_t;      // 0x10c
    QToolButton *bed_inc_t;      // 0x110
    QGroupBox *box_extruderTest; // 0x114
    QLabel *nozzle_tip;          // 0x118
    QToolButton *nozzle_start;   // 0x11c
    QLabel *nozzle_count;        // 0x120
    QToolButton *nozzle_stop;    // 0x124
    QToolButton *nozzle_dec;     // 0x128
    QToolButton *nozzle_inc;     // 0x12c
    QLineEdit *nozzle_val;       // 0x130 "nozzle_value"
    QLineEdit *nozzle_t;         // 0x134 "nozzle_value_t"
    QToolButton *nozzle_dec_t;   // 0x138
    QToolButton *nozzle_inc_t;   // 0x13c
    QLabel *tempLabel;           // 0x140 "temperature"
    QGroupBox *box_changeCfg;    // 0x144
    QPushButton *getCfg;         // 0x148
    QPushButton *putCfg;         // 0x14c
    QGroupBox *box_XYTest;       // 0x150
    QPushButton *xyStart;        // 0x154
    QLabel *xyTip;               // 0x158
    QLabel *xyCount;             // 0x15c
    QLineEdit *xy_val;           // 0x160 "xyValue"
    QToolButton *xyDec;          // 0x164
    QToolButton *xyInc;          // 0x168
    QPushButton *xyStop;         // 0x16c
    QGroupBox *box_ZTest;        // 0x170
    QPushButton *zStart;        // 0x174
    QLabel *zTip;                // 0x178
    QLabel *zCount;              // 0x17c
    QLineEdit *z_val;            // 0x180 "zValue"
    QToolButton *zDec;           // 0x184
    QToolButton *zInc;           // 0x188
    QPushButton *zStop;          // 0x18c
    QGroupBox *box_filterFan;    // 0x190
    QPushButton *internelFan;    // 0x194
    QPushButton *external;       // 0x198
    QLineEdit *filter_val;       // 0x19c "filter_value"
    QToolButton *filter_inc;     // 0x1a0
    QToolButton *filter_dec;     // 0x1a4
    QGroupBox *box_PID;          // 0x1a8
    QPushButton *pidStart;       // 0x1ac
    QPushButton *pidSave;        // 0x1b0
    QLineEdit *pid_val;          // 0x1b4 "pid_value"
    QToolButton *pid_inc;        // 0x1b8
    QToolButton *pid_dec;        // 0x1bc
    QGroupBox *tempTest;         // 0x1c0
    QPushButton *tempStart;      // 0x1c4
    QLineEdit *temp_val;         // 0x1c8 "tempValue"
    QToolButton *tempDec;        // 0x1cc
    QToolButton *tempInc;        // 0x1d0
    QPushButton *tempStop;       // 0x1d4
    QToolButton *home;           // 0x1d8
    QWidget *Shaper;             // 0x1dc
    QToolButton *startX;         // 0x1e0
    QTextEdit *shaperTextEdit;   // 0x1e4 "textEditShaper"
    QToolButton *startY;         // 0x1e8
    QToolButton *setX;           // 0x1ec
    QToolButton *setY;           // 0x1f0
    QLineEdit *xLineEdit;        // 0x1f4 "lineEditX"
    QLineEdit *yLineEdit;        // 0x1f8 "lineEditY"
    QToolButton *Home;           // 0x1fc
    QToolButton *startXY;        // 0x200
    QToolButton *close;          // 0x204
};

} // namespace Ui

// Stock base is QDialog: _ZTI8MoreInfo @0x3d727c (12B .rodata) ->
// _ZTI7QDialog @0x6a17f0, _ZTV8MoreInfo @0x3d7288 (264B .rodata; slots
// 0-4 metaObject/qt_metacast/qt_metacall/D1/D0, slot13 QDialog::
// setVisible), staticMetaObject _ZN8MoreInfo16staticMetaObjectE
// @0x3d6218 (16B .rodata: {super _ZN7QDialog16staticMetaObjectE
// @0x6a14c8, stringdata _ZL27qt_meta_stringdata_MoreInfo @0x3d6228
// (2108B), data _ZL21qt_meta_data_MoreInfo @0x3d6a64 (2060B: header
// word4 methodCount=100, word13 signalCount=1; method0 flags 0x05
// signal sig_pidComplete, remaining methods flags 0x08 slots)}),
// qt_metacall PLT ->
// QDialog::qt_metacall.
class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;         // 0x14
    SerialObject *m_serial;   // 0x18
    // Stock singleton _ZN8MoreInfo12instMoreInfoE @0x6a1934 (4B .bss;
    // ff_batch10_ui_core.cpp). Static: layout untouched.
    static MoreInfo *instMoreInfo;
    // +0x1c chamber-fan toggle: on_chamberFan_clicked @0x8e1e9 ldrb
    // [r0,#0x1c] @0x8e1ee, strb 0/1 paired with
    // "SET_FAN_SPEED FAN=chamber_fan SPEED=1" @0x3a517c (on) /
    // "...SPEED=0" @0x3a51a4 (off); ctor strb 1 [r4,#0x1c] @0x92f5c.
    // Sibling name pattern m_pcbFanOn/m_filter0Fan below.
    bool m_chamberFanOn;    // 0x1c
    // Canonical bool block, consolidated across TUs (layouts agree, this
    // TU previously left +0x1d/+0x21/+0x23/+0x24 inside opaque pads):
    //   ff_batch10_ui_core.cpp MoreInfo: m_extruderHeaterFanOff +0x1d,
    //     m_pcbFanOn +0x21 (toggled in on_pcbFan_clicked), m_xyStop +0x23
    //   flashforge_ui.cpp MoreInfo: m_xyStop +0x23 (on_xyStop_clicked),
    //     m_zStop +0x24 (on_zStop_clicked)
    // m_extruderHeaterFanOff is declared-only there (handler declared,
    // not defined in ui_core); kept for layout parity, unused here.
    bool m_extruderHeaterFanOff; // 0x1d
    bool m_testPin;           // 0x1e
    bool m_filter0Fan;        // 0x1f
    bool m_filter1Fan;        // 0x20
    bool m_pcbFanOn;          // 0x21
    // +0x22/+0x25..+0x27: ctor strb 0 [r4,#0x22] @0x92f6a and the
    // +0x1f..+0x24 zero-block @0x92f6e-0x92f78 prove bool-width slots,
    // but no handler in the full MoreInfo VA range 0x8cbc4-0x91288
    // loads/stores them (grep: only [sp,...] hits), so no name is
    // evidenced; keep typed bools/pad at the verified offsets rather
    // than guessing (m_servoAngle int @+0x28 pins the alignment).
    bool m_field22;           // 0x22 (ctor strb 0 @0x92f6a; unnamed)
    bool m_xyStop;            // 0x23
    bool m_zStop;             // 0x24
    uint8_t pad_25[3];        // 0x25..0x27 (tail pad before m_servoAngle)
    int m_servoAngle;         // 0x28 (on_servo_clicked: if >270 set 10; +=10/step)

    static const QMetaObject staticMetaObject;
    // _ZN8MoreInfo25staticMetaObjectExtraDataE @0x003d7390, 8B OBJECT
    // GLOBAL HIDDEN .rodata sec15 = {0, qt_static_metacall @0x0026821d}
    // (Qt4 moc extra-data block, SMO word3; real Qt 4.8.6
    // QMetaObjectExtraData type as in MoreInfo.h). Decl-only here.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void sig_pidComplete(); // Qt signal, local index 0 (qt_meta_data_MoreInfo 0x3d6a64: 100 methods, 1 signal)

    // Leading symtab neighbours of slot_temp (same moreInfo.cpp TU,
    // VA 0x0008ca3c/0x0008cb00 immediately before 0x0008cbc4); bodies
    // file=-bound in ff_batch9_final_o2.cpp, declared-only here.
    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void slot_temp();
    void slot_checkBedTemperature();
    void slot_checkNozzleTemperature();
    void on_restart_clicked();
    void slot_xyTest();
    void slot_zTest();

    void on_btn0_clicked();
    void on_btn1_clicked();
    void on_btn2_clicked();
    void on_btn3_clicked();
    void on_btn4_clicked();
    void on_btn5_clicked();
    void on_btn6_clicked();
    void on_btn7_clicked();
    void on_btn8_clicked();
    void on_btn9_clicked();
    void on_btnPoint_clicked();
    void on_negative_clicked();
    void on_btnG_clicked();
    void on_btnM_clicked();
    void on_btnE_clicked();
    void on_btnF_clicked();
    void on_btnS_clicked();
    void on_btnT_clicked();
    void on_btnX_clicked();
    void on_btnY_clicked();
    void on_btnZ_clicked();
    void on_btnSpace_clicked();
    void on_remove_clicked();
    void on_send_clicked();
    void on_M112_clicked();
    void on_restart2_clicked();
    void on_chamberFan_clicked();
    // Declared-only parity (same moreInfo.cpp TU, -O2; bodies
    // file=-bound in sibling TUs, VA-ordered below at their stock
    // neighbours -- no anchors/bodies moved here without a toml
    // rehome): on_clearScreen_clicked @0x0008e3b4 (ff_batch7_ui.cpp,
    // 8B thunk between on_chamberFan_clicked and
    // on_extruderHeaterFan_clicked).
    void on_clearScreen_clicked();
    void on_extruderHeaterFan_clicked();
    void on_testPin_clicked();

    void on_bed_inc_t_clicked();
    void on_bed_dec_t_clicked();
    void on_bed_inc_clicked();
    void on_bed_dec_clicked();
    void on_bed_start_clicked();
    // on_bed_stop_clicked @0x0008ea28 (2B, flashforge_ui.cpp) sits
    // between on_bed_start_clicked and on_nozzle_inc_t_clicked.
    void on_bed_stop_clicked();
    void on_nozzle_inc_t_clicked();
    void on_nozzle_dec_t_clicked();
    void on_nozzle_inc_clicked();
    void on_nozzle_dec_clicked();
    void on_nozzle_start_clicked();
    // on_nozzle_stop_clicked @0x0008edb0 (2B, flashforge_ui.cpp)
    // precedes on_getCfg_clicked @0x0008edb4 (ff_batch10_ui_core.cpp).
    void on_nozzle_stop_clicked();
    void on_getCfg_clicked();
    void on_putCfg_clicked();
    void on_xyInc_clicked();
    void on_xyDec_clicked();
    // on_xyStart_clicked @0x0008f258 (ff_batch10_ui_core.cpp) sits
    // between on_xyDec_clicked and on_xyStop_clicked/slot_xyTest.
    void on_xyStart_clicked();
    void on_xyStop_clicked();
    void on_zInc_clicked();
    void on_zDec_clicked();
    void on_zStart_clicked();
    void on_zStop_clicked();
    void on_setX_clicked();
    void on_setY_clicked();
    void on_startX_clicked();
    void on_startY_clicked();
    void showInputShaperInfo(QString info);
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void on_Home_clicked();
    void on_close_clicked();
    void on_saveconfig_clicked();
    void on_servo_clicked();
    void on_internelFan_clicked();
    void on_external_clicked();
    void on_filter0Fan_clicked();
    void on_filter1Fan_clicked();
    void on_home_clicked();
    void on_startXY_clicked();
    void on_filament_clicked();
    void on_pcbFan_clicked();
    void on_filter_inc_clicked();
    void on_filter_dec_clicked();
    void on_pid_clicked();
    void on_pid_inc_clicked();
    void on_pid_dec_clicked();
    void on_pidStart_clicked();
    void pthreadDoPidCalibrate();
    void slot_pidComplete();
    void on_pidSave_clicked();
    void doPidStart();
    void on_zOffset_clicked(); // @0x000930e8 (660B, MoreInfo.h; declared-only, no body in-tree)
    void on_setOffset_clicked();
    void on_offset1_clicked();
    void on_offset2_clicked();
    void on_offset3_clicked();
    void on_h_nozzle_inc_t_clicked();
    void on_h_nozzle_dec_t_clicked();
    void on_h_nozzle_start_clicked();
    void on_h_nozzle_stop_clicked();
    void on_tempInc_clicked();
    void on_tempDec_clicked();
    void on_tempStart_clicked();
    void on_tempStop_clicked();
    // Tail (stock VA order 0x0009135c..0x00091bdc, no bodies in-tree
    // yet -- declared-only here for decl parity with MoreInfo.h;
    // bodies belong to the first-party decomp lane, never anchored
    // here without toml SIZE rows): on_switchEnv_clicked,
    // on_envLock_clicked, slot_checkBedTemperature (already
    // declared above for the QTimer::singleShot SLOT() uses).
    void on_switchEnv_clicked();
    void on_envLock_clicked();
};
// Size pins (alloc 44B @0x19edac site; m_servoAngle tail @+0x28);
// emit no code.
typedef char MoreInfo_size_must_be_0x2c[sizeof(MoreInfo) == 0x2c ? 1 : -1];
typedef char MoreInfo_m_servoAngle_must_be_0x28[(offsetof(MoreInfo, m_servoAngle) == 0x28) ? 1 : -1];
// Stock _ZN8MoreInfo12instMoreInfoE @0x6a1934, 4B OBJECT GLOBAL sec26
// (.bss): zero-init singleton pointer. Sole definition (declared-only
// in ff_batch7_extra/ff_batch10_ui_core; cf. instHome in ff_batch9_moc17).
MoreInfo *MoreInfo::instMoreInfo;


// --- MoreInfo (moreinfo.cpp, VA 0x0008cbc4-0x00091288) ---
// MachineInfo implementations follow after all MoreInfo implementations.

// ADDRESS: FIRMWAREEXE 0x0008cbc4
// SYMBOL: _ZN8MoreInfo9slot_tempEv
void MoreInfo::slot_temp()
{
    ui->textEdit->append(m_serial->getTemperatureStr().trimmed());
    ui->tempLabel->setText(m_serial->getTemperatureStr().trimmed());
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
}

// ADDRESS: FIRMWAREEXE 0x0008ce1c
// SYMBOL: _ZN8MoreInfo15on_btn0_clickedEv
void MoreInfo::on_btn0_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "0");
}

// ADDRESS: FIRMWAREEXE 0x0008cedc
// SYMBOL: _ZN8MoreInfo15on_btn1_clickedEv
void MoreInfo::on_btn1_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "1");
}

// ADDRESS: FIRMWAREEXE 0x0008cf9c
// SYMBOL: _ZN8MoreInfo15on_btn2_clickedEv
void MoreInfo::on_btn2_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "2");
}

// ADDRESS: FIRMWAREEXE 0x0008d05c
// SYMBOL: _ZN8MoreInfo15on_btn3_clickedEv
void MoreInfo::on_btn3_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "3");
}

// ADDRESS: FIRMWAREEXE 0x0008d11c
// SYMBOL: _ZN8MoreInfo15on_btn4_clickedEv
void MoreInfo::on_btn4_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "4");
}

// ADDRESS: FIRMWAREEXE 0x0008d1dc
// SYMBOL: _ZN8MoreInfo15on_btn5_clickedEv
void MoreInfo::on_btn5_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "5");
}

// ADDRESS: FIRMWAREEXE 0x0008d29c
// SYMBOL: _ZN8MoreInfo15on_btn6_clickedEv
void MoreInfo::on_btn6_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "6");
}

// ADDRESS: FIRMWAREEXE 0x0008d35c
// SYMBOL: _ZN8MoreInfo15on_btn7_clickedEv
void MoreInfo::on_btn7_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "7");
}

// ADDRESS: FIRMWAREEXE 0x0008d41c
// SYMBOL: _ZN8MoreInfo15on_btn8_clickedEv
void MoreInfo::on_btn8_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "8");
}

// ADDRESS: FIRMWAREEXE 0x0008d4dc
// SYMBOL: _ZN8MoreInfo15on_btn9_clickedEv
void MoreInfo::on_btn9_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "9");
}

// ADDRESS: FIRMWAREEXE 0x0008d59c
// SYMBOL: _ZN8MoreInfo19on_btnPoint_clickedEv
void MoreInfo::on_btnPoint_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + ".");
}

// ADDRESS: FIRMWAREEXE 0x0008d65c
// SYMBOL: _ZN8MoreInfo19on_negative_clickedEv
void MoreInfo::on_negative_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "-");
}

// ADDRESS: FIRMWAREEXE 0x0008d71c
// SYMBOL: _ZN8MoreInfo15on_btnG_clickedEv
void MoreInfo::on_btnG_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "G");
}

// ADDRESS: FIRMWAREEXE 0x0008d7dc
// SYMBOL: _ZN8MoreInfo15on_btnM_clickedEv
void MoreInfo::on_btnM_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "M");
}

// ADDRESS: FIRMWAREEXE 0x0008d89c
// SYMBOL: _ZN8MoreInfo15on_btnE_clickedEv
void MoreInfo::on_btnE_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "E");
}

// ADDRESS: FIRMWAREEXE 0x0008d95c
// SYMBOL: _ZN8MoreInfo15on_btnF_clickedEv
void MoreInfo::on_btnF_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "F");
}

// ADDRESS: FIRMWAREEXE 0x0008da1c
// SYMBOL: _ZN8MoreInfo15on_btnS_clickedEv
void MoreInfo::on_btnS_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "S");
}

// ADDRESS: FIRMWAREEXE 0x0008dadc
// SYMBOL: _ZN8MoreInfo15on_btnT_clickedEv
void MoreInfo::on_btnT_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "T");
}

// ADDRESS: FIRMWAREEXE 0x0008db9c
// SYMBOL: _ZN8MoreInfo15on_btnX_clickedEv
void MoreInfo::on_btnX_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "X");
}

// ADDRESS: FIRMWAREEXE 0x0008dc5c
// SYMBOL: _ZN8MoreInfo15on_btnY_clickedEv
void MoreInfo::on_btnY_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "Y");
}

// ADDRESS: FIRMWAREEXE 0x0008dd1c
// SYMBOL: _ZN8MoreInfo15on_btnZ_clickedEv
void MoreInfo::on_btnZ_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + "Z");
}

// ADDRESS: FIRMWAREEXE 0x0008dddc
// SYMBOL: _ZN8MoreInfo19on_btnSpace_clickedEv
void MoreInfo::on_btnSpace_clicked()
{
    ui->lineEdit->setText(ui->lineEdit->text() + " ");
}

// ADDRESS: FIRMWAREEXE 0x0008de9c
// SYMBOL: _ZN8MoreInfo17on_remove_clickedEv
void MoreInfo::on_remove_clicked()
{
    QString str = ui->lineEdit->text();
    str = str.left(str.length() - 1);
    ui->lineEdit->setText(str);
}

// ADDRESS: FIRMWAREEXE 0x0008e00c
// SYMBOL: _ZN8MoreInfo15on_M112_clickedEv
void MoreInfo::on_M112_clicked()
{
    QString str = m_serial->sendGcodeCmd("M112", true, APIType_0, false, false);
    ui->textEdit2->append("M112 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x0008e5ac
// SYMBOL: _ZN8MoreInfo18on_testPin_clickedEv
void MoreInfo::on_testPin_clicked()
{
    if (m_testPin) {
        m_testPin = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=1", true, APIType_0, false, false);
    } else {
        m_testPin = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=0", true, APIType_0, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x0008e6a4
// SYMBOL: _ZN8MoreInfo20on_bed_inc_t_clickedEv
void MoreInfo::on_bed_inc_t_clicked()
{
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e76c
// SYMBOL: _ZN8MoreInfo20on_bed_dec_t_clickedEv
void MoreInfo::on_bed_dec_t_clicked()
{
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e834
// SYMBOL: _ZN8MoreInfo18on_bed_inc_clickedEv
void MoreInfo::on_bed_inc_clicked()
{
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e8fc
// SYMBOL: _ZN8MoreInfo18on_bed_dec_clickedEv
void MoreInfo::on_bed_dec_clicked()
{
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008e9c4
// SYMBOL: _ZN8MoreInfo20on_bed_start_clickedEv
void MoreInfo::on_bed_start_clicked()
{
    m_serial->setPlatformHeat(ui->bed_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// ADDRESS: FIRMWAREEXE 0x0008ea2c
// SYMBOL: _ZN8MoreInfo23on_nozzle_inc_t_clickedEv
void MoreInfo::on_nozzle_inc_t_clicked()
{
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008eaf4
// SYMBOL: _ZN8MoreInfo23on_nozzle_dec_t_clickedEv
void MoreInfo::on_nozzle_dec_t_clicked()
{
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ebbc
// SYMBOL: _ZN8MoreInfo21on_nozzle_inc_clickedEv
void MoreInfo::on_nozzle_inc_clicked()
{
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val + 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ec84
// SYMBOL: _ZN8MoreInfo21on_nozzle_dec_clickedEv
void MoreInfo::on_nozzle_dec_clicked()
{
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val - 1));
}

// ADDRESS: FIRMWAREEXE 0x0008ed4c
// SYMBOL: _ZN8MoreInfo23on_nozzle_start_clickedEv
void MoreInfo::on_nozzle_start_clicked()
{
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// ADDRESS: FIRMWAREEXE 0x0008f0c8
// SYMBOL: _ZN8MoreInfo16on_xyInc_clickedEv
void MoreInfo::on_xyInc_clicked()
{
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val + 100));
}

// ADDRESS: FIRMWAREEXE 0x0008f190
// SYMBOL: _ZN8MoreInfo16on_xyDec_clickedEv
void MoreInfo::on_xyDec_clicked()
{
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val - 100));
}

// ADDRESS: FIRMWAREEXE 0x0008f530
// SYMBOL: _ZN8MoreInfo11slot_xyTestEv
void MoreInfo::slot_xyTest()
{
    if (m_xyStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->xyCount->text().toInt();
    ui->xyCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_xyStart_clicked()");
    update();
}

// ADDRESS: FIRMWAREEXE 0x0008f608
// SYMBOL: _ZN8MoreInfo15on_zInc_clickedEv
void MoreInfo::on_zInc_clicked()
{
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val + 50));
}

// ADDRESS: FIRMWAREEXE 0x0008f6d0
// SYMBOL: _ZN8MoreInfo15on_zDec_clickedEv
void MoreInfo::on_zDec_clicked()
{
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val - 50));
}

// ADDRESS: FIRMWAREEXE 0x0008f878
// SYMBOL: _ZN8MoreInfo10slot_zTestEv
void MoreInfo::slot_zTest()
{
    if (m_zStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->zCount->text().toInt();
    ui->zCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_zStart_clicked()");
    update();
}

// ADDRESS: FIRMWAREEXE 0x0008f950
// SYMBOL: _ZN8MoreInfo15on_setX_clickedEv
void MoreInfo::on_setX_clicked()
{
    QString cmd = "SET_INPUT_SHAPER " + ui->xLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}

// ADDRESS: FIRMWAREEXE 0x0008fa48
// SYMBOL: _ZN8MoreInfo15on_setY_clickedEv
void MoreInfo::on_setY_clicked()
{
    QString cmd = "SET_INPUT_SHAPER " + ui->yLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}

// ADDRESS: FIRMWAREEXE 0x0008fb40
// SYMBOL: _ZN8MoreInfo18doShaperCalibrateXEv
void MoreInfo::doShaperCalibrateX()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=X", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0008fbc0
// SYMBOL: _ZN8MoreInfo18doShaperCalibrateYEv
void MoreInfo::doShaperCalibrateY()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=Y", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0008fc40
// SYMBOL: _ZN8MoreInfo15on_Home_clickedEv
void MoreInfo::on_Home_clicked()
{
    WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Homing, please wait."));
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    m_serial->sendGcodeCmd("G28", true, APIType_0, false, false);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0008feac
// SYMBOL: _ZN8MoreInfo21on_filter0Fan_clickedEv
void MoreInfo::on_filter0Fan_clicked()
{
    if (m_filter0Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter0Fan = !m_filter0Fan;
}

// ADDRESS: FIRMWAREEXE 0x0008ffa0
// SYMBOL: _ZN8MoreInfo21on_filter1Fan_clickedEv
void MoreInfo::on_filter1Fan_clicked()
{
    if (m_filter1Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter1Fan = !m_filter1Fan;
}

// ADDRESS: FIRMWAREEXE 0x000900a8
// SYMBOL: _ZN8MoreInfo18on_startXY_clickedEv
void MoreInfo::on_startXY_clicked()
{
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE", true, APIType_0, false, true);
}

// ADDRESS: FIRMWAREEXE 0x0009011c
// SYMBOL: _ZN8MoreInfo19on_filament_clickedEv
void MoreInfo::on_filament_clicked()
{
    QString str = m_serial->sendGcodeCmd("QUERY_FILAMENT_SENSOR SENSOR=e0_sensor", true, APIType_0, false, false);
    ui->textEdit->append("eSensor ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x000903fc
// SYMBOL: _ZN8MoreInfo21on_filter_inc_clickedEv
void MoreInfo::on_filter_inc_clicked()
{
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val + 10));
}

// ADDRESS: FIRMWAREEXE 0x000904c4
// SYMBOL: _ZN8MoreInfo21on_filter_dec_clickedEv
void MoreInfo::on_filter_dec_clicked()
{
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val - 10));
}

// ADDRESS: FIRMWAREEXE 0x0009079c
// SYMBOL: _ZN8MoreInfo14on_pid_clickedEv
void MoreInfo::on_pid_clicked()
{
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090868
// SYMBOL: _ZN8MoreInfo18on_pid_inc_clickedEv
void MoreInfo::on_pid_inc_clicked()
{
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00090930
// SYMBOL: _ZN8MoreInfo18on_pid_dec_clickedEv
void MoreInfo::on_pid_dec_clicked()
{
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val - 5));
}

// ADDRESS: FIRMWAREEXE 0x00090a20
// SYMBOL: _ZN8MoreInfo21pthreadDoPidCalibrateEv
void MoreInfo::pthreadDoPidCalibrate()
{
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
    sig_pidComplete();
}

// ADDRESS: FIRMWAREEXE 0x00090bd0
// SYMBOL: _ZN8MoreInfo20on_setOffset_clickedEv
void MoreInfo::on_setOffset_clicked()
{
    QString str = m_serial->sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, APIType_0, false, false);
    ui->textEdit->append("Z_OFFSET_APPLY_PROBE ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090c9c
// SYMBOL: _ZN8MoreInfo18on_offset1_clickedEv
void MoreInfo::on_offset1_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=1.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=1.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090d68
// SYMBOL: _ZN8MoreInfo18on_offset2_clickedEv
void MoreInfo::on_offset2_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=2.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=2.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090e34
// SYMBOL: _ZN8MoreInfo18on_offset3_clickedEv
void MoreInfo::on_offset3_clicked()
{
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=3.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=3.0 ->" + str);
}

// ADDRESS: FIRMWAREEXE 0x00090f00
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_inc_t_clickedEv
void MoreInfo::on_h_nozzle_inc_t_clicked()
{
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00090fc4
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_dec_t_clickedEv
void MoreInfo::on_h_nozzle_dec_t_clicked()
{
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val - 5));
}

// ADDRESS: FIRMWAREEXE 0x00091088
// SYMBOL: _ZN8MoreInfo25on_h_nozzle_start_clickedEv
void MoreInfo::on_h_nozzle_start_clicked()
{
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
}

// ADDRESS: FIRMWAREEXE 0x00091144
// SYMBOL: _ZN8MoreInfo24on_h_nozzle_stop_clickedEv
void MoreInfo::on_h_nozzle_stop_clicked()
{
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(0);
}

// ADDRESS: FIRMWAREEXE 0x000911c0
// SYMBOL: _ZN8MoreInfo18on_tempInc_clickedEv
void MoreInfo::on_tempInc_clicked()
{
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val + 5));
}

// ADDRESS: FIRMWAREEXE 0x00091288
// SYMBOL: _ZN8MoreInfo18on_tempDec_clickedEv
void MoreInfo::on_tempDec_clicked()
{
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val - 5));
}

// ============================================================
// MachineInfo section (machineInfo.cpp, VA 0x0019c4a4-0x0019fc54, -O2 Qt)
// ============================================================
namespace Ui {
// Ui_MachineInfo::setupUi @0x1a2f70 stores every widget below at
// this+offset in declaration order (setObjectName string evidences
// the name); retranslateUi @0x1a2778 loads the btn* slots. The
// previous frame1..4/pad spellings hid the +0x00..+0xa8 widgets
// that initWidget/setupUi touch; offsets are unchanged, only the
// pad members become the evidenced widget pointers. Types:
// *Widget/page* slots are QWidget* (setupUi constructs QWidget
// there), btn* and back are QPushButton*, left/right/pageBtn are
// QToolButton* (setupUi constructs QToolButton, stylesheet
// "QToolButton{..."), title_2 is QLabel*. on_left/on_right_clicked
// call QAbstractButton::setText "1/2"/"2/2" on ui+0xb4 (pageBtn; asm
// ldr ui,[this+0x14]; ldr [ui+0xb4]). btnSaletIcon keeps the
// stock setObjectName spelling (typo in the .ui file).
struct MachineInfo {
    QWidget *widgetTwo;              // 0x00 "widgetTwo"
    QWidget *frame2;                 // 0x04 "page2"
    QWidget *soundWidget;            // 0x08
    QPushButton *btnSound;           // 0x0c
    QPushButton *btnSoundSwitch;     // 0x10
    QWidget *filamentWidget;         // 0x14
    QPushButton *btnFilament;        // 0x18
    QPushButton *btnFilamentSwitch;  // 0x1c
    QWidget *powerWidget;            // 0x20
    QPushButton *btnPower;           // 0x24
    QPushButton *btnPowerSwitch;     // 0x28
    QWidget *languageWidget;         // 0x2c
    QPushButton *btnLanguage;        // 0x30
    QPushButton *btnLanguageIcon;    // 0x34
    QPushButton *btnLanguage2;       // 0x38
    QWidget *lcdWidget;              // 0x3c
    QPushButton *btnLcd;             // 0x40
    QPushButton *btnLcdSwitch;       // 0x44
    QWidget *AdmResetWidget;         // 0x48
    QPushButton *btnAdmReset;        // 0x4c
    QPushButton *btnAdmResetIcon;    // 0x50
    QWidget *frame1;                 // 0x54 "page1"
    QWidget *nameWidget;             // 0x58
    QPushButton *btnName;            // 0x5c
    QPushButton *btnNameIcon;        // 0x60
    QPushButton *btnName2;           // 0x64
    QWidget *updateWidget;           // 0x68
    QPushButton *btnUpdate;          // 0x6c
    QPushButton *btnUpdateIcon;      // 0x70
    QPushButton *btnUpdate2;         // 0x74
    QWidget *accountWidget;          // 0x78
    QPushButton *btnAccount;         // 0x7c
    QPushButton *btnAccountIcon;     // 0x80
    QWidget *localWidget;            // 0x84
    QPushButton *btnLocal;           // 0x88
    QPushButton *btnLocalIcon;       // 0x8c
    QPushButton *btnLocal2;          // 0x90
    QWidget *extruderTypeWidget;     // 0x94
    QPushButton *btnExtruderType;    // 0x98
    QPushButton *btnExtruderTypeIcon; // 0x9c
    QPushButton *btnExtruderType2;   // 0xa0
    QPushButton *back;               // 0xa4
    QLabel *title_2;                 // 0xa8
    QToolButton *left;               // 0xac
    QToolButton *right;              // 0xb0
    QToolButton *pageBtn;            // 0xb4
    QWidget *frame3;                 // 0xb8 "page3"
    QWidget *resetWidget;            // 0xbc
    QPushButton *btnReset;           // 0xc0
    QPushButton *btnResetIcon;       // 0xc4
    QWidget *saletWidget;            // 0xc8
    QPushButton *btnSale;            // 0xcc
    QPushButton *btnSaletIcon;       // 0xd0 (stock spelling)
    QWidget *maintainWidget;         // 0xd4
    QPushButton *btnMaintain;        // 0xd8
    QPushButton *btnMaintainIcon;    // 0xdc
    QWidget *licenseWidget;          // 0xe0
    QPushButton *btnLicense;         // 0xe4
    QPushButton *btnLicenseIcon;     // 0xe8
    QWidget *logWidget;              // 0xec
    QPushButton *btnLogs;            // 0xf0
    QPushButton *btnLogsIcon;        // 0xf4
    QWidget *frame4;                 // 0xf8 "page4"
    QWidget *weightWidget;           // 0xfc
    QPushButton *btnWeight;          // 0x100
    QPushButton *btnWeightIcon;      // 0x104
    // setupUi @0x1a2f70 (verified 2026-12-14): str [r4,#264] @0x1a5072
    // stores the QWidget ctor result (parent [r4,#248]=frame4) and
    // setObjectName("uploadWidget" @0x3bdb38) @0x1a5088 -> +0x108 is
    // uploadWidget. str [r4,#268] @0x1a50e4 stores the QPushButton
    // ctor (parent [r4,#264]) + setObjectName("btnUpload" @0x3bdb48)
    // @0x1a50fa -> +0x10c is btnUpload; btnUploadIcon @+0x110
    // (str #272 @0x1a5158, name @0x3bdb54). Handlers
    // on_btnUpload_pressed/released @0x19c930/0x19c9c4 load
    // [ui+0x108] @0x19c946/0x19c9da for the pressed/released
    // QPushButton stylesheet and [ui+0x110] for btnUploadIcon, i.e.
    // the stock handler applies its stylesheet to the uploadWidget
    // slot (a QWidget* in setupUi) -- offsets/types as compiled
    // here must keep +0x108 as the handler target to stay RELOC.
    // Spell +0x108 QWidget* (stock setupUi type); handlers below
    // call setStyleSheet on it (identical PLT target as via
    // QPushButton*, verified by direct Linaro compile diff).
    // ff_batch10_ui_core.cpp spells +0x10c btnUploadLogs from
    // doTranslationLabel's setText("Upload logs") there; that slot
    // is stock btnUpload here (setObjectName evidence above wins
    // for this TU; doTranslationLabel lives in that sibling TU).
    QWidget *uploadWidget;           // 0x108 "uploadWidget" (handler target, below)
    QPushButton *btnUpload;          // 0x10c "btnUpload" (no handler load here)
    QPushButton *btnUploadIcon;      // 0x110
};
} // namespace Ui

// Canonical header (include/classes/MachineInfo.h): QDialog base,
// signals/slots, ui/m_serial/m_backTimer at +0x14/+0x18/+0x1c,
// sizeof 0x20 (alloc movs #32 @0x58998). Replaces the former local
// duplicate class declaration; Ui::MachineInfo struct above stays
// local (header only forward-declares Ui::MachineInfo) and bodies
// below keep their VA-ascending order.
#include "../../include/classes/MachineInfo.h"
// Stock _ZN11MachineInfo15instMachineInfoE @0x6a22ac + translator
// _ZN11MachineInfo10translatorE @0x6a229c, 4B OBJECT GLOBAL sec26
// (.bss): zero-init singleton pointers. Sole definitions
// (declared-only in machine_info.cpp/ff_batch10_ui_core/ff_batch11_mainwindow).
MachineInfo *MachineInfo::instMachineInfo;
QTranslator *MachineInfo::translator;

// ============================================================
// MachineInfo implementations (machineInfo.cpp, VA 0x0019c4a4-0x0019fc54)
// Ui::MachineInfo + class MachineInfo declared immediately
// above their bodies (self-contained section, VA-ascending).
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0019c4a4
// SYMBOL: _ZN11MachineInfo20on_btnUpdate_pressedEv
void MachineInfo::on_btnUpdate_pressed()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c574
// SYMBOL: _ZN11MachineInfo21on_btnUpdate_releasedEv
void MachineInfo::on_btnUpdate_released()
{
    ui->btnUpdate->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdate2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUpdateIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c808
// SYMBOL: _ZN11MachineInfo18on_btnLogs_pressedEv
void MachineInfo::on_btnLogs_pressed()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c89c
// SYMBOL: _ZN11MachineInfo19on_btnLogs_releasedEv
void MachineInfo::on_btnLogs_released()
{
    ui->btnLogs->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLogsIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c930
// SYMBOL: _ZN11MachineInfo20on_btnUpload_pressedEv
void MachineInfo::on_btnUpload_pressed()
{
    ui->uploadWidget->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019c9c4
// SYMBOL: _ZN11MachineInfo21on_btnUpload_releasedEv
void MachineInfo::on_btnUpload_released()
{
    ui->uploadWidget->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnUploadIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d020
// SYMBOL: _ZN11MachineInfo18on_btnName_pressedEv
void MachineInfo::on_btnName_pressed()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d0ec
// SYMBOL: _ZN11MachineInfo19on_btnName_releasedEv
void MachineInfo::on_btnName_released()
{
    ui->btnName->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnName2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnNameIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d394
// SYMBOL: _ZN11MachineInfo21on_btnLicense_pressedEv
void MachineInfo::on_btnLicense_pressed()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d428
// SYMBOL: _ZN11MachineInfo22on_btnLicense_releasedEv
void MachineInfo::on_btnLicense_released()
{
    ui->btnLicense->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLicenseIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d4bc
// SYMBOL: _ZN11MachineInfo22on_btnLanguage_pressedEv
void MachineInfo::on_btnLanguage_pressed()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d58c
// SYMBOL: _ZN11MachineInfo23on_btnLanguage_releasedEv
void MachineInfo::on_btnLanguage_released()
{
    ui->btnLanguage->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguage2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLanguageIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d6bc
// SYMBOL: _ZN11MachineInfo20on_btnWeight_pressedEv
void MachineInfo::on_btnWeight_pressed()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d750
// SYMBOL: _ZN11MachineInfo21on_btnWeight_releasedEv
void MachineInfo::on_btnWeight_released()
{
    ui->btnWeight->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnWeightIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d944
// SYMBOL: _ZN11MachineInfo22on_btnAdmReset_pressedEv
void MachineInfo::on_btnAdmReset_pressed()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019d9d4
// SYMBOL: _ZN11MachineInfo23on_btnAdmReset_releasedEv
void MachineInfo::on_btnAdmReset_released()
{
    ui->btnAdmReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAdmResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019da64
// SYMBOL: _ZN11MachineInfo19on_btnReset_pressedEv
void MachineInfo::on_btnReset_pressed()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019daf8
// SYMBOL: _ZN11MachineInfo20on_btnReset_releasedEv
void MachineInfo::on_btnReset_released()
{
    ui->btnReset->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnResetIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019ea64
// SYMBOL: _ZN11MachineInfo14updatePowerOffEv
void MachineInfo::updatePowerOff()
{
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x0019ebd4
// SYMBOL: _ZN11MachineInfo19on_btnPower_clickedEv
void MachineInfo::on_btnPower_clicked()
{
    if (getConfigFile()->configFile()->getPowerStatus()) {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setPowerStatus(false);
    } else {
        ui->btnPowerSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setPowerStatus(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019eecc
// SYMBOL: _ZN11MachineInfo18on_btnSale_pressedEv
void MachineInfo::on_btnSale_pressed()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnSaletIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019ef60
// SYMBOL: _ZN11MachineInfo19on_btnSale_releasedEv
void MachineInfo::on_btnSale_released()
{
    ui->btnSale->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnSaletIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f02c
// SYMBOL: _ZN11MachineInfo22on_btnMaintain_pressedEv
void MachineInfo::on_btnMaintain_pressed()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f0c0
// SYMBOL: _ZN11MachineInfo23on_btnMaintain_releasedEv
void MachineInfo::on_btnMaintain_released()
{
    ui->btnMaintain->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnMaintainIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f154
// SYMBOL: _ZN11MachineInfo19on_btnSound_clickedEv
void MachineInfo::on_btnSound_clicked()
{
    if (getConfigFile()->configFile()->getBuzzerStatus()) {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setBuzzerStatus(false);
    } else {
        ui->btnSoundSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setBuzzerStatus(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019f2e0
// SYMBOL: _ZN11MachineInfo15on_left_clickedEv
void MachineInfo::on_left_clicked()
{
    ui->left->setEnabled(false);
    ui->pageBtn->setText("1/2");
    ui->right->setEnabled(true);
    ui->frame1->move(20, 65);
    ui->frame2->move(370, 65);
    ui->frame3->move(20, 65);
    ui->frame4->move(370, 65);
    ui->frame1->show();
    ui->frame2->show();
    ui->frame3->hide();
    ui->frame4->hide();
}

// ADDRESS: FIRMWAREEXE 0x0019f3d0
// SYMBOL: _ZN11MachineInfo16on_right_clickedEv
void MachineInfo::on_right_clicked()
{
    ui->left->setEnabled(true);
    ui->pageBtn->setText("2/2");
    ui->right->setEnabled(false);
    ui->frame1->move(20, 65);
    ui->frame2->move(370, 65);
    ui->frame3->move(20, 65);
    ui->frame4->move(370, 65);
    ui->frame1->hide();
    ui->frame2->hide();
    ui->frame3->show();
    ui->frame4->show();
}

// ADDRESS: FIRMWAREEXE 0x0019f500
// SYMBOL: _ZN11MachineInfo21on_btnAccount_pressedEv
void MachineInfo::on_btnAccount_pressed()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f590
// SYMBOL: _ZN11MachineInfo22on_btnAccount_releasedEv
void MachineInfo::on_btnAccount_released()
{
    ui->btnAccount->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnAccountIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f620
// SYMBOL: _ZN11MachineInfo19on_btnLocal_pressedEv
void MachineInfo::on_btnLocal_pressed()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f6f0
// SYMBOL: _ZN11MachineInfo20on_btnLocal_releasedEv
void MachineInfo::on_btnLocal_released()
{
    ui->btnLocal->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocal2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnLocalIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019f964
// SYMBOL: _ZN11MachineInfo26on_btnExtruderType_pressedEv
void MachineInfo::on_btnExtruderType_pressed()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;;;border:none;background-color:#454545;border-radius:5px;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more_c.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019fa34
// SYMBOL: _ZN11MachineInfo27on_btnExtruderType_releasedEv
void MachineInfo::on_btnExtruderType_released()
{
    ui->btnExtruderType->setStyleSheet("QPushButton{text-align:left;font:18px;color:#FFFFFF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderType2->setStyleSheet("QPushButton{text-align:right;font:18px;color:#8EA2AF;border:none;border-radius:5px;background-color:#3E3E3E;}QPushButton:focus{outline:none;}");
    ui->btnExtruderTypeIcon->setStyleSheet("border:0px;background-image: url(:/res/icon/info/more.png);");
}

// ADDRESS: FIRMWAREEXE 0x0019fc54
// SYMBOL: _ZN11MachineInfo17on_btnLcd_clickedEv
void MachineInfo::on_btnLcd_clicked()
{
    if (getConfigFile()->configFile()->getLcdProtect()) {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setLcdProtect(false);
    } else {
        ui->btnLcdSwitch->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setLcdProtect(true);
    }
}

