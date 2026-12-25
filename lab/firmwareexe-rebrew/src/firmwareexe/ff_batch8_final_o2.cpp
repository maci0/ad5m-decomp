#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <string>
#include <vector>
#include <list>

// TU layout: residual -O2 first-party functions in firmwareExe
// .symtab VA order (ShowFileList 0x67bec/0x684c4, Settings 0x79b20,
// WIFINAMESPACE 0xd3790, DownLoadFile 0x16be24, OrcaMulticast
// 0x20ff48, CameraFacade 0x23153c, GuiderWifi 0x23c80c). Shared
// stub prelude above; no class body here owns sibling batch TUs.
// Settings::showStepDetail 0x79b20 is VA-interior to the Settings
// block in ff_batch11_kb_temp.cpp (0x75674-0x7bcb4). Flags differ,
// so do not merge: this TU uses stub Qt + project -O2 (no
// -ffunction-sections/Qt includes; see rebrew-functions.toml
// verification cflags), kb_temp uses real Qt 4.8.6 headers +
// -ffunction-sections -- and its non-derived Settings stub below
// is load-bearing here (deriving from QDialog regresses
// NEAR_MATCHING; under real Qt / kb_temp layout this body was
// not re-verified RELOC). Keep here until a rebind re-earns
// RELOC at the target TU (see ff_batch11_kb_temp.cpp audit).
// Attribution: all 8 bound rows are first-party FUNCTION in
// rebrew-functions.toml (RELOC, 1006B; ShowFileList::DatetimeToString
// 0x67bec/244B included -- prior 7/762B count omitted it), never
// LIBRARY. QList/QString/
// QWidget stubs above are declaration-only DT_NEEDED Qt surface;
// std::string find/indexOf helpers they call stay LIBRARY in
// libstdc++ TUs — do not match-lib these VAs.
// LIBRARY probe re-verified 2026-12-15 (rebrew 6.154.0,
// match-lib --dry-run against Linaro 4.9.4 archives; toml owner
// applies, re-run this lane): libstdc++.a 5 matched (3 EXACT/2
// RELOC, 170B: _Rep::_M_dispose .part.2/.part.3 @0x33054/0x33184,
// _Sp_counted_base::_M_destroy @0x42fec, ctype do_widen/do_narrow
// @0x5dbd0/0x1f3370 -- all 5 already LIBRARY in toml, but the
// ctype pair is mis-noted "Qt 4.8.6" (archive member 0073_ctype.o
// proves libstdc++; match-lib --apply skips existing rows so it
// cannot fix the note), libgcc.a/libsupc++.a 0 matched,
// libc_nonshared.a 5 matched (1 EXACT/4 RELOC, 96B: __libc_csu_init/
// fini, __stat/__fstat/stat64 @0x3975d0..0x39762c, still no toml
// rows -- match-lib --apply writes rebrew-functions.toml, outside
// this lane's file scope; toml owner: re-run with --note 'eglibc
// 2.19 (libc_nonshared.a)' --apply). None of those VAs are defined
// in this TU; do not match-lib this TU's 8 FUNCTION VAs.
// Consolidation verdict (2026-12-14): residual -O2 TU by design --
// its 7 classes (ShowFileList/Settings/WIFINAMESPACE::isCountryKeyLine/
// DownLoadFile/OrcaMulticast/CameraFacade/GuiderWifi) are already
// bound in their canonical class TUs at other flags/layouts, so
// these bodies stay here until a rebind re-earns RELOC at the
// target TU (see per-class notes); do not merge with -O0 ffsdk or
// real-Qt -ffunction-sections TUs.
// STT_FILE audit 2026-12-14: the 8 anchored VAs map to 7 distinct
// stock TUs (showFileList.cpp/settings.cpp/Wifi.cpp/DownLoadFile.cpp/
// orcaMulticast.cpp/CameraFacade.cpp/guiderWifi.cpp per tu-coverage.txt),
// VA-ascending, all -O2 project-default; no two share a stock TU, so
// no in-TU merge exists. Splitting per class into its canonical TU
// needs `rebrew source rehome` to an out-of-scope owner file plus a
// rebind re-earning RELOC at that TU's flags/layout (probed: rehome
// dry-run refuses unless destination already defines the body) --
// kept as VA-ordered residual TU, per-class headers below.
struct QMetaObject {
    // Qt 4.8.6 QMetaObject::Call (qobjectdefs.h) -- this TU's
    // qt_metacall stubs are only ever invoked with InvokeMetaMethod,
    // but the enumerator names must match the stock Qt4 spelling so
    // switch bodies naming ReadProperty etc. compile identically.
    // (Was the Qt5 spelling ReadOnly/IndexOfMethod, which never
    // occurs in firmwareExe's Qt 4.8.6 meta-objects.)
    enum Call {
        InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
        ResetProperty = 3, QueryPropertyDesignable = 4,
        QueryPropertyScriptable = 5, QueryPropertyStored = 6,
        QueryPropertyEditable = 7, QueryPropertyUser = 8,
        CreateInstance = 9
    };
    // Stock 16B .rodata SMOs typed below (_ZN12CameraFacade16
    // staticMetaObjectE @0x3e5e20 sz16, _ZN10GuiderWifi16
    // staticMetaObjectE @0x3e64c0 sz16: {superdata,stringdata,
    // data,extradata}; moc03 stub shape) -- enum-only stub
    // typed them at 1B. Declared-only, no code emitted.
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extradata;
};
class QEvent;
class QTimerEvent;
class QChildEvent;
class QTimer;
// Stock QObject vtable order (Qt 4.8.6): metaObject/qt_metacast/
// qt_metacall, D1/D0 destructor slots, then event family.
// _ZTV12CameraFacade @0x3e5f00 (56B, .rodata): word2 metaObject
// @0x2715e0, word3 qt_metacast @0x271670, word4 qt_metacall
// @0x27169c, word5 D1 @0x23153c, word6 D0 @0x2315a0, words7-13
// QObject::event/eventFilter/timerEvent/childEvent/customEvent/
// connectNotify/disconnectNotify. The prior dtor-only stub made
// D1/D0 words 2/3 (16B vtable) and pushed d_ptr as a derived
// member, so this TU's emitted _ZTV12CameraFacade/_ZTI12CameraFacade
// disagreed in size and slot offsets with stock even though D1
// body bytes matched (RELOC normalizes the vptr store). Declared-
// only here (no definitions in this TU, so no competing vtable
// bodies are emitted); CameraFacade overrides below stay
// declared-only except its destructor body.
// TI/meta companions (evidence only, not emitted here), verified
// against .rodata words: _ZTI12CameraFacade @0x3e5ef0 (12B,
// .rodata) base 0x6a14d8 = _ZTI7QObject (8B, .bss);
// _ZN12CameraFacade16staticMetaObjectE @0x3e5e20 (16B):
// [superdata 0x6a14b8, qt_meta_stringdata @0x3e5e30 (74B),
// qt_meta_data @0x3e5e7c (100B, 2 signal methods), extraData
// @0x3e5f38 (8B: [0, qt_static_metacall @0x2715f4])]. Words are Thumb-
// tagged (+1): metaObject() @0x2715e1, qt_metacast @0x271671,
// qt_metacall @0x27169d, D1 @0x23153d, D0 @0x2315a1.
// metaObject() @0x2715e0 (20B).
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    virtual ~QObject();
    virtual bool event(QEvent *);
    virtual bool eventFilter(QObject *, QEvent *);
    virtual void timerEvent(QTimerEvent *);
    virtual void childEvent(QChildEvent *);
    virtual void customEvent(QEvent *);
    virtual void connectNotify(const char *);
    virtual void disconnectNotify(const char *);
    void *d_ptr; // +0x04 (QScopedPointer<QObjectData> stub word)
};

class QEventLoop {
public:
    enum ProcessEventsFlag { AllEvents = 0x00 };
};

template <typename Enum>
class QFlags {
public:
    int i;
    QFlags(Enum f) : i(f) {}
    QFlags(const QFlags &f) : i(f.i) {}
};
class QCoreApplication {
public:
    static void processEvents(QFlags<QEventLoop::ProcessEventsFlag> flags = QEventLoop::AllEvents);
};

class QPoint {
public:
    int xp, yp;
    QPoint(int x, int y) : xp(x), yp(y) {}
};

class QRect {
public:
    int x1, y1, x2, y2;
    QRect(int left, int top, int width, int height)
        : x1(left), y1(top), x2(left + width - 1), y2(top + height - 1) {}
};

class QByteArray;
class QString {
public:
    // Data layout per qstring.h (ref first); shared_null is the
    // real Qt symbol (_ZN7QString11shared_nullE @0x6a1598 .bss).
    // Default/copy ctors inline the QBasicAtomicInt ref() loop
    // exactly as the canonical stubs (ff_batch9_config_str.cpp /
    // ff_batch10_small.cpp) -- required so the DownLoadFile
    // ctor/dtor QDebug Stream buffer inits byte-match stock
    // (shared_null store + ldrex/add.w/strex/teq loop).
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
        __attribute__((always_inline)) inline bool deref() {
            // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::deref loop
            // (ldrex/sub/strex/teq, no dmb) via __atomic builtin:
            // zero inline asm, identical Thumb-2 sequence.
            return __atomic_sub_fetch(&ref, 1, __ATOMIC_RELAXED) != 0;
        }
        inline void ref_atomic() {
            __atomic_add_fetch(&ref, 1, __ATOMIC_RELAXED);
        }
    };
    static Data shared_null;
    Data *d;
    QString() : d(&shared_null) { d->ref_atomic(); }
    QString(const QString &o) : d(o.d) { d->ref_atomic(); }
    // Inline dtor verbatim from canonical stub (ff_batch10_small):
    // inlines the atomic deref loop in qDebug mainlines as in
    // stock; DatetimeToString's return still uses hidden-pointer
    // form (non-trivial dtor either way).
    ~QString() { if (!d->deref()) free(d); }
    QByteArray toLocal8Bit() const;
    static void free(Data *data);
    static void *fromAscii_helper(const char *str, int size);
    static QString fromAscii(const char *str, int size = -1);
    QString(const char *s) : d(reinterpret_cast<Data *>(fromAscii_helper(s, -1))) {}
};

class QIODevice {
public:
    enum OpenModeFlag { NotOpen = 0x0000, ReadOnly = 0x0001, WriteOnly = 0x0002,
        ReadWrite = ReadOnly | WriteOnly, Append = 0x0004, Truncate = 0x0008,
        Text = 0x0010, Unbuffered = 0x0020 };
    typedef QFlags<OpenModeFlag> OpenMode;
};

class QTextStreamPrivate;
class QTextStream {
    QTextStreamPrivate *d_ptr;
public:
    QTextStream(QString *string, QFlags<QIODevice::OpenModeFlag> openMode);
    virtual ~QTextStream();
    QTextStream &operator<<(const QString &string);
    QTextStream &operator<<(char c);
    QTextStream &operator<<(int i);
    QTextStream &operator<<(const char *c);
};

enum QtMsgType { QtDebugMsg, QtWarningMsg, QtCriticalMsg, QtFatalMsg, QtSystemMsg };
void qt_message_output(QtMsgType t, const char *s);
void qFree(void *ptr);
class QByteArray {
public:
    struct Data {
        struct Ref {
            int v;
            __attribute__((always_inline)) inline bool deref() {
            return __atomic_sub_fetch(&v, 1, __ATOMIC_RELAXED) != 0;
            }
        };
        Ref ref;
        int alloc, size;
        char *data;
        char array[1];
        __attribute__((always_inline)) inline bool deref() {
            // Qt 4.8.6 qatomic_armv6.h QBasicAtomicInt::deref loop
            // (ldrex/sub/strex/teq, no dmb) via __atomic builtin:
            // zero inline asm, identical Thumb-2 sequence.
            return __atomic_sub_fetch(&ref.v, 1, __ATOMIC_RELAXED) != 0;
        }
        __attribute__((always_inline)) inline bool ref_atomic() {
            return __atomic_add_fetch(&ref.v, 1, __ATOMIC_RELAXED) != 0;
        }
    };
    Data *d;
    void realloc(int size);
    void detach() { if (d->ref.v != 1 || d->data != d->array) realloc(d->size); }
    ~QByteArray() { if (!d->ref.deref()) qFree(d); }
    char *data() { detach(); return d->data; }
    const char *data() const { return d->data; }
};

// QDebug stub adapted from ff_batch10_small.cpp canonical (plain
// inline Stream ctor + operators): the
// DownLoadFile ctor/dtor qDebug() statements inline it exactly
// as in stock (operator new(24) + Stream init in-line).
class QDebug {
    struct Stream {
        __attribute__((always_inline)) Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    // Inline dtor verbatim from real qdebug.h: stock DownLoadFile
    // ctor/dtor inline the Stream refcount dec + conditional
    // delete in the mainline (16c2e4/16c30c) and EH landings.
    ~QDebug() {
        if (!--stream->ref) {
            if (stream->message_output) {
                qt_message_output(stream->type, stream->buffer.toLocal8Bit().data());
            }
            delete stream;
        }
    }
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }
void qDebug(const char *msg, ...); // qglobal.h
template <typename T1, typename T2>
class QPair {
public:
    T1 first;
    T2 second;
};

template <typename T>
class QList {
public:
    void *d;
    int indexOf(const T &t, int from = 0) const;
};

class QWidget : public QObject {
public:
    // One filler slot before setVisible: QObject stub now carries
    // the 7 stock event-family slots (words7-13), so the remaining
    // QWidget-reserved slots before setVisible (+0x34 in stock
    // _ZTV7QWidget via vtable+0x34) are exactly one (v1). The prior
    // v1..v11 filler counted from a dtor-only QObject (setVisible
    // at word13 of a 2-slot base); with the stock QObject order
    // above it would push setVisible to +0x50.
    virtual void v1();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void move(const QPoint &pt);
    void move(int x, int y) { move(QPoint(x, y)); }
    void setGeometry(const QRect &r);
};

// _ZTI15WaitMovieDialog @0x3d8a4c (12B, .rodata) base word 0x6a17f0 =
// _ZTI7QDialog. QDialog adds no data members and setVisible overrides
// the QWidget slot above, so close()/setVisible codegen is unchanged.
class QDialog : public QWidget {
public:
    void setVisible(bool visible);
};

class QAbstractButton : public QWidget {
public:
    void setChecked(bool checked);
};

// QCheckBox at same offsets verified in ff_batch11_print_wifi.cpp
// ShowFileList layout (m_checkBox +0x74, m_selectedList +0x14,
// m_bSelectMode +0xd8). QCheckBox derives QAbstractButton; setChecked/
// setVisible vslots unchanged, so ARM codegen identical.
class QCheckBox : public QAbstractButton {
};

class QPushButton : public QAbstractButton {
};
class QLabel : public QWidget {
};
class QToolButton : public QAbstractButton {
};
class QFrame : public QWidget {
};
class QTabWidget : public QWidget {
};
class QTableWidget : public QWidget {
};

// Ui_ShowFileList field names are setupUi @0x72d24 objectNames
// (ff_batch11_print_wifi.cpp canonical): +0x7c groupBox,
// +0x84 listChara, +0x88 listTime, +0x8c groupBox2,
// +0x9c selectAllBtn, +0xa4 local, +0xa8 usb. Head/gap slots
// +0x00..+0x78/+0x80/+0x90/+0xa0 were pad_*; recovered from
// setupUi @0x72d24 store+setObjectName pairs (movw/movt string VA
// then str r6,[r4,#off], e.g. +0x00 "widget" @0x39e884 store
// @0x72db0, +0x18 "back" @0x39dcb8 store @0x73060, +0xa4 "local"
// store @0x74178): every slot is a 4B widget pointer, typed
// QWidget* here (QPushButton* only where canonical already did;
// no body in this TU dereferences head slots, so offsets only).
struct Ui_ShowFileList {
    QWidget *widget;         // +0x00 "widget"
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
    QWidget *groupBox;       // +0x7c
    QWidget *select;         // +0x80 "select"
    QPushButton *listChara;  // +0x84
    QPushButton *listTime;   // +0x88
    QWidget *groupBox2;      // +0x8c
    QWidget *selectCancel;   // +0x90 "selectCancel"
    QWidget *deleteBtn;      // +0x94 "deleteBtn"
    QWidget *copyBtn;        // +0x98 "copyBtn"
    QWidget *selectAllBtn;   // +0x9c
    QWidget *widget_2;       // +0xa0 "widget_2"
    QWidget *local;          // +0xa4
    QWidget *usb;            // +0xa8
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp / ff_batch10_small.cpp: one
// pthread_mutex_t (24B ARM32), not opaque pad bytes.
class Mutex {
public:
    pthread_mutex_t m_mutex;
    ~Mutex() throw();
};
}

// ============================================================
// ShowFileList::refreshCheckBox (showFileList.cpp stock TU)
// ============================================================

// _ZTI12ShowFileList @0x3d5250 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. ff_batch11_print_wifi.cpp canonical layout).
// Kept non-derived here: deriving from this TU's QDialog stub adds a
// vtable level and regresses refreshCheckBox (verified SIZE_MISMATCH);
// offsets below match the QDialog-derived canonical layout.
// FileInfo span (0x14 inside the queue vector), canonical
// ff_batch11_print_wifi.cpp / include/classes/ShowFileList.h.
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};
struct FileInfo {
// FileInfo ctor/dtor are non-inline in the canonical TUs; declaring
// them here is layout-only (no body defined in this TU).
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10
    FileInfo();
    ~FileInfo();
};

enum ShowFilesFromWhere { FromLocal = 0, FromCloud = 1, FromPrebuild = 2 };

class ShowFileList {
public:
    uint8_t pad0[0x14];
    QList<QString> m_selectedList;  // +0x14 (ff_batch11_print_wifi.cpp)
    // Canonical interior per include/classes/ShowFileList.h
    // (verified member table there; same offsets as
    // ff_batch11_print_wifi.cpp): m_pairList +0x18 and m_strList1c
    // +0x1c are the two QList slots the prior pad_18[8] hid,
    // m_queue is std::vector<FileInfo> (12B on ARM32, not bytes),
    // m_fromWhere is the ShowFilesFromWhere enum, pad_3c splits
    // into m_flag3c/m_flag3d + pad_3e, and pad_8c is the widget
    // pool m_wdg8c[6] + queue buttons m_queueA/m_queueB. Typed
    // members keep every offset/size identical (QList stub = 4B,
    // vector = 12B), so refreshCheckBox/DatetimeToString codegen
    // below (which touches only m_bSelectMode/m_checkBox/
    // m_selectedList) is unchanged; the prior byte spelling only
    // obscured the verified layout.
    QList<QPair<QString, QString> > m_pairList; // +0x18
    QList<QString> m_strList1c;                 // +0x1c
    std::vector<FileInfo> m_queue;              // +0x20 (12B)
    ShowFilesFromWhere m_fromWhere;             // +0x2c (ctor arg; tests 0/1/2)
    uint8_t pad_30[2];                          // +0x30
    bool m_bSubDir;                             // +0x32
    bool m_bPreBuildCopy;                       // +0x33
    uint8_t pad_34[4];                          // +0x34
    QString m_curPath;                          // +0x38 (4B stub QString word)
    bool m_flag3c;                              // +0x3c
    bool m_flag3d;                              // +0x3d
    uint8_t pad_3e[2];                          // +0x3e
    Ui_ShowFileList *ui;        // +0x40 (Ui_ShowFileList canonical)
    QPushButton *m_clickBtns[6]; // +0x44
    QWidget *m_bgFrames[6];      // +0x5c
    QCheckBox *m_checkBox[6];       // +0x74 .. +0x8c (ff_batch11_print_wifi.cpp)
    QWidget *m_wdg8c[6];            // +0x8c (widget pool, ShowFileList.h)
    QPushButton *m_queueA[5];       // +0xa4 (queue buttons)
    QPushButton *m_queueB;          // +0xb8 (single slot to m_sortType @0xbc)
    int m_sortType;                 // +0xbc (listTime/listChara sort state)
    QString m_diskPath;             // +0xc0 (4B stub QString word)
    uint8_t pad_c4[0xd8 - 0xc4];    // +0xc4
    bool m_bSelectMode;             // +0xd8 (ff_batch11_print_wifi.cpp)

    void refreshCheckBox(int idx, const QString &name);
    QString DatetimeToString(long datetime);
};

// Stock body (asm-verified): sprintf (r1="%d" @0x3d0104, no size
// arg), no localtime null check (derefs tm_year..tm_sec directly),
// buffers month@+24/day@+28/hour@+32/minute@+36/second@+40/
// year@+44/result@+52 in a 76B frame.
// ADDRESS: FIRMWAREEXE 0x00067bec
// SYMBOL: _ZN12ShowFileList16DatetimeToStringEl
QString ShowFileList::DatetimeToString(long datetime)
{
    time_t tt = (time_t)datetime;
    char month[4];
    char day[4];
    char hour[4];
    char minute[4];
    char second[4];
    char year[8];
    char result[20];
    tm *t = localtime(&tt);
    int y = t->tm_year + 1900;
    int mo = t->tm_mon + 1;
    int d = t->tm_mday;
    int h = t->tm_hour;
    int mi = t->tm_min;
    int s = t->tm_sec;
    sprintf(year, "%d", y);
    sprintf(month, "%d", mo);
    sprintf(day, "%d", d);
    sprintf(hour, "%d", h);
    sprintf(minute, "%d", mi);
    if (minute[1] == '\0') {
        char c = minute[0];
        minute[2] = minute[1];
        minute[0] = '0';
        minute[1] = c;
    }
    sprintf(second, "%d", s);
    if (second[1] == '\0') {
        char c = second[0];
        second[2] = second[1];
        second[0] = '0';
        second[1] = c;
    }
    sprintf(result, "%s-%s-%s %s:%s:%s", year, month, day, hour, minute, second);
    return QString(result);
}

// ADDRESS: FIRMWAREEXE 0x000684c4
// SYMBOL: _ZN12ShowFileList15refreshCheckBoxEiRK7QString
void ShowFileList::refreshCheckBox(int idx, const QString &name)
{
    if ((unsigned int)idx > 5)
        return;
    if (!m_bSelectMode) {
        m_checkBox[idx]->setVisible(false);
        return;
    }
    m_checkBox[idx]->setChecked(m_selectedList.indexOf(name) >= 0);
    m_checkBox[idx]->setVisible(true);
}

// ============================================================
// Settings::showStepDetail (settings.cpp stock TU)
// ============================================================

// _ZTI8Settings @0x3d5f00 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. settings_ui.cpp canonical layout). Ui field names
// are the Ui_Settings::setupUi @0x834c4 objectNames at those offsets
// (settings_ui.cpp): +0xe0 "framePrePrint" (QFrame), +0xfc "line",
// +0x100 "step4" (QToolButton), +0x104 "step4_tip" (QLabel) -- all
// setVisible/move/setGeometry targets here, QWidget-typed as there.
// Kept non-derived here for the same vtable-level reason as
// ShowFileList above (showStepDetail regresses NEAR_MATCHING).
class SerialObject;
class Settings {
public:
    // Ui_Settings field names/types are the setupUi @0x834c4
    // objectNames (settings_ui.cpp canonical Ui_Settings:
    // QTabWidget/QWidget/QPushButton/QToolButton/QLabel/QFrame
    // pointer per slot); pointer size/offsets unchanged, no ctor
    // calls emitted here. Used slots keep QWidget* (targets of
    // move/setVisible/setGeometry below, QWidget methods).
    struct Ui {
        QTabWidget *tabWidget;         // +0x00 "tabWidget" (QTabWidget canonical)
        QWidget *tabManual;         // +0x04 "tabManual"
        QWidget *moveWidget;        // +0x08 "moveWidget"
        QPushButton *move_y_up;         // +0x0c "move_y_up"
        QPushButton *move_x_left;       // +0x10 "move_x_left"
        QPushButton *move_x_right;      // +0x14 "move_x_right"
        QPushButton *move_y_down;       // +0x18 "move_y_down"
        QPushButton *move_z_up;         // +0x1c "move_z_up"
        QPushButton *move_z_down;       // +0x20 "move_z_down"
        QToolButton *xyIcon;            // +0x24 "xyIcon"
        QToolButton *move_10;           // +0x28 "move_10"
        QToolButton *move_50;           // +0x2c "move_50"
        QToolButton *move_100;          // +0x30 "move_100"
        QToolButton *move_home;         // +0x34 "move_home"
        QToolButton *zIcon;             // +0x38 "zIcon"
        QToolButton *xyzMutex;          // +0x3c "xyzMutex" (widget, not QMutex)
        QPushButton *pos;               // +0x40 "pos"
        QPushButton *yAxis;             // +0x44 "yAxis"
        QPushButton *zAxis;             // +0x48 "zAxis"
        QPushButton *xAxis;             // +0x4c "xAxis"
        QPushButton *xAxis_2;           // +0x50 "xAxis_2"
        QPushButton *yAxis_2;           // +0x54 "yAxis_2"
        QPushButton *zAxis_2;           // +0x58 "zAxis_2"
        QToolButton *move_test;         // +0x5c "move_test"
        QToolButton *move_1;            // +0x60 "move_1"
        QWidget *tabNetwork;        // +0x64 "tabNetwork"
        QWidget *widget_3;          // +0x68 "widget_3"
        QToolButton *network_eth;       // +0x6c "network_eth"
        QToolButton *network_wifi;      // +0x70 "network_wifi"
        QToolButton *network_host;      // +0x74 "network_host"
        QToolButton *network_static;    // +0x78 "network_static"
        QLabel *network_wifi_icon; // +0x7c "network_wifi_icon"
        QLabel *network_eth_icon;  // +0x80 "network_eth_icon"
        QLabel *network_host_icon; // +0x84 "network_host_icon"
        QLabel *network_static_icon; // +0x88 "network_static_icon"
        QLabel *network_mode_icon; // +0x8c "network_mode_icon"
        QToolButton *network_mode;      // +0x90 "network_mode"
        QWidget *tabCloud;          // +0x94 "tabCloud"
        QWidget *widget_10;         // +0x98 "widget_10"
        QLabel *boxPrinterOs;      // +0x9c "boxPrinterOs"
        QLabel *boxFlashCloud;     // +0xa0 "boxFlashCloud"
        QToolButton *btnPrinterOs;      // +0xa4 "btnPrinterOs"
        QToolButton *btnFlashCloud;     // +0xa8 "btnFlashCloud"
        QToolButton *btnApp;            // +0xac "btnApp"
        QWidget *tabCalibration;    // +0xb0 "tabCalibration"
        QWidget *readyWidget;       // +0xb4 "readyWidget"
        QLabel *readyTip;          // +0xb8 "readyTip"
        QToolButton *start;             // +0xbc "start"
        QPushButton *btnBoxLevel;       // +0xc0 "btnBoxLevel"
        QPushButton *btnBoxVitration;   // +0xc4 "btnBoxVitration" (stock spelling)
        QToolButton *boxLevel;          // +0xc8 "boxLevel"
        QToolButton *boxVitration;      // +0xcc "boxVitration"
        QToolButton *boxPid;            // +0xd0 "boxPid"
        QPushButton *btnBoxPid;         // +0xd4 "btnBoxPid"
        QWidget *calibrateWidget;   // +0xd8 "calibrateWidget"
        QLabel *stepTip;           // +0xdc "stepTip"
        QFrame *framePrePrint;  // +0xe0 "framePrePrint" (QFrame canonical, settings_ui.cpp setupUi @0x834c4)
        QLabel *step2_tip;         // +0xe4 "step2_tip"
        QToolButton *step1;             // +0xe8 "step1"
        QToolButton *step3;             // +0xec "step3"
        QLabel *step3_tip;         // +0xf0 "step3_tip"
        QToolButton *step2;             // +0xf4 "step2"
        QLabel *step1_tip;         // +0xf8 "step1_tip"
        QLabel *line;           // +0xfc "line" (QLabel canonical, settings_ui.cpp)
        QToolButton *step4;          // +0x100 "step4" (QToolButton canonical, settings_ui.cpp)
        QLabel *step4_tip;      // +0x104 "step4_tip" (QLabel canonical, settings_ui.cpp)
    };
    uint8_t pad0[0x14];      // stub-QObject head (real Qt: m_serial +0x14)
    SerialObject *m_serial;  // +0x14 (canonical settings_ui.cpp)
    Ui *ui;                  // +0x18
    // +0x1c QTimer* per settings_ui.cpp / include/classes/Settings.h
    // (ctor new(24) @0x80d5e, QTimerC1 @0x80d68, store [r4,#28]
    // @0x80d6c, connect timeout->doRemainTime): was pad1[4],
    // same 4B slot, untouched by showStepDetail.
    QTimer *m_timer;         // +0x1c
    int m_moveStep;          // +0x20 (on_move_1/10/50/100_clicked)
    bool m_cameraStatus;       // +0x24 (settings_ui.cpp canonical)
    bool m_cameraVideoStatus;  // +0x25
    uint8_t pad2[0x02];        // +0x26..+0x27
    float m_xPos;            // +0x28
    float m_yPos;            // +0x2c
    float m_zPos;            // +0x30
    float m_xLimit;          // +0x34
    float m_yLimit;          // +0x38
    float m_zLimit;          // +0x3c
    float m_recommendX;      // +0x40 (preAutoCalibration @0x7ac32)
    float m_recommendY;      // +0x44 (preAutoCalibration @0x7ac34)
    int m_remainSeconds;     // +0x48 (doRemainTime @0x7935e)
    // m_mesh/m_meshLabels split per settings_ui.cpp canonical
    // (MeshPoint 12B x25 @+0x4c..+0x178, labels ptr x25 @+0x178..+0x1dc);
    // typed here, untouched by showStepDetail, offsets unchanged.
    struct MeshPoint { float x; float y; float z; };
    MeshPoint m_mesh[25];          // +0x4c (settings_ui.cpp canonical)
    QLabel *m_meshLabels[25];      // +0x178 (settings_ui.cpp canonical)
    bool m_levelChecked;      // +0x1dc: same Settings offset toggled by on_btnBoxLevel_clicked (0x7bae0)
    bool m_vitrationChecked;  // +0x1dd: same Settings offset toggled by on_btnBoxVitration_clicked (0x7bbd0)
    bool m_pidChecked;        // +0x1de (on_btnBoxPid_clicked @0x7bcb4)

    void showStepDetail();
};

// ADDRESS: FIRMWAREEXE 0x00079b20
// SYMBOL: _ZN8Settings14showStepDetailEv
void Settings::showStepDetail()
{
    if (m_levelChecked && m_vitrationChecked) {
        ui->framePrePrint->move(0, 160);
        ui->step4->setVisible(true);
        ui->step4_tip->setVisible(true);
        ui->line->setGeometry(QRect(77, 20, 540, 1));
    } else {
        ui->framePrePrint->move(80, 160);
        ui->step4->setVisible(false);
        ui->step4_tip->setVisible(false);
        ui->line->setGeometry(QRect(77, 20, 360, 1));
    }
}

// ============================================================
// WIFINAMESPACE::isCountryKeyLine (Wifi.cpp stock TU)
// ============================================================

namespace WIFINAMESPACE {
bool isCountryKeyLine(const std::string &line);
}
// Stock .symtab: _ZN13WIFINAMESPACEL16isCountryKeyLineERKSs
// @0x000d3791 (76B, .text) -- file-local (unnamed-namespace)
// spelling; this TU emits the external _ZN13WIFINAMESPACE16...
// spelling and rebrew binds by VA. ADDRESS must be the toml key
// 0x000d3790 (Thumb-masked VA, size=76 in rebrew-functions.toml);
// the odd 0x000d378f has no toml row, so rebrew derives SIZE 0
// and SKIPs with "Invalid size (0)". Verified: 0xd3790 RELOC 76/76B.
// ADDRESS: FIRMWAREEXE 0x000d3790
// SYMBOL: _ZN13WIFINAMESPACE16isCountryKeyLineERKSs
bool WIFINAMESPACE::isCountryKeyLine(const std::string &line)
{
    size_t pos = line.find("country=");
    if (pos == std::string::npos)
        return false;
    for (size_t i = 0; i < pos; ++i) {
        if (line[i] != ' ' && line[i] != '\t')
            return false;
    }
    return true;
}

// ============================================================
// DownLoadFile::downloadSaveToStr (DownLoadFile.cpp stock TU)
// ============================================================

// Canonical libcurl surface per ff_batch10_net_cloud.cpp (CURL
// typedef + curl_slist/curl_httppost fwd decls, same extern "C").
extern "C" {
typedef void CURL;
struct curl_slist;
struct curl_httppost;
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
int curl_formadd(struct curl_httppost **httppost, struct curl_httppost **last_post, ...);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *string);
void curl_slist_free_all(struct curl_slist *list);
void curl_global_cleanup(void);
int curl_global_init(long flags);
}

class DownLoadFile {
public:
    // Canonical per ff_batch7_net.cpp: ctor 0x16c21c stores arg1
    // [r0,#0] / arg2 [r5,#4]; get/setTimeout @0x16bdb4/0x16bdd0 use
    // +0x00, get/setConnectTime @0x16bdec/0x16be08 use +0x04. This
    // TU's downloadSaveToStr @0x16be3e loads [r6,#4] for
    // CURLOPT_TIMEOUT (78): stock checks the
    // same +0x04 word it passes (bug-for-bug: the connect-time value
    // is used as the timeout here, unlike postFormData which passes
    // its r5 argument). Typed `long` (not int) per the
    // getTimeout/setTimeoutEl mangling.
    long m_timeout;       // +0x00
    long m_connectTime;   // +0x04
    // Mutex trio per stock ctor @0x16c21c (pthread_mutex_init at
    // +8/+0x20/+0x38) and dtor @0x16c088 (pthread_mutex_destroy at
    // the same three offsets); get/set bodies lock +8/+0x20 via
    // direct pthread_mutex_lock, so typed pthread_mutex_t, not
    // ffsdk::Mutex. The third mutex (+0x38) and the bool store at
    // +0x50 (strb.w 0 @0x16c22c in ctor) extend sizeof to 0x54;
    // unaccessed by downloadSaveToStr, so codegen-neutral there.
    pthread_mutex_t m_timeoutMtx;  // +0x08 (24B)
    pthread_mutex_t m_connectMtx;  // +0x20 (24B)
    pthread_mutex_t m_fileMtx;     // +0x38 (24B)
    bool m_flag50;                 // +0x50
    DownLoadFile(long timeout, long connectTime);
    ~DownLoadFile();
    static size_t write_func_buf(void *ptr, size_t size, size_t nmemb, void *userdata);
    int downloadSaveToStr(const char *url, char *out);
};

// Unbound body: stock dtor @0x0016c088 (DownLoadFile.cpp TU) has no
// row in rebrew-functions.toml yet, so rebrew test skips it
// (invalid zero-size lint / SKIP) and `rebrew test --all` would report a
// status change if promoted. Kept as a live body so a future toml
// row (owner lane) can bind it without rewriting the TU; do not
// re-add ADDRESS/SYMBOL anchors until that row exists. Same for
// the ctor @0x0016c21c below. The QString/QDebug stubs above are
// still load-bearing: downloadSaveToStr and DatetimeToString
// inline them and stay RELOC.
DownLoadFile::~DownLoadFile()
{
    qDebug() << "../source/common/DownLoadFile.cpp" << "~DownLoadFile";
    pthread_mutex_destroy(&m_timeoutMtx);
    pthread_mutex_destroy(&m_connectMtx);
    pthread_mutex_destroy(&m_fileMtx);
}

// Unbound body: see dtor note above (stock ctor @0x0016c21c, no
// toml row yet; anchors removed so lint/test stay clean).
DownLoadFile::DownLoadFile(long timeout, long connectTime)
    : m_timeout(timeout), m_connectTime(connectTime), m_flag50(false)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __func__;
    pthread_mutex_init(&m_timeoutMtx, 0);
    pthread_mutex_init(&m_connectMtx, 0);
    pthread_mutex_init(&m_fileMtx, 0);
}

// ADDRESS: FIRMWAREEXE 0x0016be24
// SYMBOL: _ZN12DownLoadFile17downloadSaveToStrEPKcPc
int DownLoadFile::downloadSaveToStr(const char *url, char *out)
{
    int ret = -1;
    CURL *curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, 10002, url);
        if (m_connectTime > 0) {
            curl_easy_setopt(curl, 78, m_connectTime);
        }
        curl_easy_setopt(curl, 64, 0);
        curl_easy_setopt(curl, 81, 0);
        curl_easy_setopt(curl, 20011, write_func_buf);
        curl_easy_setopt(curl, 10001, out);
        int res = curl_easy_perform(curl);
        if (res == 0) {
            ret = 0;
        } else {
            if (res == 27) {
                curl_global_cleanup();
                curl_global_init(3);
            }
            ret = -1;
        }
        curl_easy_cleanup(curl);
    }
    return ret;
}

// ============================================================
// OrcaMulticast::stop (orcaMulticast.cpp stock TU)
// ============================================================

// Decl-only ::Utils surface needed only by stop() below: canonical
// class is ff_batch10_utils.cpp (Utils::*, 9 anchored bodies, 7
// file-bound + 2 RELOC rows pending register; body @0x00216f0c
// isThreadExists bound in ff_batch7_controllers.cpp, -O2 no -std
// pin vs gnu++11 there). Decl-only here emits no code -- stop()
// calls it as in stock OrcaMulticast TU (0x0020ff48 precedes
// Utils 0x00216b18).
class Utils {
public:
    static std::string leftTrim(const std::string &str);
    static std::string rightTrim(const std::string &str);
    static std::string trim(const std::string &str);
    static std::string toUpper(const std::string &str);
    static std::string toLower(const std::string &str);
    static std::string combine(const std::string &dir, const std::string &name);
    static bool startWith(const std::string &str, const std::string &prefix, bool ignoreCase);
    static bool endWith(const std::string &str, const std::string &suffix, bool ignoreCase);
    static bool isThreadExists(unsigned long tid);
    static std::vector<std::string> split(const std::string &str);
};

class OrcaMulticast {
public:
    // ConnectStatus enumerator names are not in qt_meta strings / nm
    // output (ff_batch7_net.cpp), so the empty enum is kept.
    enum ConnectStatus {};
    // Canonical typed head per ff_batch7_net.cpp /
    // ff_batch9_dtors_extra.cpp OrcaMulticast (ctor/dtor @0x2100xx:
    // m_mutex dtor at +0x24 @0x20ffea, string dtors at
    // +0x00/+0x04/+0x08/+0x0c; joinMulticast @0x210398 uses s3,
    // leaveMulticast @0x2102a8 compares s1/s2; eight u16 sockopt
    // words +0x10..+0x1f from ctor strh @0x210ddc..0x210e00).
    // This TU defines only stop() (touches +0x3c..+0x4c only), so
    // typing the head here is codegen-neutral for this TU.
    std::string m_printerName;      // +0x00 (4B std::string, ARM32)
    std::string s1;                 // +0x04
    std::string s2;                 // +0x08
    std::string s3;                 // +0x0c
    uint16_t u16_0x10;              // +0x10
    uint16_t u16_0x12;              // +0x12
    uint16_t u16_0x14;              // +0x14
    uint16_t u16_0x16;              // +0x16
    uint16_t u16_0x18;              // +0x18
    uint16_t u16_0x1a;              // +0x1a
    uint16_t u16_0x1c;              // +0x1c
    uint16_t u16_0x1e;              // +0x1e
    uint8_t m_connectMode;          // +0x20 (getConnectMode ldrb @0x20fe64)
    uint8_t m_bindStatus;           // +0x21 (getBindStatus ldrb @0x20fe84; setBindStatusEh strb.w raw @0x210266, no bool normalization)
    uint8_t m_pad1[2];              // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex;   // +0x24 (24B canonical; mutable per ff_batch7_net.cpp const accessors)
    pthread_t m_tid; // +0x3c
    int m_fd1;       // +0x40
    int m_fd2;       // +0x44
    int m_fd3;       // +0x48
    int m_fd4;       // +0x4c
    ConnectStatus m_status; // +0x50 (status() ldr @0x20fed4)

    int stop();
};

// ADDRESS: FIRMWAREEXE 0x0020ff48
// SYMBOL: _ZN13OrcaMulticast4stopEv
int OrcaMulticast::stop()
{
    if (Utils::isThreadExists(m_tid)) {
        pthread_cancel(m_tid);
        pthread_join(m_tid, 0);
        m_tid = 0;
    }
    if (m_fd1 > 0) {
        shutdown(m_fd1, SHUT_RDWR);
        close(m_fd1);
        m_fd1 = 0;
    }
    if (m_fd2 > 0) {
        shutdown(m_fd2, SHUT_RDWR);
        close(m_fd2);
        m_fd2 = 0;
    }
    if (m_fd3 > 0) {
        shutdown(m_fd3, SHUT_RDWR);
        close(m_fd3);
        m_fd3 = 0;
    }
    if (m_fd4 > 0) {
        shutdown(m_fd4, SHUT_RDWR);
        close(m_fd4);
        m_fd4 = 0;
    }
    qDebug("multicast stop");
    return 0;
}

// ============================================================
// CameraFacade::~CameraFacade (CameraFacade.cpp stock TU)
// ============================================================

// No CameraBase symbol exists in firmwareExe .symtab (0 hits)
// and no CameraControl _ZTV/_ZTI is emitted here (stub-only
// type, no key function): retyping m_control as the real
// QObject-derived CameraControl (_ZTI13CameraControl @0x3e5dd4
// base _ZTI7QObject, _ZTV13CameraControl @0x3e5de0 words2-4
// meta trio, word5 D1 @0x22fcc0, word6 D0 @0x22fe94) made this
// TU emit a second D0 clone after D1 (156B rebuilt vs 100B
// stock, SIZE_MISMATCH verified) -- the v0/v1/v2 filler below
// is codegen-only: it puts the deleting-dtor slot at vptr+0x10,
// matching stock delete @0x231556 ldr [r3,#16] (D0 word6).
class CameraBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual ~CameraBase() throw(); // D0 at +0x10
};

class CameraFacade : public QObject {
public:
    // Canonical names per ff_batch8_singletons.cpp / camera_ui.cpp
    // (ctor _ZN12CameraFacadeC1Ev @0x230e60: Mutex ctors at
    // +0x08/+0x20/+0x38/+0x50/+0x68/+0x80, strb 0,[+0x98] under
    // +0x68 mutex, new CameraControl -> [+0x9c]; D1 @0x23153c
    // destroys the six Mutexes in reverse and deletes +0x9c via
    // vtable +0x10 -- same body below, renamed fields only).
    // QObject::d_ptr is the base member at +0x04 (see stub above);
    // first derived member m_mutex0 at +0x08 (camera_ui.cpp canonical
    // name; +0x08/+0x50 have no locker naming them, same m_mutex0/
    // m_mutex3 spellings there -- renamed from pad_mtx0/pad_mtx3).
    // _ZN12CameraFacade16staticMetaObjectE @0x3e5e20 (16B .rodata,
    // {super QObject @0x6a14b8 (.bss),
    // qt_meta_stringdata_CameraFacade @0x3e5e30 (74B),
    // qt_meta_data_CameraFacade @0x3e5e7c (100B);
    // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38 (8B)};
    // include/classes/CameraFacade.h).
    // Declared-only here: no tr()/metaObject use in this TU.
    static const QMetaObject staticMetaObject;
    // _ZN12CameraFacade25staticMetaObjectExtraDataE @0x3e5f38
    // (8B OBJECT GLOBAL HIDDEN .rodata sec15: [0,
    // qt_static_metacall @0x2715f4 (symtab VA 0x2715f5 Thumb-tagged)]; SMO word3 points here).
    // Real Qt4 type QMetaObjectExtraData {objects*,static_metacall}
    // (qobjectdefs.h, 8B ARM32; moc03/machine_info.cpp precedent).
    // Declared-only here, same as staticMetaObject above.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    ffsdk::Mutex m_mutex0;          // +0x08 (unnamed Mutex slot; camera_ui.cpp)
    ffsdk::Mutex m_openMutex;       // +0x20 (camera_ui.cpp; locks +0x98 byte)
    ffsdk::Mutex m_shotMutex;       // +0x38 (ff_batch8_singletons.cpp: doShotPicture MutexLocker @0x231f1e)
    ffsdk::Mutex m_mutex3;          // +0x50 (unnamed Mutex slot; camera_ui.cpp)
    ffsdk::Mutex m_runningMutex;    // +0x68 (camera_ui.cpp)
    ffsdk::Mutex m_shotThreadMutex; // +0x80 (ff_batch8_singletons.cpp: startShotPictureThread MutexLocker @0x231a0e)
    bool m_cameraRunning;           // +0x98 (ctor strb 0 under m_runningMutex)
    uint8_t pad_99[0x02];           // +0x99..+0x9a
    bool m_shotThreadStarted;       // +0x9b (ff_batch8_singletons.cpp: startShotPictureThread flag @0x231a18)
    CameraBase *m_control;          // +0x9c (new CameraControl; CameraBase* view here, see above)

    void closeCamera() throw();
    virtual ~CameraFacade();
};

// ADDRESS: FIRMWAREEXE 0x0023153c
// SYMBOL: _ZN12CameraFacadeD1Ev
CameraFacade::~CameraFacade()
{
    if (m_control) {
        closeCamera();
        delete m_control;
        m_control = 0;
    }
}


// ============================================================
// GuiderWifi::hideOneLableDialog (guiderWifi.cpp stock TU)
// ============================================================

// firmwareExe .symtab: _ZN15WaitMovieDialog19instWaitMovieDialogE
// @0x6a1dfc, OBJECT GLOBAL sec26 (.bss), size 4 (4B pointer slot,
// same shape as _ZN10GuiderWifi14instGuiderWifiE @0x6a24e4 /
// _ZN12ShowFileList16instShowFileListE @0x6a18f8, all 4B .bss).
// _ZTI15WaitMovieDialog @0x3d8a4c (12B, .rodata) base
// _ZTI7QDialog @0x6a17f0; _ZTV15WaitMovieDialog @0x3d8a58 (264B)
// word5 D1 @0xd2130. No g_oneLableDialog
// symbol exists (see ff_batch7_ui2.cpp NetworkWifi::closeOneLabelDialog
// @0xdc678 and ff_batch11_dialogs.cpp GuiderWifi::openOneLabelDialog
// @0x00237754, both load 0x6a1dfc). Declared via WaitMovieDialog below
// so the reference emits the same anchor as the sibling TUs.
class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
};

// _ZTI10GuiderWifi @0x3e6928 (12B) base word +8 = 0x6a17f0 =
// _ZTI7QDialog (cf. ff_batch11_dialogs.cpp). Ui field names are the
// Ui_GuiderWifi::setupUi @0x23e188 objectNames at those offsets:
// +0x00 "heatWidget", +0x14 "widgetPage" (stores at +0/+0x14 in
// setupUi; hideOneLableDialog toggles ui+0x14, always shows ui+0x00).
// +0x74 is the remaining-item count written by getShowList @0x239b0a
// (str r7,[r4,#116] where r7 = listSize - page*pageSize, pageSize at
// +0x70 ctor-stored 7 @0x23a310; cf. printer_dialogs.cpp GuiderWifi
// m_pageIndex +0x6c). hideOneLableDialog @0x23c836 compares it to 6:
// widgetPage hidden when the tail page holds <= 6 entries.
// Kept non-derived here for the same vtable-level reason as
// ShowFileList above (hideOneLableDialog regresses NEAR_MATCHING).
// WifiInfo/Wifi below are canonical WIFINAMESPACE layouts
// (ff_batch11_print_wifi.cpp): WifiInfo 0x24B at +0x3c, Wifi* +0x64.
namespace WIFINAMESPACE {
enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };
class WifiInfo {
public:
    QString m_ssid;
    QString m_password;
    QString m_identity;
    eap_method m_eapMethod;
    eap_phase_authentication m_eapPhase2;
    WifiLockFlag m_locked;
    WifiSignalLevel m_signalLevel;
    WI_FI_key_mgmt m_wifiMgmt;
    QString m_connect;
};
// Canonical wifi_ap_t (include/classes/GuiderWifi.h, verified
// against parseScanResults @0xd4a6c / dtor @0xdb7c8 / scalar copies
// @0xd4e20/@0xd4e22): ssid(string)@+0x00, signalStrength(int)@+0x04
// percent clamped @0xd4eb2, frequency(int)@+0x08, s_1(string)@+0x0c,
// auth(string)@+0x10 (" auth:" @0x3aaebc); sizeof 0x14. Dtor destroys
// strings at +0/+12/+16 only (ldr [r5,#0]/[r5,#12]/[r0,#16]), so
// +0x04/+0x08 are scalars, not an 8B pad/strings (prior pad_04/s_2
// spelling hid them). Element type of GuiderWifi::m_apList
// (std::list<wifi_ap_t>, 8B) below; scan() ABI per printer_dialogs.cpp.
// Same size/offsets as the pad spelling, so list-node codegen here
// (hideOneLableDialog touches no wifi_ap_t member) is unchanged.
struct wifi_ap_t {
    std::string ssid;        // +0x00
    int signalStrength;      // +0x04 (percent 0..100)
    int frequency;           // +0x08
    std::string s_1;         // +0x0c
    std::string auth;        // +0x10 (sizeof = 0x14)
};
class Wifi { public: void wifiStaStart(); };
} // namespace WIFINAMESPACE
class GuiderWifi {
public:
    // _ZN10GuiderWifi16staticMetaObjectE @0x3e64c0 (16B .rodata,
    // {super _ZN7QDialog16staticMetaObjectE @0x6a14c8 (.bss),
    // qt_meta_stringdata_GuiderWifi @0x3e64d0 (555B),
    // qt_meta_data_GuiderWifi @0x3e66fc (540B): 24 methods, 1 signal;
    // _ZN10GuiderWifi25staticMetaObjectExtraDataE @0x3e6a40 (8B)};
    // _ZTI10GuiderWifi @0x3e6928 (12B) base _ZTI7QDialog @0x6a17f0;
    // include/classes/GuiderWifi.h). Declared-only (non-derived
    // here for vtable reasons below); no code emitted.
    static const QMetaObject staticMetaObject;
    // _ZN10GuiderWifi25staticMetaObjectExtraDataE @0x3e6a40
    // (8B OBJECT GLOBAL HIDDEN .rodata sec15: [0,
    // qt_static_metacall @0x271891]; SMO word3 points here).
    // Real Qt4 type QMetaObjectExtraData {objects*,static_metacall}
    // (qobjectdefs.h, 8B ARM32; moc03/machine_info.cpp precedent).
    // Declared-only here, same as staticMetaObject above.
    struct QMetaObjectExtraData {
        const QMetaObject **objects;
        void (*static_metacall)(QObject *, QMetaObject::Call, int, void **);
    };
    static const QMetaObjectExtraData staticMetaObjectExtraData;
    struct Ui {
        // Ui_GuiderWifi::setupUi @0x23e188 store+setObjectName
        // pairs (str r5,[r4,#off] after movw/movt string VA, e.g.
        // +0x00 "heatWidget" @0x3abc5c store @0x23e250, +0x14
        // "widgetPage" @0x3abe3c store @0x23e7b8, +0x34
        // "switchWifi"); was pad[4]/pad_18[7] void*.
        QWidget *heatWidget;    // +0x00 "heatWidget"
        QLabel *label_2;       // +0x04 "label_2" (QLabelC1, ff_batch10_ui_core.cpp Ui::GuiderWifi)
        QTableWidget *tableWidget;   // +0x08 "tableWidget" (QTableWidgetC1 PLT, setupUi @0x23e188)
        QLabel *chooseTip;     // +0x0c "chooseTip" (QLabelC1 @0x23e442)
        QLabel *showIp;        // +0x10 "showIp" (QLabelC1 @0x23e62a)
        QWidget *widgetPage;    // +0x14 "widgetPage"
        QToolButton *labelPage;     // +0x18 "labelPage" (QToolButtonC1 @0x23e854)
        QToolButton *up;            // +0x1c "up" (QToolButtonC1 @0x23e8fe)
        QToolButton *down;          // +0x20 "down" (QToolButtonC1 @0x23e9ac)
        QLabel *network_wifi_icon; // +0x24 "network_wifi_icon" (QLabelC1 @0x23ea7c)
        QToolButton *network_wifi;  // +0x28 "network_wifi" (QToolButtonC1 @0x23eb12)
        QLabel *title_2;       // +0x2c "title_2" (QLabelC1 @0x23ec18)
        QPushButton *drop;          // +0x30 "drop" (QPushButtonC1 @0x23ecb8)
        QToolButton *switchWifi;    // +0x34 "switchWifi" (QToolButtonC1, setEnabled target @0x237830)
    };
    uint8_t pad0[0x14];
    Ui *ui;              // +0x14
    // Canonical interior per printer_dialogs.cpp GuiderWifi (same
    // offsets; hideOneLableDialog touches only +0x74):
    // pad1a +0x18 (4B), m_apList +0x28 (std::list<wifi_ap_t>, 8B),
    // pad2 +0x30 (8B), m_connectedSsid +0x38 (QString, 4B word),
    // m_wifiInfo +0x3c (WifiInfo 0x24B -> +0x60), pad3 +0x60 (4B),
    // m_wifi +0x64 (Wifi*), m_isScanning +0x68, pad4 +0x69 (3B),
    // m_pageIndex +0x6c, m_pageSize +0x70, m_showListCount +0x74,
    // m_isConnecting +0x78 (ff_batch11_dialogs.cpp canonical).
    uint8_t pad1a[0x04];       // +0x18
    uint8_t pad1b[0x0c];       // +0x1c..+0x27 (apList head at +0x28)
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList; // +0x28 (8B -> +0x30)
    uint8_t pad2[0x08];        // +0x30
    QString m_connectedSsid;   // +0x38 (4B stub QString word)
    WIFINAMESPACE::WifiInfo m_wifiInfo; // +0x3c (0x24B -> +0x60)
    uint8_t pad3[0x04];        // +0x60
    WIFINAMESPACE::Wifi *m_wifi; // +0x64 (doInitWifi @0x237600)
    bool m_isScanning;         // +0x68 (endInitWiFiListAndShow strb @0x237820)
    uint8_t pad4[3];           // +0x69
    int m_pageIndex;           // +0x6c (printer_dialogs.cpp)
    int m_pageSize;            // +0x70 (ctor str 7 @0x23a310)
    int m_showListCount;       // +0x74 (getShowList remaining count @0x239b0a)
    bool m_isConnecting;       // +0x78 (ff_batch11_dialogs.cpp canonical)

    // Signal per qt_meta_data_GuiderWifi @0x3e66fc (methodCount 24,
    // signalCount 1, index 0; ff_batch11_dialogs.cpp/printer_dialogs.cpp).
    // Body _ZN10GuiderWifi22sig_hideOneLableDialogEv @0x271a94 (16B
    // .text) is `QMetaObject::activate(this,&staticMetaObject,0,0)`
    // in moc_ui_signals.cpp -- activate index 0 == qt_meta signal 0.
    void sig_hideOneLableDialog(); // signal, index 0
    // Remaining qt_meta slots (include/classes/GuiderWifi.h:
    // closeMovieDialog, changeUIForWIFIConnected/Failed/Connecting,
    // getInitWIFIList, itemClicked/Do/Double, on_down/on_up_pressed,
    // on_switchWifi_clicked, receiveData, closeKeyboard,
    // handleReceiveData, timerOut, connectedEapWifi, enableSwitch,
    // startSearchWifi, slot_connected, doInitWifi, on_drop_clicked)
    // are declared-only in canonical TUs (printer_dialogs.cpp);
    // not redeclared here -- this TU binds only hideOneLableDialog.
    void showList();
    void hideOneLableDialog();
};

// Offset-verified layout pins (stub-Qt bases above; offsets are the
// binary-proven canonical ones): fail compile if any evidenced
// offset drifts. Evidence: ShowFileList refreshCheckBox @0x684c4
// (m_checkBox/m_selectedList) + setupUi @0x72d24 objectNames;
// Settings showStepDetail @0x79b20 + Ui setupUi @0x834c4;
// CameraFacade ctor @0x230e60 / D1 @0x23153c (mutex ctors/dtors,
// +0x98/+0x9b strb, +0x9c new); GuiderWifi hideOneLableDialog
// @0x23c80c (+0x74 count) + setupUi @0x23e188 objectNames.
typedef char f8_assert_sfl_groupBox[(offsetof(Ui_ShowFileList, groupBox) == 0x7c) ? 1 : -1];
typedef char f8_assert_sfl_listTime[(offsetof(Ui_ShowFileList, listTime) == 0x88) ? 1 : -1];
typedef char f8_assert_sfl_usb[(offsetof(Ui_ShowFileList, usb) == 0xa8) ? 1 : -1];
typedef char f8_assert_sfl_selected[(offsetof(ShowFileList, m_selectedList) == 0x14) ? 1 : -1];
typedef char f8_assert_sfl_curPath[(offsetof(ShowFileList, m_curPath) == 0x38) ? 1 : -1];
typedef char f8_assert_sfl_ui[(offsetof(ShowFileList, ui) == 0x40) ? 1 : -1];
typedef char f8_assert_sfl_checkBox[(offsetof(ShowFileList, m_checkBox) == 0x74) ? 1 : -1];
typedef char f8_assert_sfl_sortType[(offsetof(ShowFileList, m_sortType) == 0xbc) ? 1 : -1];
typedef char f8_assert_sfl_diskPath[(offsetof(ShowFileList, m_diskPath) == 0xc0) ? 1 : -1];
typedef char f8_assert_sfl_selectMode[(offsetof(ShowFileList, m_bSelectMode) == 0xd8) ? 1 : -1];
typedef char f8_assert_set_frame[(offsetof(Settings::Ui, framePrePrint) == 0xe0) ? 1 : -1];
typedef char f8_assert_set_line[(offsetof(Settings::Ui, line) == 0xfc) ? 1 : -1];
typedef char f8_assert_set_step4[(offsetof(Settings::Ui, step4) == 0x100) ? 1 : -1];
typedef char f8_assert_set_step4tip[(offsetof(Settings::Ui, step4_tip) == 0x104) ? 1 : -1];
typedef char f8_assert_set_serial[(offsetof(Settings, m_serial) == 0x14) ? 1 : -1];
typedef char f8_assert_set_ui[(offsetof(Settings, ui) == 0x18) ? 1 : -1];
typedef char f8_assert_set_moveStep[(offsetof(Settings, m_moveStep) == 0x20) ? 1 : -1];
typedef char f8_assert_set_camStatus[(offsetof(Settings, m_cameraStatus) == 0x24) ? 1 : -1];
typedef char f8_assert_set_xPos[(offsetof(Settings, m_xPos) == 0x28) ? 1 : -1];
typedef char f8_assert_set_recommendX[(offsetof(Settings, m_recommendX) == 0x40) ? 1 : -1];
typedef char f8_assert_set_remain[(offsetof(Settings, m_remainSeconds) == 0x48) ? 1 : -1];
typedef char f8_assert_set_mesh[(offsetof(Settings, m_mesh) == 0x4c) ? 1 : -1];
typedef char f8_assert_set_meshLabels[(offsetof(Settings, m_meshLabels) == 0x178) ? 1 : -1];
typedef char f8_assert_set_level[(offsetof(Settings, m_levelChecked) == 0x1dc) ? 1 : -1];
typedef char f8_assert_set_pid[(offsetof(Settings, m_pidChecked) == 0x1de) ? 1 : -1];
typedef char f8_assert_cf_mtx0[(offsetof(CameraFacade, m_mutex0) == 0x08) ? 1 : -1];
typedef char f8_assert_cf_open[(offsetof(CameraFacade, m_openMutex) == 0x20) ? 1 : -1];
typedef char f8_assert_cf_running[(offsetof(CameraFacade, m_runningMutex) == 0x68) ? 1 : -1];
typedef char f8_assert_cf_camRunning[(offsetof(CameraFacade, m_cameraRunning) == 0x98) ? 1 : -1];
typedef char f8_assert_cf_shotStarted[(offsetof(CameraFacade, m_shotThreadStarted) == 0x9b) ? 1 : -1];
typedef char f8_assert_cf_shotMutex[(offsetof(CameraFacade, m_shotMutex) == 0x38) ? 1 : -1];
typedef char f8_assert_cf_shotThreadMutex[(offsetof(CameraFacade, m_shotThreadMutex) == 0x80) ? 1 : -1];
typedef char f8_assert_cf_control[(offsetof(CameraFacade, m_control) == 0x9c) ? 1 : -1];
typedef char f8_assert_cf_size[(sizeof(CameraFacade) == 0xa0) ? 1 : -1];
typedef char f8_assert_gw_heat[(offsetof(GuiderWifi::Ui, heatWidget) == 0x00) ? 1 : -1];
typedef char f8_assert_gw_page[(offsetof(GuiderWifi::Ui, widgetPage) == 0x14) ? 1 : -1];
typedef char f8_assert_gw_switchWifi[(offsetof(GuiderWifi::Ui, switchWifi) == 0x34) ? 1 : -1];
typedef char f8_assert_sfl_queue[(offsetof(ShowFileList, m_queue) == 0x20) ? 1 : -1];
typedef char f8_assert_gw_apList[(offsetof(GuiderWifi, m_apList) == 0x28) ? 1 : -1];
typedef char f8_assert_gw_apListSize[(sizeof(GuiderWifi::m_apList) == 0x08) ? 1 : -1];
typedef char f8_assert_wifi_ap_size[(sizeof(WIFINAMESPACE::wifi_ap_t) == 0x14) ? 1 : -1];
typedef char f8_assert_wifi_info_size[(sizeof(WIFINAMESPACE::WifiInfo) == 0x24) ? 1 : -1];
typedef char f8_assert_gw_ui[(offsetof(GuiderWifi, ui) == 0x14) ? 1 : -1];
typedef char f8_assert_gw_ssid[(offsetof(GuiderWifi, m_connectedSsid) == 0x38) ? 1 : -1];
typedef char f8_assert_gw_wifiInfo[(offsetof(GuiderWifi, m_wifiInfo) == 0x3c) ? 1 : -1];
typedef char f8_assert_gw_wifi[(offsetof(GuiderWifi, m_wifi) == 0x64) ? 1 : -1];
typedef char f8_assert_gw_pageIndex[(offsetof(GuiderWifi, m_pageIndex) == 0x6c) ? 1 : -1];
typedef char f8_assert_gw_showCount[(offsetof(GuiderWifi, m_showListCount) == 0x74) ? 1 : -1];
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char f8_assert_qmetaobject_size[(sizeof(QMetaObject) == 0x10) ? 1 : -1];
typedef char f8_assert_cf_extra_size[(sizeof(CameraFacade::QMetaObjectExtraData) == 0x08) ? 1 : -1];
typedef char f8_assert_gw_extra_size[(sizeof(GuiderWifi::QMetaObjectExtraData) == 0x08) ? 1 : -1];
typedef char f8_assert_qstring_data_size[(sizeof(QString::Data) == 20) ? 1 : -1];
#endif

// ADDRESS: FIRMWAREEXE 0x0023c80c
// SYMBOL: _ZN10GuiderWifi18hideOneLableDialogEv
void GuiderWifi::hideOneLableDialog()
{
    showList();
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    QCoreApplication::processEvents();
    if (m_showListCount <= 6) {
        ui->widgetPage->setVisible(false);
    } else {
        ui->widgetPage->setVisible(true);
    }
    ui->heatWidget->setVisible(true);
}

