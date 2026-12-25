#include <cassert>

void _w37_pad_dummy_01234567890123456789012345678901234567890123456789012345678901234567(int x) {
    assert(x != 0);
}

#include "httplib_v0142_w45.h"

// ADDRESS: FIRMWAREEXE 0x001feed4
// SYMBOL: _ZN7httplib6Server19write_response_coreERNS_6StreamEbRKNS_7RequestERNS_8ResponseEb
static void _anchor_001feed4() {}

// UNPROMOTED: FIRMWAREEXE 0x00032af0
// UNPROMOTED_SYMBOL: _ZN7httplib6detail18stream_line_reader6appendEc.part.105
static void _anchor_00032af0() {}

// ADDRESS: FIRMWAREEXE 0x001fa954
// SYMBOL: _ZN7httplib8Response11set_contentEPKcjRKSs
static void _anchor_001fa954() {}

// UNPROMOTED: FIRMWAREEXE 0x001f7008
// UNPROMOTED_SYMBOL: _ZNSt6vectorISt6threadSaIS0_EE19_M_emplace_back_auxIIN7httplib10ThreadPool6workerEEEEvDpOT_
static void _anchor_001f7008() {}

void _httplib_close_w45_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}

void (httplib::Response::*force_set_content)(const char *, size_t, const std::string &) = &httplib::Response::set_content;
