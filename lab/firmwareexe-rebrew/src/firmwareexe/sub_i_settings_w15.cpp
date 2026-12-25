#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>
#include <string>

static const std::string LIB_NAME("Paho MQTT C++ (mqttpp) v. 1.2");
static const std::string COPYRIGHT("Copyright (c) 2013-2020 Frank Pagliughi");

#include <memory>

namespace ffsdk {
struct Mutex {
    char pad[0x18];
    Mutex();
    ~Mutex();
};
template <typename T>
class Singleton {
public:
    static std::unique_ptr<T> m_instance;
    static Mutex m_mutex;
};
template <typename T> std::unique_ptr<T> Singleton<T>::m_instance;
template <typename T> Mutex Singleton<T>::m_mutex;
}

class CameraFacade {
public:
    ~CameraFacade();
};

class Settings {
public:
    static Settings *instSettings;
};

Settings *Settings::instSettings = 0;

void _use_settings() {
    (void)ffsdk::Singleton<CameraFacade>::m_instance.get();
    (void)&ffsdk::Singleton<CameraFacade>::m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x00035c20
// SYMBOL: _GLOBAL__sub_I__ZN8Settings12instSettingsE
static void _sub_i_anchor() {}
