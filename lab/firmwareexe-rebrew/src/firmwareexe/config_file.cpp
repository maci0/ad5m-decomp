#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <fstream>
#include <string>
#include <map>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ in Config methods pools via ldr [pc].
static const char *__attribute__((used)) s_config_file_rodata_anchor() { return __func__; }

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex; // +0x00
};
} // namespace ffsdk

namespace Json {
enum ValueType {
    nullValue = 0
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c
    ptrdiff_t start_;       // +0x10
    ptrdiff_t limit_;       // +0x14 (sizeof == 0x18)

    Value(ValueType type = nullValue);
    Value(int v);
    Value(unsigned int v);
    Value(long long v);
    Value(double v);
    Value(bool v);
    Value(const std::string &v);
    Value(const Value &other);
    ~Value();
    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    bool isMember(const char *key) const;
    std::string toStyledString() const;
};
} // namespace Json

class Config {
public:
    static std::string TEST_BOOTSTRAP_URL;
    static std::string DEFAULT_BOOTSTRAP_URL;
    static std::string DEFAULT_PLATFORM_APP_URL;
    static std::string DEFAULT_PLATFORM_HEALTHX_URL;
    static std::string TEST_PLATFORM_APP_URL;

    Config();
    ~Config();

    int readFromConfig();
    int writeToConfig();
    void initLogConfig();
    void initGeneralConfig();
    void initFlashCloudConfig();
    void initPolarCloudConfig();
    void initPrinterosCloudConfig();
    void initCameraConfig();
    void initFilamentConfig();
    void initNetworkConfig();
    void initLeftExtruderOffset();
    void initWebConsoleConfig();
    void initAppUserInfoConfig();
    void initPlatformConfig();
    void initUpdateConfig();
    void initRootConfig();
    void initWebConsoleInfo();
    void savePlatformConfig();
    void saveUpdateConfig();
    void setUpdateTestEnv(bool testEnv);

    bool getBuzzerStatus();
    bool getLedStatus();
    bool getLeftFilamentDetect();
    bool getRightFilamentDetect();
    double getExtruderCalibrationValue();
    float getFilamentCumulative();
    int getNozzleTempDifferentValue();
    int getPrinterTotalTime();
    std::string getPrinterLanguage();
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
    std::string getSelectExtruder();
    int getBrightness();
    int getFanSpeed();
    bool getFanStatus();
    bool getGuideStatus();
    bool getFirstBuild();
    int getExtruderLight();
    int getOffsetBuild();
    bool getRecoverStatus();
    bool getPowerStatus();
    bool getLcdProtect();
    int getPowerDelayTime();
    int getKeepTempTime();
    bool getAirStatus();
    int getXYZProtectTotalTime();
    bool getAutoCalibratonAppData();
    bool getAutoCalibratonEveryPrint();
    bool getInternalFilter();
    bool getExternalFilter();
    float getLevelPrintPointZ();
    std::string getExtruderTypeInfo();
    std::string getPrinterLocalName();
    bool getCheckZFrist();
    bool getCheckAppFrist();
    unsigned long long getCmdLastMsgId();

    void setFanSpeed(int v);
    void setFanStatus(bool v);
    void setLeftFilamentDetect(bool v);
    void setRightFilamentDetect(bool v);
    void setBuzzerStatus(bool v);
    void setLedStatus(bool v);
    void setExtruderCalibrationValue(double v);
    void setFilamentCumulative(float v);
    void setNozzleTempDifferentValue(int v);
    void setPrinterTotalTime(int v);
    void setPrinterLanguage(const std::string &v);
    void setPrinterSerialNumber(const std::string &v);
    void setPrinterName(const std::string &v);
    void setSelectExtruder(const std::string &v);
    void setGuideStatus(bool v);
    void setFirstBuild(bool v);
    void setExtruderLight(int v);
    void setOffsetBuild(int v);
    void setRecoverStatus(bool v);
    void setPowerStatus(bool v);
    void setLcdProtect(bool v);
    void setKeepTempTime(int v);
    void setAirStatus(bool v);
    void setXYZProtectTotalTime(int v);
    void setAutoCalibratonAppData(bool v);
    void setAutoCalibratonEveryPrint(bool v);
    void setInternalFilter(bool v);
    void setExternalFilter(bool v);
    void setLevelPrintPointZ(float v);
    void setExtruderTypeInfo(const std::string &v);
    void setPrinterLocalName(const std::string &v);
    void setPowerDelayTime(int v);
    void setCheckZFrist(bool v);
    void setCheckAppFrist(bool v);

    Json::Value m_rootJson;              // +0x00
    int m_logLevel;                      // +0x18
    std::string m_logSaveDir;            // +0x1c
    Json::Value m_logJson;               // +0x20
    bool m_leftFilamentDetect;           // +0x38
    bool m_rightFilamentDetect;          // +0x39
    bool m_buzzerStatus;                 // +0x3a
    bool m_ledStatus;                    // +0x3b
    std::string m_lanModeCode;           // +0x3c
    double m_extruderCalibrationValue;   // +0x40
    float m_filamentCumulative;          // +0x48
    int m_nozzleTempDifferentValue;      // +0x4c
    int m_printerTotalTime;              // +0x50
    int m_xyzProtectTotalTime;           // +0x54
    std::string m_printerLanguage;       // +0x58
    std::string m_printerSerialNumber;   // +0x5c
    std::string m_printerName;           // +0x60
    std::string m_selectExtruder;        // +0x64
    std::string m_printerLocalName;      // +0x68
    std::string m_extruderTypeInfo;      // +0x6c
    std::string m_fileModifyTime;        // +0x70
    int m_brightness;                    // +0x74
    bool m_fanStatus;                    // +0x78
    int m_fanSpeed;                      // +0x7c
    bool m_guideStatus;                  // +0x80
    bool m_firstBuild;                   // +0x81
    int m_extruderLight;                 // +0x84
    int m_keepTempTime;                  // +0x88
    int m_offsetBuild;                   // +0x8c
    int m_powerDelayTime;                // +0x90
    bool m_recoverStatus;                // +0x94
    bool m_powerStatus;                  // +0x95
    bool m_lcdProtect;                   // +0x96
    bool m_airStatus;                    // +0x97
    bool m_autoCalibratonEveryPrint;     // +0x98
    bool m_autoCalibratonAppData;        // +0x99
    bool m_internalFilter;               // +0x9a
    bool m_externalFilter;               // +0x9b
    bool m_checkZFrist;                  // +0x9c
    bool m_checkAppFrist;                // +0x9d
    float m_levelPrintPointZ;            // +0xa0
    unsigned long long m_cmdLastMsgId;   // +0xa8
    Json::Value m_generalJson;           // +0xb0
    bool m_flashCloudStatus;             // +0xc8
    std::string m_flashCloudAccount;     // +0xcc
    std::string m_flashCloudRegCode;     // +0xd0
    std::string m_flashCloudServerUrl;   // +0xd4
    Json::Value m_flashCloudJson;        // +0xd8
    bool m_polarCloudStatus;             // +0xf0
    std::string m_polarCloudAccount;     // +0xf4
    std::string m_polarCloudPINCode;     // +0xf8
    std::string m_polarCloudSerialNo;    // +0xfc
    Json::Value m_polarCloudJson;        // +0x100
    bool m_printerOsStatus;              // +0x118
    std::string m_printerOsCode;         // +0x11c
    std::string m_printerOsToken;        // +0x120
    Json::Value m_printerOsJson;         // +0x128
    float m_cameraDelay;                 // +0x140
    bool m_cameraStatus;                 // +0x144
    bool m_cameraVideoStatus;            // +0x145
    Json::Value m_cameraJson;            // +0x148
    bool m_wifiHotspotStatus;            // +0x160
    bool m_wifiStationStatus;            // +0x161
    bool m_ethernetStatus;               // +0x162
    bool m_lanModeStatus;                // +0x163
    bool m_networkUdhcpcStatus;          // +0x164
    bool m_networkManualStatus;          // +0x165
    std::string m_networkIp;             // +0x168
    std::string m_networkGateway;        // +0x16c
    std::string m_networkNetmask;        // +0x170
    std::string m_networkDns;            // +0x174
    Json::Value m_networkJson;           // +0x178
    float m_leftExtruderXOffset;         // +0x190
    float m_leftExtruderYOffset;         // +0x194
    float m_leftExtruderZOffset;         // +0x198
    float m_zProbeOffset;                // +0x19c
    Json::Value m_leftExtruderOffsetJson;// +0x1a0
    bool m_webConsoleFirst;              // +0x1b8
    std::string m_webConsoleUser;        // +0x1bc
    std::string m_webConsolePass;        // +0x1c0
    Json::Value m_webConsoleJson;        // +0x1c8
    std::string m_info_str_1e0;          // +0x1e0
    std::string m_info_str_1e4;          // +0x1e4
    std::string m_info_str_1e8;          // +0x1e8
    int m_info_int_1ec[7];               // +0x1ec..+0x207
    int m_info_int_208;                  // +0x208
    std::string m_info_str_20c;          // +0x20c
    std::string m_info_str_210;          // +0x210
    std::string m_info_str_214;          // +0x214
    int m_info_int_218;                  // +0x218
    std::string m_info_str_21c;          // +0x21c
    int m_info_int_220;                  // +0x220
    std::string m_info_str_224;          // +0x224
    int m_filamentType;                  // +0x228
    std::string m_filament;              // +0x22c
    Json::Value m_filamentConfigJson;    // +0x230
    std::string m_userName;              // +0x248
    std::string m_userImage;             // +0x24c
    Json::Value m_appUserInfoJson;       // +0x250
    std::string m_platformAppUrl;        // +0x268
    std::string m_platformHealthxUrl;    // +0x26c
    std::string m_bootstrapUrl;          // +0x270
    std::string m_cloudDomain;           // +0x274
    std::string m_mqttDomain;            // +0x278
    std::string m_ossDomain;             // +0x27c
    std::string m_cdnDomain;             // +0x280
    std::string m_apiDomain;             // +0x284
    int64_t m_lastDomainSyncMs;          // +0x288
    Json::Value m_platformJson;          // +0x290
    bool m_updateTestEnv;                // +0x2a8
    bool m_manualEnvLock;                // +0x2a9
    uint8_t pad_2aa[0x16];               // +0x2aa..+0x2bf
    Json::Value m_updateJson;            // +0x2c0
    ffsdk::Mutex m_fileMutex;            // +0x2d8
    ffsdk::Mutex m_mutex;                // +0x2f0
};

std::string Config::TEST_BOOTSTRAP_URL = "";
std::string Config::DEFAULT_BOOTSTRAP_URL = "";
static const QString ICON_PATH = ":/res/icon/";
#include <iostream>
std::string Config::DEFAULT_PLATFORM_APP_URL = "";
std::string Config::DEFAULT_PLATFORM_HEALTHX_URL = "";
std::string Config::TEST_PLATFORM_APP_URL = "";

// ADDRESS: FIRMWAREEXE 0x000ec374
// SYMBOL: _ZN6ConfigD1Ev
Config::~Config() {
}

// ADDRESS: FIRMWAREEXE 0x000f3818
// SYMBOL: _ZN6Config17initGeneralConfigEv
void Config::initGeneralConfig() {
    m_printerTotalTime = 0;
    m_filamentCumulative = 0.0f;
    m_xyzProtectTotalTime = 0;
    if (m_rootJson.isMember("general")) {
        m_generalJson = m_rootJson["general"];
        getBuzzerStatus();
        getLedStatus();
        getLeftFilamentDetect();
        getRightFilamentDetect();
        getExtruderCalibrationValue();
        getFilamentCumulative();
        getNozzleTempDifferentValue();
        getPrinterTotalTime();
        getPrinterLanguage();
        getPrinterSerialNumber();
        getPrinterName();
        getSelectExtruder();
        getBrightness();
        getFanSpeed();
        getFanStatus();
        getGuideStatus();
        getFirstBuild();
        getExtruderLight();
        getOffsetBuild();
        getRecoverStatus();
        getPowerStatus();
        getLcdProtect();
        getPowerDelayTime();
        getKeepTempTime();
        getAirStatus();
        getXYZProtectTotalTime();
        getAutoCalibratonAppData();
        getAutoCalibratonEveryPrint();
        getInternalFilter();
        getExternalFilter();
        getLevelPrintPointZ();
        getExtruderTypeInfo();
        getPrinterLocalName();
        getCheckZFrist();
        getCheckAppFrist();
        getCmdLastMsgId();
    } else {
        setFanSpeed(10);
        setFanStatus(false);
        setLeftFilamentDetect(true);
        setRightFilamentDetect(true);
        setBuzzerStatus(true);
        setLedStatus(true);
        setExtruderCalibrationValue(-3.0);
        setFilamentCumulative(0.0f);
        setNozzleTempDifferentValue(10);
        setPrinterTotalTime(0);
        setPrinterLanguage("english");
        setPrinterSerialNumber("123456");
        setPrinterName("Adventurer 5M Pro");
        setSelectExtruder("0.4-300");
        getBrightness();
        setGuideStatus(true);
        setFirstBuild(false);
        setExtruderLight(100);
        setOffsetBuild(0);
        setRecoverStatus(false);
        setPowerStatus(false);
        setLcdProtect(false);
        setKeepTempTime(5);
        setAirStatus(false);
        setXYZProtectTotalTime(1);
        setAutoCalibratonAppData(false);
        setAutoCalibratonEveryPrint(false);
        setInternalFilter(false);
        setExternalFilter(false);
        setLevelPrintPointZ(0.0f);
        setExtruderTypeInfo("0.4mm");
        setPrinterLocalName("Group A");
        setPowerDelayTime(30);
        setCheckZFrist(true);
        setCheckAppFrist(true);
    }
}
