// Whole-TU recombination of ../source/common/common.cpp (w65).
// Already-matched common.cpp functions are included in original VA order as
// // CONTEXT-ONLY (no // ADDRESS: or // UNPROMOTED: tags).
// Only the 8 unmatched target functions carry // UNPROMOTED: tags.

#include <arpa/inet.h>
#include <fcntl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <sys/statfs.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QIODevice>
#include <QtCore/QList>
#include <QtCore/QMap>
#include <QtCore/QMutex>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

struct QRcode {
    int version;
    int width;
    unsigned char *data;
};

extern "C" {
QRcode *QRcode_encodeString(const char *string, int version, int level, int hint, int casesensitive);
void QRcode_free(QRcode *qrcode);
}

#define QR_ECLEVEL_L 0
#define QR_MODE_8 2

class Config {
public:
    std::string getNetworkIp();
    std::string getNetworkGateway();
    std::string getNetworkNetmask();
    std::string getNetworkDns();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

struct MFConfig {
    int platerId;          // +0x00
    QString gcodeFile;     // +0x04
    QString thumbnailFile; // +0x08
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

namespace ffsdk {
struct Mutex {
    char pad[24];
    void lock();
    void unlock();
};
}

static char _bss_pad_common[0x10];
extern "C" char *_use_bss_pad_common() { return _bss_pad_common; }
ffsdk::Mutex g_file_thum_mutex;

// ============================================================================
// CONTEXT-ONLY: restartWifiDevice (0x000a218c)
// ============================================================================
void restartWifiDevice()
{
    system("echo 203 > /sys/class/gpio/export");
    system("echo out > /sys/class/gpio/gpio203/direction");
    system("echo 0 > /sys/class/gpio/gpio203/value");
    system("sleep 5");
    system("echo 1 > /sys/class/gpio/gpio203/value");
    system("sleep 1");
    system("echo 203 > /sys/class/gpio/unexport");
    sync();
}

// ============================================================================
// CONTEXT-ONLY: getEtcMacAddress (0x000a21ec)
// ============================================================================
QString getEtcMacAddress()
{
    QString mac("");
    if (access("/etc/MAC", R_OK) == 0) {
        int fd = open("/etc/MAC", O_RDONLY);
        if (fd >= 0) {
            char buf[32];
            int n = read(fd, buf, sizeof(buf));
            if (n > 16) {
                close(fd);
                buf[n] = '\0';
                mac = QString(buf).trimmed();
            } else {
                close(fd);
            }
        }
    }
    return mac;
}

// ============================================================================
// CONTEXT-ONLY: AnalysisGcodeOffset (0x000a22bc)
// ============================================================================
char *AnalysisGcodeOffset(const char *src, const char *startTag, const char *endTag, char *out)
{
    if (!src || !startTag || !out) {
        puts("Error parameter: NULL");
        return 0;
    }
    const char *p = strstr(src, startTag);
    if (!p) {
        return 0;
    }
    size_t lenSrc = strlen(src);
    size_t lenStart = strlen(startTag);
    size_t lenEnd = strlen(endTag);
    if (lenSrc < lenStart + lenEnd) {
        puts("Error paramenter: too long.");
        return 0;
    }
    if (!strstr(p, endTag)) {
        return strcpy(out, p + lenStart);
    }
    const char *q = p + lenStart;
    const char *e = strstr(q, endTag);
    return strncpy(out, q, strlen(q) - strlen(e));
}

// ============================================================================
// CONTEXT-ONLY: strToUtf_8 (0x000a2360)
// ============================================================================
QString strToUtf_8(const QString &str)
{
    char buf[1024];
    memset(buf, 0, sizeof(buf));
    int i = 0;
    int j = 0;
    while (i < str.size()) {
        if (str.at(i) == QChar('\\')) {
            QString hex = str.mid(i + 2, 2);
            buf[j++] = (char)hex.toUShort(0, 16);
            i += 4;
        } else {
            buf[j++] = str.at(i).toLatin1();
            i++;
        }
    }
    return QString(buf);
}

// ============================================================================
// CONTEXT-ONLY: getDeviceCapability (0x000a240c)
// ============================================================================
uint64_t getDeviceCapability()
{
    return 1ULL;
}

// ============================================================================
// CONTEXT-ONLY: shellQuote (0x000a2414)
// ============================================================================
QString shellQuote(const QString &str)
{
    QString s(str);
    s.replace("'", "'\\''");
    return "'" + s + "'";
}

// ============================================================================
// TARGET 1: gxPixmap (0x000a2578, 864 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a2578
// UNPROMOTED_SYMBOL: _Z8gxPixmapRK7QStringiib
QPixmap gxPixmap(const QString &filePath, int w, int h, bool keepAspect)
{
    QPixmap ret;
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
                QImage img = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret = QPixmap::fromImage(img.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation));
                } else {
                    ret = QPixmap::fromImage(img.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation));
                }
            } else {
                return ret;
            }
        } else {
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len];
                file.seek(offset1);
                int n = file.read(buf, len);
                QImage img = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret = QPixmap::fromImage(img.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation));
                } else {
                    ret = QPixmap::fromImage(img.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation));
                }
            } else {
                return ret;
            }
        }
    }
    file.close();
    sync();
    return ret;
}

// ============================================================================
// TARGET 2: gxImage (0x000a28d8, 662 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a28d8
// UNPROMOTED_SYMBOL: _Z7gxImageRK7QStringiib
QImage gxImage(const QString &filePath, int w, int h, bool keepAspect)
{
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
                ret = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            } else {
                return ret;
            }
        } else {
            int len = offset2 - offset1;
            if (len > 0 && len < file.size()) {
                char buf[len];
                file.seek(offset1);
                int n = file.read(buf, len);
                ret = QImage::fromData(QByteArray(buf, n));
                if (keepAspect) {
                    ret.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                } else {
                    ret.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                }
            } else {
                return ret;
            }
        }
    }
    file.close();
    sync();
    return ret;
}

// ============================================================================
// TARGET 3: ParseXYZEFField (0x000a2b70, 714 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a2b70
// UNPROMOTED_SYMBOL: _Z15ParseXYZEFField7QStringS_
QString ParseXYZEFField(QString line, QString key)
{
    char buf[20] = {0};
    try {
        QString str = line;
        str.append(" ");
        AnalysisGcodeOffset(str.toStdString().c_str(),
                            key.toStdString().c_str(),
                            " ", buf);
    } catch (...) {
        qDebug() << "ParseXYZEFField: error";
    }
    return QString(buf);
}

// ============================================================================
// CONTEXT-ONLY: getNetworkIp (0x000a2e3c)
// ============================================================================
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
// CONTEXT-ONLY: getNetworkMac (0x000a3074)
// ============================================================================
int getNetworkMac(std::string eth, std::string &mac)
{
    mac = "";
    struct ifreq ifreq;
    int sock;
    bzero(&ifreq, sizeof(ifreq));
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        qDebug() << "get mac address socket creat error";
        return -1;
    }
    strncpy(ifreq.ifr_name, eth.c_str(), IFNAMSIZ - 1);
    if (ioctl(sock, SIOCGIFHWADDR, &ifreq) < 0) {
        qDebug() << "get mac address error";
        close(sock);
        return -1;
    }
    char macBuf[18];
    int len = snprintf(macBuf, sizeof(macBuf), "%02X:%02X:%02X:%02X:%02X:%02X",
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[0],
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[1],
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[2],
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[3],
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[4],
                       (unsigned char)ifreq.ifr_hwaddr.sa_data[5]);
    close(sock);
    mac = std::string(macBuf, len);
    return 0;
}

// ============================================================================
// CONTEXT-ONLY: check_free_space (0x000a33e8)
// ============================================================================
long long check_free_space(const char *path)
{
    struct statfs diskInfo;
    if (statfs(path, &diskInfo) < 0) {
        qDebug() << "check free space failed: ";
        return -1;
    }
    long long freeSpace = diskInfo.f_bfree * (long long)diskInfo.f_bsize;
    qDebug() << "check free space: freespace = " << freeSpace;
    return freeSpace;
}

// ============================================================================
// CONTEXT-ONLY: ethInsertStatus (0x000a36c8)
// ============================================================================
bool ethInsertStatus()
{
    std::string cmd = "cat /sys/class/net/eth0/carrier";
    FILE *fp = popen(cmd.c_str(), "r");
    if (!fp) {
        qWarning() << "../source/common/common.cpp" << __FUNCTION__ << "popen file error";
        return false;
    }

    char buf[100];
    memset(buf, 0, sizeof(buf));
    fread(buf, 1, sizeof(buf), fp);
    pclose(fp);

    QString str = QString(buf).trimmed();
    qDebug() << "../source/common/common.cpp" << __FUNCTION__ << "str: " << str;
    return str == "1";
}

// ============================================================================
// TARGET 4: createQrenCode (0x000a3c2c, 890 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a3c2c
// UNPROMOTED_SYMBOL: _Z14createQrenCode7QStringi
QPixmap createQrenCode(QString text, int size)
{
    qDebug() << __FUNCTION__ << "qrencode: " << text;
    if (text.isEmpty()) {
        return QPixmap();
    }
    QRcode *qrcode = QRcode_encodeString(text.toStdString().c_str(), 3, QR_ECLEVEL_L, QR_MODE_8, 1);
    if (!qrcode) {
        return QPixmap();
    }
    QImage image(qrcode->width, qrcode->width, QImage::Format_Indexed8);
    image.setColor(0, 0xffffffff);
    image.setColor(1, 0xff000000);
    image.setColor(2, 0xff000000);
    image.fill(0);
    unsigned char *data = qrcode->data;
    for (int y = 0; y < qrcode->width; ++y) {
        int bit = 5;
        for (int x = 0; x < qrcode->width; ++x) {
            unsigned int v = ((*data++) & 1) << bit;
            if (v) {
                v = 1;
            }
            image.setPixel(x, y, v);
            if (--bit < 0) {
                bit = 7;
            }
        }
    }
    QRcode_free(qrcode);
    return QPixmap::fromImage(image.scaledToWidth(size, Qt::FastTransformation));
}

// ============================================================================
// TARGET 5: gcodePixmap (0x000a3fa8, 3048 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a3fa8
// UNPROMOTED_SYMBOL: _Z11gcodePixmapRK7QStringiib
QPixmap gcodePixmap(const QString &filePath, int width, int height, bool keepAspect)
{
    Q_UNUSED(keepAspect);
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    QTextStream in(&file);
    QString line;
    QStringList thumList;
    thumList.clear();

    bool startFlag = false;
    int i = 0;
    while (i < 10000 && !in.atEnd()) {
        i++;
        line = in.readLine().trimmed();
        if (line.contains("thumbnail begin")) {
            startFlag = true;
        }
        if (startFlag) {
            QString tmp;
            thumList.append(QString::fromStdString(line.toStdString().substr(2)));
        }
        if (line.contains("thumbnail end")) {
            startFlag = false;
        }
    }

    file.close();
    sync();

    if (thumList.isEmpty()) {
        qDebug() << __FUNCTION__ << "thumList is empty.";
        return QPixmap("");
    }

    QString picStr = "";
    QStringList headerParts = QString(thumList.at(0)).split(" ");
    int picLen = 0;
    if (headerParts.size() == 4) {
        qDebug() << "pic length: " << headerParts.at(3);
        picLen = headerParts.at(3).toInt();
    }

    for (int i = 1; i < thumList.size() - 1; ++i) {
        picStr.append(thumList.at(i));
    }

    if (picLen != picStr.length()) {
        qDebug() << __FUNCTION__ << "stream length: " << picStr.length() << " file len: " << picLen;
        return QPixmap("");
    }

    QByteArray ba = picStr.toLatin1();
    QImage img;
    img.loadFromData(QByteArray::fromBase64(ba), "PNG");
    QPixmap pix = QPixmap::fromImage(img.scaled(width, height, Qt::KeepAspectRatio));
    sync();
    return pix;
}

// ============================================================================
// TARGET 6: readFileGetPixmap (0x000a4b90, 544 B)
// ============================================================================
// ADDRESS: FIRMWAREEXE 0x000a4b90
// SYMBOL: _Z17readFileGetPixmapRK7QStringiib
QPixmap readFileGetPixmap(const QString &filePath, int w, int h, bool keepAspect)
{
    g_file_thum_mutex.lock();
    QFileInfo info(filePath);
    QPixmap pixmap;
    if (info.suffix() == "gx") {
        pixmap = gxPixmap(filePath, w, h, keepAspect);
    } else if (info.suffix() == "gcode") {
        pixmap = gcodePixmap(filePath, w, h, keepAspect);
    } else {
        g_file_thum_mutex.unlock();
        return QPixmap("", 0, Qt::AutoColor);
    }
    g_file_thum_mutex.unlock();
    return pixmap;
}

// ============================================================================
// TARGET 7: gcodeImage (0x000a4db0, 2882 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a4db0
// UNPROMOTED_SYMBOL: _Z10gcodeImageRK7QStringiib
QImage gcodeImage(const QString &filePath, int width, int height, bool keepAspect)
{
    Q_UNUSED(keepAspect);
    QImage img;
    QFile file(filePath);
    file.open(QIODevice::ReadOnly);
    QTextStream in(&file);
    QString line;
    QStringList thumList;
    thumList.clear();

    bool startFlag = false;
    int i = 0;
    while (i < 1500 && !in.atEnd()) {
        i++;
        line = in.readLine().trimmed();
        if (line.contains("thumbnail begin")) {
            startFlag = true;
        }
        if (startFlag) {
            QString tmp;
            thumList.append(QString::fromStdString(line.toStdString().substr(2)));
        }
        if (line.contains("thumbnail end")) {
            startFlag = false;
        }
    }

    file.close();
    sync();

    if (thumList.isEmpty()) {
        qDebug() << __FUNCTION__ << "thumList is empty.";
        return QImage("");
    }

    QString picStr = "";
    QStringList headerParts = QString(thumList.at(0)).split(" ");
    int picLen = 0;
    if (headerParts.size() == 4) {
        qDebug() << "pic length: " << headerParts.at(3);
        picLen = headerParts.at(3).toInt();
    }

    for (int i = 1; i < thumList.size() - 1; ++i) {
        picStr.append(thumList.at(i));
    }

    if (picLen != picStr.length()) {
        qDebug() << __FUNCTION__ << "stream length: " << picStr.length() << " file len: " << picLen;
        return QImage("");
    }

    QByteArray ba = picStr.toLatin1();
    img.loadFromData(QByteArray::fromBase64(ba), "PNG");
    img.scaled(width, height, Qt::KeepAspectRatio);
    sync();
    return img;
}

// ============================================================================
// CONTEXT-ONLY: readFileGetImage (0x000a58f4)
// ============================================================================
QImage readFileGetImage(const QString &filePath, int w, int h, bool keepAspect)
{
    g_file_thum_mutex.lock();
    QFileInfo info(filePath);
    QImage img;
    if (info.suffix() == "gx") {
        img = gxImage(filePath, w, h, keepAspect);
    } else if (info.suffix() == "gcode") {
        img = gcodeImage(filePath, w, h, keepAspect);
    } else {
        g_file_thum_mutex.unlock();
        return QImage("");
    }
    g_file_thum_mutex.unlock();
    return img;
}

// ============================================================================
// CONTEXT-ONLY: recoverCfgFile (0x000a5ad4)
// ============================================================================
bool recoverCfgFile(const QString &cfgPath, const QString &bakPath, const QString &resPath)
{
    QFile cfgFile(cfgPath);
    QFile resFile(resPath);
    if (!resFile.exists()) {
        qDebug() << __FUNCTION__ << "resource file not found:" << resPath;
        return false;
    }
    qint64 minSize = resFile.size() - 100;
    if (minSize < 1) {
        minSize = 1;
    }
    if (cfgFile.exists() && cfgFile.size() >= minSize) {
        return true;
    }
    qCritical() << __FUNCTION__ << "cfg file invalid, trying recovery:" << cfgPath;
    QFile bakFile(bakPath);
    if (bakFile.exists() && bakFile.size() >= minSize) {
        cfgFile.remove();
        sync();
        bool ok = bakFile.copy(cfgPath);
        sync();
        if (ok) {
            QFile check(cfgPath);
            if (check.exists() && check.size() >= minSize) {
                qCritical() << __FUNCTION__ << "recovery from backup success:" << cfgPath;
                return true;
            }
        }
    }
    qCritical() << __FUNCTION__ << "recovery from resource:" << cfgPath;
    cfgFile.remove();
    sync();
    for (int i = 0; i < 5; ++i) {
        bool ok = resFile.copy(cfgPath);
        sync();
        if (ok) {
            QFile check(cfgPath);
            if (check.exists() && check.size() >= minSize) {
                qCritical() << __FUNCTION__ << "recovery from resource success:" << cfgPath;
                return true;
            }
        }
    }
    qCritical() << __FUNCTION__ << "recovery failed:" << cfgPath;
    return false;
}

// ============================================================================
// CONTEXT-ONLY: setNetworkStaticIp (0x000a6684)
// ============================================================================
bool setNetworkStaticIp(QString netCardName)
{
    qCritical() << "../source/common/common.cpp" << __FUNCTION__;
    if (QString().fromStdString(getConfigFile()->configFile()->getNetworkDns()).size() == 0) {
        return false;
    }

    QString cmd = "ifconfig " + netCardName + " "
                  + QString().fromStdString(getConfigFile()->configFile()->getNetworkIp())
                  + " netmask "
                  + QString().fromStdString(getConfigFile()->configFile()->getNetworkNetmask());
    int ret = system(cmd.toStdString().c_str());
    qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "ip/netmask/ret: " << ret;

    cmd = "route add default gw "
          + QString().fromStdString(getConfigFile()->configFile()->getNetworkGateway());
    ret = system(cmd.toStdString().c_str());
    qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "gw ret: " << ret;

    QString dns = QString().fromStdString(getConfigFile()->configFile()->getNetworkDns());
    if (dns.size() != 0) {
        QString target = "nameserver " + dns;
        QFile file("/etc/resolv.conf");
        if (!file.open(QIODevice::ReadWrite)) {
            qCritical() << "../source/common/common.cpp" << __FUNCTION__ << "file open error";
        } else {
            QString line;
            bool found = false;
            while (!file.atEnd()) {
                line = file.readLine().trimmed();
                qDebug() << "  line after = " << line;
                if (line == target) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                file.write(target.toStdString().c_str());
            }
        }
        file.close();
    }

    return true;
}

// ============================================================================
// CONTEXT-ONLY: savePrinterCfg (0x000a79fc)
// ============================================================================
int savePrinterCfg()
{
    QString src = "/opt/config/printer.base.cfg";
    QString dst = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(src);
    QFile dstFile(dst);
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    if (QFile::copy(src, dst)) {
        QStringList lines;
        QString line;
        dstFile.open(QIODevice::ReadOnly);
        while (!dstFile.atEnd()) {
            line = dstFile.readLine();
            line.indexOf("#AutoCalibration");
            lines.append(line);
        }
        sync();
        dstFile.close();
    }
    if (dstFile.exists()) {
        dstFile.remove();
        sync();
    }
    sync();
    return 0;
}

// ============================================================================
// TARGET 8: deleteLevelPrintData (0x000a7c60, 3128 B)
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000a7c60
// UNPROMOTED_SYMBOL: _Z20deleteLevelPrintDatav
void deleteLevelPrintData()
{
    QString cfgPath("/opt/config/printer.cfg");
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";

    QFile cfgFile(cfgPath);
    QFile tmpFile(tmpPath);
    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    if (QFile::copy(cfgPath, tmpPath)) {
        QStringList list;
        QString line;
        tmpFile.open(QIODevice::ReadWrite);
        bool skip = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("[bed_mesh default]")) {
                skip = true;
                continue;
            }
            if (skip && !line.contains("[")) {
                continue;
            }
            list.append(line);
            skip = false;
        }
        sync();
        tmpFile.close();

        QString last = list.last();
        qDebug() << __FUNCTION__ << "removeAt(list.length() - 1)" << last;
        if (last == "#*#") {
            list.removeAt(list.length() - 1);
        }

        bool hasSaveConfig = false;
        for (int i = 0; i < list.size(); i++) {
            if (list.at(i).contains("SAVE_CONFIG") && !list.at(i).contains("[")) {
                hasSaveConfig = true;
                break;
            }
        }
        if (hasSaveConfig) {
            QStringList newList;
            for (int i = 0; i < list.size(); i++) {
                if (!list.at(i).contains("SAVE_CONFIG")) {
                    newList.append(list.at(i));
                }
            }
            list.clear();
            for (int i = 0; i < newList.size(); i++) {
                list.append(newList.at(i));
            }
        }

        tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
        for (int i = 0; i < list.size(); i++) {
            qDebug() << __FUNCTION__ << list.at(i);
            tmpFile.write(list.at(i).toStdString().c_str());
        }
        sync();
        tmpFile.close();

        if (cfgFile.exists()) {
            cfgFile.remove();
            sync();
        }
        for (int i = 0; i < 5; i++) {
            bool ret = QFile::rename(tmpPath, cfgPath);
            qDebug() << __FUNCTION__ << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
        }
    }

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }
}

// ============================================================================
// CONTEXT-ONLY: addLevelPrintData (0x000a8898)
// ============================================================================
void addLevelPrintData()
{
    QString printerPath = "/opt/config/printer.cfg";
    QString levelPath = "/opt/config/levelPrint.cfg";
    QString tmpPath = QString("/opt/config/printer.cfg") + ".tmp";

    QFile printerFile(printerPath);
    QFile levelFile(levelPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    QList<QString> lines;
    bool hasSaveConfig = false;
    bool printerOpened = printerFile.open(QIODevice::ReadWrite);
    if (printerOpened) {
        while (!printerFile.atEnd()) {
            QString line = QString::fromAscii(printerFile.readLine());
            lines.append(line);
            if (line.contains("SAVE_CONFIG")) {
                hasSaveConfig = true;
            }
        }
        sync();
        printerFile.close();
    }
    if (!hasSaveConfig) {
        lines.append("#\n");
        lines.append("#*# <---------------------- SAVE_CONFIG ---------------------->\n");
        lines.append("#*# DO NOT EDIT THIS BLOCK OR BELOW. The contents are auto-generated.\n");
    }

    if (levelFile.open(QIODevice::ReadWrite)) {
        while (!levelFile.atEnd()) {
            QString line = QString::fromAscii(levelFile.readLine());
            lines.append(line);
        }
        sync();
        levelFile.close();
    }

    if (printerOpened) {
        tmpFile.open(QIODevice::ReadWrite | QIODevice::Truncate);
        for (int i = 0; i < lines.size(); ++i) {
            tmpFile.write(lines[i].toStdString().c_str());
            qDebug() << __FUNCTION__ << " data: " << lines[i];
        }
        sync();
        tmpFile.close();
        sync();

        if (printerFile.exists()) {
            printerFile.remove();
            sync();
        }

        int retry = 5;
        while (retry > 0) {
            bool ret = tmpFile.rename(printerPath);
            qDebug() << __FUNCTION__ << "rename ret: " << ret;
            sync();
            sleep(1);
            if (ret) {
                break;
            }
            retry--;
        }
    }
}

// ============================================================================
// CONTEXT-ONLY: read3mfConfig (0x000a91c4)
// ============================================================================
void read3mfConfig(QString filePath, QMap<int, MFConfig> &configMap)
{
    configMap.clear();
    MFConfig cfg;
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    bool inPlate = false;
    QString line;
    QString gcodeFile;
    QString thumbnailFile;
    while (!file.atEnd()) {
        line = file.readLine().trimmed();
        if (line.contains("<plate>")) {
            inPlate = true;
            continue;
        }
        if (inPlate) {
            if (line.contains("</plate>")) {
                inPlate = false;
                configMap.insert(cfg.platerId, cfg);
                qDebug() << " plater_id:" << cfg.platerId;
                qDebug() << " gcode_file:" << cfg.gcodeFile;
                qDebug() << " thumbnail_file:" << cfg.thumbnailFile;
                qDebug() << "\n";
            } else if (line.contains("key=\"plater_id\"")) {
                int start = line.indexOf("value=") + 7;
                cfg.platerId = line.mid(start, line.length() - start - 3).toInt();
            } else if (line.contains("key=\"gcode_file\"")) {
                int start = line.indexOf("value=") + 7;
                gcodeFile = line.mid(start, line.length() - start - 3);
                cfg.gcodeFile = gcodeFile;
            } else if (line.contains("key=\"thumbnail_file\"")) {
                int start = line.indexOf("value=") + 7;
                thumbnailFile = line.mid(start, line.length() - start - 3);
                cfg.thumbnailFile = thumbnailFile;
            }
        }
    }
    file.close();
}

// ============================================================================
// CONTEXT-ONLY: resetInitialAngle (0x000a9e58)
// ============================================================================
void resetInitialAngle()
{
    QString srcPath = "/opt/config/printer.base.cfg";
    QString tmpPath = "/opt/config/printer.base.cfg.tmp";
    QFile srcFile(srcPath);
    QFile tmpFile(tmpPath);

    if (tmpFile.exists()) {
        tmpFile.remove();
        sync();
    }

    if (QFile::copy(srcPath, tmpPath)) {
        QStringList lines;
        QString line;
        tmpFile.open(QIODevice::ReadOnly);
        bool modified = false;
        while (!tmpFile.atEnd()) {
            line = tmpFile.readLine();
            if (line.contains("initial_angle:90")) {
                lines.append("initial_angle:115\n");
                modified = true;
            } else {
                lines.append(line);
            }
        }
        sync();
        tmpFile.close();

        if (modified) {
            tmpFile.open(QIODevice::WriteOnly | QIODevice::Truncate);
            for (int i = 0; i < lines.size(); ++i) {
                tmpFile.write(lines.at(i).toStdString().c_str());
            }
            sync();
            tmpFile.close();
            sync();
            if (srcFile.exists()) {
                srcFile.remove();
                sync();
            }
            int retry = 5;
            while (retry > 0) {
                bool ret = QFile::rename(tmpPath, srcPath);
                qDebug() << "rename ret: " << ret;
                sync();
                sleep(1);
                if (ret) {
                    break;
                }
                retry--;
            }
        }
    }
    sync();
}
