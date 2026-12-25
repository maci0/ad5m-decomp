#include <stdint.h>

#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>

static const char *__attribute__((used)) s_serial_object_w9_rodata_anchor() { return __func__; }

class SerialObject : public QObject {
public:
    uint8_t pad08[0x30 - 0x08];
    QMutex m_waitTempMutex;         // +0x30

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();

    bool waitArriveTemperature(bool b0, bool isNozzle, bool isBed);
};

// UNPROMOTED: SerialObject::waitArriveTemperature(bool, bool, bool) 0x000b76e4 (346 B) - best 273/392 B at lui=100 iug=30 (orig outlines cold-EH unlockInline)
bool SerialObject::waitArriveTemperature(bool b0, bool isNozzle, bool isBed)
{
    (void)b0;
    QMutexLocker locker(&m_waitTempMutex);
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
        return diff >= -2 && diff <= 5;
    } else if (!isNozzle && isBed) {
        float real = getBedRealTemp();
        int target = (int)getBedTargetTemp();
        if (target < 10) {
            return true;
        }
        int diff = (int)real - target;
        return diff >= -2 && diff <= 5;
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
        bool bOk;
        if (bTarget < 10) {
            bOk = true;
        } else {
            int diff = (int)bReal - bTarget;
            bOk = (diff >= -2 && diff <= 5);
        }
        return nOk && bOk;
    }
    return false;
}
