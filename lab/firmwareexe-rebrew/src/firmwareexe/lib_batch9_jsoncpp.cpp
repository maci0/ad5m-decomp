#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include <ostream>
#include <utility>

// TU layout: Json (jsoncpp 1.8.4, vendored in aliyun-oss-cpp-sdk
// sdk/src/external/json/) LIBRARY TU, -O0 -std=gnu++11 -fno-exceptions
// (42 rows in rebrew-functions.toml bound LIBRARY to this file,
// incl. 5 implicit std::* instantiations from <map>/<utility> --
// _Rb_tree_iterator eq, move<const char*>, swap<const char*>,
// move<unsigned&>, swap<unsigned&> @0x002b280c..0x002b28b4 --
// with no explicit anchor below; plus 18 anchored bodies below
// whose toml rows are sourceless verdict-only (no kind/file/
// symbol; 1 EXACT + 17 RELOC, e.g. CZStringC1(PKc...) @0x002adf38)
// -- same C++ bind-source block as the zip-crypto twins in
// ff_batch10_serial_free.cpp: re-probed 2026-12-14, `library
// bind-source` refuses .cpp/C++ symbols and `source binding
// rebind` errors "outside the target/shared source discovery
// roots" for this .cpp, so these 18 stay unbound until rebrew
// gains C++ bind-source; bodies stay here and test via
// ADDRESS/SYMBOL anchors. (Was 19: duplicate swapPayload
// @0x002ae708 anchor/body removed 2026-12-15, canonical in
// lib_batch7_jsoncpp.cpp -- see definition-site note below.)
// Do not hand-edit toml rows. match-lib
// --source-dir with the stored -O0 -std=gnu++11 -fno-exceptions
// cflags matches 70 symbols from this TU (61 RELOC + 9 EXACT,
// re-verified 2026-12-15); 5 still-rowless std::* weak
// instantiations are match-lib --apply candidates for the toml
// lane (move<Json::Value&> @0x002b2750 EXACT 20B,
// move<Value::ValueCache> @0x002b290c EXACT 20B, swap<ValueCache>
// @0x002b2920 RELOC 60B, move<ValueHolder> @0x002b295c EXACT 20B,
// swap<ValueHolder> @0x002b2970 RELOC 72B; 3 EXACT + 2 RELOC, 192B),
// note "jsoncpp 1.8.4". --apply is unsafe from this TU (it would
// also touch the 18 sourceless rows as already-bound), so leave
// row creation to the toml-owning lane.)
// Anchored definitions VA-ordered under one hoisted layout
// block (all Json classes declared above, no interleaved decls);
// distinct from
// AlibabaCloud::OSS::Json in lib_batch9_oss_jsoncpp.cpp /
// jsoncpp_extra.cpp -- do not merge across namespaces.
// Sourceless Json iterator verdict rows (computeDistance
// 0x002ad7d8, key 0x002ad884, index 0x002ad960, memberName
// 0x002ada24/0x002ada58, ValueConstIterator/ValueIterator ctors
// 0x002adae4/0x002adbe0, initBasic 0x002b04a8, Features::all/
// strictMode 0x002b6550/0x002b6584) already anchor-match in
// jsoncpp.cpp; do not duplicate those bodies here (symbol
// collision). Reader::good/OurReader::good 0x002b8f50/0x002bbbac
// anchor in lib_batch7_jsoncpp.cpp. Upstream jsoncpp.cpp dry-run
// matches AlibabaCloud::OSS::Json (880 sourceless LIBRARY rows:
// 878 AlibabaCloud::OSS::Json symbols + 2 jsoncpp-noted helpers),
// not plain Json:: -- see jsoncpp.cpp header. Count re-verified
// 2026-12-15 against rebrew-functions.toml sourceless
// jsoncpp-noted rows (was 877 at 2026-12-14 probe).

namespace Json {

// File-local helpers (jsoncpp json_value.cpp internal linkage:
// _ZN4JsonL29duplicateAndPrefixStringValueEPKcj @0x2ad5d0,
// _ZN4JsonL18releaseStringValueEPcj @0x2ad730). Declared only here;
// bodies anchored in jsoncpp.cpp, not duplicated (symbol collision).
// `static` required: without it these mangle to external
// _ZN4Json29duplicateAndPrefixStringValueEPKcj /
// _ZN4Json18releaseStringValueEPcj, absent from firmwareExe .symtab.
static char *duplicateAndPrefixStringValue(const char *value, unsigned int length);
static void releaseStringValue(char *value, unsigned int length);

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
        CZString(const char *cstr, unsigned int length,
                 DuplicationPolicy duplicationPolicy);
        ~CZString();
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
    Value(const char *begin, const char *end);
    Value(const std::string &value);
    Value(const StaticString &value);
    Value(bool value);
    Value(const Value &other);
    ~Value();

    void initBasic(ValueType type, bool allocated = false);
    void dupPayload(const Value &other);
    void releasePayload();
    void dupMeta(const Value &other);
    void copyPayload(const Value &other);
    void swapPayload(Value &other);

    bool operator<(const Value &other) const;
    bool operator<=(const Value &other) const;
    bool operator>=(const Value &other) const;
    bool operator>(const Value &other) const;
    bool operator==(const Value &other) const;
    bool operator!=(const Value &other) const;
    int compare(const Value &other) const;

    ValueType type() const;
    bool isNull() const;
    bool isDouble() const;
    operator bool() const;
    ArrayIndex size() const;
    bool isValidIndex(ArrayIndex index) const;
    static const Value &nullSingleton();

    Value &operator=(const Value &other);
    Value &operator=(Value &&other);
    Value &operator[](ArrayIndex index);
    const Value &operator[](ArrayIndex index) const;
    Value &operator[](const char *key);
    const Value *operator[](const char *key) const;
    Value &operator[](const std::string &key);
    const Value *operator[](const std::string &key) const;
    Value &operator[](const StaticString &key);
    Value &resolveReference(const char *key);
    Value &resolveReference(const char *key, const char *end);
    Value &append(const Value &value);
    Value &append(Value &&value);

    const Value *find(const char *begin, const char *end) const;
    Value get(ArrayIndex index, const Value &defaultValue) const;
    Value get(const char *begin, const char *end,
              const Value &defaultValue) const;
    Value get(const char *key, const Value &defaultValue) const;
    Value get(const std::string &key, const Value &defaultValue) const;
    bool isMember(const char *key) const;
    bool isMember(const char *begin, const char *end) const;
    bool isMember(const std::string &key) const;
    bool removeMember(const char *key, Value *removed);
    bool removeMember(const char *begin, const char *end, Value *removed);
    bool removeMember(const std::string &key, Value *removed);
    void swap(Value &other);

    void setComment(const char *comment, size_t len, CommentPlacement placement);
    void setComment(const char *comment, CommentPlacement placement);
    void setComment(const std::string &comment, CommentPlacement placement);

    // Canonical jsoncpp CommentInfo (cf. lib_batch9_oss_jsoncpp.cpp
    // AlibabaCloud::OSS::Json::Value::CommentInfo, jsoncpp_extra.cpp):
    // char* comment_ at +0x00; setComment bodies are unanchored decls
    // here. Same 4B slot at +0x0c as the former void* spelling.
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
        void setComment(const char *text, unsigned int length);
    };

    // Canonical jsoncpp 1.8.4 Value layout (vendored json.h Value:
    // union ValueHolder value_ +0x00 (LargestInt 8B on ARM32),
    // ValueType type_ : 8 + allocated_ : 1 packed in bits_ +0x08,
    // CommentInfo* comments_ +0x0c, ptrdiff_t start_ +0x10 /
    // limit_ +0x14; sizeof 0x18). Sibling Json spellings
    // (jsoncpp.cpp, lib_batch9_oss_jsoncpp.cpp) name the bitfield
    // pack bits_.value_type_ (read as static_cast<ValueType> in
    // type()); this TU keeps the same pack naming. No body here
    // touches bits_/start_/limit_ (unanchored initBasic lives in
    // jsoncpp.cpp), so naming is layout-documentation only.
    ValueHolder value_;                // +0x00 union payload
    struct {
        unsigned int value_type_ : 8;  // +0x08 ValueType (:8)
        unsigned int allocated_ : 1;    // +0x09 bit 0
    } bits_;
    CommentInfo *comments_;            // +0x0c
    ptrdiff_t start_;                  // +0x10 source byte offset
    ptrdiff_t limit_;                  // +0x14 source byte offset
};

class ValueIteratorBase {
public:
    typedef Value::ObjectValues::iterator ObjectIterator;
    bool isEqual(const ValueIteratorBase &other) const;
protected:
    ObjectIterator current_;
    bool isNull_;
};


// ============================================================
// Remaining Json class layouts (PathArgument / CharReader /
// Writer / StreamWriter families): declarations hoisted here so
// this TU has one layout block; definitions below stay VA-ordered.
// ============================================================

// Canonical jsoncpp 1.8.4 PathArgument (vendored json.h: private
// enum Kind {kindNone=0, kindIndex, kindKey}; JSONCPP_STRING key_,
// ArrayIndex index_, Kind kind_). The former plain `int kind_`
// occupied the same 4B slot at +0x08; spelling the evidenced enum
// type keeps the copy/move ctor bodies (below, anchored RELOC)
// codegen-identical -- kind_ is only copied int-to-int there.
class PathArgument {
public:
    PathArgument(const PathArgument &other);
    PathArgument(PathArgument &&other);
private:
    enum Kind {
        kindNone = 0,
        kindIndex,
        kindKey
    };
    std::string key_;
    ArrayIndex index_;
    Kind kind_;
};

class CharReader {
public:
    class Factory {
    public:
        Factory();
        // Stock _ZTVN4Json10CharReader7FactoryE @0x6165a0 (20B):
        // [0, TI, 0, 0, __cxa_pure_virtual] -- pure dtor + pure
        // newCharReader (cf. lib_batch7_jsoncpp.cpp spelling).
        virtual ~Factory() = 0;
        virtual CharReader *newCharReader() const = 0;
    };
    CharReader();
    // Stock _ZTVN4Json10CharReaderE @0x616588 (20B, TI 8B @0x6165f0):
    // [0, TI, 0, 0, __cxa_pure_virtual] -- pure dtor + pure parse.
    // Non-pure dtor here emitted a 16B vtable (D1/D0 slots filled,
    // parse slot missing); pure dtor still defined below.
    virtual ~CharReader() = 0;
    virtual bool parse(const char *beginDoc, const char *endDoc,
                       Value *root, std::string *errorInfo) = 0;
};

class CharReaderBuilder : public CharReader::Factory {
public:
    Value &operator[](const std::string &key);
    CharReader *newCharReader() const;
    Value settings_;
};

class Writer {
public:
    Writer();
    // Stock _ZTVN4Json6WriterE @0x6168f0 (20B, TI 8B @0x6169c0):
    // [0, TI, 0, 0, __cxa_pure_virtual] -- pure dtor + pure write.
    // Was non-pure dtor only (16B vtable, write slot missing);
    // cf. jsoncpp.cpp / lib_batch7_jsoncpp.cpp spellings.
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class StreamWriter {
public:
    class Factory {
    public:
        Factory();
        // Stock _ZTVN4Json12StreamWriter7FactoryE @0x616938 (20B):
        // [0, TI, 0, 0, __cxa_pure_virtual] -- dtor slots null in
        // stock image, so dtor is pure like sibling factories
        // (CharReader::Factory/Writer/StreamWriter above). Non-pure
        // ~Factory emitted D1/D0 relocs in the vtable (defined here
        // as empty body) instead of null slots; pure dtor still
        // defined below, D1/D0 bodies unchanged (verified RELOC).
        virtual ~Factory() = 0;
        virtual StreamWriter *newStreamWriter() const = 0;
    };
    StreamWriter();
    // Stock _ZTVN4Json12StreamWriterE @0x616920 (20B, TI 8B @0x616a04):
    // [0, TI, 0, 0, __cxa_pure_virtual] -- pure dtor + pure write.
    virtual ~StreamWriter() = 0;
    virtual void write(const Value &value, std::ostream *out) = 0;
};

class StreamWriterBuilder : public StreamWriter::Factory {
public:
    Value &operator[](const std::string &key);
    StreamWriter *newStreamWriter() const;
    Value settings_;
};

// ADDRESS: FIRMWAREEXE 0x002ad830
// SYMBOL: _ZNK4Json17ValueIteratorBase7isEqualERKS0_
bool Json::ValueIteratorBase::isEqual(const ValueIteratorBase &other) const {
    if (isNull_) {
        return other.isNull_;
    }
    return current_ == other.current_;
}

// ADDRESS: FIRMWAREEXE 0x002adf14
// SYMBOL: _ZN4Json5Value8CZStringC1Ej
Json::Value::CZString::CZString(ArrayIndex index) : cstr_(0), index_(index) {}

// ADDRESS: FIRMWAREEXE 0x002adf38
// SYMBOL: _ZN4Json5Value8CZStringC1EPKcjNS1_17DuplicationPolicyE
Json::Value::CZString::CZString(const char *cstr, unsigned int length,
                                DuplicationPolicy duplicationPolicy)
{
    cstr_ = const_cast<char *>(cstr);
    storage_.policy_ = duplicationPolicy;
    storage_.length_ = length;
}

// ADDRESS: FIRMWAREEXE 0x002ae03c
// SYMBOL: _ZN4Json5Value8CZStringD1Ev
Json::Value::CZString::~CZString()
{
    if (cstr_ && storage_.policy_ == duplicate)
        releaseStringValue(const_cast<char *>(cstr_),
                           storage_.length_ + 1);
}

// ADDRESS: FIRMWAREEXE 0x002ae07c
// SYMBOL: _ZN4Json5Value8CZString4swapERS1_
void Json::Value::CZString::swap(CZString &other) {
    std::swap(cstr_, other.cstr_);
    std::swap(index_, other.index_);
}

// ADDRESS: FIRMWAREEXE 0x002ae3dc
// SYMBOL: _ZN4Json5ValueC1Ei
Json::Value::Value(Int value) {
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae408
// SYMBOL: _ZN4Json5ValueC1Ej
Json::Value::Value(UInt value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae434
// SYMBOL: _ZN4Json5ValueC1Ex
Json::Value::Value(Int64 value) {
    initBasic(intValue);
    value_.int_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae460
// SYMBOL: _ZN4Json5ValueC1Ey
Json::Value::Value(UInt64 value) {
    initBasic(uintValue);
    value_.uint_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae48c
// SYMBOL: _ZN4Json5ValueC1Ed
Json::Value::Value(double value) {
    initBasic(realValue);
    value_.real_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae548
// SYMBOL: _ZN4Json5ValueC1EPKcS2_
Json::Value::Value(const char *begin, const char *end) {
    initBasic(stringValue, true);
    value_.string_ = duplicateAndPrefixStringValue(
        begin, static_cast<unsigned int>(end - begin));
}

// ADDRESS: FIRMWAREEXE 0x002ae57c
// SYMBOL: _ZN4Json5ValueC1ERKSs
Json::Value::Value(const std::string &value) {
    initBasic(stringValue, true);
    value_.string_ = duplicateAndPrefixStringValue(value.data(),
                                                    value.length());
}

// ADDRESS: FIRMWAREEXE 0x002ae5b8
// SYMBOL: _ZN4Json5ValueC1ERKNS_12StaticStringE
Json::Value::Value(const StaticString &value) {
    initBasic(stringValue);
    value_.string_ = const_cast<char *>(value.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002ae5e4
// SYMBOL: _ZN4Json5ValueC1Eb
Json::Value::Value(bool value) {
    initBasic(booleanValue);
    value_.bool_ = value;
}

// ADDRESS: FIRMWAREEXE 0x002ae60c
// SYMBOL: _ZN4Json5ValueC1ERKS0_
Json::Value::Value(const Value &other) {
    dupPayload(other);
    dupMeta(other);
}

// ADDRESS: FIRMWAREEXE 0x002ae6b4
// SYMBOL: _ZN4Json5ValueaSERKS0_
Json::Value &Json::Value::operator=(const Value &other) {
    {
        Value copyOther(other);
        copyOther.swap(*this);
    }
    return *this;
}

// Move-assign body _ZN4Json5ValueaSEOS0_ @0x002ae6ec (28B) is bound
// to lib_batch7_jsoncpp.cpp in rebrew-functions.toml; declared above
// (needed by append(Value&&) below) but not defined here (duplicate
// anchor would collide). Definition stays in its bound TU.
// Value::swapPayload body _ZN4Json5Value11swapPayloadERS0_
// @0x002ae708 (46B) likewise defined once, in
// lib_batch7_jsoncpp.cpp (identical body, same -O0 -fno-exceptions
// flags; toml row carries lib_batch7 cflags, no file= bind).
// Duplicate anchor/body here removed 2026-12-15: this TU was the
// sole duplicate VA anchor in src/firmwareexe (cpp_elf_import.py
// consolidate conflict); swapPayload is unused in this TU
// (append(Value&&) uses move-assign only), so no codegen change
// to remaining bodies. Declared above; definition stays in lib7.

// ADDRESS: FIRMWAREEXE 0x002ae738
// SYMBOL: _ZN4Json5Value11copyPayloadERKS0_
void Json::Value::copyPayload(const Value &other) {
    releasePayload();
    dupPayload(other);
}

// ADDRESS: FIRMWAREEXE 0x002ae818
// SYMBOL: _ZNK4Json5Value7compareERKS0_
int Json::Value::compare(const Value &other) const {
    if (*this < other)
        return -1;
    if (*this > other)
        return 1;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002aea84
// SYMBOL: _ZNK4Json5ValueleERKS0_
bool Json::Value::operator<=(const Value &other) const {
    return !(other < *this);
}

// ADDRESS: FIRMWAREEXE 0x002aeaa8
// SYMBOL: _ZNK4Json5ValuegeERKS0_
bool Json::Value::operator>=(const Value &other) const {
    return !(*this < other);
}

// ADDRESS: FIRMWAREEXE 0x002aecec
// SYMBOL: _ZNK4Json5ValueneERKS0_
bool Json::Value::operator!=(const Value &other) const {
    return !(*this == other);
}

// ADDRESS: FIRMWAREEXE 0x002afe38
// SYMBOL: _ZNK4Json5ValuecvbEv
Json::Value::operator bool() const {
    return !isNull();
}

// ADDRESS: FIRMWAREEXE 0x002b0aec
// SYMBOL: _ZNK4Json5Value3getEjRKS0_
Json::Value Json::Value::get(ArrayIndex index,
                             const Value &defaultValue) const {
    const Value *volatile v = &(*this)[index];
    return v == &nullSingleton() ? defaultValue : *v;
}

// ADDRESS: FIRMWAREEXE 0x002b0b28
// SYMBOL: _ZNK4Json5Value12isValidIndexEj
bool Json::Value::isValidIndex(ArrayIndex index) const {
    return index < size();
}

// ADDRESS: FIRMWAREEXE 0x002b0c94
// SYMBOL: _ZNK4Json5ValueixEPKc
const Value *Json::Value::operator[](const char *key) const {
    const Value *volatile found = find(key, key + strlen(key));
    return found != 0 ? found : &nullSingleton();
}

// ADDRESS: FIRMWAREEXE 0x002b0cd0
// SYMBOL: _ZNK4Json5ValueixERKSs
const Value *Json::Value::operator[](const std::string &key) const {
    const Value *volatile found = find(key.data(), key.data() + key.length());
    return found != 0 ? found : &nullSingleton();
}

// ADDRESS: FIRMWAREEXE 0x002b0d1c
// SYMBOL: _ZN4Json5ValueixEPKc
Value &Json::Value::operator[](const char *key) {
    return resolveReference(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x002b0d48
// SYMBOL: _ZN4Json5ValueixERKSs
Value &Json::Value::operator[](const std::string &key) {
    return resolveReference(key.data(), key.data() + key.length());
}

// ADDRESS: FIRMWAREEXE 0x002b0d80
// SYMBOL: _ZN4Json5ValueixERKNS_12StaticStringE
Value &Json::Value::operator[](const StaticString &key) {
    return resolveReference(key.c_str());
}

// ADDRESS: FIRMWAREEXE 0x002b0da4
// SYMBOL: _ZN4Json5Value6appendERKS0_
Value &Json::Value::append(const Value &value) {
    return (*this)[size()] = value;
}

// ADDRESS: FIRMWAREEXE 0x002b0dd4
// SYMBOL: _ZN4Json5Value6appendEOS0_
Value &Json::Value::append(Value &&value) {
    return (*this)[size()] = std::move(value);
}

// ADDRESS: FIRMWAREEXE 0x002b0e0c
// SYMBOL: _ZNK4Json5Value3getEPKcS2_RKS0_
Json::Value Json::Value::get(const char *begin, const char *end,
                             const Value &defaultValue) const {
    const Value *volatile found = find(begin, end);
    return found == 0 ? defaultValue : *found;
}

// ADDRESS: FIRMWAREEXE 0x002b0e44
// SYMBOL: _ZNK4Json5Value3getEPKcRKS0_
Json::Value Json::Value::get(const char *key,
                             const Value &defaultValue) const {
    return get(key, key + strlen(key), defaultValue);
}

// ADDRESS: FIRMWAREEXE 0x002b0e78
// SYMBOL: _ZNK4Json5Value3getERKSsRKS0_
Json::Value Json::Value::get(const std::string &key,
                             const Value &defaultValue) const {
    return get(key.data(), key.data() + key.length(), defaultValue);
}

// ADDRESS: FIRMWAREEXE 0x002b0f88
// SYMBOL: _ZN4Json5Value12removeMemberEPKcPS0_
bool Json::Value::removeMember(const char *key, Value *removed) {
    return removeMember(key, key + strlen(key), removed);
}

// ADDRESS: FIRMWAREEXE 0x002b0fb4
// SYMBOL: _ZN4Json5Value12removeMemberERKSsPS0_
bool Json::Value::removeMember(const std::string &key, Value *removed) {
    return removeMember(key.data(), key.data() + key.length(), removed);
}

// ADDRESS: FIRMWAREEXE 0x002b124c
// SYMBOL: _ZNK4Json5Value8isMemberEPKcS2_
bool Json::Value::isMember(const char *begin, const char *end) const {
    const Value *volatile found = find(begin, end);
    return found != 0;
}

// ADDRESS: FIRMWAREEXE 0x002b127c
// SYMBOL: _ZNK4Json5Value8isMemberEPKc
bool Json::Value::isMember(const char *key) const {
    return isMember(key, key + strlen(key));
}

// ADDRESS: FIRMWAREEXE 0x002b12a8
// SYMBOL: _ZNK4Json5Value8isMemberERKSs
bool Json::Value::isMember(const std::string &key) const {
    return isMember(key.data(), key.data() + key.length());
}

// ADDRESS: FIRMWAREEXE 0x002b1858
// SYMBOL: _ZNK4Json5Value8isDoubleEv
bool Json::Value::isDouble() const {
    return type() == intValue || type() == uintValue || type() == realValue;
}

// ADDRESS: FIRMWAREEXE 0x002b1998
// SYMBOL: _ZN4Json5Value10setCommentEPKcNS_16CommentPlacementE
void Json::Value::setComment(const char *comment, CommentPlacement placement) {
    setComment(comment, strlen(comment), placement);
}

// ADDRESS: FIRMWAREEXE 0x002b19bc
// SYMBOL: _ZN4Json5Value10setCommentERKSsNS_16CommentPlacementE
void Json::Value::setComment(const std::string &comment, CommentPlacement placement) {
    setComment(comment.c_str(), comment.length(), placement);
}

// ADDRESS: FIRMWAREEXE 0x002b4cc4
// SYMBOL: _ZN4Json12PathArgumentC1ERKS0_
Json::PathArgument::PathArgument(const PathArgument &other) : key_(other.key_), index_(other.index_), kind_(other.kind_) {}

// ADDRESS: FIRMWAREEXE 0x002b5680
// SYMBOL: _ZN4Json12PathArgumentC1EOS0_
Json::PathArgument::PathArgument(PathArgument &&other) : key_(static_cast<std::string &&>(other.key_)), index_(other.index_), kind_(other.kind_) {}

// --- json_reader.cpp cluster @0x2bc2d0..0x2bcc18 (STT_FILE; VA-ordered) ---
// ADDRESS: FIRMWAREEXE 0x002bc2d0
// SYMBOL: _ZN4Json17CharReaderBuilderixERKSs
Value &Json::CharReaderBuilder::operator[](const std::string &key) {
    return settings_[key];
}

// ADDRESS: FIRMWAREEXE 0x002bcabc
// SYMBOL: _ZN4Json10CharReaderC1Ev
Json::CharReader::CharReader() {}

// ADDRESS: FIRMWAREEXE 0x002bcadc
// SYMBOL: _ZN4Json10CharReaderD1Ev
Json::CharReader::~CharReader() {}

// ADDRESS: FIRMWAREEXE 0x002bcc18
// SYMBOL: _ZN4Json10CharReader7FactoryC1Ev
Json::CharReader::Factory::Factory() {}

// --- json_writer.cpp cluster @0x2c304c..0x2c6a78 (STT_FILE; VA-ordered) ---
// ADDRESS: FIRMWAREEXE 0x002c304c
// SYMBOL: _ZN4Json6WriterD1Ev
Json::Writer::~Writer() {}

// ADDRESS: FIRMWAREEXE 0x002c5d78
// SYMBOL: _ZN4Json12StreamWriterD1Ev
Json::StreamWriter::~StreamWriter() {}

// ADDRESS: FIRMWAREEXE 0x002c5dc0
// SYMBOL: _ZN4Json12StreamWriter7FactoryD1Ev
// ADDRESS: FIRMWAREEXE 0x002c5de8
// SYMBOL: _ZN4Json12StreamWriter7FactoryD0Ev
Json::StreamWriter::Factory::~Factory() {}

// ADDRESS: FIRMWAREEXE 0x002c66b0
// SYMBOL: _ZN4Json19StreamWriterBuilderixERKSs
Value &Json::StreamWriterBuilder::operator[](const std::string &key) {
    return settings_[key];
}

// ADDRESS: FIRMWAREEXE 0x002c6a58
// SYMBOL: _ZN4Json6WriterC1Ev
Json::Writer::Writer() {}

// ADDRESS: FIRMWAREEXE 0x002c6a78
// SYMBOL: _ZN4Json12StreamWriter7FactoryC1Ev
Json::StreamWriter::Factory::Factory() {}

} // namespace Json
