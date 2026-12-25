#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>

// Local Qt stubs (this TU predates the Qt-header batch-11 pattern and its
// recorded cflags carry no Qt -I path; stub layouts match the disassembly).
// QDebug mirrors ff_batch9_config_str.cpp: inline ctor/operator<< with
// out-of-line ~QDebug (firmwareExe calls _ZN6QDebugD1Ev out-of-line).
// QString/QByteArray use real Qt 4.8.6 Data layouts (ref/alloc/size/data)
// with qatomic_armv6 ldrex/strex loops (no dmb; e.g. getHlsStreamAddress
// 0x001b1dbc, registerTimeOut 0x001b67a4).
enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg, QtSystemMsg };
namespace Qt { enum CaseSensitivity { CaseInsensitive, CaseSensitive }; enum ConnectionType { AutoConnection = 0 }; }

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
class QFlag {
    int i;
public:
    inline QFlag(int v) : i(v) {}
    inline operator int() const { return i; }
};

class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0x0000, ReadOnly = 0x0001, WriteOnly = 0x0002,
        ReadWrite = ReadOnly | WriteOnly, Append = 0x0004, Truncate = 0x0008,
        Text = 0x0010, Unbuffered = 0x0020 };
    typedef QFlags<OpenModeFlag> OpenMode;
};

class QByteArray;
extern void qFree(void *) __attribute__((nothrow)); // _Z5qFreePv (QtCore UND)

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
        // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::ref/deref (no dmb;
        // __sync_* would emit dmb sy, absent in target).
        inline void ref_atomic() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "add %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            (void)newValue;
        }
        inline bool deref() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "sub %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
        }
    };
    static Data shared_null;
    Data *d;
    QString() : d(&shared_null) { d->ref_atomic(); }
    QString(const QString &o) : d(o.d) { d->ref_atomic(); }
    // __builtin_expect(...,0): target lays free() fallthrough after
    // the deref loop (cbnz skip), not in a cold block.
    // keep-inline-functions: stock EH landing calls out-of-line
    // _ZN7QStringD1Ev while normal path inlines ~QString (as in
    // ff_batch9_app_o2b.cpp; fixes getHlsStreamAddress landing pad).
    __attribute__((optimize("-fkeep-inline-functions"))) inline ~QString() { if (__builtin_expect(d->deref(), 0)) return; free(d); }
    static QString fromAscii(const char *str, int size = -1);
    static void free(Data *data) __attribute__((nothrow)); // _ZN7QString4freeEPNS_4DataE (QtCore UND)
    QByteArray toAscii() const;
};

class QByteArray {
public:
    struct Data {
        int ref; int alloc; int size; char *data;
        char array[1]; // Qt 4.8.6 qbytearray.h Data trailing array[1]:
                       // sizeof(Data)==20 == _ZN10QByteArray11shared_nullE
                       // (.symtab 20B .bss @0x6a1654); without it 16B.
        inline bool deref() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "sub %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            return newValue != 0;
        }
        inline void ref_atomic() {
            register int newValue;
            register int result;
            asm volatile("0:\n"
                         "ldrex %[newValue], [%[_q_value]]\n"
                         "add %[newValue], %[newValue], #1\n"
                         "strex %[result], %[newValue], [%[_q_value]]\n"
                         "teq %[result], #0\n"
                         "bne 0b\n"
                         : [newValue] "=&r" (newValue),
                           [result] "=&r" (result),
                           "+m" (ref)
                         : [_q_value] "r" (&ref)
                         : "cc", "memory");
            (void)newValue;
        }
    };
    static Data shared_null;
    Data *d;
    QByteArray() : d(&shared_null) { d->ref_atomic(); }
    QByteArray(const QByteArray &o) : d(o.d) { d->ref_atomic(); }
    // Qt 4.8.6 QByteArray dtor calls qFree(Data*) (_Z5qFreePv, GOT 0x69f590);
    // no QByteArray::free symbol exists in firmwareExe .symtab/.dynsym.
    // Qt 4.8.6 QByteArray dtor: if (!d->deref()) qFree(d);
    // keep-inline-functions (as ~QString above): stock EH landing pad
    // in getHlsStreamAddress (0x001b1dbc) calls out-of-line
    // _ZN10QByteArrayD1Ev before _ZN7QStringD1Ev, while the normal
    // path inlines the deref/qFree fallthrough (cbnz skip at 0x1b1e0e);
    // without it GCC inlines ~QByteArray into the landing pad and
    // emits the cleanups in reverse (QString first), 134/142B.
    __attribute__((optimize("-fkeep-inline-functions"))) ~QByteArray() { if (!d->deref()) qFree(d); }
    const char *constData() const { return d->data; }
    int size() const { return d->size; }
};

class QTextStream {
public:
    void *d;
    unsigned int reserved;
    QTextStream(QString *string, QFlags<QIODevice::OpenModeFlag> openMode);
    ~QTextStream();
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
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &inlineText(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    QDebug &operator<<(const char *t); // out-of-line, _ZN6QDebuglsEPKc @0x3cbe0
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
// Stock (appClient.cpp -O2) calls operator<<(const char *) out-of-line;
// in registerTimeOut/doNimLogoutPre/doNimLogouted GCC inlined it for the
// first operand. inlineText() is that inlined copy, so both spellings
// name the same stock operator.


class QEvent;
// Stock Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/
// extradata const void*); every QObject-derived class in this TU has
// a 16B .rodata staticMetaObject in .symtab (e.g. _ZN9ClientAPI16staticMetaObjectE
// @0x3dde48, _ZN9PrintList16staticMetaObjectE @0x3d7a38). The former
// enum-only stub was size 1 and mistyped those objects; expanding is
// codegen-neutral here (QMetaObject only named as metaObject()
// return-pointer type and staticMetaObject decls below, never laid
// out by value -- cf. ff_batch9_moc18.cpp/moc_language.cpp).
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
    enum Call { InvokeMetaMethod = 0 };
};
class QChildEvent;
class QTimerEvent;
class QObject {
public:
    // Stock slot order (Qt 4.8.6 qobject.h; _ZTV9ClientAPI@0x3ddee8
    // 56B .rodata: [0, _ZTI, metaObject@0x26c169, qt_metacast@0x26c219,
    // qt_metacall@0x26c245, D1@0x150915, D0@0x150981, event/_ZN7QObject5event
    // @0x317e4 UND, eventFilter@0x313c4, timerEvent@0x2f490, childEvent@0x2f04c,
    // customEvent@0x2f728, connectNotify@0x2fe9c, disconnectNotify@0x31cc8]):
    // declaring only ~QObject put D1/D0 at slots 0/1 and every later
    // virtual (QWidget::setVisible, QApplication::notify) 3 slots early;
    // setVisible offset was masked by filler v1..v11 below. Declare the
    // real trio+events so slot indices match stock; fillers removed in
    // QWidget (setVisible stays slot 13, +0x34).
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
    QObject(QObject *parent = 0);
    static bool connect(const QObject *sender, const char *signal,
                        const QObject *receiver, const char *member, Qt::ConnectionType type = Qt::AutoConnection);
};

class QEvent {
public:
    // Qt 4.8.6 qcoreevent.h: vptr +0x00, QEventPrivate* d +0x04,
    // ushort t +0x08 (Type enum is int-sized; storage is ushort).
    uint8_t pad[8];
    uint16_t t; // +0x08 ushort t (qcoreevent.h)
    int type() const { return t; }
};

class QApplication : public QObject {
public:
    virtual bool notify(QObject *obj, QEvent *e);
};

class QTimer : public QObject {
public:
    void *m_dptr; // +0x04
    int m_id;     // +0x08
    bool isActive() const { return m_id >= 0; }
    void start();
    void start(int msec);
    void stop();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QWidget : public QObject {
public:
    // Stock slot 12 is QWidget::devType (const, _ZNK7QWidget7devTypeEv
    // UND @0x2f668; slot 12 in _ZTV8Language/_ZTV14SelectFilament after
    // QObject's 12 slots). Declaring it keeps setVisible at slot 13.
    virtual int devType() const;
    virtual void setVisible(bool visible); // slot 13, +0x34
    bool close();
};

// Link-only stub: no data/virtuals added, so sizeof/vtable slots used by
// this TU are unchanged. Real bases verified by RTTI (_ZTI* -> _ZTI7QDialog).
class QDialog : public QWidget {
public:
    QDialog(QWidget *parent = 0);
    // Slot 13 (+0x34) in every QDialog-derived vtable checked
    // (_ZTV14GuiderFilament, _ZTV8Language, _ZTV14SelectFilament,
    // _ZTV16GuiderLevelPrint) is _ZN7QDialog10setVisibleEb @0x31c1c
    // (.symtab UND/global), not _ZN7QWidget10setVisibleEb @0x30cb4.
    // Redeclaring the override (cf. ff_batch8_settings_ui.cpp) keeps
    // the +0x34 call target faithful; offset unchanged.
    virtual void setVisible(bool visible);
};

// Stock base _ZTI11QMainWindow (RTTI _ZTI10MainWindow -> _ZTI11QMainWindow,
// canonical ff_batch11_mainwindow.cpp). No-member stub: MainWindow
// below carries its evidenced members at absolute offsets via pad_00,
// so the base adds no layout here (codegen-neutral).
class QMainWindow : public QWidget {
public:
    QMainWindow(QWidget *parent = 0);
};

namespace ffsdk {
class Mutex {
public:
    // Canonical per ffsdk.cpp Mutex (pthread_mutex_t sole member, 0x18B):
    // GlobalApplication::notify locks at this+0x0c; offset unchanged.
    pthread_mutex_t m_mutex; // +0x00, size 0x18
    void lock();
    void unlock();
};
}

// Hoisted decls: UpdateMainDialog/AppClient bodies dereference
// MainWindow/UpdateManager (bodies in VA order below).

// Canonical Filament_Type (language_filament_ui.cpp values proven by
// on_btn*_clicked stores to [this+0x1c]: PLA=1/220C @0x1195ec, etc.;
// moc confirmType(Filament_Type,int) _ZN14SelectFilament11confirmTypeE13Filament_Typei).
enum Filament_Type {
    Filament_None = 0,
    Filament_PLA = 1,
    Filament_PLA_CF = 2,
    Filament_ABS = 3,
    Filament_PETG = 4,
    Filament_PETG_CF = 5,
    Filament_PA = 6,
    Filament_TPU = 7,
    Filament_PC = 8,
    Filament_PAHT = 9,
    Filament_PA_CF = 10,
    Filament_PET_CF = 11,
    Filament_Custom = 12
};
// Canonical Language_Type (language_filament_ui.cpp/moc_language.cpp:
// LANG_* = 7 skipped in all TUs, no evidenced enumerator; do not invent).
enum Language_Type {
    LANG_ENGLISH = 0,
    LANG_CHINESE = 1,
    LANG_GERMAN = 2,
    LANG_KOREAN = 3,
    LANG_JAPANESE = 4,
    LANG_FRENCH = 5,
    LANG_SPANISH = 6,
    LANG_ITALIANO = 8,
    LANG_PORTUGUESE = 9,
    LANG_TURKISH = 10,
    LANG_RUSSIAN = 11,
    LANG_CHINESE_TRA = 12,
    LANG_POLISH = 13
};

class ServerListener {
public:
    void setBindStatus(unsigned char status);
};

enum update_firmware_process {
    PROC_IDLE = 0
};

class UpdateManager {
public:
    void getCurrentFirmwareUpdateProcess(update_firmware_process &p);
    void setCheckUpdateStatus(bool status);
    void setCurrentFirmwareUpdateProcess(update_firmware_process p);
};

// MainWindow/UpdateManager hoisted above AppClient helpers (same TU):
// getHlsStreamAddress/doNimLogouted dereference MainWindow::instMainWindow.
// QMainWindow stub above is vptr-only (4B); MainWindow::pad_00 keeps
// absolute offsets (see member comment). Canonical QMutex head
// (Qt 4.8.6 qmutex.h: single QMutexPrivate* d, 4B;
// ff_batch11_mainwindow.cpp/main_window.cpp QMutex members at
// +0x168/+0x170 are followed by pointers at +0x16c/+0x174).
class QMutex {
    void *d;
public:
    QMutex();
    ~QMutex();
    void lock();
    void unlock();
};
class RTMPControl;
class HotPlug;
namespace WIFINAMESPACE { class Wifi; } // canonical MainWindow::m_wifi type (ff_batch11_mainwindow.cpp); pointer only here
// MainWidget values per ff_batch11_mainwindow.cpp (MAIN_WIDGET_HOME=0
// .. MAIN_WIDGET_INFO=5); only the +0x19c slot type is used here.
enum MainWidget {
    MAIN_WIDGET_HOME = 0,
    MAIN_WIDGET_BUILD = 1,
    MAIN_WIDGET_SETTINGS = 2,
    MAIN_WIDGET_FILAMENT = 3,
    MAIN_WIDGET_CALIBRATION = 4,
    MAIN_WIDGET_INFO = 5
};
class QMovie;
struct Ui_MainWindow;
class SerialObject;
class NimManager;
class MqttManager;
namespace Ui {
struct UpdateMainDialog;
struct GuiderFilament;
struct ExtruderTypeInfo;
struct SelectFilament;
}
class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow (canonical ff_batch11_mainwindow.cpp); no-member QMainWindow stub base above, absolute member offsets kept via pad_00
public:
    // Sparse fields per canonical siblings (offsets unchanged):
    // m_streamAddr/m_hlsStreamAddr ff_batch11_serial_app.cpp
    // MainWindow; +0x168..+0x1ac consensus of main_window.cpp and
    // ff_batch11_mainwindow.cpp MainWindow (divergent +0x1b4..
    // region left as pad below). m_updateManager +0x2e4 per
    // ff_batch11_dialogs.cpp MainWindow (canonical spelling).
    uint8_t pad_00[0x160 - sizeof(QMainWindow)]; // +0x00..+0x15f head (QMainWindow stub base; absolute +0x160 kept)
    QString m_streamAddr;    // +0x160 (ff_batch11_serial_app.cpp)
    QString m_hlsStreamAddr; // +0x164
    QMutex m_ailiMutex;            // +0x168 (ff_batch11_mainwindow.cpp)
    RTMPControl *m_rtmpControl;    // +0x16c
    QMutex m_rtmpMutex;            // +0x170
    pthread_mutex_t m_cameraMutex; // +0x174 (size 0x18 -> 0x18c)
    bool m_cameraOpBusy;           // +0x18c
    uint8_t pad1a[0x198 - 0x18d];
    Ui_MainWindow *ui;             // +0x198
    MainWidget m_mainWidget;       // +0x19c (ff_batch11_mainwindow.cpp/main_window.cpp)
    bool m_isError;                // +0x1a0
    uint8_t pad1c[0x03];
    int m_errorCode;               // +0x1a4
    bool m_printStatus;            // +0x1a8
    uint8_t pad1d[0x01];
    bool m_cameraExist;            // +0x1aa (ff_batch11_mainwindow.cpp)
    uint8_t pad1e[0x01];
    HotPlug *m_hotPlug;            // +0x1ac (ff_batch11_mainwindow.cpp)
    // +0x1b0 m_wifi (WIFINAMESPACE::Wifi*) per ff_batch11_mainwindow.cpp/
    // main_window.cpp/ff_batch11_dialogs.cpp (wifiApStop/wifiStaStop call
    // sites); incomplete type, unaccessed in this TU.
    WIFINAMESPACE::Wifi *m_wifi;   // +0x1b0
    uint8_t pad1[0x2d0 - 0x1b4];
    ServerListener *m_serverListener; // +0x2d0
    uint8_t pad2[0x2e4 - 0x2d4];
    UpdateManager *m_updateManager; // +0x2e4
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    void setPrinterName();
    void mainDoCalibration(std::string a, std::string b);
};


// TU boundary (consolidation review): already a single -O2 TU, but
// NOT one original class TU -- bodies span disjoint VA clusters
// (PrintList 0xaa794, CameraRun 0xf8378, ClientAPI 0x1508a8,
// UpdateMainDialog 0x183284, GuiderLevelPrint 0x1906e4,
// MachineInfo/ChangeFilament 0x19d65c, GlobalApplication 0x1a9cf4,
// AppClient 0x1b1dbc..0x1c0040), each with its original class TU
// elsewhere (appclient.cpp, machineinfo.cpp, printer_dialogs.cpp).
// Verified against firmwareExe .symtab (nm -S): each cluster is
// isolated (e.g. PrintList::getInstance 0xaa794 size 0x58, guard
// _ZGVZN9PrintList11getInstanceEvE8instance @0x6a1968), not
// VA-contiguous with neighbours, so VA proximity alone must not
// merge them. Splitting per class needs a new target file +
// `rebrew source rehome` rebinding in rebrew-functions.toml
// (outside this lane's writable scope); do not merge with -O0
// ffsdk or moc_* TUs (moc_app_client.cpp AppClient emitters are
// -O2 like this TU but use a different local QString stub and
// moc index order -- rebinding without the stub swap breaks
// bytes). Bodies stay VA-ordered and grouped by owning class
// (see section banners).
// TU layout: single -O2 batch TU (no Qt -I path; local stubs above).
// Attribution: all 21 anchored bodies are first-party functions
// (FlashForge UI/AppClient, never library rows; Qt helpers are DT_NEEDED
// stubs only). 13 rows are file-bound in toml (0xaa794..0x1b1f68);
// the 8 AppClient rows 0x1b1dbc/0x1b67a4/0x1b8e58/0x1b8fe0/0x1b992c/
// 0x1b99fc/0x1b9ae4/0x1c0040 are verification-only (size/status, no
// file=/kind=/symbol=/name): bind via `rebrew source register
// src/firmwareexe/ff_batch8_ui_dialogs.cpp` (toml owner), never
// match-lib. (`source binding rebind` refuses .cpp here: outside
// discovery roots; `source rehome` refuses: no function row.)
// Bodies in VA order grouped by owning class: PrintList 0x000aa794,
// CameraRun 0x000f8378, ClientAPI 0x001508a8..0x00150914 (cont.)
// UpdateMainDialog 0x00183284, GuiderLevelPrint 0x001906e4..0x001916a8,
// MachineInfo/ChangeFilament 0x0019d65c..0x001a69fc,
// GlobalApplication 0x001a9cf4, AppClient 0x001b1dbc..0x001c0040.
// Original per-class TUs: machineinfo.cpp, guiderlevelprint.cpp,
// appclient.cpp, update_main_dialog.cpp (moc in ff_batch9_moc* TUs).

// ============================================================
// PrintList::getInstance
// ============================================================

class PrintList : public QObject {
public:
    static const QMetaObject staticMetaObject; // _ZN9PrintList16staticMetaObjectE @0x3d7a38 16B .rodata, super _ZN7QObject16staticMetaObjectE
    // _ZTI9PrintList @0x3d7a9c base == _ZTI7QObject @0x6a14d8 and
    // _ZTV9PrintList @0x3d7aa8 is 56B (metaObject/qt_metacast/
    // qt_metacall/D1/D0 slots), so PrintList is a QObject, not a
    // plain class (cf. moc_metacall.cpp/moc_meta_object.cpp).
    // _ZZN9PrintList11getInstanceEvE8instance is 24B .bss @0x6a196c
    // (.symtab); QObject stub here is 4B (vptr), so pad shrinks by 4
    // to keep sizeof==24. Members unnamed -- only getInstance()
    // touches the singleton, offsets unchanged.
    uint8_t pad[24 - sizeof(QObject)];
    PrintList();
    ~PrintList();
    static PrintList *getInstance();
};

// ADDRESS: FIRMWAREEXE 0x000aa794
// SYMBOL: _ZN9PrintList11getInstanceEv
PrintList *PrintList::getInstance()
{
    static PrintList instance;
    return &instance;
}

// ============================================================
// CameraRun::CameraRun
// ============================================================

class CameraRun {
public:
    // Layout per ctor 0x000f8378: empty-rep/[this,#0] string assign
    // "/dev/video0" then str -1,[this,#4].
    std::string m_dev; // +0x00
    int m_fd;          // +0x04
    CameraRun();
};

// ADDRESS: FIRMWAREEXE 0x000f8378
// SYMBOL: _ZN9CameraRunC1Ev
CameraRun::CameraRun()
{
    m_fd = -1;
    m_dev = "/dev/video0";
}

// ============================================================
// ClientAPI::ClientAPI / ~ClientAPI
// ============================================================

class ClientAPI : public QObject {
public:
    static const QMetaObject staticMetaObject; // _ZN9ClientAPI16staticMetaObjectE @0x3dde48 16B .rodata, super _ZN7QObject16staticMetaObjectE
    void *m_dptr;        // +0x04
    int m_fd;            // +0x08
    char *m_buf;         // +0x0c
    int m_bufSize;       // +0x10
    int m_len;           // +0x14 (ff_batch7_net.cpp ClientAPI::clientClose zeroes m_len at +20)
    int m_pos;           // +0x18 (ff_batch7_net.cpp ClientAPI::clientClose zeroes m_pos at +24)
    std::string m_str;   // +0x1c

    ClientAPI();
    virtual ~ClientAPI();
};

// ADDRESS: FIRMWAREEXE 0x001508a8
// SYMBOL: _ZN9ClientAPIC1Ev
ClientAPI::ClientAPI()
    : QObject(0), m_fd(-1), m_buf(0), m_bufSize(4096), m_len(0), m_pos(0), m_str("")
{
    m_buf = new char[m_bufSize];
}

// ADDRESS: FIRMWAREEXE 0x00150914
// SYMBOL: _ZN9ClientAPID1Ev
ClientAPI::~ClientAPI()
{
}

// ============================================================
// UpdateMainDialog::showCheckProgress
// ============================================================

// update_firmware_process/UpdateManager/MainWindow: see hoisted definitions above AppClient helpers.

class UpdateMainDialog;
// No g_mainWindow/g_updateMainDialog in .symtab; real singletons are
// MainWindow::instMainWindow @0x006a1878 and
// UpdateMainDialog::instUpdateMainDialog @0x006a21b4 (both size 4 .bss).

// Verified by RTTI (_ZTI16UpdateMainDialog base == _ZTI7QDialog) and
// ctor 0x00183300 _ZN16UpdateMainDialogC1EbbP7QWidget (strb arg1
// [this+#28]=+0x1c, strb arg2 [this+#29]=+0x1d, SerialObject::
// getInstance str [this+#20]=+0x14, QMovie new(8)+C1 str
// [this+#24]=+0x18 then QLabel::setMovie([ui+#56]) + QMovie::start,
// ui new +0x20, strb 0 [+0x24/+0x25], timer new +0x28, strb 1
// m_first +0x2c); m_isForce +0x1d per updateBtn 0x181b0c
// (ldrb [this,#29] eor #1) and ff_batch11_dialogs.cpp (ui +0x20
// there too). +0x24/+0x25 gates in updateProcess 0x1826e0:
// ldrb [this,#36] -> sig_showProgressBar, ldrb [this,#37] ->
// sig_findNewFirmware (strb 1 before each signal, cleared on hide).
class UpdateMainDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN16UpdateMainDialog16staticMetaObjectE @0x3dfaf0 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    uint8_t pad0[0x14 - sizeof(QDialog)];
    SerialObject *m_serial; // +0x14 (ctor getInstance str #20)
    QMovie *m_movie;        // +0x18 (ctor new(8) str #24, setMovie/start)
    bool m_isForcedUpdate;  // +0x1c (ctor bool arg1 strb @0x18331e;
                            // updateBtn ldrb [this,#0x1c] @0x181c10:
                            // true path disables ok/cancel etc.,
                            // false path checks progress -- forced
                            // update gate, cf. m_isForce +0x1d)
    bool m_isForce;         // +0x1d (ctor arg2 @0x183320; updateBtn
                            // ldrb [this,#0x1d] @0x181b0c)
    uint8_t pad1[0x02];
    Ui::UpdateMainDialog *ui; // +0x20 (ctor str +0x20; ff_batch11_dialogs.cpp)
    bool m_showProgressBar; // +0x24 (updateProcess sig_showProgressBar gate)
    bool m_findNewFirmware; // +0x25 (updateProcess sig_findNewFirmware gate)
    uint8_t pad3[0x02];
    QTimer *m_timer;    // +0x28 (ctor str +0x28)
    bool m_first;       // +0x2c (ctor strb +0x2c)

    static UpdateMainDialog *instUpdateMainDialog;
    int updateProcess();
    void showCheckProgress();
};

// ADDRESS: FIRMWAREEXE 0x00183284
// SYMBOL: _ZN16UpdateMainDialog17showCheckProgressEv
void UpdateMainDialog::showCheckProgress()
{
    if (!UpdateMainDialog::instUpdateMainDialog)
        return;
    if (m_first) {
        m_first = false;
        if (MainWindow::instMainWindow->getNetworkConnectStatus()) {
            update_firmware_process proc;
            MainWindow::instMainWindow->m_updateManager->getCurrentFirmwareUpdateProcess(proc);
            if (proc == 4 || proc == 8) {
                MainWindow::instMainWindow->m_updateManager->setCheckUpdateStatus(true);
                MainWindow::instMainWindow->m_updateManager->setCurrentFirmwareUpdateProcess(PROC_IDLE);
            }
        }
    }
    if (updateProcess() < 0) {
        m_timer->stop();
    }
}
// ============================================================
// GuiderLevelPrint
// ============================================================

class GuiderFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN14GuiderFilament16staticMetaObjectE @0x3e09e8 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Canonical data tail per ff_batch11_dialogs.cpp GuiderFilament
    // (ui +0x14, m_timer +0x18, m_serial +0x1c, m_targetTemp +0x20,
    // m_retryCount +0x24, m_elapsedSec +0x28, m_isIdle +0x2c,
    // m_state +0x34, m_stateCountdown +0x38, m_extrudeAmount +0x3c;
    // sizeof 0x40; cf. ff_batch9_moc20.cpp same spelling). Only
    // singleton/setVisible bodies live here and touch none of the
    // tail, so typing it is layout-only; was pad1[0x40-0x24].
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::GuiderFilament *ui; // +0x14
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    int m_targetTemp;       // +0x20
    int m_retryCount;       // +0x24 (doLoadProgress @0x18debc: ++,[+0x24]>2)
    int m_elapsedSec;       // +0x28 (doLoadProgress @0x18debc: ++/s)
    bool m_isIdle;          // +0x2c
    uint8_t pad_2d[0x34 - 0x2d]; // +0x2d..+0x33 alignment to m_state
    int m_state;            // +0x34
    int m_stateCountdown;   // +0x38 (showFilamentType per-type; --,<=0)
    int m_extrudeAmount;    // +0x3c (showFilamentType per-type)
    GuiderFilament(QWidget *parent = 0);
    // _ZTI14GuiderFilament base == _ZTI7QDialog (not QWidget); singleton
    // _ZN14GuiderFilament18instGuiderFilamentE @0x006a2228 size 4 .bss
    static GuiderFilament *instGuiderFilament;
};

class GuiderLevelPrint : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN16GuiderLevelPrint16staticMetaObjectE @0x3e0d10 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Ui head: remain +0x24 (ldr [r3,#0x24] in preAutoCalibration
    // 0x001906e4/goLoadFilament 0x001916a8; vtbl +0x34 @0x190718).
    // Canonical per ff_batch11_dialogs.cpp Ui::GuiderLevelPrint
    // (QLabel *remain +0x24, setText("") there) and binary string
    // "remain" @0x392658 in setupUi (no "label_24" string exists).
    // Stub QWidget spelling keeps setVisible (+0x34) codegen-identical.
    struct Ui {
        void *pad[9];
        QWidget *remain; // +0x24 QLabel* remain in stock Ui
    };
    struct Point {
        float x, y, z;
    };
    // Canonical head per ff_batch11_dialogs.cpp/printer_dialogs.cpp
    // GuiderLevelPrint (ui +0x14, m_serial +0x18) and ctor 0x00193b20
    // (ui str +0x14), 0x00193c9e (counts +0x148/+0x14c), 0x00193dc6
    // (timer +0x150), +0x154 m_remainTime (ff_batch11_dialogs.cpp
    // m_remainTime +0x154, set 490 there; goLoadFilament stores 0). Points
    // +0x1c.. zeroed in preAutoCalibration (str.w loop); count ranges
    // +0x148/+0x14c stored 0 in preAutoCalibration/ctor.
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui *ui;                 // +0x14
    SerialObject *m_serial; // +0x18 (ff_batch11_dialogs.cpp)
    Point m_points[25];     // +0x1c .. +0x148 (preAutoCalibration zeroes 25)
    int m_cnt1;             // +0x148
    int m_cnt2;             // +0x14c
    QTimer *m_timer;        // +0x150
    int m_remainTime;       // +0x154 (goLoadFilament stores 0)

    void preAutoCalibration();
    void goLoadFilament();
};

// ADDRESS: FIRMWAREEXE 0x001906e4
// SYMBOL: _ZN16GuiderLevelPrint18preAutoCalibrationEv
void GuiderLevelPrint::preAutoCalibration()
{
    m_cnt1 = 0;
    m_cnt2 = 0;
    for (int i = 0; i < 25; ++i) {
        m_points[i].x = 0.0f;
        m_points[i].y = 0.0f;
        m_points[i].z = 0.0f;
    }
    if (!m_timer->isActive()) {
        m_timer->start(1000);
    }
    ui->remain->setVisible(true);
    QTimer::singleShot(100, this, "1doAutoCalibration()");
}

// ADDRESS: FIRMWAREEXE 0x001916a8
// SYMBOL: _ZN16GuiderLevelPrint14goLoadFilamentEv
void GuiderLevelPrint::goLoadFilament()
{
    m_timer->stop();
    ui->remain->setVisible(false);
    m_remainTime = 0;
    if (!GuiderFilament::instGuiderFilament) {
        GuiderFilament::instGuiderFilament = new GuiderFilament(0);
    }
    GuiderFilament::instGuiderFilament->setVisible(true);
    close();
}

// ============================================================
// MachineInfo & ChangeFilament modal launchers
// ============================================================

namespace Ui { class Language; }

class Language : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN8Language16staticMetaObjectE @0x3dc200 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Canonical ui +0x14 (language_filament_ui.cpp Language: Ui::Language
    // *ui, ctor new Ui::Language str [this,#20] @0x127178; sizeof 0x18
    // proven by new(0x18) @0x19d672 in on_btnLanguage_clicked below).
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::Language *ui; // +0x14
    Language(QWidget *parent = 0);
    // _ZN8Language12instLanguageE @0x006a20c4 size 4 .bss (no g_language in .symtab)
    static Language *instLanguage;
};

namespace Ui { class MachineInfo; }

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN11MachineInfo16staticMetaObjectE @0x3e1c28 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Canonical head (machine_info.cpp MachineInfo: Ui::MachineInfo *ui
    // +0x14 per ff_batch11_moreinfo.cpp; SerialObject *m_serial +0x18
    // ctor 0x19ff0c getInstance store; QTimer *m_backTimer +0x1c).
    // Only signals/slots used here; offsets unchanged.
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::MachineInfo *ui;    // +0x14
    SerialObject *m_serial; // +0x18
    QTimer *m_backTimer;    // +0x1c
    void on_btnLanguage_clicked();
    void on_btnExtruderType_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0019d65c
// SYMBOL: _ZN11MachineInfo22on_btnLanguage_clickedEv
void MachineInfo::on_btnLanguage_clicked()
{
    if (!Language::instLanguage) {
        Language::instLanguage = new Language(0);
        QObject::connect(Language::instLanguage, "2confirmLanguage(Language_Type)", this, "1chooseLanguage(Language_Type)");
        Language::instLanguage->setVisible(true);
    }
}

class ExtruderTypeInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN16ExtruderTypeInfo16staticMetaObjectE @0x3e4ed0 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Canonical ui +0x14 (ff_batch11_kb_temp.cpp ExtruderTypeInfo:
    // Ui::ExtruderTypeInfo *ui first member).
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::ExtruderTypeInfo *ui; // +0x14
    ExtruderTypeInfo(QWidget *parent = 0);
    // _ZN16ExtruderTypeInfo20instExtruderTypeInfoE @0x006a2388 size 4 .bss
    static ExtruderTypeInfo *instExtruderTypeInfo;
};

// ADDRESS: FIRMWAREEXE 0x0019fb04
// SYMBOL: _ZN11MachineInfo26on_btnExtruderType_clickedEv
void MachineInfo::on_btnExtruderType_clicked()
{
    if (!ExtruderTypeInfo::instExtruderTypeInfo) {
        ExtruderTypeInfo::instExtruderTypeInfo = new ExtruderTypeInfo(0);
        QObject::connect(ExtruderTypeInfo::instExtruderTypeInfo, "2confirmTypeInfo(QString)", this, "1chooseExtruderInfo(QString)");
        ExtruderTypeInfo::instExtruderTypeInfo->setVisible(true);
    }
}

class SelectFilament : public QDialog {
public:
    static const QMetaObject staticMetaObject; // _ZN14SelectFilament16staticMetaObjectE @0x3db3a0 16B .rodata, super _ZN7QDialog16staticMetaObjectE
    // Canonical head (language_filament_ui.cpp SelectFilament: Ui::
    // SelectFilament *ui +0x14 ctor str @0x1198d0; binary
    // on_btnPLA_clicked 0x001195ec: str [this+0x18]=temp, [this+0x1c]=type).
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui::SelectFilament *ui; // +0x14
    int m_temp; // +0x18
    Filament_Type m_type; // +0x1c (sizeof 0x20, new(32) @0x11f6be)
    SelectFilament(QWidget *parent = 0);
    // _ZTI14SelectFilament base == _ZTI7QDialog (not QWidget); singleton
    // _ZN14SelectFilament18instSelectFilamentE @0x006a2068 size 4 .bss
    static SelectFilament *instSelectFilament;
};

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject; // _ZN14ChangeFilament16staticMetaObjectE @0x3e2c00 16B .rodata, super _ZN7QWidget16staticMetaObjectE
    void on_showFilamentType_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001a69fc
// SYMBOL: _ZN14ChangeFilament27on_showFilamentType_clickedEv
void ChangeFilament::on_showFilamentType_clicked()
{
    if (!SelectFilament::instSelectFilament) {
        SelectFilament::instSelectFilament = new SelectFilament(0);
        SelectFilament::instSelectFilament->setVisible(true);
        QObject::connect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)", this, "1confirmType(Filament_Type,int)");
    }
}

// ============================================================
// GlobalApplication::notify
// ============================================================

class GlobalApplication : public QApplication {
public:
    static const QMetaObject staticMetaObject; // _ZN17GlobalApplication16staticMetaObjectE @0x3e3260 16B .rodata, super _ZN12QApplication16staticMetaObjectE
    void *m_dptr;         // +0x04
    QTimer *m_timer;      // +0x08
    ffsdk::Mutex m_mutex; // +0x0c

    virtual bool notify(QObject *obj, QEvent *e);
};

// ADDRESS: FIRMWAREEXE 0x001a9cf4
// SYMBOL: _ZN17GlobalApplication6notifyEP7QObjectP6QEvent
bool GlobalApplication::notify(QObject *obj, QEvent *e)
{
    if (e->type() == 2) {
        m_mutex.lock();
        if (m_timer->isActive()) {
            m_timer->stop();
        }
        m_mutex.unlock();
    } else if (e->type() == 3) {
        m_mutex.lock();
        if (!m_timer->isActive()) {
            m_timer->start();
        }
        m_mutex.unlock();
    }
    return QApplication::notify(obj, e);
}

// ============================================================
// AppClient (bodies in VA order)
// ============================================================

class Config {
public:
    bool getInternalFilter();
    bool getExternalFilter();
    void setPrinterName(const std::string &name);
};

class GetConfigFile {
public:
    // Binary singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8
    // (.bss sec26, 4B OBJECT; ff_batch9_config_str.cpp/print_ui.cpp):
    // ctor stores Config* at +0, configFile() loads [this+0]. Empty
    // class was 1B; m_cfg is codegen-neutral here (only getConfigFile()
    // ->configFile() chain touched, never sizeof/m_cfg directly).
    Config *m_cfg; // +0x00
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

// _ZTI19GlobalDomainManager @0x3e4e80 (12B, .rodata) base word
// 0x6a14d8 = _ZTI7QObject; staticMetaObject @0x3e4da0 (16B, .rodata)
// superdata 0x6a14b8 = _ZN7QObject16staticMetaObjectE;
// _ZTV19GlobalDomainManager @0x3e4e90 (56B, .rodata) slots
// metaObject/qt_metacast/qt_metacall/D1/D0 then QObject
// event/eventFilter/... -- stock GlobalDomainManager:public
// QObject (cf. skeletons/GlobalDomainManager.cpp). Declaration-only
// here: this TU only calls non-virtual requestRefreshNow() through
// m_domainMgr*, so mangling/offsets are unchanged.
class GlobalDomainManager : public QObject {
public:
    void requestRefreshNow();
};

class AppNetworkManager; // HttpCmdManager::m_net canonical pointer type (ff_batch10_net_cloud.cpp)

class HttpCmdManager : public QObject {
public:
    static const QMetaObject staticMetaObject; // _ZN14HttpCmdManager16staticMetaObjectE @0x3e4cb0 16B .rodata, super _ZN7QObject16staticMetaObjectE; _ZTI14HttpCmdManager base _ZTI7QObject
    // Canonical layout (ff_batch10_net_cloud.cpp HttpCmdManager):
    // AckItem (5 std::string ackMsg args) m_acks +0x18, request
    // strings m_baseUrl/m_authToken/m_clientId +0x24..+0x2c
    // (start() @0x1dada4 stores args there; "baseUrl="/"authToken="/
    // "clientId=" labels per ff_batch11_serial_app.cpp), trailing
    // m_cmdLastMsgId/m_u38/m_u40/m_u48/m_net +0x30..+0x50.
    // Only stop() used here; decltype-only tail keeps sizeof canonical.
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    uint8_t pad0[0x08 - sizeof(QObject)];
    bool m_stop;            // +0x08
    bool m_mqttOnline;      // +0x09
    pthread_t m_thread;     // +0x0c
    bool m_threadStarted;   // +0x10
    uint8_t pad1[0x14 - 0x11];
    QMutex m_mutex;         // +0x14 (4B stub QMutex)
    std::vector<AckItem> m_acks; // +0x18 (size 0x0c -> 0x24)
    std::string m_baseUrl;   // +0x24 (start() arg1; canonical ff_batch10_net_cloud.cpp)
    std::string m_authToken; // +0x28 (arg2; updateAuthToken target)
    std::string m_clientId;  // +0x2c (arg3)
    uint64_t m_cmdLastMsgId; // +0x30 (start() arg4 strd [this,#0x30] @0x1daf38)
    uint32_t m_u38;          // +0x38 (no evidenced name)
    uint64_t m_u40;          // +0x40 (no evidenced name)
    uint64_t m_u48;          // +0x48 (no evidenced name)
    AppNetworkManager *m_net; // +0x50 (canonical type; forward-declared pointer)
    void stop();
};

// ServerListener decl hoisted above with MainWindow (see TU layout).

struct AppDelayVideoInfo {
    std::string jobID;     // +0x00 (app_client.cpp; names from debug strings)
    std::string authToken; // +0x04
    std::string deviceId;  // +0x08
    std::string s_3;       // +0x0c (no evidenced name)
    std::string s_4;       // +0x10
};

class AppClient : public QObject {
public:
    static const QMetaObject staticMetaObject; // _ZN9AppClient16staticMetaObjectE @0x3e3770 16B .rodata, super _ZN7QObject16staticMetaObjectE
    // Sparse fields per canonical app_client.cpp AppClient (offsets
    // unchanged; +0x08 m_isCnt per ff_batch11_mainwindow.cpp and
    // strb [r5,#8] in doNimDisconnected 0x001b9ae4; +0x268/+0x269
    // strb in appNimStop/doNimLogoutPre/doNimLogouted; +0x270/+0x298
    // Nim/Mqtt managers, +0x2d4/+0x2dc/+0x2e0, +0x304 mutex named in
    // app_client.cpp only). m_str2c8/m_str2cc names unverified,
    // kept per app_client.cpp precedent.
    uint8_t pad0[0x08 - sizeof(QObject)];
    bool m_isCnt;        // +0x08
    uint8_t pad0a[0x204 - 0x09];
    AppDelayVideoInfo m_delayVideoInfo; // +0x204 (size 0x14 -> 0x218)
    uint8_t pad0b[0x268 - 0x218];
    bool m_nimBind;      // +0x268
    bool m_nimOnline;    // +0x269
    uint8_t pad0c[0x270 - 0x26a];
    NimManager *m_nimManager; // +0x270 (app_client.cpp)
    uint8_t pad1a[0x298 - 0x274];
    MqttManager *m_mqttManager; // +0x298 (app_client.cpp)
    HttpCmdManager *m_httpCmdManager; // +0x29c
    uint8_t pad1[0x2c8 - 0x2a0];
    std::string m_str2c8; // +0x2c8 (4B std::string, pre-dual-ABI; cleared with
                          // +0x2cc in initStr 0x001b113c/appNimStop 0x001b8e58)
    std::string m_str2cc; // +0x2cc (4B std::string; same evidence as +0x2c8)
    uint8_t pad2a[0x04];
    int m_downloadProgress; // +0x2d4 (app_client.cpp)
    uint8_t pad2b[0x04];
    bool m_quickPost;    // +0x2dc (app_client.cpp)
    uint8_t pad2c[0x03];
    std::string m_baseUrl; // +0x2e0 (app_client.cpp)
    pthread_mutex_t m_baseUrlMutex; // +0x2e4 (size 0x18 -> 0x2fc)
    GlobalDomainManager *m_domainMgr; // +0x2fc
    uint8_t pad3[0x04];
    pthread_mutex_t m_regMutex; // +0x304 (size 0x18 -> 0x31c; app_client.cpp)
    uint8_t pad4[0x334 - 0x31c];
    pthread_mutex_t m_quickPostMutex; // +0x334 (size 0x18 -> 0x34c; app_client.cpp)
    uint8_t pad5[0x380 - 0x34c];
    pthread_mutex_t m_downloadMutex;  // +0x380 (size 0x18 -> 0x398)
    uint8_t pad5d[0x3b0 - 0x398];
    ffsdk::Mutex m_jobMutex; // +0x3b0 (size 0x18 -> 0x3c8; app_client.cpp)
    std::string m_jobId;     // +0x3c8
    uint8_t pad5c[0x04];
    std::string m_sliceTaskId; // +0x3d0
    uint8_t pad6[0x400 - 0x3d4];
    int m_retryTimes;    // +0x400 (emitRetryTimes arg; doNimDisconnected ++)
    bool m_postStatusThreadExit; // +0x404 (app_client.cpp)
    uint8_t pad7[0x408 - 0x405];
    ffsdk::Mutex m_postStatusMutex; // +0x408 (size 0x18 -> 0x420; app_client.cpp)
    uint8_t pad8b[0x440 - 0x420];
    bool m_connected;    // +0x440
    bool m_getUserInfoRunning; // +0x441 (app_client.cpp; appended tail, no pad after)

    std::string getInternalStatus();
    std::string getExternalStatus();
    std::string getHlsStreamAddress();
    void appNimStop();
    void doRemoveFromServer();
    void registerTimeOut();
    void doNimLogoutPre();
    void doNimLogouted();
    void doNimDisconnected();
    void closeNim();
    void doReName(std::string name);
    void doCalibration(std::string a, std::string b);
    void appFastUpdateStatus();
    bool existThread();
    void tellMainDisconnect();
    void tellMainRegTimeOut();
    void emitRetryTimes(int times);
};
// update_firmware_process/UpdateManager/MainWindow decls hoisted above (see TU layout).

// AppClient NIM/HLS helpers (contiguous with getInternal/ExternalStatus above;
// VA cluster 0x001bxxxx — single class TU per moc_app_client.cpp grouping).
// ADDRESS: FIRMWAREEXE 0x001b1dbc
// SYMBOL: _ZN9AppClient19getHlsStreamAddressEv
std::string AppClient::getHlsStreamAddress()
{
    QString addr = MainWindow::instMainWindow->m_hlsStreamAddr;
    QByteArray ba = addr.toAscii();
    std::string ret(ba.constData(), ba.size());
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b1f04
// SYMBOL: _ZN9AppClient17getInternalStatusEv
std::string AppClient::getInternalStatus()
{
    bool on = getConfigFile()->configFile()->getInternalFilter();
    std::string ret;
    if (on) {
        ret = "open";
    } else {
        ret = "close";
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b1f68
// SYMBOL: _ZN9AppClient17getExternalStatusEv
std::string AppClient::getExternalStatus()
{
    bool on = getConfigFile()->configFile()->getExternalFilter();
    std::string ret;
    if (on) {
        ret = "open";
    } else {
        ret = "close";
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x001b67a4
// SYMBOL: _ZN9AppClient15registerTimeOutEv
void AppClient::registerTimeOut()
{
    qDebug().inlineText("../source/app/appClient.cpp") << __func__;
    if (m_domainMgr) {
        m_domainMgr->requestRefreshNow();
    }
    tellMainRegTimeOut();
}

// ADDRESS: FIRMWAREEXE 0x001b8e58
// SYMBOL: _ZN9AppClient10appNimStopEv
void AppClient::appNimStop()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    m_nimBind = false;
    m_nimOnline = false;
    m_str2cc = "";
    m_str2c8 = "";
    existThread();
}

// ADDRESS: FIRMWAREEXE 0x001b8fe0
// SYMBOL: _ZN9AppClient18doRemoveFromServerEv
void AppClient::doRemoveFromServer()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    appNimStop();
    closeNim();
    if (m_httpCmdManager) {
        m_httpCmdManager->stop();
    }
    tellMainDisconnect();
    QTimer::singleShot(1000, this, "1slotCheckExistFromServer()");
}

// ADDRESS: FIRMWAREEXE 0x001b992c
// SYMBOL: _ZN9AppClient14doNimLogoutPreEv
void AppClient::doNimLogoutPre()
{
    m_nimBind = true;
    qDebug().inlineText("../source/app/appClient.cpp") << __func__;
}

// ADDRESS: FIRMWAREEXE 0x001b99fc
// SYMBOL: _ZN9AppClient13doNimLogoutedEv
void AppClient::doNimLogouted()
{
    m_nimOnline = true;
    m_connected = false;
    qDebug().inlineText("../source/app/appClient.cpp") << __func__;
    MainWindow::instMainWindow->m_serverListener->setBindStatus(0);
}

// ADDRESS: FIRMWAREEXE 0x001b9ae4
// SYMBOL: _ZN9AppClient17doNimDisconnectedEv
void AppClient::doNimDisconnected()
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    m_str2cc = "";
    m_str2c8 = "";
    m_connected = false;
    m_isCnt = false;
    ++m_retryTimes;
    emitRetryTimes(m_retryTimes);
}

// ADDRESS: FIRMWAREEXE 0x001c0040
// SYMBOL: _ZN9AppClient8doReNameESs
__attribute__((section(".text._ZN9AppClient8doReNameESs"))) void AppClient::doReName(std::string name) // own section: keeps the relocation of the call to the .part clone
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    getConfigFile()->configFile()->setPrinterName(name);
    MainWindow::instMainWindow->setPrinterName();
    appFastUpdateStatus();
}

// No ADDRESS row (bound in app_client.cpp): defined here so GCC splits it as
// in stock and doReName calls appFastUpdateStatus() [clone .part.36] @0x1b0968.
void AppClient::appFastUpdateStatus()
{
    if (m_connected) {
        pthread_mutex_lock(&m_quickPostMutex);
        m_quickPost = true;
        pthread_mutex_unlock(&m_quickPostMutex);
    }
}

// No ADDRESS row (0x001bff2c is bound in app_client_w4.cpp): third caller that
// keeps the clone above out-of-line, as the stock callers do.
void AppClient::doCalibration(std::string a, std::string b)
{
    qDebug() << "../source/app/appClient.cpp" << __func__;
    MainWindow::instMainWindow->mainDoCalibration(a, b);
    appFastUpdateStatus();
}
