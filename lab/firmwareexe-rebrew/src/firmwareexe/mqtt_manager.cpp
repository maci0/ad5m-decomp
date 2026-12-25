#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_mqtt_manager_rodata_anchor() { return __func__; }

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

    MqttMgrRegInfo getRegInfo();
    void stopConnectMqtt();
    void mqttLogout();
};

// ADDRESS: FIRMWAREEXE 0x0003d478
// SYMBOL: _ZN11MqttManager10getRegInfoEv
MqttMgrRegInfo MqttManager::getRegInfo() {
    QMutexLocker locker(&m_regMutex);
    return m_regInfo;
}

// ADDRESS: FIRMWAREEXE 0x00042e40
// SYMBOL: _ZN11MqttManager15stopConnectMqttEv
void MqttManager::stopConnectMqtt() {
    qCritical() << __FUNCTION__ << "Stop MQTT connection actively";
    m_stopConnect = true;
    mqttLogout();
}
