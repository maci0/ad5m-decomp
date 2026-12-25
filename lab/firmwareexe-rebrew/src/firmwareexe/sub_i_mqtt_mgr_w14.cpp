#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class QObject;

class MqttManager {
public:
    MqttManager(QObject *parent);
};

// ADDRESS: FIRMWAREEXE 0x0003585c
// SYMBOL: _GLOBAL__sub_I__ZN11MqttManagerC2EP7QObject
MqttManager::MqttManager(QObject *parent) {
    (void)parent;
}
