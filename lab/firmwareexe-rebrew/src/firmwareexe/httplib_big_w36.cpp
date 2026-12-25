// Wave 36 httplib-big-w36
// Real cpp-httplib 0.14.3 Server TU for GCC 4.9.4 inlining.
// httplib.h (yhirose/cpp-httplib v0.14.3) is vendored at include/httplib.h;
// pass -Iinclude in cflags.
// Verified cflags:
//   -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16
//   -mthumb -mtls-dialect=gnu -O2 -pthread --param inline-unit-growth=40
//   -Iinclude
#include "httplib.h"

// RELOC-NORMALIZED MATCH: 1796/1796 bytes (104 relocations) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001fbaf4
// SYMBOL: _ZNK7httplib6Server17read_content_coreERNS_6StreamERNS_7RequestERNS_8ResponseESt8functionIFbPKcjEES7_IFbRKNS_17MultipartFormDataEEESB_
static void _anchor_001fbaf4() {}

// Exact size 2456/2456 B at inline-unit-growth=40; only 4 non-reloc bytes differ:
//   [396..397]: .LANCHOR0 offset 0x148 (328) vs 0xe8 (232)
//   [2306..2307]: __LINE__ in assert(res.status != -1): 0x16d7 (5847) vs 0x1739 (5945)
// UNPROMOTED: FIRMWAREEXE 0x001feed4
// UNPROMOTED_SYMBOL: _ZN7httplib6Server19write_response_coreERNS_6StreamEbRKNS_7RequestERNS_8ResponseEb
static void _anchor_001feed4() {}

// Exact size 3140/3140 B at inline-unit-growth=40; only 2 non-reloc bytes differ:
//   [1806..1807]: .LANCHOR0 offset 0x148 (328) vs 0xe8 (232)
// UNPROMOTED: FIRMWAREEXE 0x0020d418
// UNPROMOTED_SYMBOL: _ZN7httplib6Server15process_requestERNS_6StreamEbRbRKSt8functionIFvRNS_7RequestEEE
static void _anchor_0020d418() {}

// Near-sized: 3452/3500 B at inline-unit-growth=36 (3904 B at inline-unit-growth=37..40)
// UNPROMOTED: FIRMWAREEXE 0x0020e280
// UNPROMOTED_SYMBOL: _ZN7httplib6detail23MultipartFormDataParser5parseEPKcjRKSt8functionIFbS3_jEERKS4_IFbRKNS_17MultipartFormDataEEE
static void _anchor_0020e280() {}

// RELOC-NORMALIZED MATCH: 660/660 bytes (44 relocations) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001f61c8
// SYMBOL: _ZNSt17_Function_handlerIFbPKcjEZN7httplib6detail21write_content_chunkedIZNS3_6Server27write_content_with_providerERNS3_6StreamERKNS3_7RequestERNS3_8ResponseERKSsSF_EUlvE_NS4_10compressorEEEbS8_RKSt8functionIFbjjRNS3_8DataSinkEEERKT_RT0_RNS3_5ErrorEEUlS1_jE_E9_M_invokeERKSt9_Any_dataS1_j
static void _anchor_001f61c8() {}

// RELOC-NORMALIZED MATCH: 974/974 bytes (91 relocations) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001f5570
// SYMBOL: _ZNSt17_Function_handlerIFvvEZN7httplib6detail21write_content_chunkedIZNS1_6Server27write_content_with_providerERNS1_6StreamERKNS1_7RequestERNS1_8ResponseERKSsSD_EUlvE_NS2_10compressorEEEbS6_RKSt8functionIFbjjRNS1_8DataSinkEEERKT_RT0_RNS1_5ErrorEEUlvE2_E9_M_invokeERKSt9_Any_data
static void _anchor_001f5570() {}

// Near-match: 34/32 B at inline-unit-growth=40 (__LINE__ in __assert_fail: 0x9f8/2552 vs 0xa53/2643)
// UNPROMOTED: FIRMWAREEXE 0x00032af0
// UNPROMOTED_SYMBOL: _ZN7httplib6detail18stream_line_reader6appendEc.part.53
static void _anchor_00032af0() {}

// RELOC-NORMALIZED MATCH: 66/66 bytes (1 relocation) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001e8440
// SYMBOL: _ZNK7httplib6Server16dispatch_requestERNS_7RequestERNS_8ResponseERKSt6vectorISt4pairISt10unique_ptrINS_6detail11MatcherBaseESt14default_deleteIS9_EESt8functionIFvRKS1_S4_EEESaISI_EE.isra.130
static void _anchor_001e8440() {}

// RELOC-NORMALIZED MATCH: 78/78 bytes (1 relocation) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001e7a88
// SYMBOL: _ZNK7httplib6Server35dispatch_request_for_content_readerERNS_7RequestERNS_8ResponseENS_13ContentReaderERKSt6vectorISt4pairISt10unique_ptrINS_6detail11MatcherBaseESt14default_deleteISA_EESt8functionIFvRKS1_S4_RKS5_EEESaISL_EE.isra.134
static void _anchor_001e7a88() {}

// RELOC-NORMALIZED MATCH: 98/98 bytes (2 relocations) at inline-unit-growth=40
// ADDRESS: FIRMWAREEXE 0x001e7db8
// SYMBOL: _ZNK7httplib6detail2ciclERKSsS3_.isra.239
static void _anchor_001e7db8() {}

void _httplib_big_w36_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}
