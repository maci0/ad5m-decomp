#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <memory>
#include <mutex>
#include <pthread.h>
#include <stddef.h>
#include <stdexcept>
#include <stdint.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QPair>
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

struct MQTTSubscribe_options {
    char struct_id[4];
    int struct_version;
    unsigned char noLocal;
    unsigned char retainAsPublished;
    unsigned char retainHandling;
};

void MQTTProperties_free(MQTTProperties *props);
int MQTTProperties_add(MQTTProperties *props, const void *prop);
int MQTTAsync_isConnected(void *handle);
}

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_tu_mqtt_w73_rodata_anchor() { return __func__; }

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
    exception(int code, ReasonCode reasonCode, const std::string &msg)
        : std::runtime_error(error_str(code, reasonCode, msg)),
          code_(code),
          reasonCode_(reasonCode),
          msg_(msg) {}
    ReasonCode get_reason_code() const { return reasonCode_; }
    int get_error_code() const { return code_; }
};

class token {
public:
    uint8_t pad00[0x04];
    mutable std::mutex lock_;             // +0x04
    uint8_t pad_mutex[0x20 - 0x04 - sizeof(std::mutex)];
    mutable std::condition_variable cond_;// +0x20
    uint8_t pad_cv[0x58 - 0x20 - sizeof(std::condition_variable)];
    int rc_;                              // +0x58
    ReasonCode reasonCode_;               // +0x5c
    std::string errMsg_;                  // +0x60
    uint8_t pad_msg[0x7c - 0x60 - sizeof(std::string)];
    bool complete_;                       // +0x7c

    void check_rc() const {
        if (rc_ != 0 || reasonCode_ > 2) {
            throw exception(rc_, reasonCode_, errMsg_);
        }
    }

    template <class Rep, class Period>
    bool wait_for(const std::chrono::duration<Rep, Period> &relTime) {
        std::unique_lock<std::mutex> g(lock_);
        if (cond_.wait_for(g, relTime, [this] { return complete_; })) {
            check_rc();
            return true;
        }
        return false;
    }
};

typedef std::shared_ptr<token> token_ptr;

class delivery_token : public token {};
typedef std::shared_ptr<delivery_token> delivery_token_ptr;

class properties {
    MQTTProperties props_;
public:
    properties();
    properties(const properties &other);
    ~properties() { ::MQTTProperties_free(&props_); }
    const MQTTProperties &c_struct() const { return props_; }
};

class property {
public:
    enum code {
        SESSION_EXPIRY_INTERVAL = 17
    };
    property(code c, int val);
    ~property();
    uint8_t pad[0x14];
};

inline void add_property(MQTTProperties *props, const property &prop) {
    ::MQTTProperties_add(props, &prop);
}

class subscribe_options {
public:
    MQTTSubscribe_options opts_;
    subscribe_options() : opts_{ {'M','Q','S','O'}, 0, 0, 0, 0 } {}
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

template <typename T>
class buffer_ref {
public:
    std::shared_ptr<const std::basic_string<T>> buf_;
    buffer_ref(const std::basic_string<T> &s)
        : buf_(std::make_shared<std::basic_string<T>>(s)) {}
    buffer_ref(const std::shared_ptr<const std::basic_string<T>> &p)
        : buf_(p) {}
    buffer_ref(const buffer_ref &other) : buf_(other.buf_) {}
    buffer_ref(buffer_ref &&other) : buf_(std::move(other.buf_)) {}
    ~buffer_ref() {}
};

typedef buffer_ref<char> string_ref;
typedef buffer_ref<char> binary_ref;

class connect_options {
public:
    uint8_t pad00[0x08];
    int keepAliveInterval; // +0x08
    uint8_t pad0c[0x14];
    int connectTimeout;    // +0x20
    uint8_t pad24[0x198 - 0x24];

    connect_options(int mqttVersion = 0);
    connect_options(const connect_options &other);
    ~connect_options();

    void set_mqtt_version(int ver);
    void set_keep_alive_interval(int to) { keepAliveInterval = to; }
    void set_automatic_reconnect(int minRetryInterval, int maxRetryInterval);
    void set_connect_timeout(int to) { connectTimeout = to; }
    void set_clean_start(bool cleanStart);
    void set_user_name(string_ref userName);
    void set_password(binary_ref password);
    void set_properties(const properties &props);
};

class message {
public:
    uint8_t pad00[0x30];
    std::shared_ptr<const std::string> topic_;   // +0x30
    std::shared_ptr<const std::string> payload_; // +0x38

    message(string_ref topic, binary_ref payload, int qos, bool retained,
            const properties &props = properties());

    const std::string &get_topic() const {
        static const std::string EMPTY_STR;
        return topic_ ? *topic_ : EMPTY_STR;
    }
    std::string to_string() const {
        static const std::string EMPTY_STR;
        return payload_ ? *payload_ : EMPTY_STR;
    }
};

typedef std::shared_ptr<message> message_ptr;
typedef std::shared_ptr<const message> const_message_ptr;

inline message_ptr make_message(string_ref topic, binary_ref payload,
                                int qos = 1, bool retained = false,
                                const properties &props = properties()) {
    return std::make_shared<message>(std::move(topic), std::move(payload), qos, retained, props);
}

class iclient_persistence;
class callback {
public:
    virtual ~callback() {}
    virtual void connected(const std::string &cause) {}
    virtual void connection_lost(const std::string &cause) {}
    virtual void message_arrived(std::shared_ptr<const message> msg) {}
    virtual void delivery_complete(delivery_token_ptr tok) {}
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
    virtual delivery_token_ptr publish(const_message_ptr msg);
    virtual void pad_60();
    virtual void set_callback(callback &cb);
    virtual void pad_68();
    virtual token_ptr subscribe(const std::string &topicFilter, int qos,
                                const subscribe_options &opts = subscribe_options(),
                                const properties &props = properties());

    void set_connected_handler(std::function<void(const std::string &)> cb);
};

} // namespace mqtt

namespace Json {
enum ValueType {
    nullValue = 0, intValue, uintValue, realValue, stringValue, booleanValue, arrayValue, objectValue
};
class Value {
public:
    uint8_t data[0x18];
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    bool isInt() const;
    bool isString() const;
    bool isObject() const;
    int asInt() const;
    std::string asString() const;
    Value &operator=(const Value &other);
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
    bool parse(const std::string &document, Value &root, bool collectComments = true);
};
} // namespace Json

class AppNetworkManager {
public:
    uint8_t pad[0x20];
    explicit AppNetworkManager(long timeout = 10);
    ~AppNetworkManager();
    int get(const std::string &url, const std::vector<std::string> &headers, std::string &response);
};

class Config {
public:
    std::string getPrinterLanguage();
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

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
        virtual void connection_lost(const std::string &cause);
        virtual void message_arrived(std::shared_ptr<const mqtt::message> msg);
        virtual void delivery_complete(mqtt::delivery_token_ptr tok);
        MqttManager *m_manager; // +0x04
    };

    explicit MqttManager(QObject *parent = 0);
    virtual ~MqttManager();

    MqttMgrRegInfo getRegInfo();
    bool getMqttCntStatus();
    mqtt::connect_options buildConnectOptions();
    void setRegInfo(const MqttMgrRegInfo &info);
    void startConnectMqttAsync();
    bool sendTeamDataMsg(const std::string &msg);
    int mqttInit(const std::string &server, const std::string &clientId);
    bool subscribeTopics();
    void onReconnectedSuccess();
    void onConnected(const std::string &cause);
    void mqttLogin();
    void mqttLogout();
    void doConnectMqttInThread();
    static void *connectMqttThreadFunc(void *arg);
    void handleRecvMsg(const std::string &topic, const std::string &payload);
    void getMqttConnectInfo();
    void stopConnectMqtt();

    void sigMqttDisconnected();
    void sigMqttLoginFailed();
    void sigLogouted();
    void sigUpdateMsg();
    void sigPrivateNoticeMsg(std::string id, std::string notifyChannel, std::string content);
    void sigSystemNoticeMsg(std::string title, std::string content);
    void sigNimRecvMsg(const std::string &msg);
    void sigMqttConnectLost();
};

// ===========================================================================
// CONTEXT-ONLY already-matched methods (no ADDRESS/UNPROMOTED tags!)
// ===========================================================================

MqttMgrRegInfo MqttManager::getRegInfo() {
    QMutexLocker locker(&m_regMutex);
    return m_regInfo;
}

bool MqttManager::getMqttCntStatus() {
    return m_client && m_client->is_connected();
}

MqttManager::MqttManager(QObject *parent)
    : QObject(parent), m_client(0), m_callback(0), m_connected(false), m_stopConnect(false), m_b12(false) {
    qCritical() << __FUNCTION__ << "Initialize MQTT manager.";
    m_regInfo = MqttMgrRegInfo();
}

void MqttManager::onReconnectedSuccess() {
    subscribeTopics();
}

void *MqttManager::connectMqttThreadFunc(void *arg) {
    ((MqttManager *)arg)->doConnectMqttInThread();
    return 0;
}

void MqttManager::stopConnectMqtt() {
    qCritical() << __FUNCTION__ << "Stop MQTT connection actively";
    m_stopConnect = true;
    mqttLogout();
}

void MqttManager::MqttCallback::connection_lost(const std::string &cause) {
    qCritical() << __FUNCTION__
                << "\n===== MQTT connection lost ====="
                << "\n  Cause: "
                << (cause.empty() ? QString("Unknown") : QString::fromStdString(cause));
    emit m_manager->sigMqttConnectLost();
}

void MqttManager::MqttCallback::message_arrived(std::shared_ptr<const mqtt::message> msg) {
    if (!msg || !m_manager) {
        qCritical() << __FUNCTION__ << "Invalid message/manager instance";
        return;
    }
    m_manager->handleRecvMsg(msg->get_topic(), msg->to_string());
}

void MqttManager::MqttCallback::delivery_complete(mqtt::delivery_token_ptr tok) {
    (void)tok;
}

// ===========================================================================
// UNMATCHED TARGETS
// ===========================================================================

// CONTEXT-ONLY: FIRMWAREEXE 0x0003ded4
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManagerD1Ev
MqttManager::~MqttManager() {
    qDebug() << __FUNCTION__ << "Destroy MQTT manager";
    if (m_client) {
        if (m_client->is_connected()) {
            try {
                m_client->disconnect();
                qCritical() << "MQTT connection disconnected";
            } catch (const std::exception &e) {
                qCritical() << "Disconnect exception:" << e.what();
            } catch (...) {
                qCritical() << "Unknown exception during disconnect";
            }
        }
        delete m_client;
        m_client = nullptr;
    }
    delete m_callback;
    m_callback = nullptr;
}

// CONTEXT-ONLY: FIRMWAREEXE 0x0003e488
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager10setRegInfoERK14MqttMgrRegInfo
void MqttManager::setRegInfo(const MqttMgrRegInfo &info) {
    {
        QMutexLocker locker(&m_clientMutex);
        m_connected = false;
    }
    QMutexLocker locker(&m_regMutex);
    m_regInfo = info;
    qCritical() << "Update MQTT connection config:"
                << "\n  Server: " << QString::fromStdString(m_regInfo.server)
                << "\n  SN: " << QString::fromStdString(m_regInfo.sn)
                << "\n  MqttPassword: " << QString::fromStdString(m_regInfo.mqttPassword)
                << "\n  MqttName: " << QString::fromStdString(m_regInfo.mqttName)
                << "\n  gTopic: " << QString::fromStdString(m_regInfo.gTopic)
                << "\n  pTopic: " << QString::fromStdString(m_regInfo.pTopic)
                << "\n  DeviceID: " << QString::fromStdString(m_regInfo.deviceId);
}

// CONTEXT-ONLY: FIRMWAREEXE 0x0003e980
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager21startConnectMqttAsyncEv
void MqttManager::startConnectMqttAsync() {
    {
        QMutexLocker locker(&m_clientMutex);
        m_stopConnect = false;
    }
    if (m_client && m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT already connected, skip";
        return;
    }
    {
        QMutexLocker locker(&m_clientMutex);
        if (m_connected) {
            qCritical() << __FUNCTION__ << "MQTT connect thread already running, skip";
            return;
        }
        if (m_client) {
            qCritical() << __FUNCTION__ << "MQTT already initialized, skip";
            return;
        }
        m_connected = true;
    }
    pthread_t tid;
    int ret = pthread_create(&tid, nullptr, connectMqttThreadFunc, this);
    if (ret != 0) {
        qCritical() << __FUNCTION__ << "create MQTT connect thread error";
        QMutexLocker locker(&m_clientMutex);
        m_connected = false;
        emit sigMqttLoginFailed();
    } else {
        pthread_detach(tid);
    }
}

// CONTEXT-ONLY: FIRMWAREEXE 0x0003fdb0
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager15subscribeTopicsEv
bool MqttManager::subscribeTopics() {
    if (!m_client || !m_client->is_connected()) {
        return false;
    }
    qCritical() << __FUNCTION__ << "subscribeTopics";
    QList<QPair<std::string, int>> topics;
    if (!m_regInfo.gTopic.empty()) {
        topics.append(qMakePair(m_regInfo.gTopic, 1));
    }
    if (!m_regInfo.pTopic.empty()) {
        topics.append(qMakePair(m_regInfo.pTopic, 1));
    }
    if (!m_regInfo.s8.empty()) {
        topics.append(qMakePair(m_regInfo.s8, 1));
    }
    if (!m_regInfo.s7.empty()) {
        topics.append(qMakePair(m_regInfo.s7, 1));
    }
    try {
        for (int i = 0; i < topics.size(); ++i) {
            m_client->subscribe(topics[i].first, topics[i].second);
        }
        qCritical() << __FUNCTION__ << "All topics subscription completed";
        return true;
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Topic subscription exception:" << e.what();
        return false;
    }
}

// ===========================================================================
// Additional UNMATCHED TARGETS
// ===========================================================================

// CONTEXT-ONLY already matched mqttInit (0x0003f7d0)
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

// CONTEXT-ONLY: FIRMWAREEXE 0x0003d688
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager19buildConnectOptionsEv
mqtt::connect_options MqttManager::buildConnectOptions() {
    mqtt::connect_options connOpts(0);
    connOpts.set_mqtt_version(5);
    connOpts.set_keep_alive_interval(15);
    connOpts.set_automatic_reconnect(1, 30);
    connOpts.set_connect_timeout(10);
    connOpts.set_clean_start(false);

    MqttMgrRegInfo info = getRegInfo();
    if (!info.mqttName.empty()) {
        std::shared_ptr<const std::string> userName = std::make_shared<std::string>(info.mqttName);
        connOpts.set_user_name(userName);
    }
    if (!info.mqttPassword.empty()) {
        std::shared_ptr<const std::string> password = std::make_shared<std::string>(info.mqttPassword);
        connOpts.set_password(password);
    }

    mqtt::properties props;
    mqtt::add_property(const_cast<MQTTProperties *>(&props.c_struct()),
                       mqtt::property(mqtt::property::SESSION_EXPIRY_INTERVAL, 3600));
    connOpts.set_properties(props);
    return mqtt::connect_options(connOpts);
}

// UNPROMOTED: FIRMWAREEXE 0x0003ee7c
// UNPROMOTED_SYMBOL: _ZN11MqttManager15sendTeamDataMsgERKSs
bool MqttManager::sendTeamDataMsg(const std::string &msg) {
    if (msg.empty()) {
        qCritical() << __FUNCTION__ << "Empty message, ignore";
        return false;
    }
    QMutexLocker locker(&m_clientMutex);
    if (!m_client || !m_client->is_connected()) {
        qCritical() << __FUNCTION__ << "MQTT not connected, message discarded";
        return false;
    }
    MqttMgrRegInfo info = getRegInfo();
    if (info.s9.empty()) {
        qCritical() << __FUNCTION__ << "Publish topic is empty, send failed";
        return false;
    }
    try {
        qCritical() << __FUNCTION__ << "Send topic:" << QString::fromStdString(info.s9)
                    << "content:" << QString::fromStdString(msg);
        auto pubmsg = mqtt::make_message(info.s9, msg, 1, false);
        if (m_client) {
            auto tok = m_client->publish(pubmsg);
            if (tok && !tok->wait_for(std::chrono::seconds(5))) {
                qCritical() << __FUNCTION__ << "MQTT publish timeout";
                return false;
            }
        }
        return true;
    } catch (const mqtt::exception &e) {
        qCritical() << __FUNCTION__ << "MQTT send exception:" << e.what()
                    << "Error code:"
                    << (e.get_reason_code() == mqtt::ReasonCode::UNKNOWN
                            ? e.get_error_code()
                            : static_cast<int>(e.get_reason_code()));
        return false;
    } catch (const std::exception &e) {
        qCritical() << __FUNCTION__ << "Send exception:" << e.what();
        return false;
    } catch (...) {
        qCritical() << __FUNCTION__ << "Unknown exception";
        return false;
    }
}

// ADDRESS: FIRMWAREEXE 0x00040c88
// SYMBOL: _ZN11MqttManager21doConnectMqttInThreadEv
void MqttManager::doConnectMqttInThread() {
    qCritical() << __FUNCTION__ << "MQTT connect thread start";
    MqttMgrRegInfo info = getRegInfo();
    std::string serverUri = "tcp://" + info.server;
    std::string clientId = "device_" + info.sn;

    bool isInit;
    {
        QMutexLocker locker(&m_clientMutex);
        isInit = m_connected;
    }
    if (isInit) {
        qCritical() << __FUNCTION__ << "MQTT already initialized, skip";
        QMutexLocker locker(&m_clientMutex);
        m_b12 = false;
        return;
    }

    int ret = mqttInit(serverUri, clientId);
    if (ret < 0) {
        qCritical() << __FUNCTION__ << "MQTT client initialization failed";
        {
            QMutexLocker locker(&m_clientMutex);
            m_b12 = false;
        }
        emit sigMqttLoginFailed();
        return;
    }

    {
        QMutexLocker locker(&m_clientMutex);
        m_connected = true;
    }

    mqttLogin();

    bool needLogout;
    {
        QMutexLocker locker(&m_clientMutex);
        needLogout = m_stopConnect;
    }
    if (needLogout) {
        qCritical() << __FUNCTION__ << "logout requested during connecting, logout now";
        mqttLogout();
    }

    {
        QMutexLocker locker(&m_clientMutex);
        m_b12 = false;
    }
}

// CONTEXT-ONLY (drafted in mqtt_close_w35.cpp)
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

// CONTEXT-ONLY: FIRMWAREEXE 0x000406ec
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager10mqttLogoutEv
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

// CONTEXT-ONLY: FIRMWAREEXE 0x000412e0
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager13handleRecvMsgERKSsS1_
void MqttManager::handleRecvMsg(const std::string &topic, const std::string &payload) {
    qCritical() << __FUNCTION__
                << "\n===== Received MQTT message ====="
                << "\n  Topic: " << QString::fromStdString(topic)
                << "\n  Content: " << QString::fromStdString(payload);

    Json::Reader reader;
    Json::Value root;
    if (!reader.parse(payload, root)) {
        qCritical() << __FUNCTION__ << "JSON parsing failed";
        return;
    }

    if (root.isMember("cmd") && root["cmd"].asString() == "deviceUpdateDetail_cmd") {
        qCritical() << __FUNCTION__ << "Received device update command, emit update signal";
        emit sigUpdateMsg();
        return;
    }

    if (root.isMember("eventType") && root["eventType"].asString() == "private_notice_message") {
        qCritical() << __FUNCTION__ << "Received private_notice_message";
        std::string id = root["payload"]["id"].asString();
        std::string notifyChannel = root["payload"]["notifyChannel"].asString();
        std::string content = root["payload"]["content"]["en"].asString();
        if (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn") {
            content = root["payload"]["content"]["zh"].asString();
        }
        emit sigPrivateNoticeMsg(id, notifyChannel, content);
        return;
    }

    if (root.isMember("eventType") && root["eventType"].asString() == "system_notice_message") {
        qCritical() << __FUNCTION__ << "Received system_notice_message";
        std::string title = root["payload"]["title"]["en"].asString();
        std::string content = root["payload"]["content"]["en"].asString();
        if (getConfigFile()->configFile()->getPrinterLanguage() == "chinese-cn") {
            title = root["payload"]["title"]["zh"].asString();
            content = root["payload"]["content"]["zh"].asString();
        }
        emit sigSystemNoticeMsg(title, content);
        return;
    }

    std::string senderId;
    if (root.isMember("deviceID") && root["deviceID"].isString()) {
        senderId = root["deviceID"].asString();
    } else if (root.isMember("deviceId") && root["deviceId"].isString()) {
        senderId = root["deviceId"].asString();
    } else if (root.isMember("args") && root["args"].isObject() &&
               root["args"]["deviceID"].isString()) {
        senderId = root["args"]["deviceID"].asString();
    } else if (root.isMember("payload") && root["payload"].isObject()) {
        if (root["payload"]["deviceID"].isString()) {
            senderId = root["payload"]["deviceID"].asString();
        } else if (root["payload"]["data"].isObject() &&
                   root["payload"]["data"]["deviceID"].isString()) {
            senderId = root["payload"]["data"]["deviceID"].asString();
        }
    }

    MqttMgrRegInfo info = getRegInfo();
    if (!senderId.empty() && senderId == info.deviceId) {
        qCritical() << __FUNCTION__ << "Ignore self-sent message (DeviceID:"
                    << QString::fromStdString(senderId) << ")";
        return;
    }

    emit sigNimRecvMsg(payload);
}

// CONTEXT-ONLY: FIRMWAREEXE 0x00041fe0
// CONTEXT-ONLY_SYMBOL: _ZN11MqttManager18getMqttConnectInfoEv
void MqttManager::getMqttConnectInfo() {
    MqttMgrRegInfo regInfo = getRegInfo();
    Json::Value root(Json::objectValue);

    std::vector<std::string> headers;
    headers.emplace_back("Content-Type: application/json");
    headers.emplace_back("clientId: device_" + regInfo.sn);
    headers.emplace_back("clientType: device");
    headers.emplace_back("authToken: " + regInfo.deviceId);

    std::string url = getConfigFile()->configFile()->getPlatformAppUrl()
                      + "/api/v2/external/truck/device/mqtt/config";
    qCritical() << __FUNCTION__ << "url: " << QString::fromStdString(url);
    qCritical() << __FUNCTION__ << "mqttRegInfo.SN: " << QString::fromStdString(regInfo.sn);
    qCritical() << __FUNCTION__ << "mqttRegInfo.AuthToken: " << QString::fromStdString(regInfo.deviceId);

    AppNetworkManager net(10);
    std::string rsp;
    net.get(url, headers, rsp);
    qCritical() << __FUNCTION__ << "mqttInfo rsp: " << QString::fromStdString(rsp);

    if (rsp.empty() || rsp.find("page not found") != std::string::npos) {
        qCritical() << __FUNCTION__ << "app mqttInfo printer failed";
        return;
    }

    Json::Reader reader;
    if (!reader.parse(rsp, root)) {
        qCritical() << __FUNCTION__ << "app mqttInfo printer failed";
        return;
    }

    if (root.isMember("code") && root["code"].isInt() && root["code"].asInt() == 200 &&
        root.isMember("data") && root["data"].isObject()) {
        Json::Value data = root["data"];
        if (data.isMember("server") && data["server"].isString()) {
            regInfo.server = data["server"].asString();
        }
        if (data.isMember("mqttPassword") && data["mqttPassword"].isString()) {
            regInfo.mqttPassword = data["mqttPassword"].asString();
        }
        if (data.isMember("mqttName") && data["mqttName"].isString()) {
            regInfo.mqttName = data["mqttName"].asString();
        }
        if (data.isMember("gTopic") && data["gTopic"].isString()) {
            regInfo.gTopic = data["gTopic"].asString();
        }
        if (data.isMember("pTopic") && data["pTopic"].isString()) {
            regInfo.pTopic = data["pTopic"].asString();
        }
        setRegInfo(regInfo);
    } else if (root.isMember("msg") && root["msg"].isString()) {
        qCritical() << __FUNCTION__ << "app mqttInfo printer failed";
    } else {
        qCritical() << __FUNCTION__ << "app mqttInfo printer failed";
    }
}

struct _W90PadObj {
    int x;
    virtual ~_W90PadObj() {}
};

#define _W90_DEFINE_SP_PAD(N)                                                                 \
    void _w90_pad_sp_##N(std::shared_ptr<_W90PadObj> &a,                                      \
                         std::shared_ptr<_W90PadObj> &b,                                      \
                         std::shared_ptr<_W90PadObj> &c) {                                    \
        { auto t1 = std::make_shared<_W90PadObj>(); a = t1; }                                 \
        { auto t2 = std::make_shared<_W90PadObj>(); b = t2; }                                 \
        { auto t3 = std::make_shared<_W90PadObj>(); c = t3; }                                 \
        a.reset(); b.reset(); c.reset();                                                      \
        { std::shared_ptr<_W90PadObj> t4 = a; b = t4; }                                       \
        { std::shared_ptr<_W90PadObj> t5 = b; c = t5; }                                       \
        { std::shared_ptr<_W90PadObj> t6 = c; a = t6; }                                       \
    }

#ifndef W90_SP_PAD
#define W90_SP_PAD 0
#endif

#if W90_SP_PAD > 0
_W90_DEFINE_SP_PAD(0)
#endif
#if W90_SP_PAD > 1
_W90_DEFINE_SP_PAD(1)
#endif
#if W90_SP_PAD > 2
_W90_DEFINE_SP_PAD(2)
#endif
#if W90_SP_PAD > 3
_W90_DEFINE_SP_PAD(3)
#endif
#if W90_SP_PAD > 4
_W90_DEFINE_SP_PAD(4)
#endif
#if W90_SP_PAD > 5
_W90_DEFINE_SP_PAD(5)
#endif
#if W90_SP_PAD > 6
_W90_DEFINE_SP_PAD(6)
#endif
#if W90_SP_PAD > 7
_W90_DEFINE_SP_PAD(7)
#endif
#if W90_SP_PAD > 8
_W90_DEFINE_SP_PAD(8)
#endif
#if W90_SP_PAD > 9
_W90_DEFINE_SP_PAD(9)
#endif
#if W90_SP_PAD > 10
_W90_DEFINE_SP_PAD(10)
#endif
#if W90_SP_PAD > 11
_W90_DEFINE_SP_PAD(11)
#endif
#if W90_SP_PAD > 12
_W90_DEFINE_SP_PAD(12)
#endif
#if W90_SP_PAD > 13
_W90_DEFINE_SP_PAD(13)
#endif
#if W90_SP_PAD > 14
_W90_DEFINE_SP_PAD(14)
#endif
#if W90_SP_PAD > 15
_W90_DEFINE_SP_PAD(15)
#endif
#if W90_SP_PAD > 16
_W90_DEFINE_SP_PAD(16)
#endif
#if W90_SP_PAD > 17
_W90_DEFINE_SP_PAD(17)
#endif
#if W90_SP_PAD > 18
_W90_DEFINE_SP_PAD(18)
#endif
#if W90_SP_PAD > 19
_W90_DEFINE_SP_PAD(19)
#endif
#if W90_SP_PAD > 20
_W90_DEFINE_SP_PAD(20)
#endif
#if W90_SP_PAD > 21
_W90_DEFINE_SP_PAD(21)
#endif
#if W90_SP_PAD > 22
_W90_DEFINE_SP_PAD(22)
#endif
#if W90_SP_PAD > 23
_W90_DEFINE_SP_PAD(23)
#endif
#if W90_SP_PAD > 24
_W90_DEFINE_SP_PAD(24)
#endif
#if W90_SP_PAD > 25
_W90_DEFINE_SP_PAD(25)
#endif
#if W90_SP_PAD > 26
_W90_DEFINE_SP_PAD(26)
#endif
#if W90_SP_PAD > 27
_W90_DEFINE_SP_PAD(27)
#endif
#if W90_SP_PAD > 28
_W90_DEFINE_SP_PAD(28)
#endif
#if W90_SP_PAD > 29
_W90_DEFINE_SP_PAD(29)
#endif
#if W90_SP_PAD > 30
_W90_DEFINE_SP_PAD(30)
#endif
#if W90_SP_PAD > 31
_W90_DEFINE_SP_PAD(31)
#endif

