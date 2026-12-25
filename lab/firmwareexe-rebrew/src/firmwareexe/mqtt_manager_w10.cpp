#include <stdint.h>
#include <stddef.h>
#include <memory>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_mqtt_manager_w10_rodata_anchor() { return __func__; }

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
    void handleRecvMsg(const std::string &topic, const std::string &payload);

    class MqttCallback {
    public:
        virtual ~MqttCallback();
        virtual void message_arrived(std::shared_ptr<const mqtt::message> msg);
        MqttManager *m_manager; // +0x04
    };
};

// ADDRESS: FIRMWAREEXE 0x00042bf0
// SYMBOL: _ZN11MqttManager12MqttCallback15message_arrivedESt10shared_ptrIKN4mqtt7messageEE
void MqttManager::MqttCallback::message_arrived(std::shared_ptr<const mqtt::message> msg) {
    if (!msg || !m_manager) {
        qCritical() << __FUNCTION__ << "Invalid message/manager instance";
        return;
    }
    m_manager->handleRecvMsg(msg->get_topic(), msg->to_string());
}
