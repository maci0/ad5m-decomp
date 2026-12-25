#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>
#include <iostream>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>

namespace ffupserver {

struct PackageInfo {
    uint8_t pad_00[0x18];
    std::string zhDesc; // +0x18
    std::string enDesc; // +0x1c
};

struct PackageUpdateInfo {
    uint8_t pad_00[0x0c];
    std::vector<PackageInfo> packages; // +0x0c
};

} // namespace ffupserver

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

    QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isChinese);
    void getFileMD5SUM(std::string &filePath, std::string &md5);
};

// UNPROMOTED: FIRMWAREEXE 0x00154554
// UNPROMOTED_SYMBOL: _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
QString UpdateManager::buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isChinese) {
    QString desc("");
    QStringList seen;
    for (size_t i = 0; i < info.packages.size(); ++i) {
        QString line = isChinese ? QString().fromStdString(info.packages[i].zhDesc)
                                 : QString().fromStdString(info.packages[i].enDesc);
        if (!line.isEmpty() && !seen.contains(line)) {
            seen.append(line);
            desc += line + "\n";
        }
    }
    return desc;
}

// ADDRESS: FIRMWAREEXE 0x00156404
// SYMBOL: _ZN13UpdateManager13getFileMD5SUMERSsS0_
void UpdateManager::getFileMD5SUM(std::string &filePath, std::string &md5) {
    QFile file(QString::fromStdString(filePath));
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    QCryptographicHash hash(QCryptographicHash::Md5);
    do {
        hash.addData(file.read(4096));
    } while (!file.atEnd());
    ba = hash.result();
    file.close();
    md5 = std::string(ba.toHex().constData());
    std::cout << md5 << std::endl;
}

// UNPROMOTED-CTX: trigger std::string::_Rep::_M_dispose.part.* partial inlining
extern std::string _ctx_get_str();
static void __attribute__((used)) _ctx_dispose_part0() {
    std::string a = _ctx_get_str();
    std::string b = _ctx_get_str();
    std::string c = _ctx_get_str();
    std::string d = _ctx_get_str();
    (void)a; (void)b; (void)c; (void)d;
}
