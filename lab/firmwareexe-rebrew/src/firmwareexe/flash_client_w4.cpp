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
static const char *__attribute__((used)) s_flash_client_w4_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3
};

struct PrinterInfo {
    std::string s00;       // +0x00
    std::string s04;       // +0x04
    std::string s08;       // +0x08
    std::string s0c;       // +0x0c
    std::string s10;       // +0x10
    std::string s14;       // +0x14
    std::string s18;       // +0x18
    std::string s1c;       // +0x1c
    int w20;               // +0x20
    int w24;               // +0x24
    std::string s28;       // +0x28
    std::string s2c;       // +0x2c
};

struct StatusRsp {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string s2;        // +0x08
    int w0c;               // +0x0c
    std::string s10;       // +0x10
    std::string s14;       // +0x14
    std::string s18;       // +0x18
    std::string s1c;       // +0x1c
    std::string s20;       // +0x20
    std::string s24;       // +0x24
    std::string s28;       // +0x28
    float w2c;             // +0x2c
    int w30;               // +0x30
    int w34;               // +0x34
};

struct StatusDetail {
    std::string printerName;       // +0x00 (PrinterStatus +0x1c, FlashClient +0x6c)
    std::string registrationCode;  // +0x04 (+0x20, +0x70)
    std::string firmwareVersion;   // +0x08 (+0x24, +0x74)
    std::string printerType;       // +0x0c (+0x28, +0x78)
    std::string measure;           // +0x10 (+0x2c, +0x7c)
    std::string ipAddress;         // +0x14 (+0x30, +0x80)
    int door;                      // +0x18 (+0x34, +0x84)
    int filament;                  // +0x1c (+0x38, +0x88)
    float cumulativeFilament;      // +0x20 (+0x3c, +0x8c)
    std::string jobId;             // +0x24 (+0x40, +0x90)
    std::string jobStatus;         // +0x28 (+0x44, +0x94)
    int jobErrorCode;              // +0x2c (+0x48, +0x98)
    std::string gcodePath;         // +0x30 (+0x4c, +0x9c)
    std::string gcodeName;         // +0x34 (+0x50, +0xa0)
    std::string tmpModel;          // +0x38 (+0x54, +0xa4)
    std::string support;           // +0x3c (+0x58, +0xa8)
    float printProgress;           // +0x40 (+0x5c, +0xac)
    int duration;                  // +0x44 (+0x60, +0xb0)
    int curTemps[2];               // +0x48 (+0x64, +0xb4)
    int targetTemps[2];            // +0x50 (+0x6c, +0xbc)
    int platformCurTemp;           // +0x58 (+0x74, +0xc4)
    int platformTargetTemp;        // +0x5c (+0x78, +0xc8)
    float downloadProgress;        // +0x60 (+0x7c, +0xcc)
    float estimateTime;            // +0x64 (+0x80, +0xd0)
    float estimateLengthRight;     // +0x68 (+0x84, +0xd4)
    float estimateLengthLeft;      // +0x6c (+0x88, +0xd8)
};

struct PrinterStatus {
    std::string registrationCode;  // +0x00 (FlashClient +0x50)
    std::string sn;                // +0x04 (+0x54)
    std::string mac;               // +0x08 (+0x58)
    std::string authToken;         // +0x0c (+0x5c)
    std::string status;            // +0x10 (+0x60)
    int errorCode;                 // +0x14 (+0x64)
    std::string message;           // +0x18 (+0x68)
    StatusDetail detail;           // +0x1c (+0x6c)
    std::string snapshot;          // +0x8c (+0xdc)
};

class Config {
public:
    void setFlashCloudAccount(const std::string &account);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class CloudClient {
public:
    void setStatus(const PrinterStatus &st);
};

class FlashClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];

    bool m_isStart;                // +0x08
    bool m_isRegistered;           // +0x09
    uint8_t m_pad0a[2];            // +0x0a..+0x0b
    std::string m_url;             // +0x0c
    CloudClient *m_cloudClient;    // +0x10
    std::string m_dataPath;        // +0x14
    pthread_t m_printThread;       // +0x18
    pthread_t m_regThread;         // +0x1c
    PrinterInfo m_printerInfo;     // +0x20..+0x4f
    PrinterStatus m_status;        // +0x50..+0xdf
    int m_downloadProgress;        // +0xe0
    pthread_mutex_t m_statusMutex; // +0xe4
    pthread_mutex_t m_dlMutex;     // +0xfc

    FlashClient(const PrinterInfo &info, const std::string &url);
    virtual ~FlashClient();

    void sig_cloudregister_success();
    void sig_printAction(std::string);
    void sig_printernameorauthtokenchange();

    void delaySetStatus();
    void emitSigCloseCamera();
    void emitSigOpenCamera();
    __attribute__((noinline)) int setStatus();
    __attribute__((noinline)) PrinterStatus *getStatus();
    int setPrinterBusy();
    int setPrinterReady();
    int doCmdPause();
    void emitCloudRegisterSuccess();
    int completePrint();
    int doCmdResume();
    int doCmdCancel();
    void changePrintStatus(StatusRsp rsp);
    void emitCloudPrintCancel();
    void emitCloudPrintResume();
    void emitCloudPrintPause();
    int idlePrint();
};

typedef char rebrew_assert_PrinterInfo_0x30[(sizeof(PrinterInfo) == 0x30) ? 1 : -1];
typedef char rebrew_assert_StatusRsp_0x38[(sizeof(StatusRsp) == 0x38) ? 1 : -1];
typedef char rebrew_assert_StatusDetail_0x70[(sizeof(StatusDetail) == 0x70) ? 1 : -1];
typedef char rebrew_assert_PrinterStatus_0x90[(sizeof(PrinterStatus) == 0x90) ? 1 : -1];
typedef char rebrew_assert_FlashClient_sizeof_0x114[(sizeof(FlashClient) == 0x114) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x00102140
// SYMBOL: _ZN11FlashClient14delaySetStatusEv
void FlashClient::delaySetStatus()
{
    pthread_mutex_lock(&m_statusMutex);
    PrinterStatus st = m_status;
    pthread_mutex_unlock(&m_statusMutex);
    m_cloudClient->setStatus(st);
}

// ADDRESS: FIRMWAREEXE 0x00105210
// SYMBOL: _ZN11FlashClient18emitSigCloseCameraEv
void FlashClient::emitSigCloseCamera()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
}

// ADDRESS: FIRMWAREEXE 0x0010539c
// SYMBOL: _ZN11FlashClient17emitSigOpenCameraEv
void FlashClient::emitSigOpenCamera()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
}

// ADDRESS: FIRMWAREEXE 0x00105528
// SYMBOL: _ZN11FlashClient9setStatusEv
int FlashClient::setStatus()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    QTimer::singleShot(2000, this, SLOT(delaySetStatus()));
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001056c8
// SYMBOL: _ZN11FlashClient9getStatusEv
PrinterStatus *FlashClient::getStatus()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    pthread_mutex_lock(&m_statusMutex);
    pthread_mutex_unlock(&m_statusMutex);
    return &m_status;
}

// ADDRESS: FIRMWAREEXE 0x00105868
// SYMBOL: _ZN11FlashClient14setPrinterBusyEv
int FlashClient::setPrinterBusy()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "ready") {
            st->status = "busy";
            setStatus();
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00105a34
// SYMBOL: _ZN11FlashClient15setPrinterReadyEv
int FlashClient::setPrinterReady()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "busy") {
            st->status = "ready";
            setStatus();
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00106184
// SYMBOL: _ZN11FlashClient10doCmdPauseEv
int FlashClient::doCmdPause()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->detail.jobStatus != "paused") {
            st->detail.jobStatus = "paused";
            st->errorCode = 0;
            st->message = "";
            setStatus();
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00106368
// SYMBOL: _ZN11FlashClient24emitCloudRegisterSuccessEv
void FlashClient::emitCloudRegisterSuccess()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    m_regThread = 0;
    sig_printernameorauthtokenchange();
    sig_cloudregister_success();
}

// ADDRESS: FIRMWAREEXE 0x00106c00
// SYMBOL: _ZN11FlashClient13completePrintEv
int FlashClient::completePrint()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        getStatus()->detail.jobStatus = "completed";
        setStatus();
        sleep(1);
        setStatus();
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00106dc0
// SYMBOL: _ZN11FlashClient11doCmdResumeEv
int FlashClient::doCmdResume()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    PrinterStatus *st = getStatus();
    if (st->detail.jobStatus != "paused" || !m_isStart) {
        return 0;
    }
    st->detail.jobStatus = "printing";
    st->errorCode = 0;
    st->message = "";
    setStatus();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00107258
// SYMBOL: _ZN11FlashClient11doCmdCancelEv
int FlashClient::doCmdCancel()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << m_printThread;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        if (st->status == "busy") {
            st->detail.jobStatus = "canceled";
            setStatus();
            st = getStatus();
            st->status = "ready";
            st->detail.jobStatus = "";
            st->errorCode = 0;
            st->message = "";
            st->detail.jobId = "";
            st->detail.gcodePath = "";
            st->detail.gcodeName = "";
            st->detail.duration = 0;
            st->detail.printProgress = 0.0f;
            st->detail.downloadProgress = 0.0f;
            st->detail.estimateTime = 0.0f;
            st->detail.estimateLengthRight = 0.0f;
            st->detail.estimateLengthLeft = 0.0f;
            setStatus();
        }
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001074d0
// SYMBOL: _ZN11FlashClient17changePrintStatusE9StatusRsp
void FlashClient::changePrintStatus(StatusRsp rsp)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    m_status.authToken = rsp.s1;
    m_status.detail.printerName = rsp.s2;
    getConfigFile()->configFile()->setFlashCloudAccount(rsp.s2);
    sig_printernameorauthtokenchange();
}

// ADDRESS: FIRMWAREEXE 0x0010768c
// SYMBOL: _ZN11FlashClient20emitCloudPrintCancelEv
void FlashClient::emitCloudPrintCancel()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "signal cloud print cancel";
    sig_printAction("cancel");
}

// ADDRESS: FIRMWAREEXE 0x001078f0
// SYMBOL: _ZN11FlashClient20emitCloudPrintResumeEv
void FlashClient::emitCloudPrintResume()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "signal cloud print resume";
    sig_printAction("continue");
}

// ADDRESS: FIRMWAREEXE 0x00107b54
// SYMBOL: _ZN11FlashClient19emitCloudPrintPauseEv
void FlashClient::emitCloudPrintPause()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__ << "signal cloud print pause";
    sig_printAction("pause");
}

// ADDRESS: FIRMWAREEXE 0x001089a0
// SYMBOL: _ZN11FlashClient9idlePrintEv
int FlashClient::idlePrint()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __func__;
    if (m_isStart) {
        PrinterStatus *st = getStatus();
        st->status = "ready";
        st->detail.jobStatus = "";
        st->errorCode = 0;
        st->message = "";
        st->detail.jobId = "";
        st->detail.gcodePath = "";
        st->detail.gcodeName = "";
        st->detail.printProgress = 0.0f;
        st->detail.downloadProgress = 0.0f;
        st->detail.estimateTime = 0.0f;
        st->detail.estimateLengthRight = 0.0f;
        st->detail.estimateLengthLeft = 0.0f;
        st->detail.duration = 0;
        setStatus();
        sleep(1);
        setStatus();
    }
    return 0;
}
