#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>
#include <memory>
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

enum APIType {
    APIType_0 = 0
};

namespace ffsdk {

class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

} // namespace ffsdk

struct FanInfoData {
    bool b0;          // +0x00
    bool b1;          // +0x01
    bool chamberFan;  // +0x02
};

class FanRunInfo {
public:
    bool b0;          // +0x00
    bool b1;          // +0x01
    bool chamberFan;  // +0x02
    bool b3;          // +0x03
    bool light;       // +0x04
    bool loopFanOn;   // +0x05
    bool b6;          // +0x06
    bool b7;          // +0x07
    bool b8;          // +0x08
    bool b9;          // +0x09
    bool tvocFanOn;   // +0x0a
    bool b11;         // +0x0b
    ffsdk::Mutex m_mutex; // +12
    FanRunInfo();
    ~FanRunInfo();
    FanInfoData *getFanInfo();
};

namespace std {
template <>
struct default_delete<FanRunInfo> {
    static __attribute__((noinline)) void destroy(FanRunInfo *p) {
        delete p;
    }
    void operator()(FanRunInfo *p) const {
        destroy(p);
    }
};
} // namespace std

namespace ffsdk {

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance() {
        if (!Singleton<T>::m_instance) {
            MutexLocker locker(&Singleton<T>::m_mutex);
            if (!Singleton<T>::m_instance) {
                Singleton<T>::m_instance.reset(new T());
            }
        }
        return Singleton<T>::m_instance.get();
    }
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

} // namespace ffsdk

class SerialObject : public QObject {
public:
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
    void setSaveConfig(bool v);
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
    bool getUpdateTestEnv();
    bool getManualEnvLock();
};

class GetConfigFile {
public:
    Config *m_cfg; // +0x00
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {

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
    QPushButton *zStart;         // 0x174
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

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // 0x14
    SerialObject *m_serial;      // 0x18
    static MoreInfo *instMoreInfo;
    bool m_chamberFanOn;         // 0x1c
    bool m_extruderHeaterFanOff; // 0x1d
    bool m_testPin;              // 0x1e
    bool m_filter0Fan;           // 0x1f
    bool m_filter1Fan;           // 0x20
    bool m_pcbFanOn;             // 0x21
    bool m_field22;              // 0x22
    bool m_xyStop;               // 0x23
    bool m_zStop;                // 0x24
    uint8_t pad_25[3];           // 0x25..0x27
    int m_servoAngle;            // 0x28

    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    ~MoreInfo();
    void on_restart_clicked();
    void on_send_clicked();
    void on_restart2_clicked();
    void on_chamberFan_clicked();
    void on_extruderHeaterFan_clicked();
    void on_saveconfig_clicked();
    void on_servo_clicked();
    void on_internelFan_clicked();
    void on_external_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0008cca0
// SYMBOL: _ZN8MoreInfo18on_restart_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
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

// ADDRESS: FIRMWAREEXE 0x0008df14
// SYMBOL: _ZN8MoreInfo15on_send_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=18
void MoreInfo::on_send_clicked() {
    QString cmd = ui->lineEdit->text();
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit2->append(cmd + "->" + str);
}

// UNPROMOTED: candidate FIRMWAREEXE 0x0008e0d8 (matched 272/272 RELOC, 23 relocs at g=15 in 5-fn TU; shifted to 107/272 at g=38 in larger TU)
void MoreInfo::on_restart2_clicked() {
    QString cmd = "RESTART";
    QString str = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append(cmd + "->" + str);
}

// ADDRESS: FIRMWAREEXE 0x0008e1e8
// SYMBOL: _ZN8MoreInfo21on_chamberFan_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=40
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

// ADDRESS: FIRMWAREEXE 0x0008e3bc
// SYMBOL: _ZN8MoreInfo28on_extruderHeaterFan_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=40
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

// ADDRESS: FIRMWAREEXE 0x0008fd48
// SYMBOL: _ZN8MoreInfo21on_saveconfig_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=20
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

// UNPROMOTED: candidate FIRMWAREEXE 0x000902f0
void MoreInfo::on_servo_clicked() {
    if (m_servoAngle > 270) {
        m_servoAngle = 10;
    }
    QString res;
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + QString::number(m_servoAngle);
    res = m_serial->sendGcodeCmd(cmd);
    ui->textEdit->append("PCB Fan ->" + res);
    m_servoAngle += 10;
}

// ADDRESS: FIRMWAREEXE 0x0009058c
// SYMBOL: _ZN8MoreInfo22on_internelFan_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=14
void MoreInfo::on_internelFan_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}

// ADDRESS: FIRMWAREEXE 0x00090694
// SYMBOL: _ZN8MoreInfo19on_external_clickedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=14
void MoreInfo::on_external_clicked() {
    QString cmd = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(cmd);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1");
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1");
}

// UNPROMOTED: candidate FIRMWAREEXE 0x000923dc
MoreInfo::~MoreInfo() {
    qCritical() << "../source/UI/moreInfo.cpp" << __FUNCTION__;
    MoreInfo::instMoreInfo = NULL;
    delete ui;
}
