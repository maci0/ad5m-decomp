#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_httpcmd_start_w56_rodata_anchor() { return __func__; }

class AppNetworkManager;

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

    void start(const std::string &baseUrl, const std::string &authToken,
               const std::string &clientId, uint64_t lastMsgId);
    static void *httpCmdThread(void *arg);
};

// ADDRESS: FIRMWAREEXE 0x001dada4
// SYMBOL: _ZN14HttpCmdManager5startERKSsS1_S1_y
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
