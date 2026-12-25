#include <string>

class Config {
public:
    static Config *m_singletonConfig;
    static std::string DEFAULT_PLATFORM_APP_URL;
    static std::string DEFAULT_PLATFORM_HEALTHX_URL;
    static std::string TEST_PLATFORM_APP_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    static std::string TEST_BOOTSTRAP_URL;
};

Config *Config::m_singletonConfig = 0;

#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";

#include <iostream>

std::string Config::DEFAULT_PLATFORM_APP_URL("https://api.voxelshare.com");
std::string Config::DEFAULT_PLATFORM_HEALTHX_URL("https://api.fdmcloud.flashforge.com/healthx/liveness");
std::string Config::TEST_PLATFORM_APP_URL("https://api.flash3dcloud.com:32443");
std::string Config::DEFAULT_BOOTSTRAP_URL("https://center.voxelshare.com");
std::string Config::TEST_BOOTSTRAP_URL("https://api.flash3dcloud.com:32443");

const std::string *_ref_config_urls(int c) {
    return c ? &Config::TEST_BOOTSTRAP_URL : &Config::DEFAULT_BOOTSTRAP_URL;
}

// ADDRESS: FIRMWAREEXE 0x00036dec
// SYMBOL: _GLOBAL__sub_I__ZN6Config17m_singletonConfigE
static void _sub_i_anchor() {}
