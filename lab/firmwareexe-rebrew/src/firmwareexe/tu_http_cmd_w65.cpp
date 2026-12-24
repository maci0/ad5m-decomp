#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>
#include <deque>
#include <exception>
#include <set>
#include <sstream>
#include <stack>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_http_cmd_w65_rodata_anchor() { return __func__; }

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
typedef unsigned int ArrayIndex;
typedef unsigned long long UInt64;

class Value {
public:
    Value(ValueType type = nullValue);
    Value(UInt64 value);
    Value(const std::string &value);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);

    Value &operator[](const char *key);
    const Value &operator[](const char *key) const;
    const Value &operator[](ArrayIndex index) const;
    Value &append(const Value &value);

    bool isMember(const char *key) const;
    bool isBool() const;
    bool isInt() const;
    bool isUInt() const;
    bool isInt64() const;
    bool isUInt64() const;
    bool isString() const;
    bool isArray() const;
    bool isObject() const;

    const char *asCString() const;
    std::string asString() const;
    int asInt() const;
    unsigned int asUInt() const;
    int64_t asInt64() const;
    uint64_t asUInt64() const;
    bool asBool() const;
    ArrayIndex size() const;

private:
    int64_t pad_[3];
};

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    bool features_[4];
    bool collectComments_;
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
} // namespace Json

class AppNetworkManager {
public:
    explicit AppNetworkManager(long timeout);
    uint8_t pad[32];
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
    int post(const std::string &url, const std::vector<std::string> &headers,
             const std::string &body, std::string &response);
};

class Config {
public:
    void setCmdLastMsgId(unsigned long long id);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

static std::string joinHeaders(const std::vector<std::string> &headers) {
    std::string result;
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i > 0) {
            result += "; ";
        }
        result += headers[i];
    }
    return result;
}

class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };

    volatile bool m_stop;           // +0x08
    volatile bool m_mqttOnline;     // +0x09
    pthread_t m_thread;             // +0x0c
    volatile bool m_threadStarted;  // +0x10
    QMutex m_mutex;                 // +0x14
    std::vector<AckItem> m_acks;    // +0x18
    std::string m_baseUrl;          // +0x24
    std::string m_authToken;        // +0x28
    std::string m_clientId;         // +0x2c
    uint64_t m_cmdLastMsgId;        // +0x30
    uint32_t m_pollIntervalSec;     // +0x38
    uint64_t m_lastPullMs;          // +0x40
    uint64_t m_lastHeartbeatMs;     // +0x48
    AppNetworkManager *m_net;       // +0x50

    explicit HttpCmdManager(QObject *parent = 0);
    virtual ~HttpCmdManager();

    bool isMqttOnline();
    bool getRequestInfo(std::string &a, std::string &b, std::string &c);
    void buildCommonHeaders(std::vector<std::string> &headers);
    void doFlushAcks();
    void stop();
    void setMqttOnline(bool online);
    void updateAuthToken(const std::string &token);
    void ackMsg(const std::string &a, const std::string &b, const std::string &c,
                const std::string &d, const std::string &e);
    void doPullCmdList();
    void start(const std::string &baseUrl, const std::string &authToken,
               const std::string &clientId, uint64_t lastMsgId);
    bool doHeartbeat();
    void threadLoop();
    static void *httpCmdThread(void *arg);
    void sigCmdMsg(std::string msg);
};

// CONTEXT-ONLY (already matched @ 0x001d58e0)
bool HttpCmdManager::isMqttOnline() {
    QMutexLocker locker(&m_mutex);
    return m_mqttOnline;
}

// CONTEXT-ONLY (already matched @ 0x001d5964)
bool HttpCmdManager::getRequestInfo(std::string &a, std::string &b, std::string &c) {
    QMutexLocker locker(&m_mutex);
    a = m_baseUrl;
    b = m_authToken;
    c = m_clientId;
    return !a.empty() && !b.empty();
}

// CONTEXT-ONLY (already matched @ 0x001d5a40)
HttpCmdManager::HttpCmdManager(QObject *parent)
    : QObject(parent),
      m_stop(false),
      m_mqttOnline(false),
      m_thread(0),
      m_threadStarted(false),
      m_mutex(QMutex::NonRecursive),
      m_cmdLastMsgId(0),
      m_pollIntervalSec(3),
      m_lastPullMs(0),
      m_lastHeartbeatMs(0),
      m_net(new AppNetworkManager(10)) {}

// CONTEXT-ONLY (already matched @ 0x001d5afc)
void HttpCmdManager::buildCommonHeaders(std::vector<std::string> &headers) {
    std::string token;
    std::string clientId;
    {
        QMutexLocker locker(&m_mutex);
        token = m_authToken;
        clientId = m_clientId;
    }
    headers.clear();
    headers.push_back(std::string("Content-Type: application/json"));
    if (!token.empty()) {
        headers.push_back("authToken: " + token);
    }
    if (!clientId.empty()) {
        headers.push_back("clientId: " + clientId);
    }
}

// CONTEXT-ONLY (from wip_w56/httpcmd_flush_w56.cpp, VA 0x001d5df8)
void HttpCmdManager::doFlushAcks() {
    std::vector<AckItem> pending;
    {
        QMutexLocker locker(&m_mutex);
        if (m_acks.empty()) {
            return;
        }
        pending.swap(m_acks);
    }

    std::string baseUrl;
    std::string authToken;
    std::string clientId;
    {
        QMutexLocker locker(&m_mutex);
        baseUrl = m_baseUrl;
        authToken = m_authToken;
        clientId = m_clientId;
    }

    if (baseUrl.empty() || authToken.empty()) {
        qDebug() << __FUNCTION__ << 558 << "invalid params, drop acks count=" << pending.size();
        return;
    }

    Json::Value root(Json::nullValue);
    Json::Value arr(Json::arrayValue);
    for (size_t i = 0; i < pending.size(); ++i) {
        Json::Value item(Json::nullValue);
        item["msgId"] = pending[i].a;
        item["from"] = pending[i].b;
        item["stage"] = pending[i].c;
        item["errorCode"] = pending[i].d;
        item["errorMsg"] = pending[i].e;
        arr.append(item);
    }
    root["acks"] = arr;

    Json::FastWriter writer;
    std::string body = writer.write(root);

    std::string url = baseUrl + "/api/v2/external/truck/cmd/ack";
    std::vector<std::string> headers;
    buildCommonHeaders(headers);

    qDebug() << __FUNCTION__ << 583
             << "ack req: " << QString::fromStdString(url)
             << " headers: " << QString::fromStdString(joinHeaders(headers))
             << " body: " << QString::fromStdString(body);

    std::string rsp;
    int ret = m_net->post(url, headers, body, rsp);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 590 << "ack post failed, ret: " << ret << ", retry once";
        usleep(200000);
        rsp.clear();
        ret = m_net->post(url, headers, body, rsp);
    }

    qDebug() << __FUNCTION__ << 596 << "ack rsp: " << QString::fromStdString(rsp);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 600 << "ack post failed after retry, ret: " << ret << ", drop acks count=" << pending.size();
        return;
    }

    Json::Value rspRoot;
    Json::Reader reader;
    if (!reader.parse(rsp, rspRoot) ||
        !rspRoot.isMember("code") ||
        !rspRoot["code"].isInt() ||
        rspRoot["code"].asInt() != 0) {
        qDebug() << __FUNCTION__ << 609 << "ack response not ok, drop acks count=" << pending.size();
        return;
    }

    uint64_t maxMsgId = 0;
    for (size_t i = 0; i < pending.size(); ++i) {
        uint64_t id = strtoull(pending[i].a.c_str(), NULL, 10);
        if (id > maxMsgId) {
            maxMsgId = id;
        }
    }

    if (maxMsgId > 0) {
        QMutexLocker locker(&m_mutex);
        if (maxMsgId > m_cmdLastMsgId) {
            m_cmdLastMsgId = maxMsgId;
            getConfigFile()->configFile()->setCmdLastMsgId(m_cmdLastMsgId);
            qDebug() << __FUNCTION__ << 627 << "ack sent ok, advance lastMsgId=" << m_cmdLastMsgId << ", persist to flash";
        }
    }

    qDebug() << __FUNCTION__ << 631 << "ack sent ok, count: " << pending.size();
}

// CONTEXT-ONLY (already matched @ 0x001d7884)
void HttpCmdManager::stop() {
    m_stop = true;
    if (m_thread != 0) {
        pthread_join(m_thread, NULL);
        m_thread = 0;
    }
    m_threadStarted = false;
    qDebug() << __FUNCTION__ << 160 << "http cmd thread stopped";
}

// CONTEXT-ONLY (already matched @ 0x001d7a48 / 0x001d7d14)
HttpCmdManager::~HttpCmdManager() {
    stop();
    delete m_net;
    m_net = 0;
}

// CONTEXT-ONLY (already matched @ 0x001d7d28)
void HttpCmdManager::setMqttOnline(bool online) {
    QMutexLocker locker(&m_mutex);
    m_mqttOnline = online;
    if (!online) {
        m_lastPullMs = 0;
    }
    qDebug() << __FUNCTION__ << 170 << "mqtt online=" << online;
}

// ADDRESS: FIRMWAREEXE 0x001d7fa0
// SYMBOL: _ZN14HttpCmdManager15updateAuthTokenERKSs
void HttpCmdManager::updateAuthToken(const std::string &token) {
    if (token.empty()) {
        qDebug() << __FUNCTION__ << 183 << "invalid token, ignore";
        return;
    }

    QMutexLocker locker(&m_mutex);
    if (m_authToken == token) {
        return;
    }
    m_authToken = token;
    qDebug() << __FUNCTION__ << 191 << "authToken updated: " << QString::fromStdString(m_authToken);
}

// CONTEXT-ONLY (already matched @ 0x001d848c)
void HttpCmdManager::ackMsg(const std::string &a, const std::string &b, const std::string &c,
                            const std::string &d, const std::string &e) {
    if (a.empty()) {
        return;
    }
    AckItem item;
    item.a = a;
    item.b = b;
    item.c = c;
    item.d = d;
    item.e = e;
    {
        QMutexLocker locker(&m_mutex);
        m_acks.push_back(item);
        m_lastHeartbeatMs++;
    }
    qDebug() << __FUNCTION__ << 212
             << "ack queued: msgId=" << QString::fromStdString(a)
             << " from=" << QString::fromStdString(b)
             << " stage=" << QString::fromStdString(c);
}

// UNPROMOTED: FIRMWAREEXE 0x001d8b18
// UNPROMOTED_SYMBOL: _ZN14HttpCmdManager13doPullCmdListEv
void HttpCmdManager::doPullCmdList() {
    std::string baseUrl;
    std::string authToken;
    std::string clientId;
    {
        QMutexLocker locker(&m_mutex);
        baseUrl = m_baseUrl;
        authToken = m_authToken;
        clientId = m_clientId;
    }

    if (baseUrl.empty() || authToken.empty()) {
        return;
    }

    std::set<std::string> seenCmdIds;
    int page = 0;
    bool hasMore = true;

    do {
        page++;
        uint64_t lastMsgId;
        {
            QMutexLocker locker(&m_mutex);
            lastMsgId = m_cmdLastMsgId;
        }

        std::string url = baseUrl + "/api/v2/external/truck/cmd/list" + "?size=";
        std::stringstream sizeOss;
        sizeOss << 20;
        url += sizeOss.str();
        if (lastMsgId != 0) {
            std::stringstream idOss;
            idOss << lastMsgId;
            url += "&lastMsgId=" + idOss.str();
        }

        std::vector<std::string> headers;
        buildCommonHeaders(headers);

        qDebug() << __FUNCTION__ << 435 << "pull cmd list req: " << QString::fromStdString(url)
                 << " headers: " << QString::fromStdString(joinHeaders(headers));

        std::string rsp;
        int ret = m_net->get(url, headers, rsp);

        qDebug() << __FUNCTION__ << 440 << "pull cmd list rsp: " << QString::fromStdString(rsp);

        if (ret != 0) {
            qDebug() << __FUNCTION__ << 442 << "pull cmd list failed, ret: " << ret;
            break;
        }

        Json::Value root;
        Json::Reader reader;
        if (!reader.parse(rsp, root, true)) {
            qDebug() << __FUNCTION__ << 450 << "pull cmd list parse failed";
            break;
        }

        if (!root.isMember("code") || !root["code"].isInt() || root["code"].asInt() != 0) {
            qDebug() << __FUNCTION__ << 455 << "pull cmd list response code != 0";
            break;
        }

        Json::Value data;
        if (root.isMember("data") && root["data"].isObject()) {
            data = root["data"];
        }

        if (data.isMember("cmds") && data["cmds"].isArray()) {
            const Json::Value &cmds = data["cmds"];
            for (Json::ArrayIndex i = 0; i < cmds.size(); ++i) {
                const Json::Value &item = cmds[i];
                if (!item.isObject()) {
                    continue;
                }

                std::string cmdIdStr;
                uint64_t cmdId = 0;
                if (item.isMember("cmdId")) {
                    const Json::Value &v = item["cmdId"];
                    if (v.isUInt64()) {
                        cmdId = v.asUInt64();
                    } else if (v.isString()) {
                        cmdId = strtoull(v.asCString(), NULL, 10);
                    } else if (v.isUInt()) {
                        cmdId = v.asUInt();
                    } else if (v.isInt64()) {
                        int64_t tmp = v.asInt64();
                        if (tmp >= 0) {
                            cmdId = static_cast<uint64_t>(tmp);
                        }
                    }

                    if (item["cmdId"].isString()) {
                        cmdIdStr = item["cmdId"].asString();
                    } else if (cmdId != 0) {
                        std::stringstream idOss;
                        idOss << cmdId;
                        cmdIdStr = idOss.str();
                    }
                }

                Json::Value cmdObj;
                if (item.isMember("cmd")) {
                    if (item["cmd"].isObject()) {
                        cmdObj = item["cmd"];
                    } else if (item["cmd"].isString()) {
                        cmdObj["cmd"] = item["cmd"];
                        if (item.isMember("args")) {
                            cmdObj["args"] = item["args"];
                        }
                    }
                }

                if (cmdIdStr.empty()) {
                    continue;
                }
                if (seenCmdIds.count(cmdIdStr) != 0) {
                    continue;
                }
                seenCmdIds.insert(cmdIdStr);

                if (cmdId > lastMsgId) {
                    lastMsgId = cmdId;
                }

                Json::Value emitObj(cmdObj);
                emitObj["cmdId"] = Json::Value(static_cast<Json::UInt64>(cmdId));
                Json::FastWriter writer;
                sigCmdMsg(writer.write(emitObj));
            }
        }

        hasMore = false;
        if (data.isMember("hasMore") && data["hasMore"].isBool()) {
            hasMore = data["hasMore"].asBool();
        }

        qDebug() << __FUNCTION__ << 531
                 << "page " << page
                 << " pulled, maxMsgId=" << QString::number(lastMsgId, 10)
                 << ", hasMore=" << hasMore;

    } while (page < 5 && hasMore);
}

// CONTEXT-ONLY (already matched @ 0x001dada4)
void HttpCmdManager::start(const std::string &baseUrl, const std::string &authToken,
                           const std::string &clientId, uint64_t lastMsgId) {
    if (baseUrl.empty() || authToken.empty()) {
        qCritical() << __FUNCTION__ << 99 << "invalid params: baseUrl or authToken is empty";
        return;
    }

    {
        QMutexLocker locker(&m_mutex);
        m_baseUrl = baseUrl;
        m_authToken = authToken;
        m_clientId = clientId;
        if (lastMsgId != 0) {
            m_cmdLastMsgId = lastMsgId;
        }
        m_stop = false;
    }

    if (m_threadStarted) {
        qDebug() << __FUNCTION__ << 117 << "already running, update params only";
        qDebug() << __FUNCTION__ << 118 << "baseUrl=" << QString::fromStdString(m_baseUrl);
        qDebug() << __FUNCTION__ << 119 << "authToken=" << QString::fromStdString(m_authToken);
        qDebug() << __FUNCTION__ << 120 << "clientId=" << QString::fromStdString(m_clientId);
        qDebug() << __FUNCTION__ << 121 << "lastMsgId=" << lastMsgId;
        return;
    }

    if (m_thread != 0) {
        qDebug() << __FUNCTION__ << 127 << "old thread exists, wait it exit";
        pthread_join(m_thread, NULL);
        m_thread = 0;
    }

    qDebug() << __FUNCTION__ << 132 << "baseUrl=" << QString::fromStdString(m_baseUrl);
    qDebug() << __FUNCTION__ << 133 << "authToken=" << QString::fromStdString(m_authToken);
    qDebug() << __FUNCTION__ << 134 << "clientId=" << QString::fromStdString(m_clientId);

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);

    if (pthread_create(&m_thread, &attr, httpCmdThread, this) != 0) {
        qCritical() << __FUNCTION__ << 141 << "create http cmd pthread error";
        pthread_attr_destroy(&attr);
        m_thread = 0;
        return;
    }

    pthread_attr_destroy(&attr);
    m_threadStarted = true;
    qDebug() << __FUNCTION__ << 148 << "http cmd thread started";
}

// ADDRESS: FIRMWAREEXE 0x001dc5d8
// SYMBOL: _ZN14HttpCmdManager11doHeartbeatEv
bool HttpCmdManager::doHeartbeat() {
    std::string baseUrl;
    std::string authToken;
    std::string clientId;
    {
        QMutexLocker locker(&m_mutex);
        baseUrl = m_baseUrl;
        authToken = m_authToken;
        clientId = m_clientId;
    }

    if (baseUrl.empty() || authToken.empty()) {
        return false;
    }

    std::string url = baseUrl + "/api/v2/external/truck/cmd/heartbeat";
    std::vector<std::string> headers;
    buildCommonHeaders(headers);

    qDebug() << __FUNCTION__ << 331 << "heartbeat req: " << QString::fromStdString(url)
                << " headers: " << QString::fromStdString(joinHeaders(headers));

    std::string rsp;
    int ret = m_net->post(url, headers, "", rsp);

    qDebug() << __FUNCTION__ << 336 << "heartbeat rsp: " << QString::fromStdString(rsp);

    if (ret != 0) {
        qDebug() << __FUNCTION__ << 338 << "heartbeat post failed, ret: " << ret;
        return false;
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(rsp, root)) {
        qDebug() << __FUNCTION__ << 346 << "heartbeat parse failed";
        return false;
    }

    if (!root.isMember("code") || !root["code"].isInt() || root["code"].asInt() != 0) {
        qDebug() << __FUNCTION__ << 351 << "heartbeat response code != 0";
        return false;
    }

    Json::Value data;
    if (root.isMember("data") && root["data"].isObject()) {
        data = root["data"];
    }

    bool hasCmd = false;
    if (data.isMember("hasCmd") && data["hasCmd"].isBool()) {
        hasCmd = data["hasCmd"].asBool();
    } else if (data.isMember("hasMore") && data["hasMore"].isBool()) {
        hasCmd = data["hasMore"].asBool();
    }

    int pullInterval = 3;
    if (data.isMember("pullInterval")) {
        if (data["pullInterval"].isInt()) {
            pullInterval = data["pullInterval"].asInt();
        } else if (data["pullInterval"].isUInt()) {
            pullInterval = (int)data["pullInterval"].asUInt();
        } else if (data["pullInterval"].isString()) {
            pullInterval = atoi(data["pullInterval"].asCString());
        }
    }

    if (pullInterval < 1 || pullInterval > 600) {
        pullInterval = 3;
    }

    {
        QMutexLocker locker(&m_mutex);
        m_pollIntervalSec = pullInterval;
    }

    qDebug() << __FUNCTION__ << 386 << "heartbeat ok: hasCmd=" << hasCmd
             << " pullInterval=" << pullInterval;

    return hasCmd;
}

// UNPROMOTED: FIRMWAREEXE 0x001dd80c
// UNPROMOTED_SYMBOL: _ZN14HttpCmdManager10threadLoopEv
void HttpCmdManager::threadLoop() {
    qDebug() << __FUNCTION__ << 231 << "http cmd thread loop start";
    while (!m_stop) {
        try {
            int intervalSec;
            uint64_t savedHeartbeatMs;
            {
                QMutexLocker locker(&m_mutex);
                intervalSec = m_pollIntervalSec;
                savedHeartbeatMs = m_lastHeartbeatMs;
            }
            if (intervalSec < 1 || intervalSec > 600) {
                intervalSec = 3;
            }

            doFlushAcks();

            bool online;
            {
                QMutexLocker locker(&m_mutex);
                online = m_mqttOnline;
            }
            if (!online) {
                struct timeval tv;
                gettimeofday(&tv, 0);
                uint64_t nowMs = (uint64_t)((int64_t)tv.tv_sec * 1000LL + tv.tv_usec / 1000);
                bool needPull = false;
                {
                    QMutexLocker locker(&m_mutex);
                    int pollSec = m_pollIntervalSec;
                    if (pollSec < 1 || pollSec > 600) {
                        pollSec = 3;
                    }
                    if (m_lastPullMs == 0 || (nowMs - m_lastPullMs) >= (uint64_t)pollSec * 1000ULL) {
                        needPull = true;
                    }
                }
                if (needPull) {
                    if (doHeartbeat()) {
                        doPullCmdList();
                    }
                    QMutexLocker locker(&m_mutex);
                    m_lastPullMs = nowMs;
                }
            }

            int loops = intervalSec * 10;
            for (int i = 0; i < loops && !m_stop; ++i) {
                usleep(100000);
                QMutexLocker locker(&m_mutex);
                if (m_lastHeartbeatMs != savedHeartbeatMs) {
                    break;
                }
            }
        } catch (const std::exception &e) {
            qCritical() << __FUNCTION__ << 302 << "exception: " << QString::fromStdString(e.what());
        } catch (...) {
            qCritical() << __FUNCTION__ << 304 << "unknown exception";
        }
    }
    m_stop = false;
    qDebug() << __FUNCTION__ << 308 << "http cmd thread loop exit";
}

// CONTEXT-ONLY (already matched @ 0x001ddf80)
void *HttpCmdManager::httpCmdThread(void *arg) {
    if (!arg)
        pthread_exit(0);
    static_cast<HttpCmdManager *>(arg)->threadLoop();
    pthread_exit(0);
}
