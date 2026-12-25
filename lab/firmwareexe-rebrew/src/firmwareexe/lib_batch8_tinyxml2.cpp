#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// AlibabaCloud OSS tinyxml2: XMLPrinter helpers +
// DynArray/MemPoolT explicit instantiations (one tinyxml2.cpp TU).
// -O0 -std=gnu++11 -fno-exceptions -fPIC; rows span
// 0x0034d6a0..0x0034febc (last row 54B ends 0x0034fef2).
// Canonical layouts (eaa5389b): StrPair is NOT defined in this TU
// (no StrPair member access in bound bodies; upstream layout
// _flags +0x00/_start +0x04/_end +0x08, 12B, defined in
// lib_batch9_oss_tinyxml2.cpp); XMLPrinter tail below is the
// load-bearing layout here. XMLDocument is forward-declared only
// here (no member access in bound bodies).
// No class-layout change here.
// Consolidation (in place; bodies already VA-sorted, none moved):
// XMLPrinter @0x34d6a0 first (13 ADDRESS-anchored bodies), then
// explicit instantiations @0x34e0b0..0x34febc (56 SYMBOL-only
// rows, no ADDRESS anchor needed); toml bindings unchanged.
// Attribution: tinyxml2 library code (embedded in
// aliyun-oss-cpp-sdk). All 69 rows bound here are kind="LIBRARY" in
// rebrew-functions.toml (note "tinyxml2 (embedded in
// aliyun-oss-cpp-sdk)", 53 RELOC + 16 EXACT), upstream
// sdk/src/external/tinyxml2/tinyxml2.cpp in
// third_party/aliyun-oss-cpp-sdk (pinned submodule); the 13 anchored
// XMLPrinter bodies emit here, the other 56 rows are explicit
// template instantiations below (toml-bound, no ADDRESS anchor).
// No first-party rows in this TU; do not retag.
// Re-probed 2026-12-15 (rebrew 6.154.0, --dry-run): whole-file
// `source rehome --from lib_batch8_tinyxml2.cpp --to
// tinyxml2.cpp` refuses "does not define
// AlibabaCloud::OSS::tinyxml2::XMLPrinter::PrintSpace" (dest TU
// lacks these bodies; tinyxml2.cpp/tinyxml2_extra.cpp/
// lib_batch7/lib_batch9_oss_tinyxml2.cpp splits are the same
// STT_FILE tinyxml2.cpp TU at -O0, 355 matched -- consolidate
// plan movable=147 -- but no scoped move target exists).
// match-lib recheck 2026-12-14 (rebrew 6.154.0, --dry-run
// --source-dir third_party/aliyun-oss-cpp-sdk/sdk/src/external/
// tinyxml2/tinyxml2.cpp --include .../sdk/src/external
// --cflags="-O0 -std=gnu++11 -fno-exceptions -fPIC"): compiled=1,
// matched=0 (upstream TU emits global tinyxml2:: names; stock
// carries AlibabaCloud::OSS::tinyxml2:: mangling, so byte-compare
// finds no symbol match -- expected, not a regression). The bound
// rows in this TU stay LIBRARY via the hand-written namespace
// bodies above and `rebrew test` (69-bound, incl. template
// instantiations at file end).
// LIBRARY re-audit 2026-12-15 (lane 28): submodules initialized
// in this worktree; upstream --source-dir tinyxml2.cpp
// -O0 -std=gnu++11 -fno-exceptions -fPIC --dry-run now matches
// 357 (95 EXACT + 262 RELOC, 24244B, compiled=1 failed=0) --
// upstream impl wraps in AlibabaCloud::OSS::tinyxml2 (line 119),
// so the 2026-12-14 global-name claim is stale; the 69 LIBRARY
// rows here (16 EXACT + 53 RELOC in toml) still byte-match via
// `rebrew test` on this TU. Never retag these rows.

namespace AlibabaCloud {
namespace OSS {
namespace tinyxml2 {

class XMLDocument;
class XMLNode;
class XMLElement;
class XMLAttribute;
class XMLComment;
class XMLText;
class XMLDeclaration;
class XMLUnknown;

enum XMLError {
    XML_SUCCESS = 0
};

class XMLUtil {
public:
    static void ToStr(int v, char *buffer, int bufferSize);
    static void ToStr(unsigned v, char *buffer, int bufferSize);
    static void ToStr(bool v, char *buffer, int bufferSize);
    static void ToStr(float v, char *buffer, int bufferSize);
    static void ToStr(double v, char *buffer, int bufferSize);
    static void ToStr(int64_t v, char *buffer, int bufferSize);
};

template <class T, int INITIAL_SIZE>
class DynArray {
public:
    DynArray()
        : _mem(_pool),
          _allocated(INITIAL_SIZE),
          _size(0)
    {
    }

    ~DynArray()
    {
        if (_mem != _pool) {
            delete[] _mem;
        }
    }

    void Clear()
    {
        _size = 0;
    }

    void Push(T t)
    {
        EnsureCapacity(_size + 1);
        _mem[_size] = t;
        ++_size;
    }

    T *PushArr(int count)
    {
        EnsureCapacity(_size + count);
        T *ret = &_mem[_size];
        _size += count;
        return ret;
    }

    T Pop()
    {
        --_size;
        return _mem[_size];
    }

    void PopArr(int count)
    {
        _size -= count;
    }

    bool Empty() const
    {
        return _size == 0;
    }

    T &operator[](int i)
    {
        return _mem[i];
    }

    const T &operator[](int i) const
    {
        return _mem[i];
    }

    const T &PeekTop() const
    {
        return _mem[_size - 1];
    }

    int Size() const
    {
        return _size;
    }

    int Capacity() const
    {
        return _allocated;
    }

    const T *Mem() const
    {
        return _mem;
    }

    T *Mem()
    {
        return _mem;
    }

private:
    void EnsureCapacity(int cap)
    {
        if (cap > _allocated) {
            int newAllocated = cap * 2;
            T *newMem = new T[newAllocated];
            memcpy(newMem, _mem, sizeof(T) * _size);
            if (_mem != _pool) {
                delete[] _mem;
            }
            _mem = newMem;
            _allocated = newAllocated;
        }
    }

    T *_mem;
    T _pool[INITIAL_SIZE];
    int _allocated;
    int _size;
};

class MemPool {
public:
    MemPool() {}
    virtual ~MemPool() {}
    virtual int ItemSize() const = 0;
    virtual void *Alloc() = 0;
    virtual void Free(void *) = 0;
    virtual void SetTracked() = 0;
    virtual void Clear() = 0;
};

template <int ITEM_SIZE>
class MemPoolT : public MemPool {
public:
    enum { ITEMS_PER_BLOCK = (4 * 1024) / ITEM_SIZE };

    union Item {
        Item *next;
        char itemData[ITEM_SIZE];
    };
    struct Block {
        Item items[ITEMS_PER_BLOCK];
    };

    MemPoolT() : _blockPtrs(), _root(0), _currentAllocs(0), _nAllocs(0), _maxAllocs(0), _nUntracked(0) {}
    // Stock _ZTV...MemPoolTILi40EEE @0x69dff0 36B (.data.rel.ro sec22):
    // words [0, _ZTI@0x69e130, D1@0x34ef75, D0@0x34efc1,
    // ItemSize@0x34fe41, Alloc@0x34ed3d, Free@0x34fe55,
    // SetTracked@0x34fe8d, Clear@0x34f255] -- Clear is slot 6
    // (word 8; vptr+0x18), after __cxa_pure_virtual-free overrides.
    // Clear is virtual (MemPool::Clear()=0 above), as in
    // lib_batch7_tinyxml2.cpp.
    // Non-virtual here left slot 6 = __cxa_pure_virtual in the
    // emitted vtable. Dtor calls Clear() (virtual dispatch on
    // *this in MemPoolT resolves to MemPoolT::Clear directly).
    virtual ~MemPoolT()
    {
        Clear();
    }

    virtual void Clear()
    {
        while (!_blockPtrs.Empty()) {
            Block *b = _blockPtrs.Pop();
            delete b;
        }
        _root = 0;
        _currentAllocs = 0;
        _nAllocs = 0;
        _maxAllocs = 0;
        _nUntracked = 0;
    }

    virtual int ItemSize() const
    {
        return ITEM_SIZE;
    }

    virtual void *Alloc()
    {
        if (!_root) {
            Block *block = new Block();
            _blockPtrs.Push(block);
            Item *blockItems = block->items;
            for (int i = 0; i < ITEMS_PER_BLOCK - 1; ++i) {
                blockItems[i].next = &(blockItems[i + 1]);
            }
            blockItems[ITEMS_PER_BLOCK - 1].next = 0;
            _root = blockItems;
        }
        Item *const result = _root;
        _root = _root->next;
        ++_currentAllocs;
        if (_currentAllocs > _maxAllocs) {
            _maxAllocs = _currentAllocs;
        }
        ++_nAllocs;
        ++_nUntracked;
        return result;
    }

    virtual void Free(void *mem)
    {
        if (!mem) {
            return;
        }
        --_currentAllocs;
        Item *item = static_cast<Item *>(mem);
        item->next = _root;
        _root = item;
    }

    virtual void SetTracked()
    {
        --_nUntracked;
    }

private:
    DynArray<Block *, 10> _blockPtrs;
    Item *_root;
    int _currentAllocs;
    int _nAllocs;
    int _maxAllocs;
    int _nUntracked;
};

// Upstream tinyxml2.h (aliyun-oss-cpp-sdk): XMLVisitor has virtual
// dtor + 8 pure Visit/VisitEnter/VisitExit (lib_batch7_tinyxml2.cpp
// canonical spelling); stock _ZTV...XMLVisitor @0x69c2d8 is 48B
// .data.rel.ro (offsetToTop/typeinfo/D1/D0 + 8 pure slots
// @0x34e17d..0x34e225) and _ZTVN...XMLPrinterE @0x69c068 is 60B
// (D1/D0 + Visit* overrides + CloseElement/CompactMode/PrintSpace
// @0x34d6a1 at slot 12). The former dtor-only stub understated both
// vtables and misplaced PrintSpace (non-virtual here vs virtual in
// stock). vptr still at +0x00, so _elementJustOpened stays +0x04;
// PrintSpace body (calls Write) is virtual-dispatched in stock but
// its own codegen (direct Write call) is unchanged.
class XMLVisitor {
public:
    virtual ~XMLVisitor();
    virtual bool VisitEnter(const XMLDocument &doc) = 0;
    virtual bool VisitExit(const XMLDocument &doc) = 0;
    virtual bool VisitEnter(const XMLElement &element, const XMLAttribute *attribute) = 0;
    virtual bool VisitExit(const XMLElement &element) = 0;
    virtual bool Visit(const XMLDeclaration &declaration) = 0;
    virtual bool Visit(const XMLText &text) = 0;
    virtual bool Visit(const XMLComment &comment) = 0;
    virtual bool Visit(const XMLUnknown &unknown) = 0;
};

class XMLPrinter : public XMLVisitor {
public:
    virtual ~XMLPrinter();
    virtual bool VisitEnter(const XMLDocument &doc);
    virtual bool VisitExit(const XMLDocument &doc);
    virtual bool VisitEnter(const XMLElement &element, const XMLAttribute *attribute);
    virtual bool VisitExit(const XMLElement &element);
    virtual bool Visit(const XMLDeclaration &declaration);
    virtual bool Visit(const XMLText &text);
    virtual bool Visit(const XMLComment &comment);
    virtual bool Visit(const XMLUnknown &unknown);
    virtual void CloseElement(bool compactMode);
    virtual bool CompactMode(const XMLElement &element);
    virtual void PrintSpace(int depth);
    void Putc(char ch);
    void Print(const char *format, ...); void Write(const char *data);
    void SealElementIfJustOpened();
    void PushAttribute(const char *name, const char *value);
    void PushAttribute(const char *name, int v);
    void PushAttribute(const char *name, unsigned v);
    void PushAttribute(const char *name, int64_t v);
    void PushAttribute(const char *name, bool v);
    void PushAttribute(const char *name, double v);
    void PushText(const char *text, bool cdata = false);
    void PushText(int value);
    void PushText(unsigned value);
    void PushText(int64_t value);
    void PushText(bool value);
    void PushText(float value);
    void PushText(double value);
private:
    // Upstream XMLPrinter head: XMLVisitor vptr + _elementJustOpened
    // +0x04 (SealElementIfJustOpened @0x34db2c ldrb/strb [r3,#4]) +
    // _stack DynArray<const char*,10> + _firstElement/_fp/_depth/
    // _textDepth/_processEntities = 0x4d (lib_batch7_tinyxml2.cpp
    // canonical tail). The _stack DynArray member is modelled as
    // trivial bytes here as there: a DynArray member adds
    // ctor/dtor cleanup emission that regressed CompactMode there
    // (verified), so the tail is spelled in trivial fields at the
    // upstream offsets, keeping _compactMode at +0x4d in this TU too
    // (was truncated to +0x04). Stock tail beyond +0x4d proven in
    // lib_batch9_oss_tinyxml2.cpp spelling + ctor @0x34d494 memset:
    // _entityFlag[64] +0x4e..0x8d, _restrictedEntityFlag[64]
    // +0x8e..0xcd, pad +0xce..0xcf, _buffer DynArray<char,20> +0xd0
    // (32B); sizeof(XMLPrinter)==0xf0 (was truncated 0x4e here).
    // Tail spelled as trivial bytes (not nested DynArray) per the
    // _stack rule above: no body in this TU accesses it.
    bool _elementJustOpened; // +0x04
    // Ctor @0x34d4be: DynArray<const char*,10> C1 on this+8, so
    // _stack blob is +0x08..0x3b (52B: _mem/_pool[10]/_allocated/
    // _size), preceded by align pad +0x05..0x07 (not +0x05).
    uint8_t pad05_[0x08 - 0x05]; // +0x05..0x07 (align _stack)
    uint8_t _stack[0x3c - 0x08]; // +0x08..0x3b DynArray blob (52B)
    bool _firstElement;         // +0x3c
    uint8_t _pad3d[0x40 - 0x3d]; // +0x3d..0x3f (align _fp)
    FILE *_fp;                   // +0x40
    int _depth;                  // +0x44
    int _textDepth;              // +0x48
    bool _processEntities;       // +0x4c
    bool _compactMode;           // +0x4d (CompactMode ldrb [r3,#0x4d])
    bool _entityFlag[64];        // +0x4e..0x8d (ctor clears +0x4e+i @0x34d50c)
    bool _restrictedEntityFlag[64]; // +0x8e..0xcd (ctor clears +0x8e+i @0x34d518)
    uint8_t _padCe[0xd0 - 0xce]; // +0xce..0xcf (align _buffer)
    uint8_t _buffer[0xf0 - 0xd0]; // +0xd0..0xef DynArray<char,20> blob (32B)
};

// Consolidated VA ordering (this lane): XMLPrinter bodies
// @0x34d6a0..0x34dc9c precede the explicit-instantiation block
// @0x34e0b0..0x34febc in firmwareExe, and precede it below too;
// same -O0 -std=gnu++11 -fno-exceptions -fPIC flags, same
// tinyxml2.cpp TU (FILE tinyxml2.cpp). No bodies moved across files.
// Class map (this lane, in place): XMLPrinter 13 anchored
// bodies @0x34d6a0..0x34dc9c (PrintSpace/PushAttribute x5/
// SealElementIfJustOpened/PushText x6), then 56 SYMBOL-only
// explicit instantiations @0x34e0b0..0x34febc (MemPool 2,
// DynArray 34, MemPoolT<40/52/56/60> 20) in strict VA order
// with per-family banners below; all 69 rows share
// -O0 -std=gnu++11 -fno-exceptions -fPIC (toml, LIBRARY).
// Cross-file split blocked: scope lists only this TU; new
// TU targets + toml rebind are outside this lane.
// ADDRESS: FIRMWAREEXE 0x0034d6a0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter10PrintSpaceEi
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PrintSpace(int depth)
{
    for (int i = 0; i < depth; ++i) {
        Write("    ");
    }
}
// ADDRESS: FIRMWAREEXE 0x0034d96c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter13PushAttributeEPKci
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushAttribute(const char *name, int v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}
// ADDRESS: FIRMWAREEXE 0x0034d99c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter13PushAttributeEPKcj
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushAttribute(const char *name, unsigned v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}
// ADDRESS: FIRMWAREEXE 0x0034d9cc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter13PushAttributeEPKcx
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushAttribute(const char *name, int64_t v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}
// ADDRESS: FIRMWAREEXE 0x0034d9fc
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter13PushAttributeEPKcb
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushAttribute(const char *name, bool v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}
// ADDRESS: FIRMWAREEXE 0x0034da2c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter13PushAttributeEPKcd
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushAttribute(const char *name, double v)
{
    char buf[200];
    XMLUtil::ToStr(v, buf, 200);
    PushAttribute(name, buf);
}
// ADDRESS: FIRMWAREEXE 0x0034db2c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter23SealElementIfJustOpenedEv
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::SealElementIfJustOpened()
{
    if (!_elementJustOpened) {
        return;
    }
    _elementJustOpened = false;
    Putc('>');
}
// ADDRESS: FIRMWAREEXE 0x0034dbb8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEx
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(int64_t value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}
// ADDRESS: FIRMWAREEXE 0x0034dbe8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEi
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(int value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}
// ADDRESS: FIRMWAREEXE 0x0034dc14
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEj
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(unsigned value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}
// ADDRESS: FIRMWAREEXE 0x0034dc40
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEb
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(bool value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}
// ADDRESS: FIRMWAREEXE 0x0034dc70
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEf
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(float value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}
// ADDRESS: FIRMWAREEXE 0x0034dc9c
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml210XMLPrinter8PushTextEd
void AlibabaCloud::OSS::tinyxml2::XMLPrinter::PushText(double value)
{
    char buf[200];
    XMLUtil::ToStr(value, buf, 200);
    PushText(buf, false);
}

// --- explicit instantiations: MemPool @0x34e0b0 (2 rows) ---
// SYMBOL-only (no ADDRESS anchor; toml file= this TU):
//   0x0034e0b0 MemPool::MemPool / 0x0034e0dc MemPool::~MemPool.
// 0x0034E0B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27MemPoolC2Ev
// 0x0034E0DC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml27MemPoolD2Ev
// --- explicit instantiations: DynArray (34 rows,
// --- interleaved with MemPoolT below in VA order; not regrouped) ---
// First DynArray rows 0x0034eb00..0x0034eb60; see VA listing.
// 0x0034EB00
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EED2Ev
// 0x0034EB30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EED2Ev
// 0x0034EB60
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE4PushEc
// --- explicit instantiations: MemPoolT (20 rows of
// --- MemPoolT<40/52/56/60>, interleaved in VA order below;
// --- Alloc/Clear/Free rows to 0x0034febc) ---
// 0x0034ED3C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE5AllocEv
// 0x0034EE00
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EEC2Ev
// 0x0034EE28
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EED2Ev
// 0x0034EE58
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EEC2Ev
// 0x0034EEB0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EED2Ev
// 0x0034EF1C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EEC2Ev
// 0x0034EF74
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EED2Ev
// 0x0034EFE0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EEC2Ev
// 0x0034F038
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EED2Ev
// 0x0034F0A4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EEC2Ev
// 0x0034F0FC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EED2Ev
// 0x0034F1FC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE5ClearEv
// 0x0034F254
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE5ClearEv
// 0x0034F2AC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE5ClearEv
// 0x0034F304
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE5ClearEv
// 0x0034F35C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EEC2Ev
// 0x0034F384
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EEC2Ev
// 0x0034F3AC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE7PushArrEi
// 0x0034F3E8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE4PushES4_
// 0x0034F420
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE3PopEv
// 0x0034F44C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIcLi20EE14EnsureCapacityEi
// 0x0034F4B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE5AllocEv
// 0x0034F588
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EE4PushES4_
// 0x0034F5C0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE5AllocEv
// 0x0034F684
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE5AllocEv
// 0x0034F748
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE4PushES6_
// 0x0034F780
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EEC2Ev
// 0x0034F7A8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EED2Ev
// 0x0034F7D8
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EEC2Ev
// 0x0034F800
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EED2Ev
// 0x0034F830
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EEC2Ev
// 0x0034F858
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EED2Ev
// 0x0034F888
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EEC2Ev
// 0x0034F8B0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EED2Ev
// 0x0034F900
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE3PopEv
// 0x0034F94C
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE3PopEv
// 0x0034F998
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE3PopEv
// 0x0034F9E4
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE3PopEv
// 0x0034FA10
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPKcLi10EE14EnsureCapacityEi
// 0x0034FA84
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE4PushES6_
// 0x0034FABC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_7XMLNodeELi10EE14EnsureCapacityEi
// 0x0034FB30
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE4PushES6_
// 0x0034FB68
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE4PushES6_
// 0x0034FBA0
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi40EE5BlockELi10EE14EnsureCapacityEi
// 0x0034FC14
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi52EE5BlockELi10EE14EnsureCapacityEi
// 0x0034FC88
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi56EE5BlockELi10EE14EnsureCapacityEi
// 0x0034FCFC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28DynArrayIPNS1_8MemPoolTILi60EE5BlockELi10EE14EnsureCapacityEi
// 0x0034FD84
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi52EE4FreeEPv
// 0x0034FDEC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi56EE4FreeEPv
// 0x0034FE54
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi40EE4FreeEPv
// 0x0034FEBC
// SYMBOL: _ZN12AlibabaCloud3OSS8tinyxml28MemPoolTILi60EE4FreeEPv
template class DynArray<char, 20>;
template class DynArray<const char *, 10>;
template class DynArray<XMLNode *, 10>;
template class DynArray<MemPoolT<40>::Block *, 10>;
template class DynArray<MemPoolT<52>::Block *, 10>;
template class DynArray<MemPoolT<56>::Block *, 10>;
template class DynArray<MemPoolT<60>::Block *, 10>;
template class MemPoolT<40>;
template class MemPoolT<52>;
template class MemPoolT<56>;
template class MemPoolT<60>;

} // namespace tinyxml2
} // namespace OSS
} // namespace AlibabaCloud
