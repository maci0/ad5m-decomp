// TU layout (getter half of Config.cpp, plain -O2, 49 anchored rows,
// all kind=FUNCTION RELOC — first-party, not LIBRARY; Json::Value
// slots below are declarations only, never defined here):
// getPlatformAppUrl @0xecba8 .. getLcdProtect @0xf20a8 in VA order.
// One original Config.cpp TU (STT_FILE Config.cpp 202 funcs/49422B,
// metadata/tu-coverage.txt); this file is its getter half (one
// Config def, 49 getters in VA order). Setter/typed siblings stay
// separate by flag/layout (below): setters interleave in VA order
// (setLeftExtruderXOffset @0xed010 between getPlatformHealthxUrl
// and getLeftExtruderXOffset), so getter/setter split is a
// tree artefact, not two original TUs.
// Pair with ff_batch8_config_set.cpp (setter half, -O2 -std=gnu++11,
// VA-contiguous interleaved 0xed010..0xf4928) and typed-layout
// offshoots getBootstrapUrl/setRegionDomains in ff_batch10_small.cpp
// (-O2 -std=gnu++11 -ffunction-sections). The three Config layouts
// and per-row cflags differ intentionally; unifying them needs
// firmwareexe-qt-and-types + a rebrew rebind, so do not merge/move
// definitions across the three files without re-verify. This TU keeps
// the raw-union Config layout (mutex @+0x2f0). getBootstrapUrl
// @0x000ecc30 (ff_batch10_small.cpp, typed layout) lies between
// getPlatformHealthxUrl @0x000ecbec and getRegionDomains @0x000ecc9c
// (ff_batch9_polish.cpp) in .symtab VA order: same original Config TU,
// split only by layout + per-row cflags.
// Config layout consolidated 2026-12-14: the two-slot `strings` view is
// replaced by the full named raw-view over identical 0x2f0 bytes
// (spellings/offsets per ff_batch9_config_str.cpp Config union and
// ff_batch8_config_set.cpp `typed` view; every getter body below keeps
// its raw+off access verbatim, so codegen is unchanged). Plain -O2 has
// no unrestricted unions, so std::string/Json::Value slots stay 4B/24B
// raw arrays. Note +0x268 is m_platformAppUrl (setPlatformAppUrl writes
// raw+0x268 and raw+0x274), not ff_batch10_small's m_s0_copy.
// Re-verified 2026-12-14 (scoped consolidation lane): renaming this
// getter half to config.cpp (STT_FILE Config.cpp) is blocked by the
// same .cpp rebind barrier as ff_batch9_moc10.cpp (`source rehome`
// refuses Config::getPlatformAppUrl even for the current file;
// `source binding rebind` refuses .cpp replacements as outside
// discovery roots). Flags/layout are already documented above as
// the reason getters/setters stay split; the rename additionally
// needs the toml-owning lane. Keep the ff_batch8_config_get.cpp binding.
// Consolidation re-planned 2026-12-15 (this lane, planner-verified):
// `tools/cpp_elf_import.py consolidate` (with --rebrew-toml) plans
// Config.cpp -> config.cpp conflict-free at -O2 (183/202 matched,
// movable includes this file's 49 getters; sources span
// ff_batch9_config_str.cpp:43, ff_batch8_config_set.cpp:69,
// ff_batch8_config_get.cpp:49 and 8 siblings, 5 cflags variants),
// yet rebrew 6.154.0 (on PATH via .venv; same-file rehome
// dry-run for 0x000ecba8 still refused: "does not define
// Config::getPlatformAppUrl") and the .cpp rebind refusal above
// bar executing it, so the getter/setter split stays until a
// toml-scoped lane picks one canonical flag set and rehomes
// per VA. Bodies unchanged; re-verified by direct Linaro 4.9.4
// compile (49/49 anchors at stock sizes).
// Probe corrected 2026-12-15 (rebrew 6.154.0): bare
// getPlatformAppUrl rehome still refused ("does not define
// getPlatformAppUrl") though defined at line 379, while
// getLogLevel @0xed4c0 bare-:NAME dry-run succeeds — applying
// it would rename the row to _getLogLevel, corrupting the
// mangled FUNCTION row. Bare (no :NAME) refuses every member
// (Config::getLogLevel etc.). Cross-file config.cpp move still
// needs new TU path + toml writes outside scoped paths; no VA
// moved. Bodies unchanged; verified 49/49 RELOC.
#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <map>

namespace ffsdk {
// Canonical layout per ffsdk.cpp:162: one pthread_mutex_t (24B on
// ARM32; Mutex::Mutex/lock/unlock pass &m_mutex). Same size as the
// former opaque uint8_t[0x18], so Config m_mutex stays at +0x2f0.
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    void lock();
    void unlock();
};
}

namespace Json {
// Canonical jsoncpp Value layout (jsoncpp.cpp Value /
// ff_batch9_config_str.cpp / ff_batch8_config_set.cpp Json::Value):
// ValueHolder union +0x00 (8B), bits_ +0x08, comments_ +0x0c,
// start_ +0x10, limit_ +0x14; sizeof 0x18 ARM32. Replaces the former
// opaque uint8_t pad[0x18] at identical span; getter bodies below
// only pass Value refs through operator[]/assign/isMember/as* calls
// and never touch members directly, so codegen is unchanged
// (verified by rebrew test). Assignment keeps the const& spelling
// this TU already proved RELOC: the by-value copy-and-swap spelling
// (ff_batch10_small.cpp) changes initCameraConfig codegen here
// (SIZE_MISMATCH, verified 2026-12-14) and must not be copied in.
class Value {
public:
    class CZString {
    public:
        const char *cstr_;
        unsigned int storage_;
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
    ptrdiff_t limit_;       // +0x14 (sizeof(Value)==0x18)
    bool isMember(const char *key) const;
    Value &operator[](const char *key);
    Value &operator=(const Value &other);
    int asInt() const;
    unsigned int asUInt() const;
    bool asBool() const;
    float asFloat() const;
    double asDouble() const;
};
typedef char Json_Value_size_0x18[sizeof(Json::Value) == 0x18 ? 1 : -1];
typedef char Json_Value_value_at_0x00[__builtin_offsetof(Json::Value, value_) == 0x00 ? 1 : -1];
typedef char Json_Value_comments_at_0x0c[__builtin_offsetof(Json::Value, comments_) == 0x0c ? 1 : -1];
typedef char Json_Value_limit_at_0x14[__builtin_offsetof(Json::Value, limit_) == 0x14 ? 1 : -1];
}

class Config {
// Canonical offsets per ff_batch9_config_str.cpp Config union /
// ff_batch8_config_set.cpp `typed` view (getter bodies there and here
// prove every slot: logLevel int @+0x18, leftExtruder floats
// @+0x190..0x19c, platform urls @+0x268/0x26c/0x270 (+appUrl copy
// @+0x274), platform json @+0x290, mutex @+0x2f0). raw[0x2f0] stays
// the sole byte view every body accesses via raw+off; the named
// view below adds no access, so codegen is unchanged. Plain -O2
// (no unrestricted unions) + ABI-dependent sizeof(std::string) keep
// string/Json slots as 4B/24B raw arrays (see ff_batch9_polish:
// new-ABI string moves mutex 0x2f0->0x358).
public:
    union {
        uint8_t raw[0x2f0];
        struct {
            uint8_t m_rootJson[0x18];              // +0x000
            int m_logLevel;                            // +0x018
            uint8_t m_logSaveDir[4];               // +0x01c std::string slot
            uint8_t m_logJson[0x18];               // +0x020
            bool m_leftFilamentDetect;                 // +0x038
            bool m_rightFilamentDetect;                // +0x039
            bool m_buzzerStatus;                       // +0x03a
            bool m_ledStatus;                          // +0x03b
            uint8_t m_lanModeCode[4];              // +0x03c std::string slot
            double m_extruderCalibrationValue;          // +0x040 (ff_batch9_config_str typed)
            float m_filamentCumulative;                // +0x048
            int m_nozzleTempDifferentValue;            // +0x04c
            int m_printerTotalTime;                    // +0x050
            int m_xyzProtectTotalTime;                 // +0x054
            uint8_t m_printerLanguage[4];          // +0x058 std::string slot
            uint8_t m_printerSerialNumber[4];      // +0x05c std::string slot
            uint8_t m_printerName[4];              // +0x060 std::string slot
            uint8_t m_selectExtruder[4];           // +0x064 std::string slot
            uint8_t m_printerLocalName[4];         // +0x068 std::string slot
            uint8_t m_extruderTypeInfo[4];         // +0x06c std::string slot
            uint8_t m_fileModifyTime[4];           // +0x070 std::string slot
            int m_brightness;                          // +0x074
            bool m_fanStatus;                          // +0x078
            uint8_t m_reserved79_[0x3];                // +0x079..0x07b alignment gap (typed view never accessed; getters use raw+off)
            int m_fanSpeed;                            // +0x07c
            bool m_guideStatus;                        // +0x080
            bool m_firstBuild;                         // +0x081
            uint8_t m_reserved82_[0x2];                // +0x082..0x083 alignment gap
            int m_extruderLight;                       // +0x084
            int m_keepTempTime;                        // +0x088
            int m_offsetBuild;                         // +0x08c (getOffsetBuild raw+0x8c)
            int m_powerDelayTime;                      // +0x090
            bool m_recoverStatus;                      // +0x094
            bool m_powerStatus;                      // +0x095
            bool m_lcdProtect;                         // +0x096
            bool m_airStatus;                          // +0x097
            bool m_autoCalibratonEveryPrint;           // +0x098
            bool m_autoCalibratonAppData;              // +0x099
            bool m_internalFilter;                     // +0x09a
            bool m_externalFilter;                     // +0x09b
            bool m_checkZFrist;                        // +0x09c
            bool m_checkAppFrist;                        // +0x09d
            uint8_t m_reserved9e_[0x2];                // +0x09e..0x09f alignment gap
            float m_levelPrintPointZ;                  // +0x0a0
            uint8_t m_reservedA4_[0x4];                // +0x0a4..0x0a7 alignment gap
            unsigned long long m_cmdLastMsgId;         // +0x0a8 (ff_batch9_config_str typed)
            uint8_t m_generalJson[0x18];           // +0x0b0
            bool m_flashCloudStatus;                   // +0x0c8
            uint8_t m_reservedC9_[0x3];                // +0x0c9..0x0cb alignment gap
            uint8_t m_flashCloudAccount[4];        // +0x0cc std::string slot
            uint8_t m_flashCloudRegCode[4];        // +0x0d0 std::string slot
            uint8_t m_flashCloudServerUrl[4];      // +0x0d4 std::string slot
            uint8_t m_flashCloudJson[0x18];        // +0x0d8
            bool m_polarCloudStatus;                   // +0x0f0
            uint8_t m_reservedF1_[0x3];                // +0x0f1..0x0f3 alignment gap
            uint8_t m_polarCloudAccount[4];        // +0x0f4 std::string slot
            uint8_t m_polarCloudPINCode[4];        // +0x0f8 std::string slot
            uint8_t m_polarCloudSerialNo[4];       // +0x0fc std::string slot
            uint8_t m_polarCloudJson[0x18];        // +0x100
            bool m_printerOsStatus;                    // +0x118
            uint8_t m_reserved119_[0x3];               // +0x119..0x11b alignment gap
            uint8_t m_printerOsCode[4];            // +0x11c std::string slot
            uint8_t m_printerOsToken[4];           // +0x120 std::string slot
            uint8_t m_reserved124_[0x4];               // +0x124..0x127 alignment gap
            uint8_t m_printerOsJson[0x18];         // +0x128
            float m_cameraDelay;                       // +0x140
            bool m_cameraStatus;                       // +0x144
            bool m_cameraVideoStatus;                  // +0x145
            uint8_t m_reserved146_[0x2];               // +0x146..0x147 alignment gap
            uint8_t m_cameraJson[0x18];            // +0x148
            bool m_wifiHotspotStatus;                  // +0x160
            bool m_wifiStationStatus;                // +0x161
            bool m_ethernetStatus;                     // +0x162
            bool m_lanModeStatus;                      // +0x163
            bool m_networkUdhcpcStatus;                // +0x164
            bool m_networkManualStatus;                // +0x165
            uint8_t m_reserved166_[0x2];               // +0x166..0x167 alignment gap
            uint8_t m_networkIp[4];                // +0x168 std::string slot
            uint8_t m_networkGateway[4];           // +0x16c std::string slot
            uint8_t m_networkNetmask[4];           // +0x170 std::string slot
            uint8_t m_networkDns[4];               // +0x174 std::string slot
            uint8_t m_networkJson[0x18];           // +0x178
            float m_leftExtruderXOffset;               // +0x190
            float m_leftExtruderYOffset;               // +0x194
            float m_leftExtruderZOffset;                 // +0x198
            float m_zProbeOffset;                      // +0x19c
            uint8_t m_leftExtruderOffsetJson[0x18]; // +0x1a0
            bool m_webConsoleFirst;                    // +0x1b8
            uint8_t m_reserved1B9_[0x3];               // +0x1b9..0x1bb alignment gap
            uint8_t m_webConsoleUser[4];           // +0x1bc std::string slot
            uint8_t m_webConsolePass[4];           // +0x1c0 std::string slot
            uint8_t m_reserved1C4_[0x4];               // +0x1c4..0x1c7 alignment gap
            uint8_t m_webConsoleJson[0x18];        // +0x1c8
            // +0x1e0..0x267 web-console-info/user block, named per
            // ff_batch9_config_str typed view (8B slots, offsets exact).
            uint8_t m_info_str_1e0[4];               // +0x1e0 string slot
            uint8_t m_info_str_1e4[4];               // +0x1e4 string slot
            uint8_t m_info_str_1e8[4];               // +0x1e8 string slot
            int m_info_int_1ec[7];                       // +0x1ec..0x207
            int m_info_int_208;                          // +0x208
            uint8_t m_info_str_20c[4];               // +0x20c string slot (canonical m_info_str_20c, ff_batch9_config_str.cpp/ff_batch8_config_set.cpp)
            uint8_t m_info_str_210[4];               // +0x210 string slot
            uint8_t m_info_str_214[4];               // +0x214 string slot
            int m_info_int_218;                          // +0x218 (=200, canonical m_info_int_218)
            uint8_t m_info_str_21c[4];               // +0x21c string slot ("success")
            int m_info_int_220;                          // +0x220
            uint8_t m_info_str_224[4];               // +0x224 string slot
            int m_filamentType;                          // +0x228
            uint8_t m_filament[4];                   // +0x22c string slot
            uint8_t m_filamentConfigJson[0x18];      // +0x230 Json::Value slot
            uint8_t m_userName[4];                   // +0x248 string slot
            uint8_t m_userImage[4];                  // +0x24c string slot
            uint8_t m_appUserInfoJson[0x18];         // +0x250 Json::Value slot
            uint8_t m_platformAppUrl[4];           // +0x268 std::string slot
            uint8_t m_platformHealthxUrl[4];       // +0x26c std::string slot
            uint8_t m_bootstrapUrl[4];             // +0x270 std::string slot (canonical m_bootstrapUrl, ff_batch10_small.cpp)
            uint8_t m_cloudDomain[4];               // +0x274 std::string slot (region_domains s0 cloud_domain; also second write slot of setPlatformAppUrl, ff_batch8_config_set.cpp:1068)
            uint8_t m_mqttDomain[4];                 // +0x278 (region_domains s1 mqtt_domain)
            uint8_t m_ossDomain[4];                  // +0x27c (s2 oss_domain)
            uint8_t m_cdnDomain[4];                  // +0x280 (s3 cdn_domain)
            uint8_t m_apiDomain[4];                  // +0x284 (s4 api_domain)
            long long m_lastDomainSyncMs;              // +0x288
            uint8_t m_platformJson[0x18];          // +0x290
            bool m_updateTestEnv;                      // +0x2a8
            bool m_manualEnvLock;                      // +0x2a9
            uint8_t m_reserved2AA_[0x46];              // +0x2aa..0x2ef reserved tail before m_mutex @+0x2f0
        } typed;
    };
    ffsdk::Mutex m_mutex; // +0x2f0

    void setLeftExtruderXOffset(float);
    void setLeftExtruderYOffset(float);
    void setLeftExtruderZOffset(float);
    void setzProbeOffset(float);
    void setLogLevel(int);
    void setExtruderLight(int);
    void setKeepTempTime(int);
    void setFanSpeed(int);
    void setFanStatus(bool);
    void setGuideStatus(bool);
    void setFirstBuild(bool);
    void setRecoverStatus(bool);
    void setAirStatus(bool);
    void setBrightness(int);
    void setLeftFilamentDetect(bool);
    void setBuzzerStatus(bool);
    void setLedStatus(bool);
    void setFilamentCumulative(float);
    void setNozzleTempDifferentValue(int);
    void setPrinterTotalTime(int);
    void setWebConsoleFirst(bool);
    void setRightFilamentDetect(bool);
    void setPowerStatus(bool);
    void setPowerDelayTime(int);
    void setAutoCalibratonAppData(bool);
    void setAutoCalibratonEveryPrint(bool);
    void setXYZProtectTotalTime(int);
    void setFlashCloudStatus(bool);
    void setPolarCloudStatus(bool);
    void setPrinterOsStatus(bool);
    void setWifiHotspotStatus(bool);
    void setEthernetStatus(bool);
    void setWifiStationStatus(bool);
    void setNetworkUdhcpcStatus(bool);
    void setLanModeStatus(bool);
    void setNetworkManualStatus(bool);
    void setCameraDelay(float);
    void setCameraStatus(bool);
    void setCameraVideoStatus(bool);
    void setInternalFilter(bool);
    void setExternalFilter(bool);
    void setLevelPrintPointZ(float);
    void setCheckZFrist(bool);
    void setCheckAppFrist(bool);
    void setLcdProtect(bool);

    std::string getPlatformAppUrl();
    std::string getPlatformHealthxUrl();
    float getLeftExtruderXOffset();
    float getLeftExtruderYOffset();
    float getLeftExtruderZOffset();
    void initLeftExtruderOffset();
    float getzProbeOffset();
    int getLogLevel();
    int getExtruderLight();
    int getKeepTempTime();
    int getFanSpeed();
    bool getFanStatus();
    bool getGuideStatus();
    bool getFirstBuild();
    bool getRecoverStatus();
    bool getAirStatus();
    int getBrightness();
    bool getLeftFilamentDetect();
    bool getBuzzerStatus();
    bool getLedStatus();
    float getFilamentCumulative();
    int getNozzleTempDifferentValue();
    int getPrinterTotalTime();
    bool getWebConsoleFirst();
    bool getRightFilamentDetect();
    bool getPowerStatus();
    int getPowerDelayTime();
    bool getAutoCalibratonAppData();
    bool getAutoCalibratonEveryPrint();
    int getXYZProtectTotalTime();
    bool getFlashCloudStatus();
    bool getPolarCloudStatus();
    bool getPrinterOsStatus();
    bool getWifiHotspotStatus();
    bool getEthernetStatus();
    bool getWifiStationStatus();
    bool getNetworkUdhcpcStatus();
    bool getLanModeStatus();
    bool getNetworkManualStatus();
    float getCameraDelay();
    bool getCameraStatus();
    bool getCameraVideoStatus();
    void initCameraConfig();
    bool getInternalFilter();
    bool getExternalFilter();
    float getLevelPrintPointZ();
    bool getCheckZFrist();
    bool getCheckAppFrist();
    bool getLcdProtect();
};

// Layout pins (plain -O2, no -std=gnu++11: static_assert is
// unavailable, typedef-array pins are codegen-neutral; offsets
// per ff_batch9_config_str/ff_batch8_config_set typed views).
typedef char config_get_mutex_off[(offsetof(Config, m_mutex) == 0x2f0) ? 1 : -1];
typedef char config_get_loglvl_off[(offsetof(Config, typed.m_logLevel) == 0x18) ? 1 : -1];
typedef char config_get_appurl_off[(offsetof(Config, typed.m_platformAppUrl) == 0x268) ? 1 : -1];
typedef char config_get_str20c_off[(offsetof(Config, typed.m_info_str_20c) == 0x20c) ? 1 : -1];
typedef char config_get_int218_off[(offsetof(Config, typed.m_info_int_218) == 0x218) ? 1 : -1];

// ADDRESS: FIRMWAREEXE 0x000ecba8
// SYMBOL: _ZN6Config17getPlatformAppUrlEv
std::string Config::getPlatformAppUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(typed.m_platformAppUrl); // +0x268 (appUrl)
    m_mutex.unlock();
    return r;
}

// ADDRESS: FIRMWAREEXE 0x000ecbec
// SYMBOL: _ZN6Config21getPlatformHealthxUrlEv
std::string Config::getPlatformHealthxUrl() {
    m_mutex.lock();
    std::string r = *reinterpret_cast<std::string *>(typed.m_platformHealthxUrl); // +0x26c (healthxUrl)
    m_mutex.unlock();
    return r;
}

// ADDRESS: FIRMWAREEXE 0x000ed0a0
// SYMBOL: _ZN6Config22getLeftExtruderXOffsetEv
float Config::getLeftExtruderXOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x190);
    if (sec.isMember("xOffset")) {
        fld = sec["xOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderXOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ed194
// SYMBOL: _ZN6Config22getLeftExtruderYOffsetEv
float Config::getLeftExtruderYOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x194);
    if (sec.isMember("yOffset")) {
        fld = sec["yOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderYOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ed288
// SYMBOL: _ZN6Config22getLeftExtruderZOffsetEv
float Config::getLeftExtruderZOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x198);
    if (sec.isMember("zOffset")) {
        fld = sec["zOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLeftExtruderZOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ed2ec
// SYMBOL: _ZN6Config22initLeftExtruderOffsetEv
void Config::initLeftExtruderOffset() {
    Json::Value &root = *(Json::Value *)raw;
    if (root.isMember("leftExtruderOffset")) {
        *(Json::Value *)(raw + 0x1a0) = root["leftExtruderOffset"];
        getLeftExtruderXOffset();
        getLeftExtruderYOffset();
        getLeftExtruderZOffset();
    } else {
        setLeftExtruderXOffset(0.0f);
        setLeftExtruderYOffset(0.0f);
        setLeftExtruderZOffset(0.0f);
    }
}

// ADDRESS: FIRMWAREEXE 0x000ed3d8
// SYMBOL: _ZN6Config15getzProbeOffsetEv
float Config::getzProbeOffset() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    float &fld = *(float *)(raw + 0x19c);
    if (sec.isMember("zProbeOffset")) {
        fld = sec["zProbeOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setzProbeOffset(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ed4c0
// SYMBOL: _ZN6Config11getLogLevelEv
int Config::getLogLevel() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x20);
    int &fld = *(int *)(raw + 0x18);
    if (sec.isMember("logLevel")) {
        fld = sec["logLevel"].asInt();
    } else {
        m_mutex.unlock();
        setLogLevel(1);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ed940
// SYMBOL: _ZN6Config16getExtruderLightEv
int Config::getExtruderLight() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x84);
    if (sec.isMember("extruderLight")) {
        fld = sec["extruderLight"].asInt();
    } else {
        m_mutex.unlock();
        setExtruderLight(100);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000eda2c
// SYMBOL: _ZN6Config15getKeepTempTimeEv
int Config::getKeepTempTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x88);
    if (sec.isMember("keepTime")) {
        fld = sec["keepTime"].asInt();
    } else {
        m_mutex.unlock();
        setKeepTempTime(5);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000edb14
// SYMBOL: _ZN6Config11getFanSpeedEv
int Config::getFanSpeed() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x7c);
    if (sec.isMember("fanSpeed")) {
        fld = sec["fanSpeed"].asInt();
    } else {
        m_mutex.unlock();
        setFanSpeed(10);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000edbfc
// SYMBOL: _ZN6Config12getFanStatusEv
bool Config::getFanStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x78);
    if (sec.isMember("fanSwitch")) {
        fld = sec["fanSwitch"].asBool();
    } else {
        m_mutex.unlock();
        setFanStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000edcec
// SYMBOL: _ZN6Config14getGuideStatusEv
bool Config::getGuideStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x80);
    if (sec.isMember("guide")) {
        fld = sec["guide"].asBool();
    } else {
        m_mutex.unlock();
        setGuideStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000eddd8
// SYMBOL: _ZN6Config13getFirstBuildEv
bool Config::getFirstBuild() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x81);
    if (sec.isMember("firstBuild")) {
        fld = sec["firstBuild"].asBool();
    } else {
        m_mutex.unlock();
        setFirstBuild(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000edec8
// SYMBOL: _ZN6Config16getRecoverStatusEv
bool Config::getRecoverStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x94);
    if (sec.isMember("recover")) {
        fld = sec["recover"].asBool();
    } else {
        m_mutex.unlock();
        setRecoverStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000edfb8
// SYMBOL: _ZN6Config12getAirStatusEv
bool Config::getAirStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x97);
    if (sec.isMember("filterAir")) {
        fld = sec["filterAir"].asBool();
    } else {
        m_mutex.unlock();
        setAirStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee0a4
// SYMBOL: _ZN6Config13getBrightnessEv
int Config::getBrightness() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x74);
    if (sec.isMember("brightNess")) {
        fld = sec["brightNess"].asInt();
    } else {
        m_mutex.unlock();
        setBrightness(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee424
// SYMBOL: _ZN6Config21getLeftFilamentDetectEv
bool Config::getLeftFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x38);
    if (sec.isMember("leftFilamentDetect")) {
        fld = sec["leftFilamentDetect"].asBool();
    } else {
        m_mutex.unlock();
        setLeftFilamentDetect(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee510
// SYMBOL: _ZN6Config15getBuzzerStatusEv
bool Config::getBuzzerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x3a);
    if (sec.isMember("buzzerStatus")) {
        fld = sec["buzzerStatus"].asBool();
    } else {
        m_mutex.unlock();
        setBuzzerStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee5fc
// SYMBOL: _ZN6Config12getLedStatusEv
bool Config::getLedStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x3b);
    if (sec.isMember("ledStatus")) {
        fld = sec["ledStatus"].asBool();
    } else {
        m_mutex.unlock();
        setLedStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee7dc
// SYMBOL: _ZN6Config21getFilamentCumulativeEv
float Config::getFilamentCumulative() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    float &fld = *(float *)(raw + 0x48);
    if (sec.isMember("filamentCumulative")) {
        fld = static_cast<float>(sec["filamentCumulative"].asInt());
    } else {
        m_mutex.unlock();
        setFilamentCumulative(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee8c4
// SYMBOL: _ZN6Config27getNozzleTempDifferentValueEv
int Config::getNozzleTempDifferentValue() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x4c);
    if (sec.isMember("nozzleTempDifferentValue")) {
        fld = sec["nozzleTempDifferentValue"].asInt();
    } else {
        m_mutex.unlock();
        setNozzleTempDifferentValue(10);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ee9a8
// SYMBOL: _ZN6Config19getPrinterTotalTimeEv
int Config::getPrinterTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x50);
    if (sec.isMember("printerTotalTime")) {
        fld = sec["printerTotalTime"].asInt();
    } else {
        m_mutex.unlock();
        setPrinterTotalTime(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef094
// SYMBOL: _ZN6Config18getWebConsoleFirstEv
bool Config::getWebConsoleFirst() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x1c8);
    bool &fld = *(bool *)(raw + 0x1b8);
    if (sec.isMember("isFirstLogin")) {
        fld = sec["isFirstLogin"].asBool();
    } else {
        m_mutex.unlock();
        setWebConsoleFirst(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef270
// SYMBOL: _ZN6Config22getRightFilamentDetectEv
bool Config::getRightFilamentDetect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x39);
    if (sec.isMember("rightFilamentDetect")) {
        fld = sec["rightFilamentDetect"].asBool();
    } else {
        m_mutex.unlock();
        setRightFilamentDetect(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef4b8
// SYMBOL: _ZN6Config14getPowerStatusEv
bool Config::getPowerStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x95);
    if (sec.isMember("powerOff")) {
        fld = sec["powerOff"].asBool();
    } else {
        m_mutex.unlock();
        setPowerStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef5a8
// SYMBOL: _ZN6Config17getPowerDelayTimeEv
int Config::getPowerDelayTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x90);
    if (sec.isMember("powerTime")) {
        fld = sec["powerTime"].asInt();
    } else {
        m_mutex.unlock();
        setPowerDelayTime(30);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef694
// SYMBOL: _ZN6Config24getAutoCalibratonAppDataEv
bool Config::getAutoCalibratonAppData() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x99);
    if (sec.isMember("autoAppData")) {
        fld = sec["autoAppData"].asBool();
    } else {
        m_mutex.unlock();
        setAutoCalibratonAppData(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef784
// SYMBOL: _ZN6Config27getAutoCalibratonEveryPrintEv
bool Config::getAutoCalibratonEveryPrint() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x98);
    if (sec.isMember("autoEveryPrint")) {
        fld = sec["autoEveryPrint"].asBool();
    } else {
        m_mutex.unlock();
        setAutoCalibratonEveryPrint(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef870
// SYMBOL: _ZN6Config22getXYZProtectTotalTimeEv
int Config::getXYZProtectTotalTime() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    int &fld = *(int *)(raw + 0x54);
    if (sec.isMember("protectTotalTime")) {
        fld = sec["protectTotalTime"].asInt();
    } else {
        m_mutex.unlock();
        setXYZProtectTotalTime(1);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000ef958
// SYMBOL: _ZN6Config19getFlashCloudStatusEv
bool Config::getFlashCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xd8);
    bool &fld = *(bool *)(raw + 0xc8);
    if (sec.isMember("flashCloudStatus")) {
        fld = sec["flashCloudStatus"].asBool();
    } else {
        m_mutex.unlock();
        setFlashCloudStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000efd00
// SYMBOL: _ZN6Config19getPolarCloudStatusEv
bool Config::getPolarCloudStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    bool &fld = *(bool *)(raw + 0xf0);
    if (sec.isMember("polarCloudStatus")) {
        fld = sec["polarCloudStatus"].asBool();
    } else {
        m_mutex.unlock();
        setPolarCloudStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f0338
// SYMBOL: _ZN6Config18getPrinterOsStatusEv
bool Config::getPrinterOsStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x128);
    bool &fld = *(bool *)(raw + 0x118);
    if (sec.isMember("printerosStatus")) {
        fld = sec["printerosStatus"].asBool();
    } else {
        m_mutex.unlock();
        setPrinterOsStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f07d8
// SYMBOL: _ZN6Config20getWifiHotspotStatusEv
bool Config::getWifiHotspotStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x160);
    if (sec.isMember("wifiHotspotStatus")) {
        fld = sec["wifiHotspotStatus"].asBool();
    } else {
        m_mutex.unlock();
        setWifiHotspotStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f08c8
// SYMBOL: _ZN6Config17getEthernetStatusEv
bool Config::getEthernetStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x162);
    if (sec.isMember("ethernetStatus")) {
        fld = sec["ethernetStatus"].asBool();
    } else {
        m_mutex.unlock();
        setEthernetStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f09b8
// SYMBOL: _ZN6Config20getWifiStationStatusEv
bool Config::getWifiStationStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x161);
    if (sec.isMember("wifiStationStatus")) {
        fld = sec["wifiStationStatus"].asBool();
    } else {
        m_mutex.unlock();
        setWifiStationStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f0aa8
// SYMBOL: _ZN6Config22getNetworkUdhcpcStatusEv
bool Config::getNetworkUdhcpcStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x164);
    if (sec.isMember("isUdhcpc")) {
        fld = sec["isUdhcpc"].asBool();
    } else {
        m_mutex.unlock();
        setNetworkUdhcpcStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f0b94
// SYMBOL: _ZN6Config16getLanModeStatusEv
bool Config::getLanModeStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x163);
    if (sec.isMember("lanStatus")) {
        fld = sec["lanStatus"].asBool();
    } else {
        m_mutex.unlock();
        setLanModeStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f0c84
// SYMBOL: _ZN6Config22getNetworkManualStatusEv
bool Config::getNetworkManualStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    bool &fld = *(bool *)(raw + 0x165);
    if (sec.isMember("isManual")) {
        fld = sec["isManual"].asBool();
    } else {
        m_mutex.unlock();
        setNetworkManualStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f14bc
// SYMBOL: _ZN6Config14getCameraDelayEv
float Config::getCameraDelay() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    float &fld = *(float *)(raw + 0x140);
    if (sec.isMember("cameraDelay")) {
        fld = sec["cameraDelay"].asFloat();
    } else {
        m_mutex.unlock();
        setCameraDelay(1.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f15ac
// SYMBOL: _ZN6Config15getCameraStatusEv
bool Config::getCameraStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    bool &fld = *(bool *)(raw + 0x144);
    if (sec.isMember("cameraStatus")) {
        fld = sec["cameraStatus"].asBool();
    } else {
        m_mutex.unlock();
        setCameraStatus(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f1698
// SYMBOL: _ZN6Config20getCameraVideoStatusEv
bool Config::getCameraVideoStatus() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    bool &fld = *(bool *)(raw + 0x145);
    if (sec.isMember("cameraVideo")) {
        fld = sec["cameraVideo"].asBool();
    } else {
        m_mutex.unlock();
        setCameraVideoStatus(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f1700
// SYMBOL: _ZN6Config16initCameraConfigEv
void Config::initCameraConfig() {
    Json::Value &root = *(Json::Value *)raw;
    if (root.isMember("cameraInfo")) {
        *(Json::Value *)(raw + 0x148) = root["cameraInfo"];
        getCameraStatus();
        getCameraVideoStatus();
        getCameraDelay();
    } else {
        setCameraStatus(true);
        setCameraVideoStatus(false);
        setCameraDelay(1.0f);
    }
}

// ADDRESS: FIRMWAREEXE 0x000f17e8
// SYMBOL: _ZN6Config17getInternalFilterEv
bool Config::getInternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9a);
    if (sec.isMember("internalFan")) {
        fld = sec["internalFan"].asBool();
    } else {
        m_mutex.unlock();
        setInternalFilter(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f18d8
// SYMBOL: _ZN6Config17getExternalFilterEv
bool Config::getExternalFilter() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9b);
    if (sec.isMember("externalFan")) {
        fld = sec["externalFan"].asBool();
    } else {
        m_mutex.unlock();
        setExternalFilter(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f19d0
// SYMBOL: _ZN6Config19getLevelPrintPointZEv
float Config::getLevelPrintPointZ() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    float &fld = *(float *)(raw + 0xa0);
    if (sec.isMember("zLevelOffset")) {
        fld = sec["zLevelOffset"].asFloat();
    } else {
        m_mutex.unlock();
        setLevelPrintPointZ(0.0f);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f1abc
// SYMBOL: _ZN6Config14getCheckZFristEv
bool Config::getCheckZFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9c);
    if (sec.isMember("CheckZFrist")) {
        fld = sec["CheckZFrist"].asBool();
    } else {
        m_mutex.unlock();
        setCheckZFrist(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f1ba8
// SYMBOL: _ZN6Config16getCheckAppFristEv
bool Config::getCheckAppFrist() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x9d);
    if (sec.isMember("CheckAppFrist")) {
        fld = sec["CheckAppFrist"].asBool();
    } else {
        m_mutex.unlock();
        setCheckAppFrist(true);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}

// ADDRESS: FIRMWAREEXE 0x000f20a8
// SYMBOL: _ZN6Config13getLcdProtectEv
bool Config::getLcdProtect() {
    m_mutex.lock();
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    bool &fld = *(bool *)(raw + 0x96);
    if (sec.isMember("lcdProtect")) {
        fld = sec["lcdProtect"].asBool();
    } else {
        m_mutex.unlock();
        setLcdProtect(false);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return fld;
}
