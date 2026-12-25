#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <sys/vfs.h>
#include <atomic>
#include <deque>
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
#include <QtCore/QStringList>
#include <QtCore/QUuid>
#include <QtGui/QWidget>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_app_client_w23_rodata_anchor() { return __func__; }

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
    bool isMember(const char *key) const;
    bool isInt() const;
    int asInt() const;
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Reader {
public:
    struct ErrorInfo {
        uint8_t token_[0x0c];
        std::string message_;
        uint8_t extra_[0x04];
    };
    struct Features {
        bool allowComments_;
        bool strictRoot_;
        bool allowDroppedNullPlaceholders_;
        bool allowNumericKeys_;
    };
    typedef std::deque<Value *> Nodes;
    Nodes nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    Features features_;
    bool collectComments_;

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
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
extern void *appRegThread(void *arg);
extern void *appLocalIDThread(void *arg);

class Config {
public:
    void setPowerStatus(bool status);
    void setPowerDelayTime(int sec);
    unsigned long long getCmdLastMsgId();
    std::string getPrinterName();
    std::string getFilament();
    std::string getPlatformHealthxUrl();
    bool getLanModeStatus();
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
    void setAppRegInfo(AppRegInfo &info);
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
    void uploadOssFileList();
    bool refreshAuthToken();

    // Sibling TU context (from app_client_w7/w10/w11)
    void slotAccountCleared();
    void emitRegisterSuccess();
    void doDownloadUserSuccess();
    void doNimUpdateMsg();
    Json::Value getExcludeObjects();
    Json::Value getIndepMatlInfo();
    int setLocalPrintId(QString id, QString jobName);
    void setMqttConnectInfo(AppRegInfo info);
    void uploadDelayVideo(QString file);

    // Wave 23 targets
    void doRegSuccess();
    std::string getUserThumName();
    int appStartRegister();
    int postWithTokenRetry(const std::string &url, const std::string &body, std::string &rsp, int &code);
    void slotCheckLocalPrintId();
    void doDeviceSliceCancel();
};

// UNPROMOTED-CTX: sibling definitions from app_client_w7/w10/w11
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

// UNPROMOTED: FIRMWAREEXE 0x001b7270
// UNPROMOTED_SYMBOL: _ZN9AppClient12doRegSuccessEv
void AppClient::doRegSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (getConfigFile()->configFile()->getLanModeStatus()) {
#line 1019 "../source/app/appClient.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << " is Lan mode";
#line 420 "src/firmwareexe/app_client_w23.cpp"
        return;
    }
    QString str = QUuid::createUuid().toString();
    str = str.remove('{');
    str = str.remove('}');
    m_s3e4 = (QString("device_") + str.trimmed()).toStdString();
    AppRegInfo info;
    getAppRegInfo(info);
    m_s3e8 = info.s38;
    m_str2cc = "";
    m_strUploadStatus = "";
    m_retryTimes = 0;
    uploadOssFileList();
    setMqttConnectInfo(info);
}

// UNPROMOTED: FIRMWAREEXE 0x001b76a4
// UNPROMOTED_SYMBOL: _ZN9AppClient15getUserThumNameEv
std::string AppClient::getUserThumName() {
    AppRegInfo info;
    getAppRegInfo(info);
    std::string userImage = info.s24;
    if (userImage.empty()) {
        qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "info.UserImage 为空";
        return "";
    }
    try {
        QString fileName = QString::fromStdString(userImage).split("e").last();
        qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "最终头像名：" << fileName;
        return fileName.toStdString();
    } catch (...) {
        qDebug() << __FUNCTION__ << "错误：info.UserImage 已损坏！";
        return "";
    }
}

// ADDRESS: FIRMWAREEXE 0x001ba664
// SYMBOL: _ZN9AppClient16appStartRegisterEv
int AppClient::appStartRegister() {
    qCritical() << "../source/app/appClient.cpp" << __FUNCTION__
                << "tidReg: " << m_tidReg
                << " getAppConnection() : " << m_connected
                << " m_appConnectedStatus: " << m_isCnt;
    if (getBaseUrl().empty()) {
        qDebug() << __FUNCTION__ << "not landed yet, request domain refresh instead of register";
        if (m_domainMgr != NULL) {
            m_domainMgr->setAccelerate(true);
            m_domainMgr->requestRefreshNow();
        }
        return 0;
    }
    if (m_tidReg != 0 || m_isCnt) {
        m_accountCleared = true;
        return 0;
    }
    m_b3ec = true;
    AppRegInfo info;
    getAppRegInfo(info);
    info.s34 = "";
    setAppRegInfo(info);
    m_nimBind = false;
    m_nimOnline = false;
    m_isCnt = false;
    m_stopReg = false;
    m_accountCleared = false;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    size_t stacksize;
    if (pthread_create(&m_tidReg, &attr, appRegThread, this) != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        pthread_attr_destroy(&attr);
        return -1;
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    pthread_detach(m_tidReg);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x001bd4d0
// UNPROMOTED_SYMBOL: _ZN9AppClient18postWithTokenRetryERKSsS1_RSsRi
int AppClient::postWithTokenRetry(const std::string &url, const std::string &body, std::string &rsp, int &code) {
    code = -1;
    for (int attempt = 0; attempt < 2; ++attempt) {
        AppRegInfo info;
        getAppRegInfo(info);
        std::vector<std::string> headers;
        headers.push_back("Content-Type: application/json");
        headers.push_back("authToken: " + info.s34);
        rsp.clear();
        int ret = m_netMgr->post(url, headers, body, rsp);
        if (ret != 0) {
            return ret;
        }
        if (rsp.empty()) {
            return -1;
        }
        Json::Reader reader;
        Json::Value root;
        if (reader.parse(rsp, root)) {
            if (root.isMember("code") && root["code"].isInt()) {
                code = root["code"].asInt();
            }
            if (code == 110001 && attempt == 0) {
#line 941 "../source/app/appClient.cpp"
                qWarning() << __FUNCTION__ << __LINE__ << "device token invalid, try refresh token";
#line 510 "src/firmwareexe/app_client_w23.cpp"
                if (refreshAuthToken()) {
                    continue;
                }
            }
        }
        return 0;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001c11c8
// SYMBOL: _ZN9AppClient21slotCheckLocalPrintIdEv
void AppClient::slotCheckLocalPrintId() {
    if (!m_connected) {
        m_i3fc++;
        if (m_i3fc > 19) {
            m_timer3f8->stop();
            m_i3fc = 0;
        }
        qDebug() << __FUNCTION__ << " no connect app : " << m_i3fc;
        return;
    }
    m_timer3f8->stop();
    m_i3fc = 0;
    AppRegInfo info;
    getAppRegInfo(info);
    m_s220 = info.s10;
    m_s21c = info.s34;
    pthread_t tid;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    if (pthread_create(&tid, &attr, appLocalIDThread, this) != 0) {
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

// UNPROMOTED: FIRMWAREEXE 0x001c9ed4
// UNPROMOTED_SYMBOL: _ZN9AppClient19doDeviceSliceCancelEv
void AppClient::doDeviceSliceCancel() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString::fromStdString(m_sliceTaskId);
    std::vector<std::string> headers;
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/cancel?sliceTaskId=" + m_sliceTaskId;
    m_netMgr->get(url, headers, rsp);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString::fromStdString(rsp);
}
