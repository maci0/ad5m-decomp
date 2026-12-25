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

static const char *__attribute__((used)) s_serial_object_w29_rodata_anchor() { return __func__; }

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

class CPowerSavingModeFile {
public:
    void getPowerSavingMode(PrintContinueConfig &cfg);
    void setPowerSavingMode(PrintContinueConfig cfg);
};

CPowerSavingModeFile *PowerSavingModeFile();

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
    float m_f90;                    // +0x90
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
    void checkResponseError(QString response);
    void bedMeshInfo(QString info);
    void doApiResponse(QString response);

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    float getTvocValue();
    float getWeightValue();
    QString getTemperatureStr();

    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
    QString getRecoveryExcludeObjects();
    void setRecoveryExcludeObjects(const QString &excludeObjects);

    void coolRightFanValue(float value);
    void coolLeftFanValue(float value);
    void chamberFanValue(float value);
    void clearFanValue(float value);
    void openPrintFan(QString cmd);
};

// UNPROMOTED: FIRMWAREEXE 0x000b76e4 (346 B) - NEAR_MATCHING 286/346 B (exact size, r5/r6 swapped between isNozzle and locker)
// UNPROMOTED_SYMBOL: _ZN12SerialObject21waitArriveTemperatureEbbb
bool SerialObject::waitArriveTemperature(bool b0, bool isNozzle, bool isBed)
{
    (void)b0;
    QMutexLocker locker(&m_waitTempMutex);
    bool ret = false;
    if (isNozzle && !isBed) {
        float real = getNozzleRightRealTemp();
        int target = (int)getNozzleRightTargetTemp();
        if (target == 0) {
            return false;
        }
        if (target < 30) {
            return true;
        }
        int diff = (int)real - target;
        if (diff >= -2 && diff <= 5) {
            ret = true;
        }
    } else if (!isNozzle && isBed) {
        float real = getBedRealTemp();
        int target = (int)getBedTargetTemp();
        if (target < 10) {
            return true;
        }
        int diff = (int)real - target;
        if (diff >= -2 && diff <= 5) {
            ret = true;
        }
    } else if (isNozzle && isBed) {
        float nReal = getNozzleRightRealTemp();
        int nTarget = (int)getNozzleRightTargetTemp();
        float bReal = getBedRealTemp();
        int bTarget = (int)getBedTargetTemp();
        bool nOk = false;
        if (nTarget != 0) {
            if (nTarget < 30) {
                nOk = true;
            } else {
                int diff = (int)nReal - nTarget;
                nOk = (diff >= -2 && diff <= 5);
            }
        }
        bool bOk = false;
        if (bTarget < 10) {
            bOk = true;
        } else {
            int diff = (int)bReal - bTarget;
            bOk = (diff >= -2 && diff <= 5);
        }
        ret = nOk && bOk;
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x000b7c54
// SYMBOL: _ZN12SerialObject25getRecoveryExcludeObjectsEv
QString SerialObject::getRecoveryExcludeObjects()
{
    QMutexLocker locker(&m_powerCfgMutex);
    PrintContinueConfig cfg;
    PowerSavingModeFile()->getPowerSavingMode(cfg);
    return cfg.excludeObjects;
}

// UNPROMOTED: FIRMWAREEXE 0x000bef98 (1604 B) - SIZE_MISMATCH 474/1604 B (554 vs 554 insns, 1596 B / -8 B, 45 vs 46 QStringD1Ev) with --param large-unit-insns=0 --param inline-unit-growth=3
// UNPROMOTED_SYMBOL: _ZN12SerialObject13doApiResponseE7QString
void SerialObject::doApiResponse(QString response)
{
    checkResponseError(response);
    QString line = response;
    if (line.contains("check_level_pin")) {
        if (line.contains("PRESSED")) {
            m_b7b = true;
        }
    } else if (line.contains("probe at") && line.contains("z=")) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for x axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Calculating the best", Qt::CaseInsensitive) &&
               line.contains("for y axis", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Recommended", Qt::CaseInsensitive)) {
        bedMeshInfo(line);
    } else if (line.contains("Done printing file")) {
        m_b18 = true;
    }

    if (line.contains("B:") && line.contains("T0:") && line.contains("V:")) {
        bedMeshInfo(line);
        m_str1c = line;
    } else {
        m_str1c = "";
    }

    if (m_b17 && line.contains("action:paused")) {
        m_b17 = false;
    }
    if (m_stopBuild && line.contains("action:cancel")) {
        m_b73 = true;
    }

    m_printingMutex.lock();
    bool isPrinting = m_isPrinting;
    m_printingMutex.unlock();

    if (isPrinting && m_f90 >= 0.4) {
        if (line.contains("timeout during homing")) {
            qCritical() << "../source/serial/SerialObject.cpp" << __func__ << "timeout during homing";
            m_sendG28Status = true;
            sendGcodeCmd("G28", true, API_TYPE_0, false, false);
            sendGcodeCmd("M400", true, API_TYPE_0, false, false);
            m_sendG28Status = false;
            m_b18 = true;
        } else if (line.contains("!! No trigger")) {
            m_b18 = true;
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000c0a44 (2186 B) - SIZE_MISMATCH 198/2190 B (764 vs 760 insns, +4 B, 52 vs 54 QStringD1Ev) with --param large-function-insns=100 --param large-function-growth=20
// UNPROMOTED_SYMBOL: _ZN12SerialObject12openPrintFanE7QString
void SerialObject::openPrintFan(QString cmd)
{
    int s = 255;
    if (cmd.contains("S")) {
        s = ParseXYZEFField(cmd, "S").trimmed().toInt();
    }
    int index = 0;
    if (cmd.contains("T")) {
        index = ParseXYZEFField(cmd, "T").trimmed().toInt();
    }
    if (cmd.contains("P")) {
        index = ParseXYZEFField(cmd, "P").trimmed().toInt();
    }
    qDebug() << __func__ << "S:" << s << "Index:" << index;
    if (index == 0) {
        if (!m_coolRightFanEnabled) {
            float val = QString().number((float)s / 255.0f, 'f', 2).toFloat();
            coolRightFanValue(val);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolRightFan = true;
            m_powerCfg.coolRightFan = QString().number((float)s / 255.0f, 'f', 2);
        }
    } else if (index == 1) {
        if (!m_coolLeftFanEnabled) {
            float val = QString().number((float)s / 255.0f, 'f', 2).toFloat();
            coolLeftFanValue(val);
            sendGcodeCmd(cmd, true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->coolLeftFan = true;
            m_powerCfg.coolLeftFan = QString().number((float)s / 255.0f, 'f', 2);
        }
    } else if (index == 2) {
        if (!m_chamberFanEnabled) {
            float val = QString().number((float)s / 255.0f, 'f', 2).toFloat();
            chamberFanValue(val);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number((float)s / 255.0f, 'f', 2), true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            m_powerCfg.chamberFan = QString().number((float)s / 255.0f, 'f', 2);
        }
    } else if (index == 101) {
        if (!m_chamberFanEnabled) {
            float val = QString().number((float)s / 255.0f, 'f', 2).toFloat();
            chamberFanValue(val);
            sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=" + QString().number((float)s / 255.0f, 'f', 2), true, API_TYPE_0, false, false);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->chamberFan = true;
            m_powerCfg.chamberFan = QString().number((float)s / 255.0f, 'f', 2);
        }
    } else if (index == 102) {
        if (!m_clearFanEnabled) {
            clearFanValue(100.0f);
            ffsdk::Singleton<FanRunInfo>::instance()->getFanInfo()->clearFan = true;
            m_powerCfg.clearFan = "1.0";
        }
    }
}
