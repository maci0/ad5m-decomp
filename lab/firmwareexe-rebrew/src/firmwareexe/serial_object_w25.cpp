#include <pthread.h>
#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include <fstream>
#include <string>

static const char *__attribute__((used)) s_serial_object_w25_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0,
    API_TYPE_3 = 3
};

struct FanInfo {
    bool coolLeftFan;  // +0x00
    bool coolRightFan; // +0x01
    bool chamberFan;   // +0x02
    bool clearFan;     // +0x03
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

void *printPthread(void *arg);
QString ParseXYZEFField(QString cmd, QString field);

struct GXFileHeader {
    uint8_t pad00[0x18];
    int gcodeStart; // +0x18
    uint8_t pad1c[0x3c - 0x1c];
};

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

class SerialObject : public QObject {
public:
    QMutex m_recoveryMutex;         // +0x08
    QStringList m_list0c;           // +0x0c
    QStringList m_list10;           // +0x10
    bool m_b14;                     // +0x14
    bool m_b15;                     // +0x15
    bool m_b16;                     // +0x16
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
    void *m_clientApi;              // +0x6c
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
    int m_i158;                     // +0x158
    QString m_s15c;                 // +0x15c
    QString m_s160;                 // +0x160
    QString m_s164;                 // +0x164
    QString m_s168;                 // +0x168
    QString m_s16c;                 // +0x16c
    uint8_t pad170[4];              // +0x170
    bool m_b174;                    // +0x174
    bool m_b175;                    // +0x175
    bool m_b176;                    // +0x176
    bool m_b177;                    // +0x177
    bool m_b178;                    // +0x178
    bool m_b179;                    // +0x179
    uint8_t pad17a[2];              // +0x17a
    QString m_s17c;                 // +0x17c
    QString m_s180;                 // +0x180
    QString m_s184;                 // +0x184
    QString m_s188;                 // +0x188
    QString m_s18c;                 // +0x18c
    QString m_s190;                 // +0x190
    uint8_t pad194[0x1cc - 0x194];  // +0x194
    float m_f1cc;                   // +0x1cc
    float m_f1d0;                   // +0x1d0
    bool m_b1d4;                    // +0x1d4
    uint8_t pad1d5[3];              // +0x1d5
    int m_i1d8;                     // +0x1d8
    int m_i1dc;                     // +0x1dc
    uint8_t pad1e0[4];              // +0x1e0

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void initPrinterFan();
    void loadPowerCfgFile();
    void powerSavingParamClear();

    void coolLeftFanValue(float value);
    void chamberFanValue(float value);
    void clearFanValue(float value);

    void setCoolRightFanValue(float value)
    {
        m_coolRightFanMutex.lock();
        m_coolRightFanValue = value;
        m_coolRightFanMutex.unlock();
    }

    void startPrintPthread(QString file, bool printFlag, bool isLevelBeforePrint, int i50);
    void closePrintFan(QString cmd);
    void initPrint(bool isRecovery);
    void testReadPrint(QString fileName, bool flag);
};

// ADDRESS: FIRMWAREEXE 0x000b96e4
// SYMBOL: _ZN12SerialObject17startPrintPthreadE7QStringbbi
void SerialObject::startPrintPthread(QString file, bool printFlag, bool isLevelBeforePrint, int i50)
{
    m_printFile = file;
    m_printFlag = printFlag;
    m_isLevelBeforePrint = isLevelBeforePrint;
    m_i50 = i50;
    qDebug() << __func__ << "recovery status: " << m_printFlag;
    qDebug() << __func__ << "recovery status m_isLevelBeforePrint: " << m_isLevelBeforePrint;
    pthread_attr_t attr;
    size_t stacksize;
    pthread_t tid;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x800000);
    if (pthread_create(&tid, &attr, printPthread, this) != 0) {
        qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "create pthread error";
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// UNPROMOTED: FIRMWAREEXE 0x000c12d0
// UNPROMOTED_SYMBOL: _ZN12SerialObject13closePrintFanE7QString
void SerialObject::closePrintFan(QString cmd)
{
    qDebug() << __func__ << " M107";
    int p = 0;
    if (cmd.contains("T")) {
        p = ParseXYZEFField(cmd, "T").trimmed().toInt();
    }
    if (cmd.contains("P")) {
        p = ParseXYZEFField(cmd, "P").trimmed().toInt();
    }
    if (p == 1) {
        if (!m_coolLeftFanEnabled) {
            coolLeftFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = false;
            m_powerCfg.coolLeftFan = QString::fromAscii("0.0");
        }
    } else if (p <= 0) {
        if (p == 0 && !m_coolRightFanEnabled) {
            setCoolRightFanValue(0.0f);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = false;
            m_powerCfg.coolRightFan = QString::fromAscii("0.0");
        }
    } else if (p == 101) {
        if (!m_chamberFanEnabled) {
            chamberFanValue(0.0f);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0.0", true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
            m_powerCfg.chamberFan = QString::fromAscii("0.0");
        }
    } else if (p == 102) {
        if (!m_clearFanEnabled) {
            clearFanValue(0.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = false;
            m_powerCfg.clearFan = QString::fromAscii("0.0");
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000bcf2c
// UNPROMOTED_SYMBOL: _ZN12SerialObject9initPrintEb
void SerialObject::initPrint(bool isRecovery)
{
    qDebug() << "../source/serial/SerialObject.cpp" << __func__;
    m_f1d0 = -1.0f;
    m_f1cc = -1.0f;
    m_i90 = 0;
    m_b1d4 = false;
    m_i1dc = 0;
    m_i1d8 = 0;
    m_printFileTemperature = 0;
    m_stopBuild = false;
    m_buildPaused = false;
    m_hostHappendError = false;
    m_printingMutex.lock();
    m_isPrinting = false;
    m_printingMutex.unlock();
    m_i130 = 0;
    m_i128 = 0;
    m_i134 = 0;
    m_i12c = 0;
    m_flagB0 = false;
    m_i144 = 0;
    m_i148 = 0;
    m_i14c = 0;
    m_i150 = 0;
    m_flag154 = false;
    m_b155 = false;
    m_b156 = false;
    m_b157 = false;
    m_chamberFanEnabled = false;
    m_coolLeftFanEnabled = false;
    m_coolRightFanEnabled = false;
    m_clearFanEnabled = false;
    m_i158 = 0;
    m_s168 = "0.0";
    m_s15c = "0.0";
    m_s160 = "0.0";
    m_s164 = "0.0";
    m_s16c = "0.0";
    m_b174 = false;
    m_b175 = false;
    m_b176 = false;
    m_b177 = false;
    m_b178 = false;
    m_b179 = false;
    m_s17c = "";
    m_s180 = "";
    m_s184 = "";
    m_s188 = "";
    m_s18c = "";
    m_s190 = "";
    m_fa4 = 0.0f;
    m_fa0 = 0.0f;
    m_f94 = 0.0f;
    m_f98 = 0.0f;
    m_f9c = 0.0f;
    m_ia8 = 0;
    initPrinterFan();
    m_filamentLenMutex.lock();
    m_currentPrintFilamentLength = 0.0f;
    m_filamentLenMutex.unlock();
    sendGcodeCmd("CLEAR_PAUSE", true, API_TYPE_0, false, false);
    if (isRecovery) {
        loadPowerCfgFile();
        qDebug() << "power.position: " << m_powerCfg.s1;
        qDebug() << "power.position2: " << m_powerCfg.s2;
    } else {
        powerSavingParamClear();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000b9ad4
// UNPROMOTED_SYMBOL: _ZN12SerialObject13testReadPrintE7QStringb
void SerialObject::testReadPrint(QString fileName, bool)
{
    QFileInfo fileInfo(fileName);
    std::ifstream ifs;
    std::string line;
    m_b14 = false;
    m_list0c.clear();
    m_b16 = false;
    m_b15 = false;
    if (fileInfo.suffix() == "gx") {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
        if (ifs) {
            GXFileHeader header;
            ifs.read(reinterpret_cast<char *>(&header), sizeof(header));
            ifs.close();
            ifs.open(fileName.toStdString().c_str(), std::ios::in);
            if (ifs) {
                ifs.seekg(header.gcodeStart, std::ios::beg);
            }
        }
    } else {
        ifs.open(fileName.toStdString(), std::ios::in | std::ios::binary);
    }
    while (std::getline(ifs, line)) {
        m_list0c.append(QString::fromStdString(line).trimmed());
        if (m_list0c.size() == 400) {
            m_b14 = true;
            qDebug() << __func__ << " length = 400";
            while (!m_b16) {
                usleep(1000);
            }
            m_list0c.clear();
            m_b16 = false;
        }
    }
    m_b15 = true;
}
