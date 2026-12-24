#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QFile>
#include <QtCore/QString>
#include <QtCore/QTextStream>

static const char *__attribute__((used)) s_appclient_md5_w47_rodata_anchor() { return __func__; }

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    QDebug(QtMsgType t);
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
};

inline QDebug qWarning() { return QDebug(QtWarningMsg); }

class AppClient {
public:
    QString getFileMd5(QString filePath);
};

// ADDRESS: FIRMWAREEXE 0x001cd5c8
// SYMBOL: _ZN9AppClient10getFileMd5E7QString
QString AppClient::getFileMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash md5(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray ba;
    md5.reset();
    do {
        md5.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return "";
        }
    } while (!file.atEnd());
    ba = md5.result();
    file.close();
    QString res(ba.toHex().constData());
    return res;
}
