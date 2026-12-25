#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string>
#include <new>
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QDateTime>) && __has_include(<QtCore/QTextStream>)
#include <QtCore/QString>
#include <QtCore/QDateTime>
#include <QtCore/QTextStream>
#define FF_UTILS_QT 1
#else
#define FF_UTILS_QT 0
// Stub fallback preserves the 11 anchored plain -O2 rows (9 bound
// FUNCTION + convertToGrayImage/on_back_clicked sourceless) under
// their stored no-Qt cflags. Qt mode: real QString/QDateTime/QTextStream (stock
// PLTs for saveLog) + local QDebug stub (ff_batch11_mainwindow
// pattern; real qdebug.h wraps QLatin1String in quotes, stock does
// not) + QWidget::close stub (ff_batch7_ui2 pattern). New bodies
// are #if-guarded out in stub mode.
#endif

// TU layout (plain -O2 utils/app cluster, 11 anchored rows -- 9 bound
// FUNCTION rows in rebrew-functions.toml plus convertToGrayImage +
// on_back_clicked below, whose toml rows are sourceless verdict-only (RELOC, no
// kind/file/symbol; same C++ bind-source block as the zip-crypto
// twins in ff_batch10_serial_free.cpp), definitions VA-ordered
// strict ascending (@0x000aa764..0x0027233c; Qt-guarded unanchored
// saveLog @0x000ccdd4 + on_back_clicked @0x0023f36c sit in VA order
// between their anchored neighbours); class decls hoisted above so
// bodies can follow .symtab order):
// PrintList::PrintList @0x000aa764, QtLog openLog/closeLog/getFileSize
// @0x000ccc10..0x000ccc80, QrencodeApp::changePrinterName
// @0x001af01c, GuiderQrencode on_back_clicked @0x0023f36c (Qt-guarded)
// + convertToGrayImage @0x0024066c (both sourceless, see below),
// PRINTFLOG @0x00251dec (EXACT, 2B; STT_FILE rtmp.c -- last func in
// that TU's .symtab VA range @0x24af28..0x251dec, not a utils helper;
// rtmp.c home is bound in rtmp.c/lib_batch7_rtmp.c, `rehome
// 0x251dec=rtmp.c` refuses "does not define PRINTFLOG" (dest lacks
// body here), so keep anchor here; setCrashLogPath @0x000cd3b4
// consolidated into CrashBacktrace cluster ff_batch10_serial_free2.cpp),
// resource init/cleanup @0x002722fc..0x0027233c.
// QtLog ctor/shiftFiles @0x000cc98c/@0x000cccd0 live in
// ff_batch10_serial_qtlog.cpp (-O2 -std=gnu++11 -ffunction-sections);
// qInitResources_language lives in ff_batch9_free_funcs.cpp (plain
// -O2). Cross-file QtLog/resource consolidation needs a rebrew
// rebind + flag unification, so keep each anchor exactly once here.
// Consolidation re-verified 2026-12-13: openLog/closeLog/getFileSize here
// are contiguous with ctor/shiftFiles there (one original QtLog TU,
// 0x000cc98c..0x000cccd0) and match byte-identically under that TU's
// -ffunction-sections cflags, but `source rehome` refuses C++ method
// names and `source binding rebind` refuses .cpp targets (see
// ff_batch8_singletons.cpp header), so keep bindings split.
// Consolidation re-probed 2026-12-15 (rebrew 6.154.0, --dry-run):
// `source rehome 0xccc10=ff_batch10_serial_qtlog.cpp` refuses
// "does not define QtLog::openLog"; `0x251dec=rtmp.c` refuses
// "does not define PRINTFLOG"; qrc_resource.cpp destination
// (qInit/qCleanup :NAME forms dry-run clean, but dest_class D1
// @0x27233c has no parseable :NAME -- `::` splits the PATH:NAME
// spec) would split qrc_resource TU 2+1 and strand its 3 static
// resource arrays, so all 11 anchors stay here exactly once.
// Per-class homes (qtlog.cpp/printlist.cpp/guiderqrencode.cpp/
// qrencodeapp.cpp/qrc_resource.cpp) likewise refuse C++ bodies
// (see ff_batch9_moc02.cpp moc_filament probe).
// QrencodeApp is the same shape: changePrinterName here +
// updateUserInfo/on_refresh_clicked in ff_batch7_ui2.cpp are one
// original qrencodeApp.cpp STT_FILE TU (plain -O2 throughout);
// a rehome attempt (2026-12-14) corrupted the toml symbols via
// the :NAME form and was reverted. Keep split (see that TU).
// Within-file: changePrinterName @0x001af01c now sits in strict VA
// order between QtLog getFileSize @0x000ccc80 and GuiderQrencode
// convertToGrayImage @0x0024066c (was after on_back_clicked
// @0x0023f36c); QrencodeApp DECL stays in the hoisted layout block
// above, so this is a body reorder only -- no binding, cflags or
// codegen change (verified RELOC 18/18B after the move).
// GuiderQrencode pair likewise VA-ordered 2026-12-15: Qt-guarded
// on_back_clicked @0x0023f36c now precedes convertToGrayImage
// @0x0024066c (was inverted after it); decl stays hoisted, body
// reorder only -- no binding/cflags/codegen change (11/11 preserved).
// LIBRARY re-audit 2026-12-15 (lane 28): libstdc++.a 5/170B,
// libgcc.a 0, libqrencode 32/-O2 --dry-runs touch none of this
// TU's 11 anchors; convertToGrayImage @0x24066c + on_back_clicked
// @0x23f36c toml rows stay sourceless verdict-only RELOC.
// Attribution (2026-12-14, re-verified 2026-12-15): all anchored rows here are first-party
// FUNCTION, never LIBRARY -- incl. GuiderQrencode::convertToGrayImage
// @0x24066c (sourceless verdict-only toml row, see its anchor).
// Never `--apply match-lib` from this TU: libstdc++/Qt weak helpers
// emitted as byproducts are LIBRARY candidates only in a
// toml-owning lane, and applying here would mis-tag the FUNCTION rows.

// ============================================================
// Layouts hoisted (QtLog / QrencodeApp / PrintList / resource)
// ============================================================
// ============================================================

#if !FF_UTILS_QT
enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2,
    QtFatalMsg = 3
};
class QString {
public:
    struct Data { int ref; int alloc, size; unsigned short *data; unsigned short clean : 1; unsigned short simpletext : 1; unsigned short righttoleft : 1; unsigned short asciiCache : 1; unsigned short capacity : 1; unsigned short reserved : 11; unsigned short array[1]; };
    Data *d;
    QString();
    QString(const QString &);
    ~QString();
    QString &operator=(const QString &);
};
#else
// Local QDebug stub (ff_batch11_mainwindow pattern): Stream layout
// matches stock stores; const char* insert = stock _lsEPKc PLT,
// QLatin1String via QString::fromAscii (no quotes).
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
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(const QLatin1String &t) { stream->ts << QString::fromAscii(t.latin1()); return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
static const char *__attribute__((used)) s_utils_rodata_anchor() { return __func__; }
#endif

class QtLog {
public:
    // Static threshold _ZN5QtLog7logTypeE @0x6a0550 4B sec25 (.data word 2);
    // typed QtMsgType in owning TU ff_batch10_serial_qtlog.cpp (was int
    // here: same 4B mangling/size, inconsistent type). Decl-only here.
    static QtMsgType logType;
    std::string m_dir; // +0x00 (ctor TU ff_batch10_serial_qtlog.cpp: QtLog(dir,name,...), m_path = dir + "/" + name)
    std::string m_name; // +0x04
    int m_maxSize;    // +0x08 (ctor TU ff_batch10_serial_qtlog.cpp)
    int m_maxFiles;   // +0x0c (ctor TU ff_batch10_serial_qtlog.cpp)
    int m_fd;         // +0x10
    std::string m_path; // +0x14 (ctor TU ff_batch10_serial_qtlog.cpp: m_path = m_dir + "/" + m_name)

    int openLog();
    int closeLog();
    int getFileSize();
    int saveLog(QtMsgType type, const QString &msg);
    int shiftFiles();
};

// ============================================================

// Qt 4.8.6 widget head fragment (qwidget.h QWidgetData: winid WId
// +0x00, widget_attributes uint +0x04; QWidget::data +0x10 after
// QObject 8B + QPaintDevice vptr +0x08 + painters ushort +0x0c).
// Evidenced by changePrinterName @0x1af01c: [this+0x14]->ui,
// [ui+4]->widget, [widget+0x10]->data, [data+4] & 0x8000.
struct QWidgetData {
    uint32_t winid;             // +0x00 WId (Qt 4.8.6 qwidget.h:117)
    uint32_t widget_attributes; // +0x04 (uint qwidget.h:118; changePrinterName tests bit 0x8000)
};

// Qt 4.8.6 qpaintdevice.h:109 QPaintDevice { vptr; ushort
// painters; }: second base's vptr at +0x08, painters at +0x0c,
// 2B tail pad at +0x0e to 4B-align QWidget::data (qwidget.h:815)
// at +0x10. Named QPaintDeviceHead per ff_batch9_moc06.cpp twin;
// offsets/types unchanged (pad_0e was alignment-only padding).
struct QPaintDeviceHead {
    void *vptr;          // +0x08 QPaintDevice vptr
    uint16_t painters;   // +0x0c QPaintDevice::painters (ushort refcount)
    uint16_t pad_0e;     // +0x0e (tail pad to data alignment)
};

class QWidget {
public:
    void *vptr;          // +0x00 QObject vptr
    void *d_ptr;         // +0x04 QObject::d_ptr
    QPaintDeviceHead paintDev; // +0x08 QPaintDevice head (vptr+painters+pad)
    QWidgetData *data;   // +0x10 QWidget::data
#if FF_UTILS_QT
    bool close();
#endif
};

// Ui_QrencodeApp slots per Ui_QrencodeApp::setupUi @0x1af599 (4048B
// WEAK; stores [r4,#N] + setObjectName .rodata names, ctor PLTs
// GOT-decoded from .plt stubs): 14 pointer slots +0x00..+0x34,
// sizeof 0x38. PLT map: QWidgetC1 0x313e8 GOT 0x69faa8, QLabelC1
// 0x30cd8 GOT 0x69f858, QToolButtonC1 0x2efc8 GOT 0x69eecc (the
// former 0x30048/GOT 0x69f434 for "back" is operator new _Znwj, and
// former QWidgetC1 for "refresh" was wrong: refresh is QToolButton
//C1 @0x2efc8, store @0x1afaf4).
//   +0x00 "back"            QToolButtonC1 (store @0x1af65a)
//   +0x04 "qrcodeWidget"    QWidgetC1 (store @0x1af75c)
//   +0x08 "qrcodeTip"       QLabelC1 (store @0x1af7c4)
//   +0x0c "widget"          QWidgetC1 (store @0x1af896)
//   +0x10 "labelQrencode"   QLabelC1 (store @0x1af934)
//   +0x14 "refresh"         QToolButtonC1 (store @0x1afaf4)
//   +0x18 "noNetworkWidget" QWidgetC1 (store @0x1afb94)
//   +0x1c "noNetwork"       QLabelC1 (store @0x1afbfc)
//   +0x20 "accountWidget"   QWidgetC1 (store @0x1afcb6)
//   +0x24 "accountName"     QLabelC1 (store @0x1afd1e)
//   +0x28 "out"             QToolButtonC1 (store @0x1afdcc)
//   +0x2c "accountIcon"     QLabelC1 (store @0x1afe86)
//   +0x30 "lanWidget"       QWidgetC1 (store @0x1b0036)
//   +0x34 "lantip"          QLabelC1 (store @0x1b009e)
// changePrinterName dereferences only [ui+4]->data; slot *types*
// here are layout-only (all pointer-sized, same offsets). Trailing
// slots +0x20..+0x34 were formerly hidden (struct truncated at
// 0x20); extending sizeof changes no anchored body here (no
// Ui_QrencodeApp allocation in this TU).
class QToolButton;
class QLabel;
struct Ui_QrencodeApp {
    QToolButton *back;          // +0x00 "back" (QToolButtonC1, store @0x1af65a)
    QWidget *qrcodeWidget;  // +0x04 "qrcodeWidget" (changePrinterName @0x1af01e)
    QLabel *qrcodeTip;          // +0x08 "qrcodeTip" (QLabelC1)
    QWidget *widget;        // +0x0c "widget" (QWidgetC1)
    QLabel *labelQrencode;      // +0x10 "labelQrencode" (QLabelC1)
    QToolButton *refresh;       // +0x14 "refresh" (QToolButtonC1, store @0x1afaf4)
    QWidget *noNetworkWidget; // +0x18 "noNetworkWidget" (store @0x1afb94)
    QLabel *noNetwork;          // +0x1c "noNetwork" (QLabelC1)
    QWidget *accountWidget; // +0x20 "accountWidget" (QWidgetC1, store @0x1afcb6)
    QLabel *accountName;        // +0x24 "accountName" (QLabelC1, store @0x1afd1e)
    QToolButton *out;           // +0x28 "out" (QToolButtonC1, store @0x1afdcc)
    QLabel *accountIcon;        // +0x2c "accountIcon" (QLabelC1, store @0x1afe86)
    QWidget *lanWidget;     // +0x30 "lanWidget" (QWidgetC1, store @0x1b0036)
    QLabel *lantip;             // +0x34 "lantip" (QLabelC1, store @0x1b009e)
};

// QrencodeApp (above Ui_QrencodeApp spelling) is distinct from GuiderQrencode
// (QWidget, sole member ui +0x14 ::Ui_GuiderQrencode*, canonical in
// include/classes/GuiderQrencode.h; ctor @0x242700). No body here.
#if !FF_UTILS_QT
template <typename Enum> class QFlags {
    int i;
public:
    inline QFlags(Enum f = Enum(0)) : i(f) {}
    inline QFlags(const QFlags &o) : i(o.i) {}
    inline QFlags &operator|(Enum f) { i |= f; return *this; }
    inline operator Enum() const { return Enum(i); }
};
namespace Qt {
enum ImageConversionFlag { AutoColor = 0 };
typedef QFlags<ImageConversionFlag> ImageConversionFlags;
}
#endif

// Qt 4.8.6 QImage stub for GuiderQrencode::convertToGrayImage
// @0x24066c: width()/height() first, then QImage(w,h,5) constructed
// directly in the return slot (NRVO), inner loop over src lines.
// Real <QtGui/QImage> must NOT replace this stub: upstream
// QPaintDevice::width()/height() are inline metric(PdmWidth/Height)
// vcalls, but stock @0x24066c PLT-calls QImage::width/height
// directly (verified: PLT 0x308e4/0x31e14, GOT->dynsym) -- the real
// header would regress this RELOC to a vcall. Layout is identical
// (QPaintDeviceStub vptr+painters == upstream, d at +0x08).
class QPaintDeviceStub {
public:
    virtual ~QPaintDeviceStub();
protected:
    uint16_t painters;
};
class QImage : public QPaintDeviceStub {
public:
    enum Format { Format_Invalid = 0, Format_Mono, Format_MonoLSB, Format_Indexed8, Format_RGB32, Format_ARGB32, Format_ARGB32_Premultiplied, Format_RGB16, Format_ARGB8565_Premultiplied, Format_RGB666, Format_ARGB6666_Premultiplied, Format_RGB555, Format_ARGB8555_Premultiplied, Format_RGB888, Format_RGB444, Format_ARGB4444_Premultiplied };
    struct QImageData *d;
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
#if !FF_UTILS_QT
static inline int qRound(float d)
{
    return d >= 0.0f ? int(d + 0.5f) : int(d - int(d - 1) + 0.5f) + int(d - 1);
}
#endif
class Ui_GuiderQrencode;
class GuiderQrencode : public QWidget {
public:
    // Canonical member is ::Ui_GuiderQrencode* ui (GuiderQrencode.h,
    // ctor @0x242700 str [this,#20]; stock setupUi symbol
    // _ZN17Ui_GuiderQrencode7setupUiEP7QWidget proves the global
    // ::Ui_* spelling, not Ui::). Forward-declared pointer here
    // (incomplete type suffices: convertToGrayImage @0x24066c never
    // touches ui, offset pinned below) -- former void* spelling
    // discarded the evidenced type/size (4B pointer, same offset).
    ::Ui_GuiderQrencode *ui; // +0x14
    QImage convertToGrayImage(const QImage &src);
#if FF_UTILS_QT
    void on_back_clicked();
#endif
};

class QrencodeApp : public QWidget {
public:
    // QrencodeApp : QWidget (_ZTI11QrencodeApp -> _ZTI7QWidget):
    // QWidget head ends +0x14 (data at +0x10), first derived
    // member ui at +0x14 (asm 0x1af01c: ldr [r0,#0x14], verified
    // rebrew binary asm show 0x1af01c). Head inherited from
    // QWidget above instead of re-spelled word-for-word
    // (vptr/d_ptr/QPaintDeviceHead{paintDev}/data at same
    // offsets; the QWidget stub is non-polymorphic, so no vtable added
    // and ui stays +0x14, codegen unchanged).
    Ui_QrencodeApp *ui;   // +0x14 (canonical Ui_QrencodeApp per
                            // flashforge_ui.cpp/moc_metacall.cpp)

    void createQrencode();
    void changePrinterName();
};

// Offset pins (ctor/changePrinterName asm: GuiderQrencode ui
// str [this,#20] @0x242724, QrencodeApp ui ldr [r0,#0x14]
// @0x1af01c, QWidget data at +0x10): fail compile on head drift.
// Typedef-char form (TU default cflags lack -std=gnu++11).
typedef char utils_assert_qwidget_data[(sizeof(QWidget::data) == 4 &&
    __builtin_offsetof(QWidget, data) == 0x10) ? 1 : -1];
typedef char utils_assert_guider_ui[( __builtin_offsetof(GuiderQrencode, ui) == 0x14) ? 1 : -1];
typedef char utils_assert_qrencode_ui[( __builtin_offsetof(QrencodeApp, ui) == 0x14) ? 1 : -1];
typedef char utils_assert_qrencode_widget[( __builtin_offsetof(Ui_QrencodeApp, qrcodeWidget) == 0x04) ? 1 : -1];

#if !FF_UTILS_QT
struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN9PrintList16staticMetaObjectE
    // @0x3d7a38 (16B .rodata) = {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8 (.bss, 16B), stringdata _ZL28qt_meta_stringdata_PrintList
    // @0x3d7a48 (11B), data _ZL22qt_meta_data_PrintList @0x3d7a54 (60B,
    // 0 methods), extra @0x3d7ae0 (8B)}; cf. ff_batch8_app_helpers.cpp /
    // ff_batch9_moc05.cpp stubs. The former empty stub understated
    // sizeof(QMetaObject) (0 vs 16B) for the staticMetaObject decl below.
    const QMetaObject *superdata;   // +0x00
    const char *stringdata;         // +0x04
    const uint32_t *data;           // +0x08
    const void *extradata;          // +0x0c
    // Qt 4.8.6 qobjectdefs.h QMetaObject::Call enumerators in order
    // (cf. ff_batch9_moc04.cpp stub): InvokeMetaMethod,
    // ReadProperty, WriteProperty, ResetProperty,
    // QueryPropertyDesignable, QueryPropertyScriptable,
    // QueryPropertyStored, QueryPropertyEditable, QueryPropertyUser,
    // CreateInstance. No metacall body in this TU dispatches on it;
    // spelling the full enum keeps the stub faithful to stock.
    enum Call {
        InvokeMetaMethod = 0,
        ReadProperty,
        WriteProperty,
        ResetProperty,
        QueryPropertyDesignable,
        QueryPropertyScriptable,
        QueryPropertyStored,
        QueryPropertyEditable,
        QueryPropertyUser,
        CreateInstance
    };
};
#endif

#if !FF_UTILS_QT
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    void *d_ptr; // +0x04
    QObject(QObject *parent = 0);
};
#endif

struct QReadWriteLockPrivate;
class QReadWriteLock {
public:
    QReadWriteLock();
    ~QReadWriteLock();
private:
    QReadWriteLockPrivate *d; // +0x00 (4B; Qt 4.8.6 qreadwritelock.h)
};

// PrintList (_ZTV9PrintList @0x3d7aa8, 56B; vptr slots at +8:
// metaObject/qt_metacast/qt_metacall/D1/D0 + QObject slots):
// QObject() -> vptr store, QReadWriteLock() at +0x08,
// vector member at +0x0c whose _M_{start,finish,end} words ctor
// zeroes (+0x0c/+0x10/+0x14; D1 0xaa510 runs QString dtors over
// [start..finish) then frees via start). Element stride is 60B
// (see StrVec note below): each element destroys only its three
// trailing QString words at +0x30/+0x34/+0x38.
class PrintList : public QObject {
public:
    // Stock SMO _ZN9PrintList16staticMetaObjectE @0x3d7a38 (16B
    // .rodata sec15 OBJECT GLOBAL): {super _ZN7QObject16staticMetaObjectE
    // @0x6a14b8, stringdata _ZL28qt_meta_stringdata_PrintList
    // @0x3d7a48 (11B), data _ZL22qt_meta_data_PrintList @0x3d7a54
    // (60B, 0 methods), extra @0x3d7ae0}. Decl only here (ctor TU,
    // cf. moc_meta_object.cpp metaObject()).
    static const QMetaObject staticMetaObject;
    // _ZN9PrintList25staticMetaObjectExtraDataE @0x3d7ae0, 8B OBJECT
    // GLOBAL HIDDEN sec15 (.rodata) = {0, qt_static_metacall
    // @0x268c6d} (verified .rodata words + SMO word4 @0x3d7a38+12);
    // cf. classes/PrintList.h. Real Qt 4.8.6 type
    // QMetaObjectExtraData {objects*, static_metacall} (8B ARM32,
    // qobjectdefs.h). Decl only here (ctor TU).
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    QReadWriteLock m_lock; // +0x08 (4B, single Private* d; qreadwritelock.h)
    // Member at +0x0c is the libstdc++ _Vector_base triple
    // _M_start/_M_finish/_M_end_of_storage (3 words - also the Qt4
    // QList layout): ctor @0xaa764 zeroes +0x0c/+0x10/+0x14 exactly
    // (str [r0],#8 null vtable-dispatch word then str [r4,#0xc/#0x10/#0x14]=0).
    // D1 @0xaa510 runs QString dtors over [+0x0c.start..+0x10.finish)
    // stepping by 60B per element (adds r4,#60; only the QString
    // words at element+0x30/+0x34/+0x38 are destroyed, in reverse
    // order, via QString::free when the Data refcount hits 0) then
    // frees via +0x0c: element size 60B, not 4B. printList @0xaa804
    // confirms: element count = (finish-start)>>2 * 0xeeeeeeef >> 32
    // (divide words by 15). StrVec keeps the verified triple words;
    // the 60B element type itself is not spelled in this TU.
    struct StrVec {
        // libstdc++ _Vector_base member names for the three
        // evidenced words (ctor @0xaa764 zeroes +0x0c/+0x10/+0x14;
        // D1 @0xaa510 walks [start..finish) at 60B/element): renamed
        // from m_begin/m_finish/m_capacity handles to the stock
        // _M_* spellings; offsets/types unchanged.
        void **_M_start;             // +0x0c _Vector_base::_M_start
        void **_M_finish;            // +0x10 _M_finish
        void **_M_end_of_storage;    // +0x14 _M_end_of_storage
    };
    StrVec m_vec; // +0x0c..+0x17 (std::vector<60B element> _Vector_base triple)

    PrintList();
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~PrintList();
};

// ============================================================

extern bool qRegisterResourceData(int version, const unsigned char *tree,
                                  const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree,
                                    const unsigned char *name, const unsigned char *data);

// Stock rcc res set is LOCAL .rodata (.symtab sec15 OBJECT LOCAL:
// _ZL16qt_resource_data @0x3e8330 size 0x1ab756, _ZL16qt_resource_name
// @0x593a88 size 10954, _ZL18qt_resource_struct @0x596554 size 6356;
// qInitResources_resource literal pool). No qt_resource_*_res globals
// exist in .symtab (cf. ff_batch7_extra.cpp), and no other TU
// references these names, so keep them TU-local: external linkage
// here invented GLOBAL _Z16qt_resource_data_res etc. and would
// collide with the lang set if linked together. Spell the arrays
// with the stock qt_resource_* names (static => LOCAL
// _ZL16qt_resource_data etc., exactly the .symtab symbols above;
// the _res suffix emitted _ZL20qt_resource_data_res, absent from
// firmwareExe). Lang set in ff_batch9_free_funcs.cpp uses the same
// stock names as distinct LOCAL symbols (VA distinguishes them:
// _data @0x597e28 size 0x7267a, _name @0x60a4a4 size 664, _struct
// @0x60a73c size 238) -- rename there is that TU's scope.
static const unsigned char qt_resource_data[0x1ab756] = { 1 };
static const unsigned char qt_resource_name[10954] = { 2 };
static const unsigned char qt_resource_struct[6356] = { 3 };

// ============================================================
// VA-ordered definitions (.symtab ascending)
// ============================================================

// PrintList @0x000aa764
// ADDRESS: FIRMWAREEXE 0x000aa764
// SYMBOL: _ZN9PrintListC1Ev
PrintList::PrintList()
    : QObject(0)
{
    m_vec._M_start = 0;
    m_vec._M_finish = 0;
    m_vec._M_end_of_storage = 0;
}

// QtLog @0x000ccc10..0x000ccc80
// ADDRESS: FIRMWAREEXE 0x000ccc10
// SYMBOL: _ZN5QtLog7openLogEv
int QtLog::openLog()
{
    if (m_fd >= 0)
        return 0;
    m_fd = open(m_path.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0666);
    if (m_fd < 0) {
        fprintf(stderr, "open log failed: %s\n", strerror(errno));
        return -errno;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ccc60
// SYMBOL: _ZN5QtLog8closeLogEv
int QtLog::closeLog()
{
    if (m_fd >= 0) {
        close(m_fd);
        m_fd = -1;
    }
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000ccc80
// SYMBOL: _ZN5QtLog11getFileSizeEv
int QtLog::getFileSize()
{
    if (m_fd < 0)
        return 0;
    struct stat st;
    if (fstat(m_fd, &st) < 0) {
        fprintf(stderr, "get file size failed: %s\n", strerror(errno));
        return -errno;
    }
    return st.st_size;
}

#if FF_UTILS_QT
// saveLog @0x000ccdd4 (1006B): rotation when getFileSize()>=m_maxSize,
// then timestamp+level prefix, write(msg), return 0/-errno. Stock
// strings: "yyyy.MM.dd hh:mm:ss.zzz" @0x3a8df0, " <DEBUG> "/
// " <WARNING> "/" <CRITICAL> "/" <FATAL> " (tbh dispatch), "\n".
// Stock formulation (PLT/GOT-verified against firmwareExe):
//   line = currentDateTimeUtc().toString("yyyy...")  -- assign
//     fromAscii temporary into null QString (shared_null ref
//     inc ldrex at 0xccce2e, fromAscii @0x3a8df0), then toString PLT
//   line.append(fromAscii(" <DEBUG> ")) etc per switch arm
//     (append(QString) PLT 0x3185c, fromAscii 0x2fab4 each arm;
//     default arm " <UNKNOWN> " via bhi.w to 0xcd0be)
//   line.append(msg); line.append(fromAscii("\n"))  @0x3cc000-ish
//     (0x3cfe5c is "\n" in .rodata; our earlier 0x3a8e34 probe was
//     the CRITICAL string, not the newline)
//   write(m_fd, line.toAscii().data-ish...) -- stock calls
//     toAscii PLT 0x31b70 then std::string ctor (0x2f9f0, args
//     [data+8]/[data+0xc] = QByteArray _Rep base/size) then
//     write PLT 0x2ecfc with string data/size, qFree on the
//     QByteArray buffer after (0x30470).
// Early exits: openLog/getFileSize failures return the callee
// negative directly (mov r4,r0; epilogue @0xccbc, no -errno
// recompute); write failure shares @0xcd092 (strerror/fprintf
// "write to log failed: %s\n" @0x3a8e5c, result=-errno via
// __errno_location @0x2f800) and success clamps to 0
// (cmp r4,#0; it ge; movge r4,#0 @0xccf82); shiftFiles failure
// writes "shiftFiles failed\n" via fwrite (r2=0x12=18) @0xcd070.
// Stock slot order (52B frame): QDateTime result at sp+4 is
// currentDateTimeUtc()'s hidden return, computed BEFORE line's
// shared_null store at sp+8; std::string text at sp+16 is
// declared before the switch temps but built after toAscii.
// (unbound VA, no ADDRESS anchor: ctor-temp formulation below
// is 1066B vs stock 1006B; remaining delta is EH landing-pad
// sharing -- stock calls ~QString/~QDateTime destructors
// out-of-line per temp with one _M_dispose.part.0 cleanup,
// candidate repeats inline QString dtor bodies per pad.)
// SYMBOL: _ZN5QtLog7saveLogE9QtMsgTypeRK7QString
int QtLog::saveLog(QtMsgType type, const QString &msg)
{
    if (m_fd < 0) {
        int openRet = openLog();
        if (openRet < 0)
            return openRet;
    }
    int fileSize = getFileSize();
    if (fileSize < 0)
        return fileSize;
    if (fileSize >= m_maxSize) {
        if (m_fd >= 0) {
            close(m_fd);
            m_fd = -1;
        }
        int shiftRet = shiftFiles();
        if (shiftRet < 0) {
            fwrite("shiftFiles failed\n", 1, 0x12, stderr);
            return shiftRet;
        }
        int openRet2 = openLog();
        if (openRet2 < 0)
            return openRet2;
    }
    QDateTime now = QDateTime::currentDateTimeUtc();
    QString line;
    line.append(now.toString("yyyy.MM.dd hh:mm:ss.zzz"));
    switch (type) {
    case QtDebugMsg: line.append(QString::fromAscii(" <DEBUG> ")); break;
    case QtWarningMsg: line.append(QString::fromAscii(" <WARNING> ")); break;
    case QtCriticalMsg: line.append(QString::fromAscii(" <CRITICAL> ")); break;
    case QtFatalMsg: line.append(QString::fromAscii(" <FATAL> ")); break;
    default: line.append(QString::fromAscii(" <UNKNOWN> ")); break;
    }
    line.append(msg);
    line.append(QString::fromAscii("\n"));
    QByteArray bytes = line.toAscii();
    std::string text(bytes.constData(), bytes.size());
    int result = write(m_fd, text.data(), text.size());
    if (result >= 0)
        result = 0;
    else {
        fprintf(stderr, "write to log failed: %s\n", strerror(errno));
        result = 0 - errno;
    }
    return result;
}
#endif

// ADDRESS: FIRMWAREEXE 0x001af01c
// SYMBOL: _ZN11QrencodeApp17changePrinterNameEv
void QrencodeApp::changePrinterName()
{
    if (ui->qrcodeWidget->data->widget_attributes & 0x8000) {
        createQrencode();
    }
}

// GuiderQrencode @0x0024066c (guiderQrencode.cpp TU; sibling
// QrencodeApp twin in ff_batch10_serial_free2.cpp has conversion
// guards, this variant constructs gray directly in return slot).
// First-party, not library: toml row sourceless
// verdict-only (no kind/file/symbol), C++ bind-source block
// (see TU header); do not --apply match-lib from this TU, which
// would mis-tag the 9 bound first-party rows.
#if FF_UTILS_QT
// on_back_clicked @0x0023f36c (412B): stock is
//   qDebug() << __FILE__ << __func__; close();
// File string "../source/guider/guiderQrencode.cpp" @0x3ccb64 is
// the FIRST fromAscii (0x2fab4) at 0x23f3c4, func string
// "on_back_clicked" @0x3cc99c the second at 0x23f402 (inlined
// __func__, not a passed char*); close() is called on this
// (r6 preserved across the debug chain, blx 0x2fa00 at 0x23f4d0).
// Earlier body swapped the two arguments and called close() on
// the QDebug stream object via the stub, hence STUB 158/412.
// ADDRESS: FIRMWAREEXE 0x0023f36c
// SYMBOL: _ZN14GuiderQrencode15on_back_clickedEv
void GuiderQrencode::on_back_clicked()
{
    qDebug() << "../source/guider/guiderQrencode.cpp" << "on_back_clicked";
    close();
}
#endif

// ADDRESS: FIRMWAREEXE 0x0024066c
// SYMBOL: _ZN14GuiderQrencode18convertToGrayImageERK6QImage
QImage GuiderQrencode::convertToGrayImage(const QImage &src)
{
    int w = src.width();
    int h = src.height();
    QImage gray(w, h, QImage::Format_ARGB32);
    for (int y = 0; y < h; ++y) {
        const unsigned char *srcLine = src.constScanLine(y);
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

// C helpers @0x00251dec
// ============================================================

extern "C" {

// ADDRESS: FIRMWAREEXE 0x00251dec
// SYMBOL: PRINTFLOG
void PRINTFLOG()
{
}

} // extern "C"

// Qt resource @0x002722fc..0x0027233c
// ADDRESS: FIRMWAREEXE 0x002722fc
// SYMBOL: _Z23qInitResources_resourcev
int qInitResources_resource()
{
    qRegisterResourceData(0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x0027231c
// SYMBOL: _Z26qCleanupResources_resourcev
int qCleanupResources_resource()
{
    qUnregisterResourceData(0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
    return 1;
}

struct qCleanupResources_resource__dest_class__ {
    ~qCleanupResources_resource__dest_class__();
};

// ADDRESS: FIRMWAREEXE 0x0027233c
// SYMBOL: _ZN40qCleanupResources_resource__dest_class__D1Ev
qCleanupResources_resource__dest_class__::~qCleanupResources_resource__dest_class__()
{
    qUnregisterResourceData(0x01, qt_resource_struct, qt_resource_name, qt_resource_data);
}
