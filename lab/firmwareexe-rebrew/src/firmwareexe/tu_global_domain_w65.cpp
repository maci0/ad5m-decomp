// Whole-TU recombination of GlobalDomainManager.cpp (wave 65)
// Targets (ONLY these two carry UNPROMOTED tags):
//   1. 0x001e1334 (2328 B) _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
//   2. 0x001e2908 (8690 B) _ZN19GlobalDomainManager10doPullOnceEv
// All other GlobalDomainManager methods are included as // CONTEXT-ONLY
// in their original VA order so GCC 4.9.4's TU-level ipa-inline & .part.*
// cloning reproduce stock's exact mixed inlining.

#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>
#include <deque>
#include <exception>
#include <stack>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QUrl>

// Prime .rodata .LANCHOR0+0 so __func__/__FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_global_domain_w65_anchor() { return __func__; }

struct region_domains {
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10

    region_domains &operator=(const region_domains &other);
};

namespace Json {
enum ValueType { nullValue = 0 };

class Value {
public:
    Value(ValueType type = nullValue);
    ~Value();
    Value &operator[](const char *key);
    const Value &operator[](const char *key) const;
    bool isMember(const char *key) const;
    bool isNull() const;
    bool isInt() const;
    bool isObject() const;
    bool isArray() const;
    bool isString() const;
    unsigned int size() const;
    int asInt() const;
    std::string asString() const;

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
} // namespace Json

class AppNetworkManager {
public:
    explicit AppNetworkManager(int timeout);
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
};

class Config {
public:
    std::string getUserName();
    std::string getUserImage();
    void setUserInfo(const std::string &name, const std::string &img);
    bool getManualEnvLock();
    std::string getPlatformAppUrl();
    void setRegionDomains(const region_domains &domains);
    void setLastDomainSyncMs(long long ms);
    std::string getBootstrapUrl();
    region_domains getRegionDomains();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class GlobalDomainManager : public QObject {
public:
    static const QMetaObject staticMetaObject;

    volatile bool m_stop;         // +0x08
    volatile pthread_t m_thread;  // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::string m_s18;            // +0x18
    std::string m_deviceId;       // +0x1c
    std::string m_model;          // +0x20
    std::string m_fwVersion;      // +0x24
    region_domains m_domains;     // +0x28
    bool m_forceRefresh;          // +0x3c
    bool m_accelerate;            // +0x3d
    bool m_keepAlive;             // +0x3e
    uint8_t m_pad3f;              // +0x3f
    uint32_t m_failCount;         // +0x40
    uint8_t m_pad44[4];           // +0x44..+0x47
    uint64_t m_nextRefreshMs;     // +0x48
    uint64_t m_rngState;          // +0x50
    uint32_t m_emptyDataCount;    // +0x58
    AppNetworkManager *m_net;     // +0x5c

    explicit GlobalDomainManager(QObject *parent = 0);
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~GlobalDomainManager();

    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
    bool isLanded();
    region_domains getDomains();
    std::string getApiDomain();
    bool isPullDue();
    void sleepUntilDue();
    uint64_t nextRandom();
    uint64_t calcNextRefreshMs();
    uint64_t nextFailBackoffMs();
    void resetEmptyDataCount();
    bool parseDomainResponse(const std::string &resp, region_domains &out, bool &emptyData);
    void stop();
    void requestRefreshNow();
    void setAccelerate(bool enable);
    void setKeepAlive(bool enable);
    void onPullFailed(bool netError);
    bool clearCachedAccountInfo();
    void onEmptyDomainsData();
    void applyExternalDomain(const region_domains &ext);
    void start();
    void doPullOnce();
    void threadLoop();
    static void *domainThread(void *arg);

    void sigDomainChanged(std::string _t1);
    void sigAccountCleared();
};

static inline uint64_t nowMs() {
    struct timeval tv;
    gettimeofday(&tv, 0);
    return static_cast<uint64_t>(tv.tv_sec) * 1000ULL + static_cast<uint64_t>(tv.tv_usec / 1000);
}

// CONTEXT-ONLY: 0x001de8e8 _ZL12domainsEqualRK14region_domainsS1_
static bool domainsEqual(const region_domains &a, const region_domains &b) {
    return a.appUrl == b.appUrl
        && a.sliceWeb == b.sliceWeb
        && a.web == b.web
        && a.version == b.version
        && a.report == b.report;
}

// CONTEXT-ONLY: 0x001deb48 _ZL9urlEncodeRKSs
static std::string urlEncode(const std::string &input) {
    QByteArray encoded = QUrl::toPercentEncoding(QString::fromAscii(input.data(), static_cast<int>(input.length())));
    return std::string(encoded.constData(), encoded.size());
}

// CONTEXT-ONLY: 0x001dec3c _ZN19GlobalDomainManagerC1EP7QObject
GlobalDomainManager::GlobalDomainManager(QObject *parent)
    : QObject(parent),
      m_stop(false),
      m_thread(0),
      m_threadStarted(false),
      m_forceRefresh(false),
      m_accelerate(false),
      m_keepAlive(false),
      m_failCount(0),
      m_nextRefreshMs(0),
      m_rngState(0),
      m_emptyDataCount(0),
      m_net(new AppNetworkManager(10))
{
    m_rngState = nowMs() ^ reinterpret_cast<unsigned long>(this);
}

// CONTEXT-ONLY: 0x001ded40 _ZN19GlobalDomainManager13setDeviceInfoERKSsS1_S1_
void GlobalDomainManager::setDeviceInfo(const std::string &a, const std::string &b, const std::string &c) {
    QMutexLocker locker(&m_mutex);
    m_deviceId = a;
    m_model = b;
    m_fwVersion = c;
}

// CONTEXT-ONLY: 0x001dedfc _ZN19GlobalDomainManager8isLandedEv
bool GlobalDomainManager::isLanded() {
    QMutexLocker locker(&m_mutex);
    return !m_domains.appUrl.empty();
}

// CONTEXT-ONLY: 0x001dee90 _ZN19GlobalDomainManager10getDomainsEv
region_domains GlobalDomainManager::getDomains() {
    QMutexLocker locker(&m_mutex);
    return m_domains;
}

// CONTEXT-ONLY: 0x001defc4 _ZN19GlobalDomainManager12getApiDomainEv
std::string GlobalDomainManager::getApiDomain() {
    QMutexLocker locker(&m_mutex);
    return m_domains.appUrl;
}

// CONTEXT-ONLY: 0x001df064 _ZN19GlobalDomainManager9isPullDueEv
bool GlobalDomainManager::isPullDue() {
    QMutexLocker locker(&m_mutex);
    if (m_stop) {
        return false;
    }
    if (m_forceRefresh) {
        m_forceRefresh = false;
        return true;
    }
    return nowMs() >= m_nextRefreshMs;
}

// CONTEXT-ONLY: 0x001df15c _ZN19GlobalDomainManager13sleepUntilDueEv
void GlobalDomainManager::sleepUntilDue() {
    while (!m_stop) {
        {
            QMutexLocker locker(&m_mutex);
            if (m_forceRefresh) {
                return;
            }
            if (nowMs() >= m_nextRefreshMs) {
                return;
            }
        }
        usleep(500000);
    }
}

// CONTEXT-ONLY: 0x001df264 _ZN19GlobalDomainManager10nextRandomEv
uint64_t GlobalDomainManager::nextRandom() {
    m_rngState = m_rngState * 0x5851f42d4c957f2dULL + 0x14057b7ef767814fULL;
    return m_rngState >> 33;
}

// CONTEXT-ONLY: 0x001df2a8 _ZN19GlobalDomainManager17calcNextRefreshMsEv
uint64_t GlobalDomainManager::calcNextRefreshMs() {
    uint64_t now = nowMs();
    if (m_keepAlive) {
        return now + 30000ULL + nextRandom() % 7500ULL;
    }
    return now + 21600000ULL + nextRandom() % 1800000ULL;
}

// CONTEXT-ONLY: 0x001df3b8 _ZN19GlobalDomainManager17nextFailBackoffMsEv
uint64_t GlobalDomainManager::nextFailBackoffMs() {
    uint64_t delay = 3000;
    for (uint32_t i = 0; i < m_failCount && delay < 15000; ++i) {
        delay <<= 1;
    }
    if (delay > 15000) {
        delay = 15000;
    }
    if (m_failCount < 32) {
        ++m_failCount;
    }
    return delay;
}

// CONTEXT-ONLY: 0x001df420 _ZN19GlobalDomainManager19resetEmptyDataCountEv
void GlobalDomainManager::resetEmptyDataCount() {
    QMutexLocker locker(&m_mutex);
    m_emptyDataCount = 0;
}

// CONTEXT-ONLY: 0x001df4a0 _ZN19GlobalDomainManager19parseDomainResponseERKSsR14region_domainsRb
bool GlobalDomainManager::parseDomainResponse(const std::string &resp,
                                              region_domains &out,
                                              bool &emptyData) {
    emptyData = false;
    if (resp.empty()) {
        return false;
    }
    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(resp, root, true)) {
        return false;
    }
    if (!root.isMember("code") || !root["code"].isInt() || root["code"].asInt() != 0) {
        return false;
    }
    if (!root.isMember("data")) {
        emptyData = true;
        return false;
    }
    const Json::Value &data = root["data"];
    if (data.isNull()
        || ((data.isObject() || data.isArray()) && data.size() == 0)
        || (data.isString() && data.asString().empty())) {
        emptyData = true;
        return false;
    }
    if (!data.isObject()) {
        return false;
    }
    region_domains d;
    if (data.isMember("api") && data["api"].isString()) {
        d.appUrl = data["api"].asString();
    }
    if (data.isMember("sliceWeb") && data["sliceWeb"].isString()) {
        d.sliceWeb = data["sliceWeb"].asString();
    }
    if (data.isMember("web") && data["web"].isString()) {
        d.web = data["web"].asString();
    }
    if (data.isMember("version") && data["version"].isString()) {
        d.version = data["version"].asString();
    }
    if (data.isMember("report") && data["report"].isString()) {
        d.report = data["report"].asString();
    }
    if (d.appUrl.empty()) {
        qDebug() << __func__ << 549 << "api domain empty in response";
        return false;
    }
    out = d;
    return true;
}

// CONTEXT-ONLY: 0x001df960 _ZN19GlobalDomainManager4stopEv
void GlobalDomainManager::stop() {
    pthread_t th = m_thread;
    m_stop = true;
    if (th != 0) {
        pthread_join(th, 0);
        m_thread = 0;
    }
    m_threadStarted = false;
    qDebug() << __func__ << 141 << "global domain thread stopped";
}

// CONTEXT-ONLY: 0x001dfb24 _ZN19GlobalDomainManagerD2Ev
GlobalDomainManager::~GlobalDomainManager() {
    stop();
    delete m_net;
    m_net = 0;
}

// CONTEXT-ONLY: 0x001dfe34 _ZN19GlobalDomainManager17requestRefreshNowEv
void GlobalDomainManager::requestRefreshNow() {
    QMutexLocker locker(&m_mutex);
    m_forceRefresh = true;
    qDebug() << __func__ << 148 << "refresh requested";
}

// CONTEXT-ONLY: 0x001e0068 _ZN19GlobalDomainManager13setAccelerateEb
void GlobalDomainManager::setAccelerate(bool enable) {
    QMutexLocker locker(&m_mutex);
    if (m_accelerate == enable) {
        return;
    }
    m_accelerate = enable;
    qDebug() << __func__ << 158 << "accelerate=" << enable;
}

// CONTEXT-ONLY: 0x001e0334 _ZN19GlobalDomainManager12setKeepAliveEb
void GlobalDomainManager::setKeepAlive(bool enable) {
    QMutexLocker locker(&m_mutex);
    if (m_keepAlive == enable) {
        return;
    }
    m_keepAlive = enable;
    qDebug() << __func__ << 168 << "keepAlive=" << enable;
}

// CONTEXT-ONLY: 0x001e0600 _ZN19GlobalDomainManager12onPullFailedEb
void GlobalDomainManager::onPullFailed(bool netError) {
    QMutexLocker locker(&m_mutex);
    uint64_t backoffMs;
    if (netError || m_accelerate || m_keepAlive) {
        backoffMs = nextFailBackoffMs();
    } else {
        backoffMs = 300000;
        m_failCount = 0;
    }
    m_nextRefreshMs = nowMs() + backoffMs;
    qDebug() << __func__ << 373 << "pull failed, netError=" << netError
             << " retry after ms=" << backoffMs
             << " failRetryCount=" << m_failCount
             << " accelerate=" << m_accelerate
             << " keepAlive=" << m_keepAlive;
}

// CONTEXT-ONLY: 0x001e0b80 _ZN19GlobalDomainManager22clearCachedAccountInfoEv
bool GlobalDomainManager::clearCachedAccountInfo() {
    Config *cfg = getConfigFile()->configFile();
    if (!cfg) {
        qCritical() << __func__ << 561 << "config is null, skip clear account info";
        return false;
    }
    if (cfg->getUserName().empty() && cfg->getUserImage().empty()) {
        return false;
    }
    cfg->setUserInfo("", "");
    qDebug() << __func__ << 569 << "device not bound (empty domains data), cached account info cleared";
    return true;
}

// CONTEXT-ONLY: 0x001e10bc _ZN19GlobalDomainManager18onEmptyDomainsDataEv
void GlobalDomainManager::onEmptyDomainsData() {
    uint32_t count;
    {
        QMutexLocker locker(&m_mutex);
        if (m_emptyDataCount <= 31) {
            m_emptyDataCount++;
        }
        count = m_emptyDataCount;
    }
    qDebug() << __func__ << 584 << "empty domains data, consecutive count=" << count;
    if (count >= 2) {
        bool cleared = clearCachedAccountInfo();
        resetEmptyDataCount();
        if (cleared) {
            sigAccountCleared();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x001e1334
// SYMBOL: _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
void GlobalDomainManager::applyExternalDomain(const region_domains &ext) {
    if (ext.appUrl.empty()) {
        qDebug() << __func__ << 202 << "external api domain empty, ignore";
        return;
    }

    region_domains merged;
    {
        QMutexLocker locker(&m_mutex);
        merged = m_domains;
        if (!ext.sliceWeb.empty()) {
            merged.sliceWeb = ext.sliceWeb;
        }
        if (!ext.web.empty()) {
            merged.web = ext.web;
        }
        if (!ext.version.empty()) {
            merged.version = ext.version;
        }
        if (!ext.report.empty()) {
            merged.report = ext.report;
        }
        merged.appUrl = ext.appUrl;
    }

    Config *cfg = getConfigFile()->configFile();
    cfg->setRegionDomains(merged);
    cfg->setLastDomainSyncMs(static_cast<long long>(nowMs()));

    bool changed = false;
    {
        QMutexLocker locker(&m_mutex);
        changed = !domainsEqual(m_domains, merged);
        m_domains = merged;
    }

    qDebug() << __func__ << 238 << "external domain applied: api="
             << QString::fromStdString(merged.appUrl)
             << " changed=" << changed;

    if (changed) {
        emit sigDomainChanged(merged.appUrl);
    }
}

// CONTEXT-ONLY: 0x001e1c4c _ZN19GlobalDomainManager5startEv
void GlobalDomainManager::start() {
    std::string bootstrapUrl = getConfigFile()->configFile()->getBootstrapUrl();
    region_domains domains = getConfigFile()->configFile()->getRegionDomains();
    {
        QMutexLocker locker(&m_mutex);
        m_s18 = bootstrapUrl;
        m_domains = domains;
        m_stop = false;
        m_forceRefresh = false;
        m_failCount = 0;
        m_emptyDataCount = 0;
        m_nextRefreshMs = nowMs() + 3000;
    }
    if (bootstrapUrl.empty()) {
        qCritical() << __func__ << 101 << "bootstrapUrl empty, skip start domain thread";
        return;
    }
    if (m_threadStarted) {
        qDebug() << __func__ << 107 << "already running, update params only";
        return;
    }
    if (m_thread != 0) {
        pthread_join(m_thread, 0);
        m_thread = 0;
    }
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(const_cast<pthread_t *>(&m_thread), &attr, domainThread, this) != 0) {
        qCritical() << __func__ << 121 << "create global domain pthread error";
        pthread_attr_destroy(&attr);
        m_thread = 0;
        return;
    }
    pthread_attr_destroy(&attr);
    m_threadStarted = true;
    qDebug() << __func__ << 128 << "global domain thread started, bootstrapUrl="
             << QString::fromStdString(bootstrapUrl);
}

// UNPROMOTED: FIRMWAREEXE 0x001e2908
// UNPROMOTED_SYMBOL: _ZN19GlobalDomainManager10doPullOnceEv
void GlobalDomainManager::doPullOnce() {
    std::string bootstrapUrl;
    std::string deviceId;
    std::string model;
    std::string fwVersion;
    {
        QMutexLocker locker(&m_mutex);
        bootstrapUrl = m_s18;
        deviceId = m_deviceId;
        model = m_model;
        fwVersion = m_fwVersion;
    }

    if (bootstrapUrl.empty()) {
        qDebug() << __func__ << 392 << "bootstrapUrl empty, skip pull";
        QMutexLocker locker(&m_mutex);
        m_nextRefreshMs = nowMs() + 300000ULL;
        return;
    }

    std::string url = bootstrapUrl + "/global/v1/domains/query";
    std::string query;
    if (!deviceId.empty()) {
        if (!query.empty()) {
            query += "&";
        }
        query += "sn=" + urlEncode(deviceId);
    }
    if (!model.empty()) {
        if (!query.empty()) {
            query += "&";
        }
        query += "model=" + urlEncode(model);
    }
    if (!fwVersion.empty()) {
        if (!query.empty()) {
            query += "&";
        }
        query += "fw_version=" + urlEncode(fwVersion);
    }
    if (!query.empty()) {
        url += "?" + query;
    }

    std::vector<std::string> headers;
    headers.push_back("Content-Type: application/json");

    qDebug() << __func__ << 423 << "domain query req: " << QString::fromStdString(url);

    std::string resp;
    int ret = m_net->get(url, headers, resp);

    qDebug() << __func__ << 427 << "domain query rsp: " << QString::fromStdString(resp);

    if (ret != 0) {
        qDebug() << __func__ << 430 << "domain query transport error, ret: " << ret;
        onPullFailed(true);
        return;
    }

    region_domains parsed;
    bool dataEmpty = false;
    if (!parseDomainResponse(resp, parsed, dataEmpty)) {
        if (dataEmpty) {
            if (!deviceId.empty()) {
                onEmptyDomainsData();
            } else {
                qDebug() << __func__ << 446 << "empty domains data but sn empty, skip clear account info";
                resetEmptyDataCount();
            }
        } else {
            resetEmptyDataCount();
        }
        qDebug() << __func__ << 451 << "parse domain response failed, dataEmpty=" << dataEmpty;
        onPullFailed(false);
        return;
    }

    resetEmptyDataCount();

    Config *cfg = getConfigFile()->configFile();
    if (cfg->getManualEnvLock() && !cfg->getPlatformAppUrl().empty()) {
        qDebug() << __func__ << 465 << "manual env lock, skip apply domains, keep appUrl="
                 << QString::fromStdString(cfg->getPlatformAppUrl());
        QMutexLocker locker(&m_mutex);
        m_failCount = 0;
        m_forceRefresh = false;
        m_nextRefreshMs = calcNextRefreshMs();
        return;
    }

    cfg->setRegionDomains(parsed);
    cfg->setLastDomainSyncMs(static_cast<long long>(nowMs()));

    bool changed = false;
    {
        QMutexLocker locker(&m_mutex);
        changed = !domainsEqual(m_domains, parsed);
        m_domains = parsed;
        m_failCount = 0;
        m_nextRefreshMs = calcNextRefreshMs();
        m_forceRefresh = false;
    }

    qDebug() << __func__ << 489 << "domain synced: api="
             << QString::fromStdString(parsed.appUrl)
             << " changed=" << changed;

    if (changed) {
        emit sigDomainChanged(parsed.appUrl);
    }
}

// CONTEXT-ONLY: 0x001e4afc _ZN19GlobalDomainManager10threadLoopEv
void GlobalDomainManager::threadLoop() {
    qDebug() << __func__ << 262 << "global domain thread loop start";
    while (!m_stop) {
        try {
            if (isPullDue()) {
                doPullOnce();
            }
            sleepUntilDue();
        } catch (const std::exception &e) {
            qCritical() << __func__ << 272 << "exception: " << QString::fromStdString(e.what());
        } catch (...) {
            qCritical() << __func__ << 274 << "unknown exception";
        }
    }
    m_stop = false;
    qDebug() << __func__ << 278 << "global domain thread loop exit";
}

// CONTEXT-ONLY: 0x001e4f68 _ZN19GlobalDomainManager12domainThreadEPv
void *GlobalDomainManager::domainThread(void *arg) {
    if (!arg) {
        pthread_exit(0);
    }
    static_cast<GlobalDomainManager *>(arg)->threadLoop();
    pthread_exit(0);
}

// CONTEXT-ONLY: 0x001e4f78 _ZN14region_domainsaSERKS_ (WEAK)
inline region_domains &region_domains::operator=(const region_domains &other) {
    appUrl = other.appUrl;
    sliceWeb = other.sliceWeb;
    web = other.web;
    version = other.version;
    report = other.report;
    return *this;
}
