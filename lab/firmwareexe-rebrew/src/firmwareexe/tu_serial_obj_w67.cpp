#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <memory>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_serial_obj_w67_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_3 = 3
};

struct FanInfo {
    bool leftFan;    // +0x0
    bool rightFan;   // +0x1
    bool chamberFan; // +0x2
    bool clearFan;   // +0x3
    bool b4;         // +0x4
    bool b5;         // +0x5
};

class FanRunInfo {
public:
    FanInfo *getFanInfo();
};

class ConfigData {
public:
    void setInternalFilter(bool val);
    void setExternalFilter(bool val);
};

class ConfigFile {
public:
    ConfigData *configFile();
};

ConfigFile *getConfigFile();

namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance();
};
}

class MainWindow {
public:
    static MainWindow *instMainWindow;
    float getNozzleRightRealTemp();
    float getBedRealTemp();
    QString getErrorCode();
    void setErrorCode(QString code);
};

class ClientAPI : public QObject {
public:
    ClientAPI();
    virtual ~ClientAPI();
    int clientOpen();
    void clientClose();
    uint8_t pad[24];
};

class Serial {
public:
    Serial(const std::string &port, const std::string &frameEnd, const std::string &lineEnd);
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Serial();
    int open();
    unsigned char pad04[0xac - 0x04];
};

QString ParseXYZEFField(QString cmd, QString field);
void *pthreadM105(void *arg);
void deleteLevelPrintData();

class SerialObject : public QObject {
public:
    static QString m_dev;

    QMutex m_recoveryMutex;     // +0x08
    QStringList m_list0c;       // +0x0c
    QStringList m_list10;       // +0x10
    unsigned char pad14[0x30 - 0x14];
    QMutex m_waitTempMutex;     // +0x30
    QMutex m_e0Mutex;           // +0x34 (shared/aliased in context)
    QMutex m_powerCfgMutex;     // +0x38
    QMutex m_mutex3C;           // +0x3c
    QMutex m_mutex40;           // +0x40
    unsigned char pad44[0x54 - 0x44];
    int m_i54;                  // +0x54
    unsigned char pad58[0x5c - 0x58];
    bool m_isRecovery;          // +0x5c
    bool m_isLevelBeforePrint;  // +0x5d
    unsigned char pad5e[0x60 - 0x5e];
    pthread_t m_realPthread;    // +0x60
    unsigned char pad64[0x6c - 0x64];
    ClientAPI *m_clientApi;     // +0x6c
    bool m_b70;                 // +0x70
    bool m_b71;                 // +0x71
    bool m_b72;                 // +0x72
    unsigned char pad73[0x74 - 0x73];
    bool m_sendG28Status;       // +0x74
    bool m_saveConfig;          // +0x75
    unsigned char pad76[0x77 - 0x76];
    bool m_b77;                 // +0x77
    unsigned char pad78[0x79 - 0x78];
    bool m_isE0Filament;        // +0x79
    unsigned char pad7a[0x7b - 0x7a];
    bool m_b7b;                 // +0x7b
    bool m_b7c;                 // +0x7c
    bool m_b7d;                 // +0x7d
    bool m_b7e;                 // +0x7e
    bool m_b7f;                 // +0x7f
    int m_i80;                  // +0x80
    QMutex m_mutex84;           // +0x84
    unsigned char pad88[0x90 - 0x88];
    int m_i90;                  // +0x90
    int m_i94;                  // +0x94
    int m_i98;                  // +0x98
    int m_i9c;                  // +0x9c
    int m_ia0;                  // +0xa0
    int m_ia4;                  // +0xa4
    int m_ia8;                  // +0xa8
    unsigned char padAC[0xb0 - 0xac];
    bool m_flagB0;              // +0xb0
    unsigned char padB1[0xb4 - 0xb1];
    QString m_ps_state;         // +0xb4
    QString m_ps_file;          // +0xb8
    QString m_ps_file1;         // +0xbc (power.position)
    QString m_ps_file2;         // +0xc0 (power.position2)
    int m_ps_c4;                // +0xc4
    float m_ps_c8;              // +0xc8
    float m_ps_cc;              // +0xcc
    int m_ps_speed;             // +0xd0
    int m_ps_d4;                // +0xd4
    int m_ps_d8;                // +0xd8
    int m_ps_dc;                // +0xdc
    int m_ps_e0;                // +0xe0
    int m_ps_e4;                // +0xe4
    uint32_t pad_e8;            // +0xe8
    QString m_ps_x;             // +0xec
    QString m_ps_y;             // +0xf0
    QString m_ps_z;             // +0xf4
    QString m_ps_e;             // +0xf8
    QString m_ps_fc;            // +0xfc
    int m_ps_100;               // +0x100
    QString m_ps_104;           // +0x104
    QString m_ps_108;           // +0x108
    QString m_ps_m82;           // +0x10c
    QString m_ps_110;           // +0x110
    int m_ps_114;               // +0x114
    int m_ps_118;               // +0x118
    QString m_powerStr;         // +0x11c
    QString m_excludeObjects;   // +0x120
    int m_i124;                 // +0x124
    int m_i128;                 // +0x128
    int m_i12c;                 // +0x12c
    int m_i130;                 // +0x130
    int m_i134;                 // +0x134
    int m_i138;                 // +0x138
    int m_printFileTemperature; // +0x13c
    int m_i140;                 // +0x140
    int m_i144;                 // +0x144
    int m_i148;                 // +0x148
    int m_i14c;                 // +0x14c
    int m_i150;                 // +0x150
    bool m_b154;                // +0x154
    bool m_b155;                // +0x155
    bool m_b156;                // +0x156
    bool m_b157;                // +0x157
    int m_i158;                 // +0x158
    QString m_str15c;           // +0x15c
    QString m_str160;           // +0x160
    QString m_str164;           // +0x164
    QString m_str168;           // +0x168
    QString m_str16c;           // +0x16c
    unsigned char pad170[0x174 - 0x170];
    bool m_b174;                // +0x174
    bool m_b175;                // +0x175
    bool m_b176;                // +0x176
    bool m_b177;                // +0x177
    bool m_b178;                // +0x178
    bool m_b179;                // +0x179
    unsigned char pad17A[0x17c - 0x17a];
    QString m_str17c;           // +0x17c
    QString m_str180;           // +0x180
    QString m_str184;           // +0x184
    QString m_str188;           // +0x188
    QString m_str18c;           // +0x18c
    QString m_str190;           // +0x190
    unsigned char pad194[0x1a0 - 0x194];
    bool m_buildPaused;         // +0x1a0
    unsigned char pad1a1[0x1c8 - 0x1a1];
    float m_layerHeight;        // +0x1c8
    float m_f1cc;               // +0x1cc
    float m_f1d0;               // +0x1d0
    bool m_b1d4;                // +0x1d4
    unsigned char pad1D5[0x1d8 - 0x1d5];
    int m_i1d8;                 // +0x1d8
    int m_i1dc;                 // +0x1dc
    unsigned char pad1E0[0x1e4 - 0x1e0];

    SerialObject();
    ~SerialObject();
    static SerialObject *getInstance(const QString &dev, int type);
    static ClientAPI *clientOpen();

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void coolLeftFanValue(float val);
    void chamberFanValue(float val);
    void clearFanValue(float val);
    void setE0Filament(bool flag);
    void clearRecoveryExcludeObjects();
    void loadPowerCfgFile();
    void savePowerCfgFile();
    void powerSavingParamClear();
    void initPrinterFan();
    void setLeftNozzleTemp(int temp);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void openExternalLoopFan();
    void openInternalLoopFan();
    void closeLoopFan();
    void resumePrintPreHeating();
    void serialClose();
    void pauseBuild();
    void resumeBuild();
    void setLayerHeight(float val);
    void connectRecv();
    void deletePrinterData();
    bool waitArriveTemperature(bool wait, bool checkNozzle, bool checkBed);
    Serial *serialOpen(const QString &port);
    void startM105();
    bool checkLevelPinStatus();
    void initPrint(bool isResume);
    bool hostHeartCheckTemperature();
    void closePrintFan(QString cmd);
};

static_assert(sizeof(SerialObject) == 0x1e4, "SerialObject size mismatch");

QString SerialObject::m_dev;

// CONTEXT-ONLY: 0x000b5868 (matched in serial_object_w5.cpp)
void SerialObject::setE0Filament(bool flag)
{
    m_e0Mutex.lock();
    m_isE0Filament = flag;
    QString err = MainWindow::instMainWindow->getErrorCode();
    if (flag) {
        if (err == "E0113") {
            MainWindow::instMainWindow->setErrorCode("");
        }
    } else {
        if (err == "") {
            MainWindow::instMainWindow->setErrorCode("E0113");
        }
    }
    m_e0Mutex.unlock();
}

// UNPROMOTED: FIRMWAREEXE 0x000b76e4
// UNPROMOTED_SYMBOL: _ZN12SerialObject21waitArriveTemperatureEbbb
bool SerialObject::waitArriveTemperature(bool wait, bool checkNozzle, bool checkBed)
{
    (void)wait;
    QMutexLocker locker(&m_waitTempMutex);
    if (checkNozzle && !checkBed) {
        float real = getNozzleRightRealTemp();
        int t = (int)getNozzleRightTargetTemp();
        if (t == 0)
            return false;
        if (t >= 30) {
            int diff = (int)real - t;
            return (diff >= -2 && diff <= 5);
        }
        return true;
    } else if (!checkNozzle && checkBed) {
        float real = getBedRealTemp();
        int t = (int)getBedTargetTemp();
        if (t >= 10) {
            int diff = (int)real - t;
            return (diff >= -2 && diff <= 5);
        }
        return true;
    } else if (checkNozzle && checkBed) {
        float nr = getNozzleRightRealTemp();
        int nt = (int)getNozzleRightTargetTemp();
        float br = getBedRealTemp();
        int bt = (int)getBedTargetTemp();
        bool nOk = false;
        if (nt != 0) {
            if (nt < 30)
                nOk = true;
            else {
                int diff = (int)nr - nt;
                nOk = (diff >= -2 && diff <= 5);
            }
        }
        bool bOk = false;
        if (bt < 10)
            bOk = true;
        else {
            int diff = (int)br - bt;
            bOk = (diff >= -2 && diff <= 5);
        }
        return nOk && bOk;
    }
    return false;
}

// CONTEXT-ONLY: 0x000b7eb0 (matched in serial_object_w4.cpp)
void SerialObject::clearRecoveryExcludeObjects()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerStr = "";
    m_excludeObjects = "";
}

// CONTEXT-ONLY: 0x000b7fbc (matched in serial_object_w8.cpp)
void SerialObject::powerSavingParamClear()
{
    loadPowerCfgFile();
    m_ps_state = "OFF";
    m_ps_file = "";
    m_ps_file1 = "";
    m_ps_file2 = "";
    m_ps_speed = 100;
    m_ps_c8 = 0.0f;
    m_ps_cc = 0.0f;
    m_ps_d4 = 0;
    m_ps_d8 = 0;
    m_ps_e0 = 0;
    m_ps_dc = 0;
    m_ps_e4 = 0;
    m_ps_c4 = 0;
    m_ps_118 = 0;
    m_ps_x = "0.0";
    m_ps_y = "0.0";
    m_ps_z = "0.0";
    m_ps_e = "0.0";
    m_ps_fc = "0.0";
    m_ps_104 = "";
    m_ps_108 = "";
    m_ps_m82 = "M82";
    m_ps_100 = 0;
    m_ps_110 = "OFF";
    m_ps_114 = -1;
    clearRecoveryExcludeObjects();
    savePowerCfgFile();
}

// CONTEXT-ONLY: 0x000b8b74 (matched in serial_object_w5.cpp)
ClientAPI *SerialObject::clientOpen()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__ << "clientApi";
    ClientAPI *api = new ClientAPI();
    if (api->clientOpen() >= 0) {
        return api;
    }
    qDebug() << __FUNCTION__ << "clientApi clientOpen error";
    delete api;
    return NULL;
}

// CONTEXT-ONLY: 0x000b8d60 (matched in serial_object_w10.cpp)
SerialObject *SerialObject::getInstance(const QString &dev, int)
{
    static SerialObject instance;
    static QMutex mutex;
    if (instance.m_clientApi == 0) {
        QMutexLocker locker(&mutex);
        if (instance.m_clientApi == 0) {
            instance.m_clientApi = instance.clientOpen();
            m_dev = dev;
        }
    }
    return &instance;
}

// CONTEXT-ONLY: 0x000b8eb8 (matched in serial_object_w7.cpp)
void SerialObject::serialClose()
{
    qCritical() << "../source/serial/SerialObject.cpp" << __func__;
}

// UNPROMOTED: FIRMWAREEXE 0x000b9080
// UNPROMOTED_SYMBOL: _ZN12SerialObject10serialOpenERK7QString
Serial *SerialObject::serialOpen(const QString &port)
{
    qCritical() << "../source/serial/SerialObject.cpp" << __func__ << " " << 456 << "new a serial device";
    Serial *serial = new Serial(port.toStdString(), "~", "\n");
    if (serial->open() < 0) {
        delete serial;
        return 0;
    }
    return serial;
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

// CONTEXT-ONLY: 0x000bb17c (matched in serial_object_w4.cpp)
void SerialObject::initPrinterFan()
{
    sendGcodeCmd("M106 S0 T0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, API_TYPE_0, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->leftFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->rightFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
}

// CONTEXT-ONLY: 0x000bb4e8 (matched in serial_object_w4.cpp)
void SerialObject::setLeftNozzleTemp(int temp)
{
    if (m_flagB0) {
        m_b154 = false;
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, API_TYPE_0, false, false);
    } else {
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, API_TYPE_0, false, false);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000bb9c0
// UNPROMOTED_SYMBOL: _ZN12SerialObject19checkLevelPinStatusEv
bool SerialObject::checkLevelPinStatus()
{
    sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false);
    for (int i = 0; i < 10; ++i) {
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=0", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("SET_PIN PIN=level_h1 VALUE=1", true, API_TYPE_0, false, false);
        usleep(500000);
        sendGcodeCmd("QUERY_BUTTON button=check_level_pin", true, API_TYPE_0, false, false).trimmed();
        if (m_b7b) {
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=0", true, API_TYPE_0, false, false);
            sendGcodeCmd("SET_PIN PIN=level_clear VALUE=1", true, API_TYPE_0, false, false);
            m_b7b = false;
            return true;
        }
        sleep(1);
    }
    return false;
}

// CONTEXT-ONLY: 0x000bbc28 (matched in serial_object.cpp)
void SerialObject::openExternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=165", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(true);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// CONTEXT-ONLY: 0x000bbdd4 (matched in serial_object.cpp)
void SerialObject::openInternalLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(true);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = true;
}

// CONTEXT-ONLY: 0x000bbf80 (matched in serial_object.cpp)
void SerialObject::closeLoopFan()
{
    sendGcodeCmd("SET_SERVO SERVO=my_servo ANGLE=115", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, API_TYPE_0, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=0", true, API_TYPE_0, false, false);
    getConfigFile()->configFile()->setInternalFilter(false);
    getConfigFile()->configFile()->setExternalFilter(false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b5 = false;
}

// UNPROMOTED: FIRMWAREEXE 0x000bcf2c
// UNPROMOTED_SYMBOL: _ZN12SerialObject9initPrintEb
void SerialObject::initPrint(bool isResume)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __func__;
    m_f1d0 = -1.0f;
    m_f1cc = -1.0f;
    m_i90 = 0;
    m_b1d4 = false;
    m_i1dc = 0;
    m_i1d8 = 0;
    m_i140 = 0;
    m_b71 = false;
    m_b72 = false;
    m_b70 = false;
    m_mutex3C.lock();
    m_b77 = false;
    m_mutex3C.unlock();
    m_i130 = 0;
    m_i128 = 0;
    m_i134 = 0;
    m_i12c = 0;
    m_flagB0 = false;
    m_i144 = 0;
    m_i148 = 0;
    m_i14c = 0;
    m_i150 = 0;
    m_b154 = false;
    m_b155 = false;
    m_b156 = false;
    m_b157 = false;
    m_b7e = false;
    m_b7c = false;
    m_b7d = false;
    m_b7f = false;
    m_i158 = 0;
    m_str168 = "0.0";
    m_str15c = "0.0";
    m_str160 = "0.0";
    m_str164 = "0.0";
    m_str16c = "0.0";
    m_b174 = false;
    m_b175 = false;
    m_b176 = false;
    m_b177 = false;
    m_b178 = false;
    m_b179 = false;
    m_str17c = "";
    m_str180 = "";
    m_str184 = "";
    m_str188 = "";
    m_str18c = "";
    m_str190 = "";
    m_ia4 = 0;
    m_ia0 = 0;
    m_i94 = 0;
    m_i98 = 0;
    m_i9c = 0;
    m_ia8 = 0;
    initPrinterFan();
    m_mutex40.lock();
    m_i54 = 0;
    m_mutex40.unlock();
    sendGcodeCmd("CLEAR_PAUSE", true, API_TYPE_0, false, false);
    if (isResume) {
        loadPowerCfgFile();
        qDebug() << "power.position: " << m_ps_file1;
        qDebug() << "power.position2: " << m_ps_file2;
    } else {
        powerSavingParamClear();
    }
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

// ADDRESS: FIRMWAREEXE 0x000bd6d4
// SYMBOL: _ZN12SerialObject18setRightNozzleTempEi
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

// CONTEXT-ONLY: 0x000bdb28 (matched in ser_platheat_w63.cpp)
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

// CONTEXT-ONLY: 0x000bde10 (matched in serial_object_w4.cpp)
void SerialObject::resumePrintPreHeating()
{
    if (m_ps_c4 > 10) {
        setRightNozzleTemp(m_ps_c4);
    } else {
        setRightNozzleTemp(m_printFileTemperature);
    }
    setPlatformHeat(m_ps_d4);
    {
        QString str;
        sendGcodeCmd("M106 S" + QString::number(m_ps_y.toFloat() * 255.0f) + " T0", true, API_TYPE_0, false, false);
    }
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + m_ps_z, true, API_TYPE_0, false, false);
}

// UNPROMOTED: FIRMWAREEXE 0x000c12d0
// UNPROMOTED_SYMBOL: _ZN12SerialObject13closePrintFanE7QString
void SerialObject::closePrintFan(QString cmd)
{
    qDebug() << __func__ << " M107";
    int t = 0;
    if (cmd.indexOf("T", 0, Qt::CaseSensitive) != -1) {
        t = ParseXYZEFField(cmd, "T").trimmed().toInt(0, 10);
    }
    int p = 0;
    if (cmd.indexOf("P", 0, Qt::CaseSensitive) != -1) {
        p = ParseXYZEFField(cmd, "P").trimmed().toInt(0, 10);
    }
    if (p == 0) {
        if (!m_b7d) {
            m_mutex84.lock();
            m_i80 = 0;
            m_mutex84.unlock();
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->rightFan = false;
            m_ps_y = "0.0";
        }
    } else if (p == 1) {
        if (!m_b7c) {
            coolLeftFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->leftFan = false;
            m_ps_x = "0.0";
        }
    } else if (p == 101) {
        if (!m_b7e) {
            chamberFanValue(0.0f);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0.0", true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            m_ps_z = "0.0";
        }
    } else if (p == 102) {
        if (!m_b7f) {
            clearFanValue(0.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
            m_ps_e = "0.0";
        }
    }
    (void)t;
}

// CONTEXT-ONLY: 0x000c1d10 (matched in serial_object.cpp)
void SerialObject::resumeBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = false;
}

// CONTEXT-ONLY: 0x000c1eac (matched in serial_object_w4.cpp)
void SerialObject::pauseBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = true;
}

// CONTEXT-ONLY: 0x000c2048 (matched in serial_object_w4.cpp)
void SerialObject::setLayerHeight(float val)
{
    qDebug() << __FUNCTION__ << "height: " << val;
    m_layerHeight = val;
}

// CONTEXT-ONLY: 0x000c21f8 (matched in serial_object_w4.cpp)
void SerialObject::connectRecv()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    connect(m_clientApi, "2sig_bedMesh(QString)", this, "1slot_bedMeshInfo(QString)");
    connect(this, "2sigApiResponse(QString)", this, "1doApiResponse(QString)");
    connect(this, "2sigQueryResponse(QString)", this, "1doQueryResponse(QString)");
    connect(this, "2sigDelayCmd(QString)", this, "1doDelayCmd(QString)");
}

// CONTEXT-ONLY: 0x000c23f4 (matched in serial_object_w10.cpp)
void SerialObject::deletePrinterData()
{
    qDebug() << __FUNCTION__ << "m_isRecovery: " << m_isRecovery << "m_isLevelBeforePrint:" << m_isLevelBeforePrint;
    sendGcodeCmd("BED_MESH_PROFILE REMOVE=default", true, API_TYPE_0, false, false);
    if (m_isRecovery && m_isLevelBeforePrint) {
        deleteLevelPrintData();
    }
    QFile file("/opt/config/levelPrint.cfg");
    if (file.exists()) {
        file.remove();
        sync();
    }
}
