#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <atomic>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

enum update_firmware_process {
    UPDATE_IDLE = 0,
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
    UpdateServer(int timeout, bool testEnv);
    ~UpdateServer();
    void setErrorCB(const std::function<void(int, const std::string &)> &cb);
};

} // namespace ffupserver

struct UpdateConfig {
    bool testEnv;
    uint8_t pad_01[0x17];
};

class Config {
public:
    UpdateConfig *getUpdateConfig();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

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

    UpdateManager();
    virtual ~UpdateManager();

    void stopCheckUpdatePthread();
    void errorOccured(int code, const std::string &msg);
    void sig_upgradeCompleted();
    int upgradeFirewareToPrinter();

    inline void setCurrentFirmwareUpdateProcess(update_firmware_process proc) {
        pthread_mutex_lock(&m_processMutex);
        m_process = proc;
        pthread_mutex_unlock(&m_processMutex);
    }
};

// ADDRESS: FIRMWAREEXE 0x001553dc
// SYMBOL: _ZN13UpdateManagerD2Ev
UpdateManager::~UpdateManager()
{
    qCritical() << "../source/common/UpdateManager.cpp" << __FUNCTION__;
    m_stopFlag.store(true, std::memory_order_release);
    stopCheckUpdatePthread();
}

// ADDRESS: FIRMWAREEXE 0x00155a88
// SYMBOL: _ZN13UpdateManagerC1Ev
UpdateManager::UpdateManager()
    : m_packets(),
      m_pkgType(ffupserver::PKG_KERNEL),
      m_progress(0),
      m_updateServer(30, getConfigFile()->configFile()->getUpdateConfig()->testEnv)
{
    qCritical() << "../source/common/UpdateManager.cpp" << __FUNCTION__
                << "update server url: testEnv ="
                << getConfigFile()->configFile()->getUpdateConfig()->testEnv;
    m_updateServer.setErrorCB(
        std::bind(&UpdateManager::errorOccured, this, std::placeholders::_1, std::placeholders::_2));
    m_checkStatus = true;
    m_checkTid = 0;
    m_process = UPDATE_IDLE;
    m_stopFlag.store(false, std::memory_order_release);
    pthread_mutex_init(&m_progressMutex, NULL);
    pthread_mutex_init(&m_checkMutex, NULL);
    pthread_mutex_init(&m_processMutex, NULL);
    pthread_mutex_init(&m_infoMutex, NULL);
    if (access("/opt/PROGRAM/", 0) != 0) {
        mkdir("/opt/PROGRAM/", 0777);
    }
    std::string kernelDir = std::string("/opt/PROGRAM/") + std::string("kernel/");
    if (access(kernelDir.c_str(), 0) != 0) {
        mkdir(kernelDir.c_str(), 0777);
    }
    std::string controlDir = std::string("/opt/PROGRAM/") + std::string("control/");
    if (access(controlDir.c_str(), 0) != 0) {
        mkdir(controlDir.c_str(), 0777);
    }
    std::string libraryDir = std::string("/opt/PROGRAM/") + std::string("library/");
    if (access(libraryDir.c_str(), 0) != 0) {
        mkdir(libraryDir.c_str(), 0777);
    }
    std::string softwareDir = std::string("/opt/PROGRAM/") + std::string("software/");
    if (access(softwareDir.c_str(), 0) != 0) {
        mkdir(softwareDir.c_str(), 0777);
    }
}

// ADDRESS: FIRMWAREEXE 0x00153a24
// SYMBOL: _ZN13UpdateManager24upgradeFirewareToPrinterEv
int UpdateManager::upgradeFirewareToPrinter()
{
    setCurrentFirmwareUpdateProcess(UPDATE_UPGRADING);
    system("mkdir -p /data/AppConfig");
    system(QString("cp %1 %2").arg("/opt/config/Adventurer5M.json").arg("/data/AppConfig/Adventurer5M.json.bak").toStdString().c_str());
    system(QString("cp %1 %2").arg("/opt/config/PowerOff").arg("/data/AppConfig/PowerOff.bak").toStdString().c_str());
    system(QString("cp %1 %2").arg("/opt/config/printer.cfg").arg("/data/AppConfig/printer.cfg.bak").toStdString().c_str());
    system(QString("cp %1 %2").arg("/opt/config/printer.base.cfg").arg("/data/AppConfig/printer.base.cfg.bak").toStdString().c_str());
    sync();

    for (download_packet_info info : m_packets) {
        QFileInfo fileInfo(QString::fromStdString(info.path));
        std::string dir = fileInfo.absolutePath().toStdString();
        std::string runSh = dir + "/" + info.version + "/run.sh";
        std::cout << runSh << std::endl;
        if (info.type == 2) {
            if (access(runSh.c_str(), 0) == 0) {
                system(runSh.c_str());
            }
        } else if (info.type == 3) {
            if (access(runSh.c_str(), 0) == 0) {
                system(runSh.c_str());
            }
        } else if (info.type == 0) {
            if (access(runSh.c_str(), 0) == 0) {
                system(runSh.c_str());
            }
        }
    }
    sig_upgradeCompleted();
    setCurrentFirmwareUpdateProcess(UPDATE_UPGRADE_SUCCESS);
    return 0;
}

// UNPROMOTED-CTX: stock TU also binds downloadFinishedCB, outlining the std::function ctor
static void __attribute__((used)) _ctx_bind_outline(UpdateManager *self, void (*sink)(const std::function<void(int, const std::string &)> &))
{
    sink(std::bind(&UpdateManager::errorOccured, self, std::placeholders::_1, std::placeholders::_2));
}
