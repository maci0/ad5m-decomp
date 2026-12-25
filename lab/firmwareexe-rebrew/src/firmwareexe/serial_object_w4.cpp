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
static const char *__attribute__((used)) s_serial_object_w4_rodata_anchor() { return __func__; }

enum APIType { APIType_Default = 0 };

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
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
};
} // namespace ffsdk

class FanRunInfo {
public:
    bool b0;
    bool b1;
    bool chamberFan;
    bool b3;
    bool light;
    bool b5;
    bool b6;
    bool b7;
    bool b8;
    bool b9;
    bool tvocFanOn;
    bool b11;
    ffsdk::Mutex m_mutex;
    FanRunInfo();
    ~FanRunInfo();
    FanRunInfo *getFanInfo();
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
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

template <>
inline FanRunInfo *Singleton<FanRunInfo>::instance()
{
    if (!Singleton<FanRunInfo>::m_instance) {
        MutexLocker locker(&Singleton<FanRunInfo>::m_mutex);
        if (!Singleton<FanRunInfo>::m_instance) {
            Singleton<FanRunInfo>::m_instance.reset(new FanRunInfo());
        }
    }
    return Singleton<FanRunInfo>::m_instance.get();
}
} // namespace ffsdk

class ClientAPI : public QObject {
public:
    ClientAPI();
    virtual ~ClientAPI();
    int clientOpen();
    void clientClose();
    uint8_t pad[24];
};

struct PrintContinueConfig {
    QString status;          // +0x00 (+0xb4)
    QString file;            // +0x04 (+0xb8)
    QString s1;              // +0x08 (+0xbc)
    QString s2;              // +0x0c (+0xc0)
    int i0;                  // +0x10 (+0xc4)
    int i1;                  // +0x14 (+0xc8)
    int i2;                  // +0x18 (+0xcc)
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

struct RecoveryPrintInfo {
    int i0;                  // +0x00 (+0x158)
    QString s4;              // +0x04 (+0x15c)
    QString s8;              // +0x08 (+0x160)
    QString sc;              // +0x0c (+0x164)
    QString s10;             // +0x10 (+0x168)
    QString s14;             // +0x14 (+0x16c)
    QString s18;             // +0x18 (+0x170)
    ~RecoveryPrintInfo();
};

struct VirtualSdcardInfo {
    bool b0;                 // +0x00
    bool b1;                 // +0x01
    uint8_t pad_02[2];       // +0x02..0x04
    std::string name;        // +0x04
    float f8;                // +0x08
    int i12;                 // +0x0c
    int i16;                 // +0x10
};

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
    RecoveryPrintInfo m_recInfo;    // +0x158 (28B -> +0x174)
    bool m_flagSpeed;               // +0x174
    bool m_flagZ;                   // +0x175
    bool m_pad176;                  // +0x176
    bool m_flagRightCoolFan;        // +0x177
    bool m_flagChamberFan;          // +0x178
    bool m_b179;                    // +0x179
    uint8_t pad17a[2];              // +0x17a
    QString m_str17c;               // +0x17c
    QString m_str180;               // +0x180
    QString m_str184;               // +0x184
    QString m_str188;               // +0x188
    QString m_str18c;               // +0x18c
    QString m_str190;               // +0x190
    bool m_b194;                    // +0x194
    uint8_t pad195[3];              // +0x195
    int m_nozzleRightRealTemp;      // +0x198
    int m_nozzleRightTargetTemp;    // +0x19c
    int m_bedRealTemp;              // +0x1a0
    int m_bedTargetTemp;            // +0x1a4
    int m_weightValue;              // +0x1a8
    int m_tvocValue;                // +0x1ac
    bool m_homedStatus;             // +0x1b0
    uint8_t pad1b1[3];              // +0x1b1
    VirtualSdcardInfo m_vsInfo;     // +0x1b4 (20B)
    QMutex m_vsMutex;               // +0x1c8
    float m_f1cc;                   // +0x1cc
    float m_f1d0;                   // +0x1d0
    bool m_b1d4;                    // +0x1d4
    uint8_t pad1d5[3];              // +0x1d5
    int m_i1d8;                     // +0x1d8
    int m_i1dc;                     // +0x1dc
    float m_layerHeight;            // +0x1e0

    SerialObject();
    virtual ~SerialObject();

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void setRightNozzleTemp(int temp);
    void setPlatformHeat(int temp);
    void serialPrint(QString cmd, bool flag);

    void clearRecoveryExcludeObjects();
    void initPrinterFan();
    void setLeftNozzleTemp(int temp);
    void resumePrintPreHeating();
    void pauseBuild();
    void setLayerHeight(float val);
    void connectRecv();
    void printNow();
};

static_assert(sizeof(SerialObject) == 0x1e4, "SerialObject size mismatch");

// ADDRESS: FIRMWAREEXE 0x000b7eb0
// SYMBOL: _ZN12SerialObject27clearRecoveryExcludeObjectsEv
void SerialObject::clearRecoveryExcludeObjects()
{
    QMutexLocker locker(&m_powerCfgMutex);
    m_powerStr = "";
    m_powerCfg.excludeObjects = "";
}

// ADDRESS: FIRMWAREEXE 0x000bb17c
// SYMBOL: _ZN12SerialObject14initPrinterFanEv
void SerialObject::initPrinterFan()
{
    sendGcodeCmd("M106 S0 T0", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, APIType_Default, false, false);
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b0 = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b1 = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = false;
    ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->b3 = false;
}

// ADDRESS: FIRMWAREEXE 0x000bb4e8
// SYMBOL: _ZN12SerialObject17setLeftNozzleTempEi
void SerialObject::setLeftNozzleTemp(int temp)
{
    if (m_flagB0) {
        m_flag154 = false;
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, APIType_Default, false, false);
    } else {
        QString str;
        sendGcodeCmd("M104 S" + QString::number(temp) + " T1", false, APIType_Default, false, false);
    }
}

// ADDRESS: FIRMWAREEXE 0x000bde10
// SYMBOL: _ZN12SerialObject21resumePrintPreHeatingEv
void SerialObject::resumePrintPreHeating()
{
    if (m_powerCfg.i4 > 10) {
        setRightNozzleTemp(m_powerCfg.i4);
    } else {
        setRightNozzleTemp(m_printFileTemperature);
    }
    setPlatformHeat(m_powerCfg.i5);
    {
        QString str;
        sendGcodeCmd("M106 S" + QString::number(m_powerCfg.coolRightFan.toFloat() * 255.0f) + " T0", true, APIType_Default, false, false);
    }
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + m_powerCfg.chamberFan, true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x000c1eac
// SYMBOL: _ZN12SerialObject10pauseBuildEv
void SerialObject::pauseBuild()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    m_buildPaused = true;
}

// ADDRESS: FIRMWAREEXE 0x000c2048
// SYMBOL: _ZN12SerialObject14setLayerHeightEf
void SerialObject::setLayerHeight(float val)
{
    qDebug() << __FUNCTION__ << "height: " << val;
    m_layerHeight = val;
}

// ADDRESS: FIRMWAREEXE 0x000c21f8
// SYMBOL: _ZN12SerialObject11connectRecvEv
void SerialObject::connectRecv()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    connect(m_clientApi, "2sig_bedMesh(QString)", this, "1slot_bedMeshInfo(QString)");
    connect(this, "2sigApiResponse(QString)", this, "1doApiResponse(QString)");
    connect(this, "2sigQueryResponse(QString)", this, "1doQueryResponse(QString)");
    connect(this, "2sigDelayCmd(QString)", this, "1doDelayCmd(QString)");
}

// ADDRESS: FIRMWAREEXE 0x000c8ce8
// SYMBOL: _ZN12SerialObject8printNowEv
void SerialObject::printNow()
{
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    serialPrint(m_printFile, m_printFlag);
}

// ADDRESS: FIRMWAREEXE 0x000c8ec0
// SYMBOL: _Z12printPthreadPv
void *printPthread(void *arg)
{
    SerialObject *obj = (SerialObject *)arg;
    qDebug() << "../source/serial/SerialObject.cpp" << __FUNCTION__;
    obj->printNow();
    return NULL;
}

// ADDRESS: FIRMWAREEXE 0x000cc87c
// SYMBOL: _ZN17RecoveryPrintInfoD2Ev
RecoveryPrintInfo::~RecoveryPrintInfo() {}
