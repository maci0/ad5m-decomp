#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QString>

static const char _rodata_anchor_calc_file_md5_w49[] = "x";
extern "C" const char *_get_rodata_anchor_calc_file_md5_w49() { return _rodata_anchor_calc_file_md5_w49; }

// ADDRESS: FIRMWAREEXE 0x00173d24
// SYMBOL: _ZL11calcFileMd5RK7QString
static QString calcFileMd5(const QString &filePath)
{
    if (filePath.isEmpty()) {
        return QString();
    }
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qCritical() << __func__ << 46 << "open fail:" << filePath << file.errorString();
        return QString();
    }
    QCryptographicHash md5(QCryptographicHash::Md5);
    while (!file.atEnd()) {
        QByteArray ba = file.read(4096);
        if (ba.isEmpty()) {
            qCritical() << __func__ << 53 << "read fail:" << filePath << file.errorString();
            file.close();
            return QString();
        }
        md5.addData(ba);
    }
    file.close();
    return QString(md5.result().toHex().constData());
}

QString (*volatile _w49_6_keep_calcFileMd5)(const QString &) = calcFileMd5;
