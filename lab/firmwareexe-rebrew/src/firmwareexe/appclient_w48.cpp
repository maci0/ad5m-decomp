#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <atomic>
#include <deque>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTimer>
#include <QtCore/QUuid>
#include <QtGui/QWidget>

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
    uint8_t pad_[0x18];
    Value(ValueType type = nullValue);
    Value(int value);
    Value(const char *value);
    Value(const std::string &value);
    Value(const Value &other);
    Value(Value &&other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    int asInt() const;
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
    ~Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
}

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

struct AppDelayVideoInfo {
    std::string jobID, authToken, deviceId, s_3, s_4;
};

struct PrintSetInfo {
    std::string m_s0;
    float m_progress;
    int m_f08;
    int m_layer;
    int m_f10;
    int m_f14;
    int m_f18;
    int m_f1c;
    float m_f20;
    int m_chamberFan;
    int m_f28;
    float m_f2c;
    std::string m_s1;
    std::string m_s2;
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

class GlobalDomainManager;
class HttpCmdManager;
class MqttManager;
class NimManager;

class Print {
public:
    static Print *instPrint;
    void getPrintSetInfo(PrintSetInfo &info);
};

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_00[0x1b8];
    int m_i1b8;
    int m_i1bc;
    bool m_b1c0;
    uint8_t pad_1c1[3];
    float m_f1c4;
    QString getPrintFileName();
};

class SerialObject {
public:
    float getCurrentPrintFilamentLength();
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
}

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

    virtual ~AppClient();
    std::string getBaseUrl();
    std::string getJobId();
    void getAppRegInfo(AppRegInfo &info);
    void uploadOssFileList();
    bool refreshAuthToken();
    void setMqttConnectInfo(AppRegInfo info);

    void getPrintingInfo(AppPrintingInfo &info);
    void doRegSuccess();
    std::string getUserThumName();
    int postWithTokenRetry(const std::string &url, const std::string &body, std::string &rsp, int &code);
    void doDeviceSliceCancel();
};

// UNPROMOTED: FIRMWAREEXE 0x001b233c
// UNPROMOTED_SYMBOL: _ZN9AppClient15getPrintingInfoER15AppPrintingInfo
void AppClient::getPrintingInfo(AppPrintingInfo &info) {
    m_printingMutex.lock();
    if (Print::instPrint != 0) {
        MainWindow *mw = MainWindow::instMainWindow;
        if (mw->m_b1c0) {
            m_printingInfo.u10 = (int)((float)mw->m_i1bc * (1.0 - (double)mw->m_f1c4));
        } else {
            m_printingInfo.u10 = 0;
        }
        m_printingInfo.u1 = mw->m_i1b8;
        m_printingInfo.u0 = mw->m_f1c4;
        m_printingInfo.u11 = mw->m_i1b8;
        m_printingInfo.s3 = QFileInfo(mw->getPrintFileName()).fileName().toStdString();
        m_printingInfo.u12 = m_serial->getCurrentPrintFilamentLength();
        PrintSetInfo setInfo;
        Print::instPrint->getPrintSetInfo(setInfo);
        m_printingInfo.u2 = setInfo.m_layer;
        m_printingInfo.u3 = setInfo.m_f10;
        m_printingInfo.u4 = setInfo.m_f14;
        m_printingInfo.u5 = setInfo.m_f18;
        m_printingInfo.u6 = setInfo.m_f1c;
        m_printingInfo.u7 = setInfo.m_f20;
        m_printingInfo.u8 = setInfo.m_chamberFan;
        m_printingInfo.u9 = setInfo.m_f28;
        m_printingInfo.s0 = getJobId();
        m_printingInfo.s4 = setInfo.m_s1;
        m_printingInfo.s5 = setInfo.m_s2;
        m_printingInfo.u14 = setInfo.m_f2c;
    } else {
        m_printingInfo.s0 = "";
        m_printingInfo.u0 = 0.0f;
        m_printingInfo.u1 = 0;
        m_printingInfo.u10 = 0;
        m_printingInfo.u11 = 0;
        m_printingInfo.s3 = "";
        m_printingInfo.u12 = 0.0f;
        m_printingInfo.u7 = 0.0f;
        m_printingInfo.u2 = 0;
        m_printingInfo.u3 = 0;
        m_printingInfo.u4 = 0;
        m_printingInfo.u5 = 0;
        m_printingInfo.u6 = 0;
        m_printingInfo.u8 = 0;
        m_printingInfo.u9 = 0;
        m_printingInfo.s4 = "";
        m_printingInfo.s5 = "";
        m_printingInfo.u14 = 0.0f;
    }
    m_printingInfo.s1 = "";
    m_printingInfo.u13 = 0.0f;
    info = m_printingInfo;
    m_printingMutex.unlock();
}

// UNPROMOTED: FIRMWAREEXE 0x001b7270
// UNPROMOTED_SYMBOL: _ZN9AppClient12doRegSuccessEv
void AppClient::doRegSuccess() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__;
    if (getConfigFile()->configFile()->getLanModeStatus()) {
#line 1019 "../source/app/appClient.cpp"
        qDebug() << __FUNCTION__ << __LINE__ << " is Lan mode";
#line 301 "src/firmwareexe/appclient_w48.cpp"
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
#line 362 "src/firmwareexe/appclient_w48.cpp"
                if (refreshAuthToken()) {
                    continue;
                }
            }
        }
        return 0;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001c9ed4
// SYMBOL: _ZN9AppClient19doDeviceSliceCancelEv
void AppClient::doDeviceSliceCancel() {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(m_sliceTaskId);
    std::vector<std::string> headers;
    headers.push_back("authToken: " + m_appRegInfo.s34);
    std::string rsp;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/cancel?sliceTaskId=" + m_sliceTaskId;
    m_netMgr->get(url, headers, rsp);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(rsp);
}
