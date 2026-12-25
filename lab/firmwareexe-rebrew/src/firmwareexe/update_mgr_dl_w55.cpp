#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <atomic>
#include <functional>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

enum update_firmware_process {
    UPDATE_IDLE = 0,
    UPDATE_DOWNLOADING = 1,
    UPDATE_DOWNLOAD_WAIT = 2,
    UPDATE_DOWNLOAD_SUCCESS = 3,
    UPDATE_DOWNLOAD_ERROR = 4,
    UPDATE_DECOMPRESSING = 5,
    UPDATE_UPGRADING = 6,
    UPDATE_UPGRADE_SUCCESS = 7,
    UPDATE_STATE_8 = 8
};

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgVersionInfo {
    PackageType type;
    int major;
    int minor;
    int patch;
    int appId;
    int platform;
    long buildTime;
};

struct CheckParam {
    std::string sn;
    std::string vid;
    std::string pid;
    std::string name;
    std::string oemName;
    PkgVersionInfo hardwareVersion;
    std::vector<PkgVersionInfo> versions;
};

struct PackageInfo {
    PackageType type;
    int forceUpdate;
    long buildTime;
    std::string ver;
    std::string md5;
    std::string url;
    std::string changelistZhCN;
    std::string changelistEn;
};

struct PackageUpdateInfo {
    int code;
    std::string msg;
    std::string sessionId;
    std::vector<PackageInfo> pkgs;
};

struct PkgDownloadInfo {
    PackageType type;
    std::string ver;
    std::string url;
    std::string dest;
};

struct DownloadParam {
    std::string vid;
    std::string pid;
    std::string sessionId;
    std::vector<PkgDownloadInfo> pkgs;
};

class UpdateServer {
public:
    struct ImplPtr { void *_ptr; void *_control; } m_impl;
    UpdateServer(int timeout, bool testEnv);
    ~UpdateServer();
    void setErrorCB(const std::function<void(int, const std::string &)> &cb);
    int download(const DownloadParam &param,
                 const std::function<void(int, const std::string &)> &errorCB,
                 const std::function<void(PackageType, double, double)> &progressCB);
};

} // namespace ffupserver

class UpdateManager : public QObject {
public:
    struct download_packet_info {
        int type;
        std::string path;
        std::string version;
        std::string md5;
    };

    std::vector<download_packet_info> m_packets;    // +0x08
    ffupserver::PackageUpdateInfo m_pkgUpdateInfo;  // +0x14
    ffupserver::PackageType m_pkgType;              // +0x2c
    ffupserver::CheckParam m_checkParam;            // +0x30
    update_firmware_process m_process;              // +0x6c
    pthread_mutex_t m_processMutex;                 // +0x70
    pthread_mutex_t m_progressMutex;                // +0x88
    pthread_mutex_t m_checkMutex;                   // +0xa0
    pthread_mutex_t m_infoMutex;                    // +0xb8
    pthread_t m_checkTid;                           // +0xd0
    bool m_checkStatus;                             // +0xd4
    std::atomic<bool> m_stopFlag;                   // +0xd5
    int m_progress;                                 // +0xd8
    ffupserver::UpdateServer m_updateServer;        // +0xdc

    int checkPacketDamage(std::string &path, std::string &md5);
    void downloadFinishedCB(int code, const std::string &msg);
    void downloadProgressCB(ffupserver::PackageType type, double total, double now);
    void sig_findNewVersion();
    int downloadLatestVersion();

    inline void setCurrentFirmwareUpdateProcess(update_firmware_process proc) {
        pthread_mutex_lock(&m_processMutex);
        m_process = proc;
        pthread_mutex_unlock(&m_processMutex);
    }
};

static const char _ctx_prev_fn[] = "prevFunction";
extern void _ctx_use_str(const char *);
static void __attribute__((used)) _ctx_ref_prev() { _ctx_use_str(_ctx_prev_fn); }

// ADDRESS: FIRMWAREEXE 0x00156700
// SYMBOL: _ZN13UpdateManager21downloadLatestVersionEv
int UpdateManager::downloadLatestVersion()
{
    setCurrentFirmwareUpdateProcess(UPDATE_DOWNLOADING);

    ffupserver::DownloadParam ddInfo;
    ddInfo.vid = "2B71";
    ddInfo.pid = "0024";
    ddInfo.sessionId = m_pkgUpdateInfo.sessionId;

    ffupserver::PkgDownloadInfo pkgDownloadInfo;
    m_packets.clear();

    download_packet_info packetInfo;
    std::string fileName;

    for (ffupserver::PackageInfo info : m_pkgUpdateInfo.pkgs) {
        pkgDownloadInfo.type = info.type;
        pkgDownloadInfo.ver = info.ver;
        pkgDownloadInfo.url = info.url;
        switch (info.type) {
        case ffupserver::PKG_KERNEL:
            fileName = std::string("kernel/") + "kernel-" + pkgDownloadInfo.ver + ".tar.xz";
            break;
        case ffupserver::PKG_CONTROL:
            fileName = std::string("control/") + "control-" + pkgDownloadInfo.ver + ".tar.xz";
            break;
        case ffupserver::PKG_LIBRARY:
            fileName = std::string("library/") + "library-" + pkgDownloadInfo.ver + ".tar.xz";
            break;
        case ffupserver::PKG_SOFTWARE:
            fileName = std::string("software/") + "software-" + pkgDownloadInfo.ver + ".tar.xz";
            break;
        default:
            break;
        }
        pkgDownloadInfo.dest = std::string("/opt/PROGRAM/") + fileName;
        qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                 << "ddInfo.dest: " << QString::fromStdString(pkgDownloadInfo.dest);

        packetInfo.type = pkgDownloadInfo.type;
        packetInfo.path = pkgDownloadInfo.dest;
        packetInfo.version = pkgDownloadInfo.ver;
        packetInfo.md5 = info.md5;
        m_packets.push_back(packetInfo);

        if (checkPacketDamage(pkgDownloadInfo.dest, packetInfo.md5) == 0) {
            continue;
        }
        ddInfo.pkgs.push_back(pkgDownloadInfo);
    }

    if (ddInfo.pkgs.empty()) {
        qDebug() << "download success";
        setCurrentFirmwareUpdateProcess(UPDATE_DOWNLOAD_SUCCESS);
        sig_findNewVersion();
    } else {
        int ret = m_updateServer.download(
            ddInfo,
            std::bind(&UpdateManager::downloadFinishedCB, this, std::placeholders::_1, std::placeholders::_2),
            std::bind(&UpdateManager::downloadProgressCB, this, std::placeholders::_1, std::placeholders::_2, std::placeholders::_3));
        if (ret != 0) {
            qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                     << "download error: " << ret;
            return -1;
        }
        setCurrentFirmwareUpdateProcess(UPDATE_DOWNLOAD_WAIT);
    }
    return 0;
}

static void __attribute__((used)) _ctx_bind_outline(UpdateManager *self, void (*sink)(const std::function<void(int, const std::string &)> &))
{
    sink(std::bind(&UpdateManager::downloadFinishedCB, self, std::placeholders::_1, std::placeholders::_2));
}
