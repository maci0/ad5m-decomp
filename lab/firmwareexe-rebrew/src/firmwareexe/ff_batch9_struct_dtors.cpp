#include <stdint.h>
#include <string>
#include <time.h>
#if defined(__has_include) && __has_include(<QtCore/QString>)
#include <QtCore/QString>
#endif

// Struct destructors grab-bag: 31 unrelated POD/string-struct
// dtors with scattered VAs (no shared original TU). Kept together
// only as verified -O2 -std=gnu++11 dtors; do not merge with -O0 TUs.
// Pad ranges typed per canonical sibling layouts where evidenced
// (all fields 4B on ARM32, offsets/sizeof unchanged):
// download_packet_info/UpdatePacket (type/path/url/md5,
// ff_batch10_net_cloud.cpp), ffsdk::FileInfo (type/size/mtime/
// name/user, ff_batch8_ffsdk.cpp), PkgDownloadInfo/PackageInfo
// (type/ver/url/savePath/md5, ff_batch8_structs.cpp /
// ff_batch10_o0_sdk2.cpp), PrintSetInfo (s0, 11 ints, s1, s2;
// ff_batch8_settings_ui.cpp), wifi_ap_t (ssid at +0x0,
// ff_batch11_print_wifi.cpp), EXCLUDE_OBJECT (destructor-verified
// strings at +0x0/+0x14 only; whole footprint not evidenced),
// PrinterInfo (ints +0x20/+0x24), StatusRsp (int +0xc),
// StatusDetail (ints/Pairs; ff_batch8_structs.cpp) and AppRegInfo
// (ints +0x28/+0x2c, uint64 +0x48; ff_batch10_net_cloud.cpp).

// Bodies in ascending VA order (consolidated from scattered
// order; each struct definition travels with its dtor).
// Consolidation (in-TU class clusters, ascending VA; no bodies moved
// across files — canonical fuller layouts stay in sibling TUs cited
// per-struct above, and toml bindings are unchanged):
//   app-info @0x434e8..0x60588: MqttMgrRegInfo, PrinterInfo, AppRegInfo,
//     current_version (mismatched-owner dtors, each own class);
//   unclustered gap-fillers @0x74980/@0xcc87c/@0xdb7c8: ffsdk::FileInfo,
//     WIFINAMESPACE::wifi_ap_t (between app-info and config clusters);
//     RecoveryPrintInfo @0xcc87c is the Qt-gated unanchored entry
//     between them (31 anchored rows + 1 unanchored body);
//   config dtors @0xf7518..0xf8084: general/flash/polar/printeros/
//     network/web_console/webConsole/app_user/region_domains/
//     platform_config (Settings/Config TU neighbourhood in .symtab,
//     contiguous 0xf7518-0xf8084+padding);
//   status triplet @0x10a5b8..0x10abf0: ThreadArg, StatusRsp,
//     StatusDetail (contiguous); unclustered PrintSetInfo/
//     EXCLUDE_OBJECT @0x150254/@0x150340 follow (gap 0x45664);
//   ffupserver @0x15a530..0x15ada0: PackageInfo, PkgDownloadInfo,
//     UpdateManager::download_packet_info (contiguous); unclustered
//     ThreadDownloadFileArg @0x16b3bc follows (gap 0x1061c);
//   app-download @0x1d1f2c..0x1d249c: AppDownloadInfo, AppDelayVideoInfo,
//     AppLocalIDInfo, OssUploadInfo, NimRegInfo (contiguous);
//     unclustered HttpCmdManager::AckItem @0x1ddf90 last (gap 0xbaf4).
// Attribution: first-party struct dtors (not library rows). All 31
// anchored rows here are kind="FUNCTION" in rebrew-functions.toml
// (RELOC, -O2 -std=gnu++11); the RecoveryPrintInfo body above is
// deliberately unanchored (no toml row, no ADDRESS anchor, Qt-gated
// -- see its block comment) and is not counted in the 31. Their
// std::string members instantiate libstdc++ library dtors in
// libstdc++'s own TUs — no library rows bound here.

// --- cluster: app-info @0x434e8..0x60588 (own-class dtors) ---
// Canonical names per MqttManager::setRegInfo @0x3e488 (binary):
// copies src+0x00..+0x24 to this+0x14..+0x38, then one qDebug()
// stream logs label->value pairs Server/SN/MqttPassword/MqttName/
// gTopic/pTopic/DeviceID (@0x398500/0x39850c/0x398514/0x398528/
// 0x398538/0x398544/0x398550) against this+0x14/+0x18/+0x1c/+0x20/
// +0x24/+0x28/+0x2c, i.e. src+0x00/+0x04/+0x08/+0x0c/+0x10/+0x14/+0x18.
// Remaining three strings are copied but never logged/named there
// (setRegInfo @0x3e488: add.w r0,r4,#0x1c/#0x20/#0x24 copies only,
// no qDebug label @0x3985xx accesses them), so s_7/s_8/s_9 offset
// names are retained; no semantic name is evidenced.
struct MqttMgrRegInfo {
    std::string server;       // +0x00 ("Server: " @0x398500)
    std::string sn;           // +0x04 ("SN: " @0x39850c)
    std::string mqttPassword; // +0x08 ("MqttPassword: " @0x398514)
    std::string mqttName;     // +0x0c ("MqttName: " @0x398528)
    std::string gTopic;       // +0x10 ("gTopic: " @0x398538)
    std::string pTopic;       // +0x14 ("pTopic: " @0x398544)
    std::string deviceId;     // +0x18 ("DeviceID: " @0x398550)
    std::string s_7; // +0x1c
    std::string s_8; // +0x20
    std::string s_9; // +0x24
    ~MqttMgrRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x000434e8
// SYMBOL: _ZN14MqttMgrRegInfoD1Ev
MqttMgrRegInfo::~MqttMgrRegInfo() {}

// Canonical spellings are consolidated in-TU below; cross-TU
// canonical layouts stay in the sibling TUs cited per-struct and
// toml bindings are unchanged. Where a sibling spells a proven
// alignment gap implicitly (typed wider member), this TU does the
// same so member types read identically across TUs; offsets and
// sizeof are unchanged (verified per TU).

// Canonical names per ff_batch8_structs.cpp PrinterInfo (CloudClient::
// registerPrinter @0x2c7534 JSON keys registrationCode/printerName/
// vid/pid/sn/mac/printerType/measure/extruderCount/extruderSepCount/
// version/authToken at +0x00..+0x2c). Layout/types unchanged.
struct PrinterInfo {
    std::string registrationCode; // +0x00
    std::string printerName;      // +0x04
    std::string vid;              // +0x08
    std::string pid;              // +0x0c
    std::string sn;               // +0x10
    std::string mac;              // +0x14
    std::string printerType;      // +0x18
    std::string measure;          // +0x1c
    int extruderCount;            // +0x20
    int extruderSepCount;         // +0x24
    std::string version;          // +0x28
    std::string authToken;        // +0x2c
    ~PrinterInfo();
};
// ADDRESS: FIRMWAREEXE 0x0005f9e8
// SYMBOL: _ZN11PrinterInfoD1Ev
PrinterInfo::~PrinterInfo() {}

// Canonical spelling per ff_batch10_net_cloud.cpp /
// ff_batch8_app_helpers.cpp AppRegInfo (size 0x80): strings
// s00..s24, ints i28/i2c, strings s30..s40, uint64 u48 at +0x48
// (the +0x44 gap is u48's alignment, implicit as in the siblings,
// not a byte pad), strings s50..s7c. No semantic member names
// beyond i28/i2c/u48 are evidenced, so none are invented.
struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;   // +0x28/+0x2c (ff_batch10_net_cloud.cpp AppRegInfo)
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48;   // +0x48 (implicit +0x44 alignment gap, as siblings)
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;
    ~AppRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x0005fd04
// SYMBOL: _ZN10AppRegInfoD1Ev
AppRegInfo::~AppRegInfo() {}

struct current_version {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~current_version();
};
// ADDRESS: FIRMWAREEXE 0x00060588
// SYMBOL: _ZN15current_versionD1Ev
current_version::~current_version() {}

// --- unclustered gap-filler @0x74980 (between app-info/config) ---
namespace ffsdk {
// Canonical layout ff_batch8_ffsdk.cpp: type/size/mtime/name/user.
enum FileType { TYPE_NONE = 0, TYPE_FILE = 1, TYPE_DIR = 2 };
struct FileInfo {
    FileType type;        // +0x00
    unsigned int size;    // +0x04
    long mtime;           // +0x08
    std::string name;     // +0x0c
    std::string user;     // +0x10
    ~FileInfo();
};
// ADDRESS: FIRMWAREEXE 0x00074980
// SYMBOL: _ZN5ffsdk8FileInfoD1Ev
ffsdk::FileInfo::~FileInfo() {}

}

// --- unclustered Qt-gated entry @0xcc87c (VA-ordered between
// FileInfo @0x74980 and wifi_ap_t @0xdb7c8; consolidated
// 2026-12-15 from appended tail position, still unanchored) ---
#if defined(__has_include) && __has_include(<QtCore/QString>)
// RecoveryPrintInfo (SerialObject TU neighbourhood @0xcc87c):
// dtor destroys six QString members back-to-front at
// +0x18/+0x14/+0x10/+0xc/+0x08/+0x04 (ldrex/strex refcount +
// QString::free per member); +0x00 is untouched, so it is a
// plain int field, not a seventh string. No semantic member
// names are evidenced for the six strings, so none are invented.
struct RecoveryPrintInfo {
    int field_00; // +0x00 (plain int, not pad: dtor leaves +0x00 untouched)
    QString s_4; // +0x04
    QString s_8; // +0x08
    QString s_c; // +0x0c
    QString s_10; // +0x10
    QString s_14; // +0x14
    QString s_18; // +0x18
    ~RecoveryPrintInfo();
};
// Unbound pending registration (176B, symtab _ZN17RecoveryPrintInfoD1Ev,
// VA 0xcc87c): byte-verified with Qt QString headers; anchor deliberately
// omitted until a toml SIZE row with Qt cflags is registered for it.
RecoveryPrintInfo::~RecoveryPrintInfo() {}
#endif

namespace WIFINAMESPACE {
struct wifi_ap_t {
    // Layout (20B, dtor @0xdb7c8 destroys +0x10/+0x0c/+0x00
    // strings only): parseScanResults @0xd4a6c copies value+0
    // string, value+4/value+8 words, value+0xc/value+0x10
    // strings of each list node; compare_dbm merge @0xdc114
    // compares [node,#16] i.e. value+8. So +0x04 is an int
    // (no semantic name evidenced; kept neutral) and +0x08 is
    // dbm. Dtor codegen unchanged (ints trivial).
    std::string ssid;  // +0x00 (ff_batch11_print_wifi.cpp: wifi_ap_t{ssid})
    int field_04;      // +0x04 (word copy in parseScanResults @0xd4e14; no name evidenced)
    int dbm;           // +0x08 (compare_dbm @0xdc12a ldr [node,#16]==value+8)
    std::string s_1; // +0x0c
    std::string s_2; // +0x10
    ~wifi_ap_t();
};
// ADDRESS: FIRMWAREEXE 0x000db7c8
// SYMBOL: _ZN13WIFINAMESPACE9wifi_ap_tD1Ev
WIFINAMESPACE::wifi_ap_t::~wifi_ap_t() {}

}

// --- cluster: config dtors @0xf7518..0xf8084 (contiguous) ---
struct general_config {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    uint8_t pad_8[0x18];
    std::string s_1; // +0x20
    std::string s_2; // +0x24
    std::string s_3; // +0x28
    std::string s_4; // +0x2c
    std::string s_5; // +0x30
    std::string s_6; // +0x34
    std::string s_7; // +0x38
    ~general_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7518
// SYMBOL: _ZN14general_configD1Ev
general_config::~general_config() {}

// Config-block spelling (base Config+0xc8 per ff_batch8_config_set.cpp
// typed view: status bool @+0xc8, account/regCode/serverUrl strings
// @+0xcc/+0xd0/+0xd4 via setFlashCloudAccount @0xf3bd1 etc.).
struct flash_cloud_config {
    bool status;              // +0x00 (Config+0xc8 m_flashCloudStatus)
    uint8_t m_reserved01_[0x3]; // +0x01..+0x03 alignment gap (canonical ff_batch8_config_set.cpp m_reservedC9_)
    std::string account;      // +0x04 (m_flashCloudAccount)
    std::string regCode;      // +0x08 (m_flashCloudRegCode)
    std::string serverUrl;    // +0x0c (m_flashCloudServerUrl)
    ~flash_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7790
// SYMBOL: _ZN18flash_cloud_configD1Ev
flash_cloud_config::~flash_cloud_config() {}


// Config+0xf0 block (ff_batch8_config_set.cpp: status @+0xf0,
// account/PINCode/serialNo @+0xf4/+0xf8/+0xfc).
struct polar_cloud_config {
    bool status;              // +0x00 (Config+0xf0 m_polarCloudStatus)
    uint8_t m_reserved01_[0x3]; // +0x01..+0x03 alignment gap (canonical ff_batch8_config_set.cpp m_reservedF1_)
    std::string account;      // +0x04 (m_polarCloudAccount)
    std::string pinCode;      // +0x08 (m_polarCloudPINCode)
    std::string serialNo;     // +0x0c (m_polarCloudSerialNo)
    ~polar_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f787c
// SYMBOL: _ZN18polar_cloud_configD1Ev
polar_cloud_config::~polar_cloud_config() {}

// Config+0x118 block (ff_batch8_config_set.cpp: status @+0x118,
// code/token @+0x11c/+0x120).
struct printeros_cloud_config {
    bool status;              // +0x00 (Config+0x118 m_printerOsStatus)
    uint8_t m_reserved01_[0x3]; // +0x01..+0x03 alignment gap (canonical ff_batch8_config_set.cpp m_reserved119_)
    std::string code;         // +0x04 (m_printerOsCode)
    std::string token;        // +0x08 (m_printerOsToken)
    ~printeros_cloud_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7968
// SYMBOL: _ZN22printeros_cloud_configD1Ev
printeros_cloud_config::~printeros_cloud_config() {}

// Config+0x160 block (ff_batch8_config_set.cpp: wifiHotspot/
// wifiStation/ethernet/lanMode/udhcp/manual bools @+0x160..+0x165,
// ip/gateway/netmask/dns strings @+0x168..+0x174).
struct network_config {
    bool wifiHotspotStatus;   // +0x00 (Config+0x160)
    bool wifiStationStatus;   // +0x01
    bool ethernetStatus;      // +0x02
    bool lanModeStatus;       // +0x03
    bool networkUdhcpcStatus; // +0x04
    bool networkManualStatus; // +0x05
    uint8_t m_reserved06_[0x2]; // +0x06..+0x07 alignment gap (canonical ff_batch8_config_set.cpp m_reserved166_)
    std::string ip;           // +0x08 (m_networkIp)
    std::string gateway;      // +0x0c (m_networkGateway)
    std::string netmask;      // +0x10 (m_networkNetmask)
    std::string dns;          // +0x14 (m_networkDns)
    ~network_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7a0c
// SYMBOL: _ZN14network_configD1Ev
network_config::~network_config() {}

// Config+0x1b8 block (ff_batch8_config_set.cpp: first bool @+0x1b8,
// user/pass strings @+0x1bc/+0x1c0).
struct web_console_config {
    bool first;               // +0x00 (Config+0x1b8 m_webConsoleFirst)
    uint8_t m_reserved01_[0x3]; // +0x01..+0x03 alignment gap (canonical ff_batch8_config_set.cpp m_reserved1B9_)
    std::string user;         // +0x04 (m_webConsoleUser)
    std::string pass;         // +0x08 (m_webConsolePass)
    ~web_console_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7b44
// SYMBOL: _ZN18web_console_configD1Ev
web_console_config::~web_console_config() {}

// Config+0x1e0 block (initWebConsoleInfo @0xec879 assigns strings
// @+0x1e0/+0x1e4/+0x1e8, zeroes ints @+0x1ec..+0x208, "" @+0x20c..
// +0x214, 200 @+0x218, "idle" @+0x21c, zero @+0x220, str @+0x224;
// ff_batch8_config_set.cpp m_info_* spellings). Int slots keep
// offset-indexed names (no semantic name evidenced).
struct webConsole_info {
    std::string s_0; // +0x00 (Config+0x1e0, "50-300 microns")
    std::string s_1; // +0x04 (Config+0x1e4)
    std::string s_2; // +0x08 (Config+0x1e8)
    int i_1ec[8];    // +0x0c..+0x2b (zeroed ints @Config+0x1ec..+0x208)
    std::string s_3; // +0x2c (Config+0x20c)
    std::string s_4; // +0x30 (Config+0x210)
    std::string s_5; // +0x34 (Config+0x214)
    int i_218;       // +0x38 (Config+0x218, =200 @0xec902)
    std::string s_6; // +0x3c (Config+0x21c, "idle")
    int i_220;       // +0x40 (Config+0x220, zeroed)
    std::string s_7; // +0x44 (Config+0x224)
    ~webConsole_info();
};
// ADDRESS: FIRMWAREEXE 0x000f7be8
// SYMBOL: _ZN15webConsole_infoD1Ev
webConsole_info::~webConsole_info() {}

// Config+0x248 pair (ff_batch8_config_set.cpp: userName @+0x248,
// userImage @+0x24c).
struct app_user_config {
    std::string userName;  // +0x00 (Config+0x248)
    std::string userImage; // +0x04 (Config+0x24c)
    ~app_user_config();
};
// ADDRESS: FIRMWAREEXE 0x000f7e60
// SYMBOL: _ZN15app_user_configD1Ev
app_user_config::~app_user_config() {}

// Canonical names per ff_batch10_net_cloud.cpp: Config::setRegionDomains
// @0xf47e0 loads JSON keys appUrl@0x3adde0, sliceWeb@0x3ade04,
// web@0x3ade10, version@0x39792c, report@0x3ade14 in +0x00..+0x10
// offset order (binary-verified); the old api/s1..s4 spelling here
// disagreed with that defining TU. Layout unchanged (5 strings).
struct region_domains {
    std::string appUrl;   // +0x00 (JSON key "appUrl" @0x3adde0)
    std::string sliceWeb; // +0x04 (JSON key "sliceWeb" @0x3ade04)
    std::string web;      // +0x08 (JSON key "web" @0x3ade10)
    std::string version;  // +0x0c (JSON key "version" @0x39792c)
    std::string report;   // +0x10 (JSON key "report" @0x3ade14)
    ~region_domains();
};
// ADDRESS: FIRMWAREEXE 0x000f7f04
// SYMBOL: _ZN14region_domainsD1Ev
region_domains::~region_domains() {}

// Config+0x268 block (ff_batch8_config_set.cpp / setPlatformAppUrl
// @0xf46b9 writes @+0x268 and @+0x274, setBootstrapUrl @+0x270;
// s3..s7 are region_domains @+0x274..+0x284).
struct platform_config {
    std::string platformAppUrl;    // +0x00 (Config+0x268)
    std::string platformHealthxUrl; // +0x04 (Config+0x26c)
    std::string bootstrapUrl;      // +0x08 (Config+0x270)
    std::string cloudDomain;       // +0x0c (Config+0x274, region_domains.appUrl slot)
    std::string mqttDomain;        // +0x10 (Config+0x278)
    std::string ossDomain;         // +0x14 (Config+0x27c)
    std::string cdnDomain;         // +0x18 (Config+0x280)
    std::string apiDomain;         // +0x1c (Config+0x284)
    ~platform_config();
};
// ADDRESS: FIRMWAREEXE 0x000f8084
// SYMBOL: _ZN15platform_configD1Ev
platform_config::~platform_config() {}

// --- cluster: status triplet @0x10a5b8..0x10abf0 (contiguous) ---
struct ThreadArg {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    std::string s_2; // +0xc
    uint8_t pad_10[0x4];
    std::string s_3; // +0x14
    std::string s_4; // +0x18
    std::string s_5; // +0x1c
    std::string s_6; // +0x20
    std::string s_7; // +0x24
    std::string s_8; // +0x28
    std::string s_9; // +0x2c
    ~ThreadArg();
};
// ADDRESS: FIRMWAREEXE 0x0010a5b8
// SYMBOL: _ZN9ThreadArgD1Ev
ThreadArg::~ThreadArg() {}

// Canonical per ff_batch8_structs.cpp (parseRsp @0x2c930c): StatusRsp
// +0x00 registrationCode, +0x04 authToken, +0x08 printerName, +0x0c
// errorCode int, +0x10 message, +0x14 command; data StatusRspData
// jobId/gcodePath/gcodeName/tmpModel/support at +0x18..+0x28
// (sizeof 0x2c). Layout/types unchanged.
struct StatusRspData {
    std::string jobId;      // +0x18 (StatusRsp::data.jobId)
    std::string gcodePath;  // +0x1c
    std::string gcodeName;  // +0x20
    std::string tmpModel;   // +0x24
    std::string support;    // +0x28
};

struct StatusRsp {
    std::string registrationCode; // +0x00
    std::string authToken;        // +0x04
    std::string printerName;      // +0x08
    int errorCode;                // +0x0c
    std::string message;          // +0x10
    std::string command;          // +0x14
    StatusRspData data; // +0x18..+0x2b
    ~StatusRsp();
};
// ADDRESS: FIRMWAREEXE 0x0010a8d4
// SYMBOL: _ZN9StatusRspD1Ev
StatusRsp::~StatusRsp() {}

// Canonical per ff_batch8_structs.cpp StatusDetail (status2json
// @0x2c875c JSON keys printerName/registrationCode/firmwareVersion/
// printerType/measure/ipAddress/door/filament/cumulativeFilament/
// jobId/jobStatus/jobErrorCode/gcodePath/gcodeName/tmpModel/support/
// printProgress/duration/curTemps/targetTemps/platformCurTemp/
// platformTargetTemp/downloadProgress/estimateTime/
// estimateLengthRight/estimateLengthLeft). Layout/types unchanged.
struct StatusDetail {
    std::string printerName;       // +0x00
    std::string registrationCode;  // +0x04
    std::string firmwareVersion;   // +0x08
    std::string printerType;       // +0x0c
    std::string measure;           // +0x10
    std::string ipAddress;         // +0x14
    int door;                      // +0x18
    int filament;                  // +0x1c
    int cumulativeFilament;        // +0x20
    std::string jobId;             // +0x24
    std::string jobStatus;         // +0x28
    int jobErrorCode;              // +0x2c
    std::string gcodePath;         // +0x30
    std::string gcodeName;         // +0x34
    std::string tmpModel;          // +0x38
    std::string support;           // +0x3c
    int printProgress;             // +0x40
    int duration;                  // +0x44
    struct Pair { int a; int b; };
    Pair curTemps;                 // +0x48
    Pair targetTemps;              // +0x50
    int platformCurTemp;           // +0x58
    int platformTargetTemp;        // +0x5c
    int downloadProgress;          // +0x60
    int estimateTime;              // +0x64
    int estimateLengthRight;       // +0x68
    int estimateLengthLeft;        // +0x6c (sizeof = 0x70)
    ~StatusDetail();
};
// ADDRESS: FIRMWAREEXE 0x0010abf0
// SYMBOL: _ZN12StatusDetailD1Ev
StatusDetail::~StatusDetail() {}

// --- unclustered gap-fillers @0x150254/@0x150340 (after status triplet) ---
struct PrintSetInfo {
    std::string s_0; // +0x00 (ff_batch8_settings_ui.cpp PrintSetInfo s0)
    int u0, u1, u2, u3, u4, u5, u6, u7, u8, u9, u10; // +0x04..0x2c
    std::string s_1; // +0x30
    std::string s_2; // +0x34
    ~PrintSetInfo();
};
// ADDRESS: FIRMWAREEXE 0x00150254
// SYMBOL: _ZN12PrintSetInfoD1Ev
PrintSetInfo::~PrintSetInfo() {}


struct EXCLUDE_OBJECT {
    std::string s_0; // +0x0
    uint8_t pad_4[0x10];
    std::string s_1; // +0x14
    ~EXCLUDE_OBJECT();
};
// ADDRESS: FIRMWAREEXE 0x00150340
// SYMBOL: _ZN14EXCLUDE_OBJECTD1Ev
EXCLUDE_OBJECT::~EXCLUDE_OBJECT() {}

// --- cluster: ffupserver @0x15a530..0x15ada0 (contiguous) ---
namespace ffupserver {
enum PackageType { PKG_KERNEL = 0, PKG_CONTROL = 1, PKG_LIBRARY = 2, PKG_SOFTWARE = 3 };
struct PackageInfo {
    PackageType type;    // +0x00 (ff_batch8_structs.cpp / ff_batch10_o0_sdk2.cpp)
    int forceUpdate;     // +0x04 (force_update JSON)
    time_t buildTime;    // +0x08 (parserPackageInfo JSON "BuildTime", ff_batch8_structs.cpp)
    std::string ver;     // +0x0c (newVer.substr(1))
    std::string md5;     // +0x10 (getUpdateDownLoadUrl md5 out-param)
    std::string url;     // +0x14 (getUpdateDownLoadUrl result)
    std::string changelistZhCN; // +0x18 (changelist zh-CN)
    std::string changelistEn;   // +0x1c (changelist en)
    ~PackageInfo();
};
// ADDRESS: FIRMWAREEXE 0x0015a530
// SYMBOL: _ZN10ffupserver11PackageInfoD1Ev
ffupserver::PackageInfo::~PackageInfo() {}

struct PkgDownloadInfo {
    PackageType type;   // +0x0 (ff_batch8_structs.cpp)
    std::string ver;      // +0x4
    std::string url;      // +0x8
    std::string savePath; // +0xc (ff_batch10_o0_sdk2.cpp)
    ~PkgDownloadInfo();
};
// ADDRESS: FIRMWAREEXE 0x0015acb4
// SYMBOL: _ZN10ffupserver15PkgDownloadInfoD1Ev
ffupserver::PkgDownloadInfo::~PkgDownloadInfo() {}

}

class UpdateManager {
public:
    struct download_packet_info {
        int type;        // +0x0 (as in ff_batch10_net_cloud.cpp)
        std::string path; // +0x4
        std::string url;  // +0x8
        std::string md5;  // +0xc
        ~download_packet_info();
    };
};
// ADDRESS: FIRMWAREEXE 0x0015ada0
// SYMBOL: _ZN13UpdateManager20download_packet_infoD1Ev
UpdateManager::download_packet_info::~download_packet_info() {}

// --- unclustered gap-filler @0x16b3bc (after ffupserver cluster) ---
struct ThreadDownloadFileArg {
    uint8_t pad_0[0x4];
    std::string s_0; // +0x4
    std::string s_1; // +0x8
    ~ThreadDownloadFileArg();
};
// ADDRESS: FIRMWAREEXE 0x0016b3bc
// SYMBOL: _ZN21ThreadDownloadFileArgD1Ev
ThreadDownloadFileArg::~ThreadDownloadFileArg() {}

// --- cluster: app-download @0x1d1f2c..0x1d249c (contiguous) ---
struct AppDownloadInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~AppDownloadInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d1f2c
// SYMBOL: _ZN15AppDownloadInfoD1Ev
AppDownloadInfo::~AppDownloadInfo() {}


struct AppDelayVideoInfo {
    // Canonical names per app_client.cpp setDelayVideoInfo @0x1c21b8
    // debug strings: jobID @0x3c238c (+0x00), authToken @0x3c23a8
    // (+0x04), deviceId @0x3c23c8 (+0x08). +0x0c/+0x10 have no logged
    // name there; stay offset-named, do not guess. Layout unchanged.
    std::string jobID;      // +0x00
    std::string authToken;  // +0x04
    std::string deviceId;   // +0x08
    std::string s_3; // +0xc
    std::string s_4; // +0x10
    ~AppDelayVideoInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d20ac
// SYMBOL: _ZN17AppDelayVideoInfoD1Ev
AppDelayVideoInfo::~AppDelayVideoInfo() {}

struct AppLocalIDInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    ~AppLocalIDInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d222c
// SYMBOL: _ZN14AppLocalIDInfoD1Ev
AppLocalIDInfo::~AppLocalIDInfo() {}

struct OssUploadInfo {
    std::string s_0; // +0x0
    std::string s_1; // +0x4
    std::string s_2; // +0x8
    std::string s_3; // +0xc
    ~OssUploadInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d2364
// SYMBOL: _ZN13OssUploadInfoD1Ev
OssUploadInfo::~OssUploadInfo() {}

struct NimRegInfo {
    std::string a; // +0x0 (ff_batch7_app.cpp NimRegInfo a/b/id/c/d/e)
    std::string b; // +0x4
    int64_t id;    // +0x8
    std::string c; // +0x10
    std::string d; // +0x14
    std::string e; // +0x18
    ~NimRegInfo();
};
// ADDRESS: FIRMWAREEXE 0x001d249c
// SYMBOL: _ZN10NimRegInfoD1Ev
NimRegInfo::~NimRegInfo() {}

// --- unclustered gap-filler @0x1ddf90 (after app-download cluster) ---
class HttpCmdManager {
public:
    struct AckItem {
        std::string a; // +0x00 (ff_batch10_net_cloud.cpp HttpCmdManager::AckItem)
        std::string b; // +0x04
        std::string c; // +0x08
        std::string d; // +0x0c
        std::string e; // +0x10
        ~AckItem();
    };
};
// ADDRESS: FIRMWAREEXE 0x001ddf90
// SYMBOL: _ZN14HttpCmdManager7AckItemD1Ev
HttpCmdManager::AckItem::~AckItem() {}
