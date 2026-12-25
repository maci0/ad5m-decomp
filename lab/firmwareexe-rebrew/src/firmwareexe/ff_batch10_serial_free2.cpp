#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <errno.h>
#include <time.h>
#include <unistd.h>
#include <signal.h>
#include <execinfo.h>
#include <unwind.h>
#include <sstream>
#include <iomanip>
#include <string>
#include <utility>
#include <vector>
#include <list>

// TU cluster (all -O2 -std=gnu++11 per rebrew-functions.toml; do not
// merge -O0 ffsdk bodies here), class-owned sections in VA order,
// provenance per .symtab STT_FILE (tools/cpp_elf_import.py tus +
// metadata/tu-coverage.txt: Base64 3 funcs/1088B, UrlSaveBase64
// 3/1098B, HttpCmdManager 26, AliLiveUrlGenerator 8, CrashBacktrace
// 5, Wifi 59, qrencodeApp 30, drawWidget 24):
//   1. CrashBacktrace.cpp TU: writeCrashToFd + registerCrashHandlers
//      + setCrashLogPath, VA-contiguous 0xcd1c4..0xcd3b4 (one original
//      TU per .symtab STT_FILE; crashHandler @0xcd284 in
//      ff_batch9_app_o2.cpp, unwindCallback @0xcd2e8 in
//      ff_batch9_free_funcs.cpp).
//   2. Wifi.cpp TU (WIFINAMESPACE::Wifi): exec_cmd_get_output
//      @0xd7200 (own QDebug/QTextStream/QString stub section below;
//      VA-adjacent Wifi methods getDisConnect @0xd6e68..setCountry
//      @0xd74a8 in sibling TUs, same original TU, not moved here).
//   3. qrencodeApp.cpp TU (QrencodeApp): convertToGrayImage
//      @0x1ac584 (own QImage/Qt stub section; QWidget below derives
//      from section 2's single QObject spelling - defined once,
//      not redefined here; QString is section 2's spelling only
//      and section 3 bodies add no QString use).
//   4a. Base64.cpp TU: base64Encode @0x1b0568 (skeleton Base64.cpp:
//       1 unmatched of 3, _GLOBAL__sub_I_ @0x38804).
//   4b. HttpCmdManager.cpp TU: joinHeaders @0x1d56a4 (LOCAL, sits
//       before HttpCmdManager ctor @0x1d5a40 in VA order).
//   4c. UrlSaveBase64.cpp TU: UrlSaveBase64::base64Encode
//       @0x20f478 (skeleton: 2 unmatched of 3, base64Decode
//       @0x20f688; distinct TU/charset from 4a, do not unify).
//   4d. drawWidget.cpp TU: IsPointOnLine @0x243dd4 (skeleton
//       drawWidget.cpp: Point_In_Polygon_2D @0x24403c unmatched
//       there; IsIntersect @0x243ed0 twin in ff_batch10_serial_free.cpp).
//   5. AliLiveUrlGenerator.cpp TU: VA-contiguous 0x2622e0..0x263820 incl.
//      ctor (bound in ff_batch9_app_o2.cpp, identical flags; toml rows
//      for 0x262bc0/0x262f3c carry no file/kind binding until a
//      rebrew rehome — first-party FUNCTION rows verified RELOC
//      892/892B from here (80.99%/80.94% similarity), not LIBRARY
//      match-lib rows — see ctor note below, no definition here).
// Consolidation 2026-12-14: sections are the cohesive class-owned
// units of this file, now split above by true STT_FILE TU (was one
// mislabelled "free-function TU" for 4a-4d); the one shared stub is
// section 2's QObject, reused by section 3's QWidget (single
// definition above; QString/QDebug/QTextStream stay section 2
// only, QImage/Qt stay section 3 only). No VA moved across files
// (rehome needs toml writes out of scope: cli `source rehome` is
// C-only, `library bind-source` likewise rejects these C++ symbols).
// Consolidation re-probed 2026-12-15 (this lane, planner-verified):
// `tools/cpp_elf_import.py consolidate` (with --rebrew-toml) plans
// CrashBacktrace.cpp -> crashbacktrace.cpp as conflict-free
// (5/5 matched, -O2-only but 2 cflags variants: plain -O2 for
// unwindCallback @0xcd2e8 (no cflags recorded, planner default) vs
// -O2 -std=gnu++11 for the other four; movable 0xcd1c4/0xcd284/
// 0xcd2e8/0xcd328/0xcd3b4 across ff_batch10_serial_free2.cpp:3 +
// ff_batch9_app_o2.cpp:1 + ff_batch9_free_funcs.cpp:1), yet rebrew
// 6.154.0 (on PATH via .venv)
// still refuses C++-member rehome/bind-source (see
// ff_batch8_config_get.cpp / ff_batch9_moc08.cpp notes below;
// free-func section-1 rows rehome same-file as a no-op dry-run),
// so splitting section 1 into its own
// TU would orphan its 3 bound rows. Same barrier blocks the
// single-function sections 2-5 (Wifi exec_cmd_get_output 1 of 59,
// QrencodeApp convertToGrayImage 1 of 30, Base64 1 of 3,
// HttpCmdManager joinHeaders 1 of 26, UrlSaveBase64 1 of 3,
// drawWidget IsPointOnLine 1 of 24, AliLiveUrlGenerator 6 of 8):
// extracting any one needs a toml rehome per VA plus duplicating
// its stub section. All sections share one flag set
// (-O2 -std=gnu++11, 13 bound rows), so the current class-owned
// grouping is the maximal safe consolidation until a toml-scoped
// lane rehomes CrashBacktrace first. No VA moved this run;
// bodies unchanged. Re-verified by direct Linaro 4.9.4 compile:
// all 15 anchors present at stock sizes (13 bound above + the 2
// sourceless AliLiveUrlGenerator RELOC rows @0x262bc0/0x262f3c).
// Re-probed 2026-12-15 (this run, rebrew 6.154.0 via .venv):
// same-file rehome dry-runs are no-ops for the section-1 free
// functions (0xcd1c4/0xcd328/0xcd3b4) but member rows are refused
// ("does not define ...::exec_cmd_get_output" etc.) and
// split-offs still need toml writes + new TU paths outside this
// lane's scope; sections 1-5 stay. Verified this run:
// 15/15 RELOC (rebrew test --no-promote).
// Probe corrected 2026-12-15 (rebrew 6.154.0): bare-:NAME rehome
// succeeds same-file for exec_cmd_get_output @0xd7200 and
// convertToGrayImage @0x1ac584 (dry-run JSON only; applying it
// would rename rows to unqualified names/_exec_cmd_get_output
// symbols, corrupting mangled FUNCTION rows) but not for
// AliLiveUrlGenerator md5_hash/generateAuthKey/generateHLSAuthKey/
// generateHLSPlayUrl. Qualified Class::member is parsed as a
// second path. Cross-file split still needs new TU paths +
// toml writes outside scoped paths; no VA moved. Bodies unchanged.

// ============================================================
// Section 1: CrashBacktrace TU — writeCrashToFd (0x000cd1c4, 190B) +
// registerCrashHandlers (0x000cd328, 140B) + setCrashLogPath
// (0x000cd3b4): VA-contiguous, shared sigaction/backtrace helpers
// ============================================================

struct UnwindState {
    int fd;
    int depth;
};

// _ZL14unwindCallbackP15_Unwind_ContextPv (LOCAL, CrashBacktrace.cpp,
// defined in ff_batch9_free_funcs.cpp) — static linkage, not extern "C".
// Shared layout with defining TU: ff_batch9_free_funcs.cpp
// UnwindState { int fd; int depth; } (depth checked >=64 there).
static _Unwind_Reason_Code unwindCallback(_Unwind_Context *context, void *arg);

static const char *signalName(int sig)
{
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGABRT: return "SIGABRT";
    case SIGFPE:  return "SIGFPE";
    case SIGILL:  return "SIGILL";
    case SIGBUS:  return "SIGBUS";
    default:      return "UNKNOWN";
    }
}

// ADDRESS: FIRMWAREEXE 0x000cd1c4
// SYMBOL: _ZL14writeCrashToFdiiP9siginfo_tPPvi
static __attribute__((used)) void writeCrashToFd(int fd, int sig, siginfo_t *info, void **bt, int n)
{
    dprintf(fd, "\n<CRASH> Caught signal: %s (%d)\n", signalName(sig), sig);
    if ((sig == SIGSEGV || sig == SIGBUS) && info) {
        dprintf(fd, "    Fault address: %p\n", info->si_addr);
    }
    write(fd, "    Stack backtrace:\n", 21);
    if (n > 0) {
        backtrace_symbols_fd(bt, n, fd);
    } else {
        write(fd, "    [trying ARM unwind fallback]\n", 33);
        UnwindState st;
        st.fd = fd;
        st.depth = 0;
        _Unwind_Backtrace(unwindCallback, &st);
    }
    write(fd, "    [end of crash backtrace]\n\n", 30);
}

// ============================================================
// registerCrashHandlers (0x000cd328, 140B)
// ============================================================

// _ZL12crashHandleriP9siginfo_tPv (LOCAL FUNC, .text 0xcd285, 100B,
// CrashBacktrace.cpp; defined in ff_batch9_app_o2.cpp). Original
// registerCrashHandlers loads 0xcd285 via MOVW/MOVT. Invented extern
// "crashSignalHandler" has no symbol in firmwareExe .symtab.
static void crashHandler(int sig, siginfo_t *info, void *ctx);

// ADDRESS: FIRMWAREEXE 0x000cd328
// SYMBOL: registerCrashHandlers
extern "C" void registerCrashHandlers()
{
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = crashHandler;
    sa.sa_flags = SA_SIGINFO | SA_NODEFER;
    sigemptyset(&sa.sa_mask);
    sigaddset(&sa.sa_mask, SIGSEGV);
    sigaddset(&sa.sa_mask, SIGABRT);
    sigaddset(&sa.sa_mask, SIGFPE);
    sigaddset(&sa.sa_mask, SIGILL);
    sigaddset(&sa.sa_mask, SIGBUS);

    int sigs[5] = { SIGSEGV, SIGABRT, SIGFPE, SIGILL, SIGBUS };
    for (int i = 0; i < 5; ++i) {
        if (sigaction(sigs[i], &sa, 0) < 0) {
            write(2, "registerCrashHandlers: sigaction failed\n", 40);
        }
    }
}

// _ZL9s_logPath @0x6a1bbc, size 512, .bss LOCAL (setCrashLogPath
// literal pool 0x6a1bbb+1, bound 511). Single stock buffer shared
// with crashHandler (ff_batch9_app_o2.cpp, same CrashBacktrace.cpp
// STT_FILE): asm label binds the one LOCAL symbol; a plain static
// definition here would emit a second TU-local copy that
// crashHandler could never write (ff_batch9_app_o2.cpp precedent).
extern char s_logPath[512] asm("_ZL9s_logPath");

// ADDRESS: FIRMWAREEXE 0x000cd3b4
extern "C" void setCrashLogPath(const char *path)
{
    if (!path)
        return;
    int i = 0;
    while (path[i] != '\0') {
        s_logPath[i] = path[i];
        ++i;
        if (i == 511)
            break;
    }
    s_logPath[i] = '\0';
}

// ============================================================
// Section 2: WIFINAMESPACE::Wifi TU — exec_cmd_get_output (0x000d7200, 364B)
// ============================================================

enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2,
    QtFatalMsg = 3,
    QtSystemMsg = QtCriticalMsg // +0x02 alias per Qt 4.8.6 qglobal.h:1881
};

// Qt 4.8.6 qdebug.h Stream: QTextStream ts (sole member
// QScopedPointer<QTextStreamPrivate> d_ptr, 4B); QString buffer
// (sole member Data *d, 4B); int ref; QtMsgType type; bool space;
// bool message_output. Only this pointer is accessed here, so the
// upstream-typed spellings are layout-identical (void* was opaque).
class QTextStreamPrivate;
class QTextStream {
    QTextStreamPrivate *d_ptr; // +0x00 (4B, qtextstream.h:261)
public:
    QTextStream();
    ~QTextStream();
};
class QString {
    struct Data *d; // +0x00 (4B, qstring.h:618)
public:
    QString();
    ~QString();
    QString &operator=(const QString &other);
    static QString fromAscii(const char *str, int size = -1);
};
class QDebug {
public:
    struct Stream {
        QTextStream ts;     // +0x00 (4B)
        QString buffer;     // +0x04 (4B)
        int ref;            // +0x08
        QtMsgType type;     // +0x0c
        bool space;         // +0x10
        bool message_output; // +0x11
    } *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
    QDebug &operator<<(int i);
};

// TU-local QObject head (Qt 4.8.6 qobject.h: vptr +0x00,
// QScopedPointer<QObjectData> d_ptr +0x04, 8B ARM32). Defined once
// here (formerly section 3) so both WIFINAMESPACE::Wifi (section 2)
// and QWidget/QrencodeApp (section 3) derive from the same spelling;
// layout-only move, no body accesses `this` through it in section 2.
class QObjectData;
class QObject {
public:
    void *vptr;          // +0x00
    QObjectData *d_ptr;  // +0x04 (QScopedPointer<QObjectData> upstream qobject.h:320)
};
class QTimer;
// Qt 4.8.6 qmutex.h: sole member QMutexPrivate *d (4B ARM32).
// Typed pointer spelling (was void* d; layout-identical). Decl-only
// here: no body in this TU locks m_mutex (Wifi tail below).
class QMutexPrivate;
class QMutex {
    QMutexPrivate *d; // +0x00 (4B, qmutex.h d_ptr)
};
namespace WIFINAMESPACE {
struct wifi_ap_t {
    // Canonical per ff_batch9_struct_dtors.cpp (dtor @0xdb7c8) /
    // ff_batch11_print_wifi.cpp (sizeof 0x14; ssid@+0x00, s_1@+0x0c,
    // s_2@+0x10). Names s_1/s_2 are the sibling evidenced slots.
    std::string ssid; // +0x00
    uint8_t pad_04[0x08];
    std::string s_1;    // +0x0c
    std::string s_2;    // +0x10
};
template <typename T>
class QList {
    // Qt 4.8.6 qlist.h: sole member is QListData::Data *d (4B ARM32);
    // Data layout: ref@+0, alloc@+4, begin@+8, end@+12, array@+16
    // (slot i at +16+4*i). Typed Data* spelling (was void* d;
    // layout-identical). Decl-only here (no body accesses it).
    struct Data;
    Data *d; // +0x00 (QListData::Data*, qlist.h)
};
class Wifi : public QObject {
public:
    static int exec_cmd_get_output(const std::string &cmd, std::string &out);

    // Canonical layout per ff_batch11_print_wifi.cpp (Wifi ctor
    // @0xd3d9c: shared_null store to +0x28 @0xd3e12, timer new ->
    // +0x2c @0xd3e7a; dtor @0xd3ca4 calls
    // _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED1Ev on this+0x28).
    // getDisConnect @0xd6e68 reads [this+0x28]: begin@+8, end@+12,
    // element i at +20+4*i is wifi_ap_t*, whose ssid string sits at
    // +16 (ldr [slot,#20]; add #16 @0xd6ebc) -- i.e. QListData array
    // slot holding a pointer to a heap wifi_ap_t (pointer-element
    // QList<wifi_ap_t*> spelling; layout-identical 4B slot either
    // way, no body here dereferences it). The former WhatsNewVec/
    // whatsNew spelling had no binary evidence (invented name);
    // names/types above are the .symtab-proven ones. Head pad kept
    // per ff_batch11_print_wifi.cpp (typed split there regressed
    // getScanResult cleanup; no body here touches +0x08..+0x27), but
    // typed tail named: m_wifiTimer QTimer* (new(24)->QTimer(0)
    // @0xd3e76 stored +0x2c, setInterval(30000) @0xd3e7e per
    // ff_batch11), m_mutex QMutex @+0x30, m_scanResult std::list
    // @+0x34 (ff_batch11 canonical tail, decl-only here).
    uint8_t pad28[0x28 - sizeof(QObject)]; // +0x08..+0x27 (ff_batch11_print_wifi.cpp pad_08 precedent)
    QList<wifi_ap_t> m_savedList; // +0x28
    QTimer *m_wifiTimer;          // +0x2c (QTimer*, ctor @0xd3e7a per ff_batch11_print_wifi.cpp; decl-only here)
    QMutex m_mutex;               // +0x30 (ff_batch11_print_wifi.cpp canonical)
    std::list<wifi_ap_t> m_scanResult; // +0x34 (ff_batch11_print_wifi.cpp canonical)
    QString getDisConnect();
    QString getCurConnect(); // _ZN13WIFINAMESPACE4Wifi13getCurConnectEv @0xd6f04 (decl-only, symtab-adjacent)
    void HotPointManager();
};
}

// ADDRESS: FIRMWAREEXE 0x000d7200
// SYMBOL: _ZN13WIFINAMESPACE4Wifi19exec_cmd_get_outputERKSsRSs
int WIFINAMESPACE::Wifi::exec_cmd_get_output(const std::string &cmd, std::string &out)
{
    out.clear();
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        QDebug(QtDebugMsg) << __FUNCTION__ << 964 << "popen failed:" << strerror(errno);
        return -1;
    }
    char buf[256];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf) - 1, fp)) != 0) {
        buf[n] = '\0';
        out += buf;
    }
    int status = pclose(fp);
    if (status != 0) {
        QDebug(QtDebugMsg) << __FUNCTION__ << 977 << "command exit status:" << status;
        return -1;
    }
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) {
        out.pop_back();
    }
    return 0;
}

// ============================================================
// Section 3: QrencodeApp TU — convertToGrayImage (0x001ac584, 476B)
// ============================================================

// Qt 4.8.6 qnamespace.h ImageConversionFlag (subset used here) +
// Q_DECLARE_FLAGS (QFlags<ImageConversionFlag> typedef
// Qt::ImageConversionFlags). convertToGrayImage passes only the
// AutoColor default (r3 zeroed at 0x1ac5aa in binary).
namespace Qt {
enum ImageConversionFlag {
    ColorMode_Mask = 0x00000003,
    AutoColor = 0x00000000,
    ColorOnly = 0x00000003,
    MonoOnly = 0x00000002,
    AlphaDither_Mask = 0x0000000c,
    ThresholdAlphaDither = 0x00000000,
    OrderedAlphaDither = 0x00000004,
    DiffuseAlphaDither = 0x00000008,
    NoAlpha = 0x0000000c,
    Dither_Mask = 0x00000030,
    DiffuseDither = 0x00000000,
    OrderedDither = 0x00000010,
    ThresholdDither = 0x00000020,
    DitherMode_Mask = 0x000000c0,
    AutoDither = 0x00000000,
    PreferDither = 0x00000040,
    AvoidDither = 0x00000080,
    NoOpaqueDetection = 0x00000100,
    NoFormatConversion = 0x00000200
};
}

template <typename Enum>
class QFlags {
    int i;
public:
    inline QFlags(Enum f = Enum(0)) : i(f) {}
    inline QFlags(const QFlags &o) : i(o.i) {}
    inline QFlags &operator|(Enum f) { i |= f; return *this; }
    inline QFlags &operator&=(Enum f) { i &= f; return *this; }
    inline QFlags &operator|=(Enum f) { i |= f; return *this; }
    inline QFlags operator|(QFlags f) const { QFlags c(*this); c.i |= f.i; return c; }
    inline QFlags operator&(QFlags f) const { QFlags c(*this); c.i &= f.i; return c; }
    inline operator Enum() const { return Enum(i); }
    inline bool operator==(Enum f) const { return i == f; }
    inline bool operator!=(Enum f) const { return i != f; }
};

namespace Qt {
typedef QFlags<ImageConversionFlag> ImageConversionFlags;
}

// Qt 4.8.6 qpaintdevice.h (third_party/qt/src/gui/painting/):
// protected ushort painters (refcount) at +0x04 behind vptr;
// ff_batch9_qwidget_thunks.cpp int spelling kept QImage::d at
// +0x08 identically on ARM32, uint16_t is the upstream type.
class QPaintDevice {
public:
    virtual ~QPaintDevice();
protected:
    uint16_t painters; // +0x04 (ushort in Qt 4.8.6)
};

class QImage : public QPaintDevice {
public:
    // Qt 4.8.6 qimage.h Format order (value-proven: format()==5 is
    // Format_ARGB32, cmp r0,#5 at 0x1ac5a2 in convertToGrayImage).
    enum Format {
        Format_Invalid = 0,
        Format_Mono,
        Format_MonoLSB,
        Format_Indexed8,
        Format_RGB32,
        Format_ARGB32,
        Format_ARGB32_Premultiplied,
        Format_RGB16,
        Format_ARGB8565_Premultiplied,
        Format_RGB666,
        Format_ARGB6666_Premultiplied,
        Format_RGB555,
        Format_ARGB8555_Premultiplied,
        Format_RGB888,
        Format_RGB444,
        Format_ARGB4444_Premultiplied
    };
    struct QImageData *d; // +0x08 (QImageData* upstream qimage.h:336)
    QImage();
    QImage(int width, int height, Format format);
    QImage(const QImage &other);
    ~QImage();
    bool isNull() const;
    Format format() const;
    QImage convertToFormat(Format f, Qt::ImageConversionFlags flags = Qt::AutoColor) const;
    int width() const;
    int height() const;
    int bytesPerLine() const;
    const unsigned char *constScanLine(int y) const;
    unsigned char *scanLine(int y);
};

static inline int qRound(float d)
{
    return d >= 0.0f ? int(d + 0.5f) : int(d - int(d - 1) + 0.5f) + int(d - 1);
}

// Binary: _ZTI11QrencodeApp base is _ZTI7QWidget (0x6a1188) and
// _ZTV11QrencodeApp is 252B (ff_batch9_polish.cpp, ff_batch7_ui2.cpp),
// i.e. QWidget-derived, not standalone. convertToGrayImage does not
// touch `this`, so the base cannot alter its codegen. The 0x14 head
// is spelled as the Qt 4.8.6 QObject (vptr + QObjectData *d_ptr,
// 8B) + QWidgetData *d_ptr at +0x08 (qwidget.h QWidgetData) +
// QPaintDevice painters (ushort) at +0x0c behind the second vptr
// (QWidget : QObject, QPaintDevice multiple inheritance), +0x0e
// alignment gap to first derived member +0x14 (where
// ff_batch7_ui2.cpp/ff_batch11_mainwindow.cpp spell ui/members);
// named upstream members replace the anonymous pad at identical
// offsets. The QPaintDevice subobject vptr at +0x08 shares the
// primary QObject vptr slot spelling here (single inheritance
// projection): convertToGrayImage accesses no `this` member, so
// the secondary-vptr slot cannot alter its codegen.
class QWidgetData;
// QObject defined above (section 2 head); not redefined here.
class QWidget : public QObject {
public:
    QWidgetData *d_ptr;  // +0x08 (QPaintDevice subobject vptr slot projection; QWidgetData* in single-inheritance spelling)
    uint16_t painters;   // +0x0c (QPaintDevice::painters ushort, qpaintdevice.h)
    uint8_t pad_0e[2];   // +0x0e..+0x0f alignment gap before data
    QWidgetData *data;   // +0x10 (QWidgetData* `data`, qwidget.h; ff_batch7_ui.cpp canonical)
};

class QrencodeApp : public QWidget {
public:
    QImage convertToGrayImage(const QImage &src);
};

// Layout pins (qrencodeApp.cpp TU head, metaObject @0x26e0f0 size
// 0x14 proves derived size >= head): static_assert is available
// here (-std=gnu++11 rows only for this file).
static_assert(sizeof(QObject) == 0x08, "QObject stub 0x08");
// QPaintDevice::painters is protected; pinned via QWidget projection below.
static_assert(sizeof(QWidget) == 0x14, "QWidget stub head 0x14");
static_assert(offsetof(QWidget, painters) == 0x0c, "QWidget painters +0x0c");
static_assert(sizeof(QrencodeApp) == 0x14, "QrencodeApp head 0x14 (no own members used here)");
static_assert(QImage::Format_ARGB32 == 5, "QImage Format_ARGB32 == 5 (cmp r0,#5 @0x1ac5a2)");

// ADDRESS: FIRMWAREEXE 0x001ac584
// SYMBOL: _ZN11QrencodeApp18convertToGrayImageERK6QImage
QImage QrencodeApp::convertToGrayImage(const QImage &src)
{
    if (src.isNull()) {
        return QImage();
    }
    QImage img = (src.format() == QImage::Format_ARGB32)
                     ? src
                     : src.convertToFormat(QImage::Format_ARGB32);
    int w = img.width();
    int h = img.height();
    if (img.isNull() || w <= 0 || h <= 0 || img.bytesPerLine() < w * 4) {
        return QImage();
    }
    QImage gray(w, h, QImage::Format_ARGB32);
    if (gray.isNull()) {
        return QImage();
    }
    for (int y = 0; y < h; ++y) {
        const unsigned char *srcLine = img.constScanLine(y);
        unsigned char *dstLine = gray.scanLine(y);
        for (int x = 0; x < w; ++x) {
            int r = srcLine[x * 4 + 2];
            int g = srcLine[x * 4 + 1];
            int b = srcLine[x * 4 + 0];
            unsigned char a = srcLine[x * 4 + 3];
            int gval = qRound(float(0.299 * r + 0.587 * g + 0.114 * b));
            unsigned char v = static_cast<int>(gval * 0.6);
            dstLine[x * 4 + 2] = v;
            dstLine[x * 4 + 1] = v;
            dstLine[x * 4 + 0] = v;
            dstLine[x * 4 + 3] = a;
        }
    }
    return gray;
}

// ============================================================
// Section 4a: Base64.cpp TU — base64Encode (0x001b0568, 528B)
// ============================================================

// _ZL13g_Base64Chars: LOCAL OBJECT @0x6a230c, .bss idx26, size 4
// (std::string rep ptr; initialized by _GLOBAL__sub_I_... to
// "ABC...+/" rodata literal @0x3c0264). base64Encode loads 0x6a230c
// via MOVW/MOVT paired with _S_empty_rep_storage @0x6a12a0. No symbol
// named base64_chars exists in firmwareExe .symtab; not const (global
// ctor writes it). Declaration only (defined in its own TU): defining
// it here lets GCC fold the empty string and diverges from original.
// The assembler-label qualifier below (written out in code as the
// GCC label extension) pins the stock LOCAL symbol; a plain extern
// would mangle to the absent GLOBAL spelling.
extern const std::string g_Base64Chars __asm__("_ZL13g_Base64Chars"); // const: selects const operator[] matching original codegen; object itself is ctor-initialized in .bss

// ADDRESS: FIRMWAREEXE 0x001b0568
// SYMBOL: _Z12base64EncodePKhjRSs
int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret)
{
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    ret = "";
    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; i < 4; i++)
                ret += g_Base64Chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++)
            ret += g_Base64Chars[char_array_4[j]];

        while (i++ < 3)
            ret += '=';
    }

    return 0;
}

// ============================================================
// Section 4b: HttpCmdManager.cpp TU — joinHeaders (0x001d56a4, 116B)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x001d56a4
// SYMBOL: _ZL11joinHeadersRKSt6vectorISsSaISsEE
static __attribute__((used)) std::string joinHeaders(const std::vector<std::string> &headers)
{
    std::string result;
    for (size_t i = 0; i < headers.size(); ++i) {
        if (i > 0) {
            result += "; ";
        }
        result += headers[i];
    }
    return result;
}

// ============================================================
// Section 4c: UrlSaveBase64.cpp TU — UrlSaveBase64::base64Encode (0x0020f478, 528B)
// ============================================================

namespace UrlSaveBase64 {
extern const std::string g_Base64Chars; // _ZN13UrlSaveBase6413g_Base64CharsE: GLOBAL OBJECT @0x6a2470, .bss idx26, size 4 (std::string rep ptr; "-_" variant rodata @0x3c894c; const selects const operator[] matching original codegen)
int base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret);
} // namespace UrlSaveBase64

// ADDRESS: FIRMWAREEXE 0x0020f478
// SYMBOL: _ZN13UrlSaveBase6412base64EncodeEPKhjRSs
int UrlSaveBase64::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret)
{
    int i = 0;
    int j = 0;
    unsigned char char_array_3[3];
    unsigned char char_array_4[4];

    ret = "";
    while (in_len--) {
        char_array_3[i++] = *(bytes_to_encode++);
        if (i == 3) {
            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (i = 0; i < 4; i++)
                ret += UrlSaveBase64::g_Base64Chars[char_array_4[i]];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 3; j++)
            char_array_3[j] = '\0';

        char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
        char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
        char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
        char_array_4[3] = char_array_3[2] & 0x3f;

        for (j = 0; j < i + 1; j++)
            ret += UrlSaveBase64::g_Base64Chars[char_array_4[j]];

        while (i++ < 3)
            ret += '=';
    }

    return 0;
}

// ============================================================
// Section 4d: drawWidget.cpp TU — IsPointOnLine (0x00243dd4, 252B) — aligned to 4 mod 8
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00243dd4
// SYMBOL: _Z13IsPointOnLinedddddd
bool IsPointOnLine(double px0, double py0, double px1, double py1, double px2, double py2)
{
    bool flag = false;
    double d1 = (px1 - px0) * (py2 - py0) - (px2 - px0) * (py1 - py0);
    if ((fabs(d1) < 1e-6) && ((px0 - px1) * (px0 - px2) <= 0) && ((py0 - py1) * (py0 - py2) <= 0)) {
        return true;
    }
    return flag;
}

// ============================================================
// Section 5: AliLiveUrlGenerator TU — ctor, md5_hash, generateAuthKey,
// generateHLSAuthKey, generateHLSPlayUrl: VA-contiguous
// 0x002622e0-0x00263820, single class TU in original
// ============================================================

extern "C" unsigned char *MD5(const unsigned char *d, size_t n, unsigned char *md);

class AliLiveUrlGenerator {
public:
    std::string m_pushDomain; // +0x00
    std::string m_playDomain; // +0x04
    std::string m_pushKey;    // +0x08
    std::string m_playKey;    // +0x0c

    // a/b/c/d moved into pushDomain/playDomain/pushKey/playKey in
    // this order (canonicalised from ff_batch9_app_o2.cpp).
    AliLiveUrlGenerator(std::string a, std::string b, std::string c, std::string d);
    static std::string md5_hash(const std::string &input);
    static std::string generateAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key);
    static std::string generateHLSAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key);
    std::string generateHLSPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const;
    std::string generateRTMPPushUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const;
    std::string generateRTMPPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const;
};

// Layout pins: four std::string slots, ctor @0x2622e0 writes them
// in order at +0x00/+0x04/+0x08/+0x0c (ff_batch9_app_o2.cpp).
static_assert(offsetof(AliLiveUrlGenerator, m_pushDomain) == 0x00, "AliLive pushDomain +0x00");
static_assert(offsetof(AliLiveUrlGenerator, m_playDomain) == 0x04, "AliLive playDomain +0x04");
static_assert(offsetof(AliLiveUrlGenerator, m_pushKey) == 0x08, "AliLive pushKey +0x08");
static_assert(offsetof(AliLiveUrlGenerator, m_playKey) == 0x0c, "AliLive playKey +0x0c");
static_assert(sizeof(AliLiveUrlGenerator) == 0x10, "AliLiveUrlGenerator 0x10");

// _ZN19AliLiveUrlGeneratorC1ESsSsSsSs @0x002622e0/40B RELOC is bound
// in ff_batch9_app_o2.cpp (identical -O2 -std=gnu++11). No definition
// here: an unanchored copy duplicates that symbol at link time and
// `rebrew source rehome` cannot retarget the C++ row (name lookup
// fails for mangled/demangled spellings), so keep the single bound
// definition there until rehome supports C++ TUs. Likewise the
// generateRTMPPushUrl @0x262bc0 / generateRTMPPlayUrl @0x262f3c toml
// rows carry no file/kind binding (kind-less RELOC 892B rows, not
// LIBRARY — AliLiveUrlGenerator is first-party; sibling bound rows
// md5_hash/generateAuthKey/generateHLS* are kind=FUNCTION —
// verified from this file by `rebrew test` 892/892B RELOC each);
// bind via the toml lane only, never hand-edit the toml.

// ADDRESS: FIRMWAREEXE 0x00262308
// SYMBOL: _ZN19AliLiveUrlGenerator8md5_hashERKSs
std::string AliLiveUrlGenerator::md5_hash(const std::string &input)
{
    unsigned char digest[16];
    MD5(reinterpret_cast<const unsigned char *>(input.c_str()), input.length(), digest);
    std::stringstream ss;
    ss << std::hex << std::setfill('0');
    for (int i = 0; i < 16; ++i) {
        ss << std::setw(2) << static_cast<int>(digest[i]);
    }
    return ss.str();
}

// ADDRESS: FIRMWAREEXE 0x002626dc
// SYMBOL: _ZN19AliLiveUrlGenerator15generateAuthKeyERKSsS1_lS1_
std::string AliLiveUrlGenerator::generateAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key)
{
    std::string uri = "/" + appName + "/" + streamName;
    std::string ts = std::to_string(static_cast<unsigned long long>(timestamp));
    std::string s = uri + "-" + ts + "-0-0-" + key;
    return ts + "-0-0-" + md5_hash(s);
}

// ADDRESS: FIRMWAREEXE 0x00262bc0
// SYMBOL: _ZNK19AliLiveUrlGenerator19generateRTMPPushUrlERKSsS1_j
std::string AliLiveUrlGenerator::generateRTMPPushUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const
{
    long timestamp = time(0) + expireSeconds;
    std::string authKey = generateAuthKey(appName, streamName, timestamp, m_pushKey);
    return "rtmp://" + m_pushDomain + "/" + appName + "/" + streamName + "?auth_key=" + authKey;
}

// ADDRESS: FIRMWAREEXE 0x00262f3c
// SYMBOL: _ZNK19AliLiveUrlGenerator19generateRTMPPlayUrlERKSsS1_j
std::string AliLiveUrlGenerator::generateRTMPPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const
{
    long timestamp = time(0) + expireSeconds;
    std::string authKey = generateAuthKey(appName, streamName, timestamp, m_playKey);
    return "rtmp://" + m_playDomain + "/" + appName + "/" + streamName + "?auth_key=" + authKey;
}

// ADDRESS: FIRMWAREEXE 0x002632b8
// SYMBOL: _ZN19AliLiveUrlGenerator18generateHLSAuthKeyERKSsS1_lS1_
std::string AliLiveUrlGenerator::generateHLSAuthKey(const std::string &appName, const std::string &streamName, long timestamp, const std::string &key)
{
    std::string uri = "/" + appName + "/" + streamName + ".m3u8";
    std::string ts = std::to_string(static_cast<unsigned long long>(timestamp));
    std::string s = uri + "-" + ts + "-0-0-" + key;
    return ts + "-0-0-" + md5_hash(s);
}

// generateHLSPlayUrl (0x00263820, 892B) — still Section 5's
// AliLiveUrlGenerator TU (VA-contiguous 0x002622e0..0x00263820).

// ADDRESS: FIRMWAREEXE 0x00263820
// SYMBOL: _ZNK19AliLiveUrlGenerator18generateHLSPlayUrlERKSsS1_j
std::string AliLiveUrlGenerator::generateHLSPlayUrl(const std::string &appName, const std::string &streamName, unsigned int expireSeconds) const
{
    long timestamp = time(0) + expireSeconds;
    std::string authKey = generateHLSAuthKey(appName, streamName, timestamp, m_playKey);
    return "http://" + m_playDomain + "/" + appName + "/" + streamName + ".m3u8?auth_key=" + authKey;
}

