#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string>
#include <vector>

#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

class UpdateManager : public QObject {
public:
    struct download_packet_info {
        int type;
        std::string path;
        std::string version;
        std::string s0c;
    };

    std::vector<download_packet_info> m_downloadPackets; // +0x08
    uint8_t pad_14[0x58];                                // +0x14..+0x6b
    int m_status;                                        // +0x6c
    pthread_mutex_t m_statusMutex;                       // +0x70

    int decompressPacketToTempDir();
    int renameTempDirToVersionDir();
};

// ADDRESS: FIRMWAREEXE 0x00152f14
// SYMBOL: _ZN13UpdateManager25decompressPacketToTempDirEv
int UpdateManager::decompressPacketToTempDir()
{
    pthread_mutex_lock(&m_statusMutex);
    m_status = 5;
    pthread_mutex_unlock(&m_statusMutex);

    if (!m_downloadPackets.empty()) {
        for (download_packet_info info : m_downloadPackets) {
            QFileInfo fileInfo(QString::fromStdString(info.path));
            std::string dir = fileInfo.absolutePath().toStdString();
            std::string tempDir = dir + "/temp";
            if (access(tempDir.c_str(), 0) == 0) {
                remove(tempDir.c_str());
            }
            mkdir(tempDir.c_str(), 0775);
            sync();
            std::string cmd = std::string("tar -xvf ") + info.path + std::string(" -C ") + tempDir;
            system(cmd.c_str());
            sync();
        }
    }
    return 0;
}

// UNPROMOTED-CTX: sibling from update_mgr_w21.cpp (already RELOC at 0x001534e8)
int UpdateManager::renameTempDirToVersionDir()
{
    for (download_packet_info info : m_downloadPackets) {
        QFileInfo fileInfo(QString::fromStdString(info.path));
        std::string dir = fileInfo.absolutePath().toStdString();
        std::string tempDir = dir + "/temp";
        std::string versionDir = dir + "/" + info.version;
        if (access(versionDir.c_str(), 0) == 0) {
            std::string cmd = std::string("rm -rf ") + versionDir;
            system(cmd.c_str());
        }
        if (access(tempDir.c_str(), 0) == 0) {
            rename(tempDir.c_str(), versionDir.c_str());
        }
        sync();
    }
    return 0;
}

// UNPROMOTED-CTX: sibling calling toStdString() for ~QByteArray() TU outlining
static std::string __attribute__((used)) ctx_qba_outline(QString s) {
    std::string a = s.toStdString();
    std::string b = s.toStdString();
    return a + b;
}
