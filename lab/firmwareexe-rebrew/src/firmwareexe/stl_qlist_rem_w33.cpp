// Wave 33 stl-qlist-rem-w33
// Cflags: -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -std=gnu++11 -ffunction-sections -DQT_NO_EXCEPTIONS -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore

#include <cstdint>
#include <deque>
#include <fstream>
#include <map>
#include <memory>
#include <stack>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
#include <QList>
#include <QPair>
#include <QString>

// --- Minimal domain types matching firmwareExe layouts ---

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};
} // namespace WIFINAMESPACE

struct thumbnailMgr {
    QString s0;
    QString s1;
    QString s2;
    QString s3;
};

namespace ssio {
class message {
public:
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2,
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };

    typedef std::shared_ptr<message> ptr;
    typedef std::vector<ptr> list;

    flag _flag;

    message(flag f) : _flag(f) {}
    virtual ~message();
};
} // namespace ssio

namespace Json {
class Value;
class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };
};
} // namespace Json

// --- 1-3. QList::free(QListData::Data*) [clone .isra.*] ---

// ADDRESS: FIRMWAREEXE 0x000d3824
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE4freeEPN9QListData4DataE.isra.17
static void _anchor_000d3824() {}

// ADDRESS: FIRMWAREEXE 0x0003d258
// SYMBOL: _ZN5QListI5QPairISsiEE4freeEPN9QListData4DataE.isra.21
static void _anchor_0003d258() {}

// ADDRESS: FIRMWAREEXE 0x001b0a9c
// SYMBOL: _ZN5QListI12thumbnailMgrE4freeEPN9QListData4DataE.isra.25
static void _anchor_001b0a9c() {}

void _w33_emit_qlist_wifi(QList<WIFINAMESPACE::wifi_ap_t> &l, QList<WIFINAMESPACE::wifi_ap_t> &l2,
                          const WIFINAMESPACE::wifi_ap_t &ap) {
    l.append(ap);
    l2.clear();
    QList<WIFINAMESPACE::wifi_ap_t> tmp(l);
    tmp.append(ap);
}

void _w33_emit_qlist_pair_str_int(QList<QPair<std::string, int> > &l, QList<QPair<std::string, int> > &l2,
                                  const QPair<std::string, int> &p) {
    l.append(p);
    l2.clear();
    QList<QPair<std::string, int> > tmp(l);
    tmp.append(p);
}

void _w33_emit_qlist_thumbnail(QList<thumbnailMgr> &l, QList<thumbnailMgr> &l2,
                               const thumbnailMgr &t) {
    l.append(t);
    l2.clear();
    QList<thumbnailMgr> tmp(l);
    tmp.append(t);
}

// --- 4-7. std::_Rb_tree<std::string, std::pair<const std::string, std::shared_ptr<ssio::message>>, ...> ---

typedef std::map<std::string, std::shared_ptr<ssio::message>> ssio_map_t;
typedef std::_Rb_tree<
    std::string,
    std::pair<const std::string, std::shared_ptr<ssio::message>>,
    std::_Select1st<std::pair<const std::string, std::shared_ptr<ssio::message>>>,
    std::less<std::string>,
    std::allocator<std::pair<const std::string, std::shared_ptr<ssio::message>>>> ssio_tree_t;

// UNPROMOTED: FIRMWAREEXE 0x0016bd40
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE16_M_insert_uniqueIS0_IPKcS5_EEES0_ISt17_Rb_tree_iteratorIS6_EbEOT_
static void _anchor_0016bd40() {}

// UNPROMOTED: FIRMWAREEXE 0x0016bc88
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE10_M_insert_IS0_IPKcS5_EEESt17_Rb_tree_iteratorIS6_EPSt18_Rb_tree_node_baseSK_OT_
static void _anchor_0016bc88() {}

// UNPROMOTED: FIRMWAREEXE 0x0016b66c
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE8_M_eraseEPSt13_Rb_tree_nodeIS6_E
static void _anchor_0016b66c() {}

// UNPROMOTED: FIRMWAREEXE 0x0016ba1c
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE22_M_emplace_hint_uniqueIJRKSt21piecewise_construct_tSt5tupleIJOSsEESH_IJEEEEESt17_Rb_tree_iteratorIS6_ESt23_Rb_tree_const_iteratorIS6_EDpOT_
static void _anchor_0016ba1c() {}

void _w33_emit_ssio_map(ssio_map_t &m, const char *k, const std::shared_ptr<ssio::message> &v, std::string &&ks) {
    m.insert(std::make_pair(k, v));
    m[std::move(ks)] = v;
    ssio_map_t tmp(m);
    tmp.clear();
}

// --- 8-10. std::deque<Json::Reader::ErrorInfo>::_M_destroy_data_aux [clone .isra.*] ---

// UNPROMOTED: FIRMWAREEXE 0x000ec258
// UNPROMOTED_SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.26
static void _anchor_000ec258() {}

// UNPROMOTED: FIRMWAREEXE 0x001b0b40
// UNPROMOTED_SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.199
static void _anchor_001b0b40() {}

// UNPROMOTED: FIRMWAREEXE 0x0003d2e8
// UNPROMOTED_SYMBOL: _ZNSt5dequeIN4Json6Reader9ErrorInfoESaIS2_EE19_M_destroy_data_auxESt15_Deque_iteratorIS2_RS2_PS2_ES8_.isra.106
static void _anchor_0003d2e8() {}

void _w33_emit_deque_errorinfo(std::deque<Json::Reader::ErrorInfo> &d,
                               const Json::Reader::ErrorInfo &ei) {
    d.push_back(ei);
    std::deque<Json::Reader::ErrorInfo> tmp;
    tmp.push_back(ei);
    d.clear();
}

// --- 11-12. std::basic_fstream<char>::close() [clone .part.*] ---

// ADDRESS: FIRMWAREEXE 0x000aa4c4
// SYMBOL: _Z23_w33_fstream_close_partPSt13basic_fstreamIcSt11char_traitsIcEE
static void _anchor_000aa4c4() {}

// ADDRESS: FIRMWAREEXE 0x000ec244
// SYMBOL: _Z23_w33_fstream_close_partPSt13basic_fstreamIcSt11char_traitsIcEE
static void _anchor_000ec244() {}

void _w33_emit_fstream_close(std::fstream &fs) {
    fs.close();
}

// Cold split tail emitted by GCC 4.9.4 -O2 partial inlining of std::basic_fstream<char>::close()
void _w33_fstream_close_part(std::fstream *self) {
    self->setstate(std::ios_base::failbit);
}
