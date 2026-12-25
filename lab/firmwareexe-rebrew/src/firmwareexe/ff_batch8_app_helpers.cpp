#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>
#include <termios.h>
#include <pthread.h>
#include <string>
#include <vector>

// TU: ff_batch8_app_helpers.cpp — first-party free helpers and small
// class bodies (onReadFileData/videoOnReadFileData/timezoneWriteCb/
// wifiCountryWriteCb/fileScanThread/open_max, GlobalApplication +
// OssLogUploader dtors, ShowFileList/Serial/License/AppRegInfo/
// CloudDecompressingDialog/CameraFacade/SetParameter) plus 10 Qt
// 4.8.6 qMetaTypeDeleteHelper/qMetaTypeConstructHelper weak
// instantiations (upstream third_party/qt/src/corelib/kernel/
// qmetatype.h:132-144, LIBRARY not first-party FUNCTION; bodies
// stay here while rebrew-functions.toml binds the 8 contested VAs to
// this file as kind="FUNCTION" (verified retag path in the
// qMetaType note below; toml rows still pending that retag).
// Default -O2 unless toml says otherwise; do not merge -O0 ffsdk
// bodies here.
// STT_FILE provenance (tools/cpp_elf_import.py tus mapping-symbol
// map, verified 2026-12-14): this grab-bag spans 13 original TUs --
// mainWindow.cpp (timezoneWriteCb; qMetaType helpers in the same
// VA cluster), OssLogUploader.cpp (onReadFileData, OssLogUploader
// D1/D0), Serial.cpp (errmsg/close), license.cpp (on_down/up_pressed),
// GlobalApplication.cpp (D1/D0), appClient.cpp (videoOnReadFileData,
// AppRegInfo ctor), printList.cpp (fileScanThread), Wifi.cpp
// (wifiCountryWriteCb), Tool.cpp (open_max), showFileList.cpp
// (getQueueListFile), cloudDecompressingDialog.cpp (showDialog),
// moc_setParameter.cpp and moc_CameraFacade.cpp (qt_static_metacall
// each). All bound rows use project-default -O2 (no per-row cflags
// override), so flag class is not the blocker; splitting into
// class-owned TUs needs new files plus rebrew-functions.toml
// rebinds, and `source rehome VA=file:method` rewrites the row
// symbol to _method (verified dry-run) -- keep the bodies here
// until a symbol-preserving rehome lands.

// ============================================================
// Qt minimal forward declarations
// ============================================================

struct QMetaObject {
    // Stock Qt 4.8.6 QMetaObject is 16B: _ZN12SetParameter16staticMetaObjectE
    // @0x3dc868 and _ZN12CameraFacade16staticMetaObjectE @0x3e5e20 are
    // 16B OBJECT .rodata; upstream qobjectdefs.h nests the four words
    // in private `d` (superdata/stringdata/data/extradata) — same
    // offsets/size, named per upstream (activate only takes ptr).
    struct {
        const QMetaObject *superdata;   // +0x00
        const char *stringdata;         // +0x04
        const uint32_t *data;           // +0x08
        const void *extradata;          // +0x0c
    } d;
    enum Call { InvokeMetaMethod = 0 };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QEvent;
class QTimerEvent;
class QChildEvent;
class QObject {
public:
    QObject(QObject *parent = 0);
    // Stock Qt 4.8.6 slot order (_ZTV24CloudDecompressingDialog
    // @0x3e8220 264B, _ZTV12CameraFacade @0x3e5f00 56B, _ZTV6Serial
    // @0x3d7b80 56B; AP = vtable+8): AP0 metaObject, AP1 qt_metacast,
    // AP2 qt_metacall, AP3 D1/D2, AP4 D0, AP5 event, AP6 eventFilter,
    // AP7 timerEvent, AP8 childEvent, AP9 customEvent, AP10
    // connectNotify, AP11 disconnectNotify. Was dtor-only, putting
    // D1/D0 at AP0/1; QWidget v1..v10/q_metacall pads then landed at
    // AP2..12 with wrong identities (cf. moc_metacast.cpp:147 /
    // ff_batch8_settings_ui.cpp QObject stub, same AP layout).
    // No d_ptr member: this TU's stub bases stay vptr-only (4B),
    // so derived pads below keep canonical +0x14 offsets.
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
};

class QPostEventList;
class QWSEvent;
class QApplication : public QObject {
public:
    // Stock QApplication adds AP12 notify (overridden by
    // GlobalApplication), AP13 compressEvent, AP14 qwsEventFilter
    // after inherited QObject AP0..11 (classes-rtti.json
    // _ZTV17GlobalApplication @0x3e3300 68B: slot5 QApplication::event,
    // slot12 GlobalApplication::notify @0x1a9cf4, slot13
    // QApplication::compressEvent, slot14 QApplication::qwsEventFilter).
    // Without these, this TU emitted a 56B truncated
    // _ZTV17GlobalApplication (verified by .o symtab audit).
    virtual bool event(QEvent *); // AP5 override, stock QApplication::event
    virtual bool notify(QObject *, QEvent *); // AP12
    virtual bool compressEvent(QEvent *, QObject *, QPostEventList *); // AP13
    virtual bool qwsEventFilter(QWSEvent *); // AP14
    virtual ~QApplication();
};

typedef int QFlag;
template <typename Enum>
class QFlags {
    typedef void **Zero;
    int i;
public:
    typedef Enum enum_type;
    QFlags(const QFlags &f) : i(f.i) {}
    QFlags(Enum f) : i(f) {}
    QFlags(Zero = 0) : i(0) {}
    QFlags(QFlag f) : i(f) {}
};

class QEventLoop {
public:
    enum ProcessEventsFlag {
        AllEvents = 0x00,
        ExcludeUserInputEvents = 0x01,
        ExcludeSocketNotifiers = 0x02,
        WaitForMoreEvents = 0x04,
        X11ExcludeTimers = 0x08,
        EventLoopExec = 0x20,
        DialogExec = 0x40
    };
    typedef QFlags<ProcessEventsFlag> ProcessEventsFlags;
};

class QCoreApplication {
public:
    static void processEvents(QEventLoop::ProcessEventsFlags flags = QEventLoop::AllEvents);
};

class QWidget : public QObject {
public:
    // QWidget adds AP12 devType + AP13 setVisible (stock
    // _ZNK7QWidget7devTypeEv, _ZN7QWidget10setVisibleEb UND @0x30cb4;
    // _ZTV24CloudDecompressingDialog word15 = _ZN7QDialog10setVisibleEb
    // @0x31c1c at AP13). Was v1..v10 placeholders at AP5..14; only
    // setVisible is called in this TU (showDialog +0x34), now at
    // stock AP13 via true Qt names/signatures (no phantom _ZN7QWidget2v*).
    virtual int devType() const; // AP12
    virtual void setVisible(bool visible); // AP13, +0x34
};

class QDialog : public QWidget {
public:
    // Override only: qt_metacall stays inherited AP2 (stock
    // QDialog::qt_metacall overrides QObject's at same slot) and
    // setVisible overrides QWidget::setVisible at AP13 with the
    // stock QDialog mangling (_ZN7QDialog10setVisibleEb).
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual void setVisible(bool visible); // AP13 override, +0x34
};

class QAbstractSlider {
public:
    int sliderPosition() const;
    void setSliderPosition(int);
};

class QScrollBar : public QAbstractSlider {
};

class QAbstractScrollArea {
public:
    QScrollBar *verticalScrollBar() const;
};

// Ui::License::textEdit is QTextEdit* (ff_batch11_dialogs.cpp:
// #include <QtGui/QTextEdit>, Ui spec textEdit at +0x04;
// License::initWidget calls font()/setFont()/
// setVerticalScrollBarPolicy on it). Modelled here as the
// QAbstractScrollArea subclass actually used by on_up/down_pressed
// so the pointer type matches evidence without pulling real Qt
// headers into this TU.
class QTextEdit : public QAbstractScrollArea {
};

// Qt 4.8.6 (upstream corelib/kernel/qmetatype.h:132-144
// qMetaTypeDeleteHelper/qMetaTypeConstructHelper<T>): weak template
// instantiations 0x0005dbe8..0x0005dc4c and the Ss pair
// @0x0005dc68/@0x0005dcb4 from the stock mainWindow TU.
// Third-party LIBRARY code, not first-party FUNCTION. Bodies are
// emitted only here — lib_batch9_oss_dtors.cpp (-O0 -fno-exceptions
// OSS dtors) declares but never defines them, so duplicating them
// there would emit the same weak symbols from an incompatible-flag
// TU. The 10 VAs below carry bare //0x comments, not ADDRESS
// anchors: explicit template instantiations have no single source
// declaration to anchor, and a stacked ADDRESS line errors "address
// must precede exactly one declaration" (same pattern as
// lib_batch7_tinyxml2.cpp MemPoolT instantiations). Scratch probe
// 2026-12-14: instantiating the staged upstream header
// (build/upstream-libs/qt-4.8.6/include/QtCore/QMetaType) with
// Linaro 4.9.4 -O2 gives identical sizes (enum Delete 4B,
// enum Construct 26B, Ss Construct 52B, Ss Delete 100B), so the
// hand bodies below are byte-equivalent; a guarded include would
// be dead code under the recorded cflags (no -I) and risks
// redefining the enums, so keep the stubs. The 8 contested
// VAs are bound in rebrew-functions.toml to this file as
// kind="FUNCTION" (RELOC) — a known mis-tag; the Ss pair are
// sourceless LIBRARY rows (note "Qt 4.8.6", 52B/100B) whose bodies
// now also live here (scratch-compiled Ss sizes match stock
// exactly). Retag path verified dry-run in rebrew 6.154.0
// (2026-12-15): `library bind-source` refuses .cpp; retire alone
// blocks `match-lib --apply`, but retire→`orphans drop`→
// `match-lib --apply` on this file creates LIBRARY rows (8
// applied). Rows remain FUNCTION pending that toml retag.

enum dev_action_t {};
enum Filament_Type {};
enum ExtruderType {};
enum Icon_Type {};

template <typename T>
void qMetaTypeDeleteHelper(T *t)
{
    delete t;
}

template <typename T>
void *qMetaTypeConstructHelper(const T *t)
{
    if (!t)
        return new T();
    return new T(*static_cast<const T *>(t));
}

// 0x0005dbe8
template void qMetaTypeDeleteHelper<dev_action_t>(dev_action_t *);
// 0x0005dbec
template void qMetaTypeDeleteHelper<Filament_Type>(Filament_Type *);
// 0x0005dbf0
template void qMetaTypeDeleteHelper<ExtruderType>(ExtruderType *);
// 0x0005dbf4
template void qMetaTypeDeleteHelper<Icon_Type>(Icon_Type *);

// 0x0005dbf8
template void *qMetaTypeConstructHelper<dev_action_t>(const dev_action_t *);
// 0x0005dc14
template void *qMetaTypeConstructHelper<Filament_Type>(const Filament_Type *);
// 0x0005dc30
template void *qMetaTypeConstructHelper<ExtruderType>(const ExtruderType *);
// 0x0005dc4c
template void *qMetaTypeConstructHelper<Icon_Type>(const Icon_Type *);

// 0x0005dc68 (sourceless LIBRARY row, 52B; body here so the weak
// instantiation is not sourceless-only)
template void *qMetaTypeConstructHelper<std::string>(const std::string *);
// 0x0005dcb4 (sourceless LIBRARY row, 100B)
template void qMetaTypeDeleteHelper<std::string>(std::string *);

// ============================================================
// Free FlashForge callbacks & helpers
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00044864
// SYMBOL: _ZL15timezoneWriteCbPvjjS_
// Stock .symtab: LOCAL FUNC @0x00044865, 28B. The former global
// spelling mangled _Z15timezoneWriteCbPvjjS_ (GLOBAL, absent).
// `static __attribute__((used))` emits the LOCAL spelling and
// keeps the definition for rebrew extraction (same pattern as
// writeCrashToFd in ff_batch10_serial_free2.cpp).
static __attribute__((used)) size_t timezoneWriteCb(void *contents, size_t size, size_t nmemb, void *userp)
{
    if (!userp)
        return 0;
    size_t total = size * nmemb;
    static_cast<std::string *>(userp)->append(static_cast<const char *>(contents), total);
    return total;
}
// rebrew-functions.toml still binds VA 0x00044864 to the former
// GLOBAL spelling _Z15timezoneWriteCbPvjjS_; emit it as an alias
// of the stock LOCAL body so `--all` extraction finds a candidate
// (single-file SYMBOL anchor above keeps the _ZL spelling).
size_t timezoneWriteCb_alias(void *contents, size_t size, size_t nmemb, void *userp)
    __asm__("_Z15timezoneWriteCbPvjjS_") __attribute__((alias("_ZL15timezoneWriteCbPvjjS_")));

class PrintList : public QObject {
public:
    static PrintList *getInstance();
    void doFileScan();
};


// ADDRESS: FIRMWAREEXE 0x000b17d8
// SYMBOL: _ZL14fileScanThreadPv
// Stock LOCAL FUNC @0x000b17d9, 14B; former global spelling absent.
static __attribute__((used)) void *fileScanThread(void *)
{
    PrintList::getInstance()->doFileScan();
    return 0;
}
// Alias for the toml GLOBAL spelling _Z14fileScanThreadPv (see
// timezoneWriteCb note above); stock body is the _ZL spelling.
void *fileScanThread_alias(void *)
    __asm__("_Z14fileScanThreadPv") __attribute__((alias("_ZL14fileScanThreadPv")));

namespace WIFINAMESPACE {
size_t wifiCountryWriteCb(void *contents, size_t size, size_t nmemb, void *userp)
    __asm__("_ZN13WIFINAMESPACEL18wifiCountryWriteCbEPvjjS0_");
// Alias for the toml GLOBAL spelling (no L); stock body below
// carries the LOCAL (L) spelling via the asm label above.
size_t wifiCountryWriteCb_alias(void *contents, size_t size, size_t nmemb, void *userp)
    __asm__("_ZN13WIFINAMESPACE18wifiCountryWriteCbEPvjjS0_")
    __attribute__((alias("_ZN13WIFINAMESPACEL18wifiCountryWriteCbEPvjjS0_")));
}


// ADDRESS: FIRMWAREEXE 0x000d372c
// SYMBOL: _ZN13WIFINAMESPACEL18wifiCountryWriteCbEPvjjS0_
// Stock .symtab: LOCAL FUNC @0x000d372d, 28B (L = internal linkage);
// the former global spelling mangled the absent GLOBAL symbol.
// `static` would emit the L-spelling but GCC drops the unused
// static definition (verified EXTRACT_ERROR); the asm label pins
// the stock LOCAL spelling while keeping a global definition
// rebrew can extract (same pattern as the g_Base64Chars externs).
size_t WIFINAMESPACE::wifiCountryWriteCb(void *contents, size_t size, size_t nmemb, void *userp)
{
    if (!userp)
        return 0;
    size_t total = size * nmemb;
    static_cast<std::string *>(userp)->append(static_cast<const char *>(contents), total);
    return total;
}

// _ZL7openmax @0x6a210c (.bss sec26, 4B OBJECT LOCAL, vpopen TU static
// shared with _ZL8childpid/_ZL5maxfd at +4/+8; open_max loads 0x6a210c
// and vpopen stores open_max() return at maxfd). No _ZL9g_openmax exists.
// Kept long (4B on ARM32, same size as int); the vpopen_statics
// block in ff_batch9_free_funcs.cpp spells the same _ZL7openmax
// symbol `long openmax` (was int, a conflicting-TU type). The long
// spelling here is what lets GCC emit the 68B original (int folds
// the sysconf<0 tail to 34B). Name corrected to openmax to match .symtab.
static long openmax = 0;

// ADDRESS: FIRMWAREEXE 0x0015bce8
long open_max()
{
    if (openmax == 0) {
        errno = 0;
        if ((openmax = sysconf(_SC_OPEN_MAX)) < 0) {
            if (errno == 0)
                openmax = 1024;
            else
                printf("sysconf error for _SC_OPEN_MAX");
        }
    }
    return openmax;
}

// ADDRESS: FIRMWAREEXE 0x001b0958
// SYMBOL: _ZL19videoOnReadFileDataPvjjP8_IO_FILE
// Stock LOCAL FUNC @0x001b0959, 14B; former global spelling absent.
static __attribute__((used)) size_t videoOnReadFileData(void *ptr, size_t size, size_t nmemb, FILE *fp)
{
    if (!fp)
        return 0;
    return fread(ptr, size, nmemb, fp);
}
// Alias for the toml GLOBAL spelling _Z19videoOnReadFileDataPvjjP8_IO_FILE.
size_t videoOnReadFileData_alias(void *ptr, size_t size, size_t nmemb, FILE *fp)
    __asm__("_Z19videoOnReadFileDataPvjjP8_IO_FILE")
    __attribute__((alias("_ZL19videoOnReadFileDataPvjjP8_IO_FILE")));


// ADDRESS: FIRMWAREEXE 0x0025d550
// SYMBOL: _ZL14onReadFileDataPvjjP8_IO_FILE
// Stock LOCAL FUNC @0x0025d551, 4B; former global spelling absent.
static __attribute__((used)) size_t onReadFileData(void *ptr, size_t size, size_t nmemb, FILE *fp)
{
    return fread(ptr, size, nmemb, fp);
}
// Alias for the toml GLOBAL spelling _Z14onReadFileDataPvjjP8_IO_FILE.
size_t onReadFileData_alias(void *ptr, size_t size, size_t nmemb, FILE *fp)
    __asm__("_Z14onReadFileDataPvjjP8_IO_FILE")
    __attribute__((alias("_ZL14onReadFileDataPvjjP8_IO_FILE")));


// ============================================================
// Class bodies in ascending VA order (all -O2; definitions below
// are grouped by class, VA-sorted within the TU)
// ============================================================

namespace ffsdk {
// Canonical layout per ffsdk.cpp Mutex (pthread_mutex_t is 0x18B on target).
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    ~Mutex() throw();
};
// Canonical layout per ff_batch8_ffsdk.cpp FileInfo: type/size/mtime
// at +0x00/+0x04/+0x08, name/user (std::string) at +0x0c/+0x10,
// 5*4B on target. Kept as a trivial
// pad here: string members would make vector<FileInfo> non-trivial and
// change this TU's vector instantiation codegen (see ff_batch8_ffsdk.cpp
// for the defining TU with the real layout).
struct FileInfo {
    uint32_t pad[5];
};
}

class QCheckBox;
class QTimer;
class QPushButton;
class QWidget;

// Canonical Ui_ShowFileList per ff_batch11_print_wifi.cpp (setupUi
// @0x72d24 objectNames; groupBox +0x7c, listChara +0x84,
// listTime +0x88, groupBox2 +0x8c, selectAllBtn +0x9c, local +0xa4,
// usb +0xa8; head/gap slots typed QWidget* per that TU's
// ff_batch8_final_o2.cpp-derived spelling, sizeof 0xac).
// Declared-only here: this TU touches ui only as the
// +0x40 pointer slot in ShowFileList, so the type is codegen-neutral.
struct Ui_ShowFileList {
    QWidget *widget;         // +0x00 "widget" (ff_batch11_print_wifi.cpp)
    QWidget *widgetFile;     // +0x04 "widgetFile"
    QWidget *label2;         // +0x08 "label2"
    QWidget *box2;           // +0x0c "box2"
    QWidget *tbtn2;          // +0x10 "tbtn2"
    QWidget *box5;           // +0x14 "box5"
    QWidget *back;           // +0x18 "back"
    QWidget *tbtn3;          // +0x1c "tbtn3"
    QWidget *tbtn4;          // +0x20 "tbtn4"
    QWidget *tbtn5;          // +0x24 "tbtn5"
    QWidget *printed2;       // +0x28 "printed2"
    QWidget *label3;         // +0x2c "label3"
    QWidget *label6;         // +0x30 "label6"
    QWidget *box3;           // +0x34 "box3"
    QWidget *printed4;       // +0x38 "printed4"
    QWidget *tbtn1;          // +0x3c "tbtn1"
    QWidget *printed3;       // +0x40 "printed3"
    QWidget *box6;           // +0x44 "box6"
    QWidget *label4;         // +0x48 "label4"
    QWidget *label5;         // +0x4c "label5"
    QWidget *printed6;       // +0x50 "printed6"
    QWidget *label1;         // +0x54 "label1"
    QWidget *box1;           // +0x58 "box1"
    QWidget *box4;           // +0x5c "box4"
    QWidget *tbtn6;          // +0x60 "tbtn6"
    QWidget *printed1;       // +0x64 "printed1"
    QWidget *printed5;       // +0x68 "printed5"
    QWidget *pageWidget;     // +0x6c "pageWidget"
    QWidget *label;          // +0x70 "label"
    QWidget *up;             // +0x74 "up"
    QWidget *down;           // +0x78 "down"
    QWidget *groupBox;       // +0x7c "groupBox"
    QWidget *select;         // +0x80 "select"
    QPushButton *listChara;  // +0x84 "listChara"
    QPushButton *listTime;   // +0x88 "listTime"
    QWidget *groupBox2;      // +0x8c "groupBox2"
    QWidget *selectCancel;   // +0x90 "selectCancel"
    QWidget *deleteBtn;      // +0x94 "deleteBtn"
    QWidget *copyBtn;        // +0x98 "copyBtn"
    QWidget *selectAllBtn;   // +0x9c "selectAllBtn"
    QWidget *widget_2;       // +0xa0 "widget_2"
    QWidget *local;          // +0xa4 "local"
    QWidget *usb;            // +0xa8 "usb"
};

class QString {
public:
    // Real Qt 4.8.6 QString is a single Data* (qstring.h:618, 4B ARM32);
    // complete value type here so ShowFileList m_curPath/m_diskPath below
    // spell canonical QString values (ShowFileList.h +0x38/+0xc0), not
    // pointer words. Only QList<QString> d-ptr words are touched in this
    // TU, so codegen-neutral (verified by rebrew test).
    struct Data;
    Data *d; // +0x00
};

template <typename T>
class QList {
    // Upstream Qt 4.8.6 qlist.h: sole member `Data *d` (+0x00, 4B);
    // named struct is that upstream Data, not a private stand-in.
    struct Data;
    Data *d; // +0x00
public:
    void clear();
};

// Canonical ShowFilesFromWhere (include/classes/ShowFileList.h,
// ff_batch10_ui_core.cpp, ff_batch8_settings_ui.cpp): only =1
// (LOCAL) is evidenced in-tree, so no enumerators are invented.
enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};

class ShowFileList {
public:
    // Canonical per ff_batch11_print_wifi.cpp ShowFileList: QDialog
    // head 0x14 (stock _ZTI12ShowFileList -> _ZTI7QDialog,
    // ff_batch9_qwidget_thunks.cpp), QList<QString> m_selectedList
    // +0x14 (4B), pad +0x18 (8B), vector m_queue +0x20. The QList
    // stub above spells the canonical member type at identical
    // offset/size (was void*); +0x20 vector is the only member
    // getQueueListFile @0x00068688 touches. QDialog head kept flat
    // (this TU's QWidget stub layout is not the stock QWidget head;
    // see License note below) so ui/m_queue offsets cannot shift.
    // Member names/types match include/classes/ShowFileList.h
    // (m_dialogHead is that header's flat QDialog-head span);
    // m_curPath/m_diskPath are QString values (4B Data* each, canonical
    // ShowFileList.h) via the complete stub above -- sizeof/offsets
    // unchanged, only getQueueListFile touches m_queue here.
    uint8_t m_dialogHead[0x14];    // +0x00..0x13 QDialog head (opaque span, no derived member evidenced here)
    QList<QString> m_selectedList; // +0x14 QList<QString> (4B)
    // Canonical per include/classes/ShowFileList.h: m_pairList
    // QList<QPair<QString,QString>> +0x18 (QListData shared_null
    // stored @0x6e28c; cleanup calls its D1 on this+0x18 @0x6e64c)
    // and m_strList1c QList<QString> +0x1c (D1 on this+0x1c @0x6e640).
    // This TU's QList stub is 4B (Data*), so ternary spelling is
    // size/offset-identical to the former pad_18[8]; only
    // m_queue (+0x20) is touched by getQueueListFile here.
    QList<QString> m_pairList;  // +0x18 (ShowFileList.h m_pairList; QList<QPair<QString,QString>> is 4B d-ptr, same word here)
    QList<QString> m_strList1c;    // +0x1c QList<QString> (ShowFileList.h)
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (canonical name per ff_batch11_print_wifi.cpp)
    // Trailing members per canonical ff_batch11_print_wifi.cpp
    // ShowFileList (m_fromWhere +0x2c .. m_bSelectMode +0xd8);
    // declared-only here (getQueueListFile touches only m_queue
    // @+0x20), so sizeof/offsets match the defining TU without
    // changing this TU's codegen.
    ShowFilesFromWhere m_fromWhere; // +0x2c (ctor arg; tests 0/1/2 in siblings)
    uint8_t pad_30[2];   // +0x30 (gap before m_bSubDir +0x32)
    bool m_bSubDir;       // +0x32
    bool m_bPreBuildCopy; // +0x33
    uint8_t pad_34[4];   // +0x34 (gap before m_curPath +0x38)
    QString m_curPath; // +0x38 (QString value, ShowFileList.h; was QString* word)
    // Canonical per include/classes/ShowFileList.h: m_flag3c/m_flag3d
    // bools at +0x3c/+0x3d (ctor strb 0 @0x6e3e0/@0x6e3a6), pad_3e[2].
    // Name is that header's generic typed spelling (roles unattested);
    // 4B span identical to former pad_3c[4].
    bool m_flag3c; // +0x3c (ShowFileList.h)
    bool m_flag3d; // +0x3d (ShowFileList.h)
    uint8_t pad_3e[2]; // +0x3e..0x3f
    Ui_ShowFileList *ui;  // +0x40 (canonical Ui_ShowFileList*)
    QPushButton *m_clickBtns[6]; // +0x44 (canonical QPushButton*[6])
    QWidget *m_bgFrames[6];      // +0x5c (canonical QWidget*[6])
    QCheckBox *m_checkBox[6];    // +0x74 (canonical QCheckBox*[6], ff_batch11_print_wifi.cpp)
    // Canonical per include/classes/ShowFileList.h: m_wdg8c
    // QWidget*[6] +0x8c (ctor copies six Ui pointers to
    // +0x8c..+0xa0 @0x6e420-@0x6e440), m_queueA vector +0xa4,
    // m_queueB vector +0xb0 (ctor cleanup D1 on this+0xa4/+0xb0
    // @0x6e678/@0x6e670). Pointer/vector words; unaccessed here.
    QWidget *m_wdg8c[6];                  // +0x8c (ShowFileList.h m_wdg8c)
    std::vector<ffsdk::FileInfo> m_queueA; // +0xa4 (ShowFileList.h)
    std::vector<ffsdk::FileInfo> m_queueB; // +0xb0 (ShowFileList.h)
    int m_sortType;       // +0xbc
    QString m_diskPath; // +0xc0 (QString value, ShowFileList.h; was QString* word)
    uint8_t pad_c4[0xd8 - 0xc4]; // +0xc4 (gap before m_bSelectMode +0xd8)
    bool m_bSelectMode;   // +0xd8
    void getQueueListFile(std::vector<ffsdk::FileInfo> &out);
};

// ADDRESS: FIRMWAREEXE 0x00068688
// SYMBOL: _ZN12ShowFileList16getQueueListFileERSt6vectorIN5ffsdk8FileInfoESaIS2_EE
void ShowFileList::getQueueListFile(std::vector<ffsdk::FileInfo> &out)
{
    out = m_queue;
}

// Canonical layout per ff_batch10_serial_qtlog.cpp Serial ctor
// (_ZN6SerialC2ERKSsS1_S1_ 0xb2dc8): QObject base 8B, then m_fd and
// the dev/s2/s3 std::string ctor args (4B each on target) before
// m_oldTermios at +0x18. Bodies here (errmsg/close) touch only
// m_fd (+0x08) and &m_oldTermios (+0x18), so naming the strings
// cannot alter their codegen; spelling them keeps this TU's layout
// identical to the defining TU instead of an anonymous pad.
// Canonical per ff_batch10_serial_qtlog.cpp: Serial derives QObject
// (_ZTI6Serial -> _ZTI7QObject, _ZTV6Serial 56B slots metaObject/
// qt_metacast/qt_metacall/D2/D0, D1 alias same VA 0xb30c8).
// This TU's QObject stub above is vptr-only (no d_ptr member), so
// deriving would put m_fd at +0x04 and shift &m_oldTermios by -4,
// breaking errmsg/close (they load fd at +0x08 and termios at
// +0x18). Keep the flat pad spelling that preserves those offsets;
// the vptr/d_ptr words are never accessed by these two bodies.
class Serial {
public:
    void *vptr; // +0x00 QObject vptr (flat head, see NOTE above)
    void *d_ptr; // +0x04 QObject::d_ptr
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c (ff_batch10_serial_qtlog ctor arg dev)
    std::string m_s2;            // +0x10 (ctor arg s2, name per defining TU)
    std::string m_s3;            // +0x14 (ctor arg s3, name per defining TU)
    struct termios m_oldTermios; // +0x18 (60B, m_newTermios +0x54 in defining TU)

    std::string errmsg();
    int close();
    static int close(int fd);
};

// ADDRESS: FIRMWAREEXE 0x000b2eb4
std::string Serial::errmsg()
{
    return "";
}

// ADDRESS: FIRMWAREEXE 0x000b3080
// Stock @0xb309c tail-calls the static close(int) helper
// (_ZN6Serial5closeEi @0xb2ed0, tcflush/drain/close loop), not
// ::close, and both paths (tcsetattr ok / error-print) rejoin at
// that call, then store -1 to m_fd and return 0 — the error
// branch does not skip the close (b30ae -> printf -> b309a).
int Serial::close()
{
    if (m_fd > 0) {
        if (tcsetattr(m_fd, TCSANOW, &m_oldTermios) < 0) {
            printf("Serial: tcsetattr error, %s\n", strerror(errno));
        }
        close(m_fd);
        m_fd = -1;
    }
    return 0;
}

// Canonical per ff_batch11_dialogs.cpp License (QDialog base
// _ZTI7License -> _ZTI7QDialog): Ui::License* ui at +0x14 with
// plainTextEdit (QTextEdit*) at Ui+0x04 (ff_batch11_dialogs.cpp
// Ui::License::plainTextEdit). This TU's License is otherwise
// pad-only; on_up/down_pressed touch only ui->plainTextEdit(+0x04).
// Caution: spelling `class License : public QDialog` (this TU's stub
// QWidget has 11 virtuals + setVisible) shifts ui->plainTextEdit
// addressing by one byte and drops both slots to NEAR_MATCHING
// (verified) — keep the flat pad spelling here.
class License {
public:
    struct Ui {
        uint8_t m_pad00[0x04]; // +0x00 (Ui::License head word, ff_batch11_dialogs.cpp)
        QTextEdit *plainTextEdit; // +0x04 (Ui::License::plainTextEdit)
    };
    uint8_t pad[0x14]; // QDialog head (first derived member ui @+0x14)
    Ui *ui; // +0x14 (Ui::License* in defining TU)

    void on_down_pressed();
    void on_up_pressed();
};

// ADDRESS: FIRMWAREEXE 0x001991cc
void License::on_down_pressed()
{
    QScrollBar *sb = ui->plainTextEdit->verticalScrollBar();
    sb->setSliderPosition(sb->sliderPosition() + 10);
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x001991f8
void License::on_up_pressed()
{
    QScrollBar *sb = ui->plainTextEdit->verticalScrollBar();
    if (sb->sliderPosition() > 0) {
        int v = sb->sliderPosition() - 10;
        sb->setSliderPosition(v < 0 ? 0 : v);
        QCoreApplication::processEvents();
    }
}

// Canonical layout per ff_batch9_final_o2.cpp GlobalApplication ctor
// @0x001a9c20: m_timer = new QTimer(0) at +0x08 (setInterval/connect/
// start), m_mutex at +0x0c; +0x04 slot is inherited QObject d_ptr
// (this TU spells it d_ptr, defining TU keeps it implicit -- same
// offsets either way, cf. ClientAPI in ff_batch8_ui_dialogs.cpp).
class GlobalApplication : public QApplication {
public:
    void *d_ptr;          // +0x04 (QObject::d_ptr, qobject.h:320)
    QTimer *m_timer;      // +0x08
    ffsdk::Mutex m_mutex; // +0x0c
    // Overrides at AP0..2/AP12 (stock _ZNK17GlobalApplication10metaObjectEv
    // @0x26e008, qt_metacast @0x26e028, qt_metacall @0x26e054,
    // notify @0x1a9cf4) so the key function is external and this TU
    // emits the full 68B _ZTV17GlobalApplication (slot5 inherited
    // QApplication::event, slots13/14 QApplication compress/qws)
    // instead of a 56B QObject-only truncated vtable. Declared-only:
    // bodies stay in moc_*/ff_batch9_final_o2.cpp TUs.
    virtual const QMetaObject *metaObject() const; // AP0 override
    virtual void *qt_metacast(const char *); // AP1 override
    virtual int qt_metacall(QMetaObject::Call, int, void **); // AP2 override
    virtual bool notify(QObject *, QEvent *); // AP12 override
    virtual ~GlobalApplication();
};

// ADDRESS: FIRMWAREEXE 0x001a9ca4
// SYMBOL: _ZN17GlobalApplicationD1Ev
// D0 @0x001a9cc0 (_ZN17GlobalApplicationD0Ev) is generated from this
// definition; stacking a second anchor names the same declaration
// twice and rebrew skips the D0 record (cf. ff_batch8_ffsdk2.cpp).
GlobalApplication::~GlobalApplication()
{
}

// Canonical layout per ff_batch10_net_cloud.cpp AppRegInfo (size 0x80,
// offsets unchanged): s00..s24 strings (4B each), i28/i2c ints,
// s30..s40 strings, u48 uint64 at +0x48 (4B alignment gap before it
// is implicit in the uint64_t alignment, as in the canonical TU;
// implicit alignment gap before u48 here), s50..s7c.
struct AppRegInfo {
    std::string s00, s04, s08, s0c, s10, s14, s18, s1c, s20, s24;
    int i28, i2c;
    std::string s30, s34, s38, s3c, s40;
    uint64_t u48; // +0x48
    std::string s50, s54, s58, s5c, s60, s64, s68, s6c, s70, s74, s78, s7c;

    AppRegInfo();
};

// ADDRESS: FIRMWAREEXE 0x001d261c
// SYMBOL: _ZN10AppRegInfoC1Ev
AppRegInfo::AppRegInfo() {}

extern "C" void curl_global_cleanup(void) throw(); // stock has no landing pad around the call
class OssLogUploader : public QObject {
public:
    virtual ~OssLogUploader();
};

// ADDRESS: FIRMWAREEXE 0x0025d740
// SYMBOL: _ZN14OssLogUploaderD1Ev
// D0 @0x0025d75c (_ZN14OssLogUploaderD0Ev) is generated from this
// definition; stacking a second anchor names the same declaration
// twice and rebrew skips the D0 record (cf. ff_batch8_ffsdk2.cpp).
OssLogUploader::~OssLogUploader()
{
    curl_global_cleanup();
}

// Binary: _ZTI24CloudDecompressingDialog @0x3e8214 base _ZTI7QDialog,
// staticMetaObject @0x3e8190 superdata _ZN7QDialog16staticMetaObjectE,
// _ZTV24CloudDecompressingDialog 264B with QDialog::setVisible at slot
// 13 (+0x34 from vptr; vtable entry 15, 0x31c1c PLT). QDialog::setVisible
// is spelled on the QDialog stub above (qt_metacall pads slot 12), so showDialog's
// vtable load at +0x34 targets the stock symbol; spelling the true QDialog base
// (via this TU's QDialog, whose qt_metacall override would shift
// nothing here since showDialog only calls setVisible + the ctor)
// keeps typeinfo/meta evidence consistent. Ctor parent is QWidget*
// per _ZN24CloudDecompressingDialogC1EP7QWidget @0x265f29.
class CloudDecompressingDialog : public QDialog {
public:
    // _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE:
    // GLOBAL OBJECT @0x6a25c8, .bss idx26, size 4. showDialog loads
    // 0x6a25c8 via MOVW/MOVT. No symbol "...10s_instanceE" exists.
    static CloudDecompressingDialog *instCloudDecompressingDialog;
    // No instance member is evidenced in any TU (canonical
    // ff_batch8_settings_ui.cpp / ff_batch11_mainwindow.cpp declare
    // only the singleton + closeDialog); keep the QDialog-head
    // gap unnamed rather than inventing a field at +0x14. The full
    // 0x14 pad past the vptr-only 4B stub QDialog base gives
    // sizeof 0x18 (24B), matching stock showDialog's allocation
    // (`movs r0,#24` @0x26666c) and the ctor's Ui store at +0x14
    // (@0x265f28); verified by trial (0x10 pad -> NEAR_MATCHING).
    uint8_t m_dialogHead[0x14]; // +0x04..+0x17 (0x14B QDialog head past stub base; no derived member evidenced)

    CloudDecompressingDialog(QWidget *parent = 0);
    static void showDialog();
};

// _ZN24CloudDecompressingDialog28instCloudDecompressingDialogE: 4B
// .bss OBJECT GLOBAL @0x6a25c8 (firmwareExe .symtab sec26, size 4).
// Definition deliberately NOT in this TU (verified 2026-12-14);
// defining it here makes GCC 4.9.4 fold the showDialog load onto a
// local .LANCHOR1 (merged-anchor) reloc with ldr r5 addressing,
// which the splicer cannot patch to 0x6a25c8 (showDialog drops to
// skipped, 4,754/4,755). As an UND reference the MOVW/MOVT pair
// resolves against the stock symbol and stays RELOC-exact. The
// defining TU is outside this lane's scope (cf. instDelayDialog
// defined in ff_batch9_moc06.cpp, whose moc TU makes no such load).
// Declared-only here; defined by a sibling TU per stock
// _GLOBAL__sub_I__ZN24CloudDecompressingDialog28inst...E @0x395c5.

// ADDRESS: FIRMWAREEXE 0x00266658
void CloudDecompressingDialog::showDialog()
{
    if (instCloudDecompressingDialog)
        return;
    CloudDecompressingDialog *dlg = new CloudDecompressingDialog(0);
    dlg->setVisible(true);
    QCoreApplication::processEvents();
}

// _ZL31qt_meta_stringdata_SetParameter @0x3dc878 (.rodata, 120B) =
// "SetParameter\0\0value\0sig_sendValue(int)\0on_decrease_clicked()\0on_increase_clicked()\0on_ok_clicked()\0on_cancel_clicked()\0\0"
// _ZL25qt_meta_data_SetParameter @0x3dc8f0 (.rodata, 160B): revision 6,
// 5 methods (1 signal: sig_sendValue (0x26b7b8, 34B) index 0 loads int
// from _a[1]), 4 slots. staticMetaObject
// (_ZN12SetParameter16staticMetaObjectE @0x3dc868, 16B) =
// {&QDialog::staticMetaObject 0x6a14c8, stringdata, data,
//  _ZN12SetParameter25staticMetaObjectExtraDataE @0x3dcab8 (8B)}.
class SetParameter : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    void on_decrease_clicked();
    void on_increase_clicked();
    void on_ok_clicked();
    void on_cancel_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x0026b760
// SYMBOL: _ZN12SetParameter18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void SetParameter::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        SetParameter *_t = static_cast<SetParameter *>(_o);
        switch (_id) {
        case 0: {
            int arg = (*reinterpret_cast<int *>(_a[1]));
            void *_args[] = { 0, &arg };
            QMetaObject::activate(_t, &staticMetaObject, 0, _args);
            break;
        }
        case 1: _t->on_decrease_clicked(); break;
        case 2: _t->on_increase_clicked(); break;
        case 3: _t->on_ok_clicked(); break;
        case 4: _t->on_cancel_clicked(); break;
        default: ;
        }
    }
}
// _ZL31qt_meta_stringdata_CameraFacade @0x3e5e30 (.rodata, 74B) =
// "CameraFacade\0\0isOpen\0sig_mainCameraStatus(bool)\0sig_cameraHappendError()\0\0"
// _ZL25qt_meta_data_CameraFacade @0x3e5e7c (.rodata, 100B): revision 6,
// 2 methods (2 signals), signalCount 2 (offsets 21,48). staticMetaObject
// (_ZN12CameraFacade16staticMetaObjectE @0x3e5e20, 16B) =
// {&QObject::staticMetaObject 0x6a14b8, stringdata, data,
//  _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38 (8B)}.
// qt_static_metacall (0x2715f4) inlines the moc signal bodies: case 0
// loads bool from _a[1] and activates index 0 with a rebuilt argv
// (identical to sig_mainCameraStatus @0x271638, 38B); case 1 activates
// index 1 (sig_cameraHappendError @0x271660, 16B). Activate-indices
// 0/1 match qt_meta_data_CameraFacade signalCount order above.
class CameraFacade : public QObject {
public:
    static const QMetaObject staticMetaObject;
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ADDRESS: FIRMWAREEXE 0x002715f4
// SYMBOL: _ZN12CameraFacade18qt_static_metacallEP7QObjectN11QMetaObject4CallEiPPv
void CameraFacade::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        CameraFacade *_t = static_cast<CameraFacade *>(_o);
        switch (_id) {
        case 0: {
            bool arg = (*reinterpret_cast<bool *>(_a[1]));
            void *_args[] = { 0, &arg };
            QMetaObject::activate(_t, &staticMetaObject, 0, _args);
            break;
        }
        case 1:
            QMetaObject::activate(_t, &staticMetaObject, 1, 0);
            break;
        default: ;
        }
    }
}

