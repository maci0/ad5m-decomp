#include <stdint.h>
#include <stddef.h>
#include <string>

#include <QObject>
#include <QString>
#include <QTextStream>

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
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    inline QDebug(const QDebug &o) : stream(o.stream) { ++stream->ref; }
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};
inline QDebug qDebug() { return QDebug(QtDebugMsg); }

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc].
static const char *__attribute__((used)) s_polar_client_w11_rodata_anchor() { return __func__; }

int getNetworkMac(std::string eth, std::string &mac);

class MainWindow {
public:
    QString getMainNetworkIp();
    static MainWindow *instMainWindow;
};

class PolarClient : public QObject {
public:
    void getIPAndMAC(QString &ip, QString &mac);
};

// ADDRESS: FIRMWAREEXE 0x001665ec
// SYMBOL: _ZN11PolarClient11getIPAndMACER7QStringS1_
void PolarClient::getIPAndMAC(QString &ip, QString &mac)
{
    std::string strMac;
    if (MainWindow::instMainWindow->getMainNetworkIp().length() != 0) {
        ip = MainWindow::instMainWindow->getMainNetworkIp().trimmed();
    }
    getNetworkMac("eth0", strMac);
    mac = QString::fromStdString(strMac);
    qDebug() << "../source/cloud/PolarClient.cpp" << __func__ << "IPAddress" << ip << "MACAddress" << mac;
}

// UNPROMOTED-CTX: sibling for ~QString() / _M_dispose inline budget
static void __attribute__((used)) ctx_polar_fromStdString(QString &out, const std::string &s) {
    out = QString::fromStdString(s);
}
