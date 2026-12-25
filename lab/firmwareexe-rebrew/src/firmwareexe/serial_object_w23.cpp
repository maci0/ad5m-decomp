#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <string>

static const char *__attribute__((used)) s_serial_object_w23_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_3 = 3
};

class ClientAPI {
public:
    virtual ~ClientAPI() {}
};

class Serial : public ClientAPI {
public:
    Serial(const std::string &port, const std::string &a, const std::string &b);
    virtual ~Serial();
    int open();
    uint8_t pad04[0xac - 0x04];
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getBedRealTemp();
    float getNozzleRightRealTemp();
};

void *pthreadM105(void *arg);

struct PrintContinueConfig {
    QString status;          // +0x00 (+0xb4)
    QString file;            // +0x04 (+0xb8)
    QString s1;              // +0x08 (+0xbc)
    QString s2;              // +0x0c (+0xc0)
    int i0;                  // +0x10 (+0xc4)
    float i1;                // +0x14 (+0xc8)
    float i2;                // +0x18 (+0xcc)
    int speedPrinting;       // +0x1c (+0xd0)
    int i3;                  // +0x20 (+0xd4)
    int i4;                  // +0x24 (+0xd8)
    int i5;                  // +0x28 (+0xdc)
    int i6;                  // +0x2c (+0xe0)
    int i7;                  // +0x30 (+0xe4)
    QString sE8;             // +0x34 (+0xe8)
    QString coolLeftFan;     // +0x38 (+0xec)
    QString coolRightFan;    // +0x3c (+0xf0)
    QString chamberFan;      // +0x40 (+0xf4)
    QString clearFan;        // +0x44 (+0xf8)
    QString zAdjustPrinting; // +0x48 (+0xfc)
    int i8;                  // +0x4c (+0x100)
    QString s3;              // +0x50 (+0x104)
    QString s4;              // +0x54 (+0x108)
    QString s5;              // +0x58 (+0x10c)
    QString s6;              // +0x5c (+0x110)
    int i9;                  // +0x60 (+0x114)
    int i10;                 // +0x64 (+0x118)
    QString excludeObjects;  // +0x68 (+0x11c)
};

class CPowerSavingModeFile {
public:
    void setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

class SerialObject : public QObject {
public:
    static QString m_dev;
    QMutex m_recoveryMutex;         // +0x08
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    uint8_t pad14[3];               // +0x14
    bool m_b17;                     // +0x17
    bool m_b18;                     // +0x18
    bool m_canPoweroff;             // +0x19
    uint8_t pad1a[2];               // +0x1a
    QString m_str1c;                // +0x1c
    int m_i20;                      // +0x20
    QMutex m_mutex24;               // +0x24
    QMutex m_temperatureMutex;      // +0x28
    QMutex m_mutex;                 // +0x2c
    QMutex m_waitTempMutex;         // +0x30
    QMutex m_e0Mutex;               // +0x34
    QMutex m_homedMutex;            // +0x38
    QMutex m_printingMutex;         // +0x3c
    QMutex m_filamentLenMutex;      // +0x40
    QString m_temperatureStr;       // +0x44
    QString m_printFile;            // +0x48
    int m_recoveryPrintSize;        // +0x4c
    int m_i50;                      // +0x50
    float m_currentPrintFilamentLength; // +0x54
    QString m_str58;                // +0x58
    bool m_printFlag;               // +0x5c
    bool m_isLevelBeforePrint;      // +0x5d
    uint8_t pad5e[2];               // +0x5e
    pthread_t m_realPthread;        // +0x60
    int m_recvId;                   // +0x64
    QMutex m_recvIdMutex;           // +0x68
    ClientAPI *m_clientApi;         // +0x6c
    bool m_hostHappendError;        // +0x70
    bool m_stopBuild;               // +0x71
    bool m_buildPaused;             // +0x72
    bool m_b73;                     // +0x73
    bool m_sendG28Status;           // +0x74
    bool m_saveConfig;              // +0x75
    bool m_connectFlashPrint;       // +0x76
    bool m_isPrinting;              // +0x77
    bool m_b78;                     // +0x78
    bool m_e0Filament;              // +0x79
    bool m_rightFilamentDetect;     // +0x7a
    bool m_b7b;                     // +0x7b
    bool m_coolLeftFanEnabled;      // +0x7c
    bool m_coolRightFanEnabled;     // +0x7d
    bool m_chamberFanEnabled;       // +0x7e
    bool m_clearFanEnabled;         // +0x7f
    float m_coolRightFanValue;      // +0x80
    QMutex m_coolRightFanMutex;     // +0x84
    int m_realPrintSpeed;           // +0x88
    QMutex m_realPrintSpeedMutex;   // +0x8c
    int m_i90;                      // +0x90
    float m_f94;                    // +0x94
    float m_f98;                    // +0x98
    float m_f9c;                    // +0x9c
    float m_fa0;                    // +0xa0
    float m_fa4;                    // +0xa4
    int m_ia8;                      // +0xa8
    QString m_strAc;                // +0xac
    bool m_flagB0;                  // +0xb0
    uint8_t padB1[3];               // +0xb1
    PrintContinueConfig m_powerCfg; // +0xb4 (108B -> +0x120)
    QMutex m_powerCfgMutex;         // +0x120
    QString m_powerStr;             // +0x124
    int m_i128;                     // +0x128
    int m_i12c;                     // +0x12c
    int m_i130;                     // +0x130
    int m_i134;                     // +0x134
    int m_i138;                     // +0x138
    int m_i13c;                     // +0x13c
    int m_printFileTemperature;     // +0x140
    int m_i144;                     // +0x144
    int m_i148;                     // +0x148
    int m_i14c;                     // +0x14c
    int m_i150;                     // +0x150
    bool m_flag154;                 // +0x154
    bool m_b155;                    // +0x155
    bool m_b156;                    // +0x156
    bool m_b157;                    // +0x157
    uint8_t pad158[0x1e4 - 0x158];

    SerialObject();
    ~SerialObject();

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void savePowerCfgFile();
    bool hostHeartCheckTemperature();
    void setPlatformHeat(int temp);
    void setRightNozzleTemp(int temp);
    void startM105();
    ClientAPI *serialOpen(const QString &dev);
};

// ADDRESS: FIRMWAREEXE 0x000b796c
// SYMBOL: _ZN12SerialObject16savePowerCfgFileEv
void SerialObject::savePowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerCfg.excludeObjects = m_powerStr;
    PowerSavingModeFile().setPowerSavingMode(m_powerCfg);
}

// UNPROMOTED: FIRMWAREEXE 0x000bd3f0
// UNPROMOTED_SYMBOL: _ZN12SerialObject25hostHeartCheckTemperatureEv
bool SerialObject::hostHeartCheckTemperature()
{
    if (m_sendG28Status) {
        qWarning() << __func__ << " m_isG28 = " << m_sendG28Status;
        return false;
    }
    if (m_saveConfig) {
        qWarning() << __func__ << " m_isSaveConfig = " << m_saveConfig;
        return false;
    }
    sendGcodeCmd("", true, API_TYPE_3, false, false);
    return false;
}

// UNPROMOTED: FIRMWAREEXE 0x000bdb28
// UNPROMOTED_SYMBOL: _ZN12SerialObject15setPlatformHeatEi
void SerialObject::setPlatformHeat(int temp)
{
    if (MainWindow::instMainWindow->getBedRealTemp() < -10.0f) {
        qDebug() << "../source/serial/SerialObject.cpp" << __func__ << " nozzle temp < -10";
        sendGcodeCmd("M140 S0", false, API_TYPE_0, false, false);
        return;
    }
    if (m_flagB0) {
        m_b156 = false;
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M140 S" + QString::number(temp), false, API_TYPE_0, false, false);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000bd6d4
// UNPROMOTED_SYMBOL: _ZN12SerialObject18setRightNozzleTempEi
void SerialObject::setRightNozzleTemp(int temp)
{
    if (MainWindow::instMainWindow->getNozzleRightRealTemp() < -10.0f) {
        qDebug() << "../source/serial/SerialObject.cpp" << __func__ << " nozzle temp < -10";
        sendGcodeCmd("M104 S0 T0", false, API_TYPE_0, false, false);
        return;
    }
    if (m_flagB0) {
        m_b155 = false;
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T0", false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T0", false, API_TYPE_0, false, false);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000b93f0
// UNPROMOTED_SYMBOL: _ZN12SerialObject9startM105Ev
void SerialObject::startM105()
{
    pthread_attr_t attr;
    size_t stacksize;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&m_realPthread, &attr, pthreadM105, this) != 0) {
        qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/serial/SerialObject.cpp" << __func__ << "pthread size: " << stacksize;
    pthread_detach(m_realPthread);
}

// UNPROMOTED: FIRMWAREEXE 0x000b9080
// UNPROMOTED_SYMBOL: _ZN12SerialObject10serialOpenERK7QString
ClientAPI *SerialObject::serialOpen(const QString &dev)
{
#line 456 "../source/serial/SerialObject.cpp"
    qCritical() << "../source/serial/SerialObject.cpp" << __func__ << " " << __LINE__ << "new a serial device";
#line 256 "src/firmwareexe/serial_object_w23.cpp"
    Serial *serial = new Serial(dev.toStdString(), "~", "\n");
    if (serial->open() < 0) {
        delete serial;
        return 0;
    }
    return serial;
}
