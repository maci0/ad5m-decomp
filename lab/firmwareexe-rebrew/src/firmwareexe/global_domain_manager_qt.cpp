#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>
#include <exception>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_global_domain_manager_rodata_anchor() { return __func__; }

struct region_domains {
    std::string appUrl;    // +0x00
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10
};

class Config {
public:
    std::string getUserName();
    std::string getUserImage();
    void setUserInfo(const std::string &name, const std::string &img);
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

bool domainsEqual(const region_domains &a, const region_domains &b);
void *domainThread(void *arg);

class AppNetworkManager;

static inline uint64_t nowMonotonicMs() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000ULL + (uint64_t)(tv.tv_usec / 1000);
}

class GlobalDomainManager : public QObject {
public:
    volatile bool m_stop;         // +0x08
    pthread_t m_thread;           // +0x0c
    volatile bool m_threadStarted; // +0x10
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
    virtual ~GlobalDomainManager();

    bool isPullDue();
    void doPullOnce();
    void sleepUntilDue();
    void resetEmptyDataCount();
    void sigAccountCleared();
    void sigDomainChanged(std::string api);

    inline uint64_t nextFailBackoffMsInline() {
        uint64_t ms = 3000;
        for (uint32_t i = 0; i < m_failCount && ms < 15000; ++i) {
            ms *= 2;
        }
        if (ms > 15000) {
            ms = 15000;
        }
        if (m_failCount < 32) {
            m_failCount++;
        }
        return ms;
    }

    region_domains getDomains();
    void stop();
    void requestRefreshNow();
    void setAccelerate(bool enable);
    void setKeepAlive(bool enable);
    void onEmptyDomainsData();
    void onPullFailed(bool netError);
    bool clearCachedAccountInfo();
    void applyExternalDomain(const region_domains &domains);
    void start();
    void threadLoop();
};

// ADDRESS: FIRMWAREEXE 0x001dee90
// SYMBOL: _ZN19GlobalDomainManager10getDomainsEv
region_domains GlobalDomainManager::getDomains() {
    QMutexLocker locker(&m_mutex);
    return m_domains;
}

// ADDRESS: FIRMWAREEXE 0x001df960
// SYMBOL: _ZN19GlobalDomainManager4stopEv
void GlobalDomainManager::stop() {
    m_stop = true;
    if (m_thread != 0) {
        pthread_join(m_thread, NULL);
        m_thread = 0;
    }
    m_threadStarted = false;
    qDebug() << __FUNCTION__ << 141 << "global domain thread stopped";
}

// ADDRESS: FIRMWAREEXE 0x001dfe34
// SYMBOL: _ZN19GlobalDomainManager17requestRefreshNowEv
void GlobalDomainManager::requestRefreshNow() {
    QMutexLocker locker(&m_mutex);
    m_forceRefresh = true;
    qDebug() << __FUNCTION__ << 148 << "refresh requested";
}

// ADDRESS: FIRMWAREEXE 0x001e0068
// SYMBOL: _ZN19GlobalDomainManager13setAccelerateEb
void GlobalDomainManager::setAccelerate(bool enable) {
    QMutexLocker locker(&m_mutex);
    if (m_accelerate == enable) {
        return;
    }
    m_accelerate = enable;
    qDebug() << __FUNCTION__ << 158 << "accelerate=" << enable;
}

// ADDRESS: FIRMWAREEXE 0x001e0334
// SYMBOL: _ZN19GlobalDomainManager12setKeepAliveEb
void GlobalDomainManager::setKeepAlive(bool enable) {
    QMutexLocker locker(&m_mutex);
    if (m_keepAlive == enable) {
        return;
    }
    m_keepAlive = enable;
    qDebug() << __FUNCTION__ << 168 << "keepAlive=" << enable;
}

// ADDRESS: FIRMWAREEXE 0x001e0600
// SYMBOL: _ZN19GlobalDomainManager12onPullFailedEb
void GlobalDomainManager::onPullFailed(bool netError) {
    QMutexLocker locker(&m_mutex);
    uint64_t backoffMs;
    if (netError || m_accelerate || m_keepAlive) {
        backoffMs = nextFailBackoffMsInline();
    } else {
        backoffMs = 300000;
        m_failCount = 0;
    }
    m_nextRefreshMs = nowMonotonicMs() + backoffMs;
    qDebug() << __FUNCTION__ << 373 << "pull failed, netError=" << netError
             << " retry after ms=" << backoffMs
             << " failRetryCount=" << m_failCount
             << " accelerate=" << m_accelerate
             << " keepAlive=" << m_keepAlive;
}

// ADDRESS: FIRMWAREEXE 0x001e0b80
// SYMBOL: _ZN19GlobalDomainManager22clearCachedAccountInfoEv
bool GlobalDomainManager::clearCachedAccountInfo() {
    Config *cfg = getConfigFile()->configFile();
    if (!cfg) {
        qCritical() << __FUNCTION__ << 561 << "config is null, skip clear account info";
        return false;
    }
    if (cfg->getUserName().empty() && cfg->getUserImage().empty()) {
        return false;
    }
    cfg->setUserInfo("", "");
    qDebug() << __FUNCTION__ << 569 << "device not bound (empty domains data), cached account info cleared";
    return true;
}

// ADDRESS: FIRMWAREEXE 0x001e10bc
// SYMBOL: _ZN19GlobalDomainManager18onEmptyDomainsDataEv
void GlobalDomainManager::onEmptyDomainsData() {
    uint32_t count;
    {
        QMutexLocker locker(&m_mutex);
        if (m_emptyDataCount <= 31) {
            m_emptyDataCount++;
        }
        count = m_emptyDataCount;
    }
    qDebug() << __FUNCTION__ << 584 << "empty domains data, consecutive count=" << count;
    if (count >= 2) {
        bool cleared = clearCachedAccountInfo();
        resetEmptyDataCount();
        if (cleared) {
            sigAccountCleared();
        }
    }
}

// ADDRESS: FIRMWAREEXE 0x001e1c4c
// SYMBOL: _ZN19GlobalDomainManager5startEv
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
        m_nextRefreshMs = nowMonotonicMs() + 3000;
    }
    if (bootstrapUrl.empty()) {
        qCritical() << __FUNCTION__ << 101 << "bootstrapUrl empty, skip start domain thread";
        return;
    }
    if (m_threadStarted) {
        qDebug() << __FUNCTION__ << 107 << "already running, update params only";
        return;
    }
    if (m_thread != 0) {
        pthread_join(m_thread, NULL);
        m_thread = 0;
    }
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&m_thread, &attr, domainThread, this) != 0) {
        qCritical() << __FUNCTION__ << 121 << "create global domain pthread error";
        pthread_attr_destroy(&attr);
        m_thread = 0;
        return;
    }
    pthread_attr_destroy(&attr);
    m_threadStarted = true;
    qDebug() << __FUNCTION__ << 128 << "global domain thread started, bootstrapUrl="
             << QString::fromStdString(bootstrapUrl);
}
