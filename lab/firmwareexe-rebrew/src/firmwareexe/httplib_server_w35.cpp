// Wave 35 httplib-server-w35
// Real cpp-httplib 0.14.3 Server TU for GCC 4.9.4 inlining.
// httplib.h (yhirose/cpp-httplib v0.14.3) is vendored at include/httplib.h;
// pass -I<dir-containing-httplib.h> in cflags.
// Verified cflags:
//   -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16
//   -mthumb -mtls-dialect=gnu -O2 -pthread --param inline-unit-growth=40
//   -I<httplib-v0.14.3-dir>
#include "httplib.h"

// ADDRESS: FIRMWAREEXE 0x001f9334
// SYMBOL: _ZN7httplib6detail13write_contentIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_EEbS4_RKSt8functionIFbjjRNS_8DataSinkEEEjjT_RNS_5ErrorE
static void _anchor_001f9334() {}

// ADDRESS: FIRMWAREEXE 0x001f9090
// SYMBOL: _ZN7httplib6detail28write_content_without_lengthIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_EEbS4_RKSt8functionIFbjjRNS_8DataSinkEEERKT_
static void _anchor_001f9090() {}

// ADDRESS: FIRMWAREEXE 0x001fe53c
// SYMBOL: _ZN7httplib6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsS9_
static void _anchor_001fe53c() {}

// ADDRESS: FIRMWAREEXE 0x001f9590
// SYMBOL: _ZN7httplib6detail21write_content_chunkedIZNS_6Server27write_content_with_providerERNS_6StreamERKNS_7RequestERNS_8ResponseERKSsSB_EUlvE_NS0_10compressorEEEbS4_RKSt8functionIFbjjRNS_8DataSinkEEERKT_RT0_RNS_5ErrorE
static void _anchor_001f9590() {}

// ADDRESS: FIRMWAREEXE 0x0020cdac
// SYMBOL: _ZN7httplib6Server7routingERNS_7RequestERNS_8ResponseERNS_6StreamE
static void _anchor_0020cdac() {}

// ADDRESS: FIRMWAREEXE 0x001f713c
// SYMBOL: _ZNSt17_Function_handlerIFPN7httplib9TaskQueueEvEZNS0_6ServerC4EvEUlvE_E9_M_invokeERKSt9_Any_data
static void _anchor_001f713c() {}

// ADDRESS: FIRMWAREEXE 0x001f790c
// SYMBOL: _ZNKSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
static void _anchor_001f790c() {}

// ADDRESS: FIRMWAREEXE 0x001f86a8
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
static void _anchor_001f86a8() {}

// Near-matching (547/548 B, only __LINE__ in assert(keep_alive_max_count > 0): 0xa4d vs 0xba8):
// UNPROMOTED: FIRMWAREEXE 0x0020e05c
// UNPROMOTED_SYMBOL: _ZN7httplib6Server24process_and_close_socketEi
static void _anchor_0020e05c() {}

// Near-matching at inline-unit-growth=30..35 (391/392 B, only __LINE__ in assert(fn): 0x286 vs 0x2d1):
// UNPROMOTED: FIRMWAREEXE 0x001f72d8
// UNPROMOTED_SYMBOL: _ZNSt6thread5_ImplISt12_Bind_simpleIFN7httplib10ThreadPool6workerEvEEE6_M_runEv
static void _anchor_001f72d8() {}

void _httplib_server_w35_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}
