#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

#include <string>
#include <unistd.h>

static const char *__attribute__((used)) s_rodata_anchor_gcodeimg()
{
    return __func__;
}

// ADDRESS: FIRMWAREEXE 0x000a3fa8
// SYMBOL: _Z11gcodePixmapRK7QStringiib
QPixmap gcodePixmap(const QString &fileName, int width, int height, bool isBase64)
{
    Q_UNUSED(isBase64);
    QFile file(fileName);
    file.open(QIODevice::ReadOnly);
    QTextStream in(&file);
    QString line;
    QStringList thumList;
    thumList.clear();

    bool isStart = false;
    int maxLine = 10000;
    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.contains("thumbnail begin")) {
            isStart = true;
        }
        if (isStart) {
            QString str;
            thumList.append(QString::fromStdString(line.toStdString().substr(2)));
        }
        if (line.contains("thumbnail end")) {
            isStart = false;
        }
        if (--maxLine == 0)
            break;
    }
    file.close();
    sync();

    if (thumList.isEmpty()) {
        qDebug() << __FUNCTION__ << "thumList is empty.";
        return QPixmap("");
    }

    QString thumStr("");
    QStringList info = QString(thumList.at(0)).split(" ");
    int len = 0;
    if (info.size() == 4) {
        qDebug() << "pic length: " << info.at(3);
        len = info.at(3).toInt();
    }

    for (int i = 1; i < thumList.size() - 1; ++i) {
        thumStr.append(thumList.at(i));
    }

    if (thumStr.size() != len) {
        qDebug() << __FUNCTION__ << "stream length: " << thumStr.size() << " file len: " << len;
        return QPixmap("");
    }

    QByteArray ba = thumStr.toLatin1();
    QImage img;
    img.loadFromData(QByteArray::fromBase64(ba), "PNG");
    QPixmap pix = QPixmap::fromImage(img.scaled(width, height, Qt::KeepAspectRatio));
    sync();
    return pix;
}

// ADDRESS: FIRMWAREEXE 0x000a4db0
// SYMBOL: _Z10gcodeImageRK7QStringiib
QImage gcodeImage(const QString &fileName, int width, int height, bool isBase64)
{
    Q_UNUSED(isBase64);
    QImage img;
    QFile file(fileName);
    file.open(QIODevice::ReadOnly);
    QTextStream in(&file);
    QString line;
    QStringList thumList;
    thumList.clear();

    bool isStart = false;
    int maxLine = 1500;
    while (!in.atEnd()) {
        line = in.readLine().trimmed();
        if (line.contains("thumbnail begin")) {
            isStart = true;
        }
        if (isStart) {
            QString str;
            thumList.append(QString::fromStdString(line.toStdString().substr(2)));
        }
        if (line.contains("thumbnail end")) {
            isStart = false;
        }
        if (--maxLine == 0)
            break;
    }
    file.close();
    sync();

    if (thumList.isEmpty()) {
        qDebug() << __FUNCTION__ << "thumList is empty.";
        return QImage("");
    }

    QString thumStr("");
    QStringList info = QString(thumList.at(0)).split(" ");
    int len = 0;
    if (info.size() == 4) {
        qDebug() << "pic length: " << info.at(3);
        len = info.at(3).toInt();
    }

    for (int i = 1; i < thumList.size() - 1; ++i) {
        thumStr.append(thumList.at(i));
    }

    if (thumStr.size() != len) {
        qDebug() << __FUNCTION__ << "stream length: " << thumStr.size() << " file len: " << len;
        return QImage("");
    }

    QByteArray ba = thumStr.toLatin1();
    img.loadFromData(QByteArray::fromBase64(ba), "PNG");
    img.scaled(width, height, Qt::KeepAspectRatio);
    sync();
    return img;
}
