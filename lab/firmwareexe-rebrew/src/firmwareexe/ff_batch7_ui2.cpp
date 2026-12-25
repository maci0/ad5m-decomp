// TU: ff_batch7_ui2.cpp - VA-ordered dialog slot/closeEvent remainder cluster (all -O2; do not merge -O0 ffsdk bodies here). Classes here are the slot-only remainders of their canonical class TUs: Home, SelectDialog, ConfirmDialog, NetworkWifi, NetworkStatic, LoadFilament, ChangeFilament, CloudDownLoadProgress, UpdateFirmwareDialog, DelayDialog, GuiderStart, GuiderPrintState, GuiderComplete, License, QrencodeApp, GuiderQrencode, ErrorDialog, DrawWidget, CancelDialog, CloudSliceQueueDialog, CloudSliceProgressDialog, free callbacks CopyProgressCBResult and CameraCopyProgressCB (ShowFileList/ShowCameraPicture TUs) consolidated 2026-12-15 into flashforge_ui.cpp beside their class blocks (definitions+anchors moved; extern declarations retained here). Canonical fuller layouts live in ff_batch11_dialogs.cpp; GuiderStart::on_Next_clicked in ff_batch7_app.cpp; GuiderPrintState::setLabelText in ff_batch7_ui.cpp; DrawWidget in ff_batch11_print_wifi.cpp; destructors in ff_batch7_dtors.cpp; non-virtual thunks in ff_batch9_qwidget_thunks.cpp; moc dispatch in ff_batch9_moc07.cpp / moc_guider_print_state.cpp / ff_batch9_moc16.cpp. Cohesive clusters below (section banners follow .symtab VA contiguity): (1) Home @0x64c8c..0x6ac68 (CopyProgressCBResult decl retained, body in flashforge_ui.cpp), (2) accept/close dialog slots @0xcf16c..0x112738, (3) filament dialogs LoadFilament/ChangeFilament (shared m_timer/m_serial/m_filType layout), (4) Guider flow GuiderStart/GuiderPrintState/GuiderComplete @0x18c5d8..0x1980e4, (5) DrawWidget @0x2444c4..0x244518, (6) CloudSlice closeEvent pair @0x264230/@0x264f28. Bodies stay VA-ordered here and are not moved across files except the two free callbacks above (rehomeable plain names, same -O2 group): per-class members already span those TUs, and C++-method rehome refuses plain form (see ff_batch9_moc07.cpp audit).
// Consolidation review: .symtab VA audit — every body here is a
// slot-only remainder whose canonical class TU (ctor/dtor/Ui/setupUi/
// moc) lives in ff_batch11_dialogs.cpp / ff_batch11_print_wifi.cpp /
// ff_batch7_app.cpp / ff_batch7_ui.cpp / ff_batch7_dtors.cpp /
// ff_batch9_qwidget_thunks.cpp / ff_batch9_moc*.cpp at the same -O2
// flags, so merging into class-owned files would need rebrew source
// rehomes outside this TU; within-file order is already strict VA
// ascending (0x64c8c..0x264f28) with cohesive clusters Home+Copy,
// dialog accept/close, filament Load/Change, Guider flow, DrawWidget,
// CloudSlice pair. No bodies moved; trailer pad1 comment corrected
// LIBRARY audit 2026-12-15 (rebrew 6.154.0, --dry-run only): zero LIBRARY rows bound here (30 FUNCTION first-party dialog rows bound + anchored here; the 2 free callbacks below were consolidated into flashforge_ui.cpp 2026-12-15, hence was 32);
// toolchain-archive probes (libstdc++.a 5/170B already LIBRARY,
// libgcc.a 0, libsupc++.a 0, libssp_nonshared.a 0, libatomic.a 0;
// upstream source-dir dry-runs zlib 29/-O3, libqrencode 32/-O2,
// librtmp 56/-O2, paho-mqtt-c 156/-O3 -fPIC -- all already LIBRARY)
// touch none of this TU's VAs; match-lib of this TU at stored -O2
// matches exactly its 30 FUNCTION rows, zero rowless VAs. The
// libc_nonshared.a 5/96B hits previously noted here belong to the
// lib_batch7_rtmp.c lane (archive absent from Linaro 4.9.4 tree),
// not to this TU. Do not hand-edit toml; never --apply from here
// (would mis-tag the 30 FUNCTION rows LIBRARY).
// (Ui::* owns +0x14, see CloudSlice* classes above).
#include <stdint.h>

// Real Qt 4.8.6 headers when built with the Qt include path (same
// __has_include pattern as ff_batch9_moc04.cpp/ff_batch10_serial_free.cpp);
// stub fallback below preserves EXACT/RELOC under this TU's recorded
// no-Qt cflags (no -I../../build/upstream-libs/qt-4.8.6/include in
// rebrew-functions.toml rows for this file). Guarded headers only:
// bodies here touch QString/QList/QMutex by size/offset only (4B
// Data*/d heads, qstring.h/qlist.h/qmutex.h), so real heads keep the
// same layout; unconditional includes would break compile here.
#if defined(__has_include) && __has_include(<QtCore/QString>) && __has_include(<QtCore/QList>) && __has_include(<QtCore/QMutex>)
#include <QtCore/QString>
#include <QtCore/QList>
#include <QtCore/QMutex>
#define FF_BATCH7_UI2_HAS_QT_HEADERS 1
#else
#define FF_BATCH7_UI2_HAS_QT_HEADERS 0
#endif

class QCloseEvent {
public:
    // Qt 4.8.6 QEvent (qcoreevent.h, third_party/qt corelib/kernel/
    // qcoreevent.h QEvent: protected QEventPrivate *d, ushort t;
    // private ushort posted:1/spont:1/m_accept:1/reserved:13):
    // vptr@0, d@4, t@8, flags@10 (posted:1, spont:1, m_accept:1).
    // CloudDownLoadProgress::closeEvent @0x12dea4:
    // ldrb/orr#4/strb [r1,#0xa] sets byte +10 bit2 = m_accept (low
    // byte of flags@10); QEvent::accept() sets m_accept (qcoreevent.h).
    // Head spelled with the evidenced member types (was pad[10];
    // same 10 bytes, offsets unchanged).
    void *vptr;       // +0x00 QEvent vptr (virtual ~QEvent in stock)
    void *d;          // +0x04 QEventPrivate *d (qcoreevent.h protected)
    uint16_t t;       // +0x08 ushort t (QEvent::Type storage)
    // qcoreevent.h:319-322 bitfields (posted:1, spont:1, m_accept:1,
    // reserved:13) in one ushort word at +10; spelled as unsigned
    // int bitfields so `e->accept()` below keeps the stock
    // ldrb/orr#4/strb codegen (a plain uint16_t member widens to
    // ldrh/strh and breaks the RELOC match).
    unsigned int m_posted : 1;
    unsigned int m_spont : 1;
    unsigned int m_accept : 1;
    unsigned int m_reserved : 13;
    void accept() { m_accept = 1; }
};

class QTimer {
public:
    void stop();
};

// Stub vtable (NOT stock QWidget): no QObject prefix (metaObject/
// qt_metacast/qt_metacall) and no D1/D0 destructor slots, so stub
// slot N emits at byte offset N*4. Offsets below were padded to the
// stock byte offsets (+0x34=setVisible, +0xdc=accept) verified in
// _ZTV14WaitTempArrive/_ZTV4Home (264B, .rodata): slot13/+0x34 =
// _ZN7QDialog10setVisibleEb, slot55/+0xdc = _ZN7QDialog6acceptEv.
// Do NOT add ~QWidget() to this stub: it shifts every slot +8
// (setVisible +0x34->+0x3c, hide +0x10->+0x18) and breaks RELOC.
class QWidget {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    // Stub slot 4 (+0x10). Stock QWidget::hide() is non-virtual inline
    // (setVisible(false)); NetworkWifi::closeOneLabelDialog @0xdc68a
    // loads +0x10, matched only by this stub placement.
    virtual void hide();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void setVisible(bool visible); // stub slot 13, +0x34 (stock _ZN7QDialog10setVisibleEb)
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
    virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41();
    virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45();
    virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53();
    virtual void v54();
    virtual void accept(); // stub slot 55, +0xdc (stock _ZN7QDialog6acceptEv; QDialog, not QWidget)

    uint8_t pad[0x10]; // vptr(4) + 0x10 = 0x14

    bool close();
    void update();
};
class QApplication { public: static QWidget *activeModalWidget(); };

class QDialog : public QWidget {
public:
    void closeEvent(QCloseEvent *e);
};

class AppClient {
public:
    void asyncGetUserInfo();
};

// Full canonical MainWindow layout per main_window.cpp /
// ff_batch11_mainwindow.cpp (offsets verified there vs ctor/asm;
// plain class here, no QMainWindow base, so no vtable emits from
// this TU -- bodies here touch only m_appClient @+0x144 via
// instMainWindow, carved below at stock offset). The former single
// pad[0x140] hid every evidenced slot +0x14..+0x13c; spelled here
// with trivial stubs (ffsdk::Mutex = pthread_mutex_t 24B,
// PrinterStatusManager = int value 4B) at identical sizes/offsets,
// so Gui* bodies compile byte-identical. m_usbInserted @+0x1a9 per
// ff_batch11_mainwindow.cpp (was inside pad4a there in
// main_window.cpp) and m_cloudState @+0x130 (canonical name per
// ff_batch11_mainwindow.cpp/ff_batch8_ui_extra.cpp) follow siblings.
enum Machine_Status { Machine_Status_Idle = 0, Machine_Status_CloudLoading = 16 };
enum MainWidget {
    MAIN_WIDGET_HOME = 0, MAIN_WIDGET_BUILD = 1, MAIN_WIDGET_SETTINGS = 2,
    MAIN_WIDGET_FILAMENT = 3, MAIN_WIDGET_CALIBRATION = 4, MAIN_WIDGET_INFO = 5
};
enum Move_Mode { MOVE_MODE_0 = 0 };
enum NetworkType { NETWORK_TYPE_0 = 0 };
enum ExtruderType { EXTRUDER_TYPE_0 = 0 };
class HotPlug;
class OrcaServer;
class RTMPControl;
class SerialObject;
struct Ui_MainWindow;
namespace WIFINAMESPACE { class Wifi; }
class PrinterStatusManager { public: int value; }; // +0x00 sole 4B slot (main_window.cpp)

// QString/QMutex stubs hoisted before MainWindow (value members
// need complete types): identical 4B Data*/d_ptr shapes as the
// later definitions they replace -- canonical Qt 4.8.6 heads
// (qstring.h:618 Data*, qmutex.h:98 QMutexData* d, explicit
// QMutex(RecursionMode) ctor per stock PLT). Stub branch only;
// real Qt headers above take precedence when present.
#if !FF_BATCH7_UI2_HAS_QT_HEADERS
class QMutexData;
class QString {
    struct Data;
    Data *d;
};
class QMutex {
public:
    enum RecursionMode { NonRecursive, Recursive };
    explicit QMutex(RecursionMode mode = NonRecursive);
    ~QMutex();
    void lock();
    void unlock();
private:
    QMutexData *d; // qmutex.h:98 (4B ARM32)
};
#endif

class MainWindow {
public:
    uint8_t pad0[0x14];             // QMainWindow head (vptr/d_ptr/QWidget/QMainWindow data)
    SerialObject *m_serial;         // +0x14 (main_window.cpp)
    QString m_videoFile;            // +0x18 (main_window.cpp)
    uint8_t pad0b[0x0c];            // +0x1c..+0x28
    Machine_Status m_machineStatus; // +0x28 (main_window.cpp)
    struct FfsdkMutexShim { uint8_t bytes[0x18]; }; // ffsdk::Mutex 24B (pthread_mutex_t on ARM32)
    FfsdkMutexShim m_fileNameMutex; // +0x2c (main_window.cpp)
    uint8_t pad0c[0x18];            // +0x44..+0x5c
    QString m_printFileName;        // +0x5c (main_window.cpp)
    FfsdkMutexShim m_statusMutex;   // +0x60 (main_window.cpp)
    FfsdkMutexShim m_calMutex;      // +0x78 (main_window.cpp)
    Move_Mode m_moveMode;           // +0x90 (main_window.cpp)
    FfsdkMutexShim m_moveMutex;     // +0x94 (main_window.cpp)
    uint8_t pad0e[0x18];            // +0xac..+0xc4
    QString m_errorCodeStr;         // +0xc4 (main_window.cpp)
    QMutex m_errorCodeMutex;        // +0xc8 (main_window.cpp)
    FfsdkMutexShim m_streamMutex;   // +0xcc (main_window.cpp)
    FfsdkMutexShim m_orcaMutex;     // +0xe4 (main_window.cpp)
    uint8_t pad0e2[0x34];           // +0xfc..+0x130 (canonical pad2b)
    int m_cloudState;               // +0x130 (ff_batch11_mainwindow.cpp; alias m_cloudRunFlag)
    uint8_t pad0e3[0x04];           // +0x134..+0x138
    bool m_appDownloading;          // +0x138 (main_window.cpp)
    uint8_t pad0e4[0x03];           // +0x139..+0x13c
    QTimer *m_cloudTimer;           // +0x13c (main_window.cpp)
    bool m_appOpen;                 // +0x140
    uint8_t pad_141[0x03];
    AppClient *m_appClient;         // +0x144 (only slot accessed in this TU)
    OrcaServer *m_orcaServer;       // +0x148 (main_window.cpp)
    bool m_orcaDownloading;         // +0x14c (main_window.cpp)
    bool m_cameraOpenDelay;         // +0x14d (cameraOpenDelay @0x457cc strb [r0,#0x14d])
    uint8_t pad0g1[0x02];           // +0x14e..+0x150
    QTimer *m_facadeTimer;          // +0x150 (main_window.cpp)
    int m_facadeRetryCount;         // +0x154 (main_window.cpp)
    bool m_videoOpen;               // +0x158 (main_window.cpp)
    uint8_t pad0h[0x03];            // +0x159..+0x15c
    QString m_pushUrl;              // +0x15c (main_window.cpp)
    QString m_streamAddr;           // +0x160 (AppClient::getStreamAddress @0x1b1d3c ldr [r3,#0x160])
    QString m_hlsStreamAddr;        // +0x164 (getHlsStreamAddress @0x1b1dcc)
    QMutex m_ailiMutex;             // +0x168 (main_window.cpp)
    RTMPControl *m_rtmpControl;     // +0x16c (main_window.cpp)
    QMutex m_rtmpMutex;             // +0x170 (main_window.cpp)
    struct PthreadMutexShim { uint8_t bytes[0x18]; }; // pthread_mutex_t 24B ARM32
    PthreadMutexShim m_cameraMutex; // +0x174 (main_window.cpp)
    bool m_cameraOpBusy;            // +0x18c (main_window.cpp)
    uint8_t pad1b[0x0b];            // +0x18d..+0x198
    Ui_MainWindow *ui;              // +0x198 (main_window.cpp)
    MainWidget m_mainWidget;        // +0x19c (main_window.cpp enum)
    bool m_isError;                 // +0x1a0 (main_window.cpp)
    uint8_t pad3[0x03];             // +0x1a1..+0x1a4
    int m_errorCode;                // +0x1a4 (main_window.cpp)
    bool m_printStatus;             // +0x1a8 (main_window.cpp)
    bool m_usbInserted;             // +0x1a9 (ff_batch11_mainwindow.cpp slot_usbNotifyEvent @0x557d4)
    bool m_cameraExist;             // +0x1aa (main_window.cpp)
    uint8_t pad4b[0x01];            // +0x1ab
    HotPlug *m_hotPlug;             // +0x1ac (main_window.cpp)
    WIFINAMESPACE::Wifi *m_wifi;    // +0x1b0 (main_window.cpp)
    NetworkType m_networkType;      // +0x1b4 (main_window.cpp)
    int m_printBuildTime;           // +0x1b8 (main_window.cpp)
    int m_printTimeUsed;            // +0x1bc (main_window.cpp)
    uint8_t pad5[0x0c];             // +0x1c0..+0x1cc
    int m_readyKlipperFlag;         // +0x1cc (main_window.cpp)
    bool m_fanRunInit;              // +0x1d0 (initFanRunInfo @0x44cb0 strb.w [r0,#0x1d0])
    uint8_t pad5x[0x01];            // +0x1d1
    bool m_opFilament;              // +0x1d2 (setOperationFilament @0x465a8)
    uint8_t pad5a[0x01];            // +0x1d3
    PrinterStatusManager m_printerStatusManager; // +0x1d4 (main_window.cpp 4B)
    QString m_networkIp;            // +0x1d8 (main_window.cpp)
    QTimer *m_timer;                // +0x1dc (stopRealPthread @0x44c9c ldr [r0,#0x1dc])
    int m_wifiFailCount;            // +0x1e0 (main_window.cpp)
    bool m_wifiDisconnected;        // +0x1e4 (main_window.cpp)
    uint8_t pad5c[0x03];            // +0x1e5..+0x1e8
    QString m_wifiSsid;             // +0x1e8 (checkWifiSuccess @0x536a8)
    uint8_t pad5d[0x08];            // +0x1ec..+0x1f4
    struct PthreadShim { uint8_t bytes[0x04]; }; // pthread_t 4B ARM32
    PthreadShim m_ntpThread;        // +0x1f4 (main_window.cpp)
    bool m_ntpSyncStarted;          // +0x1f8 (main_window.cpp)
    uint8_t pad5d2[0x01];           // +0x1f9
    bool m_wifiNoNetStatus;         // +0x1fa (main_window.cpp)
    uint8_t pad5d3[0x01];           // +0x1fb
    QMutex m_wifiNoNetMutex;        // +0x1fc (main_window.cpp)
    uint8_t pad5d4[0x08];           // +0x200..+0x208
    bool m_cameraStatus;            // +0x208 (main_window.cpp)
    uint8_t pad5d5[0x03];           // +0x209..+0x20c
    PthreadMutexShim m_netMutex;    // +0x20c (main_window.cpp)
    PthreadMutexShim m_ipMutex;     // +0x224 (main_window.cpp)
    PthreadMutexShim m_psMutex;     // +0x23c (main_window.cpp)
    PthreadMutexShim m_extMutex;    // +0x254 (main_window.cpp)
    PthreadMutexShim m_pageMutex;   // +0x26c (main_window.cpp)
    ExtruderType m_extruderType;    // +0x284 (main_window.cpp)
    PthreadMutexShim m_homeMutex;   // +0x288 (main_window.cpp)
    PthreadMutexShim m_ledMutex;    // +0x2a0 (main_window.cpp)
    bool m_openLed;                 // +0x2b8 (ff_batch11_mainwindow.cpp)

    void mainStartAppClient();
    void showGuiderWidget();
    void guiderCompleteGoBuild();
    void guiderCompleteGoMain();
    void guiderPrintWidget();
    // firmwareExe .symtab: _ZN10MainWindow14instMainWindowE @0x6a1878,
    // OBJECT GLOBAL sec26 (.bss), size 4. No `g_mainWindow` symbol exists;
    // GuiderStart/QrencodeApp load 0x6a1878 then [r0] (e.g. 0x18c5de:
    // ldr r0,[0x6a1878]). Same static as ff_batch10_ui_core.cpp.
    static MainWindow *instMainWindow;
};

// _ZTI15WaitMovieDialog @0x3d8a4c base _ZTI7QDialog @0x6a17f0 (12B,
// sec26/.bss; TI word @+8 verified in .rodata); _ZTV15WaitMovieDialog @0x3d8a58
// 264B slot0 metaObject, slot1 qt_metacast, slot2 qt_metacall,
// slot3 D1, slot4 D0, slot13 setVisible. Stub QDialog adds no
// virtuals over QWidget, so hide()/close()/setVisible/accept slot
// offsets (+0x10/+0x34/+0xdc) are unchanged; spelled QDialog (not
// QWidget, as ff_batch11_dialogs.cpp:392) so TI base matches stock.
struct UiWaitMovieDialog;
class WaitMovieDialog : public QDialog {
public:
    // ui@+0x14 per canonical ff_batch11_moreinfo.cpp
    // (WaitMovieDialog ctor @0xd2320 str [r4,#0x14], new 12B Ui
    // @0xd233c; stub QDialog/QWidget head ends +0x14). Forward-
    // declared UiWaitMovieDialog* keeps this TU's slot-only bodies
    // (hide/close via stub slots) codegen-identical; tail
    // m_movie@+0x18/m_msg@+0x1c/bools@+0x20.. left opaque here
    // (unaccessed in this TU, canonical in ff_batch11_moreinfo.cpp).
    UiWaitMovieDialog *ui; // +0x14
    // _ZN15WaitMovieDialog19instWaitMovieDialogE @0x6a1dfc, size 4, .bss.
    // NetworkWifi/NetworkStatic load 0x6a1dfc (0xdc678/0x11273a).
    static WaitMovieDialog *instWaitMovieDialog;
};

class ShowFileList {
public:
    void copyProcess(int a, int b);
    // _ZN12ShowFileList16instShowFileListE @0x6a18f8, size 4, .bss.
    // CopyProgressCBResult loads [0x6a18e8+16]=0x6a18f8 (0x6ac74).
    static ShowFileList *instShowFileList;
};

class ShowCameraPicture {
public:
    void copyProcess(int a, int b);
    // _ZN17ShowCameraPicture21instShowCameraPictureE @0x6a2160, size 4, .bss.
    // CameraCopyProgressCB loads [0x6a2150+16]=0x6a2160 (0x16f628).
    static ShowCameraPicture *instShowCameraPicture;
};

// Evidenced anchors: each callback loads its TU's file-local ICON_PATH
// (_ZL9ICON_PATH) and reads the instance pointer at +16, not the
// instance symbol directly (0x6ac74: ldr r0,[r3,#16] with r3=0x6a18e8;
// 0x16f628 likewise with r3=0x6a2150). Declared extern (undefined) so
// GCC emits movw/movt anchor + ldr [r3,#16]; a defined static would be
// constant-folded. Same extern-anchor pattern as g_Base64Chars in
// ff_batch10_serial_free.cpp.
// __asm__ label binds the stock LOCAL symbol (_ZL9ICON_PATH, 4B
// OBJECT sec26 (.bss) @0x6a18e8 / @0x6a2150 respectively); plain
// extern would emit undefined g_iconPathAnchor* names absent from
// firmwareExe .symtab. Same pattern as g_Base64Chars above.
// Anchor type is QString (4B single Data*), matching canonical
// `static QString ICON_PATH` in ff_batch11_dialogs/print_wifi/
// moreinfo/kb_temp/settings_ui.cpp (each TU-local _ZL9ICON_PATH,
// 4B .bss; no GLOBAL _Z9ICON_PATH) -- was `char[]` (unbounded,
// inconsistent with the evidenced 4B OBJECT). Same 4B size and
// +16 load codegen (verified RELOC unchanged).
// QString stub hoisted above MainWindow (see there); externs below.
extern QString g_iconPathAnchorShowFileList __asm__("_ZL9ICON_PATH");
extern QString g_iconPathAnchorShowCameraPicture __asm__("_ZL9ICON_PATH");

// ============================================================
// Home / Copy callbacks
// ============================================================

class QLabel;
class QPushButton;
class QToolButton;

// Full Ui_Home layout recovered from Ui_Home::setupUi @0x65780:
// every slot str [r4,#off] pairs with the setObjectName string
// loaded just before it and the widget ctor PLT (0x313e8 QWidget,
// 0x322c8 QPushButton, 0x2efc8 QToolButton, 0x30cd8 QLabel; ctor
// PLT identity per ff_batch7_ui.cpp:626-628 / ff_batch9_final_o2.cpp:296-298).
// The former pad[0x50] hid slots +0x04..+0x50; all pointer-sized,
// so widgetTwo stays +0x54 and Home::on_info* codegen unchanged
// (ui->widgetOne/widgetTwo setVisible @+0x34). Tail matches
// ff_batch11_dialogs.cpp Ui::Home (+0x5c back .. +0xb4 label_20),
// whose pad_00[0x5c] hid the same +0x00..+0x58 slots.
struct Ui_Home {
    QWidget *widgetOne;       // +0x00 "widgetOne" (QWidgetC1, str [r4] @0x65848)
    QWidget *widgetIdle;      // +0x04 "widgetIdle" (QWidgetC1, str @0x658e6)
    QToolButton *btnMachine;  // +0x08 "btnMachine" (QToolButtonC1, str @0x65988)
    QLabel *btnMachineName;   // +0x0c "btnMachineName" (QLabelC1, str @0x65a28)
    QPushButton *fileList;    // +0x10 "fileList" (QPushButtonC1, str @0x65ad0)
    QPushButton *remove;      // +0x14 "remove" (QPushButtonC1, str @0x65b64)
    QPushButton *ossInfo;     // +0x18 "ossInfo" (QPushButtonC1, str @0x65bfa)
    QWidget *widgetADMPRO;    // +0x1c "widgetADMPRO" (QWidgetC1, str @0x65c96)
    QToolButton *platform;    // +0x20 "platform" (QToolButtonC1, str @0x65d32)
    QToolButton *extruderL;   // +0x24 "extruderL" (QToolButtonC1, str @0x65dc8)
    QToolButton *led;         // +0x28 "led" (QToolButtonC1, str @0x65e5c)
    QToolButton *info;        // +0x2c "info" (QToolButtonC1, str @0x65ef6)
    QLabel *fan;              // +0x30 "fan" (QLabelC1, str @0x65f94)
    QLabel *extruderT;        // +0x34 "extruderT" (QLabelC1, str @0x66034)
    QLabel *bedT;             // +0x38 "bedT" (QLabelC1, str @0x660dc)
    QWidget *widgetADM;       // +0x3c "widgetADM" (QWidgetC1, str @0x66184)
    QToolButton *platformAdm; // +0x40 "platformAdm" (QToolButtonC1, str @0x66220)
    QToolButton *extruderAdm; // +0x44 "extruderAdm" (QToolButtonC1, str @0x662b8)
    QToolButton *infoAdm;     // +0x48 "infoAdm" (QToolButtonC1, str @0x6634c)
    QLabel *extruderTAdm;     // +0x4c "extruderTAdm" (QLabelC1, str @0x663ec)
    QLabel *bedTAdm;          // +0x50 "bedTAdm" (QLabelC1, str @0x66494)
    QWidget *widgetTwo;       // +0x54 "widgetTwo" (QWidgetC1, str @0x6654e)
    QWidget *widget_9;        // +0x58 "widget_9" (QWidgetC1, str @0x665f0)
    QToolButton *back;        // +0x5c "back" (QToolButtonC1, str @0x66688)
    QLabel *label_3;          // +0x60 "label_3" (QLabelC1, str @0x6678a)
    QLabel *ipAddress;        // +0x64 "ipAddress" (QLabelC1)
    QLabel *firmwareVersion;  // +0x68 "firmwareVersion" (QLabelC1, str @0x668ca)
    QLabel *label_15;         // +0x6c "label_15" (QLabelC1)
    QLabel *label_7;          // +0x70 "label_7" (QLabelC1)
    QLabel *label_5;          // +0x74 "label_5" (QLabelC1)
    QLabel *ram;              // +0x78 "ram" (QLabelC1)
    QLabel *label_14;         // +0x7c "label_14" (QLabelC1)
    QLabel *volume;           // +0x80 "volume" (QLabelC1)
    QLabel *label_9;          // +0x84 "label_9" (QLabelC1)
    QLabel *mac;              // +0x88 "mac" (QLabelC1)
    QLabel *printerModel;     // +0x8c "printerModel" (QLabelC1)
    QLabel *label_16;         // +0x90 "label_16" (QLabelC1)
    QLabel *serialNo;         // +0x94 "serialNo" (QLabelC1)
    QLabel *label_17;         // +0x98 "label_17" (QLabelC1)
    QLabel *timeUsage;        // +0x9c "timeUsage" (QLabelC1)
    QLabel *label_18;         // +0xa0 "label_18" (QLabelC1)
    QLabel *filamentUsage;    // +0xa4 "filamentUsage" (QLabelC1)
    QLabel *polar;            // +0xa8 "polar" (QLabelC1)
    QLabel *label_19;         // +0xac "label_19" (QLabelC1)
    QLabel *flash;            // +0xb0 "flash" (QLabelC1)
    QLabel *label_20;         // +0xb4 "label_20" (QLabelC1, str.w @0x67504)
};

// _ZTI4Home @0x3d4bac (12B, .rodata): TI base word @+8 =
// _ZTI7QDialog @0x6a17f0 (12B, sec26/.bss; word verified in .rodata), cf.
// ff_batch11_dialogs.cpp Home:public QDialog, Ui::Home* ui@+0x14.
// This TU's stub QDialog adds no virtuals over QWidget, so either
// base emits ui@+0x14 + setVisible@+0x34 identically (verified:
// objdump byte-identical, RELOC preserved); spelled QDialog so the
// TI base matches stock instead of contradicting it.
class QMovie;
enum SetTempTypeHome2 {
    TEMP_EXTRUDER_L_HOME2 = 2,
    TEMP_PLATFORM_HOME2 = 3
};

class Home : public QDialog {
public:
    // Tail carved per include/classes/Home.h (ctor @0x646f0:
    // getInstance store +0x18 @0x648a4, SetTempType 0 store +0x1c
    // @0x64884, QMovie new store +0x20 @0x648e6, TVOC shown strb
    // +0x24/+0x25; sizeof 0x28). Bodies here touch only ui, so
    // spelling is size/offset-identical, codegen-neutral.
    Ui_Home *ui;                // +0x14
    SerialObject *m_serial;     // +0x18
    SetTempTypeHome2 m_tempType; // +0x1c (4B)
    QMovie *m_movie;            // +0x20
    bool m_tvocOrangeShown;     // +0x24
    bool m_tvocGreenShown;      // +0x25
    uint8_t pad_26[2];          // +0x26..+0x27 (sizeof = 0x28)
    void initWidget();
    void on_info_clicked();
    void on_infoAdm_clicked();
};

// ============================================================
// Class layouts hoisted (dialog accept/close slots, filament
// dialogs, cloud/update/delay, Guider flow, License,
// ChangeFilament, QrencodeApp/Error/GuiderQrencode, DrawWidget,
// CancelDialog, CloudSlice pair): declarations only, in file
// order; definitions below stay VA-ordered (.symtab ascending).
// ============================================================

// Ui::* forward decls consolidated in one block (was two split
// Ui namespaces at SelectDialog and LoadFilament): SelectDialog,
// ConfirmDialog, GuiderStart, GuiderPrintState, LoadFilament,
// ChangeFilament, License, CloudSliceQueueDialog,
// CloudSliceProgressDialog, CloudDownLoadProgress, GuiderQrencode,
// QrencodeApp. Declaration-only; no codegen change.
namespace Ui {
class SelectDialog;
class ConfirmDialog;
class GuiderStart;
class GuiderPrintState;
class LoadFilament;
class ChangeFilament;
class License;
class CloudSliceQueueDialog;
class CloudSliceProgressDialog;
class CloudDownLoadProgress;
class GuiderQrencode;
class QrencodeApp;
}
class SelectDialog : public QDialog {
public:
    // ui@+0x14 + inst.. per canonical ff_batch11_dialogs.cpp
    // (ctor @0xcf34c str [r4,#20] after new 20B Ui; sizeof 0x18).
    // Body here uses only accept()/close() stub slots.
    Ui::SelectDialog *ui; // +0x14
    static SelectDialog *instSelectDialog;
    void on_confirm_clicked();
};
class ConfirmDialog : public QDialog {
public:
    // ui@+0x14 + inst.. per canonical ff_batch11_dialogs.cpp
    // (ctor @0xd06ac new Ui str [r4,#20]; sizeof 0x18).
    Ui::ConfirmDialog *ui; // +0x14
    static ConfirmDialog *instConfirmDialog;
    void sigClose();
    void on_close_clicked();
};
// _ZTI11NetworkWifi base _ZTI7QDialog (binary TI @.rodata).
class NetworkWifi : public QDialog {
public:
    void closeOneLabelDialog();
};
// _ZTI13NetworkStatic base _ZTI7QDialog (binary TI).
class NetworkStatic : public QDialog {
public:
    void closeWaitMovieDialog();
};
// Canonical enum per ff_batch11_dialogs.cpp (Filament_Type_0..12);
// was an empty `enum Filament_Type {}` here, which still occupies
// int storage at +0x34/+0x40 but loses the evidenced enumerators.
enum Filament_Type {
    Filament_Type_0 = 0,
    Filament_Type_1 = 1,
    Filament_Type_2 = 2,
    Filament_Type_3 = 3,
    Filament_Type_4 = 4,
    Filament_Type_5 = 5,
    Filament_Type_6 = 6,
    Filament_Type_7 = 7,
    Filament_Type_8 = 8,
    Filament_Type_9 = 9,
    Filament_Type_10 = 10,
    Filament_Type_11 = 11,
    Filament_Type_12 = 12
};

// Canonical layout per ff_batch11_dialogs.cpp LoadFilament
// (_ZTI12LoadFilament @0x3db8f0 (12B, .rodata) base _ZTI7QWidget
// @0x6a1188 (32B, sec26/.bss); TI word+8=0x6a1188 verified): ui@+0x14,
// m_timer@+0x18, m_serial@+0x1c, m_targetTemp@+0x20, m_retryCount@+0x24,
// m_elapsedSec@+0x28, m_isIdle@+0x2c, m_state@+0x34, m_filType@+0x40.
// LoadFilament::on_again_clicked @0x11b944 stores [this+0x34],
// loads [this+0x18] (timer stop) and [this+0x40] (showFilamentType).
class SerialObject;

class LoadFilament : public QWidget {
public:
    Ui::LoadFilament *ui; // +0x14 (canonical Ui::*; only
                           // on_again_clicked is defined in this TU)
    QTimer *m_timer;      // +0x18
    SerialObject *m_serial; // +0x1c (canonical SerialObject*)
    int m_targetTemp;   // +0x20
    // Names/offsets per canonical ff_batch11_dialogs.cpp
    // LoadFilament (doLoadProgress @0x11ad54: ++,[+0x24]>2 and
    // ++/s,[+0x28]>0x190/>0x258; showFilamentType @0x11a638
    // =0x12c at +0x3c). +0x38 renamed m_field38->m_stateCountdown
    // to match canonical LoadFilament: initWidget @0x11ab64
    // str 40,[this+0x38], doLoadProgress @0x11b334 decrements
    // +0x38 to <=0 -> state=5; int spelling/offsets unchanged.
    int m_retryCount;   // +0x24 (doLoadProgress @0x11ad54)
    int m_elapsedSec;   // +0x28 (doLoadProgress @0x11ad54)
    bool m_isIdle;      // +0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    int m_state;        // +0x34 (ff_batch11_dialogs.cpp: LoadFilament::m_state)
    int m_stateCountdown; // +0x38 (initWidget=40 @0x11abb8 str [r4,#0x38]; doLoadProgress @0x11b334 --/<=0)
    int m_extrudeAmount; // +0x3c (showFilamentType @0x11a638 =0x12c)
    Filament_Type m_filType; // +0x40 (ff_batch11_dialogs.cpp: LoadFilament::m_filType)

    void showFilamentType(Filament_Type t, bool flag);
    void on_start_clicked();
    void on_again_clicked();
};
// _ZTI21CloudDownLoadProgress base _ZTI7QDialog (binary TI;
// cf. ff_batch11_dialogs.cpp CloudDownLoadProgress:public QDialog).
class CloudDownLoadProgress : public QDialog {
public:
    // Canonical per ff_batch11_dialogs.cpp: Ui::* ui@+0x14,
    // pad_18[0x20-0x18], int m_max@+0x20. closeEvent here touches
    // only inst.. and e->accept(); spelling ui/m_max (unaccessed
    // here) keeps this TU's layout identical to canonical.
    Ui::CloudDownLoadProgress *ui; // +0x14
    // +0x18/+0x1c are QString (4B Data*) per
    // include/classes/CloudDownLoadProgress.h: ctor @0x12e366/
    // @0x12e37a stores QString::shared_null (+refcount), dtor
    // @0x12e5bc destroys +0x1c then +0x18; ctor title/label args go
    // to ui->title/ui->label, never here, so no evidenced name.
    // Real-Qt branch already has QString; stub branch defines it
    // above (line ~201) before this class. Same 4B slots/offsets.
    QString field_0x18; // +0x18
    QString field_0x1c; // +0x1c
    int m_max; // +0x20
    void closeEvent(QCloseEvent *e);
    // _ZN21CloudDownLoadProgress25instCloudDownLoadProgressE @0x6a20e4,
    // size 4, .bss; closeEvent stores 0 there (0x12dea4: str 0,[0x6a20e4]).
    static CloudDownLoadProgress *instCloudDownLoadProgress;
};
class UpdateFirmwareDialog : public QDialog {
public:
    void on_ok_clicked();
    void on_forceUpgrade_clicked();
};
class DelayDialog : public QDialog {
public:
    void on_confirm_clicked();
};
// _ZTI11GuiderStart base _ZTI7QDialog (binary TI).
class GuiderStart : public QDialog {
public:
    // ui@+0x14 + inst.. per canonical ff_batch9_moc07.cpp /
    // ff_batch7_app.cpp (Ui_GuiderStart* ui@+0x14).
    Ui::GuiderStart *ui; // +0x14
    static GuiderStart *instGuiderStart;
    void on_back_clicked();
    void on_drop_clicked();
};
// _ZTI16GuiderPrintState base _ZTI7QDialog (binary TI).
class GuiderPrintState : public QDialog {
public:
    // ui@+0x14 + inst.. per canonical ff_batch7_ui.cpp /
    // ff_batch8_ui_extra.cpp (UiGuiderPrintState* ui@+0x14).
    Ui::GuiderPrintState *ui; // +0x14
    static GuiderPrintState *instGuiderPrintState;
    void on_home_clicked();
    void on_again_clicked();
};
// _ZTI14GuiderComplete base _ZTI7QDialog (binary TI).
class GuiderComplete : public QDialog {
public:
    void on_home_clicked();
};
// Canonical layout per ff_batch11_dialogs.cpp License
// (_ZTI7License @0x3e18c8 base _ZTI7QDialog): Ui::License* ui@+0x14,
// QFile m_file@+0x18 (8B on target: QObject vptr+d_ptr; ctor
// @0x1994cc builds it at this+0x18 via blx @0x1994fa), bool
// m_flag@+0x20 (initWidget @0x199418 strb [r4+0x20] @0x19944e).
// on_close_clicked @0x199234: ldrb [r0+0x22] (canClose gate) then
// strb 1,[r4+0x21] -- bytes +0x21/+0x22 immediately after m_flag,
// spelled as explicit named bools, NOT m_flag@+0x20. Do not rename
// m_closed/m_canClose onto m_flag: that would shift the gate byte
// and break the match.
class QObject {
public:
    virtual ~QObject();
    void *d_ptr; // +4 (QObjectData*)
};

// Qt 4.8.6 qfile.h:65 QFile : QIODevice; qiodevice.h:66-69
// QIODevice : QObject. Intermediate spelled here (was QFile :
// QObject, contradicting the comment below); d_ptr-only payload
// keeps sizeof(QFile)==8 and all offsets below unchanged.
class QIODevice : public QObject {
};

class QFile : public QIODevice {
public:
    // Qt 4.8.6: QFile : QIODevice : QObject, d_ptr-only payload (8B:
    // vptr@+0, d_ptr@+4 inherited); sizeof==8 matches the opaque
    // uint8_t[8] spelling and License ctor @0x1994cc _ZN5QFileC1Ev
    // @this+0x18, so m_flag/m_closed/m_canClose offsets unchanged.
    // Canonical spelling per ff_batch11_dialogs.cpp (real
    // <QtCore/QFile>, same 8B head; this TU has no Qt -I cflags).
};

class License : public QDialog {
public:
    Ui::License *ui;       // +0x14 (canonical Ui::License*)
    QFile m_file;          // +0x18 (canonical ff_batch11_dialogs.cpp)
    bool m_flag;           // +0x20 (canonical; initWidget strb @0x19944e)
    bool m_closed;         // +0x21 (strb @0x199244)
    bool m_canClose;       // +0x22 (ldrb @0x199234)
    void on_close_clicked();
};
// Canonical layout per ff_batch11_dialogs.cpp ChangeFilament
// (_ZTI14ChangeFilament @0x3e2dc0 (12B, .rodata) base _ZTI7QWidget
// @0x6a1188 (32B, sec26/.bss); TI word+8=0x6a1188 verified): ui@+0x14,
// m_timer@+0x18, m_serial@+0x1c, m_targetTemp@+0x20, m_retryCount@+0x24,
// m_elapsedSec@+0x28, m_isIdle@+0x2c, m_filType@+0x34, m_state@+0x38,
// m_extrudeAmount@+0x3c, m_feedRate@+0x40 (showFilamentType @0x1a5800
// stores #0x28/#0x12c to +0x3c/+0x40 per Filament_Type; same trailing
// pair as LoadFilament in ff_batch11_dialogs.cpp).
// on_again_clicked @0x1a6a90 stores [this+0x38], loads [this+0x34].
class ChangeFilament : public QWidget {
public:
    Ui::ChangeFilament *ui; // +0x14 (canonical Ui::ChangeFilament*)
    QTimer *m_timer;      // +0x18
    SerialObject *m_serial; // +0x1c (canonical SerialObject*)
    int m_targetTemp;     // +0x20
    // Names/offsets per canonical ff_batch11_dialogs.cpp
    // ChangeFilament (doLoadProgress @0x1a5ee4: ++,[+0x24]>2,
    // ++/s,[+0x28]>0x190/>0x258; showFilamentType @0x1a5940
    // per-type at +0x3c, @0x1a5930 =0x12c at +0x40).
    int m_retryCount;     // +0x24 (doLoadProgress @0x1a5ee4)
    int m_elapsedSec;     // +0x28 (doLoadProgress @0x1a5ee4)
    bool m_isIdle;        // +0x2c
    uint8_t pad_2d[0x34 - 0x2d];
    Filament_Type m_filType; // +0x34 (ff_batch11_dialogs.cpp: ChangeFilament::m_filType)
    int m_state;          // +0x38 (ff_batch11_dialogs.cpp: ChangeFilament::m_state)
    int m_extrudeAmount;  // +0x3c (showFilamentType @0x1a5940 per-type)
    int m_feedRate;       // +0x40 (showFilamentType @0x1a5930 =0x12c)

    void showFilamentType(Filament_Type t, bool flag);
    void on_start_clicked();
    void on_again_clicked();
};
class QrencodeApp : public QWidget {
public:
    // ui@+0x14 per canonical flashforge_ui.cpp / ff_batch9_utils_app.cpp
    // (Ui_QrencodeApp*). Bodies here call MainWindow/createQrencode
    // only; spelling ui keeps layout canonical (unaccessed here).
    Ui::QrencodeApp *ui; // +0x14
    void createQrencode();
    void updateUserInfo();
    void on_refresh_clicked();
};
class ErrorDialog : public QDialog {
public:
    void sigClose();
    void on_close_clicked();
};
class GuiderQrencode : public QWidget {
public:
    // ui@+0x14 per canonical ff_batch9_moc11.cpp (ctor @0x242701:
    // new 0x38 -> str [this,#0x14]) / flashforge_ui.cpp.
    Ui::GuiderQrencode *ui; // +0x14
    void createQrencode();
    void on_refresh_clicked();
    // Singleton _ZN14GuiderQrencode18instGuiderQrencodeE @0x6a24f8,
    // 4B .bss (canonical ff_batch9_moc11.cpp; declared only here
    // in this TU -- defined there, not duplicated).
    static GuiderQrencode *instGuiderQrencode;
};
// _ZTI10DrawWidget @0x3e6e2c base _ZTI7QDialog (binary TI).
// Ui_DrawWidget::setupUi @0x246ea8 takes QDialog* (_ZN13Ui_DrawWidget7setupUiEP7QDialog).
// Ctor @0x245b38: new 0x24 -> str [r4+0x14] (Ui_DrawWidget* ui),
// float 2.0f/1.8f -> str [r4+0x18/+0x1c] (m_scaleX/m_scaleY: ctor stores
// 0x40000000/0x3fe66666; QPainter::scale(this+0x18,this+0x1c) @0x24647e),
// QList assign -> str [r4+0x28] (QList<EXCLUDE_OBJECT> m_exclude),
// QMutex ctor @0x245bd4 on [r4+0x2c] (m_mutex). on_xLeft @0x2444c4
// adjusts [r0+0x20] float; on_xInc @0x2449f4 adjusts [r0+0x18];
// on_yUp @0x2444fc adjusts [r0+0x24]; on_yDown @0x244518 adjusts
// [r0+0x1c]. Dtor/exclude consumers read ui at +0x14, list d_ptr at
// +0x28, QMutex at +0x2c (cf. ff_batch9_moc16.cpp DrawWidget layout).
// Canonical layout spelled in full (offsets unchanged): the former
// pad1 only named +0x14..+0x1f words this TU did not touch.
class Ui_DrawWidget;
struct EXCLUDE_OBJECT;
#if !FF_BATCH7_UI2_HAS_QT_HEADERS
// Qt 4.8.6 qlist.h:118 union { QListData p; QListData::Data *d; }
// (single 4B Data* on ARM32); stub fallback only. Named d keeps
// the evidenced +0x28 word; p alias documents the stock union.
class QMutexData;
template <typename T>
class QList {
public:
    struct Data;
    struct QListData {
        Data *d;
    };
    union {
        QListData p;
        Data *d;
    };
};
// QMutex stub hoisted above MainWindow (see there).
#endif

class DrawWidget : public QDialog {
public:
    Ui_DrawWidget *ui;          // +0x14 (ctor new 0x24, str [this,#20])
    float m_scaleX;              // +0x18 (ctor 2.0f; QPainter::scale sx)
    float m_scaleY;              // +0x1c (ctor 1.8f; QPainter::scale sy)
    float m_x; // +0x20 (on_xLeft @0x2444c4 float -= 20.0f)
    float m_y; // +0x24
    QList<EXCLUDE_OBJECT> m_exclude; // +0x28 (ctor QList assign)
    QMutex m_mutex;                  // +0x2c (ctor QMutex @0x245bd4)
    void on_xLeft_clicked();
    void on_xRight_clicked();
    void on_yUp_clicked();
    void on_yDown_clicked();
};
// 32-bit only (cf. ff_batch9_moc15.cpp guards): on 64-bit hosts
// void* members are 8B, so the arm32 sizes (one Data* each) fail by
// design; stock target is ARM32.
#if __SIZEOF_POINTER__ == 4
typedef char DrawWidgetListSizeCheck[sizeof(QList<EXCLUDE_OBJECT>) == 4 ? 1 : -1];
typedef char DrawWidgetMutexSizeCheck[sizeof(QMutex) == 4 ? 1 : -1];
#endif
class CancelDialog : public QDialog {
public:
    void sig_close();
    void setStateClear();
    void on_close_clicked();
};
// Canonical per ff_batch11_dialogs.cpp CloudSliceQueueDialog:
// Ui::CloudSliceQueueDialog* ui@+0x14, bool m_closed@+0x18 (set in
// closeEvent below). Layout unchanged.
class CloudSliceQueueDialog : public QDialog {
public:
    Ui::CloudSliceQueueDialog *ui; // +0x14 (canonical Ui::*)
    bool m_closed; // +0x18
    void closeEvent(QCloseEvent *e);
};
// Canonical per ff_batch11_dialogs.cpp CloudSliceProgressDialog:
// Ui::CloudSliceProgressDialog* ui@+0x14, bool m_closed@+0x18.
// Layout unchanged.
class CloudSliceProgressDialog : public QDialog {
public:
    Ui::CloudSliceProgressDialog *ui; // +0x14 (canonical Ui::*)
    bool m_closed; // +0x18
    void closeEvent(QCloseEvent *e);
};

// ============================================================
// VA-ordered definitions (.symtab ascending)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00064c8c
// SYMBOL: _ZN4Home15on_info_clickedEv
void Home::on_info_clicked()
{
    initWidget();
    ui->widgetOne->setVisible(false);
    ui->widgetTwo->setVisible(true);
}

// ADDRESS: FIRMWAREEXE 0x00064cb0
// SYMBOL: _ZN4Home18on_infoAdm_clickedEv
void Home::on_infoAdm_clicked()
{
    initWidget();
    ui->widgetOne->setVisible(false);
    ui->widgetTwo->setVisible(true);
}

// CopyProgressCBResult @0x0006ac68 (showFileList.cpp TU) consolidated
// 2026-12-15 into flashforge_ui.cpp beside its ShowFileList block;
// extern declaration retained (definition+anchors moved with the
// toml rehome). See flashforge_ui.cpp for the body.
void CopyProgressCBResult(int a, int b);



// ============================================================
// Dialog accept/close/refresh slots
// ============================================================

// ADDRESS: FIRMWAREEXE 0x000cf16c
// SYMBOL: _ZN12SelectDialog18on_confirm_clickedEv
void SelectDialog::on_confirm_clicked()
{
    accept();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000d04cc
// SYMBOL: _ZN13ConfirmDialog16on_close_clickedEv
void ConfirmDialog::on_close_clicked()
{
    accept();
    sigClose();
    close();
}

// ADDRESS: FIRMWAREEXE 0x000dc678
// SYMBOL: _ZN11NetworkWifi19closeOneLabelDialogEv
void NetworkWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        QWidget *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        w->hide();
    }
}

// ADDRESS: FIRMWAREEXE 0x00112738
// SYMBOL: _ZN13NetworkStatic20closeWaitMovieDialogEv
void NetworkStatic::closeWaitMovieDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x0011b944
// SYMBOL: _ZN12LoadFilament16on_again_clickedEv
void LoadFilament::on_again_clicked()
{
    m_state = 0;
    m_timer->stop();
    showFilamentType(m_filType, false);
    on_start_clicked();
}

// ============================================================
// Cloud/camera/update cluster @0x12dea4..0x180524 (VA-ordered)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0012dea4
// SYMBOL: _ZN21CloudDownLoadProgress10closeEventEP11QCloseEvent
void CloudDownLoadProgress::closeEvent(QCloseEvent *e)
{
    CloudDownLoadProgress::instCloudDownLoadProgress = 0;
    e->accept();
}

// CameraCopyProgressCB @0x16f61c in .symtab VA order (between
// CloudDownLoadProgress @0x12dea4 and UpdateFirmwareDialog
// @0x1804d0); loads TU-local ICON_PATH+16 like CopyProgressCBResult
// @0x6ac68 above (see extern anchors).
// CameraCopyProgressCB @0x0016f61c (showCameraPicture.cpp TU)
// consolidated 2026-12-15 into flashforge_ui.cpp beside its
// ShowCameraPicture block; extern declaration retained.
void CameraCopyProgressCB(int a, int b);

// ADDRESS: FIRMWAREEXE 0x001804d0
// SYMBOL: _ZN20UpdateFirmwareDialog13on_ok_clickedEv
void UpdateFirmwareDialog::on_ok_clicked()
{
    accept();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00180524
// SYMBOL: _ZN20UpdateFirmwareDialog23on_forceUpgrade_clickedEv
void UpdateFirmwareDialog::on_forceUpgrade_clicked()
{
    accept();
    close();
}

// ADDRESS: FIRMWAREEXE 0x0018b8b8
// SYMBOL: _ZN11DelayDialog18on_confirm_clickedEv
void DelayDialog::on_confirm_clicked()
{
    accept();
    close();
}

// ============================================================
// Guider flow cluster @0x18c5d8..0x1980e4 (VA-ordered)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x0018c5d8
// SYMBOL: _ZN11GuiderStart15on_back_clickedEv
void GuiderStart::on_back_clicked()
{
    close();
    MainWindow::instMainWindow->showGuiderWidget();
}

// ADDRESS: FIRMWAREEXE 0x0018c5f0
// SYMBOL: _ZN11GuiderStart15on_drop_clickedEv
void GuiderStart::on_drop_clicked()
{
    close();
    MainWindow::instMainWindow->guiderCompleteGoMain();
}

// ADDRESS: FIRMWAREEXE 0x00197374
// SYMBOL: _ZN16GuiderPrintState15on_home_clickedEv
void GuiderPrintState::on_home_clicked()
{
    MainWindow::instMainWindow->guiderCompleteGoMain();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00197390
// SYMBOL: _ZN16GuiderPrintState16on_again_clickedEv
void GuiderPrintState::on_again_clicked()
{
    MainWindow::instMainWindow->guiderPrintWidget();
    close();
}

// ADDRESS: FIRMWAREEXE 0x001980e4
// SYMBOL: _ZN14GuiderComplete15on_home_clickedEv
void GuiderComplete::on_home_clicked()
{
    MainWindow::instMainWindow->guiderCompleteGoBuild();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00199234
// SYMBOL: _ZN7License16on_close_clickedEv
void License::on_close_clicked()
{
    if (m_canClose)
        close();
    m_closed = true;
}

// ADDRESS: FIRMWAREEXE 0x001a6a90
// SYMBOL: _ZN14ChangeFilament16on_again_clickedEv
void ChangeFilament::on_again_clicked()
{
    m_state = 0;
    m_timer->stop();
    showFilamentType(m_filType, false);
    on_start_clicked();
}

// QrencodeApp trio (updateUserInfo @0x001aa538 + on_refresh_clicked
// @0x001af578 here, changePrinterName @0x001af01c in
// ff_batch9_utils_app.cpp) is one original qrencodeApp.cpp STT_FILE
// TU at identical plain -O2 cflags (rebrew-functions.toml), verified
// 2026-12-14. Consolidating was attempted and reverted: `source
// rehome VA=file.cpp:updateUserInfo` rewrites the toml symbol to
// "_updateUserInfo" (corrupting the mangled name), after which
// rebrew skips both rows; `source binding rebind` refuses .cpp
// targets. Keep split bindings until rehome handles C++ methods.
// ADDRESS: FIRMWAREEXE 0x001aa538
// SYMBOL: _ZN11QrencodeApp14updateUserInfoEv
void QrencodeApp::updateUserInfo()
{
    MainWindow::instMainWindow->m_appClient->asyncGetUserInfo();
}

// ADDRESS: FIRMWAREEXE 0x001af578
// SYMBOL: _ZN11QrencodeApp18on_refresh_clickedEv
void QrencodeApp::on_refresh_clicked()
{
    MainWindow::instMainWindow->mainStartAppClient();
    createQrencode();
}

// ADDRESS: FIRMWAREEXE 0x002366d4
// SYMBOL: _ZN11ErrorDialog16on_close_clickedEv
void ErrorDialog::on_close_clicked()
{
    sigClose();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00242b74
// SYMBOL: _ZN14GuiderQrencode18on_refresh_clickedEv
void GuiderQrencode::on_refresh_clicked()
{
    MainWindow::instMainWindow->mainStartAppClient();
    createQrencode();
}

// ============================================================
// DrawWidget cluster @0x2444c4..0x244518 (VA-ordered)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x002444c4
// SYMBOL: _ZN10DrawWidget16on_xLeft_clickedEv
void DrawWidget::on_xLeft_clicked()
{
    m_x -= 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x002444e0
// SYMBOL: _ZN10DrawWidget17on_xRight_clickedEv
void DrawWidget::on_xRight_clicked()
{
    m_x += 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x002444fc
// SYMBOL: _ZN10DrawWidget14on_yUp_clickedEv
void DrawWidget::on_yUp_clicked()
{
    m_y += 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x00244518
// SYMBOL: _ZN10DrawWidget16on_yDown_clickedEv
void DrawWidget::on_yDown_clicked()
{
    m_y -= 20.0f;
    update();
}

// ADDRESS: FIRMWAREEXE 0x00253dd0
// SYMBOL: _ZN12CancelDialog13setStateClearEv
void CancelDialog::setStateClear()
{
    sig_close();
    close();
}

// ADDRESS: FIRMWAREEXE 0x00253de4
// SYMBOL: _ZN12CancelDialog16on_close_clickedEv
void CancelDialog::on_close_clicked()
{
    sig_close();
    close();
}

// ============================================================
// CloudSlice closeEvent pair @0x264230/@0x264f28 (VA-ordered)
// ============================================================

// ADDRESS: FIRMWAREEXE 0x00264230
// SYMBOL: _ZN21CloudSliceQueueDialog10closeEventEP11QCloseEvent
void CloudSliceQueueDialog::closeEvent(QCloseEvent *e)
{
    m_closed = true;
    if (QWidget *p = QApplication::activeModalWidget())
        p->close();
    QDialog::closeEvent(e);
}

// ADDRESS: FIRMWAREEXE 0x00264f28
// SYMBOL: _ZN24CloudSliceProgressDialog10closeEventEP11QCloseEvent
void CloudSliceProgressDialog::closeEvent(QCloseEvent *e)
{
    m_closed = true;
    if (QWidget *p = QApplication::activeModalWidget())
        p->close();
    QDialog::closeEvent(e);
}
