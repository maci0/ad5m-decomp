#include <stdint.h>
#include <stddef.h>
#include <pthread.h>
#include <unistd.h>
#include <atomic>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_update_manager_rodata_anchor() { return __func__; }

enum update_firmware_process {
    UPDATE_IDLE = 0,
    UPDATE_DOWNLOAD_SUCCESS = 3,
    UPDATE_DOWNLOAD_ERROR = 4,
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
    int stopDownload();
};
} // namespace ffupserver

void *checkUpdatePthread(void *arg);

class UpdateManager : public QObject {
public:
    struct download_packet_info {
        int type;
        std::string path;
        std::string url;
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

    inline bool getCheckUpdateStatus() {
        pthread_mutex_lock(&m_checkMutex);
        bool st = m_checkStatus;
        pthread_mutex_unlock(&m_checkMutex);
        return st;
    }

    inline void setCheckUpdateStatus(bool st) {
        pthread_mutex_lock(&m_checkMutex);
        m_checkStatus = st;
        pthread_mutex_unlock(&m_checkMutex);
    }

    inline void setCurrentFirmwareUpdateProcess(update_firmware_process proc) {
        pthread_mutex_lock(&m_processMutex);
        m_process = proc;
        pthread_mutex_unlock(&m_processMutex);
    }

    inline void getCurrentFirmwareUpdateProcess(update_firmware_process &proc) {
        pthread_mutex_lock(&m_processMutex);
        proc = m_process;
        pthread_mutex_unlock(&m_processMutex);
    }

    inline void setCurrentPacketDownloadProgress(ffupserver::PackageType type, int progress) {
        pthread_mutex_lock(&m_progressMutex);
        m_progress = progress;
        m_pkgType = type;
        pthread_mutex_unlock(&m_progressMutex);
    }

    int checkUpdateFromUpdateSever();
    int checkAllPacketDamage();
    void sig_findNewVersion();

    void downloadProgressCB(ffupserver::PackageType type, double dlTotal, double dlNow);
    void startCheckUpdatePthread();
    void downloadFinishedCB(int code, const std::string &msg);
    int getFileMD5SUM(std::string &path, std::string &md5);
};

// ADDRESS: FIRMWAREEXE 0x00154d64
// SYMBOL: _ZN13UpdateManager18downloadProgressCBEN10ffupserver11PackageTypeEdd
void UpdateManager::downloadProgressCB(ffupserver::PackageType type, double dlTotal, double dlNow) {
    if (m_stopFlag.load(std::memory_order_acquire)) {
        return;
    }
    if (!(dlTotal >= 1.0)) {
        return;
    }
    int progress = (int)(dlNow * 100.0 / dlTotal + 0.5);
    setCurrentPacketDownloadProgress(type, progress);
    qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__ << progress;
}

// ADDRESS: FIRMWAREEXE 0x00154f7c
// SYMBOL: _ZN13UpdateManager23startCheckUpdatePthreadEv
void UpdateManager::startCheckUpdatePthread() {
    if (m_checkTid != 0) {
        return;
    }
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&m_checkTid, &attr, checkUpdatePthread, this) != 0) {
        qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/common/UpdateManager.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
    pthread_detach(m_checkTid);
}

// ADDRESS: FIRMWAREEXE 0x00159138
// SYMBOL: _ZN13UpdateManager18downloadFinishedCBEiRKSs
void UpdateManager::downloadFinishedCB(int code, const std::string &msg) {
    (void)msg;
    if (m_stopFlag.load(std::memory_order_acquire)) {
        return;
    }
    qDebug() << "download completed";
    if (code != 0) {
        setCurrentFirmwareUpdateProcess(UPDATE_DOWNLOAD_ERROR);
        qDebug() << "update manager download error.";
        return;
    }
    if (checkAllPacketDamage() == 0) {
        setCurrentFirmwareUpdateProcess(UPDATE_DOWNLOAD_SUCCESS);
        sig_findNewVersion();
        qDebug() << "download success";
    }
}

