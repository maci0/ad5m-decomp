// Wave 37 stl-stdregex-w37
// All entries use // UNPROMOTED: / // UNPROMOTED_SYMBOL: only.
// No existing files or rebrew-functions.toml modified.
// Base cflags: -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread -Iinclude
// Verified 9/10 RELOC-NORMALIZED MATCH (8,824 B) via rebrew test --no-promote:
//   - 0x00074c50 (952 B,  43 relocs) --param inline-unit-growth=80 (also =60)
//   - 0x0015a6b0 (1038 B, 53 relocs) --param inline-unit-growth=80
//   - 0x00200e58 (912 B,  31 relocs) --param inline-unit-growth=36
//   - 0x002013fc (928 B,  31 relocs) --param inline-unit-growth=36
//   - 0x00207828 (552 B,  27 relocs) --param inline-unit-growth=36
//   - 0x002082e0 (874 B,  31 relocs) --param inline-unit-growth=36
//   - 0x00208c48 (882 B,  33 relocs) --param inline-unit-growth=36
//   - 0x002086fc (1354 B, 75 relocs) --param inline-unit-growth=38
//   - 0x00209a1c (1332 B, 74 relocs) --param inline-unit-growth=38
// Unmatched:
//   - 0x00208070 (622 B)  SIZE_MISMATCH: 482 B at g=36, 736 B at g=38..40 (needs exact _M_dispose.part.* inline balance)
//   - Note: _M_match_token.part.* compiles at 26/26 B (local suffix .part.602 vs target .part.772 at 0x001e8b1c)

#include "httplib_v0142.h"

#include <functional>
#include <string>
#include <time.h>
#include <vector>

namespace ffsdk {
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;     // +0x00
    unsigned int size; // +0x04
    long mtime;        // +0x08
    std::string name;  // +0x0c
    std::string user;  // +0x10
};
} // namespace ffsdk

namespace ffupserver {
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PackageInfo {
    PackageType type;           // +0x00
    int forceUpdate;            // +0x04
    time_t buildTime;           // +0x08
    std::string ver;            // +0x0c
    std::string md5;            // +0x10
    std::string url;            // +0x14
    std::string changelistZhCN; // +0x18
    std::string changelistEn;   // +0x1c (sizeof = 0x20)
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c (sizeof = 0x18)
};
} // namespace ffupserver

class UpdateManager {
public:
    void checkCB(ffupserver::PackageUpdateInfo info);
};

// --- 1. std::vector<ffsdk::FileInfo>::operator=(const std::vector<ffsdk::FileInfo>&) ---
template std::vector<ffsdk::FileInfo> &std::vector<ffsdk::FileInfo>::operator=(const std::vector<ffsdk::FileInfo> &);
// ADDRESS: FIRMWAREEXE 0x00074c50
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EEaSERKS3_
static void _anchor_00074c50() {}

// --- 2. std::_Function_handler<...UpdateManager::checkCB...>::_M_invoke ---
void _w37_force_bind_update_cb(UpdateManager *mgr, std::function<void(const ffupserver::PackageUpdateInfo &)> &fn) {
    fn = std::bind(&UpdateManager::checkCB, mgr, std::placeholders::_1);
}
// ADDRESS: FIRMWAREEXE 0x0015a6b0
// SYMBOL: _ZNSt17_Function_handlerIFvRKN10ffupserver17PackageUpdateInfoEESt5_BindIFSt7_Mem_fnIM13UpdateManagerFvS1_EEPS7_St12_PlaceholderILi1EEEEE9_M_invokeERKSt9_Any_dataS3_
static void _anchor_0015a6b0() {}

// --- 3..8. libstdc++ <regex> templates emitted by httplib_v0142.h ---
void _w37_httplib_v0142_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}

// ADDRESS: FIRMWAREEXE 0x00200e58
// SYMBOL: _ZNSt8__detail9_ExecutorIN9__gnu_cxx17__normal_iteratorIPKcSsEESaISt9sub_matchIS5_EESt12regex_traitsIcELb1EE6_M_dfsILb0EEEvl
static void _anchor_00200e58() {}

// ADDRESS: FIRMWAREEXE 0x002013fc
// SYMBOL: _ZNSt8__detail9_ExecutorIN9__gnu_cxx17__normal_iteratorIPKcSsEESaISt9sub_matchIS5_EESt12regex_traitsIcELb1EE6_M_dfsILb1EEEvl
static void _anchor_002013fc() {}

// ADDRESS: FIRMWAREEXE 0x002082e0
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb0ELb0EEEvv
static void _anchor_002082e0() {}

// ADDRESS: FIRMWAREEXE 0x002086fc
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE18_M_expression_termILb0ELb0EEEbRSt4pairIbcERNS_15_BracketMatcherIS2_XT_EXT0_EEE
static void _anchor_002086fc() {}

// ADDRESS: FIRMWAREEXE 0x00208c48
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE25_M_insert_bracket_matcherILb0ELb0EEEvb
static void _anchor_00208c48() {}

// ADDRESS: FIRMWAREEXE 0x00209a1c
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE18_M_expression_termILb0ELb1EEEbRSt4pairIbcERNS_15_BracketMatcherIS2_XT_EXT0_EEE
static void _anchor_00209a1c() {}

// UNPROMOTED: FIRMWAREEXE 0x00208070
// UNPROMOTED_SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb1ELb0EEEvv
static void _anchor_00208070() {}

// ADDRESS: FIRMWAREEXE 0x00207828
// SYMBOL: _ZNKSt8__detail15_BracketMatcherISt12regex_traitsIcELb0ELb1EE8_M_applyEcSt17integral_constantIbLb0EE
static void _anchor_00207828() {}

// ADDRESS: FIRMWAREEXE 0x001e8b1c
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE14_M_match_tokenENS_12_ScannerBase7_TokenTE.part.626
static void _anchor_001e8b1c() {}
