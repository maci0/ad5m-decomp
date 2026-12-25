#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class LoadFilament {
public:
    static LoadFilament *instLoadFilament;
};

LoadFilament *LoadFilament::instLoadFilament = 0;

// ADDRESS: FIRMWAREEXE 0x000374c8
// SYMBOL: _GLOBAL__sub_I__ZN12LoadFilament16instLoadFilamentE
static void _sub_i_anchor() {}
