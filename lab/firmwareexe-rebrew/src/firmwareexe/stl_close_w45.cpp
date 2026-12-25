// Wave 45 stl-close-w45: Group B (std::_Rb_tree<string, pair<const string, shared_ptr<ssio::message>>, ...>)
// Base cflags: -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread

#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <utility>

namespace ssio {
class message;
}

typedef std::map<std::string, std::shared_ptr<ssio::message>> MsgMap;
typedef std::_Rb_tree<
    std::string,
    std::pair<const std::string, std::shared_ptr<ssio::message>>,
    std::_Select1st<std::pair<const std::string, std::shared_ptr<ssio::message>>>,
    std::less<std::string>,
    std::allocator<std::pair<const std::string, std::shared_ptr<ssio::message>>>>
    MsgTree;

// Context helper so GCC 4.9.4 -O2 -pthread outlines std::string::_Rep::_M_dispose into .part.*
void _w45_force_str_dispose(std::string &a, const std::string &b) {
    a = a + b;
}

// --- 5. _M_insert_unique<pair<const char*, shared_ptr<ssio::message>>> ---
template std::pair<MsgTree::iterator, bool>
MsgTree::_M_insert_unique<std::pair<const char *, std::shared_ptr<ssio::message>>>(
    std::pair<const char *, std::shared_ptr<ssio::message>> &&);
// ADDRESS: FIRMWAREEXE 0x0016bd40
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE16_M_insert_uniqueIS0_IPKcS5_EEES0_ISt17_Rb_tree_iteratorIS6_EbEOT_
static void _anchor_0016bd40() {}

// --- 6. _M_insert_<pair<const char*, shared_ptr<ssio::message>>> ---
// UNPROMOTED: FIRMWAREEXE 0x0016bc88
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE10_M_insert_IS0_IPKcS5_EEESt17_Rb_tree_iteratorIS6_EPSt18_Rb_tree_node_baseSK_OT_
static void _anchor_0016bc88() {}

// --- 7. _M_erase ---
template void MsgTree::_M_erase(MsgTree::_Link_type);
// ADDRESS: FIRMWAREEXE 0x0016b66c
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE8_M_eraseEPSt13_Rb_tree_nodeIS6_E
static void _anchor_0016b66c() {}

// --- 8. _M_emplace_hint_unique<const piecewise_construct_t&, tuple<string&&>, tuple<>> ---
template MsgTree::iterator
MsgTree::_M_emplace_hint_unique<
    const std::piecewise_construct_t &,
    std::tuple<std::string &&>,
    std::tuple<>>(
    MsgTree::const_iterator,
    const std::piecewise_construct_t &,
    std::tuple<std::string &&> &&,
    std::tuple<> &&);
// UNPROMOTED: FIRMWAREEXE 0x0016ba1c
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE22_M_emplace_hint_uniqueIJRKSt21piecewise_construct_tSt5tupleIJOSsEESH_IJEEEEESt17_Rb_tree_iteratorIS6_ESt23_Rb_tree_const_iteratorIS6_EDpOT_
static void _anchor_0016ba1c() {}
