#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <unistd.h>
#include <atomic>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

static const char _rodata_anchor_utils_threads_w46[] = "x";
extern "C" const char *_get_rodata_anchor_utils_threads_w46() { return _rodata_anchor_utils_threads_w46; }

extern "C" unsigned char *MD5(const unsigned char *d, size_t n, unsigned char *md);

namespace ffsdk {
struct Mutex {
    void lock();
    void unlock();
};
}

extern ffsdk::Mutex g_file_thum_mutex;

QPixmap gxPixmap(const QString &filePath, int w, int h, bool keepAspect);
QPixmap gcodePixmap(const QString &filePath, int w, int h, bool keepAspect);
void AnalysisGcodeOffset(const char *line, const char *key, const char *end, char *out);

class UpdateManager {
public:
    char _pad0[0x6c];
    int m_state;
    pthread_mutex_t m_stateMutex;
    char _pad1[0xa0 - (0x70 + sizeof(pthread_mutex_t))];
    pthread_mutex_t m_checkMutex;
    char _pad2[0xd4 - (0xa0 + sizeof(pthread_mutex_t))];
    bool m_needCheck;

    int checkUpdateFromUpdateSever();
};

namespace WIFINAMESPACE {
class Wifi {
public:
    void checkAndSetWifiCountry();
};
}

class MainWindow {
public:
    static MainWindow *instMainWindow;

    char _pad0[0x1b0];
    WIFINAMESPACE::Wifi *m_wifi;
    char _pad1[0x1b8 - 0x1b4];
    int m_curLen;
    int m_remainSec;
    bool m_isGcode;
    float m_totalLen;
    bool m_paused;

    float getNozzleRightRealTemp();
    float getNozzleRightTargetTemp();
    float getBedRealTemp();
    float getBedTargetTemp();
    int getPrinterStatusManager();
};

class Print {
public:
    static Print *instPrint;
};

class Config {
public:
    float getFilamentCumulative();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

struct FlashStatus {
    char _pad0[0x38];
    int m_paused;
    float m_filamentLen;
    char _pad1[0x5c - 0x40];
    float m_progress;
    int m_remainTime;
    int m_nozzleRealTemp;
    int m_nozzleRealTemp2;
    int m_nozzleTargetTemp;
    int m_nozzleTargetTemp2;
    int m_bedRealTemp;
    int m_bedTargetTemp;
    char _pad2[0x80 - 0x7c];
    float m_elapsedFloat;
};

class FlashClient {
public:
    FlashStatus *getStatus();
    void changeStatus();
};

class AppClient {
public:
    char _pad0[0x26c];
    std::atomic<bool> m_stop;
    std::atomic<bool> m_reset;

    int appRegisterPrinter();
    void registerTimeOut();
};

class AesGcmUtil {
public:
    static QString generateSign(const QString &key, qint64 timestamp, const QString &secret);
};

// UNPROMOTED: 0x001bbd94
// UNPROMOTED_SYMBOL: _Z12appRegThreadPv
void *appRegThread(void *arg) {
    AppClient *client = (AppClient *)arg;
    QDebug(QtDebugMsg) << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe5\x90\xaf\xe5\x8a\xa8";
    bool timedOut = false;
    int retry = 0;
    while (!client->m_stop) {
        if (client->appRegisterPrinter() >= 0) {
            QDebug(QtDebugMsg) << __FUNCTION__ << "\xe6\xb3\xa8\xe5\x86\x8c\xe6\x88\x90\xe5\x8a\x9f\xef\xbc\x8c\xe7\xba\xbf\xe7\xa8\x8b\xe9\x80\x80\xe5\x87\xba";
            if (MainWindow::instMainWindow && MainWindow::instMainWindow->m_wifi) {
                MainWindow::instMainWindow->m_wifi->checkAndSetWifiCountry();
            }
            break;
        }
        int delay = (retry++ < 31) ? 50 : 600;
        if (retry > 30 && !timedOut) {
            timedOut = true;
            client->registerTimeOut();
        }
        for (int i = 0; i < delay && !client->m_stop; ++i) {
            usleep(100000);
            if (client->m_reset) {
                retry = 0;
                timedOut = false;
                client->m_reset = false;
            }
        }
    }
    client->m_reset = false;
    client->m_stop = false;
    pthread_exit(0);
}

// UNPROMOTED: 0x00105f98
// UNPROMOTED_SYMBOL: _Z11threadPrintPv
void *threadPrint(void *arg) {
    FlashClient *client = (FlashClient *)arg;
    QDebug(QtCriticalMsg) << "../source/cloud/FlashClient.cpp" << __FUNCTION__ << "start";
    client->getStatus();
    float filamentCum = getConfigFile()->configFile()->getFilamentCumulative();
    bool flag = true;
    float elapsed = 0.0f;
    while (true) {
        pthread_testcancel();
        FlashStatus *status = client->getStatus();
        if (MainWindow::instMainWindow->getPrinterStatusManager() == 1) {
            MainWindow *mw = MainWindow::instMainWindow;
            float totalLen = mw->m_totalLen;
            if (mw->m_isGcode) {
                elapsed = (float)(mw->m_remainSec / 60);
            } else if ((double)totalLen > 0.0001) {
                elapsed = (float)mw->m_curLen / totalLen / 60.0f;
            }
            flag = false;
            status->m_remainTime = (int)(elapsed * (1.0 - totalLen));
            status->m_elapsedFloat = elapsed;
            status->m_progress = totalLen;
            status->m_filamentLen = getConfigFile()->configFile()->getFilamentCumulative() / 1000.0f;
        } else {
            if (!flag) {
                sleep(5);
                filamentCum = getConfigFile()->configFile()->getFilamentCumulative();
            }
            status->m_progress = 0.0f;
            status->m_elapsedFloat = 0.0f;
            status->m_remainTime = 0;
            status->m_filamentLen = filamentCum / 1000.0f;
            flag = true;
        }
        status->m_paused = (Print::instPrint && MainWindow::instMainWindow->m_paused);
        status->m_nozzleRealTemp = (int)MainWindow::instMainWindow->getNozzleRightRealTemp();
        status->m_nozzleRealTemp2 = 0;
        status->m_nozzleTargetTemp = (int)MainWindow::instMainWindow->getNozzleRightTargetTemp();
        status->m_nozzleTargetTemp2 = 0;
        status->m_bedRealTemp = (int)MainWindow::instMainWindow->getBedRealTemp();
        status->m_bedTargetTemp = (int)MainWindow::instMainWindow->getBedTargetTemp();
        client->changeStatus();
        sleep(10);
    }
}

// UNPROMOTED: 0x0025d334
// UNPROMOTED_SYMBOL: _ZN10AesGcmUtil12generateSignERK7QStringxS2_
QString AesGcmUtil::generateSign(const QString &key, qint64 timestamp, const QString &secret) {
    QString str = key + QString::number(timestamp) + secret;
    QByteArray utf8 = str.toUtf8();
    unsigned char md[16];
    MD5((const unsigned char *)utf8.constData(), utf8.size(), md);
    QString result;
    for (int i = 0; i < 16; ++i) {
        result.append(QString("%1").arg((qlonglong)md[i], 2, 16, QChar('0')).toLower());
    }
    return result;
}

// UNPROMOTED: 0x000a4b90
// UNPROMOTED_SYMBOL: _Z17readFileGetPixmapRK7QStringiib
QPixmap readFileGetPixmap(const QString &filePath, int w, int h, bool keepAspect) {
    g_file_thum_mutex.lock();
    QFileInfo info(filePath);
    QPixmap pixmap;
    if (info.suffix() == "gx") {
        pixmap = gxPixmap(filePath, w, h, keepAspect);
        g_file_thum_mutex.unlock();
        return pixmap;
    } else if (info.suffix() == "gcode") {
        pixmap = gcodePixmap(filePath, w, h, keepAspect);
        g_file_thum_mutex.unlock();
        return pixmap;
    } else {
        g_file_thum_mutex.unlock();
        return QPixmap("", 0, Qt::AutoColor);
    }
}

// ADDRESS: FIRMWAREEXE 0x000a2e3c
// SYMBOL: _Z12getNetworkIpSsRSs
int getNetworkIp(std::string eth, std::string &ip) {
    ip = "";
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        qWarning() << "socket error";
        return -1;
    }
    struct ifreq ifr;
    strncpy(ifr.ifr_name, eth.c_str(), IFNAMSIZ);
    ifr.ifr_name[IFNAMSIZ - 1] = '\0';
    if (ioctl(sock, SIOCGIFADDR, &ifr) < 0) {
        close(sock);
        return -1;
    }
    struct sockaddr_in sin;
    memcpy(&sin, &ifr.ifr_addr, sizeof(sin));
    char ipBuf[16];
    int len = snprintf(ipBuf, sizeof(ipBuf), "%s", inet_ntoa(sin.sin_addr));
    close(sock);
    ip = std::string(ipBuf, len);
    return 0;
}

// UNPROMOTED: 0x000a28d8
// UNPROMOTED_SYMBOL: _Z7gxImageRK7QStringiib
QImage gxImage(const QString &filePath, int w, int h, bool keepAspect) {
    QImage ret;
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    int headSize = 60;
    char head[headSize];
    if ((int)file.read(head, headSize) >= 60) {
        uint32_t offset1 = *(uint32_t *)(head + 0x14);
        uint32_t offset2 = *(uint32_t *)(head + 0x18);
        if (offset2 == offset1) {
            offset1 = *(uint32_t *)(head + 0x10);
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len + 1];
                memset(buf, 0, len + 1);
                file.seek(offset1);
                int n = file.read(buf, len);
                QByteArray ba(buf, n);
                ret = QImage::fromData(ba);
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            }
        } else {
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len];
                file.seek(offset1);
                int n = file.read(buf, len);
                QByteArray ba(buf, n);
                ret = QImage::fromData(ba);
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            }
        }
    }
    file.close();
    sync();
    return ret;
}

// UNPROMOTED: 0x000a2b70
// UNPROMOTED_SYMBOL: _Z15ParseXYZEFField7QStringS_
QString ParseXYZEFField(QString line, QString key) {
    char buf[20] = {0};
    try {
        line.append(" ");
        AnalysisGcodeOffset(line.toStdString().c_str(),
                            key.toStdString().c_str(),
                            " ", buf);
    } catch (...) {
        qDebug() << "ParseXYZEFField: error";
    }
    return QString(buf);
}
