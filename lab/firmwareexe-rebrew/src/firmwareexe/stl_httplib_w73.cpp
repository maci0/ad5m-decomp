// Wave 73 stl_httplib_w73.cpp: remaining httplib & std::regex / std::thread / std::default_delete templates
// Winning cflags:
//   -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread -Iinclude --param inline-unit-growth=40
// Verified 4/5 RELOC-NORMALIZED MATCH (1,030 B):
//   - 0x00208070 (622 B, 24 relocs) std::__detail::_Compiler<std::regex_traits<char>>::_M_insert_character_class_matcher<true, false>
//   - 0x001f7008 (308 B, 17 relocs) std::vector<std::thread>::_M_emplace_back_aux<httplib::ThreadPool::worker>
//   - 0x00032b10 (50 B,   3 relocs) std::default_delete<std::vector<std::pair<long, std::vector<std::sub_match<const char*>>>>>::operator().isra.683
//   - 0x00032b44 (50 B,   3 relocs) std::default_delete<std::vector<std::pair<long, std::vector<std::sub_match<string::const_iterator>>>>>::operator().isra.702
// Unmatched:
//   - 0x00032af0 (32 B) httplib::detail::stream_line_reader::append(char).part.105 (34 B emitted: movw/movt r3 vs ldr r3,[pc,#8])

#include "httplib_v0142.h"

#include <memory>
#include <string>
#include <vector>

void _w73_httplib_instantiate() {
    httplib::Server svr;
    svr.Get("/hi", [](const httplib::Request &, httplib::Response &res) {
        res.set_content("Hello World!", 12, "text/plain");
    });
    svr.listen("0.0.0.0", 8080);
}

// Keep std::_Sp_counted_base::_M_release() and std::string::_Rep::_M_dispose.part.*
// outlined at stock thresholds, matching the caller density of the original TU.
struct _W73PadObj {
    int x;
    virtual ~_W73PadObj() {}
};

#define _W73_DEFINE_SP_PAD(N)                                                                 \
    void _w73_pad_sp_##N(std::shared_ptr<_W73PadObj> &a,                                      \
                         std::shared_ptr<_W73PadObj> &b,                                      \
                         std::shared_ptr<_W73PadObj> &c) {                                    \
        { auto t1 = std::make_shared<_W73PadObj>(); a = t1; }                                 \
        { auto t2 = std::make_shared<_W73PadObj>(); b = t2; }                                 \
        { auto t3 = std::make_shared<_W73PadObj>(); c = t3; }                                 \
        a.reset(); b.reset(); c.reset();                                                      \
        { std::shared_ptr<_W73PadObj> t4 = a; b = t4; }                                       \
        { std::shared_ptr<_W73PadObj> t5 = b; c = t5; }                                       \
        { std::shared_ptr<_W73PadObj> t6 = c; a = t6; }                                       \
    }

#define _W73_DEFINE_STR_PAD(N)                                                                \
    void _w73_pad_str_##N(std::string &a, std::string &b, std::string &c, const char *p) {    \
        { std::string t1(p); a = t1; }                                                        \
        { std::string t2(p); b = t2; }                                                        \
        { std::string t3(p); c = t3; }                                                        \
        { std::string t4(p); a += t4; }                                                       \
        { std::string t5(p); b += t5; }                                                       \
        { std::string t6(p); c += t6; }                                                       \
        { std::string t7(a + b); c = t7; }                                                    \
        { std::string t8(b + c); a = t8; }                                                    \
        { std::string t9(c + a); b = t9; }                                                    \
        { std::string t10(p); if (t10 == a) b = c; }                                          \
    }

_W73_DEFINE_SP_PAD(0)
_W73_DEFINE_SP_PAD(1)
_W73_DEFINE_SP_PAD(2)
_W73_DEFINE_SP_PAD(3)

_W73_DEFINE_STR_PAD(0)
_W73_DEFINE_STR_PAD(1)
_W73_DEFINE_STR_PAD(2)
_W73_DEFINE_STR_PAD(3)
_W73_DEFINE_STR_PAD(4)
_W73_DEFINE_STR_PAD(5)
_W73_DEFINE_STR_PAD(6)
_W73_DEFINE_STR_PAD(7)
_W73_DEFINE_STR_PAD(8)
_W73_DEFINE_STR_PAD(9)
_W73_DEFINE_STR_PAD(10)
_W73_DEFINE_STR_PAD(11)
_W73_DEFINE_STR_PAD(12)
_W73_DEFINE_STR_PAD(13)
_W73_DEFINE_STR_PAD(14)
_W73_DEFINE_STR_PAD(15)

// ADDRESS: FIRMWAREEXE 0x00208070
// SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb1ELb0EEEvv
static void _anchor_00208070() {}

// ADDRESS: FIRMWAREEXE 0x001f7008
// SYMBOL: _ZNSt6vectorISt6threadSaIS0_EE19_M_emplace_back_auxIIN7httplib10ThreadPool6workerEEEEvDpOT_
static void _anchor_001f7008() {}

// ADDRESS: FIRMWAREEXE 0x00032b10
// SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIPKcESaIS5_EEESaIS8_EEEclEPSA_.isra.683
static void _anchor_00032b10() {}

// ADDRESS: FIRMWAREEXE 0x00032b44
// SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS8_EEESaISB_EEEclEPSD_.isra.702
static void _anchor_00032b44() {}

// UNPROMOTED: FIRMWAREEXE 0x00032af0
// UNPROMOTED_SYMBOL: _ZN7httplib6detail18stream_line_reader6appendEc.part.105
static void _anchor_00032af0() {}
