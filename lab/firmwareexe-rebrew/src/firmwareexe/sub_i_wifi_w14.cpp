#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class QObject;

namespace WIFINAMESPACE {
class Wifi {
public:
    Wifi(const std::string &a, const std::string &b, QObject *parent);
};
}

// ADDRESS: FIRMWAREEXE 0x0003641c
// SYMBOL: _GLOBAL__sub_I__ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
WIFINAMESPACE::Wifi::Wifi(const std::string &a, const std::string &b, QObject *parent) {
    (void)a; (void)b; (void)parent;
}
