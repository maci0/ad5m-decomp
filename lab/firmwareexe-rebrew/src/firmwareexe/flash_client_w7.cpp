#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <pthread.h>
#include <stdint.h>
#include <unistd.h>
#include <string>

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_flash_client_w7_rodata_anchor() { return __func__; }

struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18
    int filament;                  // +0x1c
    float cumulativeFilament;      // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    float printProgress;           // +0x40
    int duration;                  // +0x44
    int curTemps[2];               // +0x48
    int targetTemps[2];            // +0x50
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    float downloadProgress;        // +0x60
    float estimateTime;            // +0x64
    float estimateLengthRight;     // +0x68
    float estimateLengthLeft;      // +0x6c
};

struct PrinterStatus {
    std::string registrationCode;  // +0x00
    std::string sn;                // +0x04
    std::string mac;               // +0x08
    std::string authToken;         // +0x0c
    std::string status;            // +0x10
    int errorCode;                 // +0x14
    std::string message;           // +0x18
    StatusDetail detail;           // +0x1c
    std::string snapshot;          // +0x8c
};

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];

    bool m_isStart;                // +0x08
    bool m_isRegistered;           // +0x09

    PrinterStatus *getStatus();
    void setStatus();
    void cancelthreadPrint();
    void handleError(int errorCode);
};

// ADDRESS: FIRMWAREEXE 0x001090f8
// SYMBOL: _ZN11FlashClient11handleErrorEi
void FlashClient::handleError(int errorCode)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (!m_isStart) {
        return;
    }
    PrinterStatus *st = getStatus();
    st->detail.jobStatus = "error";
    st->detail.jobErrorCode = errorCode;
    switch (errorCode) {
    case 1:
        st->message = "download model failure";
        break;
    case 2:
        st->message = "gcode invalid";
        break;
    case 3:
        st->message = "model is too large";
        cancelthreadPrint();
        break;
    default:
        break;
    }
    setStatus();

    st = getStatus();
    st->status = "ready";
    st->detail.jobStatus = "";
    st->errorCode = 0;
    st->message = "";
    st->detail.jobErrorCode = 0;
    st->detail.jobId = "";
    st->detail.gcodePath = "";
    st->detail.gcodeName = "";
    st->detail.printProgress = 0.0f;
    st->detail.duration = 0;
    st->detail.curTemps[0] = 0;
    st->detail.curTemps[1] = 0;
    st->detail.targetTemps[0] = 0;
    st->detail.targetTemps[1] = 0;
    st->detail.platformCurTemp = 0;
    st->detail.platformTargetTemp = 0;
    st->detail.downloadProgress = 0.0f;
    setStatus();
}
