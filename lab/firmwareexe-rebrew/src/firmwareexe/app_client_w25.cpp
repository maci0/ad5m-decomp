#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <atomic>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QWidget>

class QDebug {
    struct Stream {
        inline __attribute__((always_inline)) Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline __attribute__((always_inline)) QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};
inline __attribute__((always_inline)) QDebug qDebug() { return QDebug(QtDebugMsg); }
inline __attribute__((always_inline)) QDebug qCritical() { return QDebug(QtCriticalMsg); }

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_app_client_w25_rodata_anchor() { return __func__; }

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
    bool isString() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer();
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter();
    std::string write(const Value &root);
private:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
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

class GlobalDomainManager;
class NimManager;
class MqttManager;
class HttpCmdManager;
class SerialObject;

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
    void tellMainFlashUserName();
    void tellMainClearUserThum();

    // Wave 25 targets
    void doCloudSliceTaskSame(std::string sliceTaskId);
    bool doUploadStatus(std::string status);
    void downloadUserInfo();
};

extern void *downloadUserInfoThread(void *arg);

// UNPROMOTED: FIRMWAREEXE 0x001c91e4
// UNPROMOTED_SYMBOL: _ZN9AppClient20doCloudSliceTaskSameESs
void AppClient::doCloudSliceTaskSame(std::string sliceTaskId) {
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "sliceTaskId:" << QString().fromStdString(sliceTaskId);
    Json::Value root(Json::nullValue);
    root["sliceTaskId"] = sliceTaskId;
    root["deviceId"] = m_appRegInfo.s38;
    root["result"] = "success";
    Json::FastWriter writer;
    std::string body = writer.write(root);

    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");
    headers.push_back("authToken: " + m_appRegInfo.s34);

    std::string rsp;
    std::string url = getBaseUrl() + "/api/v3/model/orca_job/device/slice_start_return";
    m_netMgr->post(url, headers, body, rsp);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "HTTP rsp:" << QString().fromStdString(rsp);
}

// UNPROMOTED: FIRMWAREEXE 0x001bda0c
// UNPROMOTED_SYMBOL: _ZN9AppClient14doUploadStatusESs
bool AppClient::doUploadStatus(std::string status) {
    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");

    std::string rsp;
    std::string url = getBaseUrl() + "/api/v2/external/truck/firmware/device/status/upload";
    int ret = m_netMgr->post(url, headers, status, rsp);
    qDebug() << __FUNCTION__ << "rsp: " << QString().fromStdString(rsp);
    if (ret != 0) {
        return false;
    }
    if (QString().fromStdString(rsp).indexOf("page not found") != -1 || rsp.empty()) {
        return false;
    }
    Json::Reader reader;
    Json::Value root;
    if (reader.parse(rsp, root) && root.isMember("code") && root["code"].isInt()) {
        if (root["code"].asInt() == 0) {
            return true;
        }
        if (root.isMember("msg") && root["msg"].isString()) {
            std::string msg = root["msg"].asString();
        }
    }
    return false;
}

// ADDRESS: FIRMWAREEXE 0x001b79a8
// SYMBOL: _ZN9AppClient16downloadUserInfoEv
void AppClient::downloadUserInfo() {
    AppRegInfo info;
    getAppRegInfo(info);
    if (!info.s20.empty()) {
        emit tellMainFlashUserName();
    }
    if (info.s24.empty()) {
        return;
    }
    if (m_downloadingUser) {
        qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "m_isDownloadUserInfo: " << m_downloadingUser;
        std::cout << "m_isDownloadUserInfo------" << m_downloadingUser << std::endl;
        return;
    }
    emit tellMainClearUserThum();
    m_downloadingUser = true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    pthread_t tid;
    int ret = pthread_create(&tid, &attr, downloadUserInfoThread, this);
    if (ret != 0) {
        qCritical() << "../source/app/appClient.cpp" << __FUNCTION__ << "create pthread error";
        std::cout << "create pthread error-----------" << std::endl;
        pthread_attr_destroy(&attr);
        m_downloadingUser = false;
        return;
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    qDebug() << "../source/app/appClient.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
}
