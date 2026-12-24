#include <unistd.h>
#include <string>
#include <vector>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

class UpdateManager : public QObject {
public:
    struct download_packet_info {
        int type;
        std::string path;
        std::string version;
        std::string md5;
    };

    std::vector<download_packet_info> m_packets; // +0x08

    void getFileMD5SUM(std::string &filePath, std::string &md5);
    int checkDecompressedPacketDamage();
};

// ADDRESS: FIRMWAREEXE 0x0015953c
// SYMBOL: _ZN13UpdateManager29checkDecompressedPacketDamageEv
int UpdateManager::checkDecompressedPacketDamage()
{
    for (download_packet_info info : m_packets) {
        QFileInfo fileInfo(QString::fromStdString(info.path));
        std::string dir = fileInfo.absolutePath().toStdString();
        std::string tempDir = dir + "/temp";
        std::string md5ListPath = tempDir + "/md5sum.list";
        QFile file(QString::fromStdString(md5ListPath));
        file.open(QIODevice::ReadOnly);
        while (!file.atEnd()) {
            QString line = file.readLine().trimmed();
            std::string expectedMd5 = line.section(' ', 0, 0).trimmed().toStdString();
            std::string filePath = tempDir + "/" + line.section(' ', 1, -1).trimmed().toStdString();
            std::string actualMd5;
            getFileMD5SUM(filePath, actualMd5);
            if (expectedMd5 != actualMd5) {
                qDebug() << "md5sum.list check error.";
                file.close();
                return -1;
            }
        }
        file.close();
        unlink(info.path.c_str());
    }
    return 0;
}
