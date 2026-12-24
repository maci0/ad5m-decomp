#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <atomic>
#include <iostream>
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

class UpdateServer {
public:
    struct ImplPtr { void *_ptr; void *_control; } m_impl;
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

    void sig_isTheLatestVersion();
    int downloadLatestVersion();
    void checkCB(ffupserver::PackageUpdateInfo info);

    inline void setCurrentFirmwareUpdateProcess(update_firmware_process proc) {
        pthread_mutex_lock(&m_processMutex);
        m_process = proc;
        pthread_mutex_unlock(&m_processMutex);
    }
};

static const char _ctx_prev_fn[] = "prevFunction";
extern void _ctx_use_str(const char *);
static void __attribute__((used)) _ctx_ref_prev() { _ctx_use_str(_ctx_prev_fn); }

// ADDRESS: FIRMWAREEXE 0x00158088
// SYMBOL: _ZN13UpdateManager7checkCBEN10ffupserver17PackageUpdateInfoE
void UpdateManager::checkCB(ffupserver::PackageUpdateInfo info)
{
    if (m_stopFlag.load(std::memory_order_acquire)) {
        return;
    }

    m_pkgUpdateInfo.pkgs.clear();
    m_pkgUpdateInfo.code = info.code;
    m_pkgUpdateInfo.msg = info.msg;
    m_pkgUpdateInfo.sessionId = info.sessionId;
    m_pkgUpdateInfo.pkgs = info.pkgs;

    qCritical() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                << "updated package result:" << info.code
                << "package count:" << info.pkgs.size();

    if (!m_pkgUpdateInfo.pkgs.empty()) {
        for (ffupserver::PackageInfo pkg : m_pkgUpdateInfo.pkgs) {
            switch (pkg.type) {
            case ffupserver::PKG_KERNEL:
                std::cout << "kernel" << std::endl;
                break;
            case ffupserver::PKG_CONTROL:
                std::cout << "control" << std::endl;
                break;
            case ffupserver::PKG_LIBRARY:
                std::cout << "library" << std::endl;
                break;
            case ffupserver::PKG_SOFTWARE:
                std::cout << "software" << std::endl;
                break;
            default:
                break;
            }
            std::cout << pkg.ver << std::endl;
            std::cout << pkg.md5 << std::endl;
            std::cout << pkg.url << std::endl;
            std::cout << "...................." << std::endl;
            qCritical() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                        << "description:" << QString::fromStdString(pkg.changelistZhCN);
            qCritical() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                        << "descriptionEN:" << QString::fromStdString(pkg.changelistEn);
        }
        downloadLatestVersion();
    } else {
        setCurrentFirmwareUpdateProcess(UPDATE_STATE_8);
        sig_isTheLatestVersion();
    }
}
