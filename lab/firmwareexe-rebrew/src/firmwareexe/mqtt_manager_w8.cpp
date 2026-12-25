#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_mqtt_manager_w8_rodata_anchor() { return __func__; }

class MqttManager : public QObject {
public:
    class MqttCallback {
    public:
        virtual ~MqttCallback();
        virtual void connection_lost(const std::string &cause);
        MqttManager *m_manager; // +0x04
    };

    void sigMqttConnectLost();
};

// ADDRESS: FIRMWAREEXE 0x00042a1c
// SYMBOL: _ZN11MqttManager12MqttCallback15connection_lostERKSs
void MqttManager::MqttCallback::connection_lost(const std::string &cause) {
    qCritical() << __FUNCTION__
                << "\n===== MQTT connection lost ====="
                << "\n  Cause: "
                << (cause.empty() ? QString("Unknown") : QString::fromStdString(cause));
    emit m_manager->sigMqttConnectLost();
}
