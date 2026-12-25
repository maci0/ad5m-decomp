#include <stdint.h>
#include <stddef.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_mqtt_manager_w9_rodata_anchor() { return __func__; }

struct MqttMgrRegInfo {
    std::string server;
    std::string sn;
    std::string mqttPassword;
    std::string mqttName;
    std::string gTopic;
    std::string pTopic;
    std::string deviceId;
    std::string s7;
    std::string s8;
    std::string s9;
};

namespace mqtt {
class message {
public:
    uint8_t pad00[0x30];
    std::shared_ptr<const std::string> topic_;   // +0x30
    std::shared_ptr<const std::string> payload_; // +0x38

    const std::string &get_topic() const {
        static const std::string EMPTY_STR;
        return topic_ ? *topic_ : EMPTY_STR;
    }
    std::string to_string() const {
        static const std::string EMPTY_STR;
        return payload_ ? *payload_ : EMPTY_STR;
    }
};
} // namespace mqtt

class MqttManager : public QObject {
public:
    void *m_client;            // +0x08
    void *m_callback;          // +0x0c
    bool m_connected;          // +0x10
    bool m_stopConnect;        // +0x11
    bool m_b12;                // +0x12
    uint8_t m_pad13;           // +0x13
    MqttMgrRegInfo m_regInfo;  // +0x14 (40B -> +0x3c)
    QMutex m_clientMutex;      // +0x3c
    QMutex m_regMutex;         // +0x40

    explicit MqttManager(QObject *parent = 0);
    virtual ~MqttManager();
    void handleRecvMsg(const std::string &topic, const std::string &payload);

    class MqttCallback {
    public:
        virtual ~MqttCallback();
        virtual void message_arrived(std::shared_ptr<const mqtt::message> msg);
        MqttManager *m_manager; // +0x04
    };
};

// ADDRESS: FIRMWAREEXE 0x0003dcc4
// SYMBOL: _ZN11MqttManagerC2EP7QObject
MqttManager::MqttManager(QObject *parent)
    : QObject(parent), m_client(0), m_callback(0), m_connected(false), m_stopConnect(false), m_b12(false) {
    qCritical() << __FUNCTION__ << "Initialize MQTT manager.";
    m_regInfo = MqttMgrRegInfo();
}

// UNPROMOTED: FIRMWAREEXE 0x00042bf0
// NEAR_MISS (554/648 at iug=52): _ZN11MqttManager12MqttCallback15message_arrivedESt10shared_ptrIKN4mqtt7messageEE
void MqttManager::MqttCallback::message_arrived(std::shared_ptr<const mqtt::message> msg) {
    if (!msg || !m_manager) {
        qCritical() << __FUNCTION__ << "Invalid message/manager instance";
        return;
    }
    m_manager->handleRecvMsg(msg->get_topic(), msg->to_string());
}
