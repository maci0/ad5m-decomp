#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <atomic>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtCore/QUuid>

static const char *__attribute__((used)) s_appclient_reg_w49_rodata_anchor() { return __func__; }

namespace Json {
class Value {
public:
    uint8_t pad_[0x18];
    ~Value();
};
} // namespace Json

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

struct AppDelayVideoInfo {
    std::string jobID, authToken, deviceId, s_3, s_4;
};

class Config {
public:
    bool getLanModeStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class AppNetworkManager;
class GlobalDomainManager;
class HttpCmdManager;
class MqttManager;
class NimManager;
class SerialObject;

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

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;

    bool m_isCnt;
    uint8_t reserved_09[7];
    AppRegInfo m_appRegInfo;
    AppPostStatus m_appPostStatus;
    std::string m_s198, m_s19c, m_s1a0, m_s1a4, m_s1a8;
    uint32_t m_u1ac;
    AppPrintingInfo m_printingInfo;
    AppDelayVideoInfo m_delayVideoInfo;
    std::string m_s218, m_s21c, m_s220, m_s224, m_s228, m_s22c, m_s230, m_s234;
    ffsdk::Mutex m_mutex238;
    ffsdk::Mutex m_mutex250;
    bool m_nimBind;
    bool m_nimOnline;
    uint8_t reserved_26a;
    bool m_downloadingUser;
    std::atomic<bool> m_stopReg;
    std::atomic<bool> m_accountCleared;
    uint8_t reserved_26e[2];
    NimManager *m_nimManager;
    uint32_t m_u274;
    std::string m_s278, m_s27c;
    uint8_t reserved_280[8];
    std::string m_s288, m_s28c, m_s290;
    uint32_t m_u294;
    MqttManager *m_mqttManager;
    HttpCmdManager *m_httpCmdManager;
    MqttMgrRegInfo m_mqttRegInfo;
    std::string m_strUploadStatus;
    std::string m_str2cc;
    pthread_t m_tidPostStatus;
    int m_downloadProgress;
    uint8_t reserved_2d8[0x04];
    bool m_quickPost;
    uint8_t reserved_2dd[0x03];
    std::string m_baseUrl;
    pthread_mutex_t m_baseUrlMutex;
    GlobalDomainManager *m_domainMgr;
    pthread_t m_tidReg;
    pthread_mutex_t m_regMutex;
    pthread_mutex_t m_mutex31c;
    pthread_mutex_t m_quickPostMutex;
    ffsdk::Mutex m_mutex34c;
    ffsdk::Mutex m_mutex364;
    SerialObject *m_serial;
    pthread_mutex_t m_downloadMutex;
    ffsdk::Mutex m_printingMutex;
    ffsdk::Mutex m_jobMutex;
    std::string m_jobId;
    std::string m_s3cc;
    std::string m_sliceTaskId;
    uint8_t reserved_3d4[12];
    QString m_qstr3e0;
    std::string m_s3e4, m_s3e8;
    bool m_b3ec;
    uint8_t reserved_3ed[7];
    AppNetworkManager *m_netMgr;
    QTimer *m_timer3f8;
    int m_i3fc;
    int m_retryTimes;
    bool m_postStatusThreadExit;
    uint8_t reserved_405[0x03];
    ffsdk::Mutex m_postStatusMutex;
    std::string m_s420, m_s424;
    Json::Value m_json428;
    bool m_connected;
    bool m_getUserInfoRunning;

    void getAppRegInfo(AppRegInfo &info);
    void uploadOssFileList();
    void setMqttConnectInfo(AppRegInfo info);
    void doRegSuccess();
};

// ADDRESS: FIRMWAREEXE 0x001b7270
// SYMBOL: _ZN9AppClient12doRegSuccessEv
void AppClient::doRegSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (getConfigFile()->configFile()->getLanModeStatus()) {
#line 1019 "../source/app/appClient.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << " is Lan mode";
#line 183 "src/firmwareexe/appclient_reg_w49.cpp"
        return;
    }
    QString str = QUuid::createUuid().toString();
    str = str.remove('{');
    str = str.remove('}');
    m_s3e4 = ("device_" + str.trimmed()).toStdString();
    AppRegInfo info;
    getAppRegInfo(info);
    m_s3e8 = info.s38;
    m_str2cc = "";
    m_strUploadStatus = "";
    m_retryTimes = 0;
    uploadOssFileList();
    setMqttConnectInfo(info);
}

void appclient_reg_w49_dispose_sib(const std::string &a, const std::string &b) {
    std::string x = a + b;
    (void)x;
}

