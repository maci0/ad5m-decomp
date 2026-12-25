#include <chrono>
#include <condition_variable>
#include <functional>
#include <memory>
#include <mutex>
#include <stddef.h>
#include <stdexcept>
#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

extern "C" {
const char *MQTTReasonCode_toString(int code);

struct MQTTProperties {
    int count;
    int max_count;
    int length;
    void *array;
};

struct MQTTAsync_disconnectOptions {
    char struct_id[4];
    int struct_version;
    int timeout;
    void *onSuccess;
    void *onFailure;
    void *context;
    MQTTProperties properties;
    int reasonCode;
    void *onSuccess5;
    void *onFailure5;
};

void MQTTProperties_free(MQTTProperties *props);
int MQTTAsync_isConnected(void *handle);
}

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_mqtt_close_w35_rodata_anchor() { return __func__; }

namespace mqtt {

enum ReasonCode {
    SUCCESS = 0,
    UNKNOWN = 0xFF
};

class exception : public std::runtime_error {
protected:
    int code_;
    ReasonCode reasonCode_;
    std::string msg_;

    static std::string reason_code_str(ReasonCode reasonCode) {
        const char *str = ::MQTTReasonCode_toString(reasonCode);
        if (str)
            return std::string(str);
        return std::string();
    }

    static std::string error_str(int code, ReasonCode reasonCode, const std::string &msg) {
        std::string s = "MQTT error [" + std::to_string(code) + "]";
        if (!msg.empty())
            s += std::string(": ") + msg;
        if (reasonCode != ReasonCode::SUCCESS && reasonCode != ReasonCode::UNKNOWN)
            s += std::string(". Reason: ") + reason_code_str(reasonCode);
        return s;
    }

public:
    // UNPROMOTED: 0x00043894
    // UNPROMOTED_SYMBOL: _ZN4mqtt9exceptionC2EiNS_10ReasonCodeERKSs
    exception(int code, ReasonCode reasonCode, const std::string &msg);
    ReasonCode get_reason_code() const { return reasonCode_; }
    int get_error_code() const { return code_; }
};

exception::exception(int code, ReasonCode reasonCode, const std::string &msg)
    : std::runtime_error(error_str(code, reasonCode, msg)),
      code_(code),
      reasonCode_(reasonCode),
      msg_(msg) {}

class token {
public:
    uint8_t pad00[0x04];
    mutable std::mutex lock_;             // +0x04
    uint8_t pad_mutex[0x20 - 0x04 - sizeof(std::mutex)];
    mutable std::condition_variable cond_;// +0x20
    uint8_t pad_cv[0x7c - 0x20 - sizeof(std::condition_variable)];
    bool complete_;                       // +0x7c

    template <class Rep, class Period>
    bool wait_for(const std::chrono::duration<Rep, Period> &relTime) {
        std::unique_lock<std::mutex> g(lock_);
        return cond_.wait_for(g, relTime, [this] { return complete_; });
    }
};

typedef std::shared_ptr<token> token_ptr;

class properties {
    MQTTProperties props_;
public:
    properties();
    properties(const properties &other);
    ~properties() { ::MQTTProperties_free(&props_); }
    const MQTTProperties &c_struct() const { return props_; }
};

class disconnect_options {
    MQTTAsync_disconnectOptions opts_;
    token_ptr tok_;
    properties props_;
public:
    disconnect_options();
    ~disconnect_options() {}
};

class create_options {
public:
    uint8_t pad00[0x0c];
    int max_buffered_messages_; // +0x0c
    uint8_t pad10[0x14];

    create_options();
    void set_max_buffered_messages(int n) { max_buffered_messages_ = n; }
};

class connect_options {
public:
    uint8_t data[0x198];
    connect_options();
    connect_options(const connect_options &other);
    ~connect_options();
};

class iclient_persistence;
class callback {
public:
    virtual ~callback() {}
};

class async_client {
public:
    uint8_t pad04[0x18];
    void *cli_; // +0x1c
    uint8_t pad20[0x238 - 0x20];

    async_client(const std::string &serverURI, const std::string &clientId,
                 const create_options &opts, iclient_persistence *persistence = nullptr);
    virtual void remove_token(void *tok);
    virtual ~async_client();
    virtual void pad_0c();
    virtual token_ptr connect(connect_options options);
    virtual void pad_14();
    virtual void pad_18();
    virtual void pad_1c();
    virtual token_ptr disconnect() { return disconnect(disconnect_options()); }
    virtual token_ptr disconnect(disconnect_options options);
    virtual void pad_28();
    virtual void pad_2c();
    virtual void pad_30();
    virtual void pad_34();
    virtual void pad_38();
    virtual void pad_3c();
    virtual void pad_40();
    virtual bool is_connected() const { return ::MQTTAsync_isConnected(cli_) != 0; }
    virtual void pad_48();
    virtual void pad_4c();
    virtual void pad_50();
    virtual void pad_54();
    virtual void pad_58();
    virtual void pad_5c();
    virtual void pad_60();
    virtual void set_callback(callback &cb);

    void set_connected_handler(std::function<void(const std::string &)> cb);
};

} // namespace mqtt

struct MqttMgrRegInfo {
    std::string server;        // +0x00
    std::string sn;            // +0x04
    std::string mqttPassword;  // +0x08
    std::string mqttName;      // +0x0c
    std::string gTopic;        // +0x10
    std::string pTopic;        // +0x14
    std::string deviceId;      // +0x18
    std::string s7;            // +0x1c
    std::string s8;            // +0x20
    std::string s9;            // +0x24
};

class MqttManager : public QObject {
public:
    mqtt::async_client *m_client;  // +0x08
    mqtt::callback *m_callback;    // +0x0c
    bool m_connected;              // +0x10
    bool m_stopConnect;            // +0x11
    bool m_b12;                    // +0x12
    uint8_t m_pad13;               // +0x13
    MqttMgrRegInfo m_regInfo;      // +0x14 (40B -> +0x3c)
    QMutex m_clientMutex;          // +0x3c
    QMutex m_regMutex;             // +0x40

    class MqttCallback : public mqtt::callback {
    public:
        explicit MqttCallback(MqttManager *mgr) : m_manager(mgr) {}
        virtual ~MqttCallback() {}
        MqttManager *m_manager; // +0x04
    };

    void sigMqttDisconnected();
    void sigLogouted();
    void onConnected(const std::string &cause);
    mqtt::connect_options buildConnectOptions();

    int mqttInit(const std::string &server, const std::string &clientId);
    void mqttLogin();
    void mqttLogout();
};

// ADDRESS: FIRMWAREEXE 0x0003f7d0
// SYMBOL: _ZN11MqttManager8mqttInitERKSsS1_
int MqttManager::mqttInit(const std::string &server, const std::string &clientId) {
    if (server.empty() || clientId.empty()) {
        return -1;
    }

    if (m_client) {
        delete m_client;
        m_client = nullptr;
    }
    if (m_callback) {
        delete m_callback;
        m_callback = nullptr;
    }

    try {
        qCritical() << __FUNCTION__ << "Initialize MQTT client"
                    << "\n  Server: " << QString::fromStdString(server)
                    << "\n  ClientID: " << QString::fromStdString(clientId);

        mqtt::create_options opts;
        opts.set_max_buffered_messages(1000);

        m_client = new mqtt::async_client(server, clientId, opts, nullptr);
        m_callback = new MqttCallback(this);
        m_client->set_callback(*m_callback);
        m_client->set_connected_handler([this](const std::string &cause) {
            onConnected(cause);
        });
        return 1;
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Client creation exception:" << e.what();
        delete m_client;
        m_client = nullptr;
        delete m_callback;
        m_callback = nullptr;
        return -1;
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown exception during client creation";
        delete m_client;
        m_client = nullptr;
        delete m_callback;
        m_callback = nullptr;
        return -1;
    }
}

// UNPROMOTED: 0x00040234
// UNPROMOTED_SYMBOL: _ZN11MqttManager9mqttLoginEv
void MqttManager::mqttLogin() {
    if (!m_client) {
        return;
    }
    if (m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT already connected, no need to login again";
        return;
    }

    try {
        mqtt::connect_options connOpts = buildConnectOptions();
        auto tok = m_client->connect(connOpts);
        tok->wait_for(std::chrono::seconds(10));
        if (m_client && m_client->is_connected()) {
            qCritical() << __FUNCTION__ << "MQTT connection ok";
        } else {
            qCritical() << __FUNCTION__ << "MQTT connection timeout/failed";
            emit sigMqttDisconnected();
        }
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "MQTT connect error:" << e.what()
                    << " code:" << e.get_reason_code();
        emit sigMqttDisconnected();
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Connect exception:" << e.what();
        emit sigMqttDisconnected();
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown connect error";
        emit sigMqttDisconnected();
    }
}

// UNPROMOTED: 0x000406ec
// UNPROMOTED_SYMBOL: _ZN11MqttManager10mqttLogoutEv
void MqttManager::mqttLogout() {
    QMutexLocker locker(&m_clientMutex);
    if (!m_client || !m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT not connected, no need to logout";
        return;
    }

    try {
        qCritical() << __FUNCTION__ << "Execute MQTT logout";
        auto tok = m_client->disconnect();
        if (tok) {
            tok->wait_for(std::chrono::seconds(5));
        }
        emit sigLogouted();
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "Logout exception:" << e.what();
    }
}
