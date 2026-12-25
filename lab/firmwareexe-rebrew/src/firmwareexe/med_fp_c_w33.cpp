#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QReadWriteLock>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextCodec>
#include <QtCore/QWriteLocker>
#include <QtGui/QAbstractButton>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontDatabase>
#include <QtGui/QPushButton>

static const char _rodata_anchor_med_fp_c_w33[] = "x";
extern "C" const char *_get_rodata_anchor_med_fp_c_w33() { return _rodata_anchor_med_fp_c_w33; }

enum APIType {
    API_TYPE_0 = 0
};

namespace ffsdk {
class FileManager {
public:
    static std::string fileName(const std::string &path);
};

class CommServer {
public:
    struct DeviceEvent;
    class CommListener {
    public:
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &cmd, int id,
                                const std::string &arg, std::string &resp);
    };
};
} // namespace ffsdk

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool b1, APIType type, bool b2, bool b3);
};

class Print {
public:
    static Print *instPrint;
    float getProgressValue();
    QString getLayerValue();
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad_sl[0x118 - sizeof(QObject) - sizeof(ffsdk::CommServer::CommListener)];
    SerialObject *m_serial; // +0x118

    int cmd_M27(std::string &ack);
    int cmd_M114(std::string &ack);
};

struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

class PrintList : public QObject {
public:
    QReadWriteLock m_lock;             // +0x08
    std::vector<GcodeFileInfo> m_vec;  // +0x0c

    void add(QString filePath);
    void addFront(QString filePath);
    void remove(QString fileName);
    GcodeFileInfo getGcodeFileInfo(const QString &filePath);
};

extern void AnalysisGcodeOffset(const char *line, const char *field, const char *delim, char *out);

namespace ffupserver {
struct PackageItem {
    uint8_t pad_0[24];
    std::string descZh; // +24
    std::string descEn; // +28
};

struct PackageUpdateInfo {
    uint8_t pad_0[12];
    std::vector<PackageItem> packages; // +12
};
} // namespace ffupserver

class UpdateManager : public QObject {
public:
    QString buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh);
};

namespace Ui {
class Scanner {
public:
    char pad[0x14];
    QPushButton *lineEdit; // +0x14
};
} // namespace Ui

class Scanner : public QDialog {
public:
    Ui::Scanner *ui; // +0x14

    void showScanStr(QString scanStr);
};

// UNPROMOTED: FIRMWAREEXE 0x000fb70c
// UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_M27ERSs
int ServerListener::cmd_M27(std::string &ack) {
    char buf[1024];
    ack = "CMD M27 Received.\r\n";
    if (Print::instPrint != 0) {
        sprintf(buf, "SD printing byte %lld/%lld\r\n",
                (long long)(int)(Print::instPrint->getProgressValue() * 100.0f),
                (long long)100);
    } else {
        sprintf(buf, "SD printing byte %lld/%lld\r\n", (long long)0, (long long)100);
    }
    ack += buf;
    QString layer = "Layer: 0/0\r\n";
    if (Print::instPrint != 0) {
        layer = "Layer: " + Print::instPrint->getLayerValue() + "\r\n";
    }
    ack += layer.toStdString();
    ack += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(ack);
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x000fc4b4
// UNPROMOTED_SYMBOL: _ZN14ServerListener8cmd_M114ERSs
int ServerListener::cmd_M114(std::string &ack) {
    QString ret = m_serial->sendGcodeCmd("M114", true, API_TYPE_0, false, false);
    QString trimmed = ret.replace("E", "A").trimmed();
    ack = "CMD M114 Received.\r\n";
    if (trimmed.isEmpty()) {
        ack += "X:10 Y:10 Z:10 A:5 B:0\r\n";
    } else {
        ack += (trimmed + " B:0\r\n").toStdString();
    }
    ack += "ok\r\n";
    qDebug() << "ack: " << QString().fromStdString(ack);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000b03f8
// SYMBOL: _ZN9PrintList3addE7QString
void PrintList::add(QString filePath) {
    remove(QString::fromStdString(ffsdk::FileManager::fileName(filePath.toStdString())));
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

// Companion method to prevent single-caller inlining of std::vector<GcodeFileInfo>::insert
void PrintList::addFront(QString filePath) {
    QWriteLocker locker(&m_lock);
    GcodeFileInfo info;
    info = getGcodeFileInfo(filePath);
    m_vec.insert(m_vec.begin(), info);
}

// UNPROMOTED: FIRMWAREEXE 0x000aab3c
// UNPROMOTED_SYMBOL: _ZN9PrintList6removeE7QString
void PrintList::remove(QString fileName) {
    QWriteLocker locker(&m_lock);
    for (std::vector<GcodeFileInfo>::iterator it = m_vec.begin(); it != m_vec.end(); ++it) {
        if (it->s30 == QString("/data") + "/" + fileName) {
            m_vec.erase(it);
            break;
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000a2b70
// UNPROMOTED_SYMBOL: _Z15ParseXYZEFField7QStringS_
QString ParseXYZEFField(QString line, QString field) {
    char buf[20] = {0};
    try {
        QString s = line + " ";
        AnalysisGcodeOffset(s.toStdString().c_str(), field.toStdString().c_str(), " ", buf);
        return QString(buf);
    } catch (...) {
        qDebug() << QString("ParseXYZEFField: error");
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00154554
// UNPROMOTED_SYMBOL: _ZN13UpdateManager22buildUpdateDescriptionERKN10ffupserver17PackageUpdateInfoEb
QString UpdateManager::buildUpdateDescription(const ffupserver::PackageUpdateInfo &info, bool isZh) {
    QString result("");
    QStringList seen;
    for (size_t i = 0; i < info.packages.size(); ++i) {
        QString desc;
        if (isZh) {
            desc = QString().fromStdString(info.packages[i].descZh);
        } else {
            desc = QString().fromStdString(info.packages[i].descEn);
        }
        if (!desc.isEmpty() && !seen.contains(desc)) {
            seen.append(desc);
            result += desc + "\n";
        }
    }
    return result;
}

// ADDRESS: FIRMWAREEXE 0x00186514
// SYMBOL: _ZN7Scanner11showScanStrE7QString
void Scanner::showScanStr(QString scanStr) {
    qCritical() << "../source/UI/scanner.cpp" << __FUNCTION__ << "scanStr=" << scanStr;
    if (scanStr == "") {
        return;
    }
    ui->lineEdit->setText("");
    ui->lineEdit->setText(scanStr);
}

// UNPROMOTED: FIRMWAREEXE 0x0003b8a4
// UNPROMOTED_SYMBOL: _Z8initFontR12QApplication
void initFont(QApplication &a) {
    QTextCodec *codec = QTextCodec::codecForName("utf-8");
    QTextCodec::setCodecForCStrings(codec);
    QTextCodec::setCodecForTr(codec);
    QTextCodec::setCodecForLocale(codec);

    int fontId = QFontDatabase::addApplicationFont("/opt/qt-4.8.6/lib/fonts/code2000.ttf");
    if (fontId == -1) {
        throw QObject::tr("Load Font Error");
    }
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.size() <= 0) {
        throw QObject::tr("Load Font Error");
    }
    qCritical() << "Big font name:" << fontFamilies.at(0);
    QFont font(fontFamilies.at(0));
    font.setPointSize(14);
    a.setFont(font);
}
