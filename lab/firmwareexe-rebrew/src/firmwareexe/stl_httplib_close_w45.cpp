// Wave 45 stl-httplib-close-w45
// Base cflags: -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread -Iinclude

#include "httplib_v0142.h"

#include <string>
#include <unordered_map>
#include <vector>

void _w45_httplib_close_instantiate(std::vector<char> &vc, size_t n) {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
    vc.resize(n);
}

// ADDRESS: FIRMWAREEXE 0x001e7d94
// SYMBOL: _ZNSt8__detail16_Hashtable_allocISaINS_10_Hash_nodeISt4pairIKSsSsELb1EEEEE19_M_allocate_bucketsEj.isra.544
static void _anchor_001e7d94() {}

// ADDRESS: FIRMWAREEXE 0x001e7eec
// SYMBOL: _ZNSt6vectorISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS6_EE17_M_default_appendEj.part.797
static void _anchor_001e7eec() {}

// UNPROMOTED: FIRMWAREEXE 0x00208070
// UNPROMOTED_SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb1ELb0EEEvv
static void _anchor_00208070() {}
