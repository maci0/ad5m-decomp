// Singleton<FanRunInfo>::instance TU (1 row: 0x000cc92c, WEAK, 94B,
// -O2 -std=gnu++11). Name says o0_sdk_o2 for historical reasons; the sole
// row carries -O2 overrides in rebrew-functions.toml, so this file must
// not be merged with -O0 ffsdk TUs (ffsdk.cpp/ff_batch9_o0_sdk*.cpp).
// TU boundary (consolidation review): single weak instantiation,
// not a class-owned TU. Verified in firmwareExe .symtab (nm -S):
// instance() 0xcc92c (0x5e B, WEAK) sits between
// RecoveryPrintInfo::~RecoveryPrintInfo 0xcc87c (0xb0 B) and
// QtLog::QtLog 0xcc98c (0x18c B) -- neighbour-owned weak emission,
// no contiguous FanRunInfo TU to rejoin; kept standalone with its
// FanRunInfo/Mutex layout evidence, shared with
// ff_batch8_singletons.cpp's Singleton template.
// Attribution: first-party ffsdk weak instantiation (not a library
// row). Sole row 0x000cc92c (94B RELOC) is kind="FUNCTION" in
// rebrew-functions.toml; std::unique_ptr/FanRunInfo it instantiates
// stays a library row in its own libstdc++ TUs — do not retag here.
// Consolidation recheck 2026-12-15 (rebrew 6.154.0): sole row has
// no ADDRESS anchor here (explicit instantiation; anchor lives in
// toml, cf. ff_batch8_singletons.cpp), so per-file `rebrew test`
// resolves it RELOC-NORMALIZED MATCH 94/94B by symbol; self-rehome
// still refuses C++ methods and sibling Singleton TUs carry
// different instantiations/flags, so no merge/rename is taken.
// Keep `-O2` separate from -O0 ffsdk TUs; bodies unchanged.
#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <memory>

namespace ffsdk {

// Canonical layout (ffsdk.cpp:295): sole member is pthread_mutex_t,
// 24B on ARM32 (matches Singleton<FanRunInfo>::m_mutex symtab sz24
// @0x6a189c below). Decl-only here: instance() uses the address only.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};

class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};

} // namespace ffsdk

// Canonical layout (ff_batch7_extra.cpp FanRunInfo, ctor
// _ZN10FanRunInfoC1Ev @0x184b3c; flashforge_ui.cpp FanRunInfo): 12 bools
// +0x00..+0x0b, then m_mutex at +12 (ctor stores at +12, clears
// +0x00..+0x03/+0x05..+0x09/+0x0b, leaves +0x04/+0x0a untouched;
// verified objdump 0x184b40-0x184b5c). Only evidencable names kept:
// b2=chamberFan (flashforge_ui.cpp getFanInfo()->chamberFan),
// b4=light (+0x04; ff_batch10_net_cloud.cpp getFanInfo()->light,
// RELOC-verified; ff_batch10_ui_core.cpp spells same slot ledOn),
// b10=tvocFanOn (+0x0a; serial_object.cpp/flashforge_ui.cpp
// FanRunInfo::tvocFanOn; ff_batch10_ui_core.cpp FanInfoData puts
// tvocFanOn at +0x05 in a different struct, not this one),
// b5=loopFanOn (+0x05; SerialObject::openInternalLoopFan/
// openExternalLoopFan @0xbbdd4/0xbbc28 and closeLoopFan @0xbbf80
// write getFanInfo()->b5 (serial_object.cpp bodies, RELOC-verified
// via ADDRESS anchors); Home::getTemperature/Print::
// checkTvocFan read [getFanInfo(),#5] to gate loop-fan UI).
// Canonical spelling: this TU only (other TUs keep b5 spelling;
// offsets identical, names TU-local -- do not rename those).
// Offset pin (all 1B bools, m_mutex@+0x0c): no 2B/4B member may
// be introduced here without shifting m_mutex/sizeof.
class FanRunInfo {
public:
    bool b0;        // +0x00
    bool b1;        // +0x01
    bool chamberFan; // +0x02 (b2)
    bool b3;        // +0x03
    bool light;     // +0x04 (b4; ledOn in ff_batch7_extra/ff_batch10_ui_core)
    bool loopFanOn; // +0x05 (b5; open/closeLoopFan write, see header)
    bool b6;        // +0x06
    bool b7;        // +0x07
    bool b8;        // +0x08
    bool b9;        // +0x09
    bool tvocFanOn; // +0x0a (b10)
    bool b11;       // +0x0b
    ffsdk::Mutex m_mutex; // +12
    FanRunInfo();
    ~FanRunInfo();
};
// ILP32-only pin (LP64 host widens pthread_mutex_t; cf. ff_batch9_moc03.cpp).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char FanRunInfo_size_must_be_0x24[sizeof(FanRunInfo) == 0x24 ? 1 : -1];
#endif

namespace std {
template <>
struct default_delete<FanRunInfo> {
    // noinline: stock calls the out-of-line clone
    // _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.N
    __attribute__((noinline)) void operator()(FanRunInfo *p) const {
        delete p;
    }

};
} // namespace std

namespace ffsdk {

template <typename T>
class Singleton {
public:
    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
    static T *instance();
};

template <typename T>
Mutex Singleton<T>::m_mutex;

template <typename T>
std::unique_ptr<T> Singleton<T>::m_instance;

// Static names/offsets verified in firmwareExe .symtab/.bss (sec 26,
// UNIQUE): _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE @0x006a189c sz24
// (= Mutex pthread_mutex_t above), _ZN5ffsdk9SingletonI10FanRunInfoE10m_instanceE
// @0x006a18b4 sz4 (= unique_ptr sole member); guards _ZGV...7m_mutexE
// @0x006a188c sz4 and _ZGV...10m_instanceE @0x006a1890 sz4; instance()
// _ZN5ffsdk9SingletonI10FanRunInfoE8instanceEv @0x000cc92c sz94 WEAK.
// (disasm @0xcc92c loads instance via 0x6a18b4, mutex via 0x6a189c).
template <typename T>
T *Singleton<T>::instance()
{
    if (!Singleton<T>::m_instance) {
        MutexLocker locker(&Singleton<T>::m_mutex);
        if (!Singleton<T>::m_instance) {
            Singleton<T>::m_instance.reset(new T());
        }
    }
    return Singleton<T>::m_instance.get();
}

// 0x000cc92c ffsdk::Singleton<FanRunInfo>::instance (explicit
// instantiation is not a definition, so no ADDRESS anchor here -
// anchor lives in rebrew-functions.toml, cf. ff_batch8_singletons.cpp)
template FanRunInfo *Singleton<FanRunInfo>::instance();

} // namespace ffsdk
