#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <string>
#include <map>

// Config.cpp (setter half, class-owned TU): Config setters,
// VA-contiguous 0x000ed010-0x000f4928, all -O2 -std=gnu++11. Pair
// with ff_batch8_config_get.cpp (getter half of the same original
// Config.cpp TU). Separate from ff_batch9_config_str.cpp: that TU
// carries per-row -ffunction-sections/--param flags and a typed
// Config layout, so its functions must not move here.
// Mutex layout canonical per ff_batch8_config_get.cpp / ffsdk.cpp:
// one pthread_mutex_t (24B on ARM32); Config::m_mutex stays at +0x2f0
// after raw[0x2f0].
// `raw` stays raw byte storage (not typed members): every offset below
// is evidenced by its setter/getter pair+JSON key in this TU and
// ff_batch8_config_get.cpp (e.g. logLevel int @+0x18, logSaveDir
// string @+0x1c, leftExtruder offsets float @+0x190..), and retyping
// would change codegen without rebrew test. m_mutex @+0x2f0 only.
// Consolidation re-verified 2026-12-14 (rebrew --no-promote = pass):
// already class-owned Config.cpp setter half (69 anchored bodies,
// .symtab VA-contiguous interleaved 0x000ed010-0x000f4928 with the
// getter half in ff_batch8_config_get.cpp, all -O2 -std=gnu++11).
// Not merged here: getter half has a different raw-union layout
// spelling and per-row flags, and ff_batch9_config_str.cpp carries
// -ffunction-sections rows -- merging would mix flag families.
// Renaming to config.cpp / folding getter+setter would need a
// rebrew rehome per VA (never hand-edited toml) + files out of
// writable scope this run; bodies stay put, no VA moved.
// Live recheck 2026-12-14 (rebrew 6.154.0, --dry-run): rehome to
// self still errors "does not define Config::setLeftExtruderXOffset"
// (C++ methods unrecognized); 69 anchored VAs strictly VA-ordered
// 0x000ed010..0x000f4928, uniform -O2 -std=gnu++11. No body move.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): planner
// maps Config.cpp->config.cpp (183 matched, 69 bound here,
// -O2, 5 cflags variants incl. -ffunction-sections/--param);
// rehome 0xed010 to this file (bare and mangled-name) still
// errors "does not define ...", getter/str/config.cpp are
// not writable here, so no merge; 69 anchors VA-ordered.
// LIBRARY audit 2026-12-15 (lane-9, rebrew 6.154.0, --dry-run):
// match-lib (-O2 -std=gnu++11) reproduced all 69 bound FUNCTION
// rows (9284B RELOC); Config setters are first-party, no
// third-party body in this TU, no LIBRARY mis-tag.
// Per-file test (--no-promote) still 69 RELOC.
// Fresh probe 2026-12-15 (this lane): same self-rehome refusal
// reproduced live; `--from ff_batch8_config_set.cpp --to
// config.cpp` refuses "config.cpp is not a file" (target must
// exist first and lives outside writable scope). No move.
// Consolidation recheck 2026-12-15 (lane-9): filtered planner
// Config.cpp->config.cpp 183 matched/182 movable/1 home, all
// -O2, 0 conflicts, 0 duplicate VAs, sources incl. getter/
// config_str/small/struct_dtors halves (69 bound here); live
// rehome 0x000ed010 to this file still errors "does not define
// Config::setLeftExtruderXOffset"; 5 cflags variants incl.
// -ffunction-sections must not merge. Setter half stays
// VA-ordered 0xed010..0xf4928; 69 anchors, 69 RELOC, zero asm.
// Consolidation recheck 2026-12-15 (lane-9b, rebrew 6.154.0):
// live self-rehome probe 0xed010 still errors "does not define
// Config::setLeftExtruderXOffset"; config.cpp/getter/config_str
// destinations + toml outside writable scope, 5 cflags variants
// must not merge. Already class-owned Config.cpp setter half;
// 69 anchors VA-ordered, 69 RELOC, zero asm. No VA/body moved.

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    void lock();
    void unlock();
};
}

namespace Json {
// Canonical jsoncpp Value layout (jsoncpp.cpp Value /
// ff_batch9_config_str.cpp Json::Value): ValueHolder union +0x00
// (8B), bits_ +0x08, comments_ +0x0c, start_ +0x10, limit_ +0x14;
// sizeof 0x18 ARM32 -- replaces the former opaque uint8_t pad[0x18]
// (identical size; setters below only pass Value temporaries /
// operator[] results, never touching members directly, so codegen
// is unchanged -- verified by rebrew test). Config typed-view
// Json slots all sit at 8B-aligned offsets, so m_mutex stays +0x2f0.
class Value {
public:
    class CZString {
    public:
        // Canonical jsoncpp CZString (jsoncpp.cpp CZString): union
        // of index_/StringStorage{policy_:2,length_:30} at +0x04
        // (8B total). Was flat unsigned storage_: same 4B slot and
        // map-key size, but wrong type -- storage_ bitfield access
        // (policy/length) needs the structured union. Decl-only
        // here (setters pass Value temporaries), codegen unchanged.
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
    ptrdiff_t start_; // +0x10
    ptrdiff_t limit_; // +0x14 (sizeof(Value)==0x18)
    Value(int v);
    Value(unsigned int v);
    Value(long long v);
    Value(double v);
    Value(bool v);
    Value(const std::string &v);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};
}

class Config {
public:
    // Typed view over the raw store: member names/types/offsets are
    // evidenced by this TU's setter bodies (and ff_batch9 getters for
    // +0xcc) and match ff_batch8_config_get.cpp's raw layout. Bodies
    // keep raw+off accesses (identical addressing); the typed view
    // names the slots. Json::Value slots are the per-section cached
    // JSON objects (root["general"]=m_generalJson etc.).
    union {
        uint8_t raw[0x2f0];
        struct {
    Json::Value m_rootJson; // +0x00
    int m_logLevel; // +0x18
    std::string m_logSaveDir; // +0x1c
    Json::Value m_logJson; // +0x20
    bool m_leftFilamentDetect; // +0x38
    bool m_rightFilamentDetect; // +0x39
    bool m_buzzerStatus; // +0x3a
    bool m_ledStatus; // +0x3b
    std::string m_lanModeCode; // +0x3c
    double m_extruderCalibrationValue; // +0x40 (set/getExtruderCalibrationValue @0xee661/0xee6ed, json "extruderCalibration"; ff_batch9_config_str.cpp typed view)
    float m_filamentCumulative; // +0x48
    int m_nozzleTempDifferentValue; // +0x4c
    int m_printerTotalTime; // +0x50 (setPrinterTotalTime @0xee925 raw+0x50; ff_batch9_config_str.cpp)
    int m_xyzProtectTotalTime; // +0x54 (setXYZProtectTotalTime @0xef7ed raw+0x54; ff_batch9_config_str.cpp)
    std::string m_printerLanguage; // +0x58
    std::string m_printerSerialNumber; // +0x5c
    std::string m_printerName; // +0x60
    std::string m_selectExtruder; // +0x64
    std::string m_printerLocalName; // +0x68
    std::string m_extruderTypeInfo; // +0x6c
    std::string m_fileModifyTime; // +0x70
    int m_brightness; // +0x74
    bool m_fanStatus; // +0x78
    uint8_t m_reserved79_[0x3]; // +0x79..+0x7b alignment gap (typed view never accessed; setters use raw+off)
    int m_fanSpeed; // +0x7c
    bool m_guideStatus; // +0x80
    bool m_firstBuild; // +0x81
    uint8_t m_reserved82_[0x2]; // +0x82..+0x83 alignment gap (typed view never accessed; setters use raw+off)
    int m_extruderLight; // +0x84
    int m_keepTempTime; // +0x88
    int m_offsetBuild; // +0x8c (set/getOffsetBuild @0xf353d/0xf36bd raw+0x8c; ff_batch9_config_str.cpp)
    int m_powerDelayTime; // +0x90
    bool m_recoverStatus; // +0x94
    bool m_powerStatus; // +0x95
    bool m_lcdProtect; // +0x96
    bool m_airStatus; // +0x97
    bool m_autoCalibratonEveryPrint; // +0x98
    bool m_autoCalibratonAppData; // +0x99
    bool m_internalFilter; // +0x9a
    bool m_externalFilter; // +0x9b
    bool m_checkZFrist; // +0x9c
    bool m_checkAppFrist; // +0x9d
    uint8_t m_reserved9e_[0x2]; // +0x9e..+0x9f alignment gap (typed view never accessed; setters use raw+off)
    float m_levelPrintPointZ; // +0xa0
    uint8_t m_reservedA4_[0x4]; // +0xa4..+0xa7 alignment gap (typed view never accessed; setters use raw+off)
    unsigned long long m_cmdLastMsgId; // +0xa8 (set/getCmdLastMsgId @0xeea09/0xecb19 raw+0xa8, json "cmdLastMsgId"; ff_batch9_config_str.cpp)
    Json::Value m_generalJson; // +0xb0
    bool m_flashCloudStatus; // +0xc8
    uint8_t m_reservedC9_[0x3]; // +0xc9..+0xcb alignment gap (typed view never accessed; setters use raw+off)
    std::string m_flashCloudAccount; // +0xcc
    std::string m_flashCloudRegCode; // +0xd0
    std::string m_flashCloudServerUrl; // +0xd4
    Json::Value m_flashCloudJson; // +0xd8
    bool m_polarCloudStatus; // +0xf0
    uint8_t m_reservedF1_[0x3]; // +0xf1..+0xf3 alignment gap (typed view never accessed; setters use raw+off)
    std::string m_polarCloudAccount; // +0xf4
    std::string m_polarCloudPINCode; // +0xf8
    std::string m_polarCloudSerialNo; // +0xfc
    Json::Value m_polarCloudJson; // +0x100
    bool m_printerOsStatus; // +0x118
    uint8_t m_reserved119_[0x3]; // +0x119..+0x11b alignment gap (typed view never accessed; setters use raw+off)
    std::string m_printerOsCode; // +0x11c
    std::string m_printerOsToken; // +0x120
    uint8_t m_reserved124_[0x4]; // +0x124..+0x127 alignment gap (typed view never accessed; setters use raw+off)
    Json::Value m_printerOsJson; // +0x128
    float m_cameraDelay; // +0x140
    bool m_cameraStatus; // +0x144
    bool m_cameraVideoStatus; // +0x145
    uint8_t m_reserved146_[0x2]; // +0x146..+0x147 alignment gap (typed view never accessed; setters use raw+off)
    Json::Value m_cameraJson; // +0x148
    bool m_wifiHotspotStatus; // +0x160
    bool m_wifiStationStatus; // +0x161
    bool m_ethernetStatus; // +0x162
    bool m_lanModeStatus; // +0x163
    bool m_networkUdhcpcStatus; // +0x164
    bool m_networkManualStatus; // +0x165
    uint8_t m_reserved166_[0x2]; // +0x166..+0x167 alignment gap (typed view never accessed; setters use raw+off)
    std::string m_networkIp; // +0x168
    std::string m_networkGateway; // +0x16c
    std::string m_networkNetmask; // +0x170
    std::string m_networkDns; // +0x174
    Json::Value m_networkJson; // +0x178
    float m_leftExtruderXOffset; // +0x190
    float m_leftExtruderYOffset; // +0x194
    float m_leftExtruderZOffset; // +0x198
    float m_zProbeOffset; // +0x19c
    Json::Value m_leftExtruderOffsetJson; // +0x1a0
    bool m_webConsoleFirst; // +0x1b8
    uint8_t m_reserved1B9_[0x3]; // +0x1b9..+0x1bb alignment gap (typed view never accessed; setters use raw+off)
    std::string m_webConsoleUser; // +0x1bc
    std::string m_webConsolePass; // +0x1c0
    uint8_t m_reserved1C4_[0x4]; // +0x1c4..+0x1c7 alignment gap (typed view never accessed; setters use raw+off)
    Json::Value m_webConsoleJson; // +0x1c8
    // Web-console-info block (initWebConsoleInfo @0xec878,
    // ff_batch9_final_o2.cpp bodies: string assigns @0xec88a-8b8,
    // int zeroes @0xec8c0-ec8dc, 200 @0xec902, "success"/"idle" assigns).
    // No .symtab getter/setter names these slots, so names stay
    // offset-indexed (never invented): m_info_str_1e0="50-300 microns",
    // m_info_str_1e4="Bed 0-100 ..", m_info_str_1e8="Nozzle 0-280 ..".
    std::string m_info_str_1e0; // +0x1e0
    std::string m_info_str_1e4; // +0x1e4
    std::string m_info_str_1e8; // +0x1e8
    int m_info_int_1ec[7];     // +0x1ec..+0x207 (zeroed @0xec8c0-ec8dc)
    int m_info_int_208;        // +0x208 (zeroed @0xec918)
    std::string m_info_str_20c; // +0x20c ("" assign @0xec8e8)
    std::string m_info_str_210; // +0x210 ("" assign)
    std::string m_info_str_214; // +0x214 ("" assign)
    int m_info_int_218;        // +0x218 (=200 @0xec902)
    std::string m_info_str_21c; // +0x21c ("success" assign @0xec910)
    int m_info_int_220;        // +0x220 (zeroed @0xec91c)
    std::string m_info_str_224; // +0x224 (assign @0xec92e)
    int m_filamentType;        // +0x228 (set/getFilamentType @0xf2241/0xf22b5; ff_batch9_config_str.cpp)
    std::string m_filament;    // +0x22c (set/getFilament @0xf2110/0xf2189 raw+0x22c)
    Json::Value m_filamentConfigJson; // +0x230 (root["filamentConfig"]; ff_batch9_config_str.cpp)
    std::string m_userName;    // +0x248 (getUserName @0xf2451 reads raw+0x248; ff_batch9_config_str.cpp)
    std::string m_userImage;   // +0x24c (getUserImage @0xf2558 reads raw+0x24c)
    Json::Value m_appUserInfoJson; // +0x250 (root["appUserInfo"]; ff_batch9_config_str.cpp)
    std::string m_platformAppUrl; // +0x268
    std::string m_platformHealthxUrl; // +0x26c
    std::string m_bootstrapUrl; // +0x270
    // +0x274..+0x288 region_domains (ff_batch10_small.cpp
    // setRegionDomains: s0->"cloud_domain", s1->"mqtt_domain",
    // s2->"oss_domain", s3->"cdn_domain", s4->"api_domain";
    // ff_batch9_polish.cpp m_domains). Bodies keep raw+off access.
    std::string m_cloudDomain; // +0x274 (region_domains s0)
    std::string m_mqttDomain;  // +0x278 (region_domains s1)
    std::string m_ossDomain;   // +0x27c (region_domains s2)
    std::string m_cdnDomain;   // +0x280 (region_domains s3)
    std::string m_apiDomain;   // +0x284 (region_domains s4)
    int64_t m_lastDomainSyncMs; // +0x288 (ff_batch7_controllers.cpp int64_t; setLastDomainSyncMs(long long) symbol)
    Json::Value m_platformJson; // +0x290
    bool m_updateTestEnv; // +0x2a8 (ff_batch7_controllers.cpp Config)
    bool m_manualEnvLock; // +0x2a9 (ff_batch7_controllers.cpp Config)
    uint8_t m_reserved2AA_[0x46]; // +0x2aa..+0x2ef reserved tail before m_mutex @+0x2f0
        } typed;
    };
    ffsdk::Mutex m_mutex;

    void writeToConfig();
    void savePlatformConfig();
    void setLeftExtruderXOffset(float v);
    void setLeftExtruderYOffset(float v);
    void setLeftExtruderZOffset(float v);
    void setzProbeOffset(float v);
    void setLogLevel(int v);
    void setLogSaveDir(const std::string & v);
    void setFileModifyTime(const std::string & v);
    void setExtruderLight(int v);
    void setKeepTempTime(int v);
    void setFanSpeed(int v);
    void setFanStatus(bool v);
    void setGuideStatus(bool v);
    void setFirstBuild(bool v);
    void setRecoverStatus(bool v);
    void setAirStatus(bool v);
    void setBrightness(int v);
    void setSelectExtruder(const std::string & v);
    void setLeftFilamentDetect(bool v);
    void setBuzzerStatus(bool v);
    void setLedStatus(bool v);
    void setFilamentCumulative(float v);
    void setNozzleTempDifferentValue(int v);
    void setPrinterLanguage(const std::string & v);
    void setPrinterSerialNumber(const std::string & v);
    void setWebConsoleUser(const std::string & v);
    void setWebConsolePass(const std::string & v);
    void setWebConsoleFirst(bool v);
    void setRightFilamentDetect(bool v);
    void setPrinterName(const std::string & v);
    void setPowerStatus(bool v);
    void setPowerDelayTime(int v);
    void setAutoCalibratonAppData(bool v);
    void setAutoCalibratonEveryPrint(bool v);
    void setFlashCloudStatus(bool v);
    void setFlashCloudRegCode(const std::string & v);
    void setFlashCloudServerUrl(const std::string & v);
    void setPolarCloudStatus(bool v);
    void setPolarCloudAccount(const std::string & v);
    void setPolarCloudPINCode(const std::string & v);
    void setPolarCloudSerialNo(const std::string & v);
    void setPrinterOsStatus(bool v);
    void setPrinterOsCode(const std::string & v);
    void setPrinterOsToken(const std::string & v);
    void setWifiHotspotStatus(bool v);
    void setEthernetStatus(bool v);
    void setWifiStationStatus(bool v);
    void setNetworkUdhcpcStatus(bool v);
    void setLanModeStatus(bool v);
    void setNetworkManualStatus(bool v);
    void setNetworkIp(const std::string & v);
    void setNetworkGateway(const std::string & v);
    void setNetworkNetmask(const std::string & v);
    void setNetworkDns(const std::string & v);
    void setCameraDelay(float v);
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
    void setInternalFilter(bool v);
    void setExternalFilter(bool v);
    void setLevelPrintPointZ(float v);
    void setCheckZFrist(bool v);
    void setCheckAppFrist(bool v);
    void setPrinterLocalName(const std::string & v);
    void setExtruderTypeInfo(const std::string & v);
    void setLanModeCode(const std::string & v);
    void setLcdProtect(bool v);
    void setPlatformAppUrl(const std::string & v);
    void setPlatformHealthxUrl(const std::string & v);
    void setBootstrapUrl(const std::string & v);
    void setLastDomainSyncMs(long long v);
};

// ADDRESS: FIRMWAREEXE 0x000ed010
// SYMBOL: _ZN6Config22setLeftExtruderXOffsetEf
void Config::setLeftExtruderXOffset(float v) {
    m_mutex.lock();
    *(float *)(raw + 0x190) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    sec["xOffset"] = Json::Value((double)v);
    (*(Json::Value *)raw)["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed104
// SYMBOL: _ZN6Config22setLeftExtruderYOffsetEf
void Config::setLeftExtruderYOffset(float v) {
    m_mutex.lock();
    *(float *)(raw + 0x194) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    sec["yOffset"] = Json::Value((double)v);
    (*(Json::Value *)raw)["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed1f8
// SYMBOL: _ZN6Config22setLeftExtruderZOffsetEf
void Config::setLeftExtruderZOffset(float v) {
    m_mutex.lock();
    *(float *)(raw + 0x198) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    sec["zOffset"] = Json::Value((double)v);
    (*(Json::Value *)raw)["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed348
// SYMBOL: _ZN6Config15setzProbeOffsetEf
void Config::setzProbeOffset(float v) {
    m_mutex.lock();
    *(float *)(raw + 0x19c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1a0);
    sec["zProbeOffset"] = Json::Value((double)v);
    (*(Json::Value *)raw)["leftExtruderOffset"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed43c
// SYMBOL: _ZN6Config11setLogLevelEi
void Config::setLogLevel(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x18) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x20);
    sec["logLevel"] = Json::Value(v);
    (*(Json::Value *)raw)["log"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed520
// SYMBOL: _ZN6Config13setLogSaveDirERKSs
void Config::setLogSaveDir(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x1c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x20);
    sec["logSaveDir"] = Json::Value(v);
    (*(Json::Value *)raw)["log"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed75c
// SYMBOL: _ZN6Config17setFileModifyTimeERKSs
void Config::setFileModifyTime(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x70) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["modifyTime"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed8b8
// SYMBOL: _ZN6Config16setExtruderLightEi
void Config::setExtruderLight(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x84) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["extruderLight"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ed9a4
// SYMBOL: _ZN6Config15setKeepTempTimeEi
void Config::setKeepTempTime(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x88) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["keepTime"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eda90
// SYMBOL: _ZN6Config11setFanSpeedEi
void Config::setFanSpeed(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x7c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["fanSpeed"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000edb74
// SYMBOL: _ZN6Config12setFanStatusEb
void Config::setFanStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x78) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["fanSwitch"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000edc64
// SYMBOL: _ZN6Config14setGuideStatusEb
void Config::setGuideStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x80) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["guide"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000edd50
// SYMBOL: _ZN6Config13setFirstBuildEb
void Config::setFirstBuild(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x81) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["firstBuild"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ede40
// SYMBOL: _ZN6Config16setRecoverStatusEb
void Config::setRecoverStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x94) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["recover"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000edf30
// SYMBOL: _ZN6Config12setAirStatusEb
void Config::setAirStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x97) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["filterAir"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee020
// SYMBOL: _ZN6Config13setBrightnessEi
void Config::setBrightness(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x74) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["brightNess"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee104
// SYMBOL: _ZN6Config17setSelectExtruderERKSs
void Config::setSelectExtruder(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x64) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["extruderType"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee39c
// SYMBOL: _ZN6Config21setLeftFilamentDetectEb
void Config::setLeftFilamentDetect(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x38) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["leftFilamentDetect"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee488
// SYMBOL: _ZN6Config15setBuzzerStatusEb
void Config::setBuzzerStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x3a) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["buzzerStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee574
// SYMBOL: _ZN6Config12setLedStatusEb
void Config::setLedStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x3b) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["ledStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee74c
// SYMBOL: _ZN6Config21setFilamentCumulativeEf
void Config::setFilamentCumulative(float v) {
    m_mutex.lock();
    float &fld = *(float *)(raw + 0x48);
    fld += v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["filamentCumulative"] = Json::Value((double)fld);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee840
// SYMBOL: _ZN6Config27setNozzleTempDifferentValueEi
void Config::setNozzleTempDifferentValue(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x4c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["nozzleTempDifferentValue"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eea94
// SYMBOL: _ZN6Config18setPrinterLanguageERKSs
void Config::setPrinterLanguage(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x58) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["printerLanguage"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eebf0
// SYMBOL: _ZN6Config22setPrinterSerialNumberERKSs
void Config::setPrinterSerialNumber(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x5c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["printerSerialNumber"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eed4c
// SYMBOL: _ZN6Config17setWebConsoleUserERKSs
void Config::setWebConsoleUser(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x1bc) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1c8);
    sec["userID"] = Json::Value(v);
    (*(Json::Value *)raw)["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eeeac
// SYMBOL: _ZN6Config17setWebConsolePassERKSs
void Config::setWebConsolePass(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x1c0) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1c8);
    sec["userPass"] = Json::Value(v);
    (*(Json::Value *)raw)["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef00c
// SYMBOL: _ZN6Config18setWebConsoleFirstEb
void Config::setWebConsoleFirst(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x1b8) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x1c8);
    sec["isFirstLogin"] = Json::Value(v);
    (*(Json::Value *)raw)["webConsole"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef1e8
// SYMBOL: _ZN6Config22setRightFilamentDetectEb
void Config::setRightFilamentDetect(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x39) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["rightFilamentDetect"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef2d4
// SYMBOL: _ZN6Config14setPrinterNameERKSs
void Config::setPrinterName(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x60) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["printerName"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef430
// SYMBOL: _ZN6Config14setPowerStatusEb
void Config::setPowerStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x95) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["powerOff"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef520
// SYMBOL: _ZN6Config17setPowerDelayTimeEi
void Config::setPowerDelayTime(int v) {
    m_mutex.lock();
    *(int *)(raw + 0x90) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["powerTime"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef60c
// SYMBOL: _ZN6Config24setAutoCalibratonAppDataEb
void Config::setAutoCalibratonAppData(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x99) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["autoAppData"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef6fc
// SYMBOL: _ZN6Config27setAutoCalibratonEveryPrintEb
void Config::setAutoCalibratonEveryPrint(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x98) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["autoEveryPrint"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef8d0
// SYMBOL: _ZN6Config19setFlashCloudStatusEb
void Config::setFlashCloudStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0xc8) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xd8);
    sec["flashCloudStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ef9c0
// SYMBOL: _ZN6Config20setFlashCloudRegCodeERKSs
void Config::setFlashCloudRegCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0xd0) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xd8);
    sec["flashCloudRegCode"] = Json::Value(v);
    (*(Json::Value *)raw)["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000efb1c
// SYMBOL: _ZN6Config22setFlashCloudServerUrlERKSs
void Config::setFlashCloudServerUrl(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0xd4) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xd8);
    sec["flashCloudServerUrl"] = Json::Value(v);
    (*(Json::Value *)raw)["flashcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000efc78
// SYMBOL: _ZN6Config19setPolarCloudStatusEb
void Config::setPolarCloudStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0xf0) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    sec["polarCloudStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000efd68
// SYMBOL: _ZN6Config20setPolarCloudAccountERKSs
void Config::setPolarCloudAccount(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0xf4) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    sec["polarCloudAccount"] = Json::Value(v);
    (*(Json::Value *)raw)["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000efec4
// SYMBOL: _ZN6Config20setPolarCloudPINCodeERKSs
void Config::setPolarCloudPINCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0xf8) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    sec["polarCloudPINCode"] = Json::Value(v);
    (*(Json::Value *)raw)["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0020
// SYMBOL: _ZN6Config21setPolarCloudSerialNoERKSs
void Config::setPolarCloudSerialNo(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0xfc) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x100);
    sec["polarCloudSerialNo"] = Json::Value(v);
    (*(Json::Value *)raw)["polarcloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f02b0
// SYMBOL: _ZN6Config18setPrinterOsStatusEb
void Config::setPrinterOsStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x118) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x128);
    sec["printerosStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f03a0
// SYMBOL: _ZN6Config16setPrinterOsCodeERKSs
void Config::setPrinterOsCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x11c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x128);
    sec["printerosCode"] = Json::Value(v);
    (*(Json::Value *)raw)["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0500
// SYMBOL: _ZN6Config17setPrinterOsTokenERKSs
void Config::setPrinterOsToken(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x120) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x128);
    sec["printerosToken"] = Json::Value(v);
    (*(Json::Value *)raw)["printeroscloud"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0750
// SYMBOL: _ZN6Config20setWifiHotspotStatusEb
void Config::setWifiHotspotStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x160) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["wifiHotspotStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0840
// SYMBOL: _ZN6Config17setEthernetStatusEb
void Config::setEthernetStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x162) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["ethernetStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0930
// SYMBOL: _ZN6Config20setWifiStationStatusEb
void Config::setWifiStationStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x161) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["wifiStationStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0a20
// SYMBOL: _ZN6Config22setNetworkUdhcpcStatusEb
void Config::setNetworkUdhcpcStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x164) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["isUdhcpc"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0b0c
// SYMBOL: _ZN6Config16setLanModeStatusEb
void Config::setLanModeStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x163) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["lanStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0bfc
// SYMBOL: _ZN6Config22setNetworkManualStatusEb
void Config::setNetworkManualStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x165) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["isManual"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0cec
// SYMBOL: _ZN6Config12setNetworkIpERKSs
void Config::setNetworkIp(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x168) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["configIp"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0e4c
// SYMBOL: _ZN6Config17setNetworkGatewayERKSs
void Config::setNetworkGateway(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x16c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["configGateway"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f0fac
// SYMBOL: _ZN6Config17setNetworkNetmaskERKSs
void Config::setNetworkNetmask(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x170) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["configNetmask"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f110c
// SYMBOL: _ZN6Config13setNetworkDnsERKSs
void Config::setNetworkDns(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x174) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x178);
    sec["configDns"] = Json::Value(v);
    (*(Json::Value *)raw)["network"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f142c
// SYMBOL: _ZN6Config14setCameraDelayEf
void Config::setCameraDelay(float v) {
    m_mutex.lock();
    *(float *)(raw + 0x140) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    sec["cameraDelay"] = Json::Value((double)v);
    (*(Json::Value *)raw)["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1524
// SYMBOL: _ZN6Config15setCameraStatusEb
void Config::setCameraStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x144) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    sec["cameraStatus"] = Json::Value(v);
    (*(Json::Value *)raw)["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1610
// SYMBOL: _ZN6Config20setCameraVideoStatusEb
void Config::setCameraVideoStatus(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x145) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x148);
    sec["cameraVideo"] = Json::Value(v);
    (*(Json::Value *)raw)["cameraInfo"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1760
// SYMBOL: _ZN6Config17setInternalFilterEb
void Config::setInternalFilter(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x9a) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["internalFan"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1850
// SYMBOL: _ZN6Config17setExternalFilterEb
void Config::setExternalFilter(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x9b) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["externalFan"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1940
// SYMBOL: _ZN6Config19setLevelPrintPointZEf
void Config::setLevelPrintPointZ(float v) {
    m_mutex.lock();
    *(float *)(raw + 0xa0) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["zLevelOffset"] = Json::Value((double)v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1a34
// SYMBOL: _ZN6Config14setCheckZFristEb
void Config::setCheckZFrist(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x9c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["CheckZFrist"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1b20
// SYMBOL: _ZN6Config16setCheckAppFristEb
void Config::setCheckAppFrist(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x9d) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["CheckAppFrist"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1c0c
// SYMBOL: _ZN6Config19setPrinterLocalNameERKSs
void Config::setPrinterLocalName(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x68) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["localName"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1d68
// SYMBOL: _ZN6Config19setExtruderTypeInfoERKSs
void Config::setExtruderTypeInfo(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x6c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["extruderTypeInfo"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f1ec4
// SYMBOL: _ZN6Config14setLanModeCodeERKSs
void Config::setLanModeCode(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x3c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["lanCode"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f2020
// SYMBOL: _ZN6Config13setLcdProtectEb
void Config::setLcdProtect(bool v) {
    m_mutex.lock();
    *(bool *)(raw + 0x96) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0xb0);
    sec["lcdProtect"] = Json::Value(v);
    (*(Json::Value *)raw)["general"] = Json::Value(sec);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f46b8
// SYMBOL: _ZN6Config17setPlatformAppUrlERKSs
void Config::setPlatformAppUrl(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x268) = v;
    *(std::string *)(raw + 0x274) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x290);
    sec["appUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f4720
// SYMBOL: _ZN6Config21setPlatformHealthxUrlERKSs
void Config::setPlatformHealthxUrl(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x26c) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x290);
    sec["healthxUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f4780
// SYMBOL: _ZN6Config15setBootstrapUrlERKSs
void Config::setBootstrapUrl(const std::string & v) {
    m_mutex.lock();
    *(std::string *)(raw + 0x270) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x290);
    sec["bootstrapUrl"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000f4928
// SYMBOL: _ZN6Config19setLastDomainSyncMsEx
void Config::setLastDomainSyncMs(long long v) {
    m_mutex.lock();
    *(long long *)(raw + 0x288) = v;
    Json::Value &sec = *(Json::Value *)(raw + 0x290);
    sec["lastDomainSyncMs"] = Json::Value(v);
    savePlatformConfig();
    m_mutex.unlock();
}
