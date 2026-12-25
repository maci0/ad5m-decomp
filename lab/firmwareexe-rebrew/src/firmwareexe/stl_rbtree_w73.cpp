// Wave 73 stl_rbtree_w73.cpp: std::_Rb_tree<string, pair<const string, shared_ptr<ssio::message>>, ...>
// Winning cflags:
//   -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread --param inline-unit-growth=10 --param large-unit-insns=10
// Verified 1/2 RELOC-NORMALIZED MATCH (182 B):
//   - 0x0016bc88 (182 B, 13 relocs) _M_insert_<pair<const char*, shared_ptr<ssio::message>>>
// Unmatched:
//   - 0x0016ba1c (472 B) _M_emplace_hint_unique<const piecewise_construct_t&, tuple<string&&>, tuple<>>
//     (exact 472/472 B, 13/13 identical call sequence; prologue register swap r5/r6 vs r6/r8)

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
void _w73_force_str_dispose(std::string &a, const std::string &b) {
    a = a + b;
}

template std::pair<MsgTree::iterator, bool>
MsgTree::_M_insert_unique<std::pair<const char *, std::shared_ptr<ssio::message>>>(
    std::pair<const char *, std::shared_ptr<ssio::message>> &&);

template MsgTree::iterator
MsgTree::_M_insert_<std::pair<const char *, std::shared_ptr<ssio::message>>>(
    std::_Rb_tree_node_base *,
    std::_Rb_tree_node_base *,
    std::pair<const char *, std::shared_ptr<ssio::message>> &&);

template MsgTree::iterator
MsgTree::_M_emplace_hint_unique<
    const std::piecewise_construct_t &,
    std::tuple<std::string &&>,
    std::tuple<>>(
    MsgTree::const_iterator,
    const std::piecewise_construct_t &,
    std::tuple<std::string &&> &&,
    std::tuple<> &&);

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

_W73_DEFINE_STR_PAD(0)
_W73_DEFINE_STR_PAD(1)
_W73_DEFINE_STR_PAD(2)
_W73_DEFINE_STR_PAD(3)
_W73_DEFINE_STR_PAD(4)
_W73_DEFINE_STR_PAD(5)

// ADDRESS: FIRMWAREEXE 0x0016bc88
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE10_M_insert_IS0_IPKcS5_EEESt17_Rb_tree_iteratorIS6_EPSt18_Rb_tree_node_baseSK_OT_
static void _anchor_0016bc88() {}

// UNPROMOTED: FIRMWAREEXE 0x0016ba1c
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE22_M_emplace_hint_uniqueIJRKSt21piecewise_construct_tSt5tupleIJOSsEESH_IJEEEEESt17_Rb_tree_iteratorIS6_ESt23_Rb_tree_const_iteratorIS6_EDpOT_
static void _anchor_0016ba1c() {}
