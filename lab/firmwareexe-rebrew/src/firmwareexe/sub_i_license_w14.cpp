#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

class License {
public:
    static License *instLicense;
};

License *License::instLicense = 0;

// ADDRESS: FIRMWAREEXE 0x00038400
// SYMBOL: _GLOBAL__sub_I__ZN7License11instLicenseE
static void _sub_i_anchor() {}
