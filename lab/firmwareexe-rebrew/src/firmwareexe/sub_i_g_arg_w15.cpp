#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

struct ThreadArg {
    int f0;
    std::string s1;
    std::string s2;
    std::string s3;
    int f10;
    std::string s4;
    std::string s5;
    std::string s6;
    std::string s7;
    std::string s8;
    std::string s9;
    std::string s10;
    char pad[0x0c];
};

ThreadArg g_arg;

// ADDRESS: FIRMWAREEXE 0x0003707c
// SYMBOL: _GLOBAL__sub_I_g_arg
static void _sub_i_anchor() {}
