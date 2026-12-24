// Whole-TU recombination of moreInfo.cpp (0x0008ca3c..0x000930e8).
// Already-matched methods are included as CONTEXT-ONLY (no ADDRESS:/UNPROMOTED: tags).
// Target unmatched functions (7):
//   0x00091978 (612B) MoreInfo::slot_checkBedTemperature()
//   0x00091bdc (608B) MoreInfo::slot_checkNozzleTemperature()
//   0x00092554 (748B) MoreInfo::doPidStart()
//   0x00092840 (760B) MoreInfo::on_startX_clicked()
//   0x00092b38 (760B) MoreInfo::on_startY_clicked()
//   0x00092e30 (696B) MoreInfo::MoreInfo(QWidget*)
//   0x000930e8 (660B) MoreInfo::on_zOffset_clicked()

#include <iostream>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QLabel>
#include <QtGui/QLineEdit>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QTextEdit>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

#include "../../include/classes/WaitMovieDialog.h"

static const char *s_moreinfo_file() {
    return "../source/UI/moreInfo.cpp";
}

enum APIType {
    APIType_0 = 0,
    APIType_1 = 1,
    APIType_5 = 5,
};

enum IconType {
    Icon_Type_1 = 1,
};

struct FanInfo {
    bool b0;           // 0x00
    bool b1;           // 0x01
    char pad_02[0x04];
    bool chamberFan;   // 0x06
};

class FanRunInfo {
public:
    FanInfo *getFanInfo();
};

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
} // namespace ffsdk

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(IconType icon, const QString &msg, const QString &btn, QWidget *parent = 0);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad_00[0x1f0];
    bool m_usbInserted; // placeholder offset; only accessed in CONTEXT-ONLY methods
    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    bool getHomeCompleted();
};

class SerialObject : public QObject {
public:
    static SerialObject *getInstance(const QString &portName, int baudRate);
    void setSaveConfig(bool flag);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    void homeManager(bool x, bool y, bool z);
    int apiClientOpen();
    QString getTemperatureStr();
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType api = APIType_0, bool flag1 = false, bool flag2 = false);
};

class Config {
public:
    bool getUpdateTestEnv();
    void setUpdateTestEnv(bool val);
    bool getManualEnvLock();
    void setManualEnvLock(bool val);
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *m_cfg;
    Config *configFile();
};

GetConfigFile *getConfigFile();

void *pthreadShaperX(void *arg);
void *pthreadShaperY(void *arg);
void *pthreadPIDCalibrate(void *arg);

namespace Ui {

struct MoreInfo {
    QTabWidget *tabWidget;          // 0x00
    QWidget *debug;                 // 0x04
    QTextEdit *textEdit;            // 0x08
    QPushButton *restart;           // 0x0c
    QPushButton *M112;              // 0x10
    QPushButton *restart2;          // 0x14
    QPushButton *chamberFan;        // 0x18
    QPushButton *clearScreen;       // 0x1c
    QPushButton *extruderHeaterFan; // 0x20
    QPushButton *saveconfig;        // 0x24
    QPushButton *filter0Fan;        // 0x28
    QPushButton *filter1Fan;        // 0x2c
    QPushButton *filament;          // 0x30
    QPushButton *pcbFan;            // 0x34
    QPushButton *servo;             // 0x38
    QPushButton *pid;               // 0x3c
    QPushButton *switchEnv;         // 0x40
    QPushButton *envLock;           // 0x44
    QPushButton *zOffset;           // 0x48
    QPushButton *setOffset;         // 0x4c
    QPushButton *offset1;           // 0x50
    QPushButton *offset2;           // 0x54
    QPushButton *offset3;           // 0x58
    QGroupBox *box_extruderTest_2;  // 0x5c
    QToolButton *h_nozzle_start;    // 0x60
    QLineEdit *h_nozzle_t;          // 0x64
    QToolButton *h_nozzle_dec_t;    // 0x68
    QToolButton *h_nozzle_inc_t;    // 0x6c
    QToolButton *h_nozzle_stop;     // 0x70
    QWidget *manual;                // 0x74
    QPushButton *btn0;              // 0x78
    QPushButton *btn1;              // 0x7c
    QPushButton *btn3;              // 0x80
    QPushButton *btn2;              // 0x84
    QPushButton *btn5;              // 0x88
    QPushButton *btn4;              // 0x8c
    QPushButton *btnPoint;          // 0x90
    QPushButton *btn8;              // 0x94
    QPushButton *btn7;              // 0x98
    QPushButton *btn6;              // 0x9c
    QPushButton *btn9;              // 0xa0
    QLineEdit *lineEdit;            // 0xa4
    QLabel *cmdLabel;               // 0xa8
    QTextEdit *textEdit2;           // 0xac
    QPushButton *remove;            // 0xb0
    QPushButton *negative;          // 0xb4
    QPushButton *send;              // 0xb8
    QPushButton *btnSpace;          // 0xbc
    QPushButton *btnE;              // 0xc0
    QPushButton *btnF;              // 0xc4
    QPushButton *btnM;              // 0xc8
    QPushButton *btnG;              // 0xcc
    QPushButton *btnS;              // 0xd0
    QPushButton *btnT;              // 0xd4
    QPushButton *btnY;              // 0xd8
    QPushButton *btnX;              // 0xdc
    QPushButton *btnZ;              // 0xe0
    QWidget *test;                  // 0xe4
    QGroupBox *box_platformTest;    // 0xe8
    QLabel *bed_tip;                // 0xec
    QToolButton *bed_start;         // 0xf0
    QLabel *bed_count;              // 0xf4
    QToolButton *bed_stop;          // 0xf8
    QToolButton *bed_dec;           // 0xfc
    QToolButton *bed_inc;           // 0x100
    QLineEdit *bed_val;             // 0x104
    QLineEdit *bed_t;               // 0x108
    QToolButton *bed_dec_t;         // 0x10c
    QToolButton *bed_inc_t;         // 0x110
    QGroupBox *box_extruderTest;    // 0x114
    QLabel *nozzle_tip;             // 0x118
    QToolButton *nozzle_start;      // 0x11c
    QLabel *nozzle_count;           // 0x120
    QToolButton *nozzle_stop;       // 0x124
    QToolButton *nozzle_dec;        // 0x128
    QToolButton *nozzle_inc;        // 0x12c
    QLineEdit *nozzle_val;          // 0x130
    QLineEdit *nozzle_t;            // 0x134
    QToolButton *nozzle_dec_t;      // 0x138
    QToolButton *nozzle_inc_t;      // 0x13c
    QLabel *tempLabel;              // 0x140
    QGroupBox *box_changeCfg;       // 0x144
    QPushButton *getCfg;            // 0x148
    QPushButton *putCfg;            // 0x14c
    QGroupBox *box_XYTest;          // 0x150
    QPushButton *xyStart;           // 0x154
    QLabel *xyTip;                  // 0x158
    QLabel *xyCount;                // 0x15c
    QLineEdit *xy_val;              // 0x160
    QToolButton *xyDec;             // 0x164
    QToolButton *xyInc;             // 0x168
    QPushButton *xyStop;            // 0x16c
    QGroupBox *box_ZTest;           // 0x170
    QPushButton *zStart;            // 0x174
    QLabel *zTip;                   // 0x178
    QLabel *zCount;                 // 0x17c
    QLineEdit *z_val;               // 0x180
    QToolButton *zDec;              // 0x184
    QToolButton *zInc;              // 0x188
    QPushButton *zStop;             // 0x18c
    QGroupBox *box_filterFan;       // 0x190
    QPushButton *internelFan;       // 0x194
    QPushButton *external;          // 0x198
    QLineEdit *filter_val;          // 0x19c
    QToolButton *filter_inc;        // 0x1a0
    QToolButton *filter_dec;        // 0x1a4
    QGroupBox *box_PID;             // 0x1a8
    QPushButton *pidStart;          // 0x1ac
    QPushButton *pidSave;           // 0x1b0
    QLineEdit *pid_val;             // 0x1b4
    QToolButton *pid_inc;           // 0x1b8
    QToolButton *pid_dec;           // 0x1bc
    QGroupBox *tempTest;            // 0x1c0
    QPushButton *tempStart;         // 0x1c4
    QLineEdit *temp_val;            // 0x1c8
    QToolButton *tempDec;           // 0x1cc
    QToolButton *tempInc;           // 0x1d0
    QPushButton *tempStop;          // 0x1d4
    QToolButton *home;              // 0x1d8
    QWidget *Shaper;                // 0x1dc
    QToolButton *startX;            // 0x1e0
    QTextEdit *shaperTextEdit;      // 0x1e4
    QToolButton *startY;            // 0x1e8
    QToolButton *setX;              // 0x1ec
    QToolButton *setY;              // 0x1f0
    QLineEdit *xLineEdit;           // 0x1f4
    QLineEdit *yLineEdit;           // 0x1f8
    QToolButton *Home;              // 0x1fc
    QToolButton *startXY;           // 0x200
    QToolButton *close;             // 0x204

    void setupUi(QDialog *parent);
};

} // namespace Ui

typedef char UiMoreInfo_size_must_be_0x208[sizeof(Ui::MoreInfo) == 0x208 ? 1 : -1];

class MoreInfo : public QDialog {
    Q_OBJECT
public:
    Ui::MoreInfo *ui;          // 0x14
    SerialObject *m_serial;    // 0x18
    bool m_chamberFanOn;       // 0x1c
    bool m_extruderHeaterFanOff; // 0x1d
    bool m_testPin;            // 0x1e
    bool m_filter0Fan;         // 0x1f
    bool m_filter1Fan;         // 0x20
    bool m_pcbFanOn;           // 0x21
    bool m_field22;            // 0x22
    bool m_xyStop;             // 0x23
    bool m_zStop;              // 0x24
    uint8_t pad_25[3];         // 0x25..0x27
    int m_servoAngle;          // 0x28

    static MoreInfo *instMoreInfo;

    explicit MoreInfo(QWidget *parent = 0);
    ~MoreInfo();

    void sig_pidComplete();

    void updateEnvButtonText();
    void updateEnvLockButtonText();
    void slot_temp();
    void on_restart_clicked();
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
    void on_clearScreen_clicked();
    void on_extruderHeaterFan_clicked();
    void on_testPin_clicked();
    void on_bed_inc_t_clicked();
    void on_bed_dec_t_clicked();
    void on_bed_inc_clicked();
    void on_bed_dec_clicked();
    void on_bed_start_clicked();
    void on_bed_stop_clicked();
    void on_nozzle_inc_t_clicked();
    void on_nozzle_dec_t_clicked();
    void on_nozzle_inc_clicked();
    void on_nozzle_dec_clicked();
    void on_nozzle_start_clicked();
    void on_nozzle_stop_clicked();
    void on_getCfg_clicked();
    void on_putCfg_clicked();
    void on_xyInc_clicked();
    void on_xyDec_clicked();
    void on_xyStart_clicked();
    void on_xyStop_clicked();
    void slot_xyTest();
    void on_zInc_clicked();
    void on_zDec_clicked();
    void on_zStart_clicked();
    void on_zStop_clicked();
    void slot_zTest();
    void on_setX_clicked();
    void on_setY_clicked();
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void on_Home_clicked();
    void on_close_clicked();
    void on_saveconfig_clicked();
    void on_filter0Fan_clicked();
    void on_filter1Fan_clicked();
    void on_home_clicked();
    void on_startXY_clicked();
    void on_filament_clicked();
    void on_pcbFan_clicked();
    void on_servo_clicked();
    void on_filter_inc_clicked();
    void on_filter_dec_clicked();
    void on_internelFan_clicked();
    void on_external_clicked();
    void on_pid_clicked();
    void on_pid_inc_clicked();
    void on_pid_dec_clicked();
    void on_pidStart_clicked();
    void pthreadDoPidCalibrate();
    void slot_pidComplete();
    void on_pidSave_clicked();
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
    void on_switchEnv_clicked();
    void on_envLock_clicked();
    void slot_checkBedTemperature();
    void slot_checkNozzleTemperature();
    void doPidStart();
    void on_startX_clicked();
    void on_startY_clicked();
    void on_zOffset_clicked();
};

typedef char MoreInfo_size_must_be_0x2c[sizeof(MoreInfo) == 0x2c ? 1 : -1];
typedef char MoreInfo_m_servoAngle_must_be_0x28[(offsetof(MoreInfo, m_servoAngle) == 0x28) ? 1 : -1];

static QString ICON_PATH;
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
} // namespace mqtt

MoreInfo *MoreInfo::instMoreInfo = 0;

// =========================================================================
// CONTEXT-ONLY matched methods in original VA order (0x0008ca3c..0x0009166c)
// =========================================================================

// CONTEXT-ONLY 0x0008ca3c
void MoreInfo::updateEnvButtonText() {
    if (getConfigFile()->configFile()->getUpdateTestEnv()) {
        ui->switchEnv->setText("ENV: TEST");
        ui->switchEnv->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->switchEnv->setText("ENV: RELEASE");
        ui->switchEnv->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// CONTEXT-ONLY 0x0008cb00
void MoreInfo::updateEnvLockButtonText() {
    if (getConfigFile()->configFile()->getManualEnvLock()) {
        ui->envLock->setText("LOCK: ON");
        ui->envLock->setStyleSheet("color:#ED516D;border:1px solid;border-color:#ED516D;font:12px;");
    } else {
        ui->envLock->setText("LOCK: OFF");
        ui->envLock->setStyleSheet("color:#FFFFFF;border:1px solid;border-color:#FFFFFF;font:12px;");
    }
}

// CONTEXT-ONLY 0x0008cbc4
void MoreInfo::slot_temp() {
    ui->textEdit->append(m_serial->getTemperatureStr().trimmed());
    ui->tempLabel->setText(m_serial->getTemperatureStr().trimmed());
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
}

// CONTEXT-ONLY 0x0008cca0
void MoreInfo::on_restart_clicked() {
    m_serial->setSaveConfig(true);
    sleep(2);
    QString cmd = "FIRMWARE_RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    sleep(10);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("");
    m_serial->setSaveConfig(false);
    ui->textEdit->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008ce1c..0x0008dddc
void MoreInfo::on_btn0_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "0"); }
void MoreInfo::on_btn1_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "1"); }
void MoreInfo::on_btn2_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "2"); }
void MoreInfo::on_btn3_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "3"); }
void MoreInfo::on_btn4_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "4"); }
void MoreInfo::on_btn5_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "5"); }
void MoreInfo::on_btn6_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "6"); }
void MoreInfo::on_btn7_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "7"); }
void MoreInfo::on_btn8_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "8"); }
void MoreInfo::on_btn9_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "9"); }
void MoreInfo::on_btnPoint_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "."); }
void MoreInfo::on_negative_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "-"); }
void MoreInfo::on_btnG_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "G"); }
void MoreInfo::on_btnM_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "M"); }
void MoreInfo::on_btnE_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "E"); }
void MoreInfo::on_btnF_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "F"); }
void MoreInfo::on_btnS_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "S"); }
void MoreInfo::on_btnT_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "T"); }
void MoreInfo::on_btnX_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "X"); }
void MoreInfo::on_btnY_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "Y"); }
void MoreInfo::on_btnZ_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + "Z"); }
void MoreInfo::on_btnSpace_clicked() { ui->lineEdit->setText(ui->lineEdit->text() + " "); }

// CONTEXT-ONLY 0x0008de9c
void MoreInfo::on_remove_clicked() {
    QString str = ui->lineEdit->text();
    str = str.left(str.length() - 1);
    ui->lineEdit->setText(str);
}

// CONTEXT-ONLY 0x0008df14
void MoreInfo::on_send_clicked() {
    QString cmd = ui->lineEdit->text();
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit2->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008e00c
void MoreInfo::on_M112_clicked() {
    QString str = m_serial->sendGcodeCmd("M112", true, APIType_0, false, false);
    ui->textEdit2->append("M112 ->" + str);
}

// CONTEXT-ONLY 0x0008e0d8
void MoreInfo::on_restart2_clicked() {
    QString cmd = "RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
}

// CONTEXT-ONLY 0x0008e1e8
void MoreInfo::on_chamberFan_clicked() {
    if (m_chamberFanOn) {
        m_chamberFanOn = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=1");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
    } else {
        m_chamberFanOn = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    }
}

// CONTEXT-ONLY 0x0008e3b4
void MoreInfo::on_clearScreen_clicked() {
    ui->textEdit->clear();
}

// CONTEXT-ONLY 0x0008e3bc
void MoreInfo::on_extruderHeaterFan_clicked() {
    if (m_extruderHeaterFanOff) {
        m_extruderHeaterFanOff = false;
        m_serial->sendGcodeCmd("M106 S255 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = true;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = true;
    } else {
        m_extruderHeaterFanOff = true;
        m_serial->sendGcodeCmd("M106 S0 T0");
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = false;
        ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = false;
    }
}

// CONTEXT-ONLY 0x0008e5ac
void MoreInfo::on_testPin_clicked() {
    if (m_testPin) {
        m_testPin = false;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=1", true, APIType_0, false, false);
    } else {
        m_testPin = true;
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=level_pin SPEED=0", true, APIType_0, false, false);
    }
}

// CONTEXT-ONLY 0x0008e6a4..0x0008ea28
void MoreInfo::on_bed_inc_t_clicked() {
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val + 1));
}
void MoreInfo::on_bed_dec_t_clicked() {
    int val = ui->bed_t->text().toInt();
    ui->bed_t->setText(QString().number(val - 1));
}
void MoreInfo::on_bed_inc_clicked() {
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val + 1));
}
void MoreInfo::on_bed_dec_clicked() {
    int val = ui->bed_val->text().toInt();
    ui->bed_val->setText(QString().number(val - 1));
}
void MoreInfo::on_bed_start_clicked() {
    m_serial->setPlatformHeat(ui->bed_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}
void MoreInfo::on_bed_stop_clicked() {}

// CONTEXT-ONLY 0x0008ea2c..0x0008edb0
void MoreInfo::on_nozzle_inc_t_clicked() {
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val + 1));
}
void MoreInfo::on_nozzle_dec_t_clicked() {
    int val = ui->nozzle_t->text().toInt();
    ui->nozzle_t->setText(QString().number(val - 1));
}
void MoreInfo::on_nozzle_inc_clicked() {
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val + 1));
}
void MoreInfo::on_nozzle_dec_clicked() {
    int val = ui->nozzle_val->text().toInt();
    ui->nozzle_val->setText(QString().number(val - 1));
}
void MoreInfo::on_nozzle_start_clicked() {
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}
void MoreInfo::on_nozzle_stop_clicked() {}

// CONTEXT-ONLY 0x0008edb4
void MoreInfo::on_getCfg_clicked() {
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying config,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying config,please wait...");
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /opt/config/printer.cfg /media/printer.cfg");
    system("cp /opt/config/printer.base.cfg /media/printer.base.cfg");
    system("cp /opt/config/levelPrint.cfg /media/levelPrint.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY 0x0008ef48
void MoreInfo::on_putCfg_clicked() {
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying logs,please wait..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /media/printer.cfg /opt/config/printer.cfg");
    system("cp /media/printer.base.cfg /opt/config/printer.base.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY 0x0008f0c8..0x0008f530
void MoreInfo::on_xyInc_clicked() {
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val + 100));
}
void MoreInfo::on_xyDec_clicked() {
    int val = ui->xy_val->text().toInt();
    ui->xy_val->setText(QString().number(val - 100));
}
void MoreInfo::on_xyStart_clicked() {
    m_xyStop = false;
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, APIType_0, false, false);
    QTimer::singleShot(1000, this, "1slot_xyTest()");
}
void MoreInfo::on_xyStop_clicked() { m_xyStop = true; }
void MoreInfo::slot_xyTest() {
    if (m_xyStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->xyCount->text().toInt();
    ui->xyCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_xyStart_clicked()");
    update();
}

// CONTEXT-ONLY 0x0008f608..0x0008f878
void MoreInfo::on_zInc_clicked() {
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val + 50));
}
void MoreInfo::on_zDec_clicked() {
    int val = ui->z_val->text().toInt();
    ui->z_val->setText(QString().number(val - 50));
}
void MoreInfo::on_zStart_clicked() {
    m_zStop = false;
    m_serial->sendGcodeCmd("G1 Z0 F" + ui->z_val->text(), true, APIType_0, false, false);
    m_serial->sendGcodeCmd("G1 Z220 F" + ui->z_val->text(), true, APIType_0, false, false);
    QTimer::singleShot(1000, this, "1slot_zTest()");
}
void MoreInfo::on_zStop_clicked() { m_zStop = true; }
void MoreInfo::slot_zTest() {
    if (m_zStop)
        return;
    m_serial->sendGcodeCmd("M400", true, APIType_0, false, false);
    int val = ui->zCount->text().toInt();
    ui->zCount->setText(QString().number(val + 1));
    QTimer::singleShot(100, this, "1on_zStart_clicked()");
    update();
}

// CONTEXT-ONLY 0x0008f950..0x0008fc40
void MoreInfo::on_setX_clicked() {
    QString cmd = "SET_INPUT_SHAPER " + ui->xLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}
void MoreInfo::on_setY_clicked() {
    QString cmd = "SET_INPUT_SHAPER " + ui->yLineEdit->text();
    QString ret = m_serial->sendGcodeCmd(cmd.trimmed(), true, APIType_0, false, false);
    ui->shaperTextEdit->append(ret);
}
void MoreInfo::doShaperCalibrateX() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=X", true, APIType_0, false, true);
}
void *pthreadShaperX(void *arg) {
    static_cast<MoreInfo *>(arg)->doShaperCalibrateX();
    return 0;
}
void MoreInfo::doShaperCalibrateY() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE AXIS=Y", true, APIType_0, false, true);
}
void *pthreadShaperY(void *arg) {
    static_cast<MoreInfo *>(arg)->doShaperCalibrateY();
    return 0;
}
void MoreInfo::on_Home_clicked() {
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

// CONTEXT-ONLY 0x0008fd44..0x0009079c
void MoreInfo::on_close_clicked() { close(); }
void MoreInfo::on_saveconfig_clicked() {
    QString cmd = "SAVE_CONFIG";
    m_serial->setSaveConfig(true);
    sleep(2);
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
    sleep(13);
    m_serial->apiClientOpen();
    m_serial->sendGcodeCmd("");
    m_serial->setSaveConfig(false);
    sync();
}
void MoreInfo::on_filter0Fan_clicked() {
    if (m_filter0Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter0Fan = !m_filter0Fan;
}
void MoreInfo::on_filter1Fan_clicked() {
    if (m_filter1Fan) {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, APIType_0, false, false);
    } else {
        m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, APIType_0, false, false);
    }
    m_filter1Fan = !m_filter1Fan;
}
void MoreInfo::on_home_clicked() { m_serial->homeManager(true, true, true); }
void MoreInfo::on_startXY_clicked() {
    m_serial->sendGcodeCmd("SHAPER_CALIBRATE", true, APIType_0, false, true);
}
void MoreInfo::on_filament_clicked() {
    QString str = m_serial->sendGcodeCmd("QUERY_FILAMENT_SENSOR SENSOR=e0_sensor", true, APIType_0, false, false);
    ui->textEdit->append("eSensor ->" + str);
}
void MoreInfo::on_pcbFan_clicked() {
    if (m_pcbFanOn) {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, APIType_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    } else {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1", true, APIType_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    }
    m_pcbFanOn = !m_pcbFanOn;
}
void MoreInfo::on_servo_clicked() {
    if (m_servoAngle > 270) {
        m_servoAngle = 10;
    }
    QString cmd = (QString(), "SET_SERVO SERVO=my_servo ANGLE=" + QString::number(m_servoAngle));
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append("PCB Fan ->" + str);
    m_servoAngle += 10;
}
void MoreInfo::on_filter_inc_clicked() {
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val + 10));
}
void MoreInfo::on_filter_dec_clicked() {
    int val = ui->filter_val->text().toInt();
    ui->filter_val->setText(QString().number(val - 10));
}
void MoreInfo::on_internelFan_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}
void MoreInfo::on_external_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}

// CONTEXT-ONLY 0x0009079c..0x00091354
void MoreInfo::on_pid_clicked() {
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
}
void MoreInfo::on_pid_inc_clicked() {
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val + 5));
}
void MoreInfo::on_pid_dec_clicked() {
    int val = ui->pid_val->text().toInt();
    ui->pid_val->setText(QString().number(val - 5));
}
void MoreInfo::on_pidStart_clicked() {
    ui->pidSave->setVisible(false);
    QTimer::singleShot(50, this, "1doPidStart()");
}
void MoreInfo::pthreadDoPidCalibrate() {
    QString str = m_serial->sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=280", true, APIType_0, false, false);
    ui->textEdit->append("PID_CALIBRATE ->" + str);
    sig_pidComplete();
}
void *pthreadPIDCalibrate(void *arg) {
    static_cast<MoreInfo *>(arg)->pthreadDoPidCalibrate();
    return 0;
}
void MoreInfo::slot_pidComplete() {
    ui->pidSave->setVisible(true);
}
void MoreInfo::on_pidSave_clicked() {
    m_serial->setSaveConfig(true);
    sleep(2);
    m_serial->sendGcodeCmd("SAVE_CONFIG", true, APIType_5, false, false);
    sleep(13);
    while (m_serial->apiClientOpen() < 0) {
        sleep(1);
    }
    m_serial->sendGcodeCmd("", true, APIType_1, false, false);
    m_serial->setSaveConfig(false);
    ui->pidSave->setVisible(false);
    sync();
}
void MoreInfo::on_setOffset_clicked() {
    QString str = m_serial->sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, APIType_0, false, false);
    ui->textEdit->append("Z_OFFSET_APPLY_PROBE ->" + str);
}
void MoreInfo::on_offset1_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=1.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=1.0 ->" + str);
}
void MoreInfo::on_offset2_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=2.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=2.0 ->" + str);
}
void MoreInfo::on_offset3_clicked() {
    QString str = m_serial->sendGcodeCmd("SET_GCODE_OFFSET Z=3.0 MOVE=1", true, APIType_0, false, false);
    ui->textEdit->append("SET_GCODE_OFFSET Z=3.0 ->" + str);
}
void MoreInfo::on_h_nozzle_inc_t_clicked() {
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val + 5));
}
void MoreInfo::on_h_nozzle_dec_t_clicked() {
    int val = ui->h_nozzle_t->text().toInt();
    ui->h_nozzle_t->setText(QString().number(val - 5));
}
void MoreInfo::on_h_nozzle_start_clicked() {
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=864000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
}
void MoreInfo::on_h_nozzle_stop_clicked() {
    m_serial->sendGcodeCmd("SET_IDLE_TIMEOUT TIMEOUT=6000", true, APIType_0, false, false);
    m_serial->setNozzleHeat(0);
}
void MoreInfo::on_tempInc_clicked() {
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val + 5));
}
void MoreInfo::on_tempDec_clicked() {
    int val = ui->temp_val->text().toInt();
    ui->temp_val->setText(QString().number(val - 5));
}
void MoreInfo::on_tempStart_clicked() {}
void MoreInfo::on_tempStop_clicked() { m_serial->setNozzleHeat(0); }

// CONTEXT-ONLY 0x0009135c
void MoreInfo::on_switchEnv_clicked() {
    bool testEnv = !getConfigFile()->configFile()->getUpdateTestEnv();
    getConfigFile()->configFile()->setUpdateTestEnv(testEnv);
    updateEnvButtonText();
    QString env = testEnv ? "TEST" : "RELEASE";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Switch env -> " + env + " (" + url + "), reboot to take effect");
    qCritical() << __FUNCTION__ << 'Y' << "switch env to" << env;
}

// CONTEXT-ONLY 0x0009166c
void MoreInfo::on_envLock_clicked() {
    bool locked = !getConfigFile()->configFile()->getManualEnvLock();
    getConfigFile()->configFile()->setManualEnvLock(locked);
    updateEnvLockButtonText();
    QString state = locked ? "ON (keep appUrl)" : "OFF (auto region)";
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl());
    ui->textEdit->append("Env lock -> " + state + " (" + url + ")");
    qCritical() << __FUNCTION__ << 't' << "env lock to" << state;
}

// =========================================================================
// UNPROMOTED TARGETS (7 functions, VA order 0x00091978..0x000930e8)
// =========================================================================

// UNPROMOTED: FIRMWAREEXE 0x00091978
// UNPROMOTED_SYMBOL: _ZN8MoreInfo24slot_checkBedTemperatureEv
void MoreInfo::slot_checkBedTemperature() {
    float realTemp = MainWindow::instMainWindow->getBedRealTemp();
    float targetTemp = MainWindow::instMainWindow->getBedTargetTemp();
    if (targetTemp < 1.0f) {
        if (realTemp <= ui->bed_val->text().toInt()) {
            m_serial->setPlatformHeat(ui->bed_t->text().toInt());
            sleep(1);
        }
    } else {
        if (!(realTemp >= targetTemp)) {
            QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
            return;
        }
        m_serial->setPlatformHeat(0);
        sleep(5);
        int count = ui->bed_count->text().toInt();
        count++;
        qDebug() << s_moreinfo_file() << __FUNCTION__ << "count: " << count;
        ui->bed_count->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkBedTemperature()));
}

// UNPROMOTED: FIRMWAREEXE 0x00091bdc
// UNPROMOTED_SYMBOL: _ZN8MoreInfo27slot_checkNozzleTemperatureEv
void MoreInfo::slot_checkNozzleTemperature() {
    int realTemp = MainWindow::instMainWindow->getNozzleRightRealTemp();
    int targetTemp = MainWindow::instMainWindow->getNozzleRightTargetTemp();
    if (targetTemp < 1.0) {
        if (realTemp <= ui->nozzle_val->text().toInt()) {
            m_serial->setNozzleHeat(ui->nozzle_t->text().toInt());
            sleep(1);
        }
    } else {
        if (!(realTemp >= targetTemp)) {
            QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
            return;
        }
        m_serial->setNozzleHeat(0);
        sleep(5);
        int count = ui->nozzle_count->text().toInt();
        count++;
        qDebug() << s_moreinfo_file() << __FUNCTION__ << "count: " << count;
        ui->nozzle_count->setText(QString().number(count));
        update();
    }
    QTimer::singleShot(1000, this, SLOT(slot_checkNozzleTemperature()));
}

// (0x00091e3c showInputShaperInfo omitted unless needed)

// CONTEXT-ONLY 0x000923dc
MoreInfo::~MoreInfo() {
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    MoreInfo::instMoreInfo = 0;
    delete ui;
}

// UNPROMOTED: FIRMWAREEXE 0x00092554
// UNPROMOTED_SYMBOL: _ZN8MoreInfo10doPidStartEv
void MoreInfo::doPidStart() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadPIDCalibrate, this) != 0) {
        qCritical() << "../source/UI/moreInfo.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qCritical() << "../source/UI/moreInfo.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: FIRMWAREEXE 0x00092840
// UNPROMOTED_SYMBOL: _ZN8MoreInfo17on_startX_clickedEv
void MoreInfo::on_startX_clicked() {
    ui->xLineEdit->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperX, this) != 0) {
        qCritical() << s_moreinfo_file() << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qCritical() << s_moreinfo_file() << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// UNPROMOTED: FIRMWAREEXE 0x00092b38
// UNPROMOTED_SYMBOL: _ZN8MoreInfo17on_startY_clickedEv
void MoreInfo::on_startY_clicked() {
    ui->yLineEdit->clear();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadShaperY, this) != 0) {
        qCritical() << s_moreinfo_file() << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qCritical() << s_moreinfo_file() << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x00092e30
// SYMBOL: _ZN8MoreInfoC1EP7QWidget
MoreInfo::MoreInfo(QWidget *parent)
    : QDialog(parent),
      ui(new Ui::MoreInfo)
{
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);

    m_chamberFanOn = true;
    m_extruderHeaterFanOff = true;
    m_testPin = true;
    m_field22 = false;
    m_filter0Fan = false;
    m_filter1Fan = false;
    m_xyStop = false;
    m_zStop = false;
    m_pcbFanOn = false;
    m_servoAngle = 20;

    ui->pid_val->setText("250");
    ui->pidSave->hide();
    updateEnvButtonText();
    updateEnvLockButtonText();

    instMoreInfo = this;
    ui->tabWidget->setCurrentIndex(0);

    m_serial = SerialObject::getInstance("", 202);
    QTimer::singleShot(1000, this, SLOT(slot_temp()));
    connect(m_serial, SIGNAL(bedMeshInfo(QString)), this, SLOT(showInputShaperInfo(QString)));
    connect(this, SIGNAL(sig_pidComplete()), this, SLOT(slot_pidComplete()));
}

// ADDRESS: FIRMWAREEXE 0x000930e8
// SYMBOL: _ZN8MoreInfo18on_zOffset_clickedEv
void MoreInfo::on_zOffset_clicked() {
    if (!MainWindow::instMainWindow->getHomeCompleted()) {
        m_serial->homeManager(true, true, true);
    }
    m_serial->sendGcodeCmd("G1 X0 Y0 F6000", true);
    m_serial->sendGcodeCmd("G1 Z10 F3000", true);
    QString ret = m_serial->sendGcodeCmd("PROBE_CALIBRATE", true);
    qDebug() << __FUNCTION__ << ret;
    ui->textEdit->append("PROBE_CALIBRATE ->" + ret);
    m_serial->sendGcodeCmd("ABORT", true);
}
