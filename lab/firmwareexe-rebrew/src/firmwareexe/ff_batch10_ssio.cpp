#include <stdint.h>
#include <stddef.h>
#include <assert.h>
#include <string>
#include <vector>
#include <map>
#include <memory>

// This TU is the single class-owned home for the whole
// ssio::message hierarchy (ssio_message.h: message +
// int/double/string/object_message; 43 anchored bodies (26 ssio::
// + 17 std::_Sp_counted_ptr instantiations forced by the
// shared_ptr helpers below; cf. update_server.cpp).
// LIBRARY audit 2026-12-15 re-verified (rebrew test this TU:
// 43/43 byte-match, 17 EXACT + 26 RELOC): 38 toml rows bound
// file= here are FUNCTION (13 EXACT + 25 RELOC); the other 5
// anchored std::_Sp_counted_ptr D1/D0 bodies (int/double/string/
// object @0x16afb0/0x16afac/0x16afa8/0x16afa4/0x16b018) have
// verification-only toml rows (no file=/kind=/symbol=) despite
// matching here -- they are first-party-template instantiations
// for ssio::* types, not toolchain libstdc++ LIBRARY rows
// (those are the sourceless generic std::* LIBRARY rows, cf.
// FileManager.cpp skeleton). Binding the 5 + the 5 match-lib
// libc_nonshared candidates (__libc_csu_init/fini, __stat,
// __fstat, stat64: 5 matched, 1 EXACT + 4 RELOC, 96B, dry-run
// verified) needs a toml-owner `match-lib --apply`/rehome;
// rebrew-functions.toml is outside this lane's writable scope.
// VA-contiguous 0x0016af70-0x0016b754 in firmwareExe .symtab, all
// -O2 -std=gnu++11 (verified flag-homogeneous),
// no other TU defines these ssio:: symbols).
// Consolidation barrier (verified 2026-12-15): renaming to
// sio_message.cpp (original STT_FILE name) needs a rebrew
// source rehome per VA writing rebrew-functions.toml; this
// lane's writable scope excludes that toml, so bodies stay
// put -- no VA moved, no duplicate VA created. A toml-owner
// must run the rehome, then re-run rebrew test --all.
// Lane-15 consolidation planner (tools/cpp_elf_import.py
// consolidate, this run): ssio bodies have no STT_FILE plan
// (header-owned inline TU, websocket.io.cm ssio_message.h --
// no sio_message.cpp STT_FILE in firmwareExe .symtab), and
// whole-file `rebrew test --no-promote` here
// still passes 43/43. Physical rename to a class TU is
// therefore not planner-backed; keep as the sole ssio home.
// Intra-file consolidation 2026-12-15 (this lane): layout pins
// (sizeof/offsetof typedefs) moved from after the last body to
// the hoisted declaration block above the first body (pins emit
// no code; bodies/anchors unchanged, grouped by class as before).
// Consolidation re-verified 2026-12-14 (rebrew 6.154.0, lane-15):
// .symtab audit (thumb VAs 0x0016af71-0x0016b755, even anchors
// 0x0016af70-0x0016b754) confirms all anchors here, no
// duplicates, no sibling TU defines these ssio:: symbols.
// Definitions are grouped by class (message, then each derived
// class with its layout), VA-ordered within each class section
// except deleting destructors: the derived inline getters
// (0x0016af74-0x0016af98) are WEAK emitted from the header ahead
// of the base methods (0x0016b068+), and each D0 sits far from its
// D1/D2, so a single global VA sequence would split every class
// layout from its definitions. The string_message
// destructor must stay inline (out-of-line `inline` definition
// below; a plain out-of-line def shrinks D0 to 18B).
// Layout (ARM32, -O2): vptr +0x00, _flag +0x04; derived _v @+0x08
// proven by get_int/get_double `ldrd [r0,#8]` @0x16af74/0x16af88 and
// get_string/get_map `adds r0,#8` @0x16af90/0x16af94. int64/double
// _v @+0x08 is 8-aligned (ldrd), matching base size 8. Flag values:
// string_message::create stores 2 at +0x04 (movs r2,#2; str r2,[r4,#4]
// @0x16b4dc/@0x16b4e0), so flag_string==2 in stock and pinned below;
// remaining enumerators keep declaration order only (no anchored
// body here reads _flag). Sizes: string_message 12B (create
// allocs 12 @0x16b4d0; 0x16b4f0 allocs 16B Sp_counted_ptr), object_message 32B (map @+0x08, _M_erase on
// [r0,#16] @0x16b742), base 8B, int_message/double_message 16B.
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
    typedef std::vector<ptr> list; // ssio_message.h get_vector return spelling (layout-only alias; no body emits it)

    flag _flag;

    message(flag f) : _flag(f) {}
    virtual ~message();

    virtual bool get_bool() const;
    virtual int64_t get_int() const;
    virtual double get_double() const;
    virtual const std::string &get_string() const;
    virtual const std::shared_ptr<const std::string> &get_binary() const;
    virtual const std::vector<ptr> &get_vector() const;
    virtual std::vector<ptr> &get_vector();
    virtual const std::map<std::string, ptr> &get_map() const;
    virtual std::map<std::string, ptr> &get_map();
};

// Consolidated declaration block (lane-15): every ssio:: class
// in this TU is declared here, before the first body, so bodies
// read top-to-bottom grouped by class with no interleaved
// declarations. Declarations emit no code; bodies, VA anchors
// and their -O2 -std=gnu++11 cflags are unchanged (no VA moved
// between files). Derived classes inherit the complete base
// above; within each class section bodies stay VA-ordered
// except deleting destructors (see TU header).

class int_message : public message {
public:
    int64_t _v; // +0x08 (ldrd [r0,#8] @0x16af74)
    int_message(int64_t v) : message(flag_integer), _v(v) {}
    // noinline on the declaration keeps _M_dispose opaque (12B
    // vptr+4 tail call @0x16afe4, as in stock PolarClient TU where
    // this dtor is external); the out-of-line body below is still
    // 2B D1/D2 + 12B D0. Attribute on the definition alone does
    // not stop devirtualized delete in _M_dispose (verified).
    __attribute__((noinline)) virtual ~int_message();
    virtual int64_t get_int() const;
    virtual double get_double() const;
};

class double_message : public message {
public:
    double _v; // +0x08 (ldrd [r0,#8] @0x16af88)
    double_message(double v) : message(flag_double), _v(v) {}
    __attribute__((noinline)) virtual ~double_message(); // see int_message
    virtual double get_double() const;
};

class string_message : public message {
public:
    std::string _v; // +0x08 (adds r0,#8 @0x16af90)
    string_message(const std::string &v) : message(flag_string), _v(v) {}
    virtual ~string_message();
    virtual const std::string &get_string() const;
    static message::ptr create(const std::string &v);
};

class object_message : public message {
public:
    std::map<std::string, message::ptr> _v; // +0x08 (adds r0,#8 @0x16af94)
    object_message() : message(flag_object) {}
    virtual ~object_message();
    virtual std::map<std::string, message::ptr> &get_map();
    virtual const std::map<std::string, message::ptr> &get_map() const;
};

// Layout pins (ARM32, -O2): base message 8B (vptr+_flag), derived
// sizes per create/alloc evidence in header; _v at +0x08 in each
// derived class (ldrd/adds evidence above). Stock derived vtables
// are 52B each (_ZTVN4ssio11int_messageE et al. @0x3b6430.., sec15
// .rodata, .symtab/.rodata-verified for int_message: hdr{0,_ZTI@0x3b60a8}
// + slots D1@0x16af9d,D0@0x16b00d,get_bool@0x16b129,get_int@0x16af75,
// get_double@0x16af7d,get_string@0x16b0c9,get_binary@0x16b0a9,
// get_vector()@0x16b089/get_vector()const@0x16b069,get_map()const@0x16b169,
// get_map()@0x16b149 -- thumb-tagged words, .symtab VAs even);
// declaration order above emits exactly that order.
// No _ZTVN4ssio7messageE in stock .symtab (.symtab-verified absent;
// base _ZTI @0x3b6090 8B root sec15, derived _ZTI 12B sec15 base
// word = that address, e.g. int _ZTI@0x3b60a8 word2=0x3b6090).
typedef char ssio_assert_message_size[(sizeof(message) == 8) ? 1 : -1];
typedef char ssio_assert_int_size[(sizeof(int_message) == 16) ? 1 : -1];
typedef char ssio_assert_double_size[(sizeof(double_message) == 16) ? 1 : -1];
typedef char ssio_assert_string_size[(sizeof(string_message) == 12) ? 1 : -1];
typedef char ssio_assert_object_size[(sizeof(object_message) == 32) ? 1 : -1];
typedef char ssio_assert_flag[(offsetof(message, _flag) == 4) ? 1 : -1];
typedef char ssio_assert_int_v[(offsetof(int_message, _v) == 8) ? 1 : -1];
typedef char ssio_assert_double_v[(offsetof(double_message, _v) == 8) ? 1 : -1];
typedef char ssio_assert_string_v[(offsetof(string_message, _v) == 8) ? 1 : -1];
typedef char ssio_assert_object_v[(offsetof(object_message, _v) == 8) ? 1 : -1];

// --- message (ssio_message.h) ---
// ADDRESS: FIRMWAREEXE 0x0016af70
// SYMBOL: _ZN4ssio7messageD1Ev
// ADDRESS: FIRMWAREEXE 0x0016aff4
// SYMBOL: _ZN4ssio7messageD0Ev
ssio::message::~message() {}

// ADDRESS: FIRMWAREEXE 0x0016b068
// SYMBOL: _ZN4ssio7message10get_vectorEv
std::vector<ssio::message::ptr> &ssio::message::get_vector() {
#line 87 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::vector<ptr> v;
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016b088
// SYMBOL: _ZNK4ssio7message10get_vectorEv
const std::vector<ssio::message::ptr> &ssio::message::get_vector() const {
#line 79 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::vector<ptr> v;
    return v;
}

// ADDRESS: FIRMWAREEXE 0x0016b0a8
// SYMBOL: _ZNK4ssio7message10get_binaryEv
const std::shared_ptr<const std::string> &ssio::message::get_binary() const {
#line 71 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::shared_ptr<const std::string> p;
    return p;
}

// ADDRESS: FIRMWAREEXE 0x0016b0c8
// SYMBOL: _ZNK4ssio7message10get_stringEv
const std::string &ssio::message::get_string() const {
#line 63 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::string s;
    return s;
}

// ADDRESS: FIRMWAREEXE 0x0016b0e8
// SYMBOL: _ZNK4ssio7message10get_doubleEv
double ssio::message::get_double() const {
#line 57 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    return 0.0;
}

// ADDRESS: FIRMWAREEXE 0x0016b108
// SYMBOL: _ZNK4ssio7message7get_intEv
int64_t ssio::message::get_int() const {
#line 51 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0016b128
// SYMBOL: _ZNK4ssio7message8get_boolEv
bool ssio::message::get_bool() const {
#line 45 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    return false;
}

// ADDRESS: FIRMWAREEXE 0x0016b148
// SYMBOL: _ZN4ssio7message7get_mapEv
std::map<std::string, ssio::message::ptr> &ssio::message::get_map() {
#line 103 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::map<std::string, ptr> m;
    return m;
}

// ADDRESS: FIRMWAREEXE 0x0016b168
// SYMBOL: _ZNK4ssio7message7get_mapEv
const std::map<std::string, ssio::message::ptr> &ssio::message::get_map() const {
#line 95 "/opt/AD4/websocket.io.cm/include/ssio_message.h"
    assert(false);
    static std::map<std::string, ptr> m;
    return m;
}

// --- int_message ---
// (declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x0016af9c
// SYMBOL: _ZN4ssio11int_messageD2Ev
// ADDRESS: FIRMWAREEXE 0x0016b00c
// SYMBOL: _ZN4ssio11int_messageD0Ev
ssio::int_message::~int_message() {}

// ADDRESS: FIRMWAREEXE 0x0016afb0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio11int_messageELN9__gnu_cxx12_Lock_policyE2EED1Ev
// ADDRESS: FIRMWAREEXE 0x0016aff0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio11int_messageELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// ADDRESS: FIRMWAREEXE 0x0016b054
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio11int_messageELN9__gnu_cxx12_Lock_policyE2EED0Ev
// ADDRESS: FIRMWAREEXE 0x0016b060
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio11int_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
// _M_dispose @0x16afe4 unanchored (no toml row): noinline dtor keeps delete opaque.
// noinline dtor declaration keeps delete opaque (vptr+4 tail
// call), matching stock.
std::shared_ptr<ssio::int_message> make_int_message_helper(int64_t v) {
    return std::shared_ptr<int_message>(new int_message(v));
}

// ADDRESS: FIRMWAREEXE 0x0016af74
// SYMBOL: _ZNK4ssio11int_message7get_intEv
int64_t ssio::int_message::get_int() const {
    return _v;
}

// ADDRESS: FIRMWAREEXE 0x0016af7c
// SYMBOL: _ZNK4ssio11int_message10get_doubleEv
double ssio::int_message::get_double() const {
    return static_cast<double>(_v);
}

// --- double_message ---
// (declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x0016afa0
// SYMBOL: _ZN4ssio14double_messageD2Ev
// ADDRESS: FIRMWAREEXE 0x0016b000
// SYMBOL: _ZN4ssio14double_messageD0Ev
ssio::double_message::~double_message() {}

// ADDRESS: FIRMWAREEXE 0x0016afac
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14double_messageELN9__gnu_cxx12_Lock_policyE2EED1Ev
// _M_dispose @0x16afd4 unanchored (no toml row yet).
// ADDRESS: FIRMWAREEXE 0x0016afe0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14double_messageELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// ADDRESS: FIRMWAREEXE 0x0016b040
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14double_messageELN9__gnu_cxx12_Lock_policyE2EED0Ev
// ADDRESS: FIRMWAREEXE 0x0016b04c
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14double_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
std::shared_ptr<ssio::double_message> make_double_message_helper(double v) {
    return std::shared_ptr<double_message>(new double_message(v));
}

// ADDRESS: FIRMWAREEXE 0x0016af88
// SYMBOL: _ZNK4ssio14double_message10get_doubleEv
double ssio::double_message::get_double() const {
    return _v;
}

// --- string_message ---
// (declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x0016b358
// SYMBOL: _ZN4ssio14string_messageD1Ev
// ADDRESS: FIRMWAREEXE 0x0016b460
// SYMBOL: _ZN4ssio14string_messageD0Ev
inline ssio::string_message::~string_message() {}

// ADDRESS: FIRMWAREEXE 0x0016afa8
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14string_messageELN9__gnu_cxx12_Lock_policyE2EED1Ev
// _M_dispose @0x16afc4 (12B stock vptr+4 opaque tail call)
// intentionally unanchored: inline dtor above (required for
// 108B D0) devirtualizes delete here (132B push{r4,lr} body);
// noinline-on-declaration breaks inline D1/D0 emission and
// explicit instantiation before the definition is re-inlined
// by whole-TU IPA (both verified) -- hard candidate for
// firmwareexe-near-miss-and-exact (needs opaque-dtor TU split).
// ADDRESS: FIRMWAREEXE 0x0016afd0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14string_messageELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// ADDRESS: FIRMWAREEXE 0x0016b02c
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14string_messageELN9__gnu_cxx12_Lock_policyE2EED0Ev
// ADDRESS: FIRMWAREEXE 0x0016b038
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14string_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
std::shared_ptr<ssio::string_message> make_string_message_helper(const std::string &v) {
    return std::shared_ptr<string_message>(new string_message(v));
}

// ADDRESS: FIRMWAREEXE 0x0016af90
// SYMBOL: _ZNK4ssio14string_message10get_stringEv
const std::string &ssio::string_message::get_string() const {
    return _v;
}

// ADDRESS: FIRMWAREEXE 0x0016b4cc
// SYMBOL: _ZN4ssio14string_message6createERKSs
ssio::message::ptr ssio::string_message::create(const std::string &v) {
    return message::ptr(new string_message(v));
}

// --- object_message ---
// (declaration hoisted to TU-top decl block)
// ADDRESS: FIRMWAREEXE 0x0016b73c
// SYMBOL: _ZN4ssio14object_messageD1Ev
// ADDRESS: FIRMWAREEXE 0x0016b754
// SYMBOL: _ZN4ssio14object_messageD0Ev
ssio::object_message::~object_message() {}

// ADDRESS: FIRMWAREEXE 0x0016afa4
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14object_messageELN9__gnu_cxx12_Lock_policyE2EED1Ev
// ADDRESS: FIRMWAREEXE 0x0016b018
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14object_messageELN9__gnu_cxx12_Lock_policyE2EED0Ev
// ADDRESS: FIRMWAREEXE 0x0016afb4
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14object_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
// ADDRESS: FIRMWAREEXE 0x0016afc0
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14object_messageELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
// ADDRESS: FIRMWAREEXE 0x0016b024
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14object_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
std::shared_ptr<ssio::object_message> make_object_message_helper() {
    return std::shared_ptr<object_message>(new object_message());
}

// ADDRESS: FIRMWAREEXE 0x0016af94
// SYMBOL: _ZN4ssio14object_message7get_mapEv
std::map<std::string, ssio::message::ptr> &ssio::object_message::get_map() {
    return _v;
}

// ADDRESS: FIRMWAREEXE 0x0016af98
// SYMBOL: _ZNK4ssio14object_message7get_mapEv
const std::map<std::string, ssio::message::ptr> &ssio::object_message::get_map() const {
    return _v;
}

// std::_Sp_counted_ptr<T*> instantiations emitted by the
// shared_ptr<T>(new T) ctors (same pattern stock ssio_message.h
// inlines use). Anchors sit on the ctor bodies that force
// emission of each instantiation's vtable slots. Stock VAs
// (.symtab, W): _M_dispose 12B, _M_get_deleter 4B, _M_destroy
// 8B, D0 12B per derived class (object D0 @0x16b018, D1/D2
// @0x16af94-adjacent D1/D0 anchors added 2026-12-15.)

} // namespace ssio
