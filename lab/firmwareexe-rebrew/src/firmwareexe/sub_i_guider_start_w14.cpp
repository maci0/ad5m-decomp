#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class GuiderStart {
public:
    static GuiderStart *instGuiderStart;
};

GuiderStart *GuiderStart::instGuiderStart = 0;

// ADDRESS: FIRMWAREEXE 0x000380e4
// SYMBOL: _GLOBAL__sub_I__ZN11GuiderStart15instGuiderStartE
static void _sub_i_anchor() {}
