#include <sys/statfs.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextCodec>
#include <QtGui/QApplication>
#include <QtGui/QFont>
#include <QtGui/QFontDatabase>

extern void AnalysisGcodeOffset(const char *str, const char *key, const char *delim, char *out);

// UNPROMOTED: FIRMWAREEXE 0x000a2b70
// UNPROMOTED_SYMBOL: _Z15ParseXYZEFField7QStringS_
QString ParseXYZEFField(QString line, QString field) {
    char value[20] = {0};
    try {
        QString str = line;
        str.append(" ");
        AnalysisGcodeOffset(str.toStdString().c_str(), field.toStdString().c_str(), " ", value);
    } catch (...) {
        qDebug() << "ParseXYZEFField: error";
    }
    return QString(value);
}

// UNPROMOTED: FIRMWAREEXE 0x0003b8a4
// UNPROMOTED_SYMBOL: _Z8initFontR12QApplication
void initFont(QApplication &app) {
    QTextCodec *codec = QTextCodec::codecForName("utf-8");
    QTextCodec::setCodecForCStrings(codec);
    QTextCodec::setCodecForTr(codec);
    QTextCodec::setCodecForLocale(codec);

    int fontId = QFontDatabase::addApplicationFont("/opt/qt-4.8.6/lib/fonts/code2000.ttf");
    if (fontId == -1) {
        throw QObject::tr("Load Font Error");
    }

    QStringList families = QFontDatabase::applicationFontFamilies(fontId);
    if (families.isEmpty()) {
        throw QObject::tr("Load Font Error");
    }

    qDebug() << "Big font name:" << families.at(0);
    QFont font(families.at(0));
    font.setPointSize(14);
    app.setFont(font);
}

// ADDRESS: FIRMWAREEXE 0x000a33e8
// SYMBOL: _Z16check_free_spacePKc
long long check_free_space(const char *path) {
    struct statfs diskInfo;
    if (statfs(path, &diskInfo) < 0) {
        qDebug() << "check free space failed: ";
        return -1;
    }
    long long freeSpace = diskInfo.f_bfree * (long long)diskInfo.f_bsize;
    qDebug() << "check free space: freespace = " << freeSpace;
    return freeSpace;
}
