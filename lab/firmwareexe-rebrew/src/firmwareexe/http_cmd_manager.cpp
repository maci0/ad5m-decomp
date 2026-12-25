#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_http_cmd_manager_rodata_anchor() { return __func__; }

class AppNetworkManager {
public:
    explicit AppNetworkManager(long timeout);
    uint8_t pad[32];
};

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

    void buildCommonHeaders(std::vector<std::string> &headers);
    void stop();
    void setMqttOnline(bool online);
    void updateAuthToken(const std::string &token);
    void ackMsg(const std::string &a, const std::string &b, const std::string &c,
                const std::string &d, const std::string &e);
};

// ADDRESS: FIRMWAREEXE 0x001d5a40
// SYMBOL: _ZN14HttpCmdManagerC1EP7QObject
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

// ADDRESS: FIRMWAREEXE 0x001d7884
// SYMBOL: _ZN14HttpCmdManager4stopEv
void HttpCmdManager::stop() {
    m_stop = true;
    if (m_thread != 0) {
        pthread_join(m_thread, NULL);
        m_thread = 0;
    }
    m_threadStarted = false;
    qDebug() << __FUNCTION__ << 160 << "http cmd thread stopped";
}

// ADDRESS: FIRMWAREEXE 0x001d7d28
// SYMBOL: _ZN14HttpCmdManager13setMqttOnlineEb
void HttpCmdManager::setMqttOnline(bool online) {
    QMutexLocker locker(&m_mutex);
    m_mqttOnline = online;
    if (!online) {
        m_lastPullMs = 0;
    }
    qDebug() << __FUNCTION__ << 170 << "mqtt online=" << online;
}

// ADDRESS: FIRMWAREEXE 0x001d848c
// SYMBOL: _ZN14HttpCmdManager6ackMsgERKSsS1_S1_S1_S1_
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
