// Wave 41 cam-sys-2000-w41
// Targets (all UNPROMOTED, compiled with linaro-arm-4.9.4-g++):
//   Base cflags: -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16
//                -mthumb -mtls-dialect=gnu -O2 -std=gnu++11 -ffunction-sections
//                -I../../build/upstream-libs/qt-4.8.6/include -Iinclude -DQT_NO_EXCEPTIONS
//   0x000f86f0 (2056 B) _ZN9CameraRun16openCameraDeviceEv
//     -> RELOC-NORMALIZED MATCH: 2056/2056 bytes (129 relocations)
//   0x001e1334 (2328 B) _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
//     -> SIZE_MISMATCH: 249/2384 bytes (2384 B, +56 B; stock outlines ~region_domains() in EH pad)
//   0x000a8898 (2348 B) _Z17addLevelPrintDatav
//     -> SIZE_MISMATCH: 300/2348 bytes (2304 B, -44 B; sub sp #108 vs #116)

#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

#include "classes/GlobalDomainManager.h"

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ / __func__ pools via ldr [pc] where stock TU does.
static const char *__attribute__((used)) s_cam_sys_2000_w41_rodata_anchor() { return __func__; }

// ============================================================================
// 1. CameraRun::openCameraDevice (0x000f86f0, 2056 B)
// ============================================================================
class CameraRun {
public:
    int openCameraDevice();
    int closeCameraDevice();

private:
    std::string m_deviceName; // +0x00
    int m_cameraFd;           // +0x04
};

// ADDRESS: FIRMWAREEXE 0x000f86f0
// SYMBOL: _ZN9CameraRun16openCameraDeviceEv
int CameraRun::openCameraDevice()
{
    qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__;
    int ret = access(m_deviceName.c_str(), F_OK);
    if (ret < 0) {
        qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__
                    << QString::fromStdString(m_deviceName) << " does not exist.";
        return ret;
    }
    m_cameraFd = open(m_deviceName.c_str(), O_RDWR | O_CLOEXEC);
    if (m_cameraFd < 0) {
        qCritical() << "../source/common/cameraRun.cpp" << __FUNCTION__
                    << "open camera device error.";
        return m_cameraFd;
    }
    closeCameraDevice();
    qDebug() << "../source/common/cameraRun.cpp" << __FUNCTION__
             << "m_cameraFd:" << m_cameraFd;
    return 0;
}

// ============================================================================
// 2. GlobalDomainManager::applyExternalDomain (0x001e1334, 2328 B)
// ============================================================================
class Config {
public:
    void setRegionDomains(const region_domains &domains);
    void setLastDomainSyncMs(long long ms);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
bool domainsEqual(const region_domains &a, const region_domains &b);

// UNPROMOTED: FIRMWAREEXE 0x001e1334
// UNPROMOTED_SYMBOL: _ZN19GlobalDomainManager19applyExternalDomainERK14region_domains
void GlobalDomainManager::applyExternalDomain(const region_domains &ext)
{
    if (ext.appUrl.empty()) {
        qDebug() << __func__ << 202 << "external api domain empty, ignore";
        return;
    }

    region_domains merged;
    {
        QMutexLocker locker(&m_mutex);
        merged = m_domains;
        if (!ext.sliceWeb.empty()) {
            merged.sliceWeb = ext.sliceWeb;
        }
        if (!ext.web.empty()) {
            merged.web = ext.web;
        }
        if (!ext.version.empty()) {
            merged.version = ext.version;
        }
        if (!ext.report.empty()) {
            merged.report = ext.report;
        }
        merged.appUrl = ext.appUrl;
    }

    Config *cfg = getConfigFile()->configFile();
    cfg->setRegionDomains(merged);
    struct timeval tv;
    gettimeofday(&tv, 0);
    long long nowMs = (long long)tv.tv_sec * 1000LL + tv.tv_usec / 1000;
    cfg->setLastDomainSyncMs(nowMs);

    bool changed = false;
    {
        QMutexLocker locker(&m_mutex);
        changed = !domainsEqual(m_domains, merged);
        m_domains = merged;
    }

    qDebug() << __func__ << 238 << "external domain applied: api="
             << QString::fromStdString(merged.appUrl)
             << " changed=" << (changed ? "true" : "false");

    if (changed) {
        emit sigDomainChanged(merged.appUrl);
    }
}

// ============================================================================
// 3. addLevelPrintData (0x000a8898, 2348 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a8898
// UNPROMOTED_SYMBOL: _Z17addLevelPrintDatav
void addLevelPrintData()
{
    QString printerPath = "/opt/config/printer.cfg";
    QString levelPath = "/opt/config/levelPrint.cfg";
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";

    QFile printerFile(printerPath);
    QFile levelFile(levelPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    QList<QString> lines;
    bool hasSaveConfig = false;
    bool printerOpened = printerFile.open(QIODevice::ReadWrite);
    if (printerOpened) {
        while (!printerFile.atEnd()) {
            QString line = QString::fromAscii(printerFile.readLine());
            lines.append(line);
            if (line.contains("SAVE_CONFIG")) {
                hasSaveConfig = true;
            }
        }
        sync();
        printerFile.close();
    }
    if (!hasSaveConfig) {
        lines.append("#\n");
        lines.append("#*# <---------------------- SAVE_CONFIG ---------------------->\n");
        lines.append("#*# DO NOT EDIT THIS BLOCK OR BELOW. The contents are auto-generated.\n");
    }

    if (levelFile.open(QIODevice::ReadWrite)) {
        while (!levelFile.atEnd()) {
            QString line = QString::fromAscii(levelFile.readLine());
            lines.append(line);
        }
        sync();
        levelFile.close();
    }

    if (printerOpened) {
        tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
        for (int i = 0; i < lines.size(); ++i) {
            tmpFile.write(lines[i].toStdString().c_str());
            qDebug() << __FUNCTION__ << " data: " << lines[i];
        }
        sync();
        tmpFile.close();
        sync();

        if (printerFile.exists()) {
            printerFile.remove();
            sync();
        }

        int retry = 5;
        while (retry > 0) {
            bool ret = tmpFile.rename(printerPath);
            qDebug() << __FUNCTION__ << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
            retry--;
        }
    }
}
