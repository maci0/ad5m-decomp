#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>

// TU layout (class-owned consolidation, one section per owner):
// Config (stock Config.cpp) declarations are listed in the VA order
// of the bodies defined here, 0x000ec934..0x000f747c (getInstance
// 0x000f747c directly after initFlashCloudConfig 0x000f3e28, its
// stock neighbour); Config bodies follow in strict VA order under a
// single "// --- Config ---" banner. The foreign-class tail follows
// all Config bodies, one section per owner in VA order
// (PolarClient 0x00168bfc, AppPostStatus dtor 0x001d1bbc, OrcaServer
// 0x001e80e4..0x001e8174), its VAs postdating Config. Its class
// declarations are grouped before the tail bodies in the same VA
// order (helpers GetConfigFile/MainWindow first, then PolarClient,
// AppPostStatus, OrcaServer); bodies stay in VA order. The
// GetConfigFile declaration lives with that tail
// (m_cfg slot only; no body/call in this TU -- configFile() stays
// in its owning TUs). Cross-file split of the stock Config.cpp TU
// (siblings in ff_batch7_controllers.cpp etc.) stays binding-owned
// (this TU layout change moves no VA between files; rebrew rehome
// out of scope for this pass). All rows share this TU's stored -O2
// flags (no Qt include path; local stubs below mirror
// ff_batch11_mainwindow.cpp). Bodies unchanged; no function
// crosses files.
// Binding ledger: 47 ADDRESS rows here vs 46 file=-bound toml rows
// (getInstance is RELOC name-bound, no file= row). The bodies of
// initLogConfig (matched in config_w10.cpp) and of
// getSelectExtruderTemp/setOffsetBuild/getOffsetBuild (matched in
// config_w8.cpp) are near-miss copies without an ADDRESS row: a
// second row here shadows the matched one, because
// build-firmwareexe.py keeps the last file per VA. Do not add file=
// rows by hand (rebrew-functions.toml is tool-owned).
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (46 file= FUNCTION/RELOC rows, 10262B;
// Config/PolarClient/AppPostStatus/OrcaServer first-party bodies,
// never LIBRARY -- Qt 4.8.6 stubs below are DT_NEEDED surface, and
// the 4 near-miss copies above are first-party bodies,
// not library clusters). Toolchain-archive probes (libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B still untomled,
// libgcc.a/libsupc++.a 0); upstream source-dir dry-runs zlib
// 29/-O3, libqrencode 32/-O2, librtmp 56/-O2, paho-mqtt-c
// 156/-O3 -fPIC -- all already LIBRARY -- touch none of this TU's
// VAs. Do not hand-edit toml.
// Local Qt stubs (mirrors ff_batch11_mainwindow.cpp / ff_batch9_final_o2.cpp
// pattern): this TU's stored cflags carry no Qt include path, and the real
// qdebug.h inline ~QDebug teardown does not match firmwareExe, which calls
// _ZN6QDebugD1Ev out-of-line after the streamed operands. Mangled names
// below match the real Qt 4.8.6 symbols referenced by the binary.
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg, QtSystemMsg };
namespace Qt { enum CaseSensitivity { CaseInsensitive, CaseSensitive }; }

template<typename Enum>
class QFlags {
    int i;
public:
    typedef Enum enum_type;
    inline QFlags() : i(0) {}
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(const QFlags &f) : i(f.i) {}
    inline QFlags &operator=(const QFlags &f) { i = f.i; return *this; }
    inline operator int() const { return i; }
};
// Former QFlag stub dropped as dead: no use in this TU (QFlags
// template above is the used spelling; Qt's QFlag=int alias type
// is not referenced by any body/call here).
class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0x0000, ReadOnly = 0x0001, WriteOnly = 0x0002,
        ReadWrite = ReadOnly | WriteOnly, Append = 0x0004, Truncate = 0x0008,
        Text = 0x0010, Unbuffered = 0x0020 };
    typedef QFlags<OpenModeFlag> OpenMode;
};

class QChar {
public:
    unsigned short uc;
    QChar();
    QChar(char c);
    QChar(unsigned short u) : uc(u) {}
};

class QString {
public:
    struct Data {
        int ref;
        int alloc, size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
        // Qt 4.8.6 qstring.h:604 Data::ref is QBasicAtomicInt
        // (qbasicatomic.h:102-103 ref()/deref()); upstream returns
        // newValue != 0 (qatomic_armv6.h:113-149 ldrex/add|sub/strex
        // loop: ref() !=0, deref() !=0), so ~QString's
        // `if (!d->ref.deref()) free(d)` (qstring.h:880) frees only
        // when the count reaches 0. This stub spells the upstream
        // ldrex/strex loop with __atomic fetch-op builtins (zero
        // inline asm; relaxed emits the same loop with no dmb).
        // The near-miss copies differ in size either way (see
        // ~QString below), so no inline asm is warranted here.
        __attribute__((always_inline)) inline bool deref() {
            return __atomic_sub_fetch(&ref, 1, __ATOMIC_RELAXED) != 0;
        }
        inline void ref_atomic() {
            (void)__atomic_add_fetch(&ref, 1, __ATOMIC_RELAXED);
        }
    };
    static Data shared_null;
    Data *d;
    QString() : d(&shared_null) { d->ref_atomic(); }
    QString(const QString &o) : d(o.d) { d->ref_atomic(); }
    // Upstream Qt 4.8.6 qstring.h:880 verbatim negated form;
    // always_inline here (stub-only) so the deref loop inlines
    // at this TU's max-inline-insns-single=9 as in stock in the
    // mainline. Measured 2026-12-15 (rebrew test, this TU):
    // getSelectExtruderTemp 57 vs 298B (candidate reuses r4 for
    // from/result, stock keeps from in r6; rebrew reports the
    // 298B denominator -- the .symtab size is 316B, so the row
    // is understated by 18B in the test harness view).
    // initLogConfig (62 vs 148B) and
    // set/getOffsetBuild (41/30 vs 368/326B) do not
    // match with this stub: stock inlines the
    // std::string/QDebug temporaries' dtors in the mainline
    // but calls them out-of-line in EH landings, a split no
    // single inline spelling reproduces at budget=9 (plain
    // inline ~QString calls it in the mainline; always_inline
    // inlines it in EH too).
    // --param max-inline-insns-single=12 inlines the
    // std::string _M_dispose in initLogConfig's mainline
    // (recorded probe: 248 vs 222B, EH still .part.0; current
    // budget=9 candidate is 62B per rebrew test) but regresses sibling
    // rows at this TU's stored budget=9, and GCC 4.9
    // optimize()/pragma cannot set --param per-function, so
    // the fix is a toml cflags change (rebrew metadata),
    // not a source change.
    __attribute__((always_inline)) ~QString() { if (!d->deref()) free(d); }
    static QString fromAscii(const char *str, int size = -1);
    static void free(Data *data);
    inline int size() const { return d->size; }
    int indexOf(QChar c, int from = 0, Qt::CaseSensitivity cs = Qt::CaseSensitive) const;
    QString mid(int from, int n = -1) const;
    int toInt(bool *ok = 0, int base = 10) const;
};

class QTextStreamPrivate;
class QTextStream {
    // Qt 4.8.6 qtextstream.h: virtual ~QTextStream() + sole private
    // QScopedPointer<QTextStreamPrivate> d_ptr = 8B on ARM32 (vptr
    // +0x00, d_ptr +0x04). Stock QDebug::Stream alloc 24B (buffer +8,
    // ref +12, type +16, space +20) proves ts is 8B with the same
    // layout; the former char storage[8] misstated the type (cf.
    // ff_batch7_net.cpp storage[8]). No body here touches d_ptr
    // directly (ctor/dtor/operator<< are out-of-line), so codegen
    // is unchanged.
    QTextStreamPrivate *d_ptr; // +0x04 (canonical typed spelling per
                 // ff_batch10_serial_free2.cpp/ff_batch10_camera.cpp;
                 // same 4B slot, decl-only use here)
public:
    QTextStream(QString *string, QFlags<QIODevice::OpenModeFlag> openMode);
    virtual ~QTextStream();
    QTextStream &operator<<(const QString &string);
    QTextStream &operator<<(char c);
};

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    // Plain inline (not always_inline): with always_inline the
    // Stream alloc inlines on top of the always_inline ~QString
    // EH copies and set/getOffsetBuild overshoot; plain inline
    // keeps every other row in this TU byte-identical.
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    // qdebug.h:93 verbatim (no __builtin_expect upstream); the
    // expect(0) marked the post-<< path cold and flipped the
    // ~QString free layout away from stock cbnz-skip form.
    __attribute__((always_inline)) inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    __attribute__((always_inline)) inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
};
__attribute__((always_inline)) inline QDebug qDebug() { return QDebug(QtDebugMsg); }

class QMutexData;
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
    // Stock QMutex is 4B: upstream Qt 4.8.6 qmutex.h sole private
    // member is `QMutexData *d` (4B on ARM32); guard+mutex in
    // getInstance proves it: guard @0x6a1f98, mutex @0x6a1f9c
    // (4B slot), singletonConfig @0x6a1fa0.
    // Cross-TU canonical spelling ff_batch7_net.cpp /
    // global_domain_manager.cpp: same `QMutexData *d` (was void*,
    // identical 4B size/codegen); ff_batch7_extra.cpp omits the
    // member (1B empty-class size) but never takes sizeof a
    // QMutex, so its stub-object codegen is unaffected there.
    QMutexData *d;
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp/ff_batch8_config_get.cpp: one
// pthread_mutex_t (24B on ARM32). Same size as the former opaque
// pad[0x18], so Config m_mutex stays at +0x2f0.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};
}

namespace Json {
class Value {
public:
    // Flat canonical jsoncpp Value layout (jsoncpp.cpp Value /
    // ff_batch8_config_get.cpp Value m_value[0x18] view): ValueHolder
    // union +0x00 (8B), bits_ +0x08, comments_ +0x0c, start_ +0x10,
    // limit_ +0x14; sizeof 0x18 ARM32. This TU only passes Value
    // temporaries / raw-slot copies (Config raw Json slots stay
    // 0x18B raw views), so typed members are decl-only here and
    // codegen is unchanged.
    class CZString {
    public:
        const char *cstr_;
        unsigned int storage_;
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_; // canonical (jsoncpp.cpp / OSS twins); was void*, same 4B union slot
    } value_; // +0x00
    struct {
        unsigned int value_type_ : 8; // +0x08
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_; // +0x0c (canonical; was void*, same 4B)
    ptrdiff_t start_; // +0x10
    ptrdiff_t limit_; // +0x14 (sizeof(Value)==0x18)
    Value(int v);
    Value(double v);
    Value(unsigned long long v);
    Value(const std::string &v);
    Value(const Value &other);
    ~Value();
    bool isMember(const char *key) const;
    Value &operator[](const char *key);
    Value &operator=(Value &&other);
    Value &operator=(const Value &other);
    std::string asString() const;
    double asDouble() const;
    int asInt() const;
    void clear();
};
}

class Config {
public:
    static Config *m_singletonConfig;
    // Union overlay (pattern per ff_batch8_config_get.cpp:54):
    // raw[] stays the sole byte view every body below accesses via
    // raw+off, so codegen is byte-identical; the typed view names
    // every slot those accesses prove (this TU: raw+0x1c/0xc8..0x290
    // string/int/bool fields; ff_batch8_config_get/set.cpp getters/
    // setters: +0x18 logLevel, +0x38..0x9d general bools/ints,
    // +0x140 camera, +0x160 network bools, +0x190 left-extruder
    // floats, +0x268 platform urls, +0x288 domain sync). Json::Value
    // slots stay 0x18B raw views (Value pad above) and std::string
    // slots stay 4B raw views: sizeof(std::string) is ABI-dependent (old-ABI 4B
    // spacing here; new-ABI would move m_mutex 0x2f0->0x358, cf.
    // ff_batch8_config_get.cpp:58), so typed string members would
    // shift later offsets. sizeof(Config)==0x308 either way.
    union {
        uint8_t raw[0x2f0];
        struct {
            uint8_t m_root_raw[0x18];                       // +0x000 (24B)
            int m_logLevel;                           // +0x018
            uint8_t m_logSaveDir_raw[4];              // +0x01c std::string slot
            uint8_t m_logJson_raw[0x18];                    // +0x020
            bool m_leftFilamentDetect;                // +0x038
            bool m_rightFilamentDetect;               // +0x039
            bool m_buzzerStatus;                      // +0x03a
            bool m_ledStatus;                         // +0x03b
            uint8_t m_lanCode_raw[4];                 // +0x03c std::string slot
            double m_extruderCalibrationValue;        // +0x040
            float m_filamentCumulative;               // +0x048
            int m_nozzleTempDifferentValue;           // +0x04c
            int m_printerTotalTime;                   // +0x050
            int m_xyzProtectTotalTime;                // +0x054
            uint8_t m_printerLanguage_raw[4];         // +0x058 std::string slot
            uint8_t m_printerSerialNumber_raw[4];     // +0x05c std::string slot
            uint8_t m_printerName_raw[4];             // +0x060 std::string slot
            uint8_t m_selectExtruder_raw[4];          // +0x064 std::string slot
            uint8_t m_printerLocalName_raw[4];        // +0x068 std::string slot
            uint8_t m_extruderTypeInfo_raw[4];        // +0x06c std::string slot
            uint8_t m_fileModifyTime_raw[4];          // +0x070 std::string slot
            int m_brightness;                         // +0x074
            bool m_fanStatus;                         // +0x078
            uint8_t pad_079_[0x3];                    // +0x079..0x07b
            int m_fanSpeed;                           // +0x07c
            bool m_guideStatus;                       // +0x080
            bool m_firstBuild;                        // +0x081
            uint8_t pad_082_[0x2];                    // +0x082..0x083
            int m_extruderLight;                      // +0x084
            int m_keepTempTime;                       // +0x088
            int m_offsetBuild;                        // +0x08c
            int m_powerDelayTime;                     // +0x090
            bool m_recoverStatus;                     // +0x094
            bool m_powerStatus;                       // +0x095
            bool m_lcdProtect;                        // +0x096
            bool m_airStatus;                         // +0x097
            bool m_autoCalibratonEveryPrint;          // +0x098
            bool m_autoCalibratonAppData;             // +0x099
            bool m_internalFilter;                    // +0x09a
            bool m_externalFilter;                    // +0x09b
            bool m_checkZFrist;                       // +0x09c
            bool m_checkAppFrist;                         // +0x09d
            uint8_t pad_09e_[0x2];                    // +0x09e..0x09f
            float m_levelPrintPointZ;                 // +0x0a0
            uint8_t pad_0a4_[0x4];                    // +0x0a4..0x0a7
            unsigned long long m_cmdLastMsgId;        // +0x0a8
            uint8_t m_generalJson_raw[0x18];                // +0x0b0
            bool m_flashCloudStatus;                  // +0x0c8
            uint8_t pad_0c9_[0x3];                    // +0x0c9..0x0cb
            uint8_t m_flashCloudAccount_raw[4];       // +0x0cc std::string slot
            uint8_t m_flashCloudRegCode_raw[4];       // +0x0d0 std::string slot
            uint8_t m_flashCloudServerUrl_raw[4];     // +0x0d4 std::string slot
            uint8_t m_flashCloudJson_raw[0x18];             // +0x0d8
            bool m_polarCloudStatus;                  // +0x0f0
            uint8_t pad_0f1_[0x3];                    // +0x0f1..0x0f3
            uint8_t m_polarCloudAccount_raw[4];       // +0x0f4 std::string slot
            uint8_t m_polarCloudPINCode_raw[4];       // +0x0f8 std::string slot
            uint8_t m_polarCloudSerialNo_raw[4];      // +0x0fc std::string slot
            uint8_t m_polarCloudJson_raw[0x18];             // +0x100
            bool m_printerOsStatus;                   // +0x118
            uint8_t pad_119_[0x3];                    // +0x119..0x11b
            uint8_t m_printerOsCode_raw[4];           // +0x11c std::string slot
            uint8_t m_printerOsToken_raw[4];          // +0x120 std::string slot
            uint8_t pad_124_[0x4];                    // +0x124..0x127
            uint8_t m_printerosCloudJson_raw[0x18];         // +0x128
            float m_cameraDelay;                      // +0x140
            bool m_cameraStatus;                      // +0x144
            bool m_cameraVideoStatus;                 // +0x145
            uint8_t pad_146_[0x2];                    // +0x146..0x147
            uint8_t m_cameraInfoJson_raw[0x18];             // +0x148
            bool m_wifiHotspotStatus;                 // +0x160
            bool m_wifiStationStatus;                 // +0x161
            bool m_ethernetStatus;                  // +0x162
            bool m_lanModeStatus;                   // +0x163
            bool m_networkUdhcpcStatus;               // +0x164
            bool m_networkManualStatus;               // +0x165
            uint8_t pad_166_[0x2];                    // +0x166..0x167
            uint8_t m_networkIp_raw[4];               // +0x168 std::string slot
            uint8_t m_networkGateway_raw[4];          // +0x16c std::string slot
            uint8_t m_networkNetmask_raw[4];          // +0x170 std::string slot
            uint8_t m_networkDns_raw[4];              // +0x174 std::string slot
            uint8_t m_networkJson_raw[0x18];                // +0x178
            float m_leftExtruderXOffset;              // +0x190
            float m_leftExtruderYOffset;              // +0x194
            float m_leftExtruderZOffset;              // +0x198
            float m_zProbeOffset;                     // +0x19c
            uint8_t m_leftExtruderOffsetJson_raw[0x18];     // +0x1a0
            bool m_webConsoleFirst;                   // +0x1b8
            uint8_t pad_1b9_[0x3];                    // +0x1b9..0x1bb
            uint8_t m_webConsoleUser_raw[4];          // +0x1bc std::string slot
            uint8_t m_webConsolePass_raw[4];          // +0x1c0 std::string slot
            uint8_t pad_1c4_[0x4];                    // +0x1c4..0x1c7
            uint8_t m_webConsoleJson_raw[0x18];             // +0x1c8
            // Web-console-info block (initWebConsoleInfo @0xec878,
            // ff_batch8_config_set.cpp canonical): string slots
            // +0x1e0/1e4/1e8, int[7] +0x1ec, int +0x208, string
            // +0x20c/210/214, int +0x218 (=200), string +0x21c
            // ("success"), int +0x220, string +0x224. Names offset-
            // indexed per sibling (no .symtab getter names them);
            // typed view only, raw[] remains sole access path.
            uint8_t m_info_str_1e0_raw[4];            // +0x1e0 std::string slot
            uint8_t m_info_str_1e4_raw[4];            // +0x1e4 std::string slot
            uint8_t m_info_str_1e8_raw[4];            // +0x1e8 std::string slot
            int m_info_int_1ec[7];                    // +0x1ec..0x207
            int m_info_int_208;                       // +0x208
            uint8_t m_info_str_20c_raw[4];            // +0x20c std::string slot
            uint8_t m_info_str_210_raw[4];            // +0x210 std::string slot
            uint8_t m_info_str_214_raw[4];            // +0x214 std::string slot
            int m_info_int_218;                       // +0x218 (=200)
            uint8_t m_info_str_21c_raw[4];            // +0x21c std::string slot ("success")
            int m_info_int_220;                       // +0x220
            uint8_t m_info_str_224_raw[4];            // +0x224 std::string slot
            int m_filamentType;                       // +0x228
            uint8_t m_filament_raw[4];                // +0x22c std::string slot
            uint8_t m_filamentConfigJson_raw[0x18];         // +0x230
            uint8_t m_userName_raw[4];                // +0x248 std::string slot
            uint8_t m_userImage_raw[4];               // +0x24c std::string slot
            uint8_t m_appUserInfoJson_raw[0x18];            // +0x250
            uint8_t m_platformAppUrl_raw[4];          // +0x268 std::string slot
            uint8_t m_platformHealthxUrl_raw[4];      // +0x26c std::string slot
            uint8_t m_platformBootstrapUrl_raw[4];    // +0x270 std::string slot
            uint8_t m_platformAppUrlCopy_raw[4];      // +0x274 std::string slot (region_domains s0 cloud_domain, ff_batch8_config_set.cpp)
            uint8_t m_mqttDomain_raw[4];              // +0x278 std::string slot (region_domains s1 mqtt_domain)
            uint8_t m_ossDomain_raw[4];               // +0x27c std::string slot (region_domains s2 oss_domain)
            uint8_t m_cdnDomain_raw[4];               // +0x280 std::string slot (region_domains s3 cdn_domain)
            uint8_t m_apiDomain_raw[4];               // +0x284 std::string slot (region_domains s4 api_domain)
            long long m_lastDomainSyncMs;             // +0x288
            uint8_t m_platformJson_raw[0x18];               // +0x290
            bool m_updateTestEnv;                     // +0x2a8
            bool m_manualEnvLock;                     // +0x2a9
            uint8_t pad_2aa_[0x46];                   // +0x2aa..0x2ef
        } typed;
    };
    ffsdk::Mutex m_mutex; // +0x2f0 (last member; lock/unlock take this address)

    // Method declarations in the VA order of the bodies defined in
    // this TU below (0x000ec934..0x000f747c), then declarations for
    // sibling-TU bodies (ff_batch8_config_get/set.cpp etc.). Config
    // has no virtuals, so declaration order does not affect codegen.
    void initRootConfig();
    std::string getLogSaveDir();
    void initLogConfig();
    std::string getFileModifyTime();
    std::string getSelectExtruder();
    int getSelectExtruderTemp();
    void setExtruderCalibrationValue(double v);
    double getExtruderCalibrationValue();
    void setPrinterTotalTime(int v);
    void setCmdLastMsgId(unsigned long long v);
    std::string getPrinterLanguage();
    std::string getPrinterSerialNumber();
    std::string getWebConsoleUser();
    std::string getWebConsolePass();
    void initWebConsoleConfig();
    std::string getPrinterName();
    void setXYZProtectTotalTime(int v);
    std::string getFlashCloudRegCode();
    std::string getFlashCloudServerUrl();
    std::string getPolarCloudAccount();
    std::string getPolarCloudPINCode();
    std::string getPolarCloudSerialNo();
    void initPolarCloudConfig();
    std::string getPrinterOsCode();
    std::string getPrinterOsToken();
    void initPrinterosCloudConfig();
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
    void initNetworkConfig();
    std::string getPrinterLocalName();
    std::string getExtruderTypeInfo();
    std::string getLanModeCode();
    void setFilament(std::string v);
    std::string getFilament();
    void setFilamentType(int v);
    void initFilamentConfig();
    void setUserInfo(const std::string &thum, const std::string &name);
    std::string getUserName();
    std::string getUserImage();
    void initAppUserInfoConfig();
    void setOffsetBuild(int v);
    int getOffsetBuild();
    std::string getFlashCloudAccount();
    void initFlashCloudConfig();
    static Config *getInstance();

    // Sibling-TU declarations (bodies in ff_batch8_config_get.cpp /
    // ff_batch8_config_set.cpp / ff_batch7_controllers.cpp etc.):
    int getLogLevel();
    void setLogLevel(int v);
    void writeToConfig();
    Config();
    int getFilamentType();
    bool getWebConsoleFirst();
    void setWebConsoleFirst(bool v);
    bool getPrinterOsStatus();
    void setPrinterOsStatus(bool v);
    bool getPolarCloudStatus();
    void setPolarCloudStatus(bool v);
    bool getFlashCloudStatus();
    void setFlashCloudStatus(bool v);
    bool getWifiHotspotStatus();
    bool getWifiStationStatus();
    bool getEthernetStatus();
    bool getNetworkUdhcpcStatus();
    bool getLanModeStatus();
    void setWifiHotspotStatus(bool v);
    void setWifiStationStatus(bool v);
    void setEthernetStatus(bool v);
    void setNetworkUdhcpcStatus(bool v);
    void setNetworkManualStatus(bool v);
    void setLanModeStatus(bool v);
    bool getCameraVideoStatus();
    void setLogSaveDir(const std::string &v);
    void setFileModifyTime(const std::string &v);
    void setSelectExtruder(const std::string &v);
    void setPrinterLanguage(const std::string &v);
    void setPrinterSerialNumber(const std::string &v);
    void setPrinterName(const std::string &v);
    void setFlashCloudRegCode(const std::string &v);
    void setFlashCloudServerUrl(const std::string &v);
    void setPolarCloudAccount(const std::string &v);
    void setPolarCloudPINCode(const std::string &v);
    void setPolarCloudSerialNo(const std::string &v);
    void setPrinterLocalName(const std::string &v);
    void setExtruderTypeInfo(const std::string &v);
    void setLanModeCode(const std::string &v);
    void setFlashCloudAccount(const std::string &v);
    void setWebConsoleUser(const std::string &v);
    void setWebConsolePass(const std::string &v);
    void setPrinterOsCode(const std::string &v);
    void setPrinterOsToken(const std::string &v);
    void setNetworkIp(const std::string &v);
    void setNetworkGateway(const std::string &v);
    void setNetworkNetmask(const std::string &v);
    void setNetworkDns(const std::string &v);
};

Config *Config::m_singletonConfig;

// Stock Config.cpp .bss (symtab): file-local _ZL9ICON_PATH (4B) and
// _ZStL8__ioinit (1B) precede the getInstance guard; the five
// static-member URL strings (TEST_BOOTSTRAP_URL @0x6a1f7c et al.,
// defined in ff_batch10_small.cpp) place the .LANCHOR0 base 0x1c
// below the guard in the linked image. GCC anchors getInstance's
// guard/mutex/singleton at .LANCHOR0, so with only those three
// objects the offsets collapse to 0/4/8 and Thumb-2 picks narrow
// adds/mov encodings (148B vs stock 156B). This 0x1c TU-local pad
// (same pattern as ff_batch10_serial_free.cpp's
// psm_bss_pad_before_guard) restores the stock anchor offsets
// (guard +0x1c, mutex +0x20, singleton +0x24) and wide encodings.
static char config_bss_pad_before_guard[0x1c];
static void __attribute__((used)) touch_config_bss_pad()
{
    config_bss_pad_before_guard[0] = 1;
}

// --- Config (0x000ec934..0x000f747c) ---
// ADDRESS: FIRMWAREEXE 0x000ec934
void Config::initRootConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root.clear();
    root["log"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x020));
    root["general"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x0b0));
    root["flashcloud"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x0d8));
    root["polarcloud"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x100));
    root["cameraInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x148));
    root["network"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x178));
    root["leftExtruderOffset"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x1a0));
    root["webConsole"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x1c8));
    root["FilamentInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x230));
    root["AppUserInfo"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x250));
    root["platform"] = Json::Value(*reinterpret_cast<Json::Value *>(raw + 0x290));
}

// ADDRESS: FIRMWAREEXE 0x000ed5ac
std::string Config::getLogSaveDir()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x020);
    if (j.isMember("logSaveDir")) {
        *reinterpret_cast<std::string *>(raw + 0x01c) = j["logSaveDir"].asString();
    } else {
        m_mutex.unlock();
        setLogSaveDir("/opt/test.log");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x01c);
}

// SUPERSEDED: moved to config_w10.cpp (FIRMWAREEXE 0x000ed67c _ZN6Config13initLogConfigEv)
void Config::initLogConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("log")) {
        *reinterpret_cast<Json::Value *>(raw + 0x020) = root["log"];
        (void)getLogLevel();
        (void)getLogSaveDir();
    } else {
        setLogLevel(1);
        setLogSaveDir(std::string("/opt/test.log"));
    }
}

// ADDRESS: FIRMWAREEXE 0x000ed7e8
std::string Config::getFileModifyTime()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("modifyTime")) {
        *reinterpret_cast<std::string *>(raw + 0x070) = j["modifyTime"].asString();
    } else {
        m_mutex.unlock();
        setFileModifyTime("202001010101.01");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x070);
}

// ADDRESS: FIRMWAREEXE 0x000ee190
std::string Config::getSelectExtruder()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("extruderType")) {
        *reinterpret_cast<std::string *>(raw + 0x064) = j["extruderType"].asString();
    } else {
        m_mutex.unlock();
        setSelectExtruder("0.4-300");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x064);
}

// SUPERSEDED: near-miss copy, matched in config_w8.cpp
// (FIRMWAREEXE 0x000ee260 _ZN6Config21getSelectExtruderTempEv)
int Config::getSelectExtruderTemp()
{
    // Stock (0xee260) locks m_mutex around the whole body, including
    // the nested getSelectExtruder() call (which unlocks/relocks only
    // on its setSelectExtruder("0.4-300") fallback path).
    m_mutex.lock();
    std::string tmp = getSelectExtruder();
    QString s = QString::fromAscii(tmp.c_str(), tmp.size());
    if (s.size() == 7) {
        // Stock @0xee260 spells this as one nested mid() call: the
        // first indexOf's QChar temp lives at sp+4, s.size() is
        // loaded into r4 before the second indexOf (QChar at sp+8),
        // and from (indexOf+1) is kept in r6 across the second call.
        // Named from/to locals reuse one QChar slot / r4 instead.
        int result = s.mid(s.indexOf(QChar('-'), 0, Qt::CaseSensitive) + 1,
                           s.size() - s.indexOf(QChar('-'), 0, Qt::CaseSensitive) - 1).toInt(0, 10);
        m_mutex.unlock();
        return result;
    }
    return 265;
}

// ADDRESS: FIRMWAREEXE 0x000ee660
void Config::setExtruderCalibrationValue(double v)
{
    m_mutex.lock();
    *reinterpret_cast<double *>(raw + 0x040) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    j["extruderCalibrationValue"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000ee6ec
double Config::getExtruderCalibrationValue()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("extruderCalibrationValue")) {
        *reinterpret_cast<double *>(raw + 0x040) = j["extruderCalibrationValue"].asDouble();
    } else {
        m_mutex.unlock();
        setExtruderCalibrationValue(-3.0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<double *>(raw + 0x040);
}

// ADDRESS: FIRMWAREEXE 0x000ee924
void Config::setPrinterTotalTime(int v)
{
    m_mutex.lock();
    *reinterpret_cast<int *>(raw + 0x050) += v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    j["printerTotalTime"] = Json::Value(*reinterpret_cast<int *>(raw + 0x050));
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eea08
void Config::setCmdLastMsgId(unsigned long long v)
{
    m_mutex.lock();
    *reinterpret_cast<unsigned long long *>(raw + 0x0a8) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    j["cmdLastMsgId"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000eeb20
std::string Config::getPrinterLanguage()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("printerLanguage")) {
        *reinterpret_cast<std::string *>(raw + 0x058) = j["printerLanguage"].asString();
    } else {
        m_mutex.unlock();
        setPrinterLanguage("english");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x058);
}

// ADDRESS: FIRMWAREEXE 0x000eec7c
std::string Config::getPrinterSerialNumber()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("printerSerialNumber")) {
        *reinterpret_cast<std::string *>(raw + 0x05c) = j["printerSerialNumber"].asString();
    } else {
        m_mutex.unlock();
        setPrinterSerialNumber("123456");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x05c);
}

// ADDRESS: FIRMWAREEXE 0x000eedd8
std::string Config::getWebConsoleUser()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x1c8);
    if (j.isMember("userID")) {
        *reinterpret_cast<std::string *>(raw + 0x1bc) = j["userID"].asString();
    } else {
        m_mutex.unlock();
        setWebConsoleUser("admin");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x1bc);
}

// ADDRESS: FIRMWAREEXE 0x000eef38
std::string Config::getWebConsolePass()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x1c8);
    if (j.isMember("userPass")) {
        *reinterpret_cast<std::string *>(raw + 0x1c0) = j["userPass"].asString();
    } else {
        m_mutex.unlock();
        setWebConsolePass("ff123456");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x1c0);
}

// ADDRESS: FIRMWAREEXE 0x000ef0f8
void Config::initWebConsoleConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("webConsole")) {
        *reinterpret_cast<Json::Value *>(raw + 0x1c8) = root["webConsole"];
        getWebConsoleFirst();
        getWebConsoleUser();
        getWebConsolePass();
    } else {
        setWebConsoleFirst(true);
        setWebConsoleUser("admin");
        setWebConsolePass("ff123456");
    }
}

// ADDRESS: FIRMWAREEXE 0x000ef360
std::string Config::getPrinterName()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("printerName")) {
        *reinterpret_cast<std::string *>(raw + 0x060) = j["printerName"].asString();
    } else {
        m_mutex.unlock();
        setPrinterName("Adventurer 5M Pro");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x060);
}

// ADDRESS: FIRMWAREEXE 0x000ef7ec
void Config::setXYZProtectTotalTime(int v)
{
    m_mutex.lock();
    *reinterpret_cast<int *>(raw + 0x054) += v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    j["protectTotalTime"] = Json::Value(*reinterpret_cast<int *>(raw + 0x054));
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["general"] = Json::Value(j);
    writeToConfig();
    m_mutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x000efa4c
std::string Config::getFlashCloudRegCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0d8);
    if (j.isMember("flashCloudRegCode")) {
        *reinterpret_cast<std::string *>(raw + 0x0d0) = j["flashCloudRegCode"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudRegCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0d0);
}

// ADDRESS: FIRMWAREEXE 0x000efba8
std::string Config::getFlashCloudServerUrl()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0d8);
    if (j.isMember("flashCloudServerUrl")) {
        *reinterpret_cast<std::string *>(raw + 0x0d4) = j["flashCloudServerUrl"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudServerUrl("https://cloud.sz3dp.com");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0d4);
}

// ADDRESS: FIRMWAREEXE 0x000efdf4
std::string Config::getPolarCloudAccount()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x100);
    if (j.isMember("polarCloudAccount")) {
        *reinterpret_cast<std::string *>(raw + 0x0f4) = j["polarCloudAccount"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudAccount("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0f4);
}

// ADDRESS: FIRMWAREEXE 0x000eff50
std::string Config::getPolarCloudPINCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x100);
    if (j.isMember("polarCloudPINCode")) {
        *reinterpret_cast<std::string *>(raw + 0x0f8) = j["polarCloudPINCode"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudPINCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0f8);
}

// ADDRESS: FIRMWAREEXE 0x000f00ac
std::string Config::getPolarCloudSerialNo()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x100);
    if (j.isMember("polarCloudSerialNo")) {
        *reinterpret_cast<std::string *>(raw + 0x0fc) = j["polarCloudSerialNo"].asString();
    } else {
        m_mutex.unlock();
        setPolarCloudSerialNo("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0fc);
}

// ADDRESS: FIRMWAREEXE 0x000f017c
void Config::initPolarCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("polarcloud")) {
        *reinterpret_cast<Json::Value *>(raw + 0x100) = root["polarcloud"];
        getPolarCloudStatus();
        getPolarCloudAccount();
        getPolarCloudPINCode();
        getPolarCloudSerialNo();
    } else {
        setPolarCloudStatus(false);
        setPolarCloudAccount("");
        setPolarCloudPINCode("");
        setPolarCloudSerialNo("");
    }
}

// ADDRESS: FIRMWAREEXE 0x000f042c
std::string Config::getPrinterOsCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x128);
    if (j.isMember("printerosCode")) {
        *reinterpret_cast<std::string *>(raw + 0x11c) = j["printerosCode"].asString();
    } else {
        m_mutex.unlock();
        setPrinterOsCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x11c);
}

// ADDRESS: FIRMWAREEXE 0x000f058c
std::string Config::getPrinterOsToken()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x128);
    if (j.isMember("printerosToken")) {
        *reinterpret_cast<std::string *>(raw + 0x120) = j["printerosToken"].asString();
    } else {
        m_mutex.unlock();
        setPrinterOsToken("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x120);
}

// ADDRESS: FIRMWAREEXE 0x000f0660
void Config::initPrinterosCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("printeroscloud")) {
        *reinterpret_cast<Json::Value *>(raw + 0x128) = root["printeroscloud"];
        getPrinterOsStatus();
        getPrinterOsCode();
        getPrinterOsToken();
    } else {
        setPrinterOsStatus(false);
        setPrinterOsCode("");
        setPrinterOsToken("");
    }
}

// ADDRESS: FIRMWAREEXE 0x000f0d78
std::string Config::getNetworkIp()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x178);
    if (j.isMember("configIp")) {
        *reinterpret_cast<std::string *>(raw + 0x168) = j["configIp"].asString();
    } else {
        m_mutex.unlock();
        setNetworkIp("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x168);
}

// ADDRESS: FIRMWAREEXE 0x000f0ed8
std::string Config::getNetworkGateway()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x178);
    if (j.isMember("configGateway")) {
        *reinterpret_cast<std::string *>(raw + 0x16c) = j["configGateway"].asString();
    } else {
        m_mutex.unlock();
        setNetworkGateway("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x16c);
}

// ADDRESS: FIRMWAREEXE 0x000f1038
std::string Config::getNetworkNetmask()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x178);
    if (j.isMember("configNetmask")) {
        *reinterpret_cast<std::string *>(raw + 0x170) = j["configNetmask"].asString();
    } else {
        m_mutex.unlock();
        setNetworkNetmask("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x170);
}

// ADDRESS: FIRMWAREEXE 0x000f1198
std::string Config::getNetworkDns()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x178);
    if (j.isMember("configDns")) {
        *reinterpret_cast<std::string *>(raw + 0x174) = j["configDns"].asString();
    } else {
        m_mutex.unlock();
        setNetworkDns("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x174);
}

// ADDRESS: FIRMWAREEXE 0x000f126c
void Config::initNetworkConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("network")) {
        *reinterpret_cast<Json::Value *>(raw + 0x178) = root["network"];
        getWifiHotspotStatus();
        getWifiStationStatus();
        getEthernetStatus();
        getNetworkUdhcpcStatus();
        getNetworkIp();
        getNetworkGateway();
        getNetworkNetmask();
        getNetworkDns();
        getLanModeStatus();
    } else {
        setWifiHotspotStatus(false);
        setWifiStationStatus(false);
        setEthernetStatus(false);
        setNetworkUdhcpcStatus(true);
        setNetworkManualStatus(false);
        setLanModeStatus(false);
        setNetworkIp("");
        setNetworkGateway("");
        setNetworkNetmask("");
        setNetworkDns("");
    }
}

// ADDRESS: FIRMWAREEXE 0x000f1c98
std::string Config::getPrinterLocalName()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("localName")) {
        *reinterpret_cast<std::string *>(raw + 0x068) = j["localName"].asString();
    } else {
        m_mutex.unlock();
        setPrinterLocalName("Group A");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x068);
}

// ADDRESS: FIRMWAREEXE 0x000f1df4
std::string Config::getExtruderTypeInfo()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("extruderTypeInfo")) {
        *reinterpret_cast<std::string *>(raw + 0x06c) = j["extruderTypeInfo"].asString();
    } else {
        m_mutex.unlock();
        setExtruderTypeInfo("0.4mm");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x06c);
}

// ADDRESS: FIRMWAREEXE 0x000f1f50
std::string Config::getLanModeCode()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (j.isMember("lanCode")) {
        *reinterpret_cast<std::string *>(raw + 0x03c) = j["lanCode"].asString();
    } else {
        m_mutex.unlock();
        setLanModeCode("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x03c);
}

// ADDRESS: FIRMWAREEXE 0x000f2110
void Config::setFilament(std::string v)
{
    *reinterpret_cast<std::string *>(raw + 0x22c) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x230);
    j["Filament"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["FilamentInfo"] = Json::Value(j);
    writeToConfig();
}

// ADDRESS: FIRMWAREEXE 0x000f2188
std::string Config::getFilament()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x230);
    if (j.isMember("Filament")) {
        *reinterpret_cast<std::string *>(raw + 0x22c) = j["Filament"].asString();
    } else {
        setFilament("PLA");
    }
    return *reinterpret_cast<std::string *>(raw + 0x22c);
}

// ADDRESS: FIRMWAREEXE 0x000f2240
void Config::setFilamentType(int v)
{
    *reinterpret_cast<int *>(raw + 0x228) = v;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x230);
    j["FilamentType"] = Json::Value(v);
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["FilamentInfo"] = Json::Value(j);
    writeToConfig();
}

// ADDRESS: FIRMWAREEXE 0x000f22f4
void Config::initFilamentConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("FilamentInfo")) {
        *reinterpret_cast<Json::Value *>(raw + 0x230) = root["FilamentInfo"];
        getFilament();
        getFilamentType();
    } else {
        setFilament("PLA");
        setFilamentType(1);
    }
}

// ADDRESS: FIRMWAREEXE 0x000f23a0
// SYMBOL: _ZN6Config11setUserInfoERKSsS1_
void Config::setUserInfo(const std::string &thum, const std::string &name)
{
    *reinterpret_cast<std::string *>(raw + 0x24c) = thum;
    *reinterpret_cast<std::string *>(raw + 0x248) = name;
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x250);
    j["UserName"] = Json::Value(name);
    j["UserImage"] = Json::Value(thum);
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    root["AppUserInfo"] = Json::Value(j);
    writeToConfig();
}

// ADDRESS: FIRMWAREEXE 0x000f2450
// SYMBOL: _ZN6Config11getUserNameEv
std::string Config::getUserName()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x250);
    if (j.isMember("UserName")) {
        *reinterpret_cast<std::string *>(raw + 0x248) = j["UserName"].asString();
    } else {
        setUserInfo("", "");
    }
    return *reinterpret_cast<std::string *>(raw + 0x248);
}

// ADDRESS: FIRMWAREEXE 0x000f2558
// SYMBOL: _ZN6Config12getUserImageEv
std::string Config::getUserImage()
{
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x250);
    if (j.isMember("UserImage")) {
        *reinterpret_cast<std::string *>(raw + 0x24c) = j["UserImage"].asString();
    } else {
        setUserInfo("", "");
    }
    return *reinterpret_cast<std::string *>(raw + 0x24c);
}

// ADDRESS: FIRMWAREEXE 0x000f2660
void Config::initAppUserInfoConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("AppUserInfo")) {
        *reinterpret_cast<Json::Value *>(raw + 0x250) = root["AppUserInfo"];
        getUserName();
        getUserImage();
    } else {
        setUserInfo("", "");
    }
}

// SUPERSEDED: near-miss copy, matched in config_w8.cpp
// (FIRMWAREEXE 0x000f353c _ZN6Config14setOffsetBuildEi)
void Config::setOffsetBuild(int v)
{
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << "setOffsetBuild";
    Json::Value &general = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    *reinterpret_cast<int *>(raw + 0x08c) = v;
    general["buildOffset"] = Json::Value(v);
    (*reinterpret_cast<Json::Value *>(raw + 0x000))["general"] = Json::Value(general);
    writeToConfig();
    m_mutex.unlock();
}

// SUPERSEDED: near-miss copy, matched in config_w8.cpp
// (FIRMWAREEXE 0x000f36bc _ZN6Config14getOffsetBuildEv)
int Config::getOffsetBuild()
{
    m_mutex.lock();
    qDebug() << "../source/config/Config.cpp" << "getOffsetBuild";
    Json::Value &general = *reinterpret_cast<Json::Value *>(raw + 0x0b0);
    if (general.isMember("buildOffset")) {
        *reinterpret_cast<int *>(raw + 0x08c) = general["buildOffset"].asInt();
    } else {
        m_mutex.unlock();
        setOffsetBuild(0);
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<int *>(raw + 0x08c);
}

// ADDRESS: FIRMWAREEXE 0x000f3d58
std::string Config::getFlashCloudAccount()
{
    m_mutex.lock();
    Json::Value &j = *reinterpret_cast<Json::Value *>(raw + 0x0d8);
    if (j.isMember("flashCloudAccount")) {
        *reinterpret_cast<std::string *>(raw + 0x0cc) = j["flashCloudAccount"].asString();
    } else {
        m_mutex.unlock();
        setFlashCloudAccount("");
        m_mutex.lock();
    }
    m_mutex.unlock();
    return *reinterpret_cast<std::string *>(raw + 0x0cc);
}

// ADDRESS: FIRMWAREEXE 0x000f3e28
void Config::initFlashCloudConfig()
{
    Json::Value &root = *reinterpret_cast<Json::Value *>(raw + 0x000);
    if (root.isMember("flashcloud")) {
        *reinterpret_cast<Json::Value *>(raw + 0x0d8) = root["flashcloud"];
        getFlashCloudStatus();
        getFlashCloudAccount();
        getFlashCloudRegCode();
        getFlashCloudServerUrl();
    } else {
        setFlashCloudStatus(false);
        setFlashCloudAccount("");
        setFlashCloudRegCode("");
        setFlashCloudServerUrl("https://cloud.sz3dp.com");
    }
}

// ADDRESS: FIRMWAREEXE 0x000f747c
// SYMBOL: _ZN6Config11getInstanceEv
Config *Config::getInstance()
{
    // Stock (0xf747c): guard check runs on every call (static at top),
    // then fast path returns singleton without lock when already set;
    // slow path locks protectedMutex, rechecks, news Config (776B),
    // unlocks.
    static QMutex protectedMutex;
    if (m_singletonConfig == 0) {
        protectedMutex.lock();
        if (m_singletonConfig == 0) {
            m_singletonConfig = new Config();
        }
        protectedMutex.unlock();
    }
    return m_singletonConfig;
}

// ============================================================
// Foreign-class tail (decls only; decl and body order both VA:
// helpers, then PolarClient 0x00168bfc, AppPostStatus 0x001d1bbc,
// OrcaServer 0x001e80e4)
// ============================================================
class GetConfigFile {
public:
    // Binary singleton is _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT); ctor @0xf8358 stores Config* at +0.
    // configFile() @0xf8374 loads [this+0] but has no body/call in
    // this TU, so only the evidenced m_cfg slot is kept; the method
    // decl lives in owning TUs (app_client.cpp/ff_batch10_ui_core.cpp).
    // Former empty class was 1B.
    Config *m_cfg; // +0x00
};
class MainWindow {
public:
    // Canonical vs polar_flash_client.cpp:81 (same names/offsets).
    // ff_batch8_ui_extra.cpp's m_printerState@+0x130 is a different TU's
    // alias for the same slot; keep m_cloudState.
    // Binary singleton is _ZN10MainWindow14instMainWindowE @0x6a1878
    // (.bss sec26, 4B OBJECT); no g_mainWindow symbol exists in
    // firmwareExe .symtab. sendCancelStatus loads 0x6a1878 (movw
    // 0x1878/movt 0x6a), OrcaServer::doCircleFanControl/doCalibration
    // likewise, so the class-static spelling is the only correct one.
    static MainWindow *instMainWindow;
    uint8_t pad0[0x130];
    int m_cloudState;   // +0x130
    uint8_t pad134[0x5c];
    int m_polarState;   // +0x190
    void mainDoCircleFanControl(std::string a, std::string b);
    void mainDoCalibration(std::string a, std::string b);
};

class PolarClient {
public:
    // Canonical names/offsets per polar_flash_client.cpp (QObject
    // base is 8B there, so its pad0[0x20] puts the int at +0x28;
    // this base-less projection needs pad0[0x28]). This TU
    // profiles only sendCancelStatus (0x168bfc); its proven accesses
    // are mutex@+0x44 and flag@+0xf4 (add.w r6,r4,#0x44 lock,
    // strb.w [r4,#0xf4]=0). setSendingVideoFlag/getSendingVideoFlag
    // (0x15ef00/0x15ef20, polar_flash_client.cpp) prove the same pair:
    // add.w r4/r5,r0,#0x44 + strb/ldrb [r?,#0xf4] under that mutex, so
    // m_mtx/m_cancelFlag are m_videoMutex/m_sendingVideo here. The
    // former m_videoPath@+0x18 overlapped the QObject base pad and
    // is dropped; no access in this TU uses +0x18.
    uint8_t pad0[0x28];
    int m_downloadProgress;        // +0x28
    uint8_t pad1[0x18];
    pthread_mutex_t m_videoMutex;  // +0x44 (24B -> 0x5c)
    uint8_t pad5c[0xf4 - 0x5c];
    bool m_sendingVideo;           // +0xf4

    void statusUpdate();
    void setPolarPrinterJobId(std::string id);
    void setPrintingFlag(bool flag);
    int sendCancelStatus();
    // sendIdleStatus() decl dropped: no body/call in this TU
    // (canonical decl+body owned by polar_flash_client.cpp).
};

// AppPrintingInfo layout per ff_batch10_net_cloud.cpp (AppClient
// +0x90, size 0x108), kept flat here: nesting printingInfo as a
// member makes ~AppPostStatus emit an out-of-line ~AppPrintingInfo
// call (6 string dtors, 259 insns vs stock 317) under this TU's
// --param max-inline-insns-single=9. Flat strings at
// +0xb0/+0xb4/+0xb8/+0xbc/+0xfc/+0x100 inline identically to stock
// (pre-84dc40a RELOC), same offsets/types/order.
// Member names are the canonical ff_batch10_net_cloud.cpp spelling
// for this layout (s00..s3c/s80/s84/s90..sa8/sb0..sbc/sfc/s100,
// i40..iac, pi_u0..pi_u14, b104/b105); no semantic names evidenced.
struct AppPostStatus {
    std::string s00; // +0x00
    std::string s04; // +0x04
    std::string s08; // +0x08
    std::string s0c; // +0x0c
    std::string s10; // +0x10
    std::string s14; // +0x14
    std::string s18; // +0x18
    std::string s1c; // +0x1c
    std::string s20; // +0x20
    std::string s24; // +0x24
    std::string s28; // +0x28
    std::string s2c; // +0x2c
    std::string s30; // +0x30
    std::string s34; // +0x34
    std::string s38; // +0x38
    std::string s3c; // +0x3c
    int i40, i44;                 // +0x40
    float i48;                    // +0x48
    int i4c, i50, i54, i58, i5c;  // +0x4c..0x5c
    int i60, i64, i68, i6c, i70, i74, i78, i7c; // +0x60..0x7c
    std::string s80; // +0x80
    std::string s84; // +0x84
    int i88;                      // +0x88
    float i8c;                    // +0x8c
    std::string s90; // +0x90
    std::string s94; // +0x94
    std::string s98; // +0x98
    std::string s9c; // +0x9c
    std::string sa0; // +0xa0
    std::string sa4; // +0xa4
    std::string sa8; // +0xa8
    int iac;                      // +0xac
    std::string sb0;              // +0xb0 (printingInfo.s0)
    std::string sb4;              // +0xb4 (printingInfo.s1)
    std::string sb8;              // +0xb8 (printingInfo.thumUrl)
    std::string sbc;              // +0xbc (printingInfo.s3)
    float pi_u0;                  // +0xc0 (printingInfo.u0)
    int pi_u1, pi_u2, pi_u3, pi_u4, pi_u5, pi_u6; // +0xc4..0xd8
    float pi_u7;                  // +0xdc (printingInfo.u7)
    int pi_u8, pi_u9, pi_u10, pi_u11; // +0xe0..0xec
    float pi_u12, pi_u13, pi_u14; // +0xf0..0xf8
    std::string sfc;              // +0xfc (printingInfo.s4)
    std::string s100;             // +0x100 (printingInfo.s5)
    bool b104;                    // +0x104
    bool b105;                    // +0x105
    ~AppPostStatus();
};

class OrcaServer {
public:
    void doCircleFanControl(std::string a, std::string b);
    void doCalibration(std::string a, std::string b);
};

// --- PolarClient (0x00168bfc) ---
// ADDRESS: FIRMWAREEXE 0x00168bfc
int PolarClient::sendCancelStatus()
{
    MainWindow::instMainWindow->m_polarState = 0;
    if (MainWindow::instMainWindow->m_cloudState == 3) {
        statusUpdate();
    }
    setPolarPrinterJobId("");
    pthread_mutex_lock(&m_videoMutex);
    m_sendingVideo = false;
    pthread_mutex_unlock(&m_videoMutex);
    setPrintingFlag(false);
    return 0;
}

// --- AppPostStatus (0x001d1bbc) ---
// ADDRESS: FIRMWAREEXE 0x001d1bbc
// SYMBOL: _ZN13AppPostStatusD1Ev
AppPostStatus::~AppPostStatus() {}

// --- OrcaServer (0x001e80e4..0x001e8174) ---
// ADDRESS: FIRMWAREEXE 0x001e80e4
void OrcaServer::doCircleFanControl(std::string a, std::string b)
{
    MainWindow::instMainWindow->mainDoCircleFanControl(a, b);
}

// ADDRESS: FIRMWAREEXE 0x001e8174
void OrcaServer::doCalibration(std::string a, std::string b)
{
    MainWindow::instMainWindow->mainDoCalibration(a, b);
}
