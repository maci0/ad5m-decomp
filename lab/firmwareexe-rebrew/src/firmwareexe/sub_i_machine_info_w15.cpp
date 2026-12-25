#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

class QTranslator;

class MachineInfo {
public:
    static QTranslator *translator;
};

QTranslator *MachineInfo::translator = 0;

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

const QString *_ref_icon_mi() { return &ICON_PATH; }
QTranslator *_ref_translator_mi() { return MachineInfo::translator; }

// ADDRESS: FIRMWAREEXE 0x00038528
// SYMBOL: _GLOBAL__sub_I__ZN11MachineInfo10translatorE
static void _sub_i_anchor() {}
