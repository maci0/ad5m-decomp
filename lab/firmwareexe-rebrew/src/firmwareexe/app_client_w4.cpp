#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/vfs.h>
#include <atomic>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_app_client_w4_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum APIType {
    APIType_0 = 0
};

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter() {}
    void omitEndingLineFeed();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
} // namespace Json

class AppNetworkManager {
public:
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &response);
};

struct MqttMgrRegInfo {
    std::string server;
    std::string sn;
    std::string mqttPassword;
    std::string mqttName;
    std::string gTopic;
    std::string pTopic;
    std::string deviceId;
    std::string s7;
    std::string s8;
    std::string s9;
};

struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;

    AppRegInfo() {}
    AppRegInfo(const AppRegInfo &other);
    ~AppRegInfo();
};

struct AppPrintingInfo {
    std::string s0;        // +0x00
    std::string s1;        // +0x04
    std::string thumUrl;   // +0x08
    std::string s3;        // +0x0c
    float u0;              // +0x10
    int u1, u2, u3, u4, u5, u6; // +0x14..0x28
    float u7;              // +0x2c
    int u8, u9, u10, u11;  // +0x30..0x3c
    float u12, u13, u14;   // +0x40..0x48
    std::string s4;        // +0x4c
    std::string s5;        // +0x50
};

struct AppPostStatus {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c;
    std::string s20, s24, s28, s2c, s30, s34, s38, s3c;
    int i40, i44;
    float i48;
    int i4c, i50, i54, i58, i5c;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    std::string s80, s84;
    int i88;
    float i8c;
    std::string s90, s94, s98, s9c, sa0, sa4, sa8;
    int iac;
    AppPrintingInfo printingInfo; // +0xb0..0x100
    bool b104;
    bool b105;

    ~AppPostStatus();
};

struct GcodeFileInfo;

extern void *appPostStatuThread(void *arg);
extern void *getUserInfoThread(void *arg);
extern void *uploadFileListThread(void *arg);
extern void *existOutThread(void *arg);
extern void *appLocalFileListThread(void *arg);
static void *pthreadCopyLogfiles(void *arg) { (void)arg; return NULL; }

class Config {
public:
    void setPowerStatus(bool status);
    void setPowerDelayTime(int sec);
    unsigned long long getCmdLastMsgId();
    std::string getPrinterName();
    void setUserInfo(const std::string &thum, const std::string &name);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class GlobalDomainManager {
public:
    void stop();
    void setAccelerate(bool enable);
    void setKeepAlive(bool enable);
    void requestRefreshNow();
};

class HttpCmdManager {
public:
    void stop();
    void setMqttOnline(bool online);
    void start(const std::string &baseUrl, const std::string &token, const std::string &clientId, unsigned long long lastMsgId);
};

class MqttManager {
public:
    MqttMgrRegInfo getRegInfo();
    void sendTeamDataMsg(const std::string &msg);
    void stopConnectMqtt();
};

class NimManager {
public:
    void setConnectStatus(bool status);
    bool getNimCntStatus();
    void stopConnectNim();
};

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType type, bool b1, bool b2);
    void setPlatformHeat(int temp);
    void setNozzleHeat(int temp);
};

class Print : public QWidget {
public:
    static Print *instPrint;
    void mainDoPrintSetControl(float offset, int speed, int chamber, int cooling);
};

class ErrorDialog : public QWidget {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    int getMainMachineStatus();
    void actionVideoStream(std::string action);
    void setOpenLed(bool open);
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00 (24B ARM32)
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

struct AppDelayVideoInfo {
    std::string jobID;     // +0x00
    std::string authToken; // +0x04
    std::string deviceId;  // +0x08
    std::string s_3;       // +0x0c
    std::string s_4;       // +0x10
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;

    bool m_isCnt;                       // +0x08
    uint8_t reserved_09[7];             // +0x09..+0x0f
    AppRegInfo m_appRegInfo;            // +0x10 (0x80 -> +0x90)
    AppPostStatus m_appPostStatus;      // +0x90 (0x108 -> +0x198)
    std::string m_s198, m_s19c, m_s1a0, m_s1a4, m_s1a8; // +0x198..+0x1ab
    uint32_t m_u1ac;                    // +0x1ac
    AppPrintingInfo m_printingInfo;     // +0x1b0 (0x54 -> +0x204)
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (0x14 -> +0x218)
    std::string m_s218, m_s21c, m_s220, m_s224, m_s228, m_s22c, m_s230, m_s234; // +0x218..+0x237
    ffsdk::Mutex m_mutex238;            // +0x238 (0x18 -> +0x250)
    ffsdk::Mutex m_mutex250;            // +0x250 (0x18 -> +0x268)
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    uint8_t reserved_26a;               // +0x26a
    bool m_downloadingUser;             // +0x26b
    std::atomic<bool> m_stopReg;        // +0x26c
    std::atomic<bool> m_accountCleared; // +0x26d
    uint8_t reserved_26e[2];            // +0x26e..+0x26f
    NimManager *m_nimManager;           // +0x270
    uint32_t m_u274;                    // +0x274
    std::string m_s278, m_s27c;         // +0x278..+0x27f
    uint8_t reserved_280[8];            // +0x280..+0x287
    std::string m_s288, m_s28c, m_s290; // +0x288..+0x293
    uint32_t m_u294;                    // +0x294
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    std::string m_s2a0, m_s2a4, m_s2a8, m_s2ac, m_s2b0; // +0x2a0..+0x2b3
    std::string m_s2b4, m_s2b8, m_s2bc, m_s2c0, m_s2c4; // +0x2b4..+0x2c7
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_str2cc;               // +0x2cc
    pthread_t m_tidPostStatus;          // +0x2d0
    int m_downloadProgress;             // +0x2d4
    uint8_t reserved_2d8[0x04];         // +0x2d8..+0x2db
    bool m_quickPost;                   // +0x2dc
    uint8_t reserved_2dd[0x03];         // +0x2dd..+0x2df
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4 (0x18 -> +0x2fc)
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    pthread_t m_tidReg;                 // +0x300
    pthread_mutex_t m_regMutex;         // +0x304 (0x18 -> +0x31c)
    pthread_mutex_t m_mutex31c;         // +0x31c (0x18 -> +0x334)
    pthread_mutex_t m_quickPostMutex;   // +0x334 (0x18 -> +0x34c)
    ffsdk::Mutex m_mutex34c;            // +0x34c (0x18 -> +0x364)
    ffsdk::Mutex m_mutex364;            // +0x364 (0x18 -> +0x37c)
    SerialObject *m_serial;             // +0x37c
    pthread_mutex_t m_downloadMutex;    // +0x380 (0x18 -> +0x398)
    ffsdk::Mutex m_printingMutex;       // +0x398 (0x18 -> +0x3b0)
    ffsdk::Mutex m_jobMutex;            // +0x3b0 (0x18 -> +0x3c8)
    std::string m_jobId;                // +0x3c8
    std::string m_s3cc;                 // +0x3cc
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t reserved_3d4[12];           // +0x3d4..+0x3df
    QString m_qstr3e0;                  // +0x3e0
    std::string m_s3e4, m_s3e8;         // +0x3e4..+0x3eb
    bool m_b3ec;                        // +0x3ec
    uint8_t reserved_3ed[7];            // +0x3ed..+0x3f3
    AppNetworkManager *m_netMgr;        // +0x3f4
    uint8_t reserved_3f8[8];            // +0x3f8..+0x3ff
    int m_retryTimes;                   // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t reserved_405[0x03];         // +0x405..+0x407
    ffsdk::Mutex m_postStatusMutex;     // +0x408 (0x18 -> +0x420)
    std::string m_s420, m_s424;         // +0x420..+0x427
    Json::Value m_json428;              // +0x428 (0x18 -> +0x440)
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441

    // External signals & methods
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~AppClient();

    std::string getBaseUrl();
    void setBaseUrl(const std::string &url);
    void getAppRegInfo(AppRegInfo &info);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void sig_printAction(std::string action);
    void sig_printStateClear(std::string action);
    void sig_regSuccess();
    void sigGetUserInfoResult(int res);
    void sig_cloudstartprint(QString file, bool b1, bool b2, bool b3);
    void sigConnectLost();
    void privateNoticeMsg(QString a, QString b, QString c);
    void emitCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void tellMainFlashUserThum();
    void tellMainExistOut();
    void tellMainFlashMachineInfo();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellExistOutFinished();
    void appNimStop();
    void closeNim();
    int appExistOut();
    void appStartRegister();
    void appStartPostStatus();
    void appFastUpdateStatus();
    void downloadUserInfo();

    // Target methods (defined below)
    std::string getStatusString();
    void clearPrintThum();
    std::string getPrintThumUrl();
    void setRecoveryThum(QString thumUrl);
    void deleteLogFile(QString path);
    void reportJobUnzip(const std::string &jobId, const std::string &status);
    void reportJobDownload(const std::string &jobId, const std::string &status, int percentage, const std::string &errorCode);
    void slotAccountCleared();
    void existThread();
    void asyncGetUserInfo();
    void emitRegisterSuccess();
    void uploadOssFileList();
    std::string getUserName();
    void doDownloadUserSuccess();
    void doDownloadUserFail();
    void startPostStatus();
    void nimStopFromMain(bool notNetwork);
    void existOut();
    void doExistOut();
    void doConnectLost();
    void slotSPrivateNoticeMsg(std::string s1, std::string s2, std::string s3);
    int setAppRegInfo(AppRegInfo &info);
    void doRegionSwitchReconnect();
    void slotDomainChanged(std::string api);
    void slotCheckExistFromServer();
    void slotExistOutFinished();
    void changePrinterName();
    void threadLocalFileUpdate();
    void doChangeUserInfo(std::string name, std::string thum);
    void startPrintFile(QString fileName, bool isLeveling, bool isTimeLapse);
    void doPrintAction(std::string id, std::string action);
    void doStateControl(std::string action);
    void doCircleFanControl(std::string a, std::string b);
    void doPrintSetControl(float offset, int speed, int chamber, int cooling);
    void doTemperatureControl(int bed, int right, int left, int chamber);
    void doPowerOff(std::string cmd, int time);
    void doLightControl(std::string status);
    void doCalibration(std::string a, std::string b);
    void doCameraControl(std::string action);
    float getDiskFree();
    void doNimUpdateMsg();
    void sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void createUploadLogPthread();
    void doCloudSliceTaskSame(std::string sliceTaskId);
    void doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result);
    void doCloudSliceCancel(std::string sliceTaskId, std::string result);
    void doDeviceSliceCancel();
};

// Unannotated TU-local definition matching stock appClient.cpp so GCC splits
// the cold mutex body into appFastUpdateStatus() [clone .part.36] (0x001b0968).
void AppClient::appFastUpdateStatus() {
    if (m_connected) {
        pthread_mutex_lock(&m_quickPostMutex);
        m_quickPost = true;
        pthread_mutex_unlock(&m_quickPostMutex);
    }
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b5ff4
// UNANCHORED-SYMBOL: _ZN9AppClientD1Ev
AppClient::~AppClient() {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (m_httpCmdManager != NULL) {
        m_httpCmdManager->stop();
    }
    if (m_domainMgr != NULL) {
        m_domainMgr->stop();
    }
    pthread_mutex_destroy(&m_regMutex);
    pthread_mutex_destroy(&m_downloadMutex);
    pthread_mutex_destroy(&m_mutex31c);
    pthread_mutex_destroy(&m_quickPostMutex);
    pthread_mutex_destroy(&m_baseUrlMutex);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b66b8
// UNANCHORED-SYMBOL: _ZN9AppClient18slotAccountClearedEv
void AppClient::slotAccountCleared() {
    qCritical() << __FUNCTION__ << "account info cleared by domain manager (device unbound)";
    m_accountCleared = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(true);
    }
    emit sigGetUserInfoResult(-2);
}

// ADDRESS: FIRMWAREEXE 0x001b6880
// SYMBOL: _ZN9AppClient11existThreadEv
void AppClient::existThread() {
    m_isCnt = false;
    if (m_tidReg != 0) {
        m_stopReg = true;
        for (int i = 0; i < 10 && m_stopReg; ++i) {
            usleep(100000);
        }
        m_tidReg = 0;
    }
    qDebug() << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe5\xb7\xb2\xe5\x81\x9c\xe6\xad\xa2";
    m_postStatusMutex.lock();
    m_postStatusThreadExit = true;
    m_postStatusMutex.unlock();
    appFastUpdateStatus();
    m_tidPostStatus = 0;
    if (m_httpCmdManager != NULL) {
        m_httpCmdManager->stop();
    }
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << " end";
}

// ADDRESS: FIRMWAREEXE 0x001b6d04
// SYMBOL: _ZN9AppClient16asyncGetUserInfoEv
void AppClient::asyncGetUserInfo() {
    pthread_mutex_lock(&m_regMutex);
    bool running = m_getUserInfoRunning;
    pthread_mutex_unlock(&m_regMutex);
    if (running) {
        qDebug() << __FUNCTION__ << 971 << " getUserInfo already running";
        return;
    }
    pthread_mutex_lock(&m_regMutex);
    m_getUserInfoRunning = true;
    pthread_mutex_unlock(&m_regMutex);
    pthread_t tid = 0;
    if (pthread_create(&tid, NULL, getUserInfoThread, this) != 0) {
        qCritical() << __FUNCTION__ << 981 << " create getUserInfo pthread error";
        pthread_mutex_lock(&m_regMutex);
        m_getUserInfoRunning = false;
        pthread_mutex_unlock(&m_regMutex);
        return;
    }
    pthread_detach(tid);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b6e8c
// UNANCHORED-SYMBOL: _ZN9AppClient19emitRegisterSuccessEv
void AppClient::emitRegisterSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_tidReg = 0;
    m_isCnt = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(false);
    }
    emit sig_regSuccess();
}

// ADDRESS: FIRMWAREEXE 0x001b6f70
// SYMBOL: _ZN9AppClient17uploadOssFileListEv
void AppClient::uploadOssFileList() {
    if (!m_isCnt) {
        qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_appConnectedStatus: " << m_isCnt;
        return;
    }
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x100000);
    if (pthread_create(&tid, &attr, uploadFileListThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x001b7534
// SYMBOL: _ZN9AppClient11getUserNameEv
std::string AppClient::getUserName() {
    AppRegInfo info;
    getAppRegInfo(info);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << QString().fromStdString(info.s20);
    return info.s20;
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b81ec
// UNANCHORED-SYMBOL: _ZN9AppClient21doDownloadUserSuccessEv
void AppClient::doDownloadUserSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    emit tellMainFlashUserThum();
    m_downloadingUser = false;
}

// ADDRESS: FIRMWAREEXE 0x001b82c4
// SYMBOL: _ZN9AppClient18doDownloadUserFailEv
void AppClient::doDownloadUserFail() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_downloadingUser = false;
}

// ADDRESS: FIRMWAREEXE 0x001b8394
// SYMBOL: _ZN9AppClient15startPostStatusEv
void AppClient::startPostStatus() {
    if (m_tidPostStatus != 0) {
        qCritical() << __FUNCTION__ << "m_tidPostStatus is :  " << m_tidPostStatus;
        return;
    }
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = false;
    pthread_mutex_unlock(&m_quickPostMutex);
    m_postStatusMutex.lock();
    m_postStatusThreadExit = false;
    m_postStatusMutex.unlock();
    if (pthread_create(&m_tidPostStatus, NULL, appPostStatuThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        return;
    }
    pthread_detach(m_tidPostStatus);
}

// ADDRESS: FIRMWAREEXE 0x001b8f0c
// SYMBOL: _ZN9AppClient15nimStopFromMainEb
void AppClient::nimStopFromMain(bool notNetwork) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "notNetwork:" << notNetwork;
    appNimStop();
    closeNim();
    if (m_nimManager != NULL) {
        m_nimManager->setConnectStatus(false);
    }
}

// ADDRESS: FIRMWAREEXE 0x001b9090
// SYMBOL: _ZN9AppClient8existOutEv
void AppClient::existOut() {
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, existOutThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b97a4
// UNANCHORED-SYMBOL: _ZN9AppClient10doExistOutEv
void AppClient::doExistOut() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    m_nimBind = false;
    m_nimOnline = false;
    int retry = 3;
    while (appExistOut() < 0) {
        sleep(5);
        if (--retry == 0) {
            emit tellMainDisconnectFailed();
            return;
        }
    }
    int wait = 50;
    while (!m_nimOnline) {
        usleep(100000);
        if (--wait == 0) {
            break;
        }
    }
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isLogoutedNim: " << m_nimOnline;
    if (!m_nimOnline) {
        emit tellMainDisconnect();
        emit tellExistOutFinished();
    }
}

// ADDRESS: FIRMWAREEXE 0x001b9ba0
// SYMBOL: _ZN9AppClient13doConnectLostEv
void AppClient::doConnectLost() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_connected = false;
    emit sigConnectLost();
    if (m_httpCmdManager != NULL) {
        AppRegInfo info;
        getAppRegInfo(info);
        unsigned long long lastMsgId = getConfigFile()->configFile()->getCmdLastMsgId();
        qDebug() << __FUNCTION__ << 1666 << "mqtt connect lost, start http cmd fallback, lastMsgId=" << lastMsgId;
        m_httpCmdManager->setMqttOnline(false);
        m_httpCmdManager->start(getBaseUrl(), info.s34, info.s10, lastMsgId);
    }
}

// ADDRESS: FIRMWAREEXE 0x001ba47c
// SYMBOL: _ZN9AppClient13setAppRegInfoER10AppRegInfo
int AppClient::setAppRegInfo(AppRegInfo &info) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    pthread_mutex_lock(&m_regMutex);
    m_appRegInfo = info;
    pthread_mutex_unlock(&m_regMutex);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001ba98c
// SYMBOL: _ZN9AppClient23doRegionSwitchReconnectEv
void AppClient::doRegionSwitchReconnect() {
    qCritical() << __FUNCTION__ << "region switch reconnect, new baseurl: [" << QString::fromStdString(getBaseUrl()) << "]";
    if (m_mqttManager != NULL) {
        m_mqttManager->stopConnectMqtt();
    }
    m_isCnt = false;
    if (m_tidReg != 0) {
        m_stopReg = true;
        for (int i = 0; i < 10 && m_stopReg; ++i) {
            usleep(100000);
        }
        m_tidReg = 0;
    }
    appStartRegister();
}

// ADDRESS: FIRMWAREEXE 0x001bab04
// SYMBOL: _ZN9AppClient17slotDomainChangedESs
void AppClient::slotDomainChanged(std::string api) {
    qCritical() << __FUNCTION__ << "apiDomain: " << QString::fromStdString(api);
    if (api.empty()) {
        return;
    }
    std::string oldUrl = getBaseUrl();
    if (oldUrl == api) {
        qDebug() << __FUNCTION__ << "api domain unchanged, skip";
        return;
    }
    setBaseUrl(api);
    qCritical() << __FUNCTION__ << "baseurl updated: [" << QString::fromStdString(oldUrl) << "] -> [" << QString::fromStdString(api) << "]";
    if (m_isCnt || m_tidReg != 0) {
        doRegionSwitchReconnect();
    } else {
        appStartRegister();
    }
}

// ADDRESS: FIRMWAREEXE 0x001bad50
// SYMBOL: _ZN9AppClient24slotCheckExistFromServerEv
void AppClient::slotCheckExistFromServer() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isLogoutedNim: " << m_nimOnline;
    emit tellMainExistOut();
    appStartRegister();
}

// ADDRESS: FIRMWAREEXE 0x001bae1c
// SYMBOL: _ZN9AppClient20slotExistOutFinishedEv
void AppClient::slotExistOutFinished() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "start";
    appStartRegister();
    emit tellMainExistOut();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " end";
}

// ADDRESS: FIRMWAREEXE 0x001be1e8
// SYMBOL: _ZN9AppClient14startPrintFileE7QStringbb
void AppClient::startPrintFile(QString fileName, bool isLeveling, bool isTimeLapse) {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "signal start cloud print";
    sync();
    emit sig_cloudstartprint(fileName, false, isLeveling, isTimeLapse);
}

// ADDRESS: FIRMWAREEXE 0x001bf2f8
// SYMBOL: _ZN9AppClient13doPrintActionESsSs
void AppClient::doPrintAction(std::string id, std::string action) {
    qDebug() << __FUNCTION__ << " id: " << QString().fromStdString(id);
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    emit sig_printAction(action);
}

// ADDRESS: FIRMWAREEXE 0x001bf534
// SYMBOL: _ZN9AppClient14doStateControlESs
void AppClient::doStateControl(std::string action) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    emit sig_printStateClear(action);
}

// ADDRESS: FIRMWAREEXE 0x001bf694
// SYMBOL: _ZN9AppClient18doCircleFanControlESsSs
void AppClient::doCircleFanControl(std::string a, std::string b) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    MainWindow::instMainWindow->mainDoCircleFanControl(a, b);
    appFastUpdateStatus();
}

// ADDRESS: FIRMWAREEXE 0x001bf7a8
// SYMBOL: _ZN9AppClient17doPrintSetControlEfiii
void AppClient::doPrintSetControl(float offset, int speed, int chamber, int cooling) {
    qDebug() << __FUNCTION__ << "offset: " << offset;
    qDebug() << __FUNCTION__ << "speed: " << speed;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    qDebug() << __FUNCTION__ << "cooling: " << cooling;
    if (Print::instPrint != NULL) {
        Print::instPrint->mainDoPrintSetControl(offset, speed, chamber, cooling);
        appFastUpdateStatus();
    }
}

// ADDRESS: FIRMWAREEXE 0x001bf9cc
// SYMBOL: _ZN9AppClient20doTemperatureControlEiiii
void AppClient::doTemperatureControl(int bed, int right, int left, int chamber) {
    qDebug() << __FUNCTION__ << "bed: " << bed;
    qDebug() << __FUNCTION__ << "right: " << right;
    qDebug() << __FUNCTION__ << "left: " << left;
    qDebug() << __FUNCTION__ << "chamber: " << chamber;
    if (bed >= 0) {
        m_serial->setPlatformHeat(bed);
    }
    if (right >= 0) {
        m_serial->setNozzleHeat(right);
    }
    appFastUpdateStatus();
}

// ADDRESS: FIRMWAREEXE 0x001bfbec
// SYMBOL: _ZN9AppClient10doPowerOffESsi
void AppClient::doPowerOff(std::string cmd, int time) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "cmd: " << QString().fromStdString(cmd) << "  time: " << time;
    if (cmd == "open") {
        getConfigFile()->configFile()->setPowerStatus(true);
        getConfigFile()->configFile()->setPowerDelayTime(time);
    } else if (cmd == "close") {
        getConfigFile()->configFile()->setPowerStatus(false);
    }
    appFastUpdateStatus();
    emit tellMainFlashMachineInfo();
}

// ADDRESS: FIRMWAREEXE 0x001bfda0
// SYMBOL: _ZN9AppClient14doLightControlESs
void AppClient::doLightControl(std::string status) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (status == "open") {
        MainWindow::instMainWindow->setOpenLed(true);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=1", true, APIType_0, false, false);
    } else if (status == "close") {
        MainWindow::instMainWindow->setOpenLed(false);
        m_serial->sendGcodeCmd("SET_LED LED=chamber_led WHITE=0", true, APIType_0, false, false);
    }
    appFastUpdateStatus();
}

// ADDRESS: FIRMWAREEXE 0x001bff2c
// SYMBOL: _ZN9AppClient13doCalibrationESsSs
void AppClient::doCalibration(std::string a, std::string b) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    MainWindow::instMainWindow->mainDoCalibration(a, b);
    appFastUpdateStatus();
}

// ADDRESS: FIRMWAREEXE 0x001c00ec
// SYMBOL: _ZN9AppClient15doCameraControlESs
void AppClient::doCameraControl(std::string action) {
    qDebug() << __FUNCTION__ << " action: " << QString().fromStdString(action);
    sync();
    system("echo 3 > /proc/sys/vm/drop_caches");
    MainWindow::instMainWindow->actionVideoStream(action);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001c10e4
// UNANCHORED-SYMBOL: _ZN9AppClient14doNimUpdateMsgEv
void AppClient::doNimUpdateMsg() {
    m_str2cc = "";
    appStartPostStatus();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
}

// ADDRESS: FIRMWAREEXE 0x001c4600
// SYMBOL: _ZN9AppClient22createUploadLogPthreadEv
void AppClient::createUploadLogPthread() {
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x40000);
    if (pthread_create(&tid, &attr, pthreadCopyLogfiles, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << " \xe5\x88\x9b\xe5\xbb\xba\xe6\x97\xa5\xe5\xbf\x97\xe4\xb8\x8a\xe4\xbc\xa0\xe7\xba\xbf\xe7\xa8\x8b\xe5\xa4\xb1\xe8\xb4\xa5";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " \xe7\xba\xbf\xe7\xa8\x8b\xe6\xa0\x88\xe5\xa4\xa7\xe5\xb0\x8f: " << stacksize;
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b26f0
// UNANCHORED-SYMBOL: _ZN9AppClient14clearPrintThumEv
void AppClient::clearPrintThum() {
    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = "";
    setPrintingInfo(info);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b282c
// UNANCHORED-SYMBOL: _ZN9AppClient15getPrintThumUrlEv
std::string AppClient::getPrintThumUrl() {
    std::string url = "";
    AppPrintingInfo info;
    getPrintingInfo(info);
    url = info.thumUrl;
    return url;
}

// ADDRESS: FIRMWAREEXE 0x001b2914
// SYMBOL: _ZN9AppClient15setRecoveryThumE7QString
void AppClient::setRecoveryThum(QString thumUrl) {
    AppPrintingInfo info;
    getPrintingInfo(info);
    info.thumUrl = thumUrl.toStdString();
    setPrintingInfo(info);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001c91e4
// UNANCHORED-SYMBOL: _ZN9AppClient20doCloudSliceTaskSameESs
void AppClient::doCloudSliceTaskSame(std::string sliceTaskId) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = "success";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_start_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// ADDRESS: FIRMWAREEXE 0x001c9614
// SYMBOL: _ZN9AppClient26doCloudSliceStartDeviceRetESsSs
void AppClient::doCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = result;
    root["errorCode"] = "E0000";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_start_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// ADDRESS: FIRMWAREEXE 0x001c9a74
// SYMBOL: _ZN9AppClient18doCloudSliceCancelESsSs
void AppClient::doCloudSliceCancel(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root;
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = result;
    root["errorCode"] = "E0000";
    Json::FastWriter writer;
    std::string body = writer.write(root);
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_cancel_return";
    m_netMgr->post(url, headers, body, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001c9ed4
// UNANCHORED-SYMBOL: _ZN9AppClient19doDeviceSliceCancelEv
void AppClient::doDeviceSliceCancel() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(m_sliceTaskId);
    std::vector<std::string> headers;
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string response;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/cancel?sliceTaskId=" + m_sliceTaskId;
    m_netMgr->get(url, headers, response);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(response);
}

// ADDRESS: FIRMWAREEXE 0x001b3ca8
// SYMBOL: _ZN9AppClient14reportJobUnzipERKSsS1_
void AppClient::reportJobUnzip(const std::string &jobId, const std::string &status) {
    if (m_mqttManager == NULL) {
        return;
    }
    MqttMgrRegInfo reg = m_mqttManager->getRegInfo();
    Json::Value root;
    root["eventType"] = "job_unzip";
    Json::Value &payload = root["payload"];
    payload["jobId"] = jobId;
    payload["deviceId"] = reg.deviceId;
    payload["status"] = status;
    Json::FastWriter writer;
    std::string msg = writer.write(root);
    m_mqttManager->sendTeamDataMsg(msg);
}

// ADDRESS: FIRMWAREEXE 0x001b3ecc
// SYMBOL: _ZN9AppClient17reportJobDownloadERKSsS1_iS1_
void AppClient::reportJobDownload(const std::string &jobId, const std::string &status, int percentage, const std::string &errorCode) {
    if (m_mqttManager == NULL) {
        return;
    }
    MqttMgrRegInfo reg = m_mqttManager->getRegInfo();
    Json::Value root;
    root["eventType"] = "job_download";
    Json::Value &payload = root["payload"];
    payload["jobId"] = jobId;
    payload["deviceId"] = reg.deviceId;
    payload["status"] = status;
    payload["percentage"] = percentage;
    payload["errorCode"] = errorCode;
    Json::FastWriter writer;
    std::string msg = writer.write(root);
    m_mqttManager->sendTeamDataMsg(msg);
}

// ADDRESS: FIRMWAREEXE 0x001c2018
// SYMBOL: _ZN9AppClient28sendCloudSliceStartDeviceRetESsSs
void AppClient::sendCloudSliceStartDeviceRet(std::string sliceTaskId, std::string result) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    emit emitCloudSliceStartDeviceRet(sliceTaskId, result);
}

// ADDRESS: FIRMWAREEXE 0x001bd838
// SYMBOL: _ZN9AppClient17changePrinterNameEv
void AppClient::changePrinterName() {
    std::string name = getConfigFile()->configFile()->getPrinterName();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << " name: " << QString().fromStdString(name);
    AppRegInfo info;
    getAppRegInfo(info);
    info.s04 = name;
    setAppRegInfo(info);
    pthread_mutex_lock(&m_quickPostMutex);
    m_quickPost = true;
    pthread_mutex_unlock(&m_quickPostMutex);
}

// ADDRESS: FIRMWAREEXE 0x001bddc8
// SYMBOL: _ZN9AppClient21threadLocalFileUpdateEv
void AppClient::threadLocalFileUpdate() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (!m_b3ec) {
        return;
    }
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, appLocalFileListThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001bdf94
// UNANCHORED-SYMBOL: _ZN9AppClient16doChangeUserInfoESsSs
void AppClient::doChangeUserInfo(std::string name, std::string thum) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "name: " << QString().fromStdString(name);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "thum: " << QString().fromStdString(thum);
    AppRegInfo info;
    getAppRegInfo(info);
    info.s24 = thum;
    info.s20 = name;
    getConfigFile()->configFile()->setUserInfo(info.s24, info.s20);
    setAppRegInfo(info);
    downloadUserInfo();
}

// ADDRESS: FIRMWAREEXE 0x001b2a8c
// SYMBOL: _ZN9AppClient13deleteLogFileE7QString
void AppClient::deleteLogFile(QString path) {
    QFileInfo fileInfo(path);
    if (fileInfo.exists() && fileInfo.isFile()) {
        QString cmd = "rm " + path;
        system(cmd.toStdString().c_str());
        sync();
    }
}

// ADDRESS: FIRMWAREEXE 0x001b9dd0
// SYMBOL: _ZN9AppClient21slotSPrivateNoticeMsgESsSsSs
void AppClient::slotSPrivateNoticeMsg(std::string s1, std::string s2, std::string s3) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "end";
    emit privateNoticeMsg(QString::fromStdString(s1), QString::fromStdString(s2), QString::fromStdString(s3));
}

// ADDRESS: FIRMWAREEXE 0x001c0264
// SYMBOL: _ZN9AppClient11getDiskFreeEv
float AppClient::getDiskFree() {
    struct statfs diskInfo;
    if (statfs("/data", &diskInfo) < 0) {
        qDebug() << "check space failed";
    }
    long long freeDisk = (long long)diskInfo.f_bavail * (long long)diskInfo.f_bsize;
    float freeGB = (float)freeDisk / (1024.0f * 1024.0f * 1024.0f);
    return QString().number(freeGB, 'f', 2).toFloat();
}

// UNANCHORED-ADDRESS: FIRMWAREEXE 0x001b1fe8
// UNANCHORED-SYMBOL: _ZN9AppClient15getStatusStringEv
std::string AppClient::getStatusString() {
    if (ErrorDialog::instErrorDialog != NULL) {
        return "error";
    }
    std::string status;
    switch (MainWindow::instMainWindow->getMainMachineStatus()) {
    case 0:
    case 11:
    case 12:
    default:
        status = "ready";
        break;
    case 1:
        status = "busy";
        break;
    case 2:
        status = "pause";
        break;
    case 3:
        status = "pausing";
        break;
    case 4:
        status = "canceling";
        break;
    case 5:
    case 7:
        status = "printing";
        break;
    case 6:
        status = "heating";
        break;
    case 8:
        status = "error";
        break;
    case 9:
        status = "cancel";
        break;
    case 10:
        status = "calibrate_doing";
        break;
    case 13:
        status = "completed";
        break;
    case 14:
        status = "downloading";
        break;
    case 15:
        status = "cloud_slicing";
        break;
    case 16:
        status = "sending";
        break;
    case 17:
        status = "unzipping";
        break;
    }
    return status;
}
