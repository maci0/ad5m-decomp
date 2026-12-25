#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cctype>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <string>
#include <vector>
#include <deque>
#include <queue>
#include <memory>

// TU layout: consolidated -O2 UI core (MainWindow, MoreInfo,
// MachineInfo, buzzerPlay, GuiderWifi), class blocks in VA order:
// MainWindow 0x00044a88..0x000589b4, MoreInfo 0x0008edb4..0x000901e8,
// Print residuals 0x0012f334/0x00131960, MachineInfo 0x0019c134,
// buzzerPlay 0x001a8f30..0x001a97f8, GuiderWifi 0x00237600.
// All 30 rows: -O2 -std=gnu++11 -ffunction-sections (rebrew-functions.toml).
// The 4 MoreInfo clicked bodies below (on_send/servo/internelFan/
// external) are unanchored staged copies: no toml SIZE rows yet, so
// anchoring them SKIP-no-SIZEs and breaks per-file `rebrew test`.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only):
// `match-lib --source-dir <this TU> --cflags -O2 -std=gnu++11
// -ffunction-sections` matches 34 RELOC (16462B): the 30 FUNCTION
// rows above, 1 already-sourceless LIBRARY
// (_ZNSs4_Rep10_M_disposeERKSaIcE.part.1 @0x0003288c, 68B, note
// 'boost 1.58.0' cf. the libstdc++.a archive hits .part.2
// @0x00033054/.part.3 @0x00033184 noted 'libstdc++ (GCC 4.9.4)',
// while the duplicate-named .part.3 @0x0003d210 + .part.0
// @0x0003b17c also carry 'boost 1.58.0' -- the whole _M_dispose
// family is libstdc++ string code, toml owner to retag the boost
// notes), and 3 no-toml-row libstdc++ weak
// helpers emitted via buzzerPlay's deque<TuneId> member:
// _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EED2Ev @0x001a9898
// (40B), ...17_M_initialize_mapEj @0x001a98c0 (178B),
// _ZNSt5dequeIN10buzzerPlay6TuneIdESaIS1_EE16_M_pop_front_auxEv
// @0x001a9974 (30B), all RELOC. Recording those 3 needs the toml
// owner's `match-lib --apply` at the flags above (note
// 'libstdc++ (GCC 4.9.4)'); never --apply from this TU (would
// mis-tag the 30 FUNCTION rows LIBRARY). Toolchain-archive probe
// (`--archive libstdc++.a`, Linaro 4.9.4) matches only the 5
// already-recorded rows (170B), 0 new; libgcc.a matches 0.
// Consolidation boundary: cross-file rehome to e.g.
// mainwindow.cpp/machineinfo.cpp needs new files + toml rebind
// via `rebrew source rehome` (never hand moves), so class blocks
// stay in strict VA order in this one TU; each class block below
// carries a VA-range banner. MachineInfo decl (@592) precedes
// MainWindow bodies only because changeMainwindow @0x00058778
// constructs it (new MachineInfo @1757); its sole body stays at
// 0x0019c134. Print decl (@930) likewise precedes MainWindow via
// instPrint @1744; its bodies stay at 0x0012f334/0x00131960. Do
// not move either decl to its body block: that breaks the
// earlier use.
// MainWindow::guiderPrintResult / showCloudDownloadProgress /
// setPrinterStatus are anchored only in ff_batch8_ui_extra.cpp.
// Class ownership note: the Ui::* widget structs (namespace Ui
// @408..~890) are distinct types from the global QDialog-derived
// classes below (MachineInfo @592, Print @930, MainWindow @1124,
// MoreInfo @703/@1864, GuiderWifi @905/@2195); do not merge the
// pairs. Global decls sit in the header region (before
// MainWindow methods that use Print::instPrint @1744 and
// MachineInfo::instMachineInfo) while definitions stay in
// strict VA order at the tail; moving either half would break
// the other. Sibling fragments of these classes bound in
// main_window.cpp / ff_batch11_*.cpp / print_ui.cpp /
// flashforge_ui.cpp stay separate: rejoining needs rebinding
// file= rows via `rebrew source rehome` and the -O2 flags here
// must not merge with -O0 ffsdk TUs.

// ============================================================
// Qt & common stubs
// ============================================================

enum QtMsgType {
    QtDebugMsg = 0,
    QtWarningMsg = 1,
    QtCriticalMsg = 2
};

class QDebug {
public:
    void *stream;
    QDebug(QtMsgType t);
    ~QDebug();
    QDebug &operator<<(const char *s);
};

template <typename Enum>
class QFlags {
    int i;
public:
    inline QFlags(const QFlags &f) : i(f.i) {}
    inline QFlags(Enum f) : i(f) {}
    inline QFlags(int f = 0) : i(f) {}
};

namespace Qt {
enum CaseSensitivity {
    CaseInsensitive = 0,
    CaseSensitive = 1
};
enum AlignmentFlag {
    AlignNone = 0
};
typedef QFlags<AlignmentFlag> Alignment;
}

class QString {
public:
    // Qt 4.8.6 qstring.h Data (20B on ARM32, shared_null OBJECT
    // @0x6a1598); ref is QBasicAtomicInt there -- int + __atomic
    // builtin here keeps the ldrex/add.w/strex/teq loop with zero
    // inline asm. Default ctor/movassign inline as stock
    // (qstring.h:879,98); copy ctor/assign/dtor stay out-of-line
    // declarations (unchanged for the other bodies in this TU).
    struct Data {
        int ref;
        int alloc;
        int size;
        unsigned short *data;
        unsigned short clean : 1;
        unsigned short simpletext : 1;
        unsigned short righttoleft : 1;
        unsigned short asciiCache : 1;
        unsigned short capacity : 1;
        unsigned short reserved : 11;
        unsigned short array[1];
    };
    Data *d;
    static Data shared_null;
    static Data *fromAscii_helper(const char *str, int size = -1);
    static QString fromAscii(const char *str, int size = -1);
    inline QString(const char *ch) : d(fromAscii_helper(ch)) {}
    inline QString() : d(&shared_null)
    {
        __atomic_add_fetch(&d->ref, 1, __ATOMIC_RELAXED);
    }
    inline QString &operator=(QString &&other)
    {
        Data *tmp = d;
        d = other.d;
        other.d = tmp;
        return *this;
    }
    // Qt 4.8.6 qstring.h inline copy ctor (ldrex/add.w/strex/teq
    // refcount loop inlined at call sites, e.g. on_send_clicked
    // @0x8df14; the const char* operator+ path stays PLT-copy).
    inline QString(const QString &other) : d(other.d)
    {
        __atomic_add_fetch(&d->ref, 1, __ATOMIC_RELAXED);
    }
    ~QString();
    QString &operator=(const QString &other);
    QString &append(const QString &s);
    static QString number(int n, int base = 10);
    inline QString &operator+=(const QString &s) { return append(s); }
    int indexOf(const QString &s, int from = 0, Qt::CaseSensitivity cs = Qt::CaseSensitive) const;
    inline bool contains(const QString &s, Qt::CaseSensitivity cs = Qt::CaseSensitive) const {
        return indexOf(s, 0, cs) != -1;
    }
};

inline const QString operator+(const char *s1, const QString &s2)
{
    QString t(QString::fromAscii(s1));
    t += s2;
    return t;
}

// Stock weak _ZplRK7QStringS1_ @0x5dd18 (Qt 4.8.6 qstring.h inline
// free operator+: copy s1, append s2; copy loop inlines at sites).
inline const QString operator+(const QString &s1, const QString &s2)
{
    QString t(s1);
    t += s2;
    return t;
}

class QPoint {
public:
    int xp;
    int yp;
    QPoint(int xpos, int ypos) : xp(xpos), yp(ypos) {}
};

// Qt 4.8.6 QMetaObject is 16B (superdata/stringdata/data/extradata);
// stock _ZN<cls>16staticMetaObjectE symbols are size 16 in .rodata.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    // Full Qt 4.8.6 QMetaObject::Call (qobjectdefs.h, 10 values,
    // CreateInstance=9; cf. ff_batch9_moc12.cpp canonical stub).
    // Mangling carries only the enum name, so this is codegen-neutral.
    enum Call { InvokeMetaMethod = 0, ReadProperty = 1, WriteProperty = 2,
                ResetProperty = 3, QueryPropertyDesignable = 4,
                QueryPropertyScriptable = 5, QueryPropertyStored = 6,
                QueryPropertyEditable = 7, QueryPropertyUser = 8,
                CreateInstance = 9 };
    QString tr(const char *s, const char *c) const;
};

class QEventLoop {
public:
    enum ProcessEventsFlag {
        AllEvents = 0x00
    };
    typedef QFlags<ProcessEventsFlag> ProcessEventsFlags;
};

class QCoreApplication {
public:
    static void processEvents(QEventLoop::ProcessEventsFlags flags = QEventLoop::AllEvents);
};

class QObject {
public:
    // Stock Qt 4.8.6 vtable order (verified in _ZTV12WeightAdjust
    // 264B/.rodata sec15, _ZTV8Language 264B, _ZTV14SelectFilament
    // 264B): slots 0/1/2 = metaObject/qt_metacast/qt_metacall,
    // slots 3/4 = D1/D0. Declaring only ~QObject put D1/D0 at
    // slots 0/1 here, shifting every inherited virtual (incl.
    // QWidget::setVisible) by -3 slots vs stock. metacall/
    // metacast are declared non-virtual on QDialog/QMainWindow
    // below (never defined/called in this TU), so stock slots
    // 0-2 are inherited unchanged; the 8 QWidget fillers below
    // (stock slots 5..12: event..devType, cf. camera_ui.cpp/
    // ff_batch7_app.cpp canonical QObject decls) then put
    // setVisible at stock slot 13 (+0x34, `ldr r3,[r3,#52]`).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    void *d_ptr;
    QObject(QObject *parent = 0);
    virtual ~QObject();
};

class QThread : public QObject {
public:
    void start();
};

class QMutex {
public:
    // Qt 4.8.6 qmutex.h: QMutexData *d (4B on ARM32); same stub
    // shape as ff_batch8_settings_ui.cpp. Value members
    // Settings::m_cameraMutex / Print::m_mutex below are real
    // QMutex in canonical headers (Settings.h/Print.h); the
    // former uint8_t[4] slots were layout-identical but typed
    // opaque. No body in this TU calls them, so codegen is
    // unchanged.
    void *d;
    void lock();
    void unlock();
};

class QTimer : public QObject {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

struct QWidgetData {
    uint32_t winid;
    uint32_t widget_attributes;
};

class QWidget : public QObject {
public:
    uint8_t qwidget_pad[0x08];
    QWidgetData *data; // +0x10, total QWidget size 0x14
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void setVisible(bool visible); // +0x34 (slot 13)
    inline void show() { setVisible(true); }
    inline void hide() { setVisible(false); }
    inline bool isEnabled() const { return !(data->widget_attributes & 1); }
    void move(const QPoint &p);
    inline void move(int x, int y) { move(QPoint(x, y)); }
    void setEnabled(bool enabled);
    void setStyleSheet(const QString &styleSheet);
    void update();
    void repaint();
    bool close();
};

class QTextEdit : public QWidget {
public:
    void append(const QString &text);
};

class QLineEdit : public QWidget {
public:
    QString text() const;
};

// Stock _ZTI bases (firmwareExe .symtab): dialog classes below
// derive QDialog (_ZTI7QDialog @0x6a17f0, 12B, sec26 .bss copy-reloc
// from libQtGui) and MainWindow derives QMainWindow
// (_ZTI11QMainWindow @0x6a12f8, 12B, sec26 .bss copy-reloc); the
// per-class _ZTI<cls> objects themselves are sec15 .rodata (12B,
// __si_class_type_info vptr @0x6a1508). Verified per-class ZTI base
// words in .rodata (Print/MachineInfo/MoreInfo/GuiderPrintState/
// WaitMovieDialog/ConfirmDialog/ShowFileList/Settings/Filament/Home/
// GuiderWifi/CloudDownLoadProgress/AutoCloseDialog all base
// 0x6a17f0=_ZTI7QDialog, MainWindow base 0x6a12f8=_ZTI11QMainWindow).
// QDialog/QMainWindow add no data members here, so member offsets
// below (QWidget size 0x14 + pads) are unchanged.
class QDialog : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QMainWindow : public QWidget {
public:
    void *qt_metacast(const char *_clname);
    int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
};

class QAbstractButton : public QWidget {
public:
    void setText(const QString &text);
};

class QMovie : public QObject {
public:
    enum MovieState {
        NotRunning = 0,
        Paused = 1,
        Running = 2
    };
    void setFileName(const QString &fileName);
    MovieState state() const;
    void start();
    void stop();
};

class QLabel : public QWidget {
public:
    void setText(const QString &text);
    void setMovie(QMovie *movie);
};

// Minimal QPushButton stub (no data members):
// Ui::MainWindow drop (+0x44)/pushButton (+0x7c)/memInfo (+0x80) are
// QPushButton in stock Ui_MainWindow::setupUi @0x5e304 (QPushButton
// ctor PLT 0x322c8 -> GOT 0x69ff7c); the language btn* (+0x10..+0x40),
// btnNext08 (+0x08), top_* (+0x60..+0x74), paValue (+0x78) and
// home..info (+0x88..+0x9c) are QToolButton (ctor PLT 0x2efc8 -> GOT
// 0x69eecc _ZN11QToolButtonC1EP7QWidget, verified per-offset in
// setupUi). This TU only calls setText/setStyleSheet/setVisible/
// isEnabled on them (all QWidget/QAbstractButton methods).
class QPushButton : public QAbstractButton {
public:
    // setText is QAbstractButton::setText.
};

class QLayout : public QObject {
public:
    void update();
};

class QStackedWidget : public QWidget {};

// Pointer-only stubs for canonical Ui::* slot types below
// (ff_batch11_moreinfo.cpp / print_ui.cpp ctor PLT types); never
// instantiated in this TU, so no vtable/codegen is emitted.
class QTabWidget : public QWidget {};
class QTableWidget : public QWidget {};
class QGroupBox : public QWidget {};
class QToolButton : public QWidget {};
class QProgressBar : public QWidget {};
class QFrame : public QWidget {};

class QGridLayout : public QLayout {
public:
    void addWidget(QWidget *w, int row, int column, Qt::Alignment alignment = 0);
};

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
    void lock();
    void unlock();
};
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
};
}

class Config {
public:
    bool getCheckAppFrist();
    void setGuideStatus(bool status);
    void setInternalFilter(bool enabled);
    void setExternalFilter(bool enabled);
    bool getAutoCalibratonEveryPrint();
};

class GetConfigFile {
public:
    // Stock singleton _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8,
    // .bss sec26, 4B OBJECT; ctor @0xf8358 stores Config* at +0,
    // configFile() @0xf8374 loads [this+0] (cf. ff_batch9_config_str.cpp).
    Config *m_cfg; // +0x00
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

// Canonical FanRunInfo (main_window.cpp / ff_batch7_extra.cpp /
// ff_batch10_o0_sdk_o2.cpp): getFanInfo() @0x184b70 returns this
// (FanRunInfo*, MutexLocker(this+12) then mov r0,r4), so there is no
// separate FanInfoData type in .symtab. 12 bools +0x00..+0x0b, then
// ffsdk::Mutex m_mutex +0x0c (24B), sizeof 0x24. ctor/initFanInfo
// clear +0,+1,+2,+3,+5,+6,+7,+8,+9,+11, leaving +4/+10 settable.
class FanRunInfo {
public:
    bool b0;         // +0x00
    bool b1;         // +0x01
    bool chamberFan; // +0x02 (b2; ff_batch10_o0_sdk_o2/flashforge_ui getFanInfo()->chamberFan)
    bool b3;         // +0x03
    bool light;      // +0x04 (b4; ff_batch10_net_cloud getFanInfo()->light; was ledOn)
    bool b5;         // +0x05 loop-fan state (serial_object.cpp open/closeLoopFan via getFanInfo())
    bool b6;         // +0x06
    bool b7;         // +0x07
    bool b8;         // +0x08
    bool b9;         // +0x09
    bool tvocFanOn;  // +0x0a
    bool b11;        // +0x0b
    ffsdk::Mutex m_mutex; // +0x0c (24B; sizeof == 0x24)
    FanRunInfo();
    ~FanRunInfo();
    void initFanInfo();
    FanRunInfo *getFanInfo();
};

// Stock singleton storage is ffsdk::Singleton<FanRunInfo> (no
// _ZN10FanRunInfo7m_mutexE/10m_instanceE in .symtab): m_mutex 24B
// @0x6a189c, m_instance 4B @0x6a18b4, instance() @0xcc92c (symtab VA;
// @0xcc92d is its thumb bit-set form). main_window.cpp
// initFanRunInfo calls Singleton<FanRunInfo>::instance()->initFanInfo().
namespace ffsdk {
template <typename T>
class Singleton {
public:
    static T *instance() {
        if (!m_instance) {
            MutexLocker locker(&m_mutex);
            if (!m_instance) {
                m_instance.reset(new T());
            }
        }
        return m_instance.get();
    }

    static Mutex m_mutex;
    static std::unique_ptr<T> m_instance;
};
} // namespace ffsdk

namespace WIFINAMESPACE {
class Wifi;
}

class ServerListener;
class UpdateManager;

// Pointer-only (main_window.cpp canonical spelling; unaccessed here).
class HotPlug : public QObject {
public:
    HotPlug(QObject *parent = 0);
    void start();
};

class PolarClient : public QObject { // PolarClient.h (_ZTI11PolarClient base QObject)
public:
    void setPolarPrinterJobId(std::string jobId);
    void sendPauseStatus();
    void sendIdleStatus();
    void getCurrentDownloadProgress(int &progress);
};

// Canonical dialog layouts (sibling TUs cited per class; stub
// QDialog base here ends at +0x14, matching real Qt, so ui/member
// offsets below are absolute). Former single-blob pads split 1:1
// into the evidenced named slots at identical sizeof (allocation
// sizes in new-expressions below unchanged); no body in this TU
// accesses these members except via the singleton pointers.
// Canonical ::UiWaitMovieDialog (WaitMovieDialog.h /
// ff_batch11_moreinfo.cpp: widget@+0x00, label@+0x04, showMessage@+0x08;
// ctor-inlined setupUi @0xd2320, setLabelText @0xd2128 ldr [ui,#8]).
// Forward-declared only here (ui never dereferenced in this TU);
// the Ui::WaitMovieDialog spelling formerly used here has no
// binary evidence (no Ui_*::setupUi symbol for this class).
struct UiWaitMovieDialog;
namespace Ui {
class GuiderPrintState;
class ConfirmDialog;
class ShowFileList;
class Settings;
class Filament;
class Home;
class AutoCloseDialog;
}

class GuiderPrintState : public QDialog {
public:
    // ui +0x14 per ff_batch7_ui.cpp (UiGuiderPrintState* ui,
    // setLabelText loads [this,#20]) / ff_batch7_ui2.cpp
    // (Ui::GuiderPrintState* ui); sizeof 0x18.
    Ui::GuiderPrintState *ui; // +0x14
    GuiderPrintState(QWidget *parent, bool flag);
    void setLabelText(QString text);
    static GuiderPrintState *instGuiderPrintState;
};

class WaitMovieDialog : public QDialog {
public:
    // Canonical tail per ff_batch11_moreinfo.cpp/settings_ui.cpp
    // (ctor @0xd2320: ui str [r4,#0x14], m_movie [r4,#0x18],
    // m_msg [r4,#0x1c], six strb-0 bools +0x20..+0x25, sizeof 0x28).
    // Bools stay field_0xNN: ctor zero-stores only, no name evidenced.
    UiWaitMovieDialog *ui; // +0x14 (WaitMovieDialog.h canonical)
    QMovie *m_movie;         // +0x18
    QString m_msg;           // +0x1c (4B stub slot)
    bool field_0x20;         // +0x20
    bool field_0x21;         // +0x21
    bool field_0x22;         // +0x22
    bool field_0x23;         // +0x23
    bool field_0x24;         // +0x24
    bool field_0x25;         // +0x25
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    static WaitMovieDialog *instWaitMovieDialog;
};

// Canonical spelling per ConfirmDialog.h/ff_batch11_dialogs.cpp
// (Icon_Type_0/1/2; ctor _ZN13ConfirmDialogC1E9Icon_Type...
// @0xd06ac mangles the unscoped enum name). Values unchanged;
// enumerator names only (ICON_TYPE_* uses below renamed 1:1).
enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    // ui +0x14, sizeof 0x18 per ff_batch7_ui2.cpp/ff_batch11_dialogs.cpp
    // (ctor @0xd06ac new Ui str [r4,#20]).
    Ui::ConfirmDialog *ui; // +0x14
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString text);
    static ConfirmDialog *instConfirmDialog;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

enum ShowFilesFromWhere {
    SHOW_FILES_LOCAL = 1
};

class ShowFileList : public QDialog {
public:
    // Canonical layout per ff_batch11_print_wifi.cpp (offsets
    // absolute, base +0x14); QList/vector heads are pointer-sized
    // stubs here (ff_batch8_settings_ui.cpp spelling, 12B vector
    // slot), QCheckBox* array is QWidget* (pointer-sized, no
    // QCheckBox stub in this TU). sizeof 0xdc unchanged.
    void *m_selectedList;        // +0x14 (QList<QString> 4B header)
    uint8_t pad_18[8];           // +0x18
    void *m_queue;               // +0x20 (vector stub ptr of 12B)
    uint8_t pad_24[8];           // +0x24..+0x2b
    ShowFilesFromWhere m_fromWhere; // +0x2c (ctor arg store)
    uint8_t pad_30[2];           // +0x30
    bool m_bSubDir;              // +0x32
    bool m_bPreBuildCopy;        // +0x33
    uint8_t pad_34[4];           // +0x34
    QString m_curPath;           // +0x38
    uint8_t pad_3c[4];           // +0x3c
    Ui::ShowFileList *ui;        // +0x40
    QPushButton *m_clickBtns[6]; // +0x44
    QWidget *m_bgFrames[6];      // +0x5c
    QWidget *m_checkBox[6];      // +0x74 (canonical QCheckBox*[6])
    uint8_t pad_8c[0xbc - 0x8c]; // +0x8c
    int m_sortType;              // +0xbc
    QString m_diskPath;          // +0xc0
    uint8_t pad_c4[0xd8 - 0xc4]; // +0xc4
    bool m_bSelectMode;          // +0xd8 (sizeof = 0xdc)
    ShowFileList(ShowFilesFromWhere where, QWidget *parent = 0);
    static ShowFileList *instShowFileList;
};

class SerialObject;

class Settings : public QDialog {
public:
    // Canonical layout per settings_ui.cpp/ff_batch11_kb_temp.cpp
    // (m_serial/ui +0x14/+0x18, m_moveStep +0x20, camera bools
    // +0x24/+0x25, pos/limit/recommend floats, m_mesh[25],
    // m_meshLabels[25], checked bools, m_calibrating +0x1e8,
    // m_cameraWidgetInited +0x1f0; ctor _Znwj 504 @0x80924,
    // QMutex ctor at +0x1f4 @0x80934). sizeof 0x1f8 unchanged.
    SerialObject *m_serial;    // +0x14
    Ui::Settings *ui;          // +0x18
    QTimer *m_timer;           // +0x1c (Settings.h canonical: ctor new(24)
                               // @0x80d5e, QTimerC1 @0x80d68, str [r4,#28]
                               // @0x80d6c, timeout->doRemainTime; unaccessed
                               // in this TU, pointer-sized pad slot)
    int m_moveStep;            // +0x20
    bool m_cameraStatus;       // +0x24
    bool m_cameraVideoStatus;  // +0x25
    uint8_t pad_26[2];         // +0x26
    float m_xPos;              // +0x28
    float m_yPos;              // +0x2c
    float m_zPos;              // +0x30
    float m_xLimit;            // +0x34
    float m_yLimit;            // +0x38
    float m_zLimit;            // +0x3c
    float m_recommendX;        // +0x40
    float m_recommendY;        // +0x44
    int m_remainSeconds;       // +0x48
    struct MeshPoint { float x; float y; float z; };
    MeshPoint m_mesh[25];      // +0x4c (12B each -> +0x178)
    QLabel *m_meshLabels[25];  // +0x178 (-> +0x1dc)
    bool m_levelChecked;       // +0x1dc
    bool m_vitrationChecked;   // +0x1dd (stock spelling)
    bool m_pidChecked;         // +0x1de
    uint8_t pad_1df[0x1e8 - 0x1df]; // +0x1df
    bool m_calibrating;        // +0x1e8
    uint8_t pad_1e9[0x1f0 - 0x1e9]; // +0x1e9
    bool m_cameraWidgetInited; // +0x1f0
    bool m_isCameraInit;       // +0x1f1
    bool m_cameraOpenRequested; // +0x1f2
    uint8_t pad_1f3;           // +0x1f3 align to m_cameraMutex
    QMutex m_cameraMutex;      // +0x1f4 QMutex (Settings.h canonical;
                               // 4B d-pointer on ARM32)
    Settings(QWidget *parent = 0);
    void appDoCircleFanControl(std::string inner, std::string outer);
    void appDoCalibration(std::string a, std::string b);
    static Settings *instSettings;
};

class Filament : public QDialog {
public:
    // ui +0x14 (Ui_Filament::setupUi @0x8c3bc) + m_operationFilament
    // +0x18 (setOperationFilament strb [this,#0x18] @0x8b490,
    // flashforge_ui.cpp/ff_batch9_moc02.cpp note); sizeof 0x1c.
    Ui::Filament *ui;          // +0x14
    bool m_operationFilament;  // +0x18
    Filament(QWidget *parent = 0);
    static Filament *instFilament;
};

// SetTempType per ff_batch8_settings_ui.cpp (Home::on_extruderL/
// on_platform stores; only these two enumerators evidenced in-tree).
enum SetTempType {
    TEMP_EXTRUDER_L = 2,
    TEMP_PLATFORM = 3
};

class Home : public QDialog {
public:
    // ui +0x14 per ff_batch11_dialogs.cpp/ff_batch11_mainwindow.cpp
    // (Ui::Home* ui; sizeof 0x28 allocation); m_serial +0x18 (ctor
    // getInstance store @0x648a4, Home.h/ff_batch9_moc17.cpp),
    // m_tempType +0x1c per ff_batch8_settings_ui.cpp
    // (on_extruderL/on_platform stores), m_movie +0x20 (ctor
    // new+QMovie store @0x648e6, Home.h). +0x24/+0x25 per Home.h
    // canonical: TVOC orange/green shown flags (entry ldrb +0x24
    // @0x6171e gates green branch; orange sets +0x24=1/+0x25=0
    // @0x61ade/@0x61ae6, green sets +0x25=1/+0x24=0 @0x61cfc/@0x61d04;
    // same gif pair as Print m_tvocOrangeShown/m_tvocGreenShown).
    Ui::Home *ui;    // +0x14
    SerialObject *m_serial; // +0x18
    SetTempType m_tempType; // +0x1c
    QMovie *m_movie;        // +0x20
    bool m_tvocOrangeShown; // +0x24 (Home.h canonical)
    bool m_tvocGreenShown;  // +0x25 (Home.h canonical)
    uint8_t pad_26[0x28 - 0x26]; // +0x26..+0x27 (sizeof = 0x28)
    Home(QWidget *parent = 0);
    static Home *instHome;
};

// Size pins: former pad totals preserved exactly (see per-class
// comments); fail compile if any evidenced offset drifts.
// ILP32-only: LP64 hosts widen pointers and shift offsets (cf.
// pmic-data.h / language_filament_ui.cpp guards).
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char f10_assert_sizeof_guiderprintstate[(sizeof(GuiderPrintState) == 0x18) ? 1 : -1];
typedef char f10_assert_sizeof_waitmovie[(sizeof(WaitMovieDialog) == 0x28) ? 1 : -1];
typedef char f10_assert_sizeof_confirm[(sizeof(ConfirmDialog) == 0x18) ? 1 : -1];
typedef char f10_assert_sizeof_showfilelist[(sizeof(ShowFileList) == 0xdc) ? 1 : -1];
typedef char f10_assert_sizeof_settings[(sizeof(Settings) == 0x1f8) ? 1 : -1];
typedef char f10_assert_sizeof_filament[(sizeof(Filament) == 0x1c) ? 1 : -1];
typedef char f10_assert_sizeof_home[(sizeof(Home) == 0x28) ? 1 : -1];
#endif

namespace Ui {
class MachineInfo;
}

class MachineInfo : public QDialog {
public:
    Ui::MachineInfo *ui;   // +0x14
    SerialObject *m_serial; // +0x18 (ff_batch11_moreinfo.cpp MachineInfo; ctor @0x19ff0c getInstance store)
    QTimer *m_backTimer;   // +0x1c (ff_batch11_moreinfo.cpp m_backTimer; on_back start/stop)
    MachineInfo(QWidget *parent = 0);
    static MachineInfo *instMachineInfo;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void initWidget();
    void doTranslationLabel();
};

enum APIType {
    API_TYPE_0 = 0
};

class SerialObject : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType api, bool b1, bool b2);
    void openInternalLoopFan();
    void openExternalLoopFan();
    void closeLoopFan();
    int getBedRealTemp(); // SerialObject.h canonical (symtab @0xb5cc0, int)
    void setPlatformHeat(int temp);
    void checkLevelPinStatus(); // void (SerialObject.h: bool spelling phantom)
    QString cmdBedCalibration();
    void homeManager(bool x, bool y, bool z);
};

enum MainWidget {
    MAIN_WIDGET_HOME = 0,
    MAIN_WIDGET_BUILD = 1,
    MAIN_WIDGET_SETTINGS = 2,
    MAIN_WIDGET_FILAMENT = 3,
    MAIN_WIDGET_CALIBRATION = 4,
    MAIN_WIDGET_INFO = 5
};

struct CameraOpArg {
    class MainWindow *mw;
    bool isOpen; // matches defining TU ff_batch7_extra.cpp cameraOpThread (a->isOpen)
};
// _Z14cameraOpThreadPv @0x524ac, .text, 78B (ff_batch7_extra.cpp);
// declared only, never called in this TU.
extern void *cameraOpThread(void *arg);

namespace Ui {
class MainWindow {
public:
    // Canonical Ui::MainWindow (Ui_MainWindow::setupUi @0x5e304:
    // setObjectName at each str [r4,#off]; retranslateUi @0x5dd6c:
    // ldr [r5,#off] + setText). Renamed: w_00->centralWidget (+0x00),
    // w04->guiderWidget (+0x04), w_08->btnNext08 (+0x08, QToolButton),
    // w_0c->languageWidget (+0x0c), btnSkip44->drop (+0x44,
    // QPushButton ctor, objectName "drop", text "Skip"),
    // label48->selectLan (+0x48, QLabel ctor, "Select the language"),
    // w4c->mainWidget (+0x4c), w_50->gridLayoutWidget (+0x50),
    // w58->widgetbar (+0x58), stacked5c->printerName (+0x5c, QLabel;
    // no QStackedWidget ctor in setupUi), pad_60->top_wifi/top_bed/
    // top_R/top_usb/top_cloud/top_camera (+0x60..+0x74, QToolButton),
    // labelIp->paValue (+0x78, QToolButton), labelRetry->pushButton (+0x7c, QPushButton),
    // labelMem->memInfo (+0x80, QPushButton), w84->widgetBtn (+0x84),
    // btnHome->home/btnSettings->settings/btnFilament->filament/
    // btnCalibration->calibration/btnBuild->build/btnInfo->info
    // (+0x88..+0x9c, QToolButton). Language btn* are QToolButton
    // (setupUi ctor PLT 0x2efc8); only setStyleSheet used here.
    QWidget *centralWidget;   // +0x00
    QWidget *guiderWidget;    // +0x04
    QToolButton *btnNext08;   // +0x08
    QWidget *languageWidget;  // +0x0c
    QToolButton *btnChinese;    // +0x10
    QToolButton *btnEnglish;    // +0x14
    QToolButton *btnJapanese;   // +0x18
    QToolButton *btnGerman;     // +0x1c
    QToolButton *btnFrence;     // +0x20
    QToolButton *btnSpanish;    // +0x24
    QToolButton *btnKorean;     // +0x28
    QToolButton *btnItaliano;   // +0x2c
    QToolButton *btnPortuguese; // +0x30
    QToolButton *btnTurkish;    // +0x34
    QToolButton *btnRussian;    // +0x38
    QToolButton *btnChineseTra; // +0x3c
    QToolButton *btnPolish;     // +0x40
    QPushButton *drop; // +0x44
    QLabel *selectLan;               // +0x48
    QWidget *mainWidget;
    QWidget *gridLayoutWidget;
    QGridLayout *gridLayout; // +0x54
    QWidget *widgetbar;
    QLabel *printerName; // +0x5c
    QToolButton *top_wifi;    // +0x60
    QToolButton *top_bed;     // +0x64
    QToolButton *top_R;       // +0x68
    QToolButton *top_usb;     // +0x6c
    QToolButton *top_cloud;   // +0x70
    QToolButton *top_camera;  // +0x74
    QToolButton *paValue;         // +0x78
    QPushButton *pushButton;      // +0x7c
    QPushButton *memInfo;         // +0x80
    QWidget *widgetBtn;            // +0x84
    QToolButton *home;        // +0x88
    QToolButton *settings;    // +0x8c
    QToolButton *filament;    // +0x90
    QToolButton *calibration; // +0x94
    QToolButton *build;       // +0x98
    QToolButton *info;        // +0x9c
};

class MoreInfo {
public:
    // Canonical Ui::MoreInfo (ff_batch11_moreinfo.cpp): every slot
    // stored by Ui_MoreInfo::setupUi @0x950e8 (str [this+off] after
    // ctor + setObjectName); types are the ctor PLT targets there.
    // This TU accesses only textEdit/xy_val (kept QTextEdit*/
    // QLineEdit* as before); pad_* slots replaced 1:1 by the
    // canonical names at identical offsets (pointer-sized only).
    QTabWidget *tabWidget;          // +0x00
    QWidget *debug;                 // +0x04
    QTextEdit *textEdit;            // +0x08
    QPushButton *restart;           // +0x0c
    QPushButton *M112;              // +0x10
    QPushButton *restart2;          // +0x14
    QPushButton *chamberFan;        // +0x18
    QPushButton *clearScreen;       // +0x1c
    QPushButton *extruderHeaterFan; // +0x20
    QPushButton *saveconfig;        // +0x24
    QPushButton *filter0Fan;        // +0x28
    QPushButton *filter1Fan;        // +0x2c
    QPushButton *filament;          // +0x30
    QPushButton *pcbFan;            // +0x34
    QPushButton *servo;             // +0x38
    QPushButton *pid;               // +0x3c
    QPushButton *switchEnv;         // +0x40
    QPushButton *envLock;           // +0x44
    QPushButton *zOffset;           // +0x48
    QPushButton *setOffset;         // +0x4c
    QPushButton *offset1;           // +0x50
    QPushButton *offset2;           // +0x54
    QPushButton *offset3;           // +0x58
    QGroupBox *box_extruderTest_2;  // +0x5c
    QToolButton *h_nozzle_start;    // +0x60
    QLineEdit *h_nozzle_t;          // +0x64 "h_nozzle_value"
    QToolButton *h_nozzle_dec_t;    // +0x68
    QToolButton *h_nozzle_inc_t;    // +0x6c
    QToolButton *h_nozzle_stop;     // +0x70
    QWidget *manual;                // +0x74
    QPushButton *btn0;              // +0x78
    QPushButton *btn1;              // +0x7c
    QPushButton *btn3;              // +0x80
    QPushButton *btn2;              // +0x84
    QPushButton *btn5;              // +0x88
    QPushButton *btn4;              // +0x8c
    QPushButton *btnPoint;          // +0x90
    QPushButton *btn8;              // +0x94
    QPushButton *btn7;              // +0x98
    QPushButton *btn6;              // +0x9c
    QPushButton *btn9;              // +0xa0
    QLineEdit *lineEdit;            // +0xa4 "cmdlineEdit"
    QLabel *cmdLabel;               // +0xa8
    QTextEdit *textEdit2;           // +0xac "textEditManual"
    QPushButton *remove;            // +0xb0
    QPushButton *negative;          // +0xb4
    QPushButton *send;              // +0xb8
    QPushButton *btnSpace;          // +0xbc
    QPushButton *btnE;              // +0xc0
    QPushButton *btnF;              // +0xc4
    QPushButton *btnM;              // +0xc8
    QPushButton *btnG;              // +0xcc
    QPushButton *btnS;              // +0xd0
    QPushButton *btnT;              // +0xd4
    QPushButton *btnY;              // +0xd8
    QPushButton *btnX;              // +0xdc
    QPushButton *btnZ;              // +0xe0
    QWidget *test;                  // +0xe4
    QGroupBox *box_platformTest;    // +0xe8
    QLabel *bed_tip;                // +0xec
    QToolButton *bed_start;         // +0xf0
    QLabel *bed_count;              // +0xf4
    QToolButton *bed_stop;          // +0xf8
    QToolButton *bed_dec;           // +0xfc
    QToolButton *bed_inc;           // +0x100
    QLineEdit *bed_val;             // +0x104 "bed_value"
    QLineEdit *bed_t;               // +0x108 "bed_value_t"
    QToolButton *bed_dec_t;         // +0x10c
    QToolButton *bed_inc_t;         // +0x110
    QGroupBox *box_extruderTest;    // +0x114
    QLabel *nozzle_tip;             // +0x118
    QToolButton *nozzle_start;      // +0x11c
    QLabel *nozzle_count;           // +0x120
    QToolButton *nozzle_stop;       // +0x124
    QToolButton *nozzle_dec;        // +0x128
    QToolButton *nozzle_inc;        // +0x12c
    QLineEdit *nozzle_val;          // +0x130 "nozzle_value"
    QLineEdit *nozzle_t;            // +0x134 "nozzle_value_t"
    QToolButton *nozzle_dec_t;      // +0x138
    QToolButton *nozzle_inc_t;      // +0x13c
    QLabel *tempLabel;              // +0x140 "temperature"
    QGroupBox *box_changeCfg;       // +0x144
    QPushButton *getCfg;            // +0x148
    QPushButton *putCfg;            // +0x14c
    QGroupBox *box_XYTest;          // +0x150
    QPushButton *xyStart;           // +0x154
    QLabel *xyTip;                  // +0x158
    QLabel *xyCount;                // +0x15c
    QLineEdit *xy_val;              // +0x160 "xyValue"
    // Slots +0x164..0x198 (z/pid/temp widgets) unaccessed in this
    // TU; only filter_val is reached (on_internelFan/external).
    uint8_t mi_pad2[0x19c - 0x164]; // +0x164..0x19b
    QLineEdit *filter_val;          // +0x19c "filter_value"
};

class MachineInfo {
public:
    // Canonical Ui::MachineInfo offsets (ff_batch11_moreinfo.cpp
    // setupUi @0x1a2f70: ctor + setObjectName string per slot, types
    // QWidget*/QPushButton*/QToolButton*/QLabel* there). This TU's
    // doTranslationLabel @0x19c134 loads ui+0x6c/0xf0/0x5c/... then
    // setText(tr(...)) each; it keeps its evidenced handler names
    // where they differ from the canonical objectName at the same
    // offset (btnFirmwareUpdate==btnUpdate +0x6c "Firmware update",
    // btnCopyLogs==btnLogs +0xf0 "Copy logs", btnLcdProtect +0x40 ==
    // canonical btnLcd, btnFactoryReset2==btnAdmReset +0x4c,
    // btnMyAccount==btnAccount +0x7c, btnPrinterPos==btnLocal +0x88,
    // btnNozzleModel==btnExtruderType +0x98, btnAutoShutdown+0x24 ==
    // canonical btnPower, btnFilamentDetect+0x18 == btnFilament,
    // btnFactoryReset==btnReset +0xc0, btnAfterSales==btnSale +0xcc,
    // btnMaintenance==btnMaintain +0xd8, btnLevelSensor==btnWeight
    // +0x100). QPushButton* here (QAbstractButton stub above has the
    // same setText mangling target via QWidget-derived stub; pointer
    // size/offsets unchanged, RELOC-verified). +0xa4: setupUi
    // constructs QPushButton there (ctor PLT-verified per-offset);
    // doTranslationLabel @0x19c224 loads [ui+0xa4] and setTexts
    // "Machine Info" -- the title button slot, kept as
    // btnMachineInfo. Switch slots +0x10/+0x1c/+0x28/+0x44 and
    // back/right/page +0xac/+0xb0/+0xb4 are QToolButton (setupUi PLTs).
    // +0x10c is canonical btnUploadLogs (no ff_batch11 handler load;
    // doTranslationLabel setText "Upload logs" @+0x10c; its +0x108
    // btnUpload slot is covered by pad_104 tail below is 8B incl
    // +0x108/+0x10c? no: pad_104[0x08] = +0x104..+0x10b, so +0x10c
    // follows directly).
    // Pad slots split to canonical Ui::MachineInfo names/types
    // (ff_batch11_moreinfo.cpp Ui::MachineInfo setupUi @0x1a2f70
    // store offsets); unaccessed here, offsets unchanged. Handler
    // names in this TU kept where they differ at same offset.
    QWidget *widgetTwo;             // +0x00 "widgetTwo"
    QWidget *frame2;                // +0x04 "page2"
    QWidget *soundWidget;           // +0x08
    QPushButton *btnSound;          // +0x0c (= canonical btnSound)
    QToolButton *btnSoundSwitch;    // +0x10
    QWidget *filamentWidget;        // +0x14
    QPushButton *btnFilamentDetect; // +0x18 (= canonical btnFilament)
    QToolButton *btnFilamentSwitch; // +0x1c
    QWidget *powerWidget;           // +0x20
    QPushButton *btnAutoShutdown;   // +0x24 (= canonical btnPower)
    QToolButton *btnPowerSwitch;    // +0x28
    QWidget *languageWidget;        // +0x2c
    QPushButton *btnLanguage;       // +0x30 (= canonical btnLanguage)
    QPushButton *btnLanguageIcon;   // +0x34
    QPushButton *btnLanguage2;      // +0x38
    QWidget *lcdWidget;             // +0x3c
    QPushButton *btnLcdProtect;     // +0x40 (= canonical btnLcd)
    QToolButton *btnLcdSwitch;      // +0x44
    QWidget *AdmResetWidget;        // +0x48
    QPushButton *btnFactoryReset2;  // +0x4c (= canonical btnAdmReset)
    QPushButton *btnAdmResetIcon;   // +0x50
    QWidget *frame1;                // +0x54 "page1"
    QWidget *nameWidget;            // +0x58
    QPushButton *btnName;           // +0x5c (= canonical btnName)
    QPushButton *btnNameIcon;       // +0x60
    QPushButton *btnName2;          // +0x64
    QWidget *updateWidget;          // +0x68
    QPushButton *btnFirmwareUpdate; // +0x6c (= canonical btnUpdate)
    QPushButton *btnUpdateIcon;     // +0x70
    QPushButton *btnUpdate2;        // +0x74
    QWidget *accountWidget;         // +0x78
    QPushButton *btnMyAccount;      // +0x7c (= canonical btnAccount)
    QPushButton *btnAccountIcon;    // +0x80
    QWidget *localWidget;           // +0x84
    QPushButton *btnPrinterPos;     // +0x88 (= canonical btnLocal)
    QPushButton *btnLocalIcon;      // +0x8c
    QPushButton *btnLocal2;         // +0x90
    QWidget *extruderTypeWidget;    // +0x94
    QPushButton *btnNozzleModel;    // +0x98 (= canonical btnExtruderType)
    QPushButton *btnExtruderTypeIcon; // +0x9c
    QPushButton *btnExtruderType2;  // +0xa0
    QPushButton *btnMachineInfo;    // +0xa4 (setupUi QPushButton title slot; doTranslationLabel title)
    QLabel *title_2;                // +0xa8
    QToolButton *backBtn;           // +0xac (canonical left QToolButton slot)
    QToolButton *rightBtn;          // +0xb0 (canonical right QToolButton slot)
    QToolButton *pageBtn;           // +0xb4
    QWidget *frame3;                // +0xb8 "page3"
    QWidget *resetWidget;           // +0xbc
    QPushButton *btnFactoryReset;   // +0xc0 (= canonical btnReset)
    QPushButton *btnResetIcon;      // +0xc4
    QWidget *saletWidget;           // +0xc8
    QPushButton *btnAfterSales;     // +0xcc (= canonical btnSale)
    QPushButton *btnSaletIcon;      // +0xd0 (stock spelling)
    QWidget *maintainWidget;        // +0xd4
    QPushButton *btnMaintenance;    // +0xd8 (= canonical btnMaintain)
    QPushButton *btnMaintainIcon;   // +0xdc
    QWidget *licenseWidget;         // +0xe0
    QPushButton *btnLicense;        // +0xe4 (= canonical btnLicense)
    QPushButton *btnLicenseIcon;   // +0xe8
    QWidget *logWidget;             // +0xec
    QPushButton *btnCopyLogs;       // +0xf0 (= canonical btnLogs)
    QPushButton *btnLogsIcon;       // +0xf4
    QWidget *frame4;                // +0xf8 "page4"
    QWidget *weightWidget;          // +0xfc
    QPushButton *btnLevelSensor;    // +0x100 (= canonical btnWeight)
    QPushButton *btnWeightIcon;     // +0x104
    QWidget *uploadWidget;          // +0x108 (setupUi slot; handlers load btnUploadIcon +0x110)
    QPushButton *btnUploadLogs;     // +0x10c (= canonical btnUploadLogs)
};

class GuiderWifi {
public:
    // Canonical Ui::GuiderWifi (printer_dialogs.cpp /
    // ff_batch8_final_o2.cpp): Ui_GuiderWifi::setupUi @0x23e188
    // store+setObjectName pairs per slot; types follow the ctor
    // PLT there (verified per-offset: +0x08 QTableWidget,
    // +0x18/+0x1c/+0x20/+0x28/+0x34 QToolButton, +0x30 QPushButton).
    // Only switchWifi is accessed here (setEnabled); pad_00 replaced
    // 1:1 at identical offsets (pointer-sized only).
    QWidget *heatWidget;        // +0x00 "heatWidget"
    QLabel *label_2;            // +0x04 "label_2"
    QTableWidget *tableWidget;  // +0x08 "tableWidget"
    QLabel *chooseTip;          // +0x0c "chooseTip"
    QLabel *showIp;             // +0x10 "showIp"
    QWidget *widgetPage;        // +0x14 "widgetPage"
    QToolButton *labelPage;     // +0x18 "labelPage"
    QToolButton *up;            // +0x1c "up"
    QToolButton *down;          // +0x20 "down"
    QLabel *network_wifi_icon;  // +0x24 "network_wifi_icon"
    QToolButton *network_wifi;  // +0x28 "network_wifi"
    QLabel *title_2;            // +0x2c "title_2"
    QPushButton *drop;          // +0x30 "drop"
    QToolButton *switchWifi;    // +0x34 "switchWifi" (doInitWifi setEnabled target)
};

class Print {
public:
    // Canonical Ui::Print (print_ui.cpp Ui_Print / setupUi
    // _ZN8Ui_Print7setupUiEP7QDialog @0x148ec0): every slot is a
    // setupUi ctor+setObjectName+store; types follow the ctor
    // PLT there. Evidence anchors: step4 +0xe8 (str.w [r4,#232]
    // @0x14d68c, VA 0x3a2600 "step4"), line +0xec (@0x14d716,
    // 0x3a895c), led +0x114 (@0x14dcd0, 0x3c843c), fan +0x11c
    // (@0x14ddd8, 0x3a8500). Accessed here: step*_tip/line2
    // (QLabel* setText, kept), step4 (QToolButton*)/line3
    // (QLabel*, show/hide only), fan (QLabel*, kept). pad_00/
    // pad_108/pad_118 replaced 1:1 by canonical names at
    // identical offsets (pointer-sized only).
    QWidget *widgetCalData;   // +0x00 "widgetCalData"
    QWidget *dataWidget;      // +0x04 "dataWidget"
    QLabel *min;              // +0x08 "min"
    QLabel *max;              // +0x0c "max"
    QLabel *dataInfo;         // +0x10 "dataInfo"
    QToolButton *dataCancel;  // +0x14 "dataCancel"
    QToolButton *dataReply;   // +0x18 "dataReply"
    QWidget *widget;          // +0x1c "widget"
    QLabel *point4;           // +0x20 "point4"
    QLabel *point5;           // +0x24 "point5"
    QLabel *point1;           // +0x28 "point1"
    QLabel *point3;           // +0x2c "point3"
    QLabel *point2;           // +0x30 "point2"
    QLabel *point9;           // +0x34 "point9"
    QLabel *point6;           // +0x38 "point6"
    QLabel *point10;          // +0x3c "point10"
    QLabel *point8;           // +0x40 "point8"
    QLabel *point7;           // +0x44 "point7"
    QLabel *point11;          // +0x48 "point11"
    QLabel *point12;          // +0x4c "point12"
    QLabel *point13;          // +0x50 "point13"
    QLabel *point14;          // +0x54 "point14"
    QLabel *point15;          // +0x58 "point15"
    QLabel *point18;          // +0x5c "point18"
    QLabel *point17;          // +0x60 "point17"
    QLabel *point19;          // +0x64 "point19"
    QLabel *point16;          // +0x68 "point16"
    QLabel *point20;          // +0x6c "point20"
    QLabel *point23;          // +0x70 "point23"
    QLabel *point25;          // +0x74 "point25"
    QLabel *point24;          // +0x78 "point24"
    QLabel *point21;          // +0x7c "point21"
    QLabel *point22;          // +0x80 "point22"
    QLabel *labelValueShow;   // +0x84 "labelValueShow"
    QLabel *labelRealStep;    // +0x88 "labelRealStep"
    QLabel *labelStepTotal;   // +0x8c "labelStepTotal"
    QLabel *labelValue;       // +0x90 "labelValue"
    QLabel *autoWarn;         // +0x94 "autoWarn"
    QLabel *before;           // +0x98 "before"
    QLabel *end;              // +0x9c "end"
    QLabel *set;              // +0xa0 "set"
    QWidget *widgetAllPrint;  // +0xa4 "widgetAllPrint"
    QWidget *widgetPrint;     // +0xa8 "widgetPrint"
    QLabel *fileName;         // +0xac "fileName"
    QToolButton *pause;       // +0xb0 "pause"
    QToolButton *stop;        // +0xb4 "stop"
    QLabel *thumbnail;        // +0xb8 "thumbnail"
    QToolButton *resume;      // +0xbc "resume"
    QProgressBar *progressBar; // +0xc0 "progressBar"
    QLabel *status;           // +0xc4 "status"
    QLabel *showProgress;     // +0xc8 "showProgress"
    QLabel *buildTimelabel;   // +0xcc "buildTimelabel"
    QToolButton *exclude;     // +0xd0 "exclude"
    QFrame *framePrePrint;    // +0xd4 "framePrePrint"
    QLabel *prePrint;         // +0xd8 "prePrint"
    QToolButton *step1;       // +0xdc "step1"
    QToolButton *step2;       // +0xe0 "step2"
    QToolButton *step3;       // +0xe4 "step3"
    QToolButton *step4;       // +0xe8 "step4" (show/hide only)
    QLabel *line;             // +0xec "line"
    QLabel *step1_tip;        // +0xf0 "step1_tip"
    QLabel *step2_tip;        // +0xf4 "step2_tip"
    QLabel *step3_tip;        // +0xf8 "step3_tip"
    QLabel *step4_tip;        // +0xfc "step4_tip"
    QLabel *line2;            // +0x100 "line2"
    QLabel *line3;            // +0x104 "line3" (show/hide only)
    QWidget *widgetADMPRO;    // +0x108 "widgetADMPRO"
    QToolButton *platform;    // +0x10c "platform"
    QToolButton *extruderL;   // +0x110 "extruderL"
    QToolButton *led;         // +0x114 "led"
    QToolButton *info;        // +0x118 "info"
    QLabel *fan;              // +0x11c "fan"
};
}

// Offset pins for the canonical Ui::* expansions above (ARM32
// pointer slots; evidence in each class comment). Fail compile
// if any evidenced offset drifts. No code emitted. ILP32-only.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char f10_assert_moreinfo_tabWidget[(offsetof(Ui::MoreInfo, tabWidget) == 0x00) ? 1 : -1];
typedef char f10_assert_moreinfo_textEdit[(offsetof(Ui::MoreInfo, textEdit) == 0x08) ? 1 : -1];
typedef char f10_assert_moreinfo_h_nozzle_t[(offsetof(Ui::MoreInfo, h_nozzle_t) == 0x64) ? 1 : -1];
typedef char f10_assert_moreinfo_xy_val[(offsetof(Ui::MoreInfo, xy_val) == 0x160) ? 1 : -1];
typedef char f10_assert_guiderwifi_heatWidget[(offsetof(Ui::GuiderWifi, heatWidget) == 0x00) ? 1 : -1];
typedef char f10_assert_guiderwifi_switchWifi[(offsetof(Ui::GuiderWifi, switchWifi) == 0x34) ? 1 : -1];
typedef char f10_assert_print_step4[(offsetof(Ui::Print, step4) == 0xe8) ? 1 : -1];
typedef char f10_assert_print_led[(offsetof(Ui::Print, led) == 0x114) ? 1 : -1];
typedef char f10_assert_print_fan[(offsetof(Ui::Print, fan) == 0x11c) ? 1 : -1];
#endif

// Pointer-only stubs (MainWindow members m_flashClient@+0x2e0 /
// m_appClient@+0x144 / m_orcaServer@+0x148 below; interiors never
// accessed in this TU). Canonical layouts: include/classes/
// FlashClient.h (polar_flash_client.cpp ctor @0x00102b64:
// m_downloadProgress@+0xe0, m_statusMutex@+0xe4, m_dlMutex@+0xfc),
// AppClient.h, OrcaServer.h (orca_server.cpp:
// m_downloadProgress@+0x218, m_progressMutex@+0x21c). Do not spell
// interiors here: stub-Qt bases (no Qt -I in recorded cflags)
// cannot carry real interiors without changing codegen; decls keep
// stock manglings for the accessor call sites.
class FlashClient : public QObject { // FlashClient.h (_ZTI11FlashClient base QObject)
public:
    void setPrinterBusy();
    void setPrinterReady();
    void getCurrentDownloadProgress(int &progress);
};

class AppClient : public QObject { // AppClient.h (_ZTI9AppClient base QObject)
public:
    void getCurrentDownloadProgress(int &progress);
};

class OrcaServer : public QObject { // OrcaServer.h (_ZTI10OrcaServer base QObject)
public:
    void getCurrentDownloadProgress(int &progress);
};

class CloudDownLoadProgress : public QDialog { // _ZTI21CloudDownLoadProgress base _ZTI7QDialog @0x6a17f0
public:
    void setValue(int val);
    // Stock storage (_ZN21CloudDownLoadProgress25instCloudDownLoadProgressE
    // @0x6a20e4, .bss, 4B); showCloudDownloadProgress loads 0x6a20e4.
    // No g_cloudDownloadProgress symbol exists in .symtab.
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};

enum Machine_Status {
    MS_IDLE = 0,
    MS_BUSY = 1,
    MS_PAUSED = 10
};

// Canonical layout (include/classes/AutoCloseDialog.h +
// ff_batch7_ui.cpp UiLabel4 view): ui@+0x14, sizeof 0x18 (stub
// QDialog base here ends +0x14 like real Qt); setLabelText/
// autoClose bodies live in ff_batch7_ui.cpp. Only the singleton +
// ctor are used in this TU, spelled identically (no interior).
class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    Ui::AutoCloseDialog *ui; // +0x14 (AutoCloseDialog.h; ff_batch7_ui.cpp UiLabel4 view)
    AutoCloseDialog(QString text, int secs, QWidget *parent = 0);
};

class Print;

class Print : public QDialog {
public:
    // Canonical Print layout (ff_batch11_print_wifi.cpp / print_ui.cpp):
    // m_recoveryTimer +0x14, ui +0x2c, m_mutex +0x50 (4B QMutex
    // value, Print.h), m_serial +0x60, m_bPrepared +0x65
    // (ff_batch11_print_wifi.cpp; on_*_clicked @0x58a94 ldrb
    // [instPrint,#0x65]), m_autoCalibEveryPrint +0x98 (initPrintStep
    // strb/ldrb [this+0x98] @0x12f350/0x12f39c), m_detailShown +0x99
    // (on_detail_clicked ldrb/strb [this+0x99] @0x130c88; not used
    // in this TU), m_dataReply +0xa5 (print_ui.cpp). Former pr_pad*
    // blobs split 1:1 at identical offsets (see sibling asserts).
    QTimer *m_recoveryTimer;   // +0x14
    uint8_t pad_18[0x2c - 0x18];
    Ui::Print *ui;             // +0x2c
    uint8_t pad_30[0x50 - 0x30];
    QMutex m_mutex;            // +0x50 QMutex (Print.h canonical)
    uint8_t pad_54[0x60 - 0x54];
    SerialObject *m_serial;    // +0x60
    uint8_t pad_64[0x65 - 0x64];
    bool m_bPrepared;          // +0x65
    uint8_t pad_66[0x98 - 0x66];
    bool m_autoCalibEveryPrint; // +0x98
    bool m_detailShown;        // +0x99
    uint8_t pad_9a[0xa5 - 0x9a];
    bool m_dataReply;          // +0xa5
    // +0xa6/+0xa7/+0xa8 are doAutoCalibrationComplete's OR-branch flags
    // (ldrb [this+0xa6]/[+0xa8]/[+0xa7] @0x13432c; doAutoCalibration
    // strb [this+0xa7] @0x12fb8e, [this+0xa6] @0x12fc38; ctor zeroes all).
    // Prior m_calibError/m_levelPinFail names had no attesting access.
    bool m_autoCalibClose_a6;  // +0xa6
    bool m_autoCalibClose_a7;  // +0xa7
    bool m_autoCalibClose_a8;  // +0xa8
    uint8_t pad_a9[0xb0 - 0xa9];
    // checkTvocFan @0x12f140: [this+0xb0] QMovie* setFileName(green gif
    // @0x12f19a when tvoc>0x1d and +0xb5 clear; orange gif @0x12f272 when
    // tvoc<=0x1d and +0xb4 clear), then +0xb4/+0xb5 updated. So +0xb4 is
    // set on the orange path and +0xb5 on the green path.
    QMovie *m_tvocMovie;       // +0xb0
    bool m_tvocOrangeShown;    // +0xb4 (set on orange path @0x12f2d2)
    bool m_tvocGreenShown;     // +0xb5 (set on green path @0x12f1f8)
    static Print *instPrint;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void sig_autoCalibrationComplete();
    std::string trim(const std::string &str);
    std::string removeCommentPrefix(const std::string &line);
    void checkTvocFan();
    void initPrintStep();
    void doAutoCalibration();
};

class MainWindow : public QMainWindow {
public:
    SerialObject *m_serial;        // +0x14
    QString m_videoFile;           // +0x18 (main_window.cpp/ff_batch11_mainwindow.cpp MainWindow; QString 4B splits former mw_pad00 head, offsets unchanged)
    uint8_t mw_pad00[0x0c];
    Machine_Status m_machineStatus; // +0x28 (main_window.cpp m_machineStatus; enum type per canonical decl, same 4B slot)
    ffsdk::Mutex m_fileNameMutex;  // +0x2c (size 0x18 -> 0x44; main_window.cpp m_fileNameMutex, splits former mw_pad01 head)
    uint8_t mw_pad01[0x18];
    QString m_printFileName;       // +0x5c (main_window.cpp/ff_batch11_mainwindow.cpp; 4B slot at mw_pad01 tail, offsets unchanged)
    ffsdk::Mutex m_statusMutex;  // +0x60 (size 0x18; main_window.cpp m_statusMutex)
    ffsdk::Mutex m_calMutex;     // +0x78 (size 0x18; ff_batch11_mainwindow.cpp m_calMutex)
    int m_moveMode;                // +0x90 (Move_Mode in main_window.cpp;
                                   // stored under +0x94 mutex by both
                                   // setMoveMode @0x45185 and
                                   // setPrinterStatus @0x4bda8;
                                   // ff_batch8_ui_extra.cpp note)
    ffsdk::Mutex m_moveMutex;      // +0x94 (size 0x18)
    uint8_t mw_pad02a[0x84];
    int m_cloudState;            // +0x130 (polar_flash_client.cpp/ff_batch9_config_str.cpp m_cloudState; = m_cloudRunFlag ff_batch11_mainwindow.cpp)
    int m_downloadProgress;        // +0x134
    bool m_appDownloading;         // +0x138 (= m_cloudProgressFlag ff_batch11_mainwindow.cpp cloudProgressClose)
    uint8_t mw_pad02b[0x03];
    QTimer *m_cloudTimer;          // +0x13c (ff_batch11_mainwindow.cpp m_cloudTimer cloudProgressClose; 4B ptr splits former mw_pad02b tail, offsets unchanged)
    bool m_appOpen;                // +0x140 (main_window.cpp/ff_batch11_mainwindow.cpp m_appOpen)
    uint8_t mw_pad02b2[0x03];
    AppClient *m_appClient;        // +0x144
    OrcaServer *m_orcaServer;      // +0x148
    bool m_orcaDownloading;        // +0x14c (= m_cloudCloseDelay ff_batch11_mainwindow.cpp cloudProgressClose strb)
    bool m_cameraOpenDelay;        // +0x14d (cameraOpenDelay @0x457cc strb.w [r0,#0x14d], main_window.cpp/ff_batch11_mainwindow.cpp; splits former mw_pad02c head)
    uint8_t mw_pad02c[0x02];
    QTimer *m_facadeTimer;         // +0x150 (main_window.cpp/ff_batch11_mainwindow.cpp m_facadeTimer)
    int m_facadeRetryCount;        // +0x154 (main_window.cpp/ff_batch11_mainwindow.cpp m_facadeRetryCount)
    bool m_videoOpen;              // +0x158 (main_window.cpp/ff_batch11_mainwindow.cpp m_videoOpen)
    uint8_t mw_pad02c2[0x03];
    QString m_pushUrl;             // +0x15c (main_window.cpp/ff_batch11_mainwindow.cpp m_pushUrl; 4B slot, offsets unchanged)
    QString m_streamAddr;          // +0x160 (AppClient::getStreamAddress @0x1b1d3c ldr [r3,#0x160]; main_window.cpp)
    QString m_hlsStreamAddr;       // +0x164 (getHlsStreamAddress ldr [r3,#0x164]; main_window.cpp)
    uint8_t mw_pad02d[0x0c];       // +0x168..+0x173 QMutex/ptr slots (m_ailiMutex/m_rtmpControl/m_rtmpMutex) unaccessed here keep pad
    pthread_mutex_t m_cameraMutex; // +0x174 (size 0x18)
    bool m_cameraOpBusy;           // +0x18c
    uint8_t mw_pad0b[0x0b];
    Ui::MainWindow *ui;            // +0x198
    MainWidget m_mainWidget;       // +0x19c (ff_batch11_mainwindow.cpp)
    bool m_isError;                // +0x1a0 (main_window.cpp/ff_batch11_mainwindow.cpp m_isError)
    uint8_t mw_pad0c0[0x03];
    int m_errorCode;               // +0x1a4 (main_window.cpp/ff_batch11_mainwindow.cpp m_errorCode)
    bool m_printStatus;            // +0x1a8 (main_window.cpp/ff_batch11_mainwindow.cpp m_printStatus)
    // +0x1a9 USB-inserted bool per stock slot_usbNotifyEvent
    // @0x557d4 ([this,#0x1a9] clear on remove / set on add);
    // read by MoreInfo::on_getCfg_clicked @0x8edc4 /
    // on_putCfg_clicked before /media cp. Canonical
    // main_window/ff_batch11 leave it as pad4a[0x01].
    bool m_usbInserted;            // +0x1a9 (MoreInfo /media-cp gate)
    bool m_cameraExist;            // +0x1aa (main_window.cpp/ff_batch11_mainwindow.cpp m_cameraExist; splits former mw_pad1 head, offsets unchanged)
    uint8_t mw_pad1a[0x01];
    HotPlug *m_hotPlug;            // +0x1ac (main_window.cpp/ff_batch11_mainwindow.cpp m_hotPlug)
    WIFINAMESPACE::Wifi *m_wifi;   // +0x1b0 (WIFINAMESPACE::Wifi*; wifiApStop/wifiStaStop call sites, main_window.cpp)
    int m_networkType;             // +0x1b4 (NetworkType enum in main_window.cpp; int slot here, same 4B)
    int m_printBuildTime;          // +0x1b8 (main_window.cpp setPrintBuildTime)
    int m_printTimeUsed;           // +0x1bc (main_window.cpp/ff_batch11_mainwindow.cpp)
    uint8_t mw_pad1b[0x0c];
    int m_readyKlipperFlag;        // +0x1cc (main_window.cpp/ff_batch11_mainwindow.cpp m_readyKlipperFlag)
    bool m_fanRunInit;           // +0x1d0 (main_window.cpp m_fanRunInit; initFanRunInfo @0x44cbe strb.w [r0,#0x1d0])
    uint8_t mw_pad4[0x01];       // +0x1d1
    bool m_opFilament;           // +0x1d2 (ff_batch11_mainwindow.cpp; setOperationFilament @0x465a8 strb.w [r0,#0x1d2])
    uint8_t mw_pad4a[0x01];      // +0x1d3
    int m_printerStatusManager;  // +0x1d4 (main_window.cpp int slot; PrinterStatusManager obj in ff_batch11_mainwindow.cpp getPrinterStatusManager @0x461e8 - int here keeps 4B head, offsets unchanged)
    QString m_networkIp;           // +0x1d8 (mainClostHostpod @0x46204 QString assign [r4,#0x1d8]; main_window.cpp)
    QTimer *m_timer;               // +0x1dc (stopRealPthread @0x44c98 ldr [r0,#0x1dc]; main_window.cpp)
    int m_wifiFailCount;           // +0x1e0 (ff_batch11_mainwindow.cpp m_wifiFailCount)
    bool m_wifiDisconnected;       // +0x1e4 (ff_batch11_mainwindow.cpp m_wifiDisconnected)
    uint8_t mw_pad4b[0x03];
    QString m_wifiSsid;            // +0x1e8 (ff_batch11_mainwindow.cpp m_wifiSsid)
    uint8_t mw_pad4c[0x08];
    pthread_t m_ntpThread;         // +0x1f4 (ff_batch11_mainwindow.cpp m_ntpThread)
    bool m_ntpSyncStarted;         // +0x1f8 (ff_batch11_mainwindow.cpp)
    uint8_t mw_pad4d[0x01];
    bool m_wifiNoNetStatus;        // +0x1fa (ff_batch11_mainwindow.cpp m_wifiNoNetStatus)
    uint8_t mw_pad4e[0x0d];        // +0x1fb..+0x207 (QMutex slot +0x1fc unaccessed here keep pad)
    bool m_cameraStatus;           // +0x208 (ff_batch11_mainwindow.cpp m_cameraStatus)
    uint8_t mw_pad4f[0x03];
    uint8_t mw_pad4a2[0x60];       // +0x20c..+0x26b mutex block (m_netMutex..m_ipMutex.., unaccessed here keep pad; m_pageMutex @+0x26c follows)
    pthread_mutex_t m_pageMutex;   // +0x26c (main_window.cpp/ff_batch11_mainwindow.cpp;
                                   // guiderCompleteGoBuild @0x589bc +
                                   // showMainIcon lock it)
    int m_extruderType;            // +0x284 (ExtruderType enum in main_window.cpp setExtruderType; int slot here, same 4B)
    uint8_t mw_pad5[0x30];         // +0x288..+0x2b7 mutex block (m_homeMutex/m_ledMutex unaccessed here keep pad)
    bool m_openLed;                // +0x2b8 (main_window.cpp/ff_batch11_mainwindow.cpp m_openLed)
    uint8_t mw_pad5b[0x17];
    ServerListener *m_serverListener; // +0x2d0 (AppClient::doNimLogouted @0x1b99fc; main_window.cpp)
    uint8_t mw_pad5c[0x04];        // +0x2d4..+0x2d7
    PolarClient *m_polarClient;    // +0x2d8
    QThread *m_polarThread;      // +0x2dc (ff_batch7_extra.cpp m_polarThread, startPolarCloud)
    FlashClient *m_flashClient;  // +0x2e0
    UpdateManager *m_updateManager; // +0x2e4 (ff_batch11_dialogs.cpp m_updateManager; main_window.cpp)
    int m_language;                // +0x2e8 (Language_Type enum in main_window.cpp; int slot here, same 4B)

    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    float getTvocValue();
    void setOpenLed(bool open);
    void on_settings_clicked();
    void showMainIcon(MainWidget w);
    void closeHomeWidget();
    void closeFileListWidget();
    void closeSettingsWidget();
    void closeFilamentWidget();
    void closeInfoWidget();
    void changeMainwindow(MainWidget w);
    void sigCameraOpFinished(bool isOpen, bool ok);
    void initFanRunInfo();
    void setStateLocked(int s) {
        m_moveMutex.lock();
        m_moveMode = s;
        m_moveMutex.unlock();
    }
    void setMainMachineStatus(Machine_Status status);
    void setPrinterStatus(bool busy, bool paused);
    void showCloudDownloadProgress();
    void guiderPrintResult(bool ok);
    void setLocalPrintJobId(std::string jobId);
    void guiderDropPrintLevel();
    void checkAppTip();
    void guiderCompleteGoBuild();
    int openCamera();
    void mainDoCircleFanControl(std::string inner, std::string outer);
    void mainDoCalibration(std::string a, std::string b);

    void on_btnChinese_pressed();
    void on_btnEnglish_pressed();
    void on_btnJapanese_pressed();
    void on_btnGerman_pressed();
    void on_btnFrence_pressed();
    void on_btnSpanish_pressed();
    void on_btnKorean_pressed();
    void on_btnItaliano_pressed();
    void on_btnPortuguese_pressed();
    void on_btnTurkish_pressed();
    void on_btnRussian_pressed();
    void on_btnChineseTra_pressed();
    void on_btnPolish_pressed();
};

// ============================================================
// MainWindow (0x00044a88..0x000589b4, 18 bound bodies here;
// stock TU mainWindow.cpp, moc twin moc_main_window.cpp stays
// separate per moc_* policy)
// ============================================================

// MainWindow::guiderPrintResult (0x000449e0) is anchored only in
// ff_batch8_ui_extra.cpp; unanchored duplicate formerly here removed.

// ADDRESS: FIRMWAREEXE 0x00044a88
// SYMBOL: _ZN10MainWindow20guiderDropPrintLevelEv
void MainWindow::guiderDropPrintLevel()
{
    ui->mainWidget->hide();
    ui->guiderWidget->show();
    ui->guiderWidget->move(0, 0);
    ui->mainWidget->move(0, 0);
    ui->drop->hide();
    ui->selectLan->hide();
    ui->btnNext08->hide();
    if (!GuiderPrintState::instGuiderPrintState) {
        GuiderPrintState::instGuiderPrintState = new GuiderPrintState(this, false);
    }
    GuiderPrintState::instGuiderPrintState->setLabelText(tr("Guider have been completed."));
    GuiderPrintState::instGuiderPrintState->show();
}

// MainWindow::checkAppTip @0x00044b60 (276B,
// _ZN10MainWindow11checkAppTipEv; not anchored here: this TU's
// stub QString copies/destroys via out-of-line calls (212B) while
// stock inlines copy-ctor ref++ / dtor deref QBasicAtomicInt
// loops via the real Qt headers -- binding this VA in this TU
// needs the Qt-include cflags row (cf. ff_batch11_mainwindow.cpp
// readyKlipper note). Body recovered from disassembly
// (getCheckAppFrist gate, tr msg, instConfirmDialog
// setLabelText(1,msg) / new ConfirmDialog(1,msg,tr("Ok"),0),
// show()); rehome beside a Qt-header TU to anchor.
void MainWindow::checkAppTip()
{
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    QString msg = tr("Please upgrade the slicer software to version V1.7.3 or later.");
    if (ConfirmDialog::instConfirmDialog) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x000458c4
// SYMBOL: _ZN10MainWindow18setLocalPrintJobIdESs
void MainWindow::setLocalPrintJobId(std::string jobId)
{
    if (m_polarClient) {
        m_polarClient->setPolarPrinterJobId(jobId);
    }
}

// MainWindow::showCloudDownloadProgress (0x000460a0) is anchored only
// in ff_batch8_ui_extra.cpp; unanchored duplicate formerly here removed.

static const char *LANG_STYLE_GRAY = "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#4B4B4B;border: 0px;";
static const char *LANG_STYLE_BLUE = "font:24px;color:#FFFFFF;border-radius: 10px;background-color:#328DFB;border: 0px;";

// ADDRESS: FIRMWAREEXE 0x00046bec
// SYMBOL: _ZN10MainWindow21on_btnChinese_pressedEv
void MainWindow::on_btnChinese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x00046e0c
// SYMBOL: _ZN10MainWindow21on_btnEnglish_pressedEv
void MainWindow::on_btnEnglish_pressed()
{
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnEnglish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004702c
// SYMBOL: _ZN10MainWindow22on_btnJapanese_pressedEv
void MainWindow::on_btnJapanese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004724c
// SYMBOL: _ZN10MainWindow20on_btnGerman_pressedEv
void MainWindow::on_btnGerman_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004746c
// SYMBOL: _ZN10MainWindow20on_btnFrence_pressedEv
void MainWindow::on_btnFrence_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004768c
// SYMBOL: _ZN10MainWindow21on_btnSpanish_pressedEv
void MainWindow::on_btnSpanish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x000478ac
// SYMBOL: _ZN10MainWindow20on_btnKorean_pressedEv
void MainWindow::on_btnKorean_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x00047acc
// SYMBOL: _ZN10MainWindow22on_btnItaliano_pressedEv
void MainWindow::on_btnItaliano_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x00047cec
// SYMBOL: _ZN10MainWindow24on_btnPortuguese_pressedEv
void MainWindow::on_btnPortuguese_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x00047f0c
// SYMBOL: _ZN10MainWindow21on_btnTurkish_pressedEv
void MainWindow::on_btnTurkish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004812c
// SYMBOL: _ZN10MainWindow21on_btnRussian_pressedEv
void MainWindow::on_btnRussian_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004834c
// SYMBOL: _ZN10MainWindow24on_btnChineseTra_pressedEv
void MainWindow::on_btnChineseTra_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_BLUE);
    ui->btnPolish->setStyleSheet(LANG_STYLE_GRAY);
}

// ADDRESS: FIRMWAREEXE 0x0004856c
// SYMBOL: _ZN10MainWindow20on_btnPolish_pressedEv
void MainWindow::on_btnPolish_pressed()
{
    ui->btnEnglish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChinese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnGerman->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnJapanese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnFrence->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnSpanish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnKorean->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnItaliano->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPortuguese->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnTurkish->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnRussian->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnChineseTra->setStyleSheet(LANG_STYLE_GRAY);
    ui->btnPolish->setStyleSheet(LANG_STYLE_BLUE);
}

// MainWindow::openCamera (0x00051c28) body below is unanchored:
// no size row in rebrew-functions.toml (296/288B near-miss:
// GCC emits movw/movt for __func__ here vs target ldr-pool
// (+8B) and r6/r7 allocation swap busy/arg; frame, calls and
// -1/0 returns match). Anchor it only with a toml row.
int MainWindow::openCamera()
{
    int ret;
    pthread_mutex_lock(&m_cameraMutex);
    bool busy = m_cameraOpBusy;
    pthread_mutex_unlock(&m_cameraMutex);
    if (busy) {
        QDebug(QtDebugMsg) << "../source/mainWindow.cpp" << __func__ << "camera op busy, ignore";
        sigCameraOpFinished(true, false);
        ret = -1;
        return ret;
    }
    pthread_mutex_lock(&m_cameraMutex);
    m_cameraOpBusy = true;
    pthread_mutex_unlock(&m_cameraMutex);
    CameraOpArg *arg = new CameraOpArg();
    arg->mw = this;
    arg->isOpen = true;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    pthread_t pid = 0;
    ret = pthread_create(&pid, &attr, cameraOpThread, arg);
    if (ret != 0) {
        QDebug(QtCriticalMsg) << "../source/mainWindow.cpp" << __func__ << "create pthread error";
        delete arg;
        pthread_mutex_lock(&m_cameraMutex);
        m_cameraOpBusy = false;
        pthread_mutex_unlock(&m_cameraMutex);
        ret = -1;
        return ret;
    }
    pthread_attr_destroy(&attr);
    pthread_detach(pid);
    return ret;
}

// MainWindow::setPrinterStatus (0x0004bd98) is anchored only in
// ff_batch8_ui_extra.cpp; unanchored duplicate formerly here removed.

void __attribute__((used)) _qdebug_func_anchor()
{
    QDebug(QtDebugMsg) << __func__;
}

// ADDRESS: FIRMWAREEXE 0x00057ce8
// SYMBOL: _ZN10MainWindow12showMainIconE10MainWidget
void MainWindow::showMainIcon(MainWidget w)
{
    switch (w) {
    case 0:
        QDebug(QtDebugMsg) << __func__ << "Main_Home";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 1:
        QDebug(QtDebugMsg) << __func__ << "Main_Build";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build_c.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 2:
        QDebug(QtDebugMsg) << __func__ << "Main_Settings";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings_c.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 3:
        QDebug(QtDebugMsg) << __func__ << "Main_Filament";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_c.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 4:
        QDebug(QtDebugMsg) << __func__ << "Main_Calibration";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            QDebug(QtDebugMsg) << " calibration isEnabled = true";
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_c.png);}");
        } else {
            QDebug(QtDebugMsg) << " calibration isEnabled = false";
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    case 5:
        QDebug(QtDebugMsg) << __func__ << "Main_Info";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info_c.png);}");
        break;
    default:
        QDebug(QtDebugMsg) << __func__ << "Main_Default";
        ui->home->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/home_c.png);}");
        ui->build->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/build.png);}");
        ui->settings->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/settings.png);}");
        if (ui->filament->isEnabled()) {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament.png);}");
        } else {
            ui->filament->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/filament_d.png);}");
        }
        if (ui->calibration->isEnabled()) {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration.png);}");
        } else {
            ui->calibration->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/calibration_d.png);}");
        }
        ui->info->setStyleSheet("QToolButton{border:0px;background-color:#303030;background-image: url(:/res/icon/home/info.png);}");
        break;
    }
    update();
}

// ADDRESS: FIRMWAREEXE 0x00058778
// SYMBOL: _ZN10MainWindow16changeMainwindowE10MainWidget
void MainWindow::changeMainwindow(MainWidget w)
{
    showMainIcon(w);
    switch (w) {
    case 0:
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (Print::instPrint != 0) {
            closeHomeWidget();
            Print::instPrint->show();
            ui->gridLayout->addWidget(Print::instPrint, 1, 1);
        } else {
            if (!Home::instHome) {
                Home::instHome = new Home(0);
            }
            Home::instHome->show();
            ui->gridLayout->addWidget(Home::instHome, 1, 1);
        }
        break;
    case 1:
        if (Print::instPrint != 0) {
            Print::instPrint->hide();
        }
        closeHomeWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (!ShowFileList::instShowFileList) {
            ShowFileList::instShowFileList = new ShowFileList(SHOW_FILES_LOCAL, 0);
        }
        ShowFileList::instShowFileList->show();
        ui->gridLayout->addWidget(ShowFileList::instShowFileList, 1, 1);
        break;
    case 2:
        if (Print::instPrint != 0) {
            Print::instPrint->hide();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (!Settings::instSettings) {
            Settings::instSettings = new Settings(0);
        }
        Settings::instSettings->show();
        ui->gridLayout->addWidget(Settings::instSettings, 1, 1);
        break;
    case 3:
        if (Print::instPrint != 0) {
            Print::instPrint->hide();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeSettingsWidget();
        closeInfoWidget();
        if (!Filament::instFilament) {
            Filament::instFilament = new Filament(0);
        }
        Filament::instFilament->show();
        ui->gridLayout->addWidget(Filament::instFilament, 1, 1);
        break;
    case 4:
        break;
    case 5:
        if (Print::instPrint != 0) {
            Print::instPrint->hide();
        }
        closeHomeWidget();
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        if (!MachineInfo::instMachineInfo) {
            MachineInfo::instMachineInfo = new MachineInfo(0);
        }
        MachineInfo::instMachineInfo->show();
        ui->gridLayout->addWidget(MachineInfo::instMachineInfo, 1, 1);
        break;
    default:
        closeFileListWidget();
        closeSettingsWidget();
        closeFilamentWidget();
        closeInfoWidget();
        if (Print::instPrint != 0) {
            closeHomeWidget();
            Print::instPrint->show();
            ui->gridLayout->addWidget(Print::instPrint, 1, 1);
        } else {
            if (!Home::instHome) {
                Home::instHome = new Home(0);
            }
            Home::instHome->show();
            ui->gridLayout->addWidget(Home::instHome, 1, 1);
        }
        break;
    }
    ui->gridLayout->update();
    update();
}

// ADDRESS: FIRMWAREEXE 0x000589b4
// SYMBOL: _ZN10MainWindow21guiderCompleteGoBuildEv
void MainWindow::guiderCompleteGoBuild()
{
    getConfigFile()->configFile()->setGuideStatus(false);
    ui->widgetbar->show();
    ui->widgetBtn->show();
    ui->mainWidget->show();
    ui->guiderWidget->hide();
    ui->mainWidget->move(0, 0);
    ui->build->show();
    ui->filament->show();
    ui->settings->show();
    ui->info->show();
    ui->calibration->hide();
    pthread_mutex_lock(&m_pageMutex);
    if (m_mainWidget != MAIN_WIDGET_BUILD) {
        m_mainWidget = MAIN_WIDGET_BUILD;
        changeMainwindow(MAIN_WIDGET_BUILD);
        update();
    }
    pthread_mutex_unlock(&m_pageMutex);
}

// ============================================================
// MoreInfo (0x0008df14..0x00090694, 4 bound bodies here;
// unanchored on_send_clicked 0x0008df14 precedes bound
// on_getCfg 0x0008edb4 in VA order)
// ============================================================

class MoreInfo : public QDialog {
public:
    Ui::MoreInfo *ui;            // +0x14
    SerialObject *m_serial;      // +0x18
    bool m_chamberFanOn;         // +0x1c (ff_batch11_moreinfo.cpp; on_chamberFan_clicked ldrb [r0,#0x1c])
    bool m_extruderHeaterFanOff; // +0x1d
    bool m_testPin;              // +0x1e (ff_batch11_moreinfo.cpp canonical bool block)
    bool m_filter0Fan;           // +0x1f
    bool m_filter1Fan;           // +0x20
    bool m_pcbFanOn;             // +0x21
    bool m_field22;              // +0x22 (ctor strb 0 @0x92f6a; unnamed in ff_batch11_moreinfo.cpp canonical block)
    bool m_xyStop;               // +0x23
    bool m_zStop;                // +0x24 (ff_batch11_moreinfo.cpp/flashforge_ui.cpp m_zStop)
    uint8_t mi_pad2[0x03];         // +0x25..+0x27
    int m_servoAngle;            // +0x28 (ff_batch11_moreinfo.cpp m_servoAngle on_servo_clicked)

    // Stock singleton _ZN8MoreInfo12instMoreInfoE @0x6a1934,
    // .bss sec26, 4B OBJECT (ff_batch7_extra.cpp canonical access).
    static MoreInfo *instMoreInfo;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    void on_pcbFan_clicked();
    void on_send_clicked();
    void on_servo_clicked();
    void on_internelFan_clicked();
    void on_external_clicked();
    void on_putCfg_clicked();
    void on_getCfg_clicked();
    void on_extruderHeaterFan_clicked();
    void on_xyStart_clicked();
};

// Staged copy (no ADDRESS anchor): MoreInfo::on_send_clicked
// 0x0008df14 _ZN8MoreInfo15on_send_clickedEv (248B per .symtab) --
// toml lane must register SIZE/cflags before anchoring; anchored
// now it SKIP-no-SIZEs and emits a lint error for zero size.
void MoreInfo::on_send_clicked()
{
    QString str = ui->lineEdit->text();
    QString ret = m_serial->sendGcodeCmd(str, true, API_TYPE_0, false, false);
    ui->textEdit2->append((str + "->") + ret);
}

// ADDRESS: FIRMWAREEXE 0x0008edb4
// SYMBOL: _ZN8MoreInfo17on_getCfg_clickedEv
void MoreInfo::on_getCfg_clicked()
{
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying config,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying config,please wait...");
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /opt/config/printer.cfg /media/printer.cfg");
    system("cp /opt/config/printer.base.cfg /media/printer.base.cfg");
    system("cp /opt/config/levelPrint.cfg /media/levelPrint.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x0008ef48
// SYMBOL: _ZN8MoreInfo17on_putCfg_clickedEv
void MoreInfo::on_putCfg_clicked()
{
    if (!MainWindow::instMainWindow->m_usbInserted) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Please insert USB Disk !"), tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (!WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying logs,please wait..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    system("cp /media/printer.cfg /opt/config/printer.cfg");
    system("cp /media/printer.base.cfg /opt/config/printer.base.cfg");
    sync();
    sleep(2);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    repaint();
    QCoreApplication::processEvents();
}

// ADDRESS: FIRMWAREEXE 0x0008f258
// SYMBOL: _ZN8MoreInfo18on_xyStart_clickedEv
void MoreInfo::on_xyStart_clicked()
{
    m_xyStop = false;
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X-105 Y105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("G1 X105 Y-105 F" + ui->xy_val->text(), true, API_TYPE_0, false, false);
    QTimer::singleShot(1000, this, "1slot_xyTest()");
}

// ADDRESS: FIRMWAREEXE 0x000901e8
// SYMBOL: _ZN8MoreInfo17on_pcbFan_clickedEv
void MoreInfo::on_pcbFan_clicked()
{
    if (m_pcbFanOn) {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=0", true, API_TYPE_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    } else {
        QString ret = m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=pcb_fan SPEED=1", true, API_TYPE_0, false, false);
        ui->textEdit->append("PCB Fan ->" + ret);
    }
    m_pcbFanOn = !m_pcbFanOn;
}


// Staged copy (no ADDRESS anchor): MoreInfo::on_servo_clicked
// 0x000902f0 _ZN8MoreInfo16on_servo_clickedEv (268B per .symtab) --
// toml lane must register SIZE/cflags before anchoring.
void MoreInfo::on_servo_clicked()
{
    if (m_servoAngle > 270)
        m_servoAngle = 10;
    QString str = "SET_SERVO SERVO=my_servo ANGLE=" + QString().number(m_servoAngle, 10);
    QString ret = m_serial->sendGcodeCmd(str, true, API_TYPE_0, false, false);
    ui->textEdit->append("PCB Fan ->" + ret);
    m_servoAngle += 10;
}

// Staged copy (no ADDRESS anchor): MoreInfo::on_internelFan_clicked
// 0x0009058c _ZN8MoreInfo22on_internelFan_clickedEv (264B) --
// toml lane must register SIZE/cflags before anchoring.
void MoreInfo::on_internelFan_clicked()
{
    QString str = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(str, true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=0", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
}

// Staged copy (no ADDRESS anchor): MoreInfo::on_external_clicked
// 0x00090694 _ZN8MoreInfo19on_external_clickedEv (264B) --
// toml lane must register SIZE/cflags before anchoring.
void MoreInfo::on_external_clicked()
{
    QString str = "SET_SERVO SERVO=my_servo ANGLE=" + ui->filter_val->text();
    m_serial->sendGcodeCmd(str, true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=internal_fan SPEED=1", true, API_TYPE_0, false, false);
    m_serial->sendGcodeCmd("SET_FAN_SPEED FAN=external_fan SPEED=1", true, API_TYPE_0, false, false);
}

// ============================================================
// Print residuals (0x0012f334, 0x00131960; rest in print_ui.cpp)
// ============================================================
// Print decl sits before MainWindow above for Print::instPrint;
// definitions stay here in VA order.

// Print::initPrintStep (0x12f334) and Print::trim (0x131960) are
// defined+anchored only here (print_ui.cpp carries no bodies for
// these two); their rebrew-functions.toml bindings name this
// file. Do not add duplicate bodies in print_ui.cpp.

// ADDRESS: FIRMWAREEXE 0x0012f334
// SYMBOL: _ZN5Print13initPrintStepEv
void Print::initPrintStep()
{
    m_autoCalibEveryPrint = getConfigFile()->configFile()->getAutoCalibratonEveryPrint();
    ui->step1_tip->setText(tr("Homing"));
    ui->step1_tip->setStyleSheet("font:18px;border:0px;color:#FFFFFF;font-weight:bold;");
    if (m_autoCalibEveryPrint) {
        ui->step2_tip->setText(tr("Calibration"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Move to start position"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step4_tip->setText(tr("Preheating"));
        ui->step4_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->show();
        ui->step4->show();
        ui->step4_tip->show();
    } else {
        ui->step2_tip->setText(tr("Move to start position"));
        ui->step2_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->step3_tip->setText(tr("Preheating"));
        ui->step3_tip->setStyleSheet("font:18px;border:0px;color:rgba(255,255,255,95);");
        ui->line3->hide();
        ui->step4->hide();
        ui->step4_tip->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x00131960
// SYMBOL: _ZN5Print4trimERKSs
std::string Print::trim(const std::string &str)
{
    if (str.empty()) {
        return str;
    }
    std::string::const_iterator first = str.begin();
    while (first != str.end() && std::isspace(static_cast<unsigned char>(*first))) {
        ++first;
    }
    std::string::const_iterator last = str.end();
    while ((last - 1) - first > 0 && std::isspace(static_cast<unsigned char>(*(last - 1)))) {
        --last;
    }
    return std::string(first, last);
}


// ============================================================
// MachineInfo (0x0019c134; decl @592 above for changeMainwindow)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0019c134
// SYMBOL: _ZN11MachineInfo18doTranslationLabelEv
void MachineInfo::doTranslationLabel()
{
    ui->btnFirmwareUpdate->setText(tr("Firmware update"));
    ui->btnCopyLogs->setText(tr("Copy logs"));
    ui->btnName->setText(tr("Name"));
    ui->btnLanguage->setText(tr("Language"));
    ui->btnFactoryReset->setText(tr("Factory reset"));
    ui->btnMachineInfo->setText(tr("Machine Info"));
    ui->btnLicense->setText(tr("License"));
    ui->btnAutoShutdown->setText(tr("Auto shut down"));
    ui->btnSound->setText(tr("Sound"));
    ui->btnFilamentDetect->setText(tr("Filament detect"));
    ui->btnMaintenance->setText(tr("Maintenance guide"));
    ui->btnAfterSales->setText(tr("After-sales support"));
    ui->btnLevelSensor->setText(tr("Level sensor"));
    ui->btnFactoryReset2->setText(tr("Factory reset"));
    ui->btnMyAccount->setText(tr("My account"));
    ui->btnPrinterPos->setText(tr("Printer position"));
    ui->btnNozzleModel->setText(tr("Nozzle model"));
    ui->btnLcdProtect->setText(tr("LCD Protect"));
    ui->btnUploadLogs->setText(tr("Upload logs"));
    initWidget();
}

// ============================================================
// buzzerPlay (0x001a8f30..0x001a97f8, 4 bound bodies here)
// ============================================================

struct PthreadMutexGuard {
    pthread_mutex_t &m;
    inline explicit PthreadMutexGuard(pthread_mutex_t &mtx) : m(mtx) {
        pthread_mutex_lock(&m);
    }
    inline ~PthreadMutexGuard() {
        pthread_mutex_unlock(&m);
    }
};

class buzzerPlay {
public:
    enum TuneId {
        TUNE_0 = 0
    };

    std::string m_exportPath;       // +0x00 (was m_str0; ctor assigns "…/export")
    std::string m_devPath;          // +0x04 ("…/enable")
    std::string m_periodPath;       // +0x08 (was m_str2; "…/period")
    std::string m_dutyCyclePath;    // +0x0c (was m_str3; "…/duty_cycle")
    bool m_isPlaying;               // +0x10
    uint8_t bp_pad2[0x03];
    std::queue<TuneId> m_queue;     // +0x14 (size 0x28)
    pthread_t m_thread;             // +0x3c
    pthread_mutex_t m_mutex;        // +0x40

    buzzerPlay(std::string pwm);
    ~buzzerPlay();
    int play(TuneId id);
    bool stop();

    // Stock static _ZN10buzzerPlay9voiceListE @0x6a0594, .data sec25,
    // 36B OBJECT (9 words): 8 entry pointers + NULL terminator into
    // .rodata tune tables (_ZL10tune_error @0x3bf6a0 64B,
    // _ZL12tune_startup @0x3bf670 48B, _ZL15tune_print_done
    // @0x3bf618 88B, _ZL16tune_makerbot_tv @0x3bf5c8 80B,
    // _ZL18tune_beethoven_5th @0x3bf548 128B,
    // _ZL19tune_filament_start @0x3bf508 64B, _ZL10tune_pause
    // @0x3bf4c8 64B, _ZL21tune_sailfish_startup @0x3bf440 136B),
    // indexed by TuneId in PlayerThreadHandler
    // (ldr [0x6a0594 + TuneId*4] @0x1a96b0). Each entry is an
    // 8B (frequency,duration) pair: [r4]=freq, [r4+4]=duration,
    // stride 8 @0x1a96da; (0,0) pair terminates a table.
    // Decl-only here (definition is the stock .data table; no
    // TU-local definition emitted).
    struct ToneEntry {
        int frequency; // +0x00
        int duration;  // +0x04
    };
    static const ToneEntry *voiceList[9];
};

void __attribute__((used)) _buzzerPlay_pop_front_helper(std::deque<buzzerPlay::TuneId> &q)
{
    q.pop_front();
}

// ADDRESS: FIRMWAREEXE 0x001a8f30
// SYMBOL: _ZN10buzzerPlay4playENS_6TuneIdE
int buzzerPlay::play(TuneId id)
{
    PthreadMutexGuard lock(m_mutex);
    m_queue.push(id);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001a905c
// SYMBOL: _ZN10buzzerPlayD1Ev
buzzerPlay::~buzzerPlay()
{
}

// ADDRESS: FIRMWAREEXE 0x001a919c
// SYMBOL: _ZN10buzzerPlayC2ESs
buzzerPlay::buzzerPlay(std::string pwm)
    : m_isPlaying(false), m_queue(), m_thread(0)
{
    pthread_mutex_init(&m_mutex, 0);
    if (pwm == "pwm6") {
        m_exportPath = "/sys/class/pwm/pwmchip0/export";
        m_devPath = "/sys/class/pwm/pwmchip0/pwm6/enable";
        m_periodPath = "/sys/class/pwm/pwmchip0/pwm6/period";
        m_dutyCyclePath = "/sys/class/pwm/pwmchip0/pwm6/duty_cycle";
    } else if (pwm == "pwm1") {
        m_exportPath = "/sys/class/pwm/pwmchip1/export";
        m_devPath = "/sys/class/pwm/pwmchip1/pwm1/enable";
        m_periodPath = "/sys/class/pwm/pwmchip1/pwm1/period";
        m_dutyCyclePath = "/sys/class/pwm/pwmchip1/pwm1/duty_cycle";
    } else if (pwm == "pwm2") {
        m_exportPath = "/sys/class/pwm/pwmchip2/export";
        m_devPath = "/sys/class/pwm/pwmchip2/pwm2/enable";
        m_periodPath = "/sys/class/pwm/pwmchip2/pwm2/period";
        m_dutyCyclePath = "/sys/class/pwm/pwmchip2/pwm2/duty_cycle";
    } else if (pwm == "pwm3") {
        m_exportPath = "/sys/class/pwm/pwmchip3/export";
        m_devPath = "/sys/class/pwm/pwmchip3/pwm3/enable";
        m_periodPath = "/sys/class/pwm/pwmchip3/pwm3/period";
        m_dutyCyclePath = "/sys/class/pwm/pwmchip3/pwm3/duty_cycle";
    }
}

// ADDRESS: FIRMWAREEXE 0x001a97f8
// SYMBOL: _ZN10buzzerPlay4stopEv
bool buzzerPlay::stop()
{
    PthreadMutexGuard lock(m_mutex);
    while (m_queue.size()) {
        m_queue.pop();
    }
    if (m_isPlaying) {
        m_isPlaying = false;
        int fd = open(m_devPath.c_str(), O_RDWR);
        write(fd, "0", 1);
        pthread_cancel(m_thread);
    }
    return true;
}

// ============================================================
// GuiderWifi (0x00237600, 1 bound body here)
// ============================================================

// Minimal QListData/QList spelling (ff_batch11_print_wifi.cpp
// precedent): Data header ref/alloc/begin/end + sharable bitfield,
// array follows at +0x14 on ARM32; at()/size() inline as in Qt 4.8.6
// qlist.h. No out-of-line instantiation is emitted in this TU.
struct QListData {
    struct Data {
        int ref;
        int alloc;
        int begin;
        int end;
        uint sharable : 1;
        void *array[1];
    };
    Data *d;
    inline int size() const { return d->end - d->begin; }
    inline void **at(int i) const { return d->array + d->begin + i; }
};

template <typename T>
class QList : public QListData {
public:
    inline T &at(int i) const
    {
        void **ptr = QListData::at(i);
        return *reinterpret_cast<T *>(ptr);
    }
    inline int size() const { return QListData::size(); }
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;      // +0x00
    uint8_t pad_04[0x08];  // +0x04..+0x0b
    std::string s_1;       // +0x0c
    std::string s_2;       // +0x10 (getDisConnect: ldr [slot]; add #0x10)
};

class Wifi : public QObject {
public:
    void wifiApStop();
    void wifiStaStop();
    std::string getConfigCountry();
    void writeCountryToConfig(const std::string &country);
    void HotPointManager();
    QString getDisConnect();
    // Stock: QObject-derived (_ZTIN13WIFINAMESPACE4WifiE @0x3d9018 ->
    // _ZTI7QObject; _ZTVN13WIFINAMESPACE4WifiE @0x3d9028 56B sec15;
    // _ZN13WIFINAMESPACE4Wifi16staticMetaObjectE @0x3d8d20 16B).
    // Ctor @0xd3d9c: vptr+8, std::string copies @+0x08/+0x0c,
    // QString.shared_null @+0x20/+0x24, QList<wifi_ap_t> @+0x28.
    // Sibling ff_batch11_print_wifi.cpp keeps the +0x08..+0x27
    // range as pad (typed split regressed its getScanResult
    // cleanup); same spelling here. Former non-QObject +
    // QList<wifi_ap_t*> left at(i) a pointer deref the stock
    // getDisConnect @0xd6e8c never emits (slot is the value,
    // s_2 at slot+0x10).
    static const QMetaObject staticMetaObject;
    uint8_t pad_08[0x28 - 0x08];
    QList<wifi_ap_t> m_savedList; // +0x28
};
}

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog @0x6a17f0
public:
    Ui::GuiderWifi *ui;          // +0x14
    uint8_t gw_pad0[0x4c];
    WIFINAMESPACE::Wifi *m_wifi; // +0x64

    // Stock singleton _ZN10GuiderWifi14instGuiderWifiE @0x6a24e4,
    // .bss sec26, 4B OBJECT (ff_batch7_app.cpp canonical access).
    static GuiderWifi *instGuiderWifi;
    void doInitWifi();
};

// WIFINAMESPACE::Wifi::getDisConnect @0x000d6e68 (154B,
// _ZN13WIFINAMESPACE4Wifi13getDisConnectEv; near-miss here:
// 150/154B, only delta is the QString() refcount loop -- stock
// qatomic_armv6 asm emits add.w/teq.w, the __atomic builtin in
// the stub above emits narrow adds/cmp (-4B). Rebinding this VA
// under the Qt-include cflags row (real qstring.h) is the exact
// path, cf. checkAppTip note above.)
QString WIFINAMESPACE::Wifi::getDisConnect()
{
    QString ssid;
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[CURRENT]", 0, 9) != std::string::npos) {
            ssid = QString::fromAscii(m_savedList.at(i).ssid.c_str(), m_savedList.at(i).ssid.size());
            break;
        }
    }
    HotPointManager();
    return ssid;
}

// ADDRESS: FIRMWAREEXE 0x00237600
// SYMBOL: _ZN10GuiderWifi10doInitWifiEv
void GuiderWifi::doInitWifi()
{
    ui->switchWifi->setEnabled(false);
    std::string country;
    if (m_wifi) {
        country = m_wifi->getConfigCountry();
    }
    system("echo \"ctrl_interface=DIR=/var/run/wpa_supplicant\" > /etc/wpa_supplicant.conf");
    usleep(100);
    system("echo \"update_config=1\" >> /etc/wpa_supplicant.conf");
    if (m_wifi && !country.empty()) {
        m_wifi->writeCountryToConfig(country);
    }
    sync();
    ui->switchWifi->setEnabled(true);
    update();
}
