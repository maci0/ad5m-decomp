#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class Language {
public:
    static Language *instLanguage;
};

Language *Language::instLanguage = 0;

// ADDRESS: FIRMWAREEXE 0x000376d4
// SYMBOL: _GLOBAL__sub_I__ZN8Language12instLanguageE
static void _sub_i_anchor() {}
