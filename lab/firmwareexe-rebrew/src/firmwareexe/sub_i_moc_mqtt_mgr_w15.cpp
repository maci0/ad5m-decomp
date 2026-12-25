#include <iostream>
#include <string>
#include <QtCore/QObject>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class MqttManager {
public:
    static void qt_static_metacall(QObject *, QMetaObject::Call, int, void **);
};

// ADDRESS: FIRMWAREEXE 0x000397f0
// SYMBOL: _GLOBAL__sub_I__ZN11MqttManager18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void MqttManager::qt_static_metacall(QObject *o, QMetaObject::Call c, int id, void **a) {
    (void)o; (void)c; (void)id; (void)a;
}
