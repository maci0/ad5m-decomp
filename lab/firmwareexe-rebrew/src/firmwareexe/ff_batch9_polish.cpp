// Consolidated polish TU (5 first-party FUNCTION singletons, -O2
// -std=gnu++11 -ffunction-sections -fno-builtin-bzero; no LIBRARY
// rows bound here — QrencodeApp is first-party UI, not libqrencode).
// Compiling this TU also emits helpers already registered
// LIBRARY (sourceless): _ZNSs4_Rep10_M_disposeERKSaIcE.part.1
// @0x0003288c (68B RELOC; toml note="boost 1.58.0" is stale — the
// symbol is libstdc++ std::string rep dispose, not Boost; toml fix
// outside this TU). region_domains dtor @0x000f7f04 is first-party
// FUNCTION bound in ff_batch9_struct_dtors.cpp (do not rebind here);
// it is not emitted by this TU's 5 anchored bodies (Config decl
// here has no region_domains dtor definition), so count it as a
// neighbour, not a 7th matched row of this TU.
// Archive cross-check 2026-12-14 (rebrew 6.154.0): libstdc++.a
// dry-run also matches _ZNKSt5ctypeIcE8do_widenEc @0x0005dbd0 and
// do_narrow @0x001f3370 (4B EXACT each), which toml mis-tags
// note="Qt 4.8.6" — they are libstdc++ (GCC 4.9.4), not Qt; toml
// correction outside this TU. Bound-flag probe of this TU:
// 7 matched (5 FUNCTION above + the 2 helpers), 0 LIBRARY mis-tags:
//   Config::getRegionDomains 0x000ecc9c | NetworkHot::initShowMsgPage 0x0010d0d4 |
//   QrencodeApp::invertAndAddFive 0x001aa54c | AppClient::timeToString 0x001b199c |
//   NimSendMsgCB 0x00256444
// Re-probed 2026-12-14 (AUTO_FIX, rebrew 6.154.0, bound flags):
// match-lib --dry-run still 7 (5 FUNCTION + dispose; the 7th is
// region_domains dtor @0x000f7f04 bound in ff_batch9_struct_dtors.cpp,
// not emitted here -- see above), 0 new;
// libstdc++.a still 5/170B (ctype pair mis-noted Qt, see above).
// These 5 were never one original TU (STT_FILE per cpp_elf_import.py
// tus): Config::getRegionDomains -> Config.cpp; NetworkHot ->
// networkHot.cpp; QrencodeApp -> qrencodeApp.cpp; AppClient ->
// appClient.cpp; NimSendMsgCB -> nimManager.cpp. .symtab shows each
// contiguous with its owning class cluster (Config 0x000ec934..,
// NetworkHot 0x0010d0d4.., QrencodeApp 0x001aa538..,
// AppClient 0x001b196c.., NimManager 0x00255f48..). They stay here
// only because their -ffunction-sections -fno-builtin-bzero
// overrides differ from the bulk class TUs (e.g.
// app_client.cpp/flashforge_ui.cpp); do not merge into those files
// without re-testing under their flags.
// Bodies below in firmwareExe .symtab VA order; all class decls (shared
// stubs QObject/QWidget/QDialog/Config/GetConfigFile/QLabel plus
// NetworkHot/QrencodeApp/AppClient/NimManager) hoisted above, only
// ADDRESS/SYMBOL bodies follow.
#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include <time.h>
#include <string>

extern "C" void bzero(void *s, unsigned long n);

// ---- Shared stubs, used by every cluster below (declared once) ----
struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // Qt 4.8.6 QMetaObject is 16B on ARM32 (qobjectdefs.h: {superdata,
    // stringdata, data, extradata}); every first-party
    // staticMetaObject is 16B OBJECT GLOBAL in .rodata sec15
    // (e.g. _ZN11MqttManager16staticMetaObjectE @0x3d7398,
    // _ZN9AppClient16staticMetaObjectE @0x3e3770). Enum-only stub
    // was 1B. Only `const QMetaObject*` (metaObject return) and
    // Call are used here, so codegen is unchanged.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};

class QObject {
public:
    // Slot order per _ZTV9AppClient/_ZTV10NimManager (56B): metaObject,
    // qt_metacast, qt_metacall, D2 (slot3 raw word; D1==D2 alias VA),
    // D0, then event/eventFilter/timerEvent/childEvent/customEvent/
    // connectNotify/disconnectNotify (slots 5-11, cf. ff_batch10 stub).
    // Key function (metaObject) is
    // defined in moc_meta_object.cpp, so no vtable is emitted here.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr;
};

class QWidget : public QObject {
};

class QToolButton : public QWidget {
};

// Binary: _ZTI10NetworkHot @0x3dab74 (12B) base is _ZTI7QDialog
// @0x6a17f0; _ZTV10NetworkHot is 264B (57 primary + 5 secondary
// slots). QDialog derives from this TU's
// QWidget stub (vptr + QObjectData* d_ptr = 8B; QWidget adds no
// members, so base size stays 8B) and the explicit pad restores the
// stock 0x14 prefix (QWidgetData etc.), keeping m_wifi at +0x14 / ui
// at +0x18 (ctor _ZN10NetworkHotC1EP7QWidget @0x110478, +0x2c store
// @0x1104a4: str r0,[r4,#24]; initShowMsgPage @0x10d0d4, +0x38 load
// @0x10d10c: ldr r2,[r4,#24]).
class QDialog : public QWidget {
public:
    uint8_t m_qwidgetData[0xc]; // +0x08..+0x13 QWidgetData prefix to stock 0x14 (QWidget adds no members here)
};

namespace ffsdk {
// Canonical 24B (pthread_mutex_t) per _ZN5ffsdk9SingletonI10FanRunInfoE7m_mutexE
// sz24 @0x6a189c (.bss sec26) and ff_batch9_final_o2.cpp pad[0x18] /
// ff_batch7_extra.cpp pthread_mutex_t spellings. Memberless stub was
// 1B, understating sizeof(Config) (0x308 stock: m_mutex +0x2f0 + 0x18;
// getInstance @0xf74ea `movw #776`). Only &m_mutex is used here, so
// codegen is unchanged.
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
}

// Field names per Config::setRegionDomains @0xf47e0 JSON-key loads
// (ff_batch10_net_cloud.cpp/global_domain_manager.cpp: appUrl@0x3adde0,
// sliceWeb@0x3ade04, web@0x3ade10, version@0x39792c, report@0x3ade14
// for +0x00..+0x10). Former api/s1..s4 names followed ff_batch10_small.cpp
// cloud_domain keys not present in firmwareExe .rodata.
struct region_domains {
    std::string appUrl;    // +0x00 (JSON key "appUrl" @0x3adde0)
    std::string sliceWeb;  // +0x04 (JSON key "sliceWeb" @0x3ade04)
    std::string web;       // +0x08 (JSON key "web" @0x3ade10)
    std::string version;   // +0x0c (JSON key "version" @0x39792c)
    std::string report;    // +0x10 (JSON key "report" @0x3ade14)
    ~region_domains() = default;
};

// Canonical Config layout (ff_batch7_controllers.cpp:114 typed:
// m_lastDomainSyncMs +0x288, m_updateTestEnv +0x2a8, m_manualEnvLock
// +0x2a9, m_mutex +0x2f0; ff_batch10_small.cpp:155 same members typed):
// +0x274 .. +0x287 five std::string region-domain slots (ff_batch9_polish
// region_domains above, names per ff_batch10_net_cloud.cpp /
// global_domain_manager.cpp @0xf47e0 loads), +0x288 int64_t
// m_lastDomainSyncMs, +0x2a8 bool m_updateTestEnv, +0x2a9 bool
// m_manualEnvLock, +0x2f0 ffsdk::Mutex m_mutex
// (getRegionDomains @0x000ecc9c: lock at this+0x2f0 via r6=r1+752,
// domains copy at +0x274..+0x288). Typed members below are
// offset-identical to the former raw_prefix/m_domains_raw spans
// (m_domains_raw already covered +0x288/+0x2a8/+0x2a9); the
// region_domains block itself stays raw so m_mutex's offset does
// not depend on sizeof(std::string) under the compiler ABI
// (verified: new-ABI string moves it 0x2f0 -> 0x358).
// Caution: naming m_lastDomainSyncMs/m_updateTestEnv/m_manualEnvLock
// as typed members regressed getRegionDomains 192/192 -> 191/192
// (regAlloc at offset 4), so they stay inside the raw span below;
// only the name is retained in this comment.
class Config {
public:
    uint8_t m_prefix[0x274];
    uint8_t m_domains[0x2f0 - 0x274]; // +0x274 region_domains ... +0x288 m_lastDomainSyncMs, +0x2a8/+0x2a9 flags (raw span, see above)
    ffsdk::Mutex m_mutex; // +0x2f0

    std::string getPrinterLanguage();
    region_domains getRegionDomains();
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec 26, 4B OBJECT); ctor _ZN13GetConfigFileC1Ev @0xf8358
    // stores Config::getInstance() at +0, configFile() @0xf8374 loads
    // [this+0] (cf. ff_batch9_config_str.cpp/flashforge_ui.cpp).
    Config *m_cfg; // +0x00
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

// _ZN6QLabel12setAlignmentE6QFlagsIN2Qt13AlignmentFlagEE (UND in
// firmwareExe .symtab, imported from libQtGui): argument is
// QFlags<Qt::AlignmentFlag> passed by value. The by-value struct has
// the same 4-byte layout/codegen; only the mangled extern type
// matches the UND symbol.
namespace Qt {
enum AlignmentFlag { AlignLeft = 0, AlignVCenter = 0x80, AlignTop = 1, AlignCenter = 0x84 };
}
// Global-scope QFlags matches _ZN6QLabel12setAlignmentE6QFlagsIN2Qt...E
// (Qt4 defines QFlags in global namespace, not Qt::).
template <typename Enum> struct QFlags {
    int i;
    QFlags(Enum f) : i((int)f) {}
    QFlags(int f) : i(f) {}
    // Non-trivial copy/dtor: AAPCS passes QFlags by invisible reference
    // (stack slot), matching initShowMsgPage's str [sp,#4] / r1=sp+4.
    // Mangling is unchanged (copy ctor does not affect parameter type).
    QFlags(const QFlags &o) : i(o.i) {}
    ~QFlags() {}
};

// Stock QLabel derives from QWidget (Qt 4.8.6 qlabel.h); the former
// standalone stub misstated the base (pointer-only use here, so
// codegen unchanged). Only setAlignment is modelled; QWidget above
// already carries the QObject vptr/d_ptr head (8B).
class QLabel : public QWidget {
public:
    void setAlignment(QFlags<Qt::AlignmentFlag> align);
};

// Ui_NetworkHot::setupUi @0x110bec objectName evidence:
// +0x00 widget QWidget, +0x04 hidePasswd QToolButton (PLT 0x2efc8),
// +0x08 name QLabel, +0x0c labelIPAddress QLabel,
// +0x10 password QLabel, +0x14 labelPassword QLabel (all QLabel PLT
// 0x30cd8). Sole TU use: initShowMsgPage() touches +0x14 only
// (setAlignment). Pointer-sized: offset unchanged vs former pad/label.
struct Ui_NetworkHot {
    QWidget *widget;        // +0x00 (setupUi "widget" @0x110cb4)
    QToolButton *hidePasswd; // +0x04 (setupUi "hidePasswd")
    QLabel *name;           // +0x08 (setupUi "name" @0x110e4c)
    QLabel *labelIPAddress; // +0x0c (setupUi "labelIPAddress")
    QLabel *password;       // +0x10 (setupUi "password")
    QLabel *labelPassword;  // +0x14 (setupUi "labelPassword" @0x11102a)
};

// ============================================================
// Remaining class declarations (hoisted; bodies below in VA
// order grouped by owning class: all decls above, only
// ADDRESS/SYMBOL bodies follow. Cross-file consolidation
// of these 5 rows
// (Config/AppClient/NimManager clusters contiguous in .symtab:
// Config 0x000ec934 initRootConfig.. (getManualEnvLock 0x000ecb84 in-cluster), AppClient 0x001b196c clearJobId..,
// NimManager 0x00255f48 doNimSendMsgCB..; even VAs, no Thumb bit)
// is blocked on `rebrew source rehome` refusing targets that do
// not yet define the method and `source binding rebind` refusing
// the replacement as outside the target/shared source discovery
// roots (re-probed 2026-12-14, rebrew 6.154.0, --dry-run:
// `rehome 0x000ecc9c=src/firmwareexe/ff_batch9_config_str.cpp`
// -> "does not define Config::getRegionDomains";
// `rebind 0x000ecc9c src/firmwareexe/ff_batch9_config_str.cpp`
// -> "outside the target/shared source discovery roots") and on
// -fno-builtin-bzero differing from ff_batch10_net_cloud.cpp bulk
// flags; bodies/flags unchanged.)
// ============================================================

// Binary: _ZTI10NetworkHot @0x3dab74 (12B) base _ZTI7QDialog,
// _ZTV10NetworkHot 264B (QDialog-derived: 2 header words + 57
// primary slots + 7-word secondary QWidget group at -8, i.e. 64
// address-point slots total across both groups).
namespace WIFINAMESPACE {
class Wifi;
}

class NetworkHot : public QDialog {
public:
    WIFINAMESPACE::Wifi *m_wifi; // +0x14 (ff_batch7_controllers.cpp
                                 // canonical spelling; pointer-only
                                 // here, so codegen unchanged)
    Ui_NetworkHot *ui; // +0x18

    void initShowMsgPage();
};

// Binary: _ZTI11QrencodeApp base is _ZTI7QWidget (0x6a1188) and
// _ZTV11QrencodeApp is 252B, i.e. QWidget-derived, not standalone.
class QrencodeApp : public QWidget {
public:
    std::string invertAndAddFive(const std::string &str);
};

// Binary: _ZTI9AppClient base is _ZTI7QObject (0x6a14d8),
// _ZTV9AppClient 56B, _ZL28qt_meta_stringdata_AppClient 3352B.
// staticMetaObject decls per canonical include/classes/AppClient.h
// (_ZN9AppClient16staticMetaObjectE @0x3e3770 16B, ExtraData
// @0x3e4ca8 8B); declaration-only here (this TU defines only
// timeToString, so codegen is unchanged, verified by rebrew test).
class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    std::string timeToString(long t);
};

// Canonical NimManager : public QObject per nim_manager.cpp
// (QObject head +0x00..+0x07, m_regInfo +0x08, m_connectStatus
// +0x28, m_kickout +0x29, m_b30 +0x30, m_delayLogin +0x34); only
// the called method is declared here, so offsets are unaffected.
// staticMetaObject decls per canonical include/classes/NimManager.h
// (_ZN10NimManager16staticMetaObjectE @0x3e7788 16B, ExtraData
// @0x3e7990 8B); declaration-only here (no codegen change).
class NimManager : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2];
    void doNimSendMsgCB(std::string s);
};


// --- Config::getRegionDomains ---
// ADDRESS: FIRMWAREEXE 0x000ecc9c
// SYMBOL: _ZN6Config16getRegionDomainsEv
region_domains Config::getRegionDomains()
{
    m_mutex.lock();
    region_domains r = *reinterpret_cast<region_domains *>(m_domains); // +0x274
    m_mutex.unlock();
    return r;
}

// --- NetworkHot::initShowMsgPage ---
// ADDRESS: FIRMWAREEXE 0x0010d0d4
// SYMBOL: _ZN10NetworkHot15initShowMsgPageEv
void NetworkHot::initShowMsgPage()
{
    if (getConfigFile()->configFile()->getPrinterLanguage() == "arabic") {
        ui->labelPassword->setAlignment(QFlags<Qt::AlignmentFlag>(0x82));
    } else {
        ui->labelPassword->setAlignment(QFlags<Qt::AlignmentFlag>(0x81));
    }
}

// --- QrencodeApp::invertAndAddFive ---
// ADDRESS: FIRMWAREEXE 0x001aa54c
// SYMBOL: _ZN11QrencodeApp16invertAndAddFiveERKSs
std::string QrencodeApp::invertAndAddFive(const std::string &str)
{
    std::string res = str;
    for (char &c : res) {
        c = static_cast<char>(~c + 5);
    }
    return res;
}

// --- AppClient::timeToString ---
// ADDRESS: FIRMWAREEXE 0x001b199c
// SYMBOL: _ZN9AppClient12timeToStringEl
std::string AppClient::timeToString(long t)
{
    char buf[32];
    bzero(buf, 32);
    struct tm *tm_info = localtime(&t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    return std::string(buf);
}

// --- NimSendMsgCB ---
// ADDRESS: FIRMWAREEXE 0x00256444
// SYMBOL: _Z12NimSendMsgCBPKcPKv
void NimSendMsgCB(const char *json_extension, const void *user_data)
{
    NimManager *mgr = static_cast<NimManager *>(const_cast<void *>(user_data));
    mgr->doNimSendMsgCB(std::string(json_extension));
}
