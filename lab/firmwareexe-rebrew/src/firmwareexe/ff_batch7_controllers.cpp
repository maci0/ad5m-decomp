#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>
#include <stdio.h>
#include <stddef.h>
#include <string>
#include <termios.h>

// TU boundary (consolidation review): shared thread-entrypoint /
// controller-helper TU -- definitions already in strict VA order
// 0x00049744..0x0022be34 (36 rows). It is not one class's TU: each
// free entrypoint only casts `arg` to its owner class (MainWindow,
// Settings, MoreInfo, Print, GuiderLevelPrint, Wifi/NetworkHot,
// CameraWorker) and tails its method, plus leaf helpers (Serial,
// Config getters, FanRunInfo, Utils). Splitting by owner or renaming
// to a class file would require rebrew rebinds against new .cpp
// sources (out of scope here; rebrew-functions.toml is tool-owned)
// and would break the shared stub layouts above (QDialog/Settings,
// Config, FanRunInfo, CameraWorker) only used by these rows.
// Keep as one TU; do not merge with -O0 ffsdk TUs or Qt-header TUs.
// Body sections below are grouped by owner class in strict VA order
// (MainWindow, Settings, MoreInfo, PreBuild, Serial, WIFINAMESPACE,
// Config/GetConfigFile, CameraRun/NetworkHot, Print, FanRunInfo,
// GuiderLevelPrint, Utils/CameraWorker/OutputHttp tail); the
// ConfigPtr typedef is hoisted with its class decl (no mid-TU
// typedefs in the body region). The former FanRunInfoPtr typedef
// (pointer alias, unused in this TU -- getFanInfo returns
// FanRunInfo*; struct FanRunInfoPtr wrapper lives in
// serial_object.cpp) is dropped as dead. No function crosses files:
// moving an owner group to its class TU would need rebrew rebinds.
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero
// LIBRARY rows bound here (36 FUNCTION rows: 34 RELOC + 2 EXACT,
// 564B; first-party thread-entrypoint/controller bodies, never
// LIBRARY -- std::string/QDialog helpers called below stay LIBRARY
// in their own TUs, Qt 4.8.6 is DT_NEEDED). Toolchain-archive
// probes (libstdc++.a 5/170B already LIBRARY, libc_nonshared.a
// 5/96B still untomled, libgcc.a/libsupc++.a 0; upstream source-dir
// dry-runs zlib 29/-O3, libqrencode 32/-O2, librtmp 56/-O2,
// paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY) touch none of
// this TU's VAs. Do not hand-edit toml.

extern "C" int tcflush(int fd, int queue_selector);

class MainWindow {
public:
    void mainStartUncompress();
    void doFacadeOpenStreamer();
    void doFacadeStopStreamer();
    void readyKlipper();
};

class SerialObject {
public:
    void homeManager(bool x, bool y, bool z);
};

// Canonical QDialog/QWidget/QObject stub chain per settings_ui.cpp
// (stub QObject 8B: vptr+d_ptr; _ZTI8Settings base _ZTI7QDialog,
// SMO superdata QDialog::staticMetaObjectE). Stock _ZTV8Settings
// @0x3d5f10 (264B OBJECT .rodata): slots 0-4 metaObject
// @0x267cdd/qt_metacast @0x268125/qt_metacall @0x268151/D1
// @0x7d24d/D0 @0x7d431, slot5 event = UND QWidget::event @0x2f33c,
// slot6 eventFilter = UND QDialog::eventFilter @0x31f34, slots
// 7-11 QObject UNDs, slot12 devType @0x2f668, slot13 = UND
// QDialog::setVisible @0x31c1c -- so QDialog must
// NOT redeclare qt_metacast/qt_metacall (would append new slots);
// settings_ui.cpp's QDialog declares only eventFilter. Head pad
// shrinks to 0x0c so m_serial stays +0x14 and ui +0x18
// (settings_ui.cpp / ff_batch8_settings_ui.cpp Ui_Settings* ui) --
// the former flat pad0[0x14] QDialog hid ui@+0x18 entirely.
// pthreadGoHome touches only m_serial@+0x14, so codegen is unchanged.
class QEvent;
class QTimerEvent;
class QChildEvent;
class QObjectData;
// Canonical QMetaObject stub per moc_serial_object.cpp/settings_ui.cpp
// (16B, 4 words; _ZN7QObject16staticMetaObjectE @0x6a14b8 OBJECT 16 .bss
// sec26). Former QMetaObjectStub* return + qt_metacall(int,...) mangled
// _ZN7QObject11qt_metacallEiPPv, contradicting stock UND
// _ZN7QObject11qt_metacallEN11QMetaObject4CallEiPPv and every sibling TU;
// QDialog's redeclaration then added new vtable slots instead of
// overriding slots 1/2. Decl-only here (no body calls either), so
// anchored codegen is unchanged.
struct QMetaObject {
    const QMetaObject *superdata;
    const char *stringdata;
    const unsigned int *data;
    const void *extraData;
    enum Call { InvokeMetaMethod, ReadProperty, WriteProperty,
                ResetProperty, QueryPropertyDesignable,
                QueryPropertyScriptable, QueryPropertyStored,
                QueryPropertyEditable, QueryPropertyUser, CreateInstance };
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};
class QObject {
public:
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *_clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    QObjectData *d_ptr; // +0x04 (QObject 8B on ARM32)
};
class QWidget : public QObject {
public:
    virtual int devType() const; // slot12 (_ZNK7QWidget7devTypeEv UND @0x2f668)
};
class QDialog : public QWidget {
public:
    // Stock slot6 (@0x31f34 UND _ZN7QDialog11eventFilter...);
    // qt_metacast/qt_metacall are inherited overrides (slots 1/2),
    // as in settings_ui.cpp -- redeclaring them here appended slots.
    // setVisible is QDialog's override at slot13: _ZTV8Settings
    // @0x3d5f10 word15 (@0x31c1c) == UND _ZN7QDialog10setVisibleEb
    // (.symtab), not QWidget::setVisible (UND @0x30cb4, QWidget's
    // own slot in its vtable). Declaring it on QWidget here mangled
    // _ZN7QWidget10setVisibleEb, contradicting the stock UND; no
    // body in this TU calls it, so slot13 identity only.
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void setVisible(bool visible); // slot13 override
};
class Settings : public QDialog {
public:
    uint8_t pad0[0x0c];                 // +0x08..+0x13 (QWidget head pad)
    SerialObject *m_serial;             // +0x14
    struct Ui_Settings *ui;             // +0x18 (settings_ui.cpp Ui_Settings*)
    void saveCfg();
    void doStartShaper();
    void doAutoCalibrationMesh();
    void doStartPidCalibrate();
    void sig_homeFinished();
};

class MoreInfo {
public:
    void doShaperCalibrateX();
    void doShaperCalibrateY();
    void pthreadDoPidCalibrate();
};

class GuiderLevelPrint {
public:
    void saveCfg();
    void doStartShaper();
    void doAutoCalibrationMesh();
};

class Print {
public:
    void doAutoCalibration();
    void doPreparation();
    void sig_preparationFinished();
    int do3MfPrintFile();
    void endUncompress(int ret);
};

class PreBuild {
public:
    void startUncompress();
    void sig_endUncompress();
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp: one pthread_mutex_t (24B on ARM32).
// Replaces the former empty stub (same &m_mutex offsets everywhere:
// Config +0x2f0, FanRunInfo +12, CameraWorker +0x38c are all 4-aligned).
class Mutex {
public:
    pthread_mutex_t m_mutex;
    void lock();
    void unlock();
};

// Canonical per ffsdk.cpp MutexLocker (ctor init-list stores
// m_mutex; sole member Mutex* @+0x00; declaring ctor/dtor here
// emits no bodies, only &m_mutex caller codegen in getFanInfo).
class MutexLocker {
public:
    Mutex *m_mutex;
    MutexLocker(Mutex *m);
    ~MutexLocker();
    void lock();
    void unlock();
    Mutex *mutex() const;
};
}

// Slot spellings per canonical Config layout in
// ff_batch8_config_get.cpp (ff_batch9_config_str.cpp flat copy):
// m_lastDomainSyncMs is `long long` there (8B @+0x288, callers
// pass int64 args directly); this TU's prior `int64_t` mangled
// getLastDomainSyncMs() identically (return type unmangled) but
// diverged from the canonical spelling. int64_t kept for the
// return so the bound symbol stays _ZN6Config19getLastDomainSyncMsEv.
class Config {
public:
    uint8_t pad0[0x288];
    long long m_lastDomainSyncMs; // +0x288 (canonical ff_batch8_config_get.cpp)
    uint8_t pad1[0x18];
    bool m_updateTestEnv;       // +0x2a8
    bool m_manualEnvLock;       // +0x2a9
    uint8_t pad2[0x46];
    ffsdk::Mutex m_mutex;       // +0x2f0

    static Config *getInstance();
    bool getUpdateTestEnv();
    bool getManualEnvLock();
    int64_t getLastDomainSyncMs();
};

typedef Config *ConfigPtr;
class GetConfigFile {
public:
    Config *m_cfg;
    ConfigPtr getConfig();
};

class Serial : public QObject {
public:
    // Canonical full layout per defining TU ff_batch10_serial_qtlog.cpp
    // (Serial(dev,s2,s3) @0xb2dc8; _ZTI6Serial base _ZTI7QObject,
    // _ZTV6Serial @0x3d7b80 56B): QObject head vptr@+0x00/d_ptr@+0x04
    // place m_fd at +0x08 (tcflush @0xb2eac: ldr r0,[r0,#8]). Tail
    // spelled identically to ff_batch9_dtors_extra.cpp/ff_batch8_app_helpers.cpp
    // (m_oldTermios restored by Serial::close() @0xb3080: add.w r2,r4,#0x18,
    // ldr r3,[r0,#8]; m_buf/+0x94 counters per recv @0xb41f0; m_fdSet
    // pair per recvLine @0xb3844; m_shutDown @+0xa8 per flashforge_ui.cpp):
    // sizeof(Serial)==0xac (decl-only tail here; this TU touches only m_fd).
    int m_fd;                    // +0x08
    std::string m_dev;           // +0x0c
    std::string m_s2;            // +0x10
    std::string m_s3;            // +0x14
    struct termios m_oldTermios; // +0x18 (60B)
    struct termios m_newTermios; // +0x54 (60B)
    char *m_buf;                 // +0x90
    int m_bufSize;               // +0x94 (ctor init 4096)
    int m_bufPos;                // +0x98 (recv consumed offset)
    int m_bufLen;                // +0x9c (recv buffered length)
    int m_fdSet0;                // +0xa0 (fd_set word 0, init 5)
    int m_fdSet1;                // +0xa4 (fd_set word 1)
    int m_shutDown;              // +0xa8
    void tcflush();
    // Evidenced int returns per .symtab (_ZN6Serial5closeEv @0xb3080
    // stores -1 to m_fd/returns 0; _ZN6Serial4openEv @0xb3720 returns
    // 0 on already-open) and defining TU ff_batch10_serial_qtlog.cpp.
    // Former void close()/bool open() misstated both; reopen
    // @0xb3830 tails bl #0xb3080 then b.w #0xb3720 with no bool
    // conversion (no adds/it/movne on the result), so reopen
    // returns int verbatim; former bool reopen()/bool open()
    // forced a conversion that broke the tail call (11B vs 18B).
    int close();
    int open();
    int reopen();
};

// Offset pins (fail compile on drift; emit no code): tcflush
// ldr [r0,#8] @0xb2eac, close termios add #0x18 @0xb308a,
// setShutDown store +0xa8 (flashforge_ui.cpp).
// NOTE (layout review): pins cover m_fd/m_oldTermios/m_shutDown
// only; m_dev(+0x0c)/m_s2(+0x10)/m_s3(+0x14) and the termios pair
// are decl-only here (this TU touches m_fd only), so their
// offsets follow the defining TU ff_batch10_serial_qtlog.cpp
// spelling above, not a pin in this TU. -Winvalid-offsetof fires
// on polymorphic Serial (GCC 4.9); warning only, pins hold.
typedef char serial_assert_m_fd[(offsetof(Serial, m_fd) == 0x08) ? 1 : -1];
typedef char serial_assert_oldTermios[(offsetof(Serial, m_oldTermios) == 0x18) ? 1 : -1];
typedef char serial_assert_m_shutDown[(offsetof(Serial, m_shutDown) == 0xa8) ? 1 : -1];
typedef char serial_assert_size[(sizeof(Serial) == 0xac) ? 1 : -1];

// Canonical layout per ff_batch8_ui_dialogs.cpp/ff_batch9_struct_dtors2.cpp
// (ctor @0xf8378: m_dev "/dev/video0" @+0x00, m_fd -1 @+0x04, sizeof 8).
// This TU only calls stopMjpgStreamer(); spelling members is
// codegen-neutral (no member access/allocation here).
struct CameraRun {
    std::string m_dev; // +0x00
    int m_fd;          // +0x04
    void stopMjpgStreamer();
};

struct Utils {
    static bool isThreadExists(unsigned long tid);
};

struct OutputHttp {
    // server_early_exit @0x22be34: str r3,[r4,#8] (rebrew asm show
    // 0x22be34) clears the int flag at +0x08; flashforge_ui.cpp
    // OutputHttp::getUserBufferInfo @0x22be2c returns m_userBufferInfo
    // at +0x1c (ldr r0,[r0,#0x1c]). Head slots +0x00/+0x04 are
    // unattested pointer-width slots in both TUs -- kept as the
    // evidenced 8B head; +0x1c tail is decl-only here (no codegen).
    uint8_t pad[8];
    int m_running;     // +0x08
    uint8_t pad2[0x10]; // +0x0c..+0x1b
    void *m_userBufferInfo; // +0x1c (flashforge_ui.cpp OutputHttp)
    void *getUserBufferInfo();
    void getHttPrivateData();
};

class FanRunInfo {
public:
    // Canonical 12 flag bytes per ff_batch7_extra.cpp (ctor clears
    // all but +0x04/+0x0a; chamberFan @+0x02 and light @+0x04 are
    // the cross-TU-evidenced names there, and tvocFanOn @+0x0a is
    // spelled identically in ff_batch7_extra.cpp, flashforge_ui.cpp,
    // serial_object.cpp and ff_batch10_o0_sdk_o2.cpp FanRunInfo).
    // This TU only locks m_mutex and returns this; offsets unchanged.
    bool b0;         // +0x00
    bool b1;         // +0x01
    bool chamberFan; // +0x02
    bool b3;         // +0x03
    bool light;      // +0x04
    bool b5;         // +0x05
    bool b6;         // +0x06
    bool b7;         // +0x07
    bool b8;         // +0x08
    bool b9;         // +0x09
    bool tvocFanOn;  // +0x0a (b10)
    bool b11;
    ffsdk::Mutex m_mutex; // +12
    FanRunInfo *getFanInfo();
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void startWifiNoNetMonitor();
    void doWifiNoNetMonitor() __attribute__((noreturn));
    void scan();
    void wifiApStart();
    void checkAndSetWifiCountry();
};

void *pthreadWifiNoNetMonitor(void *arg);
void *pthreadScanWifi(void *arg);
}

class NetworkHot : public QDialog {
public:
    // Canonical per ff_batch11_mainwindow.cpp / ff_batch7_dtors.cpp
    // (_ZTI10NetworkHot base _ZTI7QDialog): QDialog head is 0x14 on
    // real Qt (QObject 8B + QWidget/QDialog pad), so m_wifi stays
    // +0x14 (startApThread @0x10d5c8: ldr r0,[r0,#0x14], verified
    // via rebrew asm show 0x10d5c8). Stub QDialog head is 8B, so
    // pad0[0x0c] brings m_wifi to +0x14 (settings_ui.cpp Settings
    // head pattern).
    uint8_t pad0[0x0c];                 // +0x08..+0x13
    WIFINAMESPACE::Wifi *m_wifi; // +0x14
    void pthreadApThreadEnd();
};

// Canonical owner is InputCamera (camera_ui.cpp, QObject-derived,
// _ZTV11InputCamera @0x3e5c70). This TU only reaches the tail
// slots below; the 0x388 pad is the evidenced InputCamera head
// (m_streamFlag +0x34c, m_runningMutex +0x370, then exited pair).
// Renaming to InputCamera here would collide with the QObject
// base layout at +0x00..0x14 (pad still 0x388, offsets unchanged);
// keep projection name CameraWorker (free-entrypoint arg owner)
// and canonical member names m_cameraThreadExited/m_exitMutex.
class CameraWorker {
public:
    // cameraThreadCancelCleanup (0x0021dfa4) proven against
    // InputCamera: add.w r5,r0,#0x38c (ffsdk::Mutex lock 0x278e38),
    // strb.w #1,[r4,#0x388], unlock via 0x278e74 tail. Same pair as
    // InputCamera::setCameraThreadExited (0x21df68: add.w #0x38c +
    // strb [r5,#0x388]) / getCameraThreadExited (0x21df88: ldrb
    // [r4,#0x388]) in camera_ui.cpp. Members are that proven
    // InputCamera tail (camera_ui.cpp:412-414).
    uint8_t pad[0x388];
    bool m_cameraThreadExited; // +0x388
    uint8_t pad2[3];
    ffsdk::Mutex m_exitMutex;  // +0x38c
};

// ============================================================
// Free thread entrypoints and hardware helpers (grouped by owner)
// ============================================================

// --- MainWindow entrypoints (0x00049744..0x00054f2c) ---
// ADDRESS: FIRMWAREEXE 0x00049744
void *pthreadCheckKlipperStart(void *arg)
{
    system("/opt/klipper/start.sh &");
    sleep(10);
    static_cast<MainWindow *>(arg)->readyKlipper();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000502d4
void *facadeOpenStreamer(void *arg)
{
    static_cast<MainWindow *>(arg)->doFacadeOpenStreamer();
    pthread_exit(0);
}

// ADDRESS: FIRMWAREEXE 0x00051830
void *facadeStopStreamer(void *arg)
{
    static_cast<MainWindow *>(arg)->doFacadeStopStreamer();
    pthread_exit(0);
}

// ADDRESS: FIRMWAREEXE 0x00054f2c
void *pthreadMainUncompress(void *arg)
{
    static_cast<MainWindow *>(arg)->mainStartUncompress();
    return 0;
}

// --- Settings entrypoints (0x00075440..0x0007d240) ---
// ADDRESS: FIRMWAREEXE 0x00075440
void *pthreadGoHome(void *arg)
{
    Settings *s = static_cast<Settings *>(arg);
    s->m_serial->homeManager(true, true, true);
    sleep(1);
    s->sig_homeFinished();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0007adc4
void *pthreadSaveCfg(void *arg)
{
    static_cast<Settings *>(arg)->saveCfg();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0007b644
void *pthreadShaperXY(void *arg)
{
    static_cast<Settings *>(arg)->doStartShaper();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0007cefc
void *pthreadSettingsCalibration(void *arg)
{
    static_cast<Settings *>(arg)->doAutoCalibrationMesh();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0007d240
void *pthreadPidCalibrate(void *arg)
{
    static_cast<Settings *>(arg)->doStartPidCalibrate();
    return 0;
}

// --- MoreInfo entrypoints (0x0008fbb4..0x00090af0) ---
// ADDRESS: FIRMWAREEXE 0x0008fbb4
void *pthreadShaperX(void *arg)
{
    static_cast<MoreInfo *>(arg)->doShaperCalibrateX();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0008fc34
void *pthreadShaperY(void *arg)
{
    static_cast<MoreInfo *>(arg)->doShaperCalibrateY();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00090af0
void *pthreadPIDCalibrate(void *arg)
{
    static_cast<MoreInfo *>(arg)->pthreadDoPidCalibrate();
    return 0;
}

// --- PreBuild entrypoint + leaf helper (0x0009ae30..0x000a240c) ---
// ADDRESS: FIRMWAREEXE 0x0009ae30
void *pthreadUncompressPrebuild(void *arg)
{
    PreBuild *p = static_cast<PreBuild *>(arg);
    p->startUncompress();
    p->sig_endUncompress();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000a240c
uint64_t getDeviceCapability()
{
    return 1ULL;
}

// --- Serial helpers (0x000b2eac..0x000b5810) ---
// ADDRESS: FIRMWAREEXE 0x000b2eac
void Serial::tcflush()
{
    ::tcflush(m_fd, 2);
}

// ADDRESS: FIRMWAREEXE 0x000b3830
int Serial::reopen()
{
    close();
    return open();
}

// ADDRESS: FIRMWAREEXE 0x000b5810
void *pthreadAsyncRecv(void *)
{
    return 0;
}

// --- WIFINAMESPACE::Wifi (0x000d8ac8..0x000db7bc) ---
// ADDRESS: FIRMWAREEXE 0x000d8ac8
void WIFINAMESPACE::Wifi::checkAndSetWifiCountry()
{
    startWifiNoNetMonitor();
}

// ADDRESS: FIRMWAREEXE 0x000d919c
void *WIFINAMESPACE::pthreadWifiNoNetMonitor(void *arg)
{
    if (arg)
        static_cast<Wifi *>(arg)->doWifiNoNetMonitor();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000db7bc
void *WIFINAMESPACE::pthreadScanWifi(void *arg)
{
    static_cast<Wifi *>(arg)->scan();
    return 0;
}

// --- Config singleton getters + GetConfigFile (0x000ecb68..0x000f8368) ---
// ADDRESS: FIRMWAREEXE 0x000ecb68
bool Config::getUpdateTestEnv()
{
    m_mutex.lock();
    bool v = m_updateTestEnv;
    m_mutex.unlock();
    return v;
}

// ADDRESS: FIRMWAREEXE 0x000ecb84
bool Config::getManualEnvLock()
{
    m_mutex.lock();
    bool v = m_manualEnvLock;
    m_mutex.unlock();
    return v;
}

// ADDRESS: FIRMWAREEXE 0x000ecd5c
int64_t Config::getLastDomainSyncMs()
{
    m_mutex.lock();
    int64_t v = m_lastDomainSyncMs;
    m_mutex.unlock();
    return v;
}

// ADDRESS: FIRMWAREEXE 0x000f8368
ConfigPtr GetConfigFile::getConfig()
{
    m_cfg = Config::getInstance();
    return m_cfg;
}

// --- CameraRun / NetworkHot AP (0x000f851c..0x0010d5c8) ---
// ADDRESS: FIRMWAREEXE 0x000f851c
void CameraRun::stopMjpgStreamer()
{
    system("killall mjpg_streamer");
}

// ADDRESS: FIRMWAREEXE 0x0010d5c8
void *startApThread(void *arg)
{
    NetworkHot *n = static_cast<NetworkHot *>(arg);
    n->m_wifi->wifiApStart();
    sleep(3);
    n->pthreadApThreadEnd();
    return 0;
}

// --- Print entrypoints (0x0012fda4..0x00140c74) ---
// ADDRESS: FIRMWAREEXE 0x0012fda4
void *pthreadBuildMeshCalibration(void *arg)
{
    static_cast<Print *>(arg)->doAutoCalibration();
}

// ADDRESS: FIRMWAREEXE 0x0013eb6c
void *pthreadUncompressPrint(void *arg)
{
    Print *p = static_cast<Print *>(arg);
    p->endUncompress(p->do3MfPrintFile());
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00140c74
void *pthreadPreparation(void *arg)
{
    Print *p = static_cast<Print *>(arg);
    p->doPreparation();
    p->sig_preparationFinished();
    return 0;
}

// --- FanRunInfo (0x00184b70) ---
// ADDRESS: FIRMWAREEXE 0x00184b70
FanRunInfo *FanRunInfo::getFanInfo()
{
    ffsdk::MutexLocker locker(&m_mutex);
    return this;
}

// --- GuiderLevelPrint entrypoints (0x00190c2c..0x00195a28) ---
// ADDRESS: FIRMWAREEXE 0x00190c2c
void *pthreadGuiderSaveCfg(void *arg)
{
    static_cast<GuiderLevelPrint *>(arg)->saveCfg();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00191bd4
void *pthreadGuiderShaperXY(void *arg)
{
    static_cast<GuiderLevelPrint *>(arg)->doStartShaper();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00195a28
void *pthreadGuiderCalibration(void *arg)
{
    static_cast<GuiderLevelPrint *>(arg)->doAutoCalibrationMesh();
    return 0;
}

// --- Utils / CameraWorker / OutputHttp tail (0x00216f0c..0x0022be34) ---
// ADDRESS: FIRMWAREEXE 0x00216f0c
bool Utils::isThreadExists(unsigned long tid)
{
    if (!tid)
        return false;
    return pthread_kill(tid, 0) != ESRCH;
}

// ADDRESS: FIRMWAREEXE 0x0021dfa4
void cameraThreadCancelCleanup(void *arg)
{
    if (!arg)
        return;
    CameraWorker *w = static_cast<CameraWorker *>(arg);
    w->m_exitMutex.lock();
    w->m_cameraThreadExited = true;
    w->m_exitMutex.unlock();
}

// ADDRESS: FIRMWAREEXE 0x0022be34
void server_early_exit(OutputHttp *http, int fd)
{
    if (fd >= 0)
        close(fd);
    if (http)
        http->m_running = 0;
}
