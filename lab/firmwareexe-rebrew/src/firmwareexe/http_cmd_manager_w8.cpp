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
static const char *__attribute__((used)) s_http_cmd_manager_w8_rodata_anchor() { return __func__; }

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

    void buildCommonHeaders(std::vector<std::string> &headers);
    void updateAuthToken(const std::string &token);
};

// ADDRESS: FIRMWAREEXE 0x001d5afc
// SYMBOL: _ZN14HttpCmdManager18buildCommonHeadersERSt6vectorISsSaISsEE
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

// UNPROMOTED: FIRMWAREEXE 0x001d7fa0 _ZN14HttpCmdManager15updateAuthTokenERKSs
void HttpCmdManager::updateAuthToken(const std::string &token) {
    if (token.empty()) {
        qDebug() << __FUNCTION__ << 183 << "invalid token, ignore";
        return;
    }
    QMutexLocker locker(&m_mutex);
    if (m_authToken != token) {
        m_authToken = token;
        qDebug() << __FUNCTION__ << 191 << "authToken updated: " << QString::fromStdString(m_authToken);
    }
}
