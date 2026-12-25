// Wave 36 httplib-ver-w36
// Exact cpp-httplib version match: yhirose/cpp-httplib v0.14.2
// Vendored at include/httplib_v0142.h (without modifying existing include/httplib.h).
// Verified assert line numbers match firmwareExe:
//   - assert(true == static_cast<bool>(fn)):   line 646 (0x286) in v0.14.2 (vs 721 in v0.14.3)
//   - assert(fixed_buffer_[used] == '\0'):     line 2552 (0x9f8) in v0.14.2 (vs 2643 in v0.14.3)
//   - assert(keep_alive_max_count > 0):        line 2893 (0xb4d) in v0.14.2 (vs 2984 in v0.14.3)
//     (Note: firmwareExe 0x0020e26e encodes movw r2, #2893 ; 0xb4d)
// Verified 5/5 EXACT/RELOC (+4,036 B) with either:
//   -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread --param inline-unit-growth=34 -Iinclude
//   -std=gnu++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread --param inline-unit-growth=35 -Iinclude
#include "httplib_v0142.h"

// ADDRESS: FIRMWAREEXE 0x0020e05c
// SYMBOL: _ZN7httplib6Server24process_and_close_socketEi
static void _anchor_0020e05c() {}

// ADDRESS: FIRMWAREEXE 0x001f72d8
// SYMBOL: _ZNSt6thread5_ImplISt12_Bind_simpleIFN7httplib10ThreadPool6workerEvEEE6_M_runEv
static void _anchor_001f72d8() {}

// ADDRESS: FIRMWAREEXE 0x001faf38
// SYMBOL: _ZN7httplib6detail12read_headersERNS_6StreamERSt8multimapISsSsNS0_2ciESaISt4pairIKSsSsEEE
static void _anchor_001faf38() {}

// ADDRESS: FIRMWAREEXE 0x001fb27c
// SYMBOL: _ZN7httplib6detail20read_content_chunkedINS_7RequestEEEbRNS_6StreamERT_St8functionIFbPKcjyyEE
static void _anchor_001fb27c() {}

// ADDRESS: FIRMWAREEXE 0x0020c928
// SYMBOL: _ZN7httplib6Server19handle_file_requestERKNS_7RequestERNS_8ResponseEb
static void _anchor_0020c928() {}

void _httplib_ver_w36_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}
