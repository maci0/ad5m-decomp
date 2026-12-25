#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <time.h>
#include <errno.h>
#include <pthread.h>
#include <termios.h>

// TU layout (consolidated): single -O2 (project-default) batch TU; all
// class decls hoisted above, anchored bodies in strict VA order grouped
// by owning class cluster (MqttManager::MqttCallback 0x43004,
// MainWindow/cameraOpThread 0x4583c..0x524ac, PreBuild 0x9f494,
// SerialObject 0xb6670, NetworkWifi 0xdc76c, Config/GetConfigFile
// 0xecb18..0xf8358, SelectFilament/LoadFilament 0x119654..0x11b90c,
// FanRunInfo 0x184b3c..0x184b60, GuiderFilament 0x18d88c,
// MachineInfo 0x19ed7c, ChangeFilament 0x1a6a58, VideoNetwork
// 0x20f8f0..0x20f904, OssLogUploader 0x25d71c). STT_FILE provenance
// (cpp_elf_import.py tus): MainWindow x2 + cameraOpThread ->
// mainWindow.cpp; PreBuild -> preBuild.cpp; SerialObject ->
// SerialObject.cpp; NetworkWifi -> networkWifi.cpp; Config +
// GetConfigFile x2 -> Config.cpp/GetConfigFile.cpp;
// SelectFilament x2 -> selectFilament.cpp; LoadFilament x2 ->
// loadFilament.cpp; FanRunInfo x2 -> fanRunInfo.cpp;
// GuiderFilament -> guiderFilament.cpp; MachineInfo ->
// machineInfo.cpp; ChangeFilament -> changeFilament.cpp;
// VideoNetwork x2 -> videoNetwork.cpp; OssLogUploader ->
// OssLogUploader.cpp; MqttCallback dtor -> mqttManager.cpp.
// moc_* bodies for these classes live in the moc_* TUs
// (moc_meta_object/moc_metacall/moc_metacast) and
// ff_batch9_mocNN.cpp - do not fold them in here. All 22 rows
// share identical -O2 cflags (rebrew-functions.toml); bodies are
// already grouped by class below with stubs hoisted once.
// Consolidation (2026-12-15, AUTO_FIX): Config/GetConfigFile/
// FanRunInfo/VideoNetwork/OssLogUploader decl block moved after
// the NetworkWifi decl (was before SerialObject, ahead of its
// body-VA position); decl order now follows body VA order for
// those clusters. No VA/body/flag moved; rebrew test 22 RELOC.
// Cross-file split needs `rebrew source rehome` (writes
// rebrew-functions.toml, outside this lane): re-probed 2026-12-14
// (rebrew 6.154.0) -- qualified form `0x0004583c=<this file>`
// refuses "does not define MainWindow::startPolarCloud", but the
// short-name form `0x0004583c=<this file>:startPolarCloud`
// dry-runs as a no-op (same-file), and `:startPolarCloud` to a
// scratch copy of this TU also dry-runs -- discovery works for
// single-word methods (MainWindow/cameraOpThread/getVSInfo-
// Filament/changeUIForWIFIConnected/Config-free rows; nested/
// ctor/dtor rows such as MqttCallback D0 refuse even short-name).
// A real split still needs rehome writes plus flag-compatible
// target TUs (mainWindow.cpp etc. are outside this lane), so no
// VA moved here. Bodies/flags unchanged. Do not merge with -O0
// ffsdk/OSS TUs.
// Note: the inline mqtt::callback stubs below also emit 5 weak
// paho-mqtt-cpp LIBRARY rows (toml VAs 0x00042fd8..0x00042fe8, 2B EXACT
// each; D1/D2 share the 0x00042fd8 row) plus callback D0 @0x00043010
// (12B RELOC), all bound in lib_batch8_mqttpp.cpp — they are
// not first-party rows of this TU; do not rebind them here.
// Re-probed 2026-12-14 (rebrew 6.154.0, default flags): match-lib
// --dry-run matches 29 incl. those 6 mqtt rows + MqttCallback D2
// @0x00042ff8/D0 @0x00043004 (first-party, bound here/flashforge_ui)
// and FanRunInfo/VideoNetwork dtors bound in dtors TUs — correct
// LIBRARY/FUNCTION split, no VA is mis-tagged from this TU.
// Re-probed 2026-12-14 (AUTO_FIX, rebrew 6.154.0, bound -O2):
// match-lib --dry-run matches 21 (6 EXACT + 15 RELOC, 668B) = the
// 6 mqtt::callback LIBRARY rows above + MqttCallback D2/D0 +
// 13 bound FUNCTION rows; the remaining bound FUNCTION rows
// (getConfigFile, SelectFilament/LoadFilament/GuiderFilament/
// ChangeFilament confirmType variants, MachineInfo slot_debug)
// do not match-lib, correctly not LIBRARY. 0 new.
// Re-verified 2026-12-15 (AUTO_FIX): `rebrew test` on this TU
// reports all 22 bound rows RELOC (incl. getConfigFile and the
// confirmType/slot_debug rows above) -- no NEAR_MATCHING rows
// remain under the bound -O2 flags; the former NEAR_MATCHING
// note for those rows is stale and superseded by this probe.

// Qt::ConnectionType stub only in no-Qt mode; in Qt mode the
// <QtCore/QString> include below pulls qnamespace.h defining it
// (former unconditional stub broke Qt-mode build: multiple
// definition of enum Qt::ConnectionType).
#if !(defined(__has_include) && __has_include(<QtCore/QMutex>) && __has_include(<QtCore/QString>))
namespace Qt { enum ConnectionType { AutoConnection = 0 }; }
#else
#include <QtCore/QString>
#endif
class QObject {
public:
    void *m_d; // +0x04 d_ptr: stock QObject is 8B (vptr+d_ptr, _ZTI7QObject
               // @0x6a14d8 sec26 8B base-of-everything; moc_ui_signals.cpp
               // sizeof(QObject)==8 typedef). Was vptr-only 4B, forcing
               // downstream pads to grow 4B vs canonical headers.
    QObject(QObject *parent = 0);
    virtual ~QObject();
    // Real Qt 4.8.6: connect(..., Qt::ConnectionType) UND
    // _ZN7QObject7connectEPKS_PKcS1_S3_N2Qt14ConnectionTypeE; int
    // mangled to a phantom. Enum passes as int (default 0=Auto).
    static bool connect(const QObject *sender, const char *signal, const QObject *receiver, const char *member, Qt::ConnectionType type = Qt::AutoConnection);
    static bool disconnect(const QObject *sender, const char *signal, const QObject *receiver, const char *member);
    void moveToThread(class QThread *thread);
};

class QThread : public QObject {
public:
    enum Priority { IdlePriority = 0, NormalPriority = 7 };
    // No m_d member: stock `new QThread(0)` allocates 8B (startPolarCloud
    // @0x45852 movs r0,#8), i.e. sizeof(QThread)==sizeof(QObject)==8; the
    // d_ptr is QObject::m_d.
    QThread(QObject *parent = 0);
    // Real Qt 4.8.6: start(QThread::Priority) UND
    // _ZN7QThread5startENS_8PriorityE; int mangled to a phantom.
    void start(Priority priority = NormalPriority);
};

class QTimer : public QObject {
public:
    void stop();
    static void singleShot(int msec, QObject *receiver, const char *member);
};

// Real Qt 4.8.6 QMutex/QString (single pointer each, 4B on ARM32;
// qmutex.h/qstring.h) when built with the Qt include path; stub
// fallback preserves RELOC matches under the default no-Qt cflags.
// Stub layouts match the real headers (sizeof==4), so SerialObject
// m_vsMutex at +0x1c8 is unchanged.
#if defined(__has_include) && __has_include(<QtCore/QMutex>) && __has_include(<QtCore/QString>)
#include <QtCore/QMutex>
#include <QtCore/QString>
#else
class QMutex {
public:
    void lock();
    void unlock();
private:
    void *d;
};

class QString {
public:
    void *d;
    ~QString();
    QString &operator=(const QString &other);
};
#endif

class QWidget : public QObject {
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void v9(); virtual void v10(); virtual void v11();
    virtual void setVisible(bool visible); // +0x34
    bool close();
    void update();
    void setEnabled(bool enable);
};
// Btn/label slots inherit QWidget::setVisible; only pointer type named.
class QPushButton : public QWidget {};
class QToolButton : public QWidget {}; // Qt 4.8.6 QToolButton (ff_batch11_mainwindow.cpp Ui_MainWindow btnNext08)
class QLabel : public QWidget {};
// Stock MachineInfo/MoreInfo base (ff_batch11_moreinfo.cpp:
// _ZTI11MachineInfo/_ZTI8MoreInfo -> _ZTI7QDialog). Empty stub here:
// adds no data members; derived pads below use sizeof(QDialog) so
// ui/m_backTimer offsets are unchanged now QObject stub is 8B.
class QDialog : public QWidget {};
// Stock MainWindow base is QMainWindow: _ZTI10MainWindow @0x3d47fc
// (12B .rodata sec15) base slot -> _ZTI11QMainWindow @0x6a12f8
// (ff_batch11_mainwindow.cpp / moc_metacall.cpp canonical). Empty
// placeholder: no data members or virtuals added, so MainWindow pad0
// offsets and ui->setVisible/update() slots below are unchanged.
class QMainWindow : public QWidget {};

class QApplication : public QObject {
public:
    virtual ~QApplication();
};

namespace ffsdk {
// Canonical layout per ffsdk.cpp (ff_batch8_config_get.cpp): one
// pthread_mutex_t (24B on ARM32). Memberful stub keeps sizeof(Mutex)
// honest; member offsets in Config/FanRunInfo below are unchanged.
class Mutex {
public:
    pthread_mutex_t m_mutex; // +0x00
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
}

namespace Json {
// Canonical size 24B (ff_batch8_config_get.cpp pad[0x18]; full class
// in jsoncpp.cpp). The former memberless stub was 1B and only landed
// Config::m_mutex at +0x2f0 via pad1 arithmetic below.
class Value {
public:
    uint8_t pad[0x18];
    bool isMember(const char *key) const;
    Value &operator[](const char *key);
    uint64_t asUInt64() const;
};
}

extern bool qRegisterResourceData(int version, const unsigned char *tree, const unsigned char *name, const unsigned char *data);
extern bool qUnregisterResourceData(int version, const unsigned char *tree, const unsigned char *name, const unsigned char *data);
// No qt_resource_*_res/lang *exported* globals exist in .symtab.
// Verified (readelf -sW firmwareExe): two TU-local triples in .rodata
// (sec15) -- qrc_resource: _ZL16qt_resource_data @0x3e8330 (1750870B),
// _ZL16qt_resource_name @0x593a88 (10954B), _ZL18qt_resource_struct
// @0x596554 (6356B); qrc_language: _ZL16qt_resource_data @0x597e28
// (468602B), _ZL16qt_resource_name @0x60a4a4 (664B),
// _ZL18qt_resource_struct @0x60a73c (238B). Each _data array ends
// 2B before its _name array (0x593a86/0x60a4a2).

extern "C" int curl_global_init(long flags);
extern "C" void curl_global_cleanup();

// Minimal shared_ptr stub: project cflags have no -std=gnu++11, so
// <memory> shared_ptr is unavailable. Mangled names in the firmware binary:
// _ZN4mqtt8callback15message_arrivedESt10shared_ptrIKNS_7messageEE,
// _ZN4mqtt8callback17delivery_completeESt10shared_ptrINS_14delivery_tokenEE.
namespace std {
template <typename T> class shared_ptr {};
}

namespace mqtt {
class message;
class delivery_token;
class callback {
public:
    // Inline-empty: original weak stubs are 2B `bx lr`; non-inline
    // decls make MqttCallback D1/D0 non-trivial (32B vs 2B/12B).
    virtual ~callback() {}
    virtual void connected(const std::string &) {}
    virtual void connection_lost(const std::string &) {}
    // By value: firmwareExe _ZN4mqtt8callback15message_arrivedESt10shared_ptrIKNS_7messageEE
    // (no RK prefix); const-ref mangled ERKSt... and matched no symbol.
    virtual void message_arrived(std::shared_ptr<const message>) {}
    virtual void delivery_complete(std::shared_ptr<delivery_token>) {}
};
}

class MqttManager : public QObject { // _ZTI11MqttManager base _ZTI7QObject (include/classes/MqttManager.h); outer class holds no members/bodies here, nested MqttCallback layout unchanged
public:
    // _ZTIN11MqttManager12MqttCallbackE @0x39842c base=0x398180
    // (_ZTIN4mqtt8callbackE); _ZTVN11MqttManager12MqttCallbackE
    // @0x398320 slots D1/D0/connected/connection_lost/
    // message_arrived/delivery_complete. Vtable slot 2 (connected)
    // points at mqtt::callback::connected @0x42fdd: no
    // MqttCallback::connected symbol exists in .symtab, so the
    // derived class does not override it. message_arrived/
    // delivery_complete are by value (ESt10shared_ptr..., checked
    // against _ZN11MqttManager12MqttCallback15message_arrivedESt10shared_ptrIKN4mqtt7messageEE
    // @0x42bf0 and ...17delivery_completeESt10shared_ptrIN4mqtt14delivery_tokenEE
    // @0x3d1c8); const-ref decls mangled ERKSt... and matched nothing.
    class MqttCallback : public mqtt::callback {
    public:
        void connection_lost(const std::string &);
        void message_arrived(std::shared_ptr<const mqtt::message>);
        void delivery_complete(std::shared_ptr<mqtt::delivery_token>);
        virtual ~MqttCallback();
    };
};

// ============================================================
// Class declarations (hoisted; bodies below in VA order)
// ============================================================

struct VirtualSdcardInfo {
    bool b0;
    bool b1;
    uint8_t pad[2];
    std::string name; // +4
    float f8;         // +8
    int i12;          // +12
    int i16;          // +16
};
class SerialObject : public QObject { // _ZTI12SerialObject base _ZTI7QObject @0x6a14d8 (include/classes/SerialObject.h)
public:
    // Head split per canonical serial_object.cpp / ff_batch8_settings_ui.cpp:
    // m_homedStatus bool +0x1b0 (setHomedStatus); pad end unchanged.
    // pad0 is sized via sizeof(QObject) (8B stub); getVSInfoFilament
    // offsets are unchanged.
    uint8_t pad0[0x1b0 - sizeof(QObject)];
    bool m_homedStatus;     // +0x1b0 (serial_object.cpp)
    uint8_t pad0b[0x03];    // +0x1b1..+0x1b3
    VirtualSdcardInfo m_vsInfo; // +0x1b4 (20 bytes -> 0x1c8)
    QMutex m_vsMutex;           // +0x1c8

    void getVSInfoFilament(VirtualSdcardInfo &out);
};

// Canonical layout per polar_flash_client.cpp PolarClient (ctor
// @0x15f36c; sizeof 0x110 via _Znwj there). Stub QObject above is
// 8B (vptr+d_ptr), so no pad_head: m_downloadFile lands +0x08.
class DownLoadFile;
class PolarClient : public QObject {
public:
    DownLoadFile *m_downloadFile;    // +0x08 (polar_flash_client.cpp canonical;
                                     // ctor str 0 @0x15f48a, null-checked passed
                                     // as this to abortDownloadFile @0x16792e)
    bool m_downloadFileFlag;         // +0x0c (polar_flash_client.cpp canonical;
                                     // ctor strb 0 @0x15f5f6, byte test
                                     // @0x167892 gates that abort call)
    std::string strings_0x10[2];     // +0x10/+0x14 (empty-rep @0x15f384/0x15f388)
    std::string m_printerJobId;      // +0x18 (polar_flash_client.cpp canonical;
                                     // empty-rep @0x15f38a; setPolarPrinterJobId
                                     // @0x1625a0 locks m_jobMutex +0x74 then
                                     // assigns at +0x18 @0x162642)
    bool m_printingFlag;             // +0x1c (polar_flash_client.cpp canonical;
                                     // ctor strb 0 @0x15f488; setPrintingFlag stores here)
    uint8_t pad1d[0x03];             // +0x1d..+0x1f
    int m_currentJobState;           // +0x20 (polar_flash_client.cpp canonical;
                                     // ctor str 0 @0x15f484; statusUpdate stores
                                     // a status code here, D1 resets it)
    bool m_stopFlag;                 // +0x24 (mustStopConnect strb 0)
    bool m_sendFlag;                 // +0x25 (polar_flash_client.cpp canonical;
                                     // ctor strb 1 @0x15f47a; cleared by
                                     // polarCloudStart @0x15fcb8)
    bool m_cloudStarted;             // +0x26 (polar_flash_client.cpp canonical;
    uint8_t pad27;                   // +0x27
    int m_downloadProgress;          // +0x28 (get/setCurrentDownloadProgress)
    int m_currentPrintState;         // +0x2c (polar_flash_client.cpp canonical;
                                     // ctor str 0 @0x15f486; statusUpdate stores
                                     // active print state @0x16843a)
    std::string m_polarCloudAccount;  // +0x30 (polar_flash_client.cpp canonical)
    std::string m_polarCloudPINCode;  // +0x34 (polar_flash_client.cpp canonical)
    std::string m_polarCloudSerialNo; // +0x38 (polar_flash_client.cpp canonical)
    int m_timerWord3c;               // +0x3c (polar_flash_client.cpp canonical;
                                     // word in former pad3c, no separate access)
    QTimer *m_statusTimer;           // +0x40 (polar_flash_client.cpp canonical;
                                     // cancelStatusUpdate @0x160e48 loads
                                     // [r0,#0x40] @0x160e4c, stops and replaces it)
    pthread_mutex_t m_videoMutex;    // +0x44 (24B -> 0x5c)
    pthread_mutex_t m_dlMutex;       // +0x5c (24B -> 0x74)
    pthread_mutex_t m_jobMutex;      // +0x74 (24B -> 0x8c)
    pthread_mutex_t m_mutex_8c;      // +0x8c (24B -> 0xa4; polar_flash_client.cpp
                                     // canonical name, no lock-site name yet)
    std::string strings_0xa4[18];    // +0xa4..+0xe8 (empty-rep)
    bool m_sendingVideoFlag;         // +0xec (polar_flash_client.cpp canonical;
                                     // ctor strb 0 @0x15f5e4; cleared under
                                     // m_videoMutex in cancelStatusUpdate @0x160ee4)
    uint8_t pad_ed[0x03];            // +0xed..+0xef
    std::string string_0xf0;         // +0xf0 (empty-rep)
    bool m_sendingVideo;             // +0xf4 (set/getSendingVideoFlag)
    uint8_t pad3[0x03];              // +0xf5..+0xf7
    QTimer *m_networkTimer;          // +0xf8 (ctor new QTimer)
    int m_networkCheckCount;         // +0xfc (polar_flash_client.cpp canonical;
                                     // ctor str 0 @0x15f5f8; slot_checkNetwork
                                     // increments it, compares against 29 @0x167914)
    // Canonical tail per polar_flash_client.cpp PolarClient m_client
    // (ctor @0x15f36c: QMutexC1 @0x15f3de, zero stores
    // [+0x104]/[+0x108] @0x15f3e6/0x15f3ea, new ssio::client
    // stored [+0x10c] @0x15f3f8; sizeof 0x110). Real Qt 4.8.6 QMutex
    // is 4B (single QMutexData *d, qmutex.h); the fallback stub above
    // is likewise 4B (void *d), so the real type is used in both modes
    // (polar_flash_client.cpp canonical spelling).
    struct {
        QMutex m_clientMutex; // +0x100 QMutex (ctor @0x15f3de)
        void *sharedPtrObject;   // +0x104 shared_ptr<ssio::client> object half
        void *sharedPtrControl;  // +0x108 shared_ptr control half
        void *m_clientObject;    // +0x10c (polar_flash_client.cpp canonical;
                                 // heap object ptr store @0x15f3f8, D1 ldr @0x15f8ce)
    } m_client;                      // +0x100, 16B -> total 0x110
    PolarClient();
};
struct Ui_MainWindow {
    // Canonical per ff_batch11_mainwindow.cpp Ui_MainWindow (setupUi
    // @0x5e304 setObjectName/ctor evidence; slots +0x00..+0x44 here
    // are pointer-sized, offsets unchanged).
    QWidget *centralWidget;   // +0x00 "centralWidget" (ff_batch11_mainwindow.cpp)
    QWidget *guiderWidget; // +0x04 (ff_batch11_mainwindow.cpp Ui_MainWindow::guiderWidget, setObjectName "guiderWidget" in setupUi)
    QToolButton *btnNext08; // +0x08 "Next" QToolButton (ff_batch11_mainwindow.cpp; was QPushButton*)
    QWidget *languageWidget;      // +0x0c "languageWidget" (ff_batch11_mainwindow.cpp)
    QPushButton *btnChinese;      // +0x10 "btnChinese" (QPushButton per setupUi ctor PLT)
    QPushButton *btnEnglish;      // +0x14 "btnEnglish"
    QPushButton *btnJapanese;     // +0x18 "btnJapanese"
    // Language buttons +0x1c..+0x40 per canonical Ui::MainWindow
    // (ff_batch11_mainwindow.cpp / ff_batch10_ui_core.cpp setupUi
    // @0x5e304 setObjectName strings in firmwareExe .rodata; no
    // "btnBulgarian" string exists). Pointer-sized: drop/selectLan
    // offsets unchanged. Only btnSkip44's slot is accessed here.
    QPushButton *btnGerman;       // +0x1c "btnGerman"
    QPushButton *btnFrence;       // +0x20 "btnFrence" (stock spelling)
    QPushButton *btnSpanish;      // +0x24 "btnSpanish"
    QPushButton *btnKorean;       // +0x28 "btnKorean"
    QPushButton *btnItaliano;     // +0x2c "btnItaliano"
    QPushButton *btnPortuguese;   // +0x30 "btnPortuguese"
    QPushButton *btnTurkish;      // +0x34 "btnTurkish"
    QPushButton *btnRussian;      // +0x38 "btnRussian"
    QPushButton *btnChineseTra;   // +0x3c "btnChineseTra"
    QPushButton *btnPolish;       // +0x40 "btnPolish"
    QPushButton *drop; // +0x44 "drop" QPushButton (was btnSkip44; text "Skip")
    QLabel *selectLan;      // +0x48 (ff_batch11_mainwindow.cpp Ui_MainWindow::selectLan, setObjectName "selectLan", QLabel ctor; was label48)
};
class MainWindow : public QMainWindow { // _ZTI10MainWindow -> _ZTI11QMainWindow (see QMainWindow stub above)
public:
    uint8_t pad0[0x174 - sizeof(QMainWindow)];
    pthread_mutex_t m_cameraMutex; // +0x174 (24B -> 0x18c; ff_batch10_ui_core.cpp m_cameraMutex)
    bool m_cameraOpBusy;           // +0x18c (main_window.cpp/ff_batch11_mainwindow.cpp m_cameraOpBusy; ff_batch10_ui_core.cpp m_cameraBusy spelling superseded)
    uint8_t pad1[0x0b];
    Ui_MainWindow *ui;        // +0x198
    uint8_t pad2[0x13c];
    PolarClient *m_polarClient; // +0x2d8 (ff_batch10_ui_core.cpp/print_ui.cpp m_polarClient)
    QThread *m_polarThread;   // +0x2dc

    void startPolarCloud();
    void on_Next_clicked();
    int doOpenCameraSync();
    void doCloseCameraSync();
    void sigCameraOpFinished(bool isOpen, bool ok);
};

struct CameraOpArg {
    MainWindow *mw;
    bool isOpen;
};

struct Ui_PreBuild {
    // Ui_PreBuild::setupUi @0xa0c61 objectName/PLT evidence:
    // +0x00 dataWidget QWidget, +0x04 picture QLabel,
    // +0x08 copy/+0x0c print/+0x10 remove/+0x14 close/+0x18 boxLevel/
    // +0x20 up/+0x24 down QToolButton (PLT 0x2efc8), +0x1c btnBoxLevel
    // QPushButton (PLT 0x322c8). Sole TU use: doEndUncompress @0x9f494
    // loads ui+0x20/+0x24 (setVisible/setEnabled). Pointer-sized:
    // offsets unchanged vs former pad/w20/w24/btnCopy spelling; the
    // +0x18 slot is boxLevel, rectifying ff_batch11_print_wifi.cpp's
    // unattributed btnBoxLevel-at-+0x18 (its real slot is +0x1c).
    QWidget *dataWidget;   // +0x00 (setupUi "dataWidget" @0xa0d14)
    QLabel *picture;       // +0x04 (setupUi "picture" @0xa0db2)
    QToolButton *copy;        // +0x08 (setupUi "copy" @0xa0e58)
    QToolButton *print;       // +0x0c (setupUi "print")
    QToolButton *remove;      // +0x10 (setupUi "remove")
    QToolButton *close;       // +0x14 (setupUi "close" @0xa1044)
    QToolButton *boxLevel;    // +0x18 (setupUi "boxLevel" @0xa113e)
    QPushButton *btnBoxLevel; // +0x1c (setupUi "btnBoxLevel" @0xa11d8)
    QToolButton *up;          // +0x20 (setupUi "up" @0xa1274; doEndUncompress target)
    QToolButton *down;        // +0x24 (setupUi "down" @0xa1324; doEndUncompress target)
};
class UncompressDialog : public QDialog { // _ZTI16UncompressDialog @0x3e716c -> _ZTI7QDialog @0x6a17f0
public:
    // firmwareExe .symtab: _ZN16UncompressDialog20instUncompressDialogE
    // @0x6a253c, OBJECT GLOBAL sec26 (.bss), size 4. No g_uncompressDialog
    // symbol exists; PreBuild::doEndUncompress loads 0x6a253c (0x9f496).
    static UncompressDialog *instUncompressDialog;
};
// No TU-local definition: a local definition joins .LANCHOR0 group
// access ([r4,#imm]) vs stock absolute [r4] and shifts the
// getConfigFile local-static guard/object (+4/+8 vs stock +0/+4).
// Class static decl above suffices as extern reference.

class PreBuild : public QDialog { // _ZTI8PreBuild @0x3d7918 -> _ZTI7QDialog @0x6a17f0
public:
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui_PreBuild *ui; // +0x14
    uint8_t pad1[0x10];
    int m_count;     // +0x28
    void getFileInfo();
    void doEndUncompress();
};

// Stock base is QDialog (_ZTI11NetworkWifi @0x003d94c4 -> _ZTI7QDialog
// @0x006a17f0; ff_batch11_print_wifi.cpp NetworkWifi : public QDialog).
// QWidget/QDialog stubs add no data members (8B via QObject m_d);
// pad_ui below is sized via sizeof(QDialog) so QString stays +0x38.
// Layout per canonical include/classes/NetworkWifi.h (real QDialog
// head 0x14): ui@+0x14, pad_18@+0x18, WifiSignalLevel cache@+0x24,
// pad_28 (QList scan-list head + QString shared_null pair) up to
// +0x38, WifiInfo m_info@+0x3c, sizeof 0x88. changeUIForWIFIConnected
// @0xdc76c stores its QString arg at this+0x38 (`adds r0,#0x38`; blx
// QString::operator=): that word is the second QString of the
// canonical +0x34/+0x38 pair (ctor @0xdd038 stores shared_null at
// both [r4,#52]/[r4,#56] @0xdd0a4/@0xdd0b8), NOT WifiInfo::m_ssid
// (which lives at +0x3c inside m_info). No name for the +0x34/+0x38
// pair is attested in .symtab/meta strings (canonical header names
// them m_qstr34/m_qstr38 by offset), so this TU-local spelling uses
// the canonical m_qstr38 name rather than an opaque field_* name.
// Only the head through +0x38 is spelled here: this TU defines no
// ctor and touches no other member, and the stub list types
// (QList<WifiInfo*>) are canonical in wifi_info.cpp/
// ff_batch11_print_wifi.cpp.
class NetworkWifi : public QDialog {
public:
    uint8_t pad_ui[0x14 - sizeof(QDialog)];
    void *ui; // +0x14 (Ui::NetworkWifi*; pointer-sized stub, unaccessed here)
    uint8_t pad_18[0x24 - 0x18];
    int m_wifiStationStatusCache; // +0x24 (WifiSignalLevel; int stub)
    uint8_t pad_28[0x38 - 0x28];
    QString m_qstr38; // +0x38 (canonical NetworkWifi.h pair; name unattested)
    void changeUIForWIFIConnected(QString ssid);
};


class Config {
public:
    uint8_t pad0[0xa8];
    uint64_t m_cmdLastMsgId; // +0xa8
    Json::Value m_cmdJson;   // +0xb0 (24B -> +0xc8)
    uint8_t pad1[0x228];     // +0xc8..+0x2f0
    ffsdk::Mutex m_mutex;    // +0x2f0

    static Config *getInstance();
    uint64_t getCmdLastMsgId();
};

class GetConfigFile {
public:
    Config *m_cfg;
    GetConfigFile();
    ~GetConfigFile();
};

class FanRunInfo {
public:
    // +0x02 chamberFan: evidenced in flashforge_ui.cpp (initFanInfo
    // clears same set) and ff_batch11_dialogs.cpp
    // getFanInfo()->chamberFan. +0x04: FanInfo::light in
    // ff_batch10_net_cloud.cpp (slot tested via getFanInfo()->light);
    // ff_batch10_ui_core.cpp FanInfoData calls +0x04 ledOn -- same
    // offset, conflicting name, kept as light (the tested accessor).
    // Remaining bools have no cross-TU name evidence; ctor clears
    // all but +0x04/+0x0a.
    bool b0, b1;
    bool chamberFan; // +0x02
    bool b3;
    bool light; // +0x04 (see note)
    bool b5, b6, b7, b8, b9;
    bool tvocFanOn; // +0x0a (b10; flashforge_ui.cpp/serial_object.cpp/
                    // ff_batch10_o0_sdk_o2.cpp FanRunInfo::tvocFanOn;
                    // ff_batch10_ui_core.cpp FanInfoData::tvocFanOn at
                    // +0x05 is a conflicting partial spelling)
    bool b11;
    ffsdk::Mutex m_mutex; // +12
    FanRunInfo();
    ~FanRunInfo();
};

class VideoNetwork {
public:
    long m_timeout;        // +0
    pthread_mutex_t m_mtx; // +4
    VideoNetwork(long timeout);
    ~VideoNetwork();
};

class OssLogUploader : public QObject {
public:
    OssLogUploader(QObject *parent = 0);
    virtual ~OssLogUploader();
};

enum Filament_Type {
    FILAMENT_CUSTOM = 12
};
class CustomTemp : public QDialog { // _ZTI10CustomTemp @0x3df5c0 -> _ZTI7QDialog @0x6a17f0
public:
    // firmwareExe .symtab: _ZN10CustomTemp14instCustomTempE @0x6a2190,
    // OBJECT GLOBAL sec26 (.bss), size 4. No g_customTemp symbol exists;
    // SelectFilament::on_defineType_clicked loads 0x6a2190 (0x119656).
    static CustomTemp *instCustomTemp;
    uint8_t pad[0x24 - sizeof(QDialog)]; // total 36B (stock _Znwj 36 in SelectFilament::on_defineType_clicked)
    CustomTemp(QWidget *parent = 0);
};
// No TU-local definition: a local definition joins .LANCHOR0 group
// access ([r4,#imm]) vs stock absolute [r4]. Class static decl
// above suffices as extern reference; definition in owning TU.

class SelectFilament : public QDialog { // _ZTI14SelectFilament @0x3db618 -> _ZTI7QDialog
public:
    uint8_t pad0[0x18 - sizeof(QDialog)];
    int m_temp;          // +0x18
    Filament_Type m_type; // +0x1c
    SelectFilament(QWidget *parent = 0);
    void chooseFilamentFinished(Filament_Type t);
    // firmwareExe .symtab: _ZN14SelectFilament18instSelectFilamentE
    // @0x6a2068, OBJECT GLOBAL sec26 (.bss), size 4. No g_selectFilament
    // symbol exists; LoadFilament::on_showFilamentType_clicked loads
    // 0x6a2068 (0x11b8b2).
    static SelectFilament *instSelectFilament;
    void on_defineType_clicked();
    void getTempValue(int temp);
};
// No TU-local definition: see CustomTemp note above.

class LoadFilament : public QWidget { // stock base QWidget (ff_batch11_dialogs.cpp _ZTI12LoadFilament -> _ZTI7QWidget)
public:
    uint8_t pad0[0x20 - sizeof(QWidget)];
    int m_targetTemp; // +0x20 (canonical m_targetTemp, ff_batch11_dialogs.cpp/printer_dialogs.cpp/ff_batch7_ui2.cpp; was m_temp)
    void showFilamentType(Filament_Type t, bool flag);
    void on_showFilamentType_clicked();
    void confirmType(Filament_Type t, int temp);
};

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament @0x3e0bf4 -> _ZTI7QDialog
public:
    uint8_t pad0[0x20 - sizeof(QDialog)];
    int m_targetTemp; // +0x20 (canonical m_targetTemp, ff_batch11_dialogs.cpp; was m_temp)
    void showFilamentType(Filament_Type t);
    void confirmType(Filament_Type t, int temp);
};

class ChangeFilament : public QWidget { // stock base QWidget (ff_batch11_dialogs.cpp _ZTI14ChangeFilament -> _ZTI7QWidget)
public:
    uint8_t pad0[0x20 - sizeof(QWidget)];
    int m_targetTemp; // +0x20 (canonical m_targetTemp, ff_batch11_dialogs.cpp; was m_temp)
    void showFilamentType(Filament_Type t, bool flag);
    void confirmType(Filament_Type t, int temp);
};

class MoreInfo : public QDialog {
public:
    // firmwareExe .symtab: _ZN8MoreInfo12instMoreInfoE @0x6a1934,
    // OBJECT GLOBAL sec26 (.bss), size 4. No g_moreInfo symbol exists;
    // MachineInfo::slot_debug loads 0x6a1934 (0x19ed82).
    static MoreInfo *instMoreInfo;
    uint8_t pad[0x2c - sizeof(QDialog)]; // total 44B (stock slot_debug _Znwj 44 @0x19eda2)
    MoreInfo(QWidget *parent = 0);
};
// No TU-local definition: see CustomTemp note above.

struct Ui_MachineInfo {
    // slot_debug @0x19ed7c loads [ui+0xfc] then calls QWidget
    // setVisible slot 13 (+0x34). Canonical Ui::MachineInfo calls
    // +0xfc weightWidget (ff_batch11_moreinfo.cpp setupUi @0x1a2f70:
    // weightWidget "weightWidget" QWidget); same pointer slot.
    uint8_t pad[0xfc];
    QWidget *weightWidget; // +0xfc (was debugBtn; unnamed in setupUi of this TU, canonical name weightWidget)
};
class MachineInfo : public QDialog {
public:
    // pad0[0x14-sizeof(QDialog)] places ui at +0x14 and m_backTimer at +0x1c, matching
    // machine_info.cpp / ff_batch11_moreinfo.cpp canonical layout
    // (ui +0x14, m_serial +0x18, m_backTimer +0x1c; ctor getInstance
    // store @0x19ff0c per machine_info.cpp). slot_debug below loads
    // [this+0x1c] @0x19ed80, so m_serial stays layout-only here.
    uint8_t pad0[0x14 - sizeof(QDialog)];
    Ui_MachineInfo *ui; // +0x14
    SerialObject *m_serial; // +0x18 (machine_info.cpp canonical name)
    QTimer *m_backTimer; // +0x1c (machine_info.cpp name; users: on_back_*)
    void slot_debug();
};

// --- Dialog D1 decls (hoisted; bodies at end of VA order) ---
// Skeleton TUs guiderStart/selectDialog/cloudSliceQueueDialog/
// networkMode; 416B stock dtors each, unbound (no ADDRESS anchor).
// Declared with the other class decls above so every class in this
// TU is declared in one block; only the D1 bodies sit at the tail
// in VA order. inst globals @0x6a2214/@0x6a1dd0/@0x6a25a8/
// @0x6a239c, ui@+0x14 (see tail bodies for .rodata file strings).
// Ui types are the stock generated classes (setupUi manglings
// _ZN14Ui_GuiderStart7setupUiEP7QDialog @0x18ca10,
// _ZN15Ui_SelectDialog7setupUiEP7QDialog @0xcfa14,
// _ZN24Ui_CloudSliceQueueDialog7setupUiEP7QDialog @0x264250,
// _ZN14Ui_NetworkMode7setupUiEP7QDialog @0x1e6f34), spelled here
// as incomplete Ui::* forward decls -- the canonical spelling in
// ff_batch7_ui2.cpp/ff_batch11_dialogs.cpp -- not global Ui_*
// structs (which would mangle differently if ever odr-used).
// Only `delete ui` in the dtor bodies below odr-uses them (as
// incomplete types, no size needed), so this is codegen-neutral
// for the bound rows of this TU.
namespace Ui {
class GuiderStart;
class SelectDialog;
class CloudSliceQueueDialog;
class NetworkMode;
}
class GuiderStart : public QDialog {
public:
    void *pad0[(0x14 - sizeof(QDialog)) / sizeof(void *)];
    Ui::GuiderStart *ui; // +0x14
    static GuiderStart *instGuiderStart;
    virtual ~GuiderStart();
};
class SelectDialog : public QDialog {
public:
    void *pad0[(0x14 - sizeof(QDialog)) / sizeof(void *)];
    Ui::SelectDialog *ui; // +0x14
    static SelectDialog *instSelectDialog;
    virtual ~SelectDialog();
};
class CloudSliceQueueDialog : public QDialog {
public:
    void *pad0[(0x14 - sizeof(QDialog)) / sizeof(void *)];
    Ui::CloudSliceQueueDialog *ui; // +0x14
    bool m_closed; // +0x18 (canonical CloudSliceQueueDialog.h/ff_batch7_ui2.cpp; strb in closeEvent @0x264230)
    static CloudSliceQueueDialog *instCloudSliceQueueDialog;
    virtual ~CloudSliceQueueDialog();
};
class NetworkMode : public QDialog {
public:
    void *pad0[(0x14 - sizeof(QDialog)) / sizeof(void *)];
    Ui::NetworkMode *ui; // +0x14
    static NetworkMode *instNetworkMode;
    virtual ~NetworkMode();
};
// Offset-verified pins for the four Dialog D1 stubs above (real
// Qt 4.8.6 QDialog ends +0x14; stub QDialog is 8B here so pad0
// sized via sizeof(QDialog) lands ui at +0x14 in both arms).
// GuiderStart/SelectDialog/NetworkMode: ui only -> sizeof 0x18
// (GuiderStart.h/NetworkMode.h; SelectDialog ui@+0x14 in
// canonical TUs). CloudSliceQueueDialog: + m_closed@+0x18 ->
// sizeof 0x1c (CloudSliceQueueDialog.h). ILP32-only.
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
typedef char batch7extra_assert_guider_ui[( __builtin_offsetof(GuiderStart, ui) == 0x14) ? 1 : -1];
typedef char batch7extra_assert_guider_size[(sizeof(GuiderStart) == 0x18) ? 1 : -1];
typedef char batch7extra_assert_select_ui[( __builtin_offsetof(SelectDialog, ui) == 0x14) ? 1 : -1];
typedef char batch7extra_assert_select_size[(sizeof(SelectDialog) == 0x18) ? 1 : -1];
typedef char batch7extra_assert_cloud_ui[( __builtin_offsetof(CloudSliceQueueDialog, ui) == 0x14) ? 1 : -1];
typedef char batch7extra_assert_cloud_closed[( __builtin_offsetof(CloudSliceQueueDialog, m_closed) == 0x18) ? 1 : -1];
typedef char batch7extra_assert_cloud_size[(sizeof(CloudSliceQueueDialog) == 0x1c) ? 1 : -1];
typedef char batch7extra_assert_netmode_ui[( __builtin_offsetof(NetworkMode, ui) == 0x14) ? 1 : -1];
typedef char batch7extra_assert_netmode_size[(sizeof(NetworkMode) == 0x18) ? 1 : -1];
#pragma GCC diagnostic pop
#endif

// ============================================================
// Bodies in VA order (one block per class cluster)
// ============================================================

// --- MqttManager::MqttCallback ---
// ADDRESS: FIRMWAREEXE 0x00043004
// SYMBOL: _ZN11MqttManager12MqttCallbackD0Ev
MqttManager::MqttCallback::~MqttCallback()
{
}

// --- MainWindow / cameraOpThread ---
// ADDRESS: FIRMWAREEXE 0x0004583c
// SYMBOL: _ZN10MainWindow15startPolarCloudEv
void MainWindow::startPolarCloud()
{
    m_polarClient = new PolarClient();
    m_polarThread = new QThread(0);
    m_polarClient->moveToThread(m_polarThread);
    m_polarThread->start(QThread::NormalPriority);
}

// ADDRESS: FIRMWAREEXE 0x0004878c
// SYMBOL: _ZN10MainWindow15on_Next_clickedEv
void MainWindow::on_Next_clicked()
{
    ui->guiderWidget->setVisible(false);
    ui->drop->setVisible(false); // +0x44 "drop" (was btnSkip44)
    ui->selectLan->setVisible(false);
    ui->btnNext08->setVisible(false);
    QTimer::singleShot(10, this, "1showGuiderStart()");
    update();
}

// ADDRESS: FIRMWAREEXE 0x000524ac
// SYMBOL: _Z14cameraOpThreadPv
void *cameraOpThread(void *arg)
{
    CameraOpArg *a = static_cast<CameraOpArg *>(arg);
    MainWindow *mw = a->mw;
    bool isOpen = a->isOpen;
    delete a;
    bool ok;
    if (isOpen) {
        ok = mw->doOpenCameraSync() >= 0;
    } else {
        mw->doCloseCameraSync();
        ok = true;
    }
    pthread_mutex_lock(&mw->m_cameraMutex);
    mw->m_cameraOpBusy = false;
    pthread_mutex_unlock(&mw->m_cameraMutex);
    mw->sigCameraOpFinished(isOpen, ok);
    pthread_exit(0);
}

// --- PreBuild ---
// ADDRESS: FIRMWAREEXE 0x0009f494
// SYMBOL: _ZN8PreBuild15doEndUncompressEv
void PreBuild::doEndUncompress()
{
    if (UncompressDialog::instUncompressDialog) {
        UncompressDialog::instUncompressDialog->setVisible(false);
        UncompressDialog::instUncompressDialog->close();
        UncompressDialog::instUncompressDialog = 0;
    }
    if (m_count > 1) {
        ui->up->setVisible(true);
        ui->down->setVisible(true);
        ui->up->setEnabled(false);
    }
    getFileInfo();
}

// --- SerialObject ---
// ADDRESS: FIRMWAREEXE 0x000b6670
// SYMBOL: _ZN12SerialObject17getVSInfoFilamentER17VirtualSdcardInfo
void SerialObject::getVSInfoFilament(VirtualSdcardInfo &out)
{
    m_vsMutex.lock();
    out.b0 = m_vsInfo.b0;
    out.b1 = m_vsInfo.b1;
    out.name = m_vsInfo.name;
    out.f8 = m_vsInfo.f8;
    out.i12 = m_vsInfo.i12;
    out.i16 = m_vsInfo.i16;
    m_vsMutex.unlock();
}

// --- NetworkWifi ---
// ADDRESS: FIRMWAREEXE 0x000dc76c
// SYMBOL: _ZN11NetworkWifi24changeUIForWIFIConnectedE7QString
void NetworkWifi::changeUIForWIFIConnected(QString ssid)
{
    m_qstr38 = ssid;
    QTimer::singleShot(1000, this, "1closeMovieDialog()");
}

// --- Config / GetConfigFile ---
// ADDRESS: FIRMWAREEXE 0x000ecb18
// SYMBOL: _ZN6Config15getCmdLastMsgIdEv
uint64_t Config::getCmdLastMsgId()
{
    m_mutex.lock();
    if (m_cmdJson.isMember("cmdLastMsgId")) {
        m_cmdLastMsgId = m_cmdJson["cmdLastMsgId"].asUInt64();
    } else {
        m_cmdLastMsgId = 0;
    }
    m_mutex.unlock();
    return m_cmdLastMsgId;
}

// ADDRESS: FIRMWAREEXE 0x000f8300
// SYMBOL: _Z13getConfigFilev
GetConfigFile *getConfigFile()
{
    // Stock local static name is `getConfigFile` itself:
    // _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8 + guard
    // _ZGVZ13getConfigFilevE13getConfigFile @0x6a1fa4 (.bss sec26,
    // 4B OBJECT each), not `instance`.
    static GetConfigFile getConfigFile;
    return &getConfigFile;
}

// ADDRESS: FIRMWAREEXE 0x000f8358
// SYMBOL: _ZN13GetConfigFileC1Ev
GetConfigFile::GetConfigFile()
{
    m_cfg = Config::getInstance();
}

// --- SelectFilament / LoadFilament ---
// ADDRESS: FIRMWAREEXE 0x00119654
// SYMBOL: _ZN14SelectFilament21on_defineType_clickedEv
void SelectFilament::on_defineType_clicked()
{
    if (!CustomTemp::instCustomTemp) {
        CustomTemp::instCustomTemp = new CustomTemp(0);
        CustomTemp::instCustomTemp->setVisible(true);
        QObject::connect(CustomTemp::instCustomTemp, "2sig_sendValue(int)", this, "1getTempValue(int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x001196b0
// SYMBOL: _ZN14SelectFilament12getTempValueEi
void SelectFilament::getTempValue(int temp)
{
    m_temp = temp;
    m_type = FILAMENT_CUSTOM;
    chooseFilamentFinished(FILAMENT_CUSTOM);
    QObject::disconnect(CustomTemp::instCustomTemp, "2sig_sendValue(int)", this, "1getTempValue(int)");
}

// ADDRESS: FIRMWAREEXE 0x0011b8b0
// SYMBOL: _ZN12LoadFilament27on_showFilamentType_clickedEv
void LoadFilament::on_showFilamentType_clicked()
{
    if (!SelectFilament::instSelectFilament) {
        SelectFilament::instSelectFilament = new SelectFilament(0);
        SelectFilament::instSelectFilament->setVisible(true);
        QObject::connect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)", this, "1confirmType(Filament_Type,int)");
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b90c
// SYMBOL: _ZN12LoadFilament11confirmTypeE13Filament_Typei
void LoadFilament::confirmType(Filament_Type t, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)", this, "1confirmType(Filament_Type,int)");
    showFilamentType(t, true);
    m_targetTemp = temp;
}

// --- FanRunInfo ---
// ADDRESS: FIRMWAREEXE 0x00184b3c
// SYMBOL: _ZN10FanRunInfoC1Ev
FanRunInfo::FanRunInfo()
{
    chamberFan = false; b3 = false; b0 = false; b1 = false;
    b5 = false; b8 = false; b9 = false; b6 = false;
    b7 = false; b11 = false;
}

// ADDRESS: FIRMWAREEXE 0x00184b60
// SYMBOL: _ZN10FanRunInfoD1Ev
FanRunInfo::~FanRunInfo()
{
}

// --- GuiderFilament ---
// ADDRESS: FIRMWAREEXE 0x0018d88c
// SYMBOL: _ZN14GuiderFilament11confirmTypeE13Filament_Typei
void GuiderFilament::confirmType(Filament_Type t, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)", this, "1confirmType(Filament_Type,int)");
    showFilamentType(t);
    m_targetTemp = temp;
}

// --- MachineInfo ---
// ADDRESS: FIRMWAREEXE 0x0019ed7c
// SYMBOL: _ZN11MachineInfo10slot_debugEv
void MachineInfo::slot_debug()
{
    m_backTimer->stop();
    ui->weightWidget->setVisible(true);
    if (!MoreInfo::instMoreInfo) {
        MoreInfo::instMoreInfo = new MoreInfo(0);
        MoreInfo::instMoreInfo->setVisible(true);
    }
}

// --- ChangeFilament ---
// ADDRESS: FIRMWAREEXE 0x001a6a58
// SYMBOL: _ZN14ChangeFilament11confirmTypeE13Filament_Typei
void ChangeFilament::confirmType(Filament_Type t, int temp)
{
    QObject::disconnect(SelectFilament::instSelectFilament, "2confirmType(Filament_Type,int)", this, "1confirmType(Filament_Type,int)");
    showFilamentType(t, true);
    m_targetTemp = temp;
}

// --- VideoNetwork ---
// ADDRESS: FIRMWAREEXE 0x0020f8f0
// SYMBOL: _ZN12VideoNetworkC1El
VideoNetwork::VideoNetwork(long timeout)
{
    m_timeout = timeout;
    pthread_mutex_init(&m_mtx, 0);
}

// ADDRESS: FIRMWAREEXE 0x0020f904
// SYMBOL: _ZN12VideoNetworkD2Ev
VideoNetwork::~VideoNetwork()
{
    pthread_mutex_destroy(&m_mtx);
}

// --- OssLogUploader ---
// ADDRESS: FIRMWAREEXE 0x0025d71c
// SYMBOL: _ZN14OssLogUploaderC2EP7QObject
OssLogUploader::OssLogUploader(QObject *parent) : QObject(parent)
{
    curl_global_init(3);
}

// --- Dialog D1s (decls hoisted above; bodies VA-ordered) ---
// Unbound bodies (no ADDRESS anchor, cf. ff_batch11_dialogs.cpp
// ~NetworkEth pattern): qDebug() << file << "~Class"; delete ui;
// instClass = 0; implicit QDialog D2 tail. File strings verified
// in .rodata (../source/guider/guiderStart.cpp etc.).
// qDebug guard: real Qt only; stub arm keeps delete/inst shape.
// ~SelectDialog @0x000cf188 (416B, _ZN12SelectDialogD1Ev, unbound).
SelectDialog::~SelectDialog()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/selectDialog.cpp" << "~SelectDialog";
#endif
    delete ui;
    instSelectDialog = 0;
}
// ~GuiderStart @0x0018c608 (416B, _ZN11GuiderStartD1Ev, unbound).
GuiderStart::~GuiderStart()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/guider/guiderStart.cpp" << "~GuiderStart";
#endif
    delete ui;
    instGuiderStart = 0;
}
// ~NetworkMode @0x001e68b0 (416B, _ZN11NetworkModeD1Ev, unbound).
NetworkMode::~NetworkMode()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/UI/networkMode.cpp" << "~NetworkMode";
#endif
    delete ui;
    instNetworkMode = 0;
}
// ~CloudSliceQueueDialog @0x00263cf0 (416B, _ZN21CloudSliceQueueDialogD1Ev, unbound).
CloudSliceQueueDialog::~CloudSliceQueueDialog()
{
#if defined(__has_include) && __has_include(<QtCore/QDebug>)
    qDebug() << "../source/dialog/cloudSliceQueueDialog.cpp" << "~CloudSliceQueueDialog";
#endif
    delete ui;
    instCloudSliceQueueDialog = 0;
}
