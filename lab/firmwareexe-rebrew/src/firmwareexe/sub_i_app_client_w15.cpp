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

class FanRunInfo {
public:
    ~FanRunInfo();
};

struct AppRegInfo;
class AppClient {
public:
    AppClient(const AppRegInfo &, const std::string &, int);
};

AppClient::AppClient(const AppRegInfo &, const std::string &, int) {}

void _use_app_client() {
    (void)ffsdk::Singleton<FanRunInfo>::m_instance.get();
    (void)&ffsdk::Singleton<FanRunInfo>::m_mutex;
}

// ADDRESS: FIRMWAREEXE 0x00038854
// SYMBOL: _GLOBAL__sub_I__ZN9AppClientC2ERK10AppRegInfoRKSsi
static void _sub_i_anchor() {}
