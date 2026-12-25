// TU layout: AlibabaCloud::OSS::Json (jsoncpp) TU, -O0 -std=gnu++11
// -fno-exceptions -fPIC (15 rows; 1 EXACT, 14 RELOC; 14 anchored
// RELOC + 1 unanchored EXACT instantiation). Verified in
// firmwareExe .symtab (nm -S): Anchored VAs are weak/indirect
// instantiations scattered across 0x00339ac8..0x00347f94 (not one
// contiguous FILE block; original OSS copy is the single symtab
// FILE jsoncpp.cpp, locals 0x00333d38..0x00341cac -- see below), so
// this file is the -fPIC fragment of that TU only. Fragment note:
// original OSS copy is the single symtab FILE jsoncpp.cpp
// (0x00333d38..0x00341cac locals); this batch file holds only the
// -fPIC subset (siblings lib_batch7/8_oss_jsoncpp.cpp are non-PIC
// twins, VAs interleave) -- merging across PIC boundary needs
// `rebrew source rehome` (toml and siblings not in writable scope),
// not a plain move. Anchored
// definitions VA-ordered: ValueIteratorBase::isEqual 0x00339ac8,
// Value::CZString::swap 0x0033a3c0, Value::setComment(string)
// 0x0033d728, Writer::~Writer 0x0033ea34, StreamWriter::~StreamWriter
// 0x0034126c, StreamWriter::Factory::~Factory 0x003412c0/0x003412f4,
// CharReader::~CharReader 0x00341d10, CharReader::CharReader
// 0x00341f98, CharReader::Factory::Factory 0x003420a4, Writer::Writer
// 0x0034216c, StreamWriter::Factory::Factory 0x00342198, PathArgument
// ctors 0x00346a88/0x00347f94; _Rb_tree_iterator::operator==
// 0x00342a18 is the unanchored EXACT row (explicit instantiation
// below, no ADDRESS anchor). Unanchored Value/CZString ctor bodies (no
// ADDRESS rows; tracked in lib_batch8_oss_jsoncpp.cpp) stay between
// CZString::swap and setComment. Flag boundary: siblings
// lib_batch7/8_oss_jsoncpp.cpp carry the same flags minus -fPIC and
// their VAs interleave (e.g. CharReader::~CharReader twins
// 0x00341d10 here vs 0x00341d44 in lib_batch7); merging across that
// boundary needs `rebrew source rehome`, not a plain move.
// LIBRARY attribution re-verified 2026-12-14: all 15 rows bound
// LIBRARY (14 anchored RELOC + 1 unanchored EXACT _Rb_tree_iterator),
// no FUNCTION mis-tag; merge blocked as above.
// Live recheck 2026-12-14 (rebrew 6.154.0, --dry-run): rehome to
// self errors "does not define ...ValueIteratorBase::isEqual";
// 14 anchors strictly VA-ordered 0x00339ac8..0x00347f94, uniform
// -O0 -std=gnu++11 -fno-exceptions -fPIC. No body move; PIC
// boundary with lib_batch7/8 twins stands.
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run --source-dir
// this TU at the stored -O0 -fno-exceptions -fPIC flags): 44 matched
// (5 EXACT + 39 RELOC, 1784B), every one already LIBRARY-bound in
// rebrew-functions.toml -- no new row to record, LIBRARY attribution
// confirmed, no FUNCTION mis-tag. Probe only; `rebrew test` above
// (15 rows: 1 EXACT + 14 RELOC) remains the per-TU verdict.
// LIBRARY audit 2026-12-15 (lane-9, rebrew 6.154.0, --dry-run):
// reproduced 44 (5 EXACT + 39 RELOC, 1784B), all LIBRARY-bound; no
// new row. Per-file test (--no-promote) still 1 EXACT + 14 RELOC.
// Consolidation recheck 2026-12-15 (lane-9, rebrew 6.154.0):
// planner jsoncpp.cpp (OSS copy) 1006 matched, 15 bound here,
// all -O0, 0 conflicts; this file is only the -fPIC fragment
// (-O0 -gnu++11 -fno-exceptions -fPIC) of single STT_FILE
// jsoncpp.cpp. Non-PIC siblings lib_batch7/8 interleave VAs;
// merging across PIC boundary needs rehome-per-VA (toml +
// siblings outside writable scope), never plain move. In-file
// grouping already class-owned VA-ordered (Value cluster,
// Writer/Stream/CharReader/Builders/PathArgument banners);
// 14 anchors 0x339ac8..0x347f94, 1 EXACT + 14 RELOC, zero asm.
// Consolidation recheck 2026-12-15 (lane-9b, rebrew 6.154.0):
// live self-rehome probes still error "does not define
// ...ValueIteratorBase::isEqual"; non-PIC lib_batch7/8 siblings
// + toml outside writable scope, PIC boundary must not merge.
// Already -fPIC fragment of OSS jsoncpp.cpp, VA-ordered;
// 14 anchors, 1 EXACT + 14 RELOC, zero asm. No VA/body moved.

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <ostream>
#include <map>
#include <deque>
#include <utility>

namespace AlibabaCloud {
namespace OSS {
namespace Json {

typedef int Int;
typedef unsigned int UInt;
typedef int64_t Int64;
typedef uint64_t UInt64;
typedef Int64 LargestInt;
typedef UInt64 LargestUInt;
typedef unsigned int ArrayIndex;

enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

enum CommentPlacement {
    commentBefore = 0,
    commentAfterOnSameLine,
    commentAfter,
    numberOfCommentPlacement
};

class StaticString {
public:
    const char *c_str() const { return c_str_; }
private:
    const char *c_str_;
};

class Value {
public:
    class CZString {
    public:
        enum DuplicationPolicy { noDuplication = 0, duplicate, duplicateOnCopy };
        CZString(ArrayIndex index);
        void swap(CZString &other);
        const char *cstr_;
        union {
            ArrayIndex index_;
            struct {
                unsigned policy_ : 2;
                unsigned length_ : 30;
            } storage_;
        };
    };

    typedef std::map<CZString, Value> ObjectValues;

    // Canonical jsoncpp CommentInfo (jsoncpp.cpp Value::CommentInfo,
    // lib_batch8_oss_jsoncpp.cpp Value::CommentInfo): char* comment_
    // at +0x00. Declared here (was void* comments_) so this TU names
    // the same type as its siblings; member offset +0x0c unchanged.
    // Full member set per .symtab: CommentInfo() @0x0033a165,
    // ~CommentInfo() @0x0033a181 (releaseStringValue, not free()
    // as in Json:: twin), setComment @0x0033a1a9. Bodies live in
    // lib_batch8_oss_jsoncpp.cpp; declarations only here keep this
    // TU's codegen unchanged (no CommentInfo use in this TU).
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
        void setComment(const char *text, unsigned int length);
    };

    union ValueHolder {
        LargestInt int_;
        LargestUInt uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    };

    Value(Int value);
    Value(UInt value);
    Value(Int64 value);
    Value(UInt64 value);
    Value(double value);
    Value(const StaticString &value);
    Value(bool value);
    Value(const Value &other);

    void initBasic(ValueType type, bool allocated = false);
    void dupPayload(const Value &other);
    void releasePayload();
    void dupMeta(const Value &other);
    void copyPayload(const Value &other);
    void swapPayload(Value &other);

    // Stock static members (.symtab sec15 .rodata GLOBAL unless
    // noted): minInt @0x6228a0 4B, maxInt @0x6228a4 4B, maxUInt
    // @0x6228a8 4B, minInt64 @0x6228b0 8B, maxInt64 @0x6228b8 8B,
    // maxUInt64 @0x6228c0 8B, minLargestInt @0x6228c8 8B,
    // maxLargestInt @0x6228d0 8B, maxLargestUInt @0x6228d8 8B;
    // null @0x6a73c8 4B and nullRef @0x6a73cc 4B in sec26 .bss,
    // both bound to nullSingleton() (reference type, jsoncpp
    // upstream: static const Value& null/nullRef; 4B ref slot).
    // No OSS-scope defaultRealPrecision exists. Was undeclared here.
    static const Value &nullSingleton();
    static const int minInt;
    static const int maxInt;
    static const unsigned int maxUInt;
    static const Int64 minInt64;
    static const Int64 maxInt64;
    static const UInt64 maxUInt64;
    static const LargestInt minLargestInt;
    static const LargestInt maxLargestInt;
    static const LargestUInt maxLargestUInt;
    static const Value &null;
    static const Value &nullRef;

    bool operator<(const Value &other) const;
    bool operator<=(const Value &other) const;
    bool operator>=(const Value &other) const;
    bool operator>(const Value &other) const;
    bool operator==(const Value &other) const;
    bool operator!=(const Value &other) const;

    bool isNull() const;
    operator bool() const;
    ArrayIndex size() const;
    bool isValidIndex(ArrayIndex index) const;

    Value &operator=(const Value &other);
    Value &operator[](ArrayIndex index);
    Value &operator[](const char *key);
    Value &operator[](const std::string &key);
    Value &operator[](const StaticString &key);
    Value &resolveReference(const char *key);
    Value &resolveReference(const char *key, const char *end);
    Value &append(const Value &value);

    const Value *find(const char *begin, const char *end) const;
    bool isMember(const char *key) const;
    bool isMember(const char *begin, const char *end) const;
    bool removeMember(const char *key, Value *removed);
    bool removeMember(const char *begin, const char *end, Value *removed);

    void setComment(const char *comment, size_t len, CommentPlacement placement);
    void setComment(const char *comment, CommentPlacement placement);
    void setComment(const std::string &comment, CommentPlacement placement);

    ValueHolder value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c (was void*; same 4B offset)
    ptrdiff_t start_;
    ptrdiff_t limit_;
};

Value::CZString::CZString(ArrayIndex index) : cstr_(0), index_(index) {}

// Stock .rodata values read from firmwareExe sec15 (see Value
// decls above): minInt INT_MIN, maxInt INT_MAX, maxUInt UINT_MAX,
// minInt64/minLargestInt INT64_MIN, maxInt64/maxLargestInt
// INT64_MAX, maxUInt64/maxLargestUInt UINT64_MAX. null/nullRef
// are 4B .bss reference slots (const Value&) bound to
// nullSingleton() (body in lib_batch8_oss_jsoncpp.cpp, UND here
// like sibling TUs).
const int AlibabaCloud::OSS::Json::Value::minInt = -2147483647 - 1;
const int AlibabaCloud::OSS::Json::Value::maxInt = 2147483647;
const unsigned int AlibabaCloud::OSS::Json::Value::maxUInt = 4294967295u;
const AlibabaCloud::OSS::Json::Int64 AlibabaCloud::OSS::Json::Value::minInt64 = -9223372036854775807LL - 1;
const AlibabaCloud::OSS::Json::Int64 AlibabaCloud::OSS::Json::Value::maxInt64 = 9223372036854775807LL;
const AlibabaCloud::OSS::Json::UInt64 AlibabaCloud::OSS::Json::Value::maxUInt64 = 18446744073709551615ULL;
const AlibabaCloud::OSS::Json::LargestInt AlibabaCloud::OSS::Json::Value::minLargestInt = -9223372036854775807LL - 1;
const AlibabaCloud::OSS::Json::LargestInt AlibabaCloud::OSS::Json::Value::maxLargestInt = 9223372036854775807LL;
const AlibabaCloud::OSS::Json::LargestUInt AlibabaCloud::OSS::Json::Value::maxLargestUInt = 18446744073709551615ULL;
const AlibabaCloud::OSS::Json::Value &AlibabaCloud::OSS::Json::Value::null = AlibabaCloud::OSS::Json::Value::nullSingleton();
const AlibabaCloud::OSS::Json::Value &AlibabaCloud::OSS::Json::Value::nullRef = AlibabaCloud::OSS::Json::Value::nullSingleton();

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;
    bool isEqual(const ValueIteratorBase &other) const;
protected:
    ObjectIterator current_;
    bool isNull_;
};

// ADDRESS: FIRMWAREEXE 0x00339ac8
// SYMBOL: _ZNK12AlibabaCloud3OSS4Json17ValueIteratorBase7isEqualERKS2_
bool AlibabaCloud::OSS::Json::ValueIteratorBase::isEqual(const ValueIteratorBase &other) const {
    if (isNull_) {
        return other.isNull_;
    }
    return current_ == other.current_;
}

// ADDRESS: FIRMWAREEXE 0x0033a3c0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value8CZString4swapERS3_
void AlibabaCloud::OSS::Json::Value::CZString::swap(CZString &other) {
    std::swap(cstr_, other.cstr_);
    std::swap(index_, other.index_);
}

// Unanchored Value helpers (no ADDRESS rows; tracked in
// lib_batch8_oss_jsoncpp.cpp): grouped with their anchored
// Value::setComment neighbours in VA order (ctors/value helpers
// 0x0033a6c8.., operator[] 0x0033cab4, setComment 0x0033d704 in
// the original OSS jsoncpp.cpp FILE) instead of sitting bare
// between CZString::swap and setComment. No body moved across
// the -fPIC boundary; only the class grouping is made explicit.
Value::Value(Int value) {
    initBasic(intValue);
    value_.int_ = value;
}

Value::Value(UInt value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

Value::Value(Int64 value) {
    initBasic(intValue);
    value_.int_ = value;
}

Value::Value(UInt64 value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

Value::Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
}

Value::Value(const StaticString &value) {
    initBasic(stringValue);
    value_.string_ = const_cast<char *>(value.c_str());
}

Value::Value(bool value) {
    initBasic(booleanValue);
    value_.bool_ = value;
}

bool Value::operator<=(const Value &other) const {
    return !(other < *this);
}

bool Value::operator>=(const Value &other) const {
    return !(*this < other);
}

bool Value::operator!=(const Value &other) const {
    return !(*this == other);
}

Value::operator bool() const {
    return !isNull();
}

bool Value::isValidIndex(ArrayIndex index) const {
    return index < size();
}

Value &Value::operator[](const char *key) {
    return resolveReference(key, key + strlen(key));
}

Value &Value::operator[](const StaticString &key) {
    return resolveReference(key.c_str());
}

bool Value::removeMember(const char *key, Value *removed) {
    return removeMember(key, key + strlen(key), removed);
}

bool Value::isMember(const char *key) const {
    return isMember(key, key + strlen(key));
}

void Value::setComment(const char *comment, CommentPlacement placement) {
    setComment(comment, strlen(comment), placement);
}

// ADDRESS: FIRMWAREEXE 0x0033d728
// SYMBOL: _ZN12AlibabaCloud3OSS4Json5Value10setCommentERKSsNS1_16CommentPlacementE
void AlibabaCloud::OSS::Json::Value::setComment(const std::string &comment, CommentPlacement placement) {
    setComment(comment.c_str(), comment.length(), placement);
}

// ============================================================
// Writer / StreamWriter / CharReader / *Builder / PathArgument
// (-fPIC fragment; VA-ascending anchored bodies, builders and
// PathArgument grouped with their Factory bases)
// ============================================================

class Writer {
public:
    Writer();
    // Binary _ZTVN12AlibabaCloud3OSS4Json6WriterE (0x69de68, 20B): NULL,
    // NULL, pure (pure dtor + write); FastWriter/StyledWriter ZTV slot 2
    // == write(const Value &). Pure dtor still defined below.
    // write returns std::string by value (.symtab
    // _ZN12AlibabaCloud3OSS4Json10FastWriter5writeERKNS1_5ValueE
    // @0x33eb1c: r0=sret, r1=this, r2=value). Was void, conflicting
    // with lib_batch7_jsoncpp.cpp std::string decl.
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

// ADDRESS: FIRMWAREEXE 0x0033ea34
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6WriterD1Ev
AlibabaCloud::OSS::Json::Writer::~Writer() {}

class StreamWriter {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory() = 0;
        // Binary _ZTV...12StreamWriter7FactoryE (0x69deb0, 20B): NULL, NULL,
        // pure; StreamWriterBuilder ZTV slot 2 == newStreamWriter().
        virtual StreamWriter *newStreamWriter() const = 0;
    };
    StreamWriter();
    virtual ~StreamWriter() = 0;
    // Binary _ZTV...12StreamWriterE (0x69de98, 20B): NULL, NULL, pure;
    // BuiltStyledStreamWriter ZTV slot 2 == write(const Value &, std::ostream *).
    virtual void write(const Value &value, std::ostream *out) = 0;
    // Canonical member per lib_batch8_oss_jsoncpp.cpp (was missing
    // here, sizeof was vptr-only): StreamWriterC1 @0x34123c stores
    // vptr@+0x00 then 0 at +0x04. Declared-only in this TU (no
    // StreamWriter ctor body here; dtor below touches no member),
    // so -fPIC codegen is unchanged.
    std::ostream *sout_; // +0x04
};

// ADDRESS: FIRMWAREEXE 0x0034126c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriterD1Ev
AlibabaCloud::OSS::Json::StreamWriter::~StreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x003412c0
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriter7FactoryD1Ev
// ADDRESS: FIRMWAREEXE 0x003412f4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriter7FactoryD0Ev
AlibabaCloud::OSS::Json::StreamWriter::Factory::~Factory() {}

class CharReader {
public:
    class Factory {
    public:
        Factory();
        virtual ~Factory() = 0;
        // Binary _ZTVN12AlibabaCloud3OSS4Json10CharReader7FactoryE (0x69df68,
        // 20B .data.rel.ro): slots NULL, NULL, __cxa_pure_virtual; derived
        // CharReaderBuilder ZTV slot 2 == newCharReader() const.
        virtual CharReader *newCharReader() const = 0;
    };
    CharReader();
    // Pure decl; out-of-line def below is __attribute__((weak)):
    // stock D1/D0/D2 + _ZTV/_ZTI are WEAK (.symtab _ZTV 0x69df50 /
    // _ZTI 0x69df8c, TI word1 in ZTV dump; 0x69df74 has no symbol)
    // despite pure slot content.
    virtual ~CharReader() = 0;
    // Binary _ZTV...10CharReaderE (0x69df50, 20B): NULL, NULL, pure virtual;
    // OurCharReader ZTV slot 2 == parse(const char *, const char *,
    // Value *, std::string *).
    virtual bool parse(const char *beginDoc, const char *endDoc,
                       Value *root, std::string *errorInfo) = 0;
};

// ADDRESS: FIRMWAREEXE 0x00341d10
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReaderD1Ev
__attribute__((weak)) AlibabaCloud::OSS::Json::CharReader::~CharReader() {}

// ADDRESS: FIRMWAREEXE 0x00341f98
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReaderC1Ev
AlibabaCloud::OSS::Json::CharReader::CharReader() {}

// ADDRESS: FIRMWAREEXE 0x003420a4
// SYMBOL: _ZN12AlibabaCloud3OSS4Json10CharReader7FactoryC1Ev
AlibabaCloud::OSS::Json::CharReader::Factory::Factory() {}

// ADDRESS: FIRMWAREEXE 0x0034216c
// SYMBOL: _ZN12AlibabaCloud3OSS4Json6WriterC1Ev
AlibabaCloud::OSS::Json::Writer::Writer() {}

// ADDRESS: FIRMWAREEXE 0x00342198
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12StreamWriter7FactoryC1Ev
AlibabaCloud::OSS::Json::StreamWriter::Factory::Factory() {}

// Builder classes (unanchored; bound by file/SYMBOL, no ADDRESS
// rows): grouped with their Factory bases above. VA clusters
// CharReaderBuilder::operator[] @0x339480 / StreamWriterBuilder::
// operator[] @0x3418fc match the compiled 0x20B bodies exactly.
class CharReaderBuilder : public CharReader::Factory {
public:
    CharReaderBuilder();
    virtual ~CharReaderBuilder();
    Value &operator[](const std::string key);
    // Virtual override: stock _ZTV...17CharReaderBuilderE @0x69dec8
    // (20B) slot2 == _ZNK...13newCharReaderEv @0x338f2d. Was
    // non-virtual decl (same name/sig, wrong vtable slot intent);
    // explicit virtual keeps slot2 typed, decl-only here.
    virtual CharReader *newCharReader() const;
    void validate(Value *root) const;
    void setDefaults(Value *root);
    void strictMode(Value *root);
    // Factory vptr@+0x00 + tail word@+0x04; settings_ at +0x08
    // (C1 @0x338e9c: adds r3,#8 then ValueC1; operator[]
    // @0x339480 also adds #8 to this). Without the pad,
    // settings_ lands at +0x04. Cf. lib_batch8_jsoncpp.cpp
    // StreamWriterBuilder pad_factory_ext_ spelling. The +0x04
    // word is the Factory tail/reserved slot in this TU's
    // spelling (upstream Factory is vptr-only; the pad word
    // keeps settings_ at the binary-proven +0x08).
    uint32_t pad_factory_ext_; // +0x04 (Factory tail word)
    Value settings_; // +0x08 (C1 @0x00338e9a: Value ctor at this+8)
};

// .symtab _ZN12AlibabaCloud3OSS4Json17CharReaderBuilderixESs
// @0x339480 (by-value std::string, unlike Json:: twin _ixERKSs).
Value &CharReaderBuilder::operator[](const std::string key) {
    return settings_[key];
}

class StreamWriterBuilder : public StreamWriter::Factory {
public:
    StreamWriterBuilder();
    virtual ~StreamWriterBuilder();
    Value &operator[](const std::string key);
    // Virtual override: stock _ZTV...19StreamWriterBuilderE
    // @0x69de80 (20B) slot2 == _ZNK...15newStreamWriterEv
    // @0x3413c5. Was non-virtual decl; explicit virtual typed.
    virtual StreamWriter *newStreamWriter() const;
    void validate(Value *root) const;
    void setDefaults(Value *root);
    uint32_t pad_factory_ext_; // +0x04 (Factory tail word)
    Value settings_; // +0x08 (C1 @0x341334: adds r3,#8 then ValueC1)
};

// .symtab _ZN12AlibabaCloud3OSS4Json19StreamWriterBuilderixESs
// @0x3418fc (by-value std::string, unlike Json:: twin _ixERKSs).
Value &StreamWriterBuilder::operator[](const std::string key) {
    return settings_[key];
}

// ============================================================
// PathArgument (jsoncpp TU tail; ctors anchored below after
// the enclosing-scope explicit instantiation)
// ============================================================

class PathArgument {
public:
    // Canonical jsoncpp Kind (lib_batch8_oss_jsoncpp.cpp
    // PathArgument::Kind, lib_batch8_jsoncpp.cpp PathArgument::Kind):
    // kindNone/kindIndex/kindKey. Was int kind_; same 4B slot after
    // key_ (0x04 COW string) + index_ on ARM32.
    enum Kind { kindNone = 0, kindIndex, kindKey };
    PathArgument(const PathArgument &other);
    PathArgument(PathArgument &&other);
private:
    std::string key_;
    ArrayIndex index_;
    Kind kind_;
};

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud

// 0x00342a18 _ZNKSt17_Rb_tree_iteratorISt4pairIKN12AlibabaCloud3OSS4Json5Value8CZStringES4_EEeqERKS8_
// (no ADDRESS anchor: explicit instantiation is not a declaration
// rebrew can bind; row bound via this instantiation in toml). Must
// stay at enclosing scope: an explicit instantiation of a std::
// member is ill-formed inside AlibabaCloud::OSS::Json.
template bool AlibabaCloud::OSS::Json::Value::ObjectValues::iterator::operator==(
    const AlibabaCloud::OSS::Json::Value::ObjectValues::iterator &) const;

namespace AlibabaCloud {
namespace OSS {
namespace Json {

// ADDRESS: FIRMWAREEXE 0x00346a88
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentC1ERKS2_
AlibabaCloud::OSS::Json::PathArgument::PathArgument(const PathArgument &other)
    : key_(other.key_), index_(other.index_), kind_(other.kind_) {}

// ADDRESS: FIRMWAREEXE 0x00347f94
// SYMBOL: _ZN12AlibabaCloud3OSS4Json12PathArgumentC1EOS2_
AlibabaCloud::OSS::Json::PathArgument::PathArgument(PathArgument &&other)
    : key_(static_cast<std::string &&>(other.key_)), index_(other.index_), kind_(other.kind_) {}

} // namespace Json
} // namespace OSS
} // namespace AlibabaCloud
