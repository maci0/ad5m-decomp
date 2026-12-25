#include <iostream>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

class UpdateManager : public QObject {
public:
    void getFileMD5SUM(std::string &filePath, std::string &md5);
};

// UNPROMOTED: near-miss, not verified: FIRMWAREEXE 0x00156404
// UNPROMOTED-SYMBOL: _ZN13UpdateManager13getFileMD5SUMERSsS0_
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
