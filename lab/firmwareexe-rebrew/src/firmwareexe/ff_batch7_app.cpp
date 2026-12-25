#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <queue>
#include <pthread.h>
#include <unistd.h>
#include <sys/resource.h>

// First-party FlashForge FUNCTIONs: every row bound to this file in
// rebrew-functions.toml is kind="FUNCTION" (27 RELOC); Qt 4.8.6 /
// QList / QString types below are stub declarations only, no
// third-party LIBRARY row is defined in this TU.
// -O2 app TU (27 fns, VA-ordered defs below): MainWindow/ShowFileList/
// MoreInfo/SerialObject/Config/NetworkStatic/Guider*/MachineInfo/
// LcdDisplay/QrencodeApp/AppNetworkManager/VideoNetwork/OrcaMulticast/
// NimManager. The moc qt_static_metacall bodies for
// PrintCompleteDialog/ShowBigPicture/QrencodeApp were rehomed to
// ff_batch9_moc22.cpp; ShowCameraPicture moc body
// (@0x0026ca6c/@0x0026cad4, ex ff_batch9_moc21.cpp renamed
// moc_show_camera_picture.cpp by rehome in 4ef003b3) is already
// class-owned there; qt_metacall stays in moc_metacall.cpp.
// TU boundary (consolidation review): mixed-class -O2 leftover TU, NOT
// a single original TU -- VAs span 0x0003b87c..0x00254ed8 across many
// original class TUs. Shared stubs (QObject::disconnect, Config camera
// setters, MainWindow::closeCamera, QString/QList/PreBuild/QTabWidget/
// SettingsUi, unified ShowFileList/Settings layouts) are reconciled
// with ff_batch9_app_o2c.cpp below, so its three bodies
// (preBuildCopy @0x6a2fc, preBuildRemove @0x6fbd4, updateCameraPage
// @0x755ec, all -O2) can rehome here. Re-checked 2026-12-14 (rebrew
// 6.154.0): `source rehome 0x6a2fc=<this file>:preBuildCopy` DOES
// accept the short-name form once the body exists here, but it
// rewrites the toml row to name="preBuildCopy"/symbol="_preBuildCopy",
// after which `rebrew test` skips the row ("address anchor names
// another function"); qualified/mangled forms are refused ("is not
// a file" / "does not define ShowFileList::preBuildCopy"). The
// corrective `source binding rebind 0x6a2fc <this file> --name
// ShowFileList::preBuildCopy` fails with "replacement is outside the
// target/shared source discovery roots" for every path spelling
// tried (project cwd, src/ cwd, absolute). So bindings stay in
// ff_batch9_app_o2c.cpp until rehome preserves qualified C++ names
// (same blocker as ff_batch9_app_o2b.cpp).
// Duplicating the bodies here fails test with anchor/binding conflict.
// Do not merge with -O0 ffsdk TUs.
// STT_FILE provenance (firmwareExe .symtab): the o2c bodies are not
// one original TU either -- preBuildCopy/preBuildRemove sit in the
// showFileList.cpp group (symtab idx 5047+, $t anchors @0x6a2fc/
// 0x6fbd4, adjacent to on_local/on_usb here and preBuildPrint
// @0x6a374), while updateCameraPage sits in the settings.cpp group
// (idx 5215+, $t @0x75460..0x756d8: setCalibratonButtonEnable.part.4,
// showMoveBoundaryWarning, updateCameraPage, doTranslationLabel,
// initSetting*Widget). Folding all three here would only trade one
// mixed-class TU for another; the clean class-owned split
// (showFileList.cpp / settings.cpp / moc_*.cpp) needs the toml
// rebind that rehome still refuses, so keep o2c intact until then.
// No .cpp cross-file move is available until rehome stops
// truncating qualified names (see above).
// Re-probed 2026-12-14: root cause is project config --
// rebrew-project.toml sets no source_ext, so discovery defaults
// to .c-only; that makes `binding rebind` refuse every .cpp
// (even self-rebind) and `source merge` skip .cpp inputs
// ("requires at least two source files"). Fix belongs to the
// toml/config owner (add source_ext=".cpp" to the target, then
// rehome preserving qualified names); do not hand-edit the toml
// or duplicate bodies here.
// Re-probed again 2026-12-14 (AUTO_FIX consolidation run, rebrew
// 6.154.0, scratch copies): with bodies duplicated unanchored
// here, `--from ff_batch9_app_o2c.cpp --to <this file>` still
// fails ("does not define ShowFileList::preBuildCopy"); the
// short-name rehome rewrites the row to name="preBuildCopy"/
// symbol="_preBuildCopy" and `test` then skips/conflicts it;
// `source rename` to the qualified name is refused (not a valid
// C identifier) and steers back to the same refused `rebind`;
// `source merge -o ...` refuses ("QObject in
// ff_batch9_app_o2c.cpp has no function row"); `source organize
// review` stays safe_to_reorganize=false (C-only parser binds
// every C++ member as unqualified preBuildCopy with no native
// binding). Adding source_ext=".cpp" in a scratch project only
// swaps the rebind refusal for "must compile one unambiguous
// definition" and merge include-closure errors, so the fix needs
// the rebrew tool itself (C++-aware definition binding), not
// just config. Keep o2c intact; no body here is anchored.

// Declarations grouped: common Qt/lib stubs first, then class clusters in
// originating-TU/body (VA) order (see body section headers below).
// Compile-verified 2026-12-14 (rebrew test --no-promote, 27 RELOC):
// forward decls above are required because Ui_*/SerialObject follow
// their VA-ordered holders in this TU.
// Ui_* widgets + SerialObject forward-declared here: ShowFileList/MoreInfo/
// Settings hold them by value but precede them in VA order.
struct Ui_ShowFileList;
struct Ui_MoreInfo;
struct SettingsUi;
class SerialObject;

struct QMetaObject {
    enum Call { InvokeMetaMethod = 0 };
    // 16B per .symtab: every staticMetaObject is sec15 OBJECT 16B;
    // fields per moc_meta_object.cpp canonical stub.
    const QMetaObject *superdata;
    const char *stringdata;
    const uint32_t *data;
    const void *extradata;
    static void activate(class QObject *sender, const QMetaObject *m, int local_signal_index, void **argv);
};

class QEvent;

class QTimerEvent;

class QChildEvent;

class QObject {
public:
    // Stock slots 0..2 (_ZTV* = metaObject, qt_metacast, qt_metacall).
    // ~QObject() kept last: it occupies D1/D0 slots 3/4 in stock
    // (_ZTV15PlayCameraVideo), so QWidget fillers below start at
    // slot 5 and setVisible stays at slot 13/+0x34 (8 fillers).
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *clname);
    virtual int qt_metacall(QMetaObject::Call _c, int _id, void **_a);
    virtual ~QObject();
    virtual bool event(QEvent *e);
    virtual bool eventFilter(QObject *watched, QEvent *event);
    virtual void timerEvent(QTimerEvent *e);
    virtual void childEvent(QChildEvent *e);
    virtual void customEvent(QEvent *e);
    virtual void connectNotify(const char *signal);
    virtual void disconnectNotify(const char *signal);
    virtual int devType() const;
    static bool disconnect(const QObject *sender, const char *signal,
                           const QObject *receiver, const char *member);
};

class QTimer : public QObject {
public:
    static void singleShot(int msec, QObject *receiver, const char *member);
};

class QMutex {
public:
    void *d;
    void lock();
    void unlock();
};

class QString {
public:
    void *d;
    QString(const QString &other);
    ~QString();
};

template <typename T>

class QList {
public:
    void *d;
    void clear();
    void append(const T &t);
};

class QWidget : public QObject {
public:
    virtual void setVisible(bool visible); // +0x34 (slot 13)
    bool close();
    void update();
};

// Canonical Qt 4.8.6 chains (settings_ui.cpp / ff_batch11_print_wifi.cpp):
// QPushButton : QAbstractButton : QWidget, QLabel : QWidget. Empty
// stubs (no virtuals/members) -- pointer types only below; every call
// on them here is the inherited QWidget::setVisible virtual (slot 13),
// so codegen is unchanged.
class QAbstractButton : public QWidget {
};

class QPushButton : public QAbstractButton {
};

class QLabel : public QWidget {
};

// Settings/ShowFileList/MoreInfo/MachineInfo and Guider*/License/
// MaintenanceDialog/ShowBigPicture/PrintCompleteDialog: QDialog per
// ff_batch9_qwidget_thunks.cpp (_ZTI base _ZTI7QDialog +
// staticMetaObject superdata _ZN7QDialog16staticMetaObjectE,
// _ZThn8_ dtor thunks) and moc_metacall.cpp QDialog::qt_metacall hops.
// QDialog ctor chains to QWidget ctor 0xdd038, so direct-QWidget
// ctor calls do not imply : public QWidget. QrencodeApp keeps
// QWidget here (_ZTI11QrencodeApp base _ZTI7QWidget); NetworkStatic
// is QDialog below (_ZTI13NetworkStatic base _ZTI7QDialog); MainWindow
// is QMainWindow-derived (_ZTI10MainWindow base _ZTI11QMainWindow,
// canonical in ff_batch11_mainwindow.cpp/ff_batch9_qwidget_thunks.cpp),
// previously mis-modelled as QWidget below -- no member is accessed
// through MainWindow in this TU, so the correction is codegen-neutral.
// Pad totals below use sizeof(stub QWidget)==4 (vptr only); real
// QWidget/QDialog object size is 0x14 (QObject 8B + QWidget data),
// so pad[0x38-4] etc. place members at the binary offsets.

class QDialog : public QWidget {
};

class QMainWindow : public QWidget {
};

class QTabWidget : public QWidget {
public:
    void setCurrentIndex(int index);
};

class QCheckBox : public QAbstractButton {
};

// Ui::MoreInfo in ff_batch11_moreinfo.cpp (Ui_MoreInfo::setupUi
// @0x950e8 stores every slot; canonical map there): tabWidget@+0x00
// QTabWidget*, pidStart@+0x1ac / pidSave@+0x1b0 QPushButton*. Only
// pidSave is dereferenced here (on_pidStart @0x909f8: ldr.w
// [r3,#0x1b0] then vtable +0x34 = inherited QWidget::setVisible).
// Interior slots named per canonical Ui::MoreInfo (debug@+0x04,
// box_PID@+0x1a8 QGroupBox*); pointer-sized, layout-only,
// offsets unchanged.
class QGroupBox : public QWidget {
};

namespace ffsdk {
struct FileInfo; // canonical ff_batch11_print_wifi.cpp (vector<...> member below, 12B)
class Mutex {
public:
    pthread_mutex_t m_mutex; // 0x18B on this glibc (ff_batch7_net.cpp); sized so OrcaMulticast members land at stop/statusCode offsets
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

namespace Json {
class Value {
public:
    bool isMember(const char *key) const;
    Value &operator[](const char *key);
    int asInt() const;
};
}

class MainWindow : public QMainWindow { // _ZTI10MainWindow base _ZTI11QMainWindow
public:
    // _ZN10MainWindow14instMainWindowE @0x6a1878, 4B .bss (no g_mainWindow symbol exists)
    static MainWindow *instMainWindow;
    bool getNetworkConnectStatus();
    void guiderCompleteGoMain();
    void showGuiderStart();
    void closeCamera();
};

class ShowFileList : public QDialog { // _ZTI12ShowFileList base _ZTI7QDialog
public:
    // Unified with ff_batch9_app_o2c.cpp (offsets unchanged):
    // preBuild* members from o2c, ui@+0x40 from on_local/usb here.
    // Intermediate slots named per canonical ff_batch11_print_wifi.cpp
    // ShowFileList (m_queue std::vector 12B @+0x20, m_fromWhere @+0x2c,
    // m_bSubDir @+0x32, m_curPath QString-stub 4B @+0x38 -- decl-only
    // stub, no body here touches them) -- pad sizes/offsets unchanged.
    // Tail slots @+0x44..+0xd8 named per print_wifi canonical
    // (slot_click_btn @0x67988, on_selectCancel @0x68420); no body
    // here touches them, layout-only, offsets unchanged.
    uint8_t pad0[0x10];
    QList<QString> m_selectedList; // +0x14
    uint8_t pad18[8];              // +0x18..+0x1f
    std::vector<ffsdk::FileInfo> m_queue; // +0x20 (see below)
    int m_fromWhere;               // +0x2c
    uint8_t pad30[2];              // +0x30..+0x31
    bool m_bSubDir;                // +0x32
    bool m_bPreBuildCopy;           // +0x33
    uint8_t pad34[4];              // +0x34..+0x37
    QString m_curPath;             // +0x38
    uint8_t pad3c[4];              // +0x3c..+0x3f
    Ui_ShowFileList *ui; // +0x40
    QPushButton *m_clickBtns[6];   // +0x44
    QWidget *m_bgFrames[6];        // +0x5c
    QCheckBox *m_checkBox[6];      // +0x74
    uint8_t pad8c[0xbc - 0x8c];    // +0x8c..+0xbb
    int m_sortType;                // +0xbc
    QString m_diskPath;            // +0xc0
    uint8_t padc4[0xd8 - 0xc4];    // +0xc4..+0xd7
    bool m_bSelectMode;            // +0xd8
    void initLocalFileWidget();
    void initUsbFileWidget();
    void on_local_clicked();
    void on_usb_clicked();
    void on_deleteBtn_clicked();
    void on_copyBtn_clicked();
    void preBuildRemove(QString file);
    void preBuildCopy(QString file);
};

// Field names are Ui_ShowFileList::setupUi @0x72d24 objectNames
// (canonical ff_batch11_print_wifi.cpp): +0x7c groupBox, +0x84
// listChara, +0x88 listTime, +0x8c groupBox2, +0x9c selectAllBtn,
// +0xa4 local, +0xa8 usb. on_local/on_usb load ui+0x7c
// (setVisible(1)) then ui+0x8c (setVisible(0)) in binary order.
// Intermediate slots named at canonical offsets/types per
// ff_batch11_print_wifi.cpp Ui_ShowFileList (setupUi @0x72d24:
// listChara/listTime are QPushButton ctor targets; only groupBox/
// groupBox2 are dereferenced here, via QWidget::setVisible).
struct Ui_ShowFileList {
    uint8_t pad0[0x7c];
    QWidget *groupBox; // +0x7c (was pageBar)
    uint8_t pad1[4];
    QPushButton *listChara;  // +0x84
    QPushButton *listTime;   // +0x88
    QWidget *groupBox2; // +0x8c (was selectBar)
    uint8_t pad2[0x0c];
    QWidget *selectAllBtn; // +0x9c
    uint8_t pad3[4];
    QWidget *local; // +0xa4
    QWidget *usb;   // +0xa8
};

class MoreInfo : public QDialog { // _ZTI8MoreInfo base _ZTI7QDialog
public:
    uint8_t pad[0x10];
    Ui_MoreInfo *ui; // +0x14
    // Canonical tail per ff_batch11_moreinfo.cpp (ui@+0x14,
    // m_serial@+0x18, bool block +0x1c..+0x24, m_servoAngle@+0x28);
    // layout-only here, on_pidStart touches only ui->pidSave.
    SerialObject *m_serial; // +0x18
    bool m_chamberFanOn;          // +0x1c
    bool m_extruderHeaterFanOff;  // +0x1d
    bool m_testPin;               // +0x1e
    bool m_filter0Fan;            // +0x1f
    bool m_filter1Fan;            // +0x20
    bool m_pcbFanOn;              // +0x21
    bool m_field22;               // +0x22 (unnamed in binary; ctor strb 0 @0x92f6a, no meta/ui name -- kept, not guessed)
    bool m_xyStop;                // +0x23
    bool m_zStop;                 // +0x24
    uint8_t pad25[3];             // +0x25..+0x27
    int m_servoAngle;             // +0x28
    void on_pidStart_clicked();
};

struct Ui_MoreInfo {
    QTabWidget *tabWidget; // +0x00
    QWidget *debug;        // +0x04 (canonical, ff_batch11_moreinfo.cpp)
    uint8_t pad08[0x1a8 - 0x08];
    QGroupBox *box_PID;    // +0x1a8 (canonical)
    QPushButton *pidStart; // +0x1ac
    QPushButton *pidSave; // +0x1b0 (was pidBtn)
};

// SerialObject forward-declared at top of TU (line ~97); full
// definition follows here, still ahead of Settings (holder).

// _ZTI12SerialObject @0x3d820c 12B si_class (base _ZTI7QObject
// @0x6a14d8), _ZTV12SerialObject @0x3d8218 56 .rodata, SMO
// @0x3d7bc0 16B super QObject (moc_metacast.cpp: SerialObject :
// QObject). Stub-QObject base is vptr-only (4B); head slots named
// per canonical serial_object.cpp (m_recoveryMutex@+0x08,
// m_canPoweroff@+0x19, m_temperatureMutex@+0x28, m_mutex@+0x2c,
// m_e0Mutex@+0x34 -- QMutex stub is 4B, same as real Qt4 QMutex).
// Only m_homedMutex/m_homedStatus are touched by setHomedStatus
// here; naming the head is layout-only, offsets unchanged.
class SerialObject : public QObject {
public:
    uint8_t pad0[4];               // +0x04..+0x07 (stub d_ptr)
    QMutex m_recoveryMutex;        // +0x08 (SerialObject.h canonical)
    uint8_t pad0b[0x0d];           // +0x0c..+0x18
    bool m_canPoweroff;            // +0x19
    uint8_t pad1a[0x0e];           // +0x1a..+0x27
    QMutex m_temperatureMutex;     // +0x28
    QMutex m_mutex;                // +0x2c
    uint8_t pad1b2[0x04];          // +0x30..+0x33
    QMutex m_e0Mutex;              // +0x34
    QMutex m_homedMutex;           // +0x38
    // Zwischen +0x3c..+0x1b0 canonical slots (SerialObject.h) kept
    // as pads here: no body in this TU touches them; offsets and
    // sizeof unchanged. Typed intermediate members:
    // m_printingMutex+0x3c, m_filamentLenMutex+0x40,
    // m_temperatureStr QString+0x44, m_recoveryPrintSize+0x4c,
    // m_currentPrintFilamentLength float+0x54, m_realPthread+0x60,
    // m_recvId+0x64, m_recvIdMutex+0x68, bool flags +0x70..+0x7e,
    // QMutexes/ints +0x84..+0x198, m_weightValue+0x1a8,
    // m_tvocValue+0x1ac.
    uint8_t pad4[0x174];           // +0x3c..+0x1b0
    bool m_homedStatus;            // +0x1b0
    void setHomedStatus(std::string status);
};

class Config {
public:
    uint8_t pad0[0x228];
    int m_filamentType;   // +0x228
    uint8_t pad1[4];
    Json::Value m_root;   // +0x230

    void setFilamentType(int type);
    int getFilamentType();
    void setGuideStatus(bool status);
    bool getNetworkManualStatus();
    void setCameraStatus(bool v);
    void setCameraVideoStatus(bool v);
};

class GetConfigFile {
public:
    // Canonical layout: sole member Config* m_cfg (ff_batch9_final_o2.cpp:
    // configFile() @0xf8374 is `ldr r0,[r0,#0]`; ctor @0xf8358 stores
    // Config::getInstance() @0xf74ea to +0x00). Local-static singleton
    // _ZZ13getConfigFilevE13getConfigFile @0x6a1fa8 4B .bss sec26,
    // guard _ZGVZ13getConfigFilevE13getConfigFile @0x6a1fa4 (ff_batch7_extra.cpp).
    Config *m_cfg;
    Config *configFile();
};
extern GetConfigFile *getConfigFile();

class Settings : public QDialog { // _ZTI8Settings base _ZTI7QDialog
public:
    // Canonical head per settings_ui.cpp (offset asserts there):
    // stub-QObject base is 4B here vs 8B real, so pad0[0x10] puts
    // m_serial at binary +0x14 and ui at +0x18 (both unchanged).
    // (forward decl above)
    uint8_t pad0[0x10];
    SerialObject *m_serial; // +0x14 (settings_ui.cpp/kb_temp canonical)
    SettingsUi *ui;         // +0x18 (ff_batch9_app_o2c.cpp unified)
    uint8_t pad1c[0x1d4];
    bool m_cameraWidgetInited; // +0x1f0 (ff_batch11_kb_temp.cpp; set only by initSettingCameraWidget @0x75b14 strb #1 @0x75b2c, cleared by all other init*Widget incl. cloud @0x76528 + tab-change default @0x785d4; settings_ui.cpp calls same byte m_cloudFlag)
    void initSettingCalibrationWidget();
    void initSettingFilterWidget();
    void initSettingCameraWidget();
    void initSettingCloudWidget();
    void on_tabWidget_currentChanged(int index);
    void updateCameraPage(bool hasCamera);
};

// Canonical Ui_Settings (settings_ui.cpp, setupUi @0x834c4):
// tabWidget@+0x00 QTabWidget*, hideCamera@+0x1f4 QLabel* (QLabel C1).
// No body in this TU dereferences SettingsUi; the o2c copy calls
// only inherited QWidget::setVisible on hideCamera.
struct SettingsUi {
    QTabWidget *tabWidget; // +0x00
    uint8_t pad4[0x1f0 - 4];
    QLabel *hideFilter;  // +0x1f0 "hideFilter" (settings_ui.cpp setupUi @0x834c4)
    QLabel *hideCamera; // +0x1f4
};

class NetworkStatic : public QDialog { // _ZTI13NetworkStatic base _ZTI7QDialog
public:
    void openStaticSetting();
    void closeStaticSetting();
    void setEnableInput();
    void on_switchStatic_clicked();
};

class GuiderStart : public QDialog { // _ZTI11GuiderStart base _ZTI7QDialog
public:
    // firmwareExe .symtab sec26 (.bss) 4B OBJECT _ZN11GuiderStart15instGuiderStartE @0x6a2214
    static GuiderStart *instGuiderStart;
    uint8_t pad[0x14]; // total 24B
    GuiderStart(QWidget *parent = 0);
    void on_Next_clicked();
};

class GuiderFilament : public QDialog { // _ZTI14GuiderFilament base _ZTI7QDialog
public:
    void on_back_clicked();
    void on_drop_clicked();
};

class MachineInfo : public QDialog { // _ZTI11MachineInfo base _ZTI7QDialog
public:
    void on_btnLicense_clicked();
    void on_btnMaintain_clicked();
    void on_btnAccount_clicked();
};

class LcdDisplay {
public:
    void initLcdDisplay();
};

class QrencodeApp : public QWidget {
public:
    // _ZN11QrencodeApp15instQrencodeAppE @0x6a2308, 4B .bss
    static QrencodeApp *instQrencodeApp;
    uint8_t pad[0x1c]; // total 32B
    QrencodeApp(QWidget *parent = 0);
    void showUserName(bool show);
    void showUserThum(bool show);
    void showNoNetwork();
    void connectLost();
    void onQrAutoRefresh();
    void on_back_clicked();
    void on_out_clicked();
    void on_refresh_clicked();
    void updateUserInfo();
    void onGetUserInfoResult(int res);
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class AppClient : public QObject { // _ZTI9AppClient base _ZTI7QObject (moc_app_client.cpp superdata)
public:
    uint8_t pad0[0x300]; // QObject stub 4B + pad -> m_mtx at +0x304 (app_client.cpp)
    pthread_mutex_t m_mtx; // +0x304
    uint8_t pad1[0x125];
    bool m_getUserInfoRunning; // +0x441
    int getUserInfo();
    void sigGetUserInfoResult(int res);
};

struct NetBuffer {
    char *data;
    size_t len;
    size_t cap;
};

class AppNetworkManager {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata);
};

class VideoNetwork {
public:
    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata);
};

class OrcaMulticast {
public:
    enum ConnectStatus {};
    std::string m_printerName;    // +0x00
    uint8_t pad0[0x1c];           // +0x04..+0x1f
    uint8_t m_connectMode;        // +0x20 (getConnectMode: ldrb [r4,#0x20] @0x0020fe64, ff_batch7_net.cpp)
    bool m_bindStatus;            // +0x21 (getBindStatus: ldrb [r4,#0x21] @0x0020fe84)
    uint8_t pad1[2];              // +0x22..+0x23
    mutable ffsdk::Mutex m_mutex; // +0x24 (MutexLocker(this+0x24), 0x18 -> ends +0x3c)
    pthread_t m_tid;              // +0x3c (stop: ldr [r0,#0x3c] @0x0020ff48)
    int m_fd1;                    // +0x40 (stop)
    int m_fd2;                    // +0x44 (stop)
    int m_fd3;                    // +0x48 (stop)
    int m_fd4;                    // +0x4c (stop)
    ConnectStatus m_status;       // +0x50 (statusCode: ldr [r4,#0x50] @0x0020ff24)

    std::string printerName() const;
    void setPrinterName(const std::string &name);
    int statusCode() const;
};

// Canonical names per ff_batch10_net_cloud.cpp /
// ff_batch9_struct_dtors.cpp / global_domain_manager.cpp:
// Config::setRegionDomains @0xf47e0 loads JSON keys
// appUrl@0x3adde0, sliceWeb@0x3ade04, web@0x3ade10,
// version@0x39792c, report@0x3ade14 in +0x00..+0x10 offset order
// (5 x std::string, 4B each). Layout unchanged.
struct region_domains {
    std::string appUrl;   // +0x00 (was a)
    std::string sliceWeb; // +0x04 (was b)
    std::string web;      // +0x08 (was c)
    std::string version;  // +0x0c (was d)
    std::string report;   // +0x10 (was e)
    region_domains &operator=(const region_domains &other);
};

class GuiderWifi : public QDialog { // _ZTI10GuiderWifi base _ZTI7QDialog
public:
    // _ZN10GuiderWifi14instGuiderWifiE @0x6a24e4, 4B .bss
    static GuiderWifi *instGuiderWifi;
    uint8_t pad[0x64];
    bool m_scanning; // +0x68
    uint8_t pad2[0x13]; // total 0x7c = 124B
    GuiderWifi(QWidget *parent = 0);
    void startInitWiFiList();
    void sig_hideOneLableDialog();
};

// Canonical names per ff_batch9_struct_dtors.cpp NimRegInfo and
// nim_manager.cpp (m_regInfo@+0x08 in NimManager: string-inits in
// ctor @0x255cc0 at abs +0x08/+0x0c/+0x18/+0x1c/+0x20 = a/b/d/e slots;
// int64 id@+0x08 rel). No meta-object string evidences semantic
// names for a/b/c/d/e (qt_meta_stringdata_NimManager lists only
// signals), so the cross-TU a/b/id/c/d/e spellings (offsets
// +0x00/+0x04/+0x08/+0x10/+0x14/+0x18, size 0x1c) are kept verbatim;
// guessing names would violate binary-evidence rule. Only
// setRegInfo @0x254ed8 (m_regInfo = info, 70B) touches this struct
// here; d/e are the sendP2PDataMsg targets in ff_batch10_net_cloud.
struct NimRegInfo {
    std::string a; // +0x00
    std::string b; // +0x04
    int64_t id;    // +0x08
    std::string c; // +0x10
    std::string d; // +0x14
    std::string e; // +0x18
};

class NimManager {
public:
    uint8_t pad[8];
    NimRegInfo m_regInfo; // +8
    void setRegInfo(NimRegInfo info);
};

class GuiderLevelPrint : public QDialog { // _ZTI16GuiderLevelPrint base _ZTI7QDialog
public:
    // _ZN16GuiderLevelPrint20instGuiderLevelPrintE @0x6a223c, 4B .bss
    static GuiderLevelPrint *instGuiderLevelPrint;
    // Stub-QDialog base is 4B here vs 0x14 real, so tail typed
    // members below put sizeof at 0x168 (binary _ZTI16GuiderLevelPrint
    // @0x3e1168, canonical include/classes/GuiderLevelPrint.h:
    // ui+0x14, m_serial+0x18, m_points[25]+0x1c, m_cnt1+0x148,
    // m_cnt2+0x14c, m_timer+0x150, m_remainTime+0x154,
    // m_levelingFlag158+0x158, m_bool_15c/15d, m_word_160,
    // m_bool_164). Head [0x10..0x148) stays pad in this stub-base
    // TU: ui..m_points are pointer/array slots whose offsets would
    // shift under the 4B stub base, so only the tail (from +0x148,
    // evidenced in GuiderLevelPrint.h) is spelled typed here.
    // Pointer-only use in this TU (License/MaintenanceDialog
    // singletons below same pattern); no member dereferenced here.
    uint8_t pad[0x144];          // stub-base head .. binary +0x148
    int m_cnt1;                  // +0x148
    int m_cnt2;                  // +0x14c
    QTimer *m_timer;             // +0x150 (QTimer stub above)
    int m_remainTime;            // +0x154
    int m_levelingFlag158;       // +0x158
    bool m_bool_15c;             // +0x15c
    bool m_bool_15d;             // +0x15d
    uint8_t m_pad_15e[2];        // +0x15e..+0x160
    int m_word_160;              // +0x160
    bool m_bool_164;             // +0x164
    uint8_t m_pad_165[3];        // +0x165..+0x168 (total 360B)
    GuiderLevelPrint(QWidget *parent = 0);
};

class License : public QDialog { // _ZTI7License base _ZTI7QDialog
public:
    // _ZN7License11instLicenseE @0x6a2280, 4B .bss
    static License *instLicense;
    uint8_t pad[0x20]; // total 36B
    License(QWidget *parent = 0);
};

class MaintenanceDialog : public QDialog { // _ZTI17MaintenanceDialog base _ZTI7QDialog
public:
    // _ZN17MaintenanceDialog21instMaintenanceDialogE @0x6a22c4, 4B .bss
    static MaintenanceDialog *instMaintenanceDialog;
    uint8_t pad[0x1c]; // total 32B
    MaintenanceDialog(QWidget *parent = 0);
};

class buzzerPlay {
public:
    enum TuneId { TUNE_0 = 0 };
    // Canonical typed layout per ff_batch10_ui_core.cpp /
    // ff_batch9_app_o2.cpp (ctor @0x1a919c pwm sysfs paths, play/stop):
    // four std::string +0x00..0x0f, m_isPlaying +0x10, queue +0x14
    // (0x28B) -> pthread_t +0x3c. Declaration-only here (start()
    // body lives in ff_batch9_app_o2.cpp); layout-only, no body in
    // this TU touches buzzerPlay, so codegen is unchanged.
    std::string m_exportPath;    // +0x00 (".../export")
    std::string m_devPath;       // +0x04 (".../enable")
    std::string m_periodPath;    // +0x08 (".../period")
    std::string m_dutyCyclePath; // +0x0c (".../duty_cycle")
    bool m_isPlaying;            // +0x10 (was m_running)
    uint8_t pad11[0x03];         // +0x11..0x13
    std::queue<TuneId> m_queue;  // +0x14 (0x28B)
    pthread_t m_thread;          // +0x3c (was m_tid)
    pthread_mutex_t m_mutex;     // +0x40
    bool start();
};

class ShowBigPicture : public QDialog { // _ZTI14ShowBigPicture base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN14ShowBigPicture25staticMetaObjectExtraDataE @0x3def60 8B .rodata sec15 {0,qt_static_metacall@0x26cb65} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    void on_back_clicked();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void copyFinished();
    void copyFail();
    void slot_copySuccessful();
    void slot_copyFailed();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

class PreBuild : public QDialog { // _ZTI8PreBuild base _ZTI7QDialog
public:
    static PreBuild *instPreBuild;
};

class PrintCompleteDialog : public QDialog { // _ZTI19PrintCompleteDialog base _ZTI7QDialog
public:
    static const QMetaObject staticMetaObject;
    static const void *const staticMetaObjectExtraData[2]; // _ZN19PrintCompleteDialog25staticMetaObjectExtraDataE @0x3d89d0 8B .rodata sec15 {0,qt_static_metacall@0x2699e9} (SMO word3; ff_batch9_moc03.cpp QMetaObjectExtraData, lone void* would type it 4B)
    void on_confirm_clicked();
    void on_next_clicked();
    void on_close_clicked();
    static void qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a);
};

// ============================================================
// Implementations (VA order; per-class clusters headed)
// Consolidated 2026-12-14: AppNetworkManager + VideoNetwork
// (shared NetBuffer write-callback pair, -O2) and OrcaMulticast
// triplet (0x20fe34..0x20ff14, STT_FILE orcaMulticast.cpp) now
// carry per-class headers in VA order. Cross-file split needs
// rehome preserving qualified names (see header); no VA moved.
// ============================================================

// --- main.cpp / AppClient free funcs ---
// ADDRESS: FIRMWAREEXE 0x0003b87c
// SYMBOL: _Z10allow_corev
int allow_core()
{
    system("echo /data/logFiles/firmwareExe.core > /proc/sys/kernel/core_pattern");
    struct rlimit rl;
    rl.rlim_cur = RLIM_INFINITY;
    rl.rlim_max = RLIM_INFINITY;
    return setrlimit(RLIMIT_CORE, &rl) < 0 ? -1 : 0;
}

// --- MainWindow (mainWindow.cpp) ---
// ADDRESS: FIRMWAREEXE 0x000487e4
// SYMBOL: _ZN10MainWindow15showGuiderStartEv
void MainWindow::showGuiderStart()
{
    if (!GuiderStart::instGuiderStart)
        GuiderStart::instGuiderStart = new GuiderStart(0);
    GuiderStart::instGuiderStart->setVisible(true);
}

// --- ShowFileList (showFileList.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0006e69c
// SYMBOL: _ZN12ShowFileList16on_local_clickedEv
void ShowFileList::on_local_clicked()
{
    initLocalFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// ADDRESS: FIRMWAREEXE 0x0006e7dc
// SYMBOL: _ZN12ShowFileList14on_usb_clickedEv
void ShowFileList::on_usb_clicked()
{
    initUsbFileWidget();
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
}

// (preBuildCopy/preBuildRemove @0x6a2fc/0x6fbd4 stay anchored in
// ff_batch9_app_o2c.cpp; see TU-boundary note at top of this file.)

// --- MoreInfo (moreInfo.cpp) ---
// ADDRESS: FIRMWAREEXE 0x000909f8
// SYMBOL: _ZN8MoreInfo19on_pidStart_clickedEv
void MoreInfo::on_pidStart_clicked()
{
    ui->pidSave->setVisible(false);
    QTimer::singleShot(50, this, "1doPidStart()");
}

// --- SerialObject (SerialObject.cpp) ---
// STT_FILE provenance (consolidation, re-verified 2026-12-15):
// cpp_elf_import.py consolidate maps SerialObject.cpp ->
// serialobject.cpp, all -O2 (31 movable + 36 already-home in
// serial_object.cpp). This body (sole SerialObject row bound in
// this TU) stays here until .cpp rehome preserves qualified names
// (blocker above); moc_SerialObject stays in moc_serial_object.cpp.
// ADDRESS: FIRMWAREEXE 0x000b66ec
// SYMBOL: _ZN12SerialObject14setHomedStatusESs
void SerialObject::setHomedStatus(std::string status)
{
    m_homedMutex.lock();
    if (status.compare("xyz") == 0)
        m_homedStatus = true;
    else
        m_homedStatus = false;
    m_homedMutex.unlock();
}

// --- Config (Config.cpp) ---
// ADDRESS: FIRMWAREEXE 0x000f22b4
// SYMBOL: _ZN6Config15getFilamentTypeEv
int Config::getFilamentType()
{
    if (m_root.isMember("FilamentType")) {
        m_filamentType = m_root["FilamentType"].asInt();
    } else {
        setFilamentType(1);
    }
    return m_filamentType;
}

// --- NetworkStatic (networkStatic.cpp) ---
// ADDRESS: FIRMWAREEXE 0x00112c20
// SYMBOL: _ZN13NetworkStatic23on_switchStatic_clickedEv
void NetworkStatic::on_switchStatic_clicked()
{
    if (getConfigFile()->configFile()->getNetworkManualStatus()) {
        closeStaticSetting();
        setEnableInput();
    } else {
        openStaticSetting();
    }
}

// --- GuiderStart (guiderStart.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0018c594
// SYMBOL: _ZN11GuiderStart15on_Next_clickedEv
void GuiderStart::on_Next_clicked()
{
    if (!GuiderWifi::instGuiderWifi)
        GuiderWifi::instGuiderWifi = new GuiderWifi(0);
    GuiderWifi::instGuiderWifi->setVisible(true);
    close();
}

// --- GuiderFilament (guiderFilament.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0018d460
// SYMBOL: _ZN14GuiderFilament15on_back_clickedEv
void GuiderFilament::on_back_clicked()
{
    if (!GuiderLevelPrint::instGuiderLevelPrint)
        GuiderLevelPrint::instGuiderLevelPrint = new GuiderLevelPrint(0);
    GuiderLevelPrint::instGuiderLevelPrint->setVisible(true);
    close();
}

// ADDRESS: FIRMWAREEXE 0x0018dcac
// SYMBOL: _ZN14GuiderFilament15on_drop_clickedEv
void GuiderFilament::on_drop_clicked()
{
    getConfigFile()->configFile()->setGuideStatus(false);
    MainWindow::instMainWindow->guiderCompleteGoMain();
    close();
}

// --- MachineInfo (machineInfo.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0019d35c
// SYMBOL: _ZN11MachineInfo21on_btnLicense_clickedEv
void MachineInfo::on_btnLicense_clicked()
{
    if (!License::instLicense) {
        License::instLicense = new License(0);
        License::instLicense->setVisible(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019eff4
// SYMBOL: _ZN11MachineInfo22on_btnMaintain_clickedEv
void MachineInfo::on_btnMaintain_clicked()
{
    if (!MaintenanceDialog::instMaintenanceDialog) {
        MaintenanceDialog::instMaintenanceDialog = new MaintenanceDialog(0);
        MaintenanceDialog::instMaintenanceDialog->setVisible(true);
    }
}

// ADDRESS: FIRMWAREEXE 0x0019f4c0
// SYMBOL: _ZN11MachineInfo21on_btnAccount_clickedEv
void MachineInfo::on_btnAccount_clicked()
{
    if (!QrencodeApp::instQrencodeApp) {
        QrencodeApp::instQrencodeApp = new QrencodeApp(this);
        QrencodeApp::instQrencodeApp->setVisible(true);
        update();
    }
}



// --- LcdDisplay (LcdDisplay.cpp) ---
// ADDRESS: FIRMWAREEXE 0x001a999c
// SYMBOL: _ZN10LcdDisplay14initLcdDisplayEv
void LcdDisplay::initLcdDisplay()
{
    system("mount -t debugfs none /sys/kernel/debug");
    system("echo lcd0 > /sys/kernel/debug/dispdbg/name");
    system("echo setbl > /sys/kernel/debug/dispdbg/command");
    system("echo 200 > /sys/kernel/debug/dispdbg/param");
    system("echo 1 > /sys/kernel/debug/dispdbg/start");
}

// --- QrencodeApp (qrencodeApp.cpp) ---
// ADDRESS: FIRMWAREEXE 0x001ad5bc
// SYMBOL: _ZN11QrencodeApp11connectLostEv
void QrencodeApp::connectLost()
{
    if (!MainWindow::instMainWindow->getNetworkConnectStatus()) {
        showNoNetwork();
    } else {
        showUserName(false);
        showUserThum(false);
    }
}

// --- appClient.cpp free func ---
// ADDRESS: FIRMWAREEXE 0x001bcc98
// SYMBOL: _Z17getUserInfoThreadPv
void *getUserInfoThread(void *arg)
{
    if (!arg)
        return 0;
    AppClient *c = static_cast<AppClient *>(arg);
    int r = c->getUserInfo();
    pthread_mutex_lock(&c->m_mtx);
    c->m_getUserInfoRunning = false;
    pthread_mutex_unlock(&c->m_mtx);
    c->sigGetUserInfoResult(r);
    return 0;
}

// --- AppNetworkManager (AppNetworkManager.cpp; shared NetBuffer pair) ---
// ADDRESS: FIRMWAREEXE 0x001d3758
// SYMBOL: _ZN17AppNetworkManager17write_func_commonEPvjjS0_
size_t AppNetworkManager::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    NetBuffer *buf = static_cast<NetBuffer *>(userdata);
    size_t total = size * nmemb;
    if (!buf->data) {
        buf->data = static_cast<char *>(malloc(total + 1));
        if (!buf->data)
            return 0;
    } else {
        char *p = static_cast<char *>(realloc(buf->data, buf->len + total + 1));
        if (!p)
            return 0;
        buf->data = p;
    }
    memcpy(buf->data + buf->len, ptr, total);
    buf->len += total;
    buf->cap = buf->len + 1;
    return total;
}

// ADDRESS: FIRMWAREEXE 0x001d37a0
// SYMBOL: _ZN17AppNetworkManager19write_func_downloadEPvjjS0_
size_t AppNetworkManager::write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    FILE *fp = static_cast<FILE *>(userdata);
    size_t total = size * nmemb;
    if (fwrite(ptr, 1, total, fp) < total) {
        printf("save download file failed: %d\n", ferror(fp));
        return (size_t)-1;
    }
    return total;
}

// --- GlobalDomainManager (GlobalDomainManager.cpp) ---
// ADDRESS: FIRMWAREEXE 0x001e4f78
// SYMBOL: _ZN14region_domainsaSERKS_
region_domains &region_domains::operator=(const region_domains &other)
{
    appUrl = other.appUrl;
    sliceWeb = other.sliceWeb;
    web = other.web;
    version = other.version;
    report = other.report;
    return *this;
}

// --- VideoNetwork (videoNetwork.cpp; shared NetBuffer pair) ---
// ADDRESS: FIRMWAREEXE 0x0020f874
// SYMBOL: _ZN12VideoNetwork17write_func_commonEPvjjS0_
size_t VideoNetwork::write_func_common(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    NetBuffer *buf = static_cast<NetBuffer *>(userdata);
    size_t total = size * nmemb;
    if (!buf->data) {
        buf->data = static_cast<char *>(malloc(total + 1));
        if (!buf->data)
            return 0;
    } else {
        char *p = static_cast<char *>(realloc(buf->data, buf->len + total + 1));
        if (!p)
            return 0;
        buf->data = p;
    }
    memcpy(buf->data + buf->len, ptr, total);
    buf->len += total;
    buf->cap = buf->len + 1;
    return total;
}

// ADDRESS: FIRMWAREEXE 0x0020f8bc
// SYMBOL: _ZN12VideoNetwork19write_func_downloadEPvjjS0_
size_t VideoNetwork::write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    FILE *fp = static_cast<FILE *>(userdata);
    size_t total = size * nmemb;
    if (fwrite(ptr, 1, total, fp) < total) {
        printf("save download file failed: %d\n", ferror(fp));
        return (size_t)-1;
    }
    return total;
}

// --- OrcaMulticast (orcaMulticast.cpp) ---
// ADDRESS: FIRMWAREEXE 0x0020fe34
// SYMBOL: _ZNK13OrcaMulticast11printerNameEv
std::string OrcaMulticast::printerName() const
{
    ffsdk::MutexLocker locker(&m_mutex);
    return m_printerName;
}

// ADDRESS: FIRMWAREEXE 0x0020fea4
// SYMBOL: _ZN13OrcaMulticast14setPrinterNameERKSs
void OrcaMulticast::setPrinterName(const std::string &name)
{
    ffsdk::MutexLocker locker(&m_mutex);
    m_printerName = name;
}

// ADDRESS: FIRMWAREEXE 0x0020ff14
// SYMBOL: _ZNK13OrcaMulticast10statusCodeEv
int OrcaMulticast::statusCode() const
{
    ffsdk::MutexLocker locker(&m_mutex);
    if ((int)m_status == 1)
        return 1;
    if ((int)m_status == 2)
        return 2;
    if ((int)m_status == 3)
        return 3;
    return 0;
}

// --- guiderWifi.cpp free func ---
// ADDRESS: FIRMWAREEXE 0x0023b368
// SYMBOL: _Z21pthreadGuiderScanWifiPv
void *pthreadGuiderScanWifi(void *arg)
{
    GuiderWifi *w = static_cast<GuiderWifi *>(arg);
    system("ifconfig wlan0 up");
    sleep(3);
    w->startInitWiFiList();
    sleep(1);
    w->sig_hideOneLableDialog();
    w->m_scanning = false;
    return 0;
}

// --- NimManager (nimManager.cpp) ---
// ADDRESS: FIRMWAREEXE 0x00254ed8
// SYMBOL: _ZN10NimManager10setRegInfoE10NimRegInfo
void NimManager::setRegInfo(NimRegInfo info)
{
    m_regInfo = info;
}

