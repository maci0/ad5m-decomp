#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/vfs.h>
#include <atomic>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QFile>
#include <QtCore/QCryptographicHash>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QTimer>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_app_client_w11_rodata_anchor() { return __func__; }

enum Icon_Type { Icon_Type_0 = 0, Icon_Type_1 = 1, Icon_Type_2 = 2 };
enum APIType { APIType_0 = 0 };

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    Value &append(Value &&value);
    bool isNull() const;
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};
} // namespace Json

class AppNetworkManager {
public:
    int get(const std::string &url, std::string &response);
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers, const std::string &body, std::string &response);
};

struct MqttMgrRegInfo {
    std::string server, sn, mqttPassword, mqttName, gTopic, pTopic, deviceId, s7, s8, s9;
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
    std::string s0, s1, thumUrl, s3;
    float u0;
    int u1, u2, u3, u4, u5, u6;
    float u7;
    int u8, u9, u10, u11;
    float u12, u13, u14;
    std::string s4, s5;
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
    AppPrintingInfo printingInfo;
    bool b104, b105;
    ~AppPostStatus();
};

extern void *delayVideoUploadThread(void *arg);

class Config {
public:
    void setPowerStatus(bool status);
    void setPowerDelayTime(int sec);
    unsigned long long getCmdLastMsgId();
    std::string getPrinterName();
    std::string getFilament();
    std::string getPlatformHealthxUrl();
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
    void setRegInfo(const MqttMgrRegInfo &info);
    void startConnectMqttAsync();
    void sendTeamDataMsg(const std::string &msg);
    void stopConnectMqtt();
};

class NimManager {
public:
    void setConnectStatus(bool status);
    bool getNimCntStatus();
    void stopConnectNim();
};

class ServerListener {
public:
    void setBindStatus(bool status);
};

class SerialObject {};

struct EXCLUDE_OBJECT {
    std::string name;
    uint8_t pad_04[0x0c];
    bool excluded;
};

class Print : public QWidget {
public:
    static Print *instPrint;
    uint8_t pad_print_14[0x424 - sizeof(QWidget)];
    QList<EXCLUDE_OBJECT> m_excludeObjects;
};

class ErrorDialog : public QWidget {
public:
    static ErrorDialog *instErrorDialog;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_mw[0x2d0 - sizeof(QWidget)];
    ServerListener *m_serverListener; // +0x2d0
    int getMainMachineStatus();
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

struct AppDelayVideoInfo {
    std::string jobID, authToken, deviceId, s_3, s_4;
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;

    bool m_isCnt;                       // +0x08
    uint8_t reserved_09[7];
    AppRegInfo m_appRegInfo;            // +0x10 (0x80 -> +0x90)
    AppPostStatus m_appPostStatus;      // +0x90 (0x108 -> +0x198)
    std::string m_s198, m_s19c, m_s1a0, m_s1a4, m_s1a8;
    uint32_t m_u1ac;
    AppPrintingInfo m_printingInfo;
    AppDelayVideoInfo m_delayVideoInfo;
    std::string m_s218, m_s21c, m_s220, m_s224, m_s228, m_s22c, m_s230, m_s234;
    ffsdk::Mutex m_mutex238;
    ffsdk::Mutex m_mutex250;
    bool m_nimBind;                     // +0x268
    bool m_nimOnline;                   // +0x269
    uint8_t reserved_26a;
    bool m_downloadingUser;             // +0x26b
    std::atomic<bool> m_stopReg;        // +0x26c
    std::atomic<bool> m_accountCleared; // +0x26d
    uint8_t reserved_26e[2];
    NimManager *m_nimManager;           // +0x270
    uint32_t m_u274;
    std::string m_s278, m_s27c;
    uint8_t reserved_280[8];
    std::string m_s288, m_s28c, m_s290;
    uint32_t m_u294;
    MqttManager *m_mqttManager;         // +0x298
    HttpCmdManager *m_httpCmdManager;   // +0x29c
    MqttMgrRegInfo m_mqttRegInfo;       // +0x2a0..+0x2c7
    std::string m_strUploadStatus;      // +0x2c8
    std::string m_str2cc;               // +0x2cc
    pthread_t m_tidPostStatus;          // +0x2d0
    int m_downloadProgress;             // +0x2d4
    uint8_t reserved_2d8[0x04];
    bool m_quickPost;                   // +0x2dc
    uint8_t reserved_2dd[0x03];
    std::string m_baseUrl;              // +0x2e0
    pthread_mutex_t m_baseUrlMutex;     // +0x2e4
    GlobalDomainManager *m_domainMgr;   // +0x2fc
    pthread_t m_tidReg;                 // +0x300
    pthread_mutex_t m_regMutex;
    pthread_mutex_t m_mutex31c;
    pthread_mutex_t m_quickPostMutex;   // +0x334
    ffsdk::Mutex m_mutex34c;            // +0x34c
    ffsdk::Mutex m_mutex364;
    SerialObject *m_serial;             // +0x37c
    pthread_mutex_t m_downloadMutex;
    ffsdk::Mutex m_printingMutex;
    ffsdk::Mutex m_jobMutex;
    std::string m_jobId;                // +0x3c8
    std::string m_s3cc;                 // +0x3cc
    std::string m_sliceTaskId;          // +0x3d0
    uint8_t reserved_3d4[12];
    QString m_qstr3e0;                  // +0x3e0
    std::string m_s3e4, m_s3e8;
    bool m_b3ec;
    uint8_t reserved_3ed[7];
    AppNetworkManager *m_netMgr;        // +0x3f4
    QTimer *m_timer3f8;                 // +0x3f8
    int m_i3fc;                         // +0x3fc
    int m_retryTimes;                   // +0x400
    bool m_postStatusThreadExit;        // +0x404
    uint8_t reserved_405[0x03];
    ffsdk::Mutex m_postStatusMutex;
    std::string m_s420, m_s424;
    Json::Value m_json428;
    bool m_connected;                   // +0x440
    bool m_getUserInfoRunning;          // +0x441

    virtual ~AppClient();
    std::string getBaseUrl();
    void getAppRegInfo(AppRegInfo &info);
    void getPrintingInfo(AppPrintingInfo &info);
    void setPrintingInfo(AppPrintingInfo &info);
    void getAppPostStatus(AppPostStatus &status);
    void sig_regSuccess();
    void sigGetUserInfoResult(int res);
    void tellMainFlashUserThum();
    void tellMainConnect();
    void tellMainDisconnect();
    void tellMainDisconnectFailed();
    void tellExistOutFinished();
    int appExistOut();
    void appStartPostStatus();
    void appFastUpdateStatus();
    void downloadUserInfo();
    void startPostStatus();

    // Sibling TU context (from app_client_w7/w10)
    void slotAccountCleared();
    void emitRegisterSuccess();
    void doDownloadUserSuccess();
    void doNimUpdateMsg();
    Json::Value getExcludeObjects();
    Json::Value getIndepMatlInfo();
    int setLocalPrintId(QString id, QString jobName);
    void setMqttConnectInfo(AppRegInfo info);
    void uploadDelayVideo(QString file);

    // Target methods
    void doNimConnected();
    bool checkNetworkConnection();
    void setDelayVideoInfo();
};

// UNPROMOTED-CTX: sibling definitions from app_client_w7/w10
void AppClient::appFastUpdateStatus() {
    if (m_connected) {
        pthread_mutex_lock(&m_quickPostMutex);
        m_quickPost = true;
        pthread_mutex_unlock(&m_quickPostMutex);
    }
}

// UNPROMOTED-CTX: slotAccountCleared
void AppClient::slotAccountCleared() {
    qCritical() << __FUNCTION__ << "account info cleared by domain manager (device unbound)";
    m_accountCleared = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(true);
    }
    emit sigGetUserInfoResult(-2);
}

// UNPROMOTED-CTX: emitRegisterSuccess
void AppClient::emitRegisterSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    m_tidReg = 0;
    m_isCnt = true;
    if (m_domainMgr != NULL) {
        m_domainMgr->setAccelerate(false);
    }
    emit sig_regSuccess();
}

// UNPROMOTED-CTX: doDownloadUserSuccess
void AppClient::doDownloadUserSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    emit tellMainFlashUserThum();
    m_downloadingUser = false;
}

// UNPROMOTED-CTX: doNimUpdateMsg
void AppClient::doNimUpdateMsg() {
    m_str2cc = "";
    appStartPostStatus();
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
}

// UNPROMOTED-CTX: getExcludeObjects
Json::Value AppClient::getExcludeObjects() {
    Json::Value arr(Json::arrayValue);
    if (Print::instPrint == NULL) {
        return arr;
    }
    QList<EXCLUDE_OBJECT> list = Print::instPrint->m_excludeObjects;
    for (int i = 0; i < list.size(); ++i) {
        if (list.at(i).excluded) {
            arr.append(Json::Value(list.at(i).name));
        }
    }
    return arr;
}

// UNPROMOTED-CTX: getIndepMatlInfo
Json::Value AppClient::getIndepMatlInfo() {
    Json::Value obj;
    obj["stateAction"] = 0;
    obj["stateStep"] = 0;
    std::string filament = getConfigFile()->configFile()->getFilament();
    obj["materialName"] = filament;
    obj["materialColor"] = "";
    if (obj.isNull()) {
        return Json::Value(Json::nullValue);
    }
    return obj;
}

// UNPROMOTED-CTX: setLocalPrintId
int AppClient::setLocalPrintId(QString id, QString jobName) {
    m_i3fc = 0;
    m_s424 = "";
    AppRegInfo info;
    getAppRegInfo(info);
    m_s218 = id.toStdString();
    m_s220 = info.s10;
    m_s21c = info.s34;
    m_s224 = jobName.toStdString();
    m_timer3f8->stop();
    m_timer3f8->start(1000);
    return 0;
}

// UNPROMOTED-CTX: setMqttConnectInfo
void AppClient::setMqttConnectInfo(AppRegInfo info) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (m_mqttManager == NULL) {
        return;
    }
    m_mqttRegInfo.server = info.s60;
    m_mqttRegInfo.sn = info.s10;
    m_mqttRegInfo.gTopic = info.s6c;
    m_mqttRegInfo.mqttName = info.s68;
    m_mqttRegInfo.mqttPassword = info.s64;
    m_mqttRegInfo.deviceId = info.s38;
    m_mqttRegInfo.pTopic = info.s70;
    m_mqttRegInfo.s8 = info.s78;
    m_mqttRegInfo.s7 = info.s7c;
    m_mqttRegInfo.s9 = info.s34;
    m_mqttManager->setRegInfo(m_mqttRegInfo);
    m_mqttManager->startConnectMqttAsync();
    std::cout << "m_mqttManaget successful" << std::endl;
}

// UNPROMOTED-CTX: uploadDelayVideo
void AppClient::uploadDelayVideo(QString file) {
    m_qstr3e0 = file;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x400000);
    if (pthread_create(&tid, &attr, delayVideoUploadThread, this) != 0) {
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

// ADDRESS: FIRMWAREEXE 0x001b84f4
// SYMBOL: _ZN9AppClient14doNimConnectedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
void AppClient::doNimConnected() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    std::cout << "\xe8\xa7\xa6\xe5\x8f\x91\xe7\x99\xbb\xe5\xbd\x95\xe6\x88\x90\xe5\x8a\x9f" << std::endl;
    m_mutex34c.lock();
    m_str2cc = "";
    m_strUploadStatus = "";
    m_mutex34c.unlock();
    m_connected = true;
    emit tellMainConnect();
    downloadUserInfo();
    startPostStatus();
    MainWindow::instMainWindow->m_serverListener->setBindStatus(true);
    if (m_httpCmdManager != NULL) {
        AppRegInfo info;
        getAppRegInfo(info);
        unsigned long long lastMsgId = getConfigFile()->configFile()->getCmdLastMsgId();
#line 1122 "../source/app/appClient.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << "mqtt connected, set online and keep ack flush";
#line 451 "src/firmwareexe/app_client_w11.cpp"
        m_httpCmdManager->setMqttOnline(true);
        m_httpCmdManager->start(getBaseUrl(), info.s34, info.s10, lastMsgId);
    }
    if (m_domainMgr != NULL) {
        m_domainMgr->requestRefreshNow();
    }
}

// ADDRESS: FIRMWAREEXE 0x001b69e4
// SYMBOL: _ZN9AppClient22checkNetworkConnectionEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=28
bool AppClient::checkNetworkConnection() {
    std::string url = getConfigFile()->configFile()->getPlatformHealthxUrl();
    std::string response = "";
    int ret = m_netMgr->get(url, response);
    qDebug() << __FUNCTION__ << "rsp: " << QString().fromStdString(response) << "ret : " << ret;
    bool ok = QString().fromStdString(response).contains("success") &&
              QString().fromStdString(response).contains("ok");
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "checkNetworkConnection: " << ok;
    return ok;
}

// ADDRESS: FIRMWAREEXE 0x001c21b8
// SYMBOL: _ZN9AppClient17setDelayVideoInfoEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=30
void AppClient::setDelayVideoInfo() {
    AppPostStatus status;
    getAppPostStatus(status);
    m_delayVideoInfo.jobID = status.printingInfo.s0;
    m_delayVideoInfo.authToken = status.s14;
    m_delayVideoInfo.deviceId = status.s04;
    m_delayVideoInfo.s_3 = status.s08;
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.jobID: " << QString().fromStdString(m_delayVideoInfo.jobID);
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.authToken: " << QString().fromStdString(m_delayVideoInfo.authToken);
    qDebug() << __FUNCTION__ << "m_delayVideoInfo.deviceId: " << QString().fromStdString(m_delayVideoInfo.deviceId);
    std::cout << "------------set job id is" << m_delayVideoInfo.jobID << std::endl;
}
