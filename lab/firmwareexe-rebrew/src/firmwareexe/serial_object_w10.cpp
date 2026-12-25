#include <stdint.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_serial_object_w10_rodata_anchor() { return __func__; }

enum APIType {
    API_TYPE_0 = 0
};

class ClientAPI;

void deleteLevelPrintData();

class SerialObject : public QObject {
public:
    static QString m_dev;

    uint8_t pad08[0x30 - 0x08];
    QMutex m_waitTempMutex;         // +0x30
    uint8_t pad34[0x5c - 0x34];
    bool m_isRecovery;              // +0x5c
    bool m_isLevelBeforePrint;      // +0x5d
    uint8_t pad5e[0x6c - 0x5e];
    ClientAPI *m_clientApi;         // +0x6c
    uint8_t pad70[0x7b - 0x70];
    bool m_isLevelPinTriggered;     // +0x7b
    uint8_t pad7c[0x1e4 - 0x7c];

    SerialObject();
    ~SerialObject();

    static SerialObject *getInstance(const QString &dev, int type);
    static ClientAPI *clientOpen();

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();

    QString sendGcodeCmd(QString cmd, bool b1 = true, APIType type = API_TYPE_0, bool b2 = false, bool b3 = false);
    void deletePrinterData();
    bool checkLevelPinStatus();

    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
};

static uint32_t s_bss_pad[5];
static uint32_t *__attribute__((used)) s_bss_anchor() { return s_bss_pad; }
QString SerialObject::m_dev;

// ADDRESS: FIRMWAREEXE 0x000b8d60
// SYMBOL: _ZN12SerialObject11getInstanceERK7QStringi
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

// ADDRESS: FIRMWAREEXE 0x000c23f4
// SYMBOL: _ZN12SerialObject17deletePrinterDataEv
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

// UNPROMOTED: SerialObject::waitArriveTemperature 0x000b76e4 (346 B) - best 286/346 B (plain BASE, no -DQT_NO_EXCEPTIONS)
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
