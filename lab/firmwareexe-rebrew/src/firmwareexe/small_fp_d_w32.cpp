#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>
#include <memory>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QCryptographicHash>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QImage>
#include <QtGui/QLabel>
#include <QtGui/QMovie>

// ============================================================================
// Stock-faithful local QDebug stub (matches small_fp_b_w31.cpp)
// ============================================================================
class QDebug {
    struct Stream {
        Stream(QtMsgType t)
            : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

// ============================================================================
// Minimal forward declarations / layouts for target functions
// ============================================================================
namespace ffsdk {
class Mutex {
public:
    void lock();
    void unlock();
};

class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
private:
    Mutex *m_mutex;
};
} // namespace ffsdk

// ============================================================================
// 1. Serial::dataReceivedScan (0x000b3ae0, 468 B)
// ============================================================================
class Serial {
public:
    int recvLine(char *buf, int maxLen);
    int dataReceivedScan(std::string &res);
};

// ADDRESS: FIRMWAREEXE 0x000b3ae0
// SYMBOL: _ZN6Serial16dataReceivedScanERSs
int Serial::dataReceivedScan(std::string &res)
{
    QString str;
    char buf[2048];
    int len = 0;
    while (true) {
        len = recvLine(buf, 2048);
        if (len >= 0) {
            buf[len] = '\0';
            QString line(buf);
            str.append(line);
            if (line.contains(QString("ok"))) {
                res = str.toStdString();
                return len;
            }
        }
    }
}

// ============================================================================
// 2. readFileGetImage (0x000a58f4, 480 B)
// ============================================================================
static ffsdk::Mutex s_readImageMutex;
extern QImage gxImage(const QString &path, int w, int h, bool b);
extern QImage gcodeImage(const QString &path, int w, int h, bool b);

// ADDRESS: FIRMWAREEXE 0x000a58f4
// SYMBOL: _Z16readFileGetImageRK7QStringiib
QImage readFileGetImage(const QString &path, int w, int h, bool b)
{
    s_readImageMutex.lock();
    QFileInfo info(path);
    QImage img;
    if (info.suffix() == "gx") {
        img = gxImage(path, w, h, b);
    } else if (info.suffix() == "gcode") {
        img = gcodeImage(path, w, h, b);
    } else {
        s_readImageMutex.unlock();
        return QImage("");
    }
    s_readImageMutex.unlock();
    return img;
}

// ============================================================================
// 3. threadPrint (0x00105f98, 492 B)
// ============================================================================
class Config {
public:
    float getFilamentCumulative();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad0[0x130];
    int m_130;                  // +0x130
    uint8_t pad134[0x1b8 - 0x134];
    int m_1b8;                  // +0x1b8
    int m_1bc;                  // +0x1bc
    bool m_1c0;                 // +0x1c0
    uint8_t pad1c1[3];
    float m_1c4;                // +0x1c4
    bool m_1c8;                 // +0x1c8

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    int getPrinterStatusManager();
    float getTvocValue();
};

struct FlashStatus {
    uint8_t pad0[0x38];
    int m_38;                   // +0x38
    float m_3c;                 // +0x3c
    uint8_t pad40[0x5c - 0x40];
    float m_5c;                 // +0x5c
    int m_60;                   // +0x60
    int m_64;                   // +0x64
    int m_68;                   // +0x68
    int m_6c;                   // +0x6c
    int m_70;                   // +0x70
    int m_74;                   // +0x74
    int m_78;                   // +0x78
    int m_7c;                   // +0x7c
    float m_80;                 // +0x80
};

class CloudClient {
public:
    void stop();
};

class FlashClient {
public:
    uint8_t pad0[0x08];
    bool m_8;                   // +0x08
    bool m_9;                   // +0x09
    uint8_t pad0a[6];
    CloudClient *m_client;      // +0x10
    uint8_t pad14[8];
    pthread_t m_regThread;      // +0x1c

    FlashStatus *getStatus();
    void changeStatus();
    void cancelthreadPrint();
    void clouldStop();
};

static int s_polarFlag;

// UNPROMOTED: FIRMWAREEXE 0x00105f98
// UNPROMOTED_SYMBOL: _Z11threadPrintPv
void *threadPrint(void *arg)
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "start";
    FlashClient *client = (FlashClient *)arg;
    client->getStatus();
    float totalFilament = getConfigFile()->configFile()->getFilamentCumulative();
    bool first = true;
    while (true) {
        pthread_testcancel();
        FlashStatus *st = client->getStatus();
        if (MainWindow::instMainWindow->getPrinterStatusManager() == 1) {
            MainWindow *mw = MainWindow::instMainWindow;
            bool isDone = mw->m_1c0;
            float prog = mw->m_1c4;
            float remainSec = 0.0f;
            if (isDone) {
                remainSec = (float)(mw->m_1bc / 60);
            } else if ((double)prog > 0.0001) {
                remainSec = (float)mw->m_1b8 / prog / 60.0f;
            }
            st->m_60 = (int)((double)remainSec * (1.0 - (double)prog));
            st->m_80 = remainSec;
            st->m_5c = prog;
            st->m_3c = getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
            first = false;
        } else {
            if (!first) {
                sleep(5);
                totalFilament = getConfigFile()->configFile()->getFilamentCumulative();
            }
            first = true;
            st->m_5c = 0.0f;
            st->m_80 = 0.0f;
            st->m_60 = 0;
            st->m_3c = totalFilament / 1000.0f;
        }
        if (s_polarFlag && MainWindow::instMainWindow->m_1c8) {
            st->m_38 = 1;
        } else {
            st->m_38 = 0;
        }
        st->m_64 = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
        st->m_68 = 0;
        st->m_6c = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        st->m_70 = 0;
        st->m_74 = (int)MainWindow::instMainWindow->getBedRealTemp();
        st->m_78 = (int)MainWindow::instMainWindow->getBedTargetTemp();
        client->changeStatus();
        sleep(10);
    }
}

// ============================================================================
// 4. AppClient::getFileMd5 (0x001cd5c8, 492 B)
// ============================================================================
class AppClient {
public:
    QString getFileMd5(QString filePath);
};

// UNPROMOTED: FIRMWAREEXE 0x001cd5c8
// UNPROMOTED_SYMBOL: _ZN9AppClient10getFileMd5E7QString
QString AppClient::getFileMd5(QString filePath)
{
    QFile file(filePath);
    QCryptographicHash hash(QCryptographicHash::Md5);
    file.open(QIODevice::ReadOnly);
    QByteArray result;
    hash.reset();
    while (!file.atEnd()) {
        hash.addData(file.read(4096));
        if (file.error() > 0) {
            qWarning() << "../source/app/appClient.cpp" << __FUNCTION__ << "read dst file error:" << file.error();
            return QString("");
        }
    }
    result = hash.result();
    file.close();
    return QString(result.toHex());
}

// ============================================================================
// 5. WIFINAMESPACE::Wifi::wifiStaStop (0x000d453c, 496 B)
// ============================================================================
namespace WIFINAMESPACE {
class Wifi {
public:
    uint8_t pad0[0x10];
    bool m_staRunning;          // +0x10
    uint8_t pad11[3];
    pthread_t m_staThread;      // +0x14

    bool wifiStaStop();
};

// UNPROMOTED: FIRMWAREEXE 0x000d453c
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiStaStopEv
bool Wifi::wifiStaStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __LINE__ << "WifiStaRunning=" << m_staRunning;
    if (m_staRunning) {
        if (m_staThread != 0) {
            pthread_cancel(m_staThread);
            pthread_join(m_staThread, 0);
            m_staThread = 0;
            qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread cancel";
        }
        system("killall wpa_supplicant");
        system("killall wpa_cli");
        system("killall udhcpc");
        sync();
        m_staRunning = false;
    }
    return true;
}
} // namespace WIFINAMESPACE

// ============================================================================
// 6. Print::checkTvocFan (0x0012f140, 500 B)
// ============================================================================
struct FanInfo {
    uint8_t pad0[5];
    bool isTvocFanOpen;         // +0x05
};

class FanRunInfo {
public:
    uint8_t pad[0x24];
    FanRunInfo();
    ~FanRunInfo();
    FanInfo *getFanInfo();
    static FanRunInfo *getInstance();
};

static ffsdk::Mutex s_fanMutex;
static std::unique_ptr<FanRunInfo> s_fanInstance;

struct UiPrint {
    uint8_t pad0[0x11c];
    QLabel *label_tvoc;         // +0x11c
};

class Print {
public:
    uint8_t pad0[0x2c];
    UiPrint *ui;                // +0x2c
    uint8_t pad30[0xb0 - 0x30];
    QMovie *m_tvocMovie;        // +0xb0
    bool m_tvocGreenFlag;       // +0xb4
    bool m_tvocOrangeFlag;      // +0xb5

    void checkTvocFan();
};

// UNPROMOTED: FIRMWAREEXE 0x0012f140
// UNPROMOTED_SYMBOL: _ZN5Print12checkTvocFanEv
void Print::checkTvocFan()
{
    int tvoc = (int)MainWindow::instMainWindow->getTvocValue();
    if (!s_fanInstance) {
        ffsdk::MutexLocker locker(&s_fanMutex);
        if (!s_fanInstance) {
            s_fanInstance.reset(new FanRunInfo());
        }
    }
    if (!s_fanInstance->getFanInfo()->isTvocFanOpen) {
        m_tvocOrangeFlag = true;
        m_tvocGreenFlag = true;
        m_tvocMovie->stop();
        if (tvoc >= 30) {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_orange.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        } else {
            ui->label_tvoc->setStyleSheet("background-image: url(:/res/icon/home/tvoc_green.png);background-color: #343434;border:none;border-bottom-left-radius:15px;border-bottom-right-radius:15px;border-top-left-radius:0px;border-top-right-radius:0px;");
        }
        return;
    }
    if (tvoc < 30) {
        if (!m_tvocGreenFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_green.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocGreenFlag = false;
        m_tvocOrangeFlag = true;
    } else {
        if (!m_tvocOrangeFlag) {
            return;
        }
        m_tvocMovie->stop();
        m_tvocMovie->setFileName(":/res/icon/home/tvoc_orange.gif");
        if (m_tvocMovie->state() != QMovie::NotRunning) {
            return;
        }
        ui->label_tvoc->setMovie(m_tvocMovie);
        m_tvocMovie->start();
        ui->label_tvoc->setVisible(true);
        m_tvocOrangeFlag = false;
        m_tvocGreenFlag = true;
    }
}

// ============================================================================
// 7. ServerListener::cmd_M24 (0x000fb100, 516 B)
// ============================================================================
class ISerialListener {
public:
    virtual ~ISerialListener() {}
    virtual void pad1() {}
    virtual void pad2() {}
    virtual void pad3() {}
    virtual void pad4() {}
    virtual int sendCmd(std::string cmd, std::string arg, std::string &res) = 0;
};

class ServerListener {
public:
    uint8_t pad0[8];
    ISerialListener *m_serial;  // +0x08

    void sig_printAction(std::string action);
    int cmd_M24(std::string &res);
};

// UNPROMOTED: FIRMWAREEXE 0x000fb100
// UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_M24ERSs
int ServerListener::cmd_M24(std::string &res)
{
    m_serial->sendCmd(std::string("M"), std::string(""), res);
    qDebug() << "ack: " << QString::fromAscii(res.c_str(), res.size());
    sig_printAction(std::string("continue"));
    return 0;
}

// ============================================================================
// 8. getNetworkIp (0x000a2e3c, 566 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a2e3c
// UNPROMOTED_SYMBOL: _Z12getNetworkIpSsRSs
int getNetworkIp(std::string iface, std::string &ip)
{
    ip = "";
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd == -1) {
        qWarning() << "socket error";
        return -1;
    }
    struct ifreq ifr;
    strncpy(ifr.ifr_name, iface.c_str(), IFNAMSIZ);
    ifr.ifr_name[IFNAMSIZ - 1] = '\0';
    if (ioctl(fd, SIOCGIFADDR, &ifr) < 0) {
        close(fd);
        return -1;
    }
    struct sockaddr_in addr;
    memcpy(&addr, &ifr.ifr_addr, sizeof(addr));
    char buf[16];
    snprintf(buf, sizeof(buf), "%s", inet_ntoa(addr.sin_addr));
    close(fd);
    ip = buf;
    return 0;
}

// ============================================================================
// 9. FlashClient::clouldStop (0x00108ec0, 568 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x00108ec0
// UNPROMOTED_SYMBOL: _ZN11FlashClient10clouldStopEv
void FlashClient::clouldStop()
{
    qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__;
    if (!m_9 && m_regThread != 0) {
        pthread_cancel(m_regThread);
        pthread_join(m_regThread, 0);
        qCritical() << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "...cancelRegistrionPthread....";
        m_regThread = 0;
    }
    if (m_8) {
        cancelthreadPrint();
        m_client->stop();
        MainWindow::instMainWindow->m_130 = 0;
        m_8 = false;
    }
}
