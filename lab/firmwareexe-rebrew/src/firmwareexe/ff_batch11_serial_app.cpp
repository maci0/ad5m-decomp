// TU boundary (consolidation review): -O2 Qt TUs consolidated by class
// cluster, definitions in class-block order below (FlashClient/
// PolarClient/AppClient emit slots, SerialObject cmds/temps/fans/power,
// AppClient Qt slots, GlobalDomainManager, HttpCmdManager; VA ranges
// per ADDRESS anchors: SerialObject 0x000b5508-0x000bb940 + 0x000b5a10/
// 0x000b78c0/0x000bb3a0/0x000bda50, AppClient emit 0x001b1b00 + slots
// 0x001b1264/0x001b1cb0/0x001b1d2c, GlobalDomainManager
// 0x001ded40-0x001df420, HttpCmdManager 0x001d5964). All share the -O2
// Qt-include flags recorded in rebrew-functions.toml; do not merge -O0
// ffsdk/OSS TUs here. AppClient::appFastUpdateStatus (0x001b11a0) is
// bound in the canonical plain -O2 AppClient TU (app_client.cpp, 31
// rows); the Qt-include AppClient slots here (0x001b1264+) stay
// separate because moving the plain rows under Qt cflags breaks
// their codegen. All rows here are first-party, not library-attributed.
// LIBRARY audit re-verified 2026-12-15 (rebrew 6.154.0, match-lib
// --dry-run only): zero LIBRARY rows bound here (33 FUNCTION/RELOC
// first-party rows, 4836B; toolchain-archive probes libstdc++.a
// 5/170B already LIBRARY, libc_nonshared.a 5/96B not yet tomled,
// libgcc.a/libsupc++.a 0; upstream source-dir dry-runs zlib 29/-O3
// 15392B, libqrencode 32/-O2 3350B, librtmp 56/-O2 6798B,
// paho-mqtt-c 156/-O3 -fPIC 22264B -- all already LIBRARY) touch
// none of this TU's VAs. Do not hand-edit toml.
// Original STT_FILE provenance (tu-coverage.txt / cpp_elf_import.py tus):
// SerialObject.cpp 20 (0xb5508-0xbda50 VA range, incl. tails above),
// FlashClient.cpp 2 (0x102a2c/0x102ab8), PolarClient.cpp 1 (0x15ef3c),
// appClient.cpp 4 (0x1b1264-0x1b1d2c incl. emit 0x1b1b00),
// HttpCmdManager.cpp 1 (0x1d5964), GlobalDomainManager.cpp 5
// (0x1ded40-0x1df420). Split into those stock names needs toml
// source-bound rebind via rebrew tooling (never hand-edit toml) plus
// rehome; block order below must not change meanwhile (see below).
// Consolidation plan (tools/cpp_elf_import.py consolidate, read-only,
// 2026-12-13): conflict-free, all -O2. SerialObject.cpp -> serialobject.cpp
// movable here: 0xb5508,0xb5598,0xb5628,0xb56b8,0xb5744,0xb5a10,0xb5ab0,
// 0xb5b34,0xb5bb8,0xb5c3c,0xb5cc0,0xb5d44,0xb78c0,0xbb3a0,0xbb474,0xbb7f0,
// 0xbb860,0xbb8d0,0xbb940,0xbda50 (20; target already_home 36 in
// serial_object.cpp -- plain-cflags companions stay there, do not merge
// flag variants without per-VA re-verify). Remaining rows here target:
// FlashClient/PolarClient/AppClient emit slots, GlobalDomainManager
// (0x1ded40-0x1df420), HttpCmdManager 0x1d5964. Actual moves need
// rebrew source rehome per VA into new serialobject.cpp etc. plus
// moving bodies -- blocked here because destination files and
// rebrew-functions.toml are outside this lane writable scope; until
// then this TU stays as the verified -O2 Qt cluster. moc_SerialObject/
// moc_Serial already home (moc_serial_object.cpp/moc_serial.cpp, 0 movable).
// Definition order below is load-bearing within this TU (verified:
// reordering blocks, even moving the unrelated setDeviceInfo block
// earlier, flips AppClient::getIpAddress 0x001b1cb0 RELOC->SIZE_MISMATCH
// via in-TU inline expansion); keep the class-cluster order as-is.
// GlobalDomainManager::setDeviceInfo (0x001ded40) therefore stays at
// the tail after HttpCmdManager::getRequestInfo, with _b11_qba_pad.

#include <QtCore/QString>
#include <QtCore/QMutex>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <stdint.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <pthread.h>
#include <string>
#include <vector>

enum Machine_Status {
    Machine_Status_Idle = 0,            // ff_batch11_mainwindow.cpp:120
    Machine_Status_CloudLoading = 16    // (setMainMachineStatus arg)
};

enum Icon_Type {
    Icon_Type_Error = 1
};

enum APIType {
    APIType_Default = 0
};

struct PrintContinueConfig {
    // Config object sits at SerialObject+0xb4 (serial_object.cpp flat
    // layout): int store @Serial+0xd0 = config+0x1c (setSpeedPrinting),
    // QString stores @Serial+0xec/+0xf0/+0xf4/+0xf8 = config
    // +0x38/+0x3c/+0x40/+0x44, QString @Serial+0xfc = config+0x48
    // (setzAdjustPrinting), m_str @config+0x68 = Serial+0x11c.
    uint8_t pad0[0x1c];
    int m_speedPrinting; // +0x1c
    uint8_t pad1[0x38 - 0x20];
    QString m_coolLeftFan;  // +0x38
    QString m_coolRightFan; // +0x3c
    QString m_chamberFan;   // +0x40
    QString m_clearFan;     // +0x44
    QString m_zAdjustPrinting; // +0x48
    uint8_t pad2[0x68 - 0x4c];
    QString m_str; // +0x68
};

class CPowerSavingModeFile {
public:
    // Stock singleton _ZZ19PowerSavingModeFilevE19PowerSavingModeFile
    // @0x6a20d8, OBJECT .bss, size 12 (guard @0x6a20d4, size 4); ctor
    // initializes member at this+8. Empty class here would be size 1.
    // Interior per canonical ff_batch10_serial_free.cpp (ctor @0x12af9c:
    // QFileC1 +0x00, then QMutexC1 +0x08; get/set lock this+8):
    // 8B QFile head + 4B QMutex = 12B. Typed with the real Qt 4.8.6
    // headers already included above (QFile/QMutex, sizeof 8/4 under
    // the Qt cflags); no body here constructs it, so codegen for
    // loadPowerCfgFile (call through the factory) is unchanged.
    QFile m_file;   // +0x00 (8B: vptr + d_ptr)
    QMutex m_mutex; // +0x08 (4B: d_ptr)
    void getPowerSavingMode(PrintContinueConfig &cfg);
};

CPowerSavingModeFile &PowerSavingModeFile();

// Flat head (no base named: bodies here only call setMainMachineStatus
// / getMainNetworkIp and read the stream addrs; naming QMainWindow
// would change this TU's codegen). Offsets canonical per
// main_window.cpp / ff_batch11_mainwindow.cpp MainWindow: +0x130 is
// inside their pad0e2 span (+0xfc..+0x140, no evidenced name there
// either) -- kept as anonymous pad, unused here; no field name is
// invented for it (prior m_polarStatus had no binary evidence).
// m_streamAddr @+0x160 (AppClient::getStreamAddress 0x1b1d3c
// ldr.w [r3,#0x160]), m_hlsStreamAddr @+0x164 (getHlsStreamAddress
// 0x1b1dcc ldr.w [r3,#0x164]; ff_batch8_ui_dialogs.cpp same slot).
class MainWindow {
public:
    uint8_t pad0[0x160];
    QString m_streamAddr;    // +0x160
    QString m_hlsStreamAddr; // +0x164

    static MainWindow *instMainWindow;
    void setMainMachineStatus(Machine_Status status);
    QString getMainNetworkIp();
};

class FlashClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void sig_cloudDownloadErrorDialogShow(Icon_Type icon, QString msg);
    void emitCloudDownloadProgressShow(QString a, QString b);
    void emitCloudDownloadErrorDialogShow(QString a, QString msg);
};

class PolarClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void emitCloudDownloadProgressShow(QString a, QString b);
};

// Consolidated AppClient declaration block (previously a second
// AppClient class at the GlobalDomainManager/SerialObject boundary
// below): emit/slot declarations grouped with the other emit-client
// classes above; definition bodies further below unchanged.
class AppClient {
public:
    void sig_cloudDownloadProgressShow(QString a, QString b, bool flag);
    void systemNoticeMsg(QString a, QString b);
    void emitCloudDownloadProgressShow(QString a, QString b);
    void slotSystemNoticeMsg(std::string a, std::string b);
    std::string getIpAddress();
    std::string getStreamAddress();
    std::string getHlsStreamAddress();
    void deleteLogFile(QString path);
};

class AppNetworkManager; // canonical ff_batch10_net_cloud.cpp (m_net type)

// Canonical layout (m_net typed AppNetworkManager* per ff_batch10_net_cloud.cpp) HttpCmdManager
// (QObject head 8B flat here: no base named, as in ff_batch10's own
// AppClient note -- naming the stub QObject would churn cleanup
// codegen for the bodies below). Field types now the real ones:
// pthread_t m_thread + m_threadStarted, std::vector<AckItem> m_acks
// (AckItem = 5 std::strings, ackMsg args) instead of byte pads.
// m_mqttOnline stays volatile (ff_batch11_print_wifi.cpp: target
// emits ldrb+uxtb; dropping volatile changes codegen). Request
// strings named from start() @0x001dada4: stores arg1->+0x24,
// arg2->+0x28, arg3->+0x2c (@0x001daf16/20/2a) then header labels
// "baseUrl=" @0x003c3b28, "authToken=" @0x003c3b34, "clientId="
// @0x003c3b40 built from +0x24/+0x28/+0x2c (@0x001db144/2a8/402);
// corroborated by updateAuthToken @0x001d7fa0 storing into +0x28
// and start's "invalid params: baseUrl or authToken is empty" guard
// on args 1/2. +0x30 u64 cursor: start stores its 4th (stack u64)
// arg there (@0x001daf38 strd [this,#0x30]); both callers pass
// Config::getCmdLastMsgId() (@0x001b8650/@0x001b9c64, strd [sp]),
// and doFlushAcks advances it (@0x001d72d8 strd [this,#0x30]).
class HttpCmdManager {
public:
    struct AckItem {
        std::string a; // ackMsg args (AppClient::ackCmdResult forwards 5)
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    uint8_t pad0[0x08]; // QObject head (vptr + d_ptr)
    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    uint8_t pad1b[0x14 - 0x11];
    QMutex m_mutex;               // +0x14
    std::vector<AckItem> m_acks;  // +0x18 (size 0x0c -> 0x24)
    std::string m_baseUrl;   // +0x24 ("baseUrl=" label above)
    std::string m_authToken; // +0x28 (updateAuthToken target)
    std::string m_clientId;  // +0x2c ("clientId=" label above)
    // Trailing fields per canonical ff_batch10_net_cloud.cpp
    // HttpCmdManager (m_cmdLastMsgId +0x30, m_u38 +0x38, m_u40 +0x40,
    // m_u48 +0x48, m_net +0x50; m_u* kept offset-named: no semantic
    // name evidenced in any TU). Declared only here: this TU's
    // getRequestInfo touches +0x24..+0x2c only, so codegen is
    // unchanged; they keep sizeof/offsets canonical. +0x30 is
    // the cmd last-msg-id cursor evidenced above.
    uint64_t m_cmdLastMsgId; // +0x30
    uint32_t m_u38; // +0x38
    uint64_t m_u40; // +0x40
    uint64_t m_u48; // +0x48
    AppNetworkManager *m_net; // +0x50 (canonical ff_batch10_net_cloud.cpp)

    bool isMqttOnline();
    bool getRequestInfo(std::string &a, std::string &b, std::string &c);
};

// m_apiDomain is region_domains::appUrl (+0x28): canonical type per
// ff_batch10_net_cloud.cpp / global_domain_manager.cpp (5 strings
// appUrl/sliceWeb/web/version/report, names from Config::
// setRegionDomains key loads). isLanded/getApiDomain read appUrl
// (empty check / copy at +0x28), so the nested name is evidenced.
// m_stop is volatile in canonical ff_batch10_net_cloud.cpp /
// global_domain_manager.cpp; sleepUntilDue's `while (!m_stop)` here
// reloads it each iteration across the opaque sleep() call, so
// volatile is codegen-neutral (verified RELOC by rebrew test).
struct region_domains {
    std::string appUrl;    // +0x00 (m_apiDomain in this TU's bodies)
    std::string sliceWeb;  // +0x04
    std::string web;       // +0x08
    std::string version;   // +0x0c
    std::string report;    // +0x10
};

class GlobalDomainManager {
public:
    uint8_t pad0[0x08]; // QObject head
    volatile bool m_stop;     // +0x08 (canonical volatile; see above)
    volatile pthread_t m_thread; // +0x0c (volatile per canonical
                              // ff_batch10_net_cloud.cpp /
                              // global_domain_manager.cpp)
    bool m_threadStarted;     // +0x10
    uint8_t pad0b[0x14 - 0x11];
    QMutex m_mutex;           // +0x14
    std::string m_s18;        // +0x18 (unused in canonical TU too)
    std::string m_deviceId;   // +0x1c ("sn=" arg in doPullOnce; name per
                              // ff_batch10_net_cloud.cpp/global_domain_manager.cpp)
    std::string m_model;      // +0x20 ("model=" arg in doPullOnce @0x1e2b7e;
                              // was m_deviceType, canonical ff_batch10)
    std::string m_fwVersion;  // +0x24 ("fw_version=" arg in doPullOnce
                              // @0x1e2bda; was m_checkCode, canonical ff_batch10)
    region_domains m_domains; // +0x28 (5 strings -> +0x3c)
    bool m_forceRefresh;      // +0x3c (sleepUntilDue ldrb [r4,#0x3c])
    bool m_accelerate;        // +0x3d (setAccelerate @0x1e0068
                              // ldrb/strb [r4,#0x3d] @0x1e00a6/0x1e00b6,
                              // tag "setAccelerate" @0x3c3d0c, format
                              // "accelerate=" @0x3c3df4; was m_b3d)
    bool m_keepAlive;         // +0x3e (setKeepAlive @0x1e0334 ldrb/strb
                              // [r4,#0x3e] @0x1e0372/0x1e0382, tag
                              // @0x3c3d1c, "keepAlive=" @0x3c3e00; was
                              // m_fastRefresh)
    uint8_t pad_fail[0x01];   // +0x3f (align m_failCount)
    uint32_t m_failCount;     // +0x40
    uint8_t pad_next[0x04];   // +0x44..+0x47 (align m_nextRefreshMs)
    uint64_t m_nextRefreshMs; // +0x48
    uint64_t m_rngState;      // +0x50
    uint32_t m_emptyDataCount; // +0x58
    // Trailing field per canonical ff_batch10_net_cloud.cpp /
    // global_domain_manager.cpp (ctor 0x1dec3c m_net=new
    // AppNetworkManager(10); dtor deletes it). Declared only:
    // this TU's bodies touch +0x40/+0x48/+0x58, so unchanged.
    AppNetworkManager *m_net; // +0x5c (canonical ff_batch10_net_cloud.cpp)

    void resetEmptyDataCount();
    bool isLanded();
    std::string getApiDomain();
    void setDeviceInfo(const std::string &a, const std::string &b, const std::string &c);
    void sleepUntilDue();
};

class ClientAPI;
class SerialObject {
public:
    // Interior carved per canonical serial_object.cpp SerialObject
    // (QObject 8B head + same absolute offsets; bodies here touch
    // only m_temperatureMutex/m_mutex/m_temperatureStr/
    // m_sendG28Status/fan bools below, so declared-only typed
    // fields are codegen-neutral -- offsets/sizes unchanged).
    uint8_t pad0[0x08]; // QObject head (vptr + d_ptr)
    QMutex m_recoveryMutex;   // +0x08 (serial_object.cpp)
    uint8_t pad0b[0x0d];      // +0x0c..+0x19
    bool m_canPoweroff;       // +0x19 (setCanPoweroff target)
    uint8_t pad1a[0x0e];      // +0x1a..+0x28
    QMutex m_temperatureMutex; // +0x28 (setTemperatureStr adds r4,r0,#0x28)
    QMutex m_mutex;            // +0x2c (temp getters add r5,r0,#0x2c)
    uint8_t pad1b2[0x04];      // +0x30..+0x34
    QMutex m_e0Mutex;          // +0x34 (serial_object.cpp)
    QMutex m_homedMutex;       // +0x38
    QMutex m_printingMutex;    // +0x3c
    QMutex m_filamentLenMutex; // +0x40
    QString m_temperatureStr;  // +0x44 (setTemperatureStr add.w r0,r5,#0x44)
    uint8_t pad1c2[0x04];      // +0x48..+0x4c
    int m_recoveryPrintSize;   // +0x4c (serial_object.cpp)
    uint8_t pad1c[0x04];       // +0x50..+0x54
    float m_currentPrintFilamentLength; // +0x54
    uint8_t pad1d[0x08];       // +0x58..+0x60
    pthread_t m_realPthread;   // +0x60
    int m_recvId;              // +0x64
    QMutex m_recvIdMutex;      // +0x68
    ClientAPI *m_clientApi;    // +0x6c
    bool m_hostHappendError;   // +0x70
    bool m_stopBuild;          // +0x71
    bool m_buildPaused;        // +0x72
    uint8_t pad2[0x01];        // +0x73
    bool m_sendG28Status;      // +0x74
    bool m_saveConfig;         // +0x75 (serial_object.cpp)
    bool m_connectFlashPrint;  // +0x76
    bool m_isPrinting;         // +0x77
    uint8_t pad3[0x01];        // +0x78
    bool m_e0Filament;         // +0x79
    bool m_rightFilamentDetect; // +0x7a
    uint8_t pad3b[0x01];       // +0x7b
    bool m_coolLeftFanEnabled;  // +0x7c (setCoolLeftFanControl strb)
    bool m_coolRightFanEnabled; // +0x7d
    bool m_chamberFanEnabled;   // +0x7e (setChamberFanControl strb [r0,#0x7e])
    bool m_clearFanEnabled;     // +0x7f
    float m_coolRightFanValue;  // +0x80 (serial_object.cpp)
    QMutex m_coolRightFanMutex; // +0x84
    int m_realPrintSpeed;       // +0x88
    QMutex m_realPrintSpeedMutex; // +0x8c
    uint8_t pad3c[0x24];        // +0x90..+0xb4
    PrintContinueConfig m_powerCfg; // +0xb4 (loadPowerCfgFile add.w r1,r4,#0xb4)
    QMutex m_powerCfgMutex;         // +0x120 (config 0x6cB -> 0x120)
    QString m_powerStr;             // +0x124 (loadPowerCfgFile add.w r0,r4,#0x124)
    // Interior per canonical serial_object.cpp SerialObject
    // (+0x128..+0x198 was pad4 here; no body in this TU touches
    // these, so expanding to the typed canonical fields is
    // codegen-neutral -- same offsets/sizes).
    uint8_t pad4[0x18];             // +0x128..+0x13f (serial_object.cpp/
                                    // ff_batch11_qt_core.cpp SerialObject
                                    // pad4; no this+0x128 access in
                                    // load/savePowerCfgFile, serialOpen/
                                    // Close, startPrintPthread,
                                    // testReadPrint, initPrinterFan)
    int m_printFileTemperature;     // +0x140
    uint8_t pad5a[0x30];            // +0x144..+0x173
    bool m_flagSpeed;               // +0x174
    bool m_flagZ;                   // +0x175
    bool m_pad176;                  // +0x176
    bool m_flagRightCoolFan;        // +0x177
    bool m_flagChamberFan;          // +0x178
    uint8_t pad5b2[0x1f];           // +0x179..+0x197
    int m_nozzleRightRealTemp;  // +0x198
    int m_nozzleRightTargetTemp; // +0x19c
    int m_bedRealTemp;          // +0x1a0
    int m_bedTargetTemp;        // +0x1a4
    int m_weightValue;          // +0x1a8
    int m_tvocValue;            // +0x1ac
    bool m_homedStatus;             // +0x1b0
    uint8_t pad5b[0x03];            // +0x1b1..+0x1b3
    // Tail per canonical serial_object.cpp SerialObject (this TU's
    // bodies stop at the temp getters +0x198..+0x1ac, so completing
    // the tail is layout-only; same pattern as ff_batch11_qt_core.cpp
    // SerialObject tail). VirtualSdcardInfo as recovered in
    // serial_object.cpp (getVSInfoFilament): 20B at +0x1b4.
    struct VirtualSdcardInfo {
        bool b0;          // +0x00
        bool b1;          // +0x01
        uint8_t pad[2];   // +0x02
        std::string name; // +0x04 (4B pre-dual-ABI)
        float f8;         // +0x08
        int i12;          // +0x0c
        int i16;          // +0x10
    };
    VirtualSdcardInfo m_vsInfo; // +0x1b4 (20B -> +0x1c8)
    QMutex m_vsMutex;           // +0x1c8
    uint8_t pad5c[0x14];        // +0x1cc..+0x1df
    float m_layerHeight;        // +0x1e0 (setLayerHeight @0xc2048)

    QString sendGcodeCmd(QString cmd, bool b1, APIType api, bool b2, bool b3);
    void clearFanValue(float val);

    void doDelayCmd(QString cmd);
    QString cmdProbeCalibration();
    QString cmdBedCalibration();
    QString cmdShaperCalibration();
    void cmdPidCalibration();

    int getNozzleRightRealTemp();
    int getNozzleRightTargetTemp();
    int getWeightValue();
    int getTvocValue();
    int getBedRealTemp();
    int getBedTargetTemp();

    void setChamberFanControl(float val);
    void setCoolLeftFanControl(float val);
    void setCoolRightFanControl(float val);
    void setClearFanControl(bool enable);
    void setttingClearFan(bool enable);
    void setTemperatureStr(QString str);
    void loadPowerCfgFile();
    void doCalibrationBeforePrinting();
    void setRightNozzleTemp(int temp);
    void pausePrintDo();
};

// ADDRESS: FIRMWAREEXE 0x00102a2c
// SYMBOL: _ZN11FlashClient29emitCloudDownloadProgressShowE7QStringS0_
void FlashClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x00102ab8
// SYMBOL: _ZN11FlashClient32emitCloudDownloadErrorDialogShowE7QStringS0_
void FlashClient::emitCloudDownloadErrorDialogShow(QString, QString msg)
{
    MainWindow::instMainWindow->setMainMachineStatus(Machine_Status_Idle);
    sig_cloudDownloadErrorDialogShow(Icon_Type_Error, msg);
}

// ADDRESS: FIRMWAREEXE 0x0015ef3c
// SYMBOL: _ZN11PolarClient29emitCloudDownloadProgressShowE7QStringS0_
void PolarClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x001b1b00
// SYMBOL: _ZN9AppClient29emitCloudDownloadProgressShowE7QStringS0_
void AppClient::emitCloudDownloadProgressShow(QString a, QString b)
{
    sig_cloudDownloadProgressShow(a, b, true);
}

// ADDRESS: FIRMWAREEXE 0x000bb474
// SYMBOL: _ZN12SerialObject10doDelayCmdE7QString
void SerialObject::doDelayCmd(QString cmd)
{
    sendGcodeCmd(cmd, true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x000bb7f0
// SYMBOL: _ZN12SerialObject19cmdProbeCalibrationEv
QString SerialObject::cmdProbeCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("PROBE_CALIBRATE", true, APIType_Default, false, false);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb860
// SYMBOL: _ZN12SerialObject17cmdBedCalibrationEv
QString SerialObject::cmdBedCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("BED_MESH_CALIBRATE", true, APIType_Default, false, true);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb8d0
// SYMBOL: _ZN12SerialObject20cmdShaperCalibrationEv
QString SerialObject::cmdShaperCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("SHAPER_CALIBRATE", true, APIType_Default, false, true);
    m_sendG28Status = false;
    return res;
}

// ADDRESS: FIRMWAREEXE 0x000bb940
// SYMBOL: _ZN12SerialObject17cmdPidCalibrationEv
void SerialObject::cmdPidCalibration()
{
    m_sendG28Status = true;
    QString res = sendGcodeCmd("PID_CALIBRATE HEATER=extruder TARGET=260", true, APIType_Default, false, true);
    m_sendG28Status = false;
}

// ADDRESS: FIRMWAREEXE 0x000b5ab0
// SYMBOL: _ZN12SerialObject22getNozzleRightRealTempEv
int SerialObject::getNozzleRightRealTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_nozzleRightRealTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5b34
// SYMBOL: _ZN12SerialObject24getNozzleRightTargetTempEv
int SerialObject::getNozzleRightTargetTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_nozzleRightTargetTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5bb8
// SYMBOL: _ZN12SerialObject14getWeightValueEv
int SerialObject::getWeightValue()
{
    QMutexLocker locker(&m_mutex);
    return m_weightValue;
}

// ADDRESS: FIRMWAREEXE 0x000b5c3c
// SYMBOL: _ZN12SerialObject12getTvocValueEv
int SerialObject::getTvocValue()
{
    QMutexLocker locker(&m_mutex);
    return m_tvocValue;
}

// ADDRESS: FIRMWAREEXE 0x000b5cc0
// SYMBOL: _ZN12SerialObject14getBedRealTempEv
int SerialObject::getBedRealTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_bedRealTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5d44
// SYMBOL: _ZN12SerialObject16getBedTargetTempEv
int SerialObject::getBedTargetTemp()
{
    QMutexLocker locker(&m_mutex);
    return m_bedTargetTemp;
}

// ADDRESS: FIRMWAREEXE 0x000b5508
// SYMBOL: _ZN12SerialObject20setChamberFanControlEf
void SerialObject::setChamberFanControl(float val)
{
    m_chamberFanEnabled = true;
    QString tmp;
    m_powerCfg.m_chamberFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b5598
// SYMBOL: _ZN12SerialObject21setCoolLeftFanControlEf
void SerialObject::setCoolLeftFanControl(float val)
{
    m_coolLeftFanEnabled = true;
    QString tmp;
    m_powerCfg.m_coolLeftFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b5628
// SYMBOL: _ZN12SerialObject22setCoolRightFanControlEf
void SerialObject::setCoolRightFanControl(float val)
{
    m_coolRightFanEnabled = true;
    QString tmp;
    m_powerCfg.m_coolRightFan = tmp.number(val);
}

// ADDRESS: FIRMWAREEXE 0x000b56b8
// SYMBOL: _ZN12SerialObject18setClearFanControlEb
void SerialObject::setClearFanControl(bool enable)
{
    m_clearFanEnabled = true;
    if (enable) {
        m_powerCfg.m_clearFan = "1.0";
    } else {
        m_powerCfg.m_clearFan = "0.0";
    }
}

// ADDRESS: FIRMWAREEXE 0x000b5744
// SYMBOL: _ZN12SerialObject16setttingClearFanEb
void SerialObject::setttingClearFan(bool enable)
{
    if (enable) {
        clearFanValue(100.0f);
        m_powerCfg.m_clearFan = "1.0";
    } else {
        clearFanValue(0.0f);
        m_powerCfg.m_clearFan = "0.0";
    }
}

// ADDRESS: FIRMWAREEXE 0x001b1264
// SYMBOL: _ZN9AppClient19slotSystemNoticeMsgESsSs
void AppClient::slotSystemNoticeMsg(std::string a, std::string b)
{
    systemNoticeMsg(QString::fromStdString(a), QString::fromStdString(b));
}

// ADDRESS: FIRMWAREEXE 0x001b1cb0
// SYMBOL: _ZN9AppClient12getIpAddressEv
std::string AppClient::getIpAddress()
{
    return MainWindow::instMainWindow->getMainNetworkIp().toStdString();
}

// ADDRESS: FIRMWAREEXE 0x001b1d2c
// SYMBOL: _ZN9AppClient16getStreamAddressEv
std::string AppClient::getStreamAddress()
{
    QString s = MainWindow::instMainWindow->m_streamAddr;
    return s.toStdString();
}

// ADDRESS: FIRMWAREEXE 0x001df420
// SYMBOL: _ZN19GlobalDomainManager19resetEmptyDataCountEv
void GlobalDomainManager::resetEmptyDataCount()
{
    QMutexLocker locker(&m_mutex);
    m_emptyDataCount = 0;
}

// ADDRESS: FIRMWAREEXE 0x001dedfc
// SYMBOL: _ZN19GlobalDomainManager8isLandedEv
bool GlobalDomainManager::isLanded()
{
    QMutexLocker locker(&m_mutex);
    return !m_domains.appUrl.empty();
}

// ADDRESS: FIRMWAREEXE 0x001defc4
// SYMBOL: _ZN19GlobalDomainManager12getApiDomainEv
std::string GlobalDomainManager::getApiDomain()
{
    QMutexLocker locker(&m_mutex);
    return m_domains.appUrl;
}

// ADDRESS: FIRMWAREEXE 0x001df15c
// SYMBOL: _ZN19GlobalDomainManager13sleepUntilDueEv
void GlobalDomainManager::sleepUntilDue()
{
    while (!m_stop) {
        {
            QMutexLocker locker(&m_mutex);
            if (m_forceRefresh) {
                return;
            }
            struct timeval tv;
            gettimeofday(&tv, 0);
            uint64_t nowMs = static_cast<uint64_t>(tv.tv_sec) * 1000ULL + (tv.tv_usec / 1000);
            if (nowMs >= m_nextRefreshMs) {
                return;
            }
        }
        usleep(500000);
    }
}

// ADDRESS: FIRMWAREEXE 0x000b5a10
// SYMBOL: _ZN12SerialObject17setTemperatureStrE7QString
void SerialObject::setTemperatureStr(QString str)
{
    QMutexLocker locker(&m_temperatureMutex);
    m_temperatureStr = str;
}

// ADDRESS: FIRMWAREEXE 0x000b78c0
// SYMBOL: _ZN12SerialObject16loadPowerCfgFileEv
void SerialObject::loadPowerCfgFile()
{
    QMutexLocker locker(&m_powerCfgMutex);
    PowerSavingModeFile().getPowerSavingMode(m_powerCfg);
    m_powerStr = m_powerCfg.m_str;
}

// ADDRESS: FIRMWAREEXE 0x000bb3a0
// SYMBOL: _ZN12SerialObject27doCalibrationBeforePrintingEv
void SerialObject::doCalibrationBeforePrinting()
{
    sendGcodeCmd("PROBE_CALIBRATE", true, APIType_Default, false, false);
    sendGcodeCmd("Z_OFFSET_APPLY_PROBE", true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x000bda50
// SYMBOL: _ZN12SerialObject12pausePrintDoEv
void SerialObject::pausePrintDo()
{
    setRightNozzleTemp(0);
    sendGcodeCmd("M106 S0 T0", true, APIType_Default, false, false);
    sendGcodeCmd("SET_FAN_SPEED FAN=chamber_fan SPEED=0", true, APIType_Default, false, false);
}

// ADDRESS: FIRMWAREEXE 0x001d5964
// SYMBOL: _ZN14HttpCmdManager14getRequestInfoERSsS0_S0_
bool HttpCmdManager::getRequestInfo(std::string &a, std::string &b, std::string &c)
{
    QMutexLocker locker(&m_mutex);
    a = m_baseUrl;
    b = m_authToken;
    c = m_clientId;
    return !a.empty() && !b.empty();
}

// ADDRESS: FIRMWAREEXE 0x001ded40
// SYMBOL: _ZN19GlobalDomainManager13setDeviceInfoERKSsS1_S1_
void GlobalDomainManager::setDeviceInfo(const std::string &a, const std::string &b, const std::string &c)
{
    QMutexLocker locker(&m_mutex);
    m_deviceId = a;
    m_model = b;
    m_fwVersion = c;
}

std::string _b11_qba_pad(QString s)
{
    return s.toStdString();
}

// AppClient::getHlsStreamAddress (0x001b1dbc) is defined in
// ff_batch8_ui_dialogs.cpp; not redefined here to avoid a duplicate
// ADDRESS definition.
