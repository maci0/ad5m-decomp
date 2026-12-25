#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <unistd.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtGui/QImage>
#include <QtGui/QPixmap>

static const char _rodata_anchor_base64_qren_net_w34[] = "x";
extern "C" const char *_get_rodata_anchor_base64_qren_net_w34() { return _rodata_anchor_base64_qren_net_w34; }

struct BIO;
struct BIO_METHOD;
struct QRcode {
    int version;
    int width;
    unsigned char *data;
};
typedef void CURL;
typedef int CURLcode;
typedef int64_t curl_off_t;

extern "C" {
BIO *BIO_new(const BIO_METHOD *type);
const BIO_METHOD *BIO_f_base64(void);
const BIO_METHOD *BIO_s_mem(void);
void BIO_set_flags(BIO *b, int flags);
BIO *BIO_push(BIO *b, BIO *append);
int BIO_write(BIO *b, const void *data, int len);
long BIO_ctrl(BIO *bp, int cmd, long larg, void *parg);
void BIO_free_all(BIO *a);

QRcode *QRcode_encodeString(const char *string, int version, int level, int hint, int casesensitive);
void QRcode_free(QRcode *qrcode);

CURL *curl_easy_init(void);
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

#define BIO_FLAGS_BASE64_NO_NL 0x100
#define BIO_CTRL_INFO 3
#define BIO_CTRL_FLUSH 11

#define QR_ECLEVEL_L 0
#define QR_MODE_8 2

#define CURLOPT_WRITEDATA 10001
#define CURLOPT_URL 10002
#define CURLOPT_TIMEOUT 13
#define CURLOPT_NOPROGRESS 43
#define CURLOPT_SSL_VERIFYPEER 64
#define CURLOPT_CONNECTTIMEOUT 78
#define CURLOPT_SSL_VERIFYHOST 81
#define CURLOPT_WRITEFUNCTION 20011
#define CURLOPT_PROGRESSFUNCTION 20056
#define CURLOPT_PROGRESSDATA 10057
#define CURLOPT_RESUME_FROM_LARGE 30116

static size_t downloadWriteData(void *ptr, size_t size, size_t nmemb, void *stream);

class QrencodeApp {
public:
    std::string base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
};

class GuiderQrencode {
public:
    std::string base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len);
};

class DownLoadFile {
public:
    long m_timeout;
    long m_connectTimeout;
    char pad[0x50 - 0x08];
    bool m_stop;
    int downloadSaveToFile(const std::string &url, const std::string &savePath,
                           int (*progressCb)(void *, double, double, double, double),
                           void *progressData);
};

// UNPROMOTED: FIRMWAREEXE 0x001ab0ac
// UNPROMOTED_SYMBOL: _ZN11QrencodeApp12base64EncodeEPKhj
std::string QrencodeApp::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len) {
    char *buffer = 0;
    std::string encoded("");

    if (bytes_to_encode == 0 || in_len == 0) {
        qCritical() << "../source/UI/qrencodeApp.cpp" << __FUNCTION__ << "base64 empty";
        return "";
    }

    BIO *bio = BIO_new(BIO_f_base64());
    BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);
    BIO *bmem = BIO_new(BIO_s_mem());
    bio = BIO_push(bio, bmem);

    BIO_write(bio, bytes_to_encode, in_len);
    BIO_ctrl(bio, BIO_CTRL_FLUSH, 0, 0);

    int encoded_len = BIO_ctrl(bio, BIO_CTRL_INFO, 0, &buffer);
    if (encoded_len > 0) {
        buffer[encoded_len] = '\0';
        encoded = buffer ? buffer : "";
    } else {
        encoded = "";
    }

    BIO_free_all(bio);
    return encoded;
}

// UNPROMOTED: FIRMWAREEXE 0x0023fcf8
// UNPROMOTED_SYMBOL: _ZN14GuiderQrencode12base64EncodeEPKhj
std::string GuiderQrencode::base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len) {
    char *buffer = 0;
    std::string encoded("");

    if (in_len == 0 || bytes_to_encode == 0) {
        qCritical() << "../source/guider/guiderQrencode.cpp" << __FUNCTION__ << "base64 empty";
        return "";
    }

    BIO *bio = BIO_new(BIO_f_base64());
    BIO_set_flags(bio, BIO_FLAGS_BASE64_NO_NL);
    BIO *bmem = BIO_new(BIO_s_mem());
    bio = BIO_push(bio, bmem);

    BIO_write(bio, bytes_to_encode, in_len);
    BIO_ctrl(bio, BIO_CTRL_FLUSH, 0, 0);

    int encoded_len = BIO_ctrl(bio, BIO_CTRL_INFO, 0, &buffer);
    if (encoded_len > 0) {
        buffer[encoded_len] = '\0';
        encoded = buffer ? buffer : "";
    } else {
        encoded = "";
    }

    BIO_free_all(bio);
    return encoded;
}

// ADDRESS: FIRMWAREEXE 0x000a3074
// SYMBOL: _Z13getNetworkMacSsRSs
int getNetworkMac(std::string eth, std::string &mac) {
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

// UNPROMOTED: FIRMWAREEXE 0x000a3c2c
// UNPROMOTED_SYMBOL: _Z14createQrenCode7QStringi
QPixmap createQrenCode(QString text, int size) {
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

// UNPROMOTED: FIRMWAREEXE 0x000a2578
// UNPROMOTED_SYMBOL: _Z8gxPixmapRK7QStringiib
QPixmap gxPixmap(const QString &filePath, int w, int h, bool keepAspect) {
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
                    QByteArray ba(buf, n);
                    QPixmap pix;
                    pix.loadFromData(ba);
                    if (keepAspect) {
                        ret = pix.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                    } else {
                        ret = pix.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                    }
                }
            } else {
                int len = offset2 - offset1;
                if (len > 0 && len < file.size()) {
                    char buf[len + 1];
                    file.seek(offset1);
                    int n = file.read(buf, len);
                    QByteArray ba(buf, n);
                    QPixmap pix;
                    pix.loadFromData(ba);
                    if (keepAspect) {
                        ret = pix.scaled(QSize(w, h), Qt::KeepAspectRatio, Qt::FastTransformation);
                    } else {
                        ret = pix.scaled(QSize(w, h), Qt::IgnoreAspectRatio, Qt::FastTransformation);
                    }
                }
            }
    }
    return ret;
}

static size_t downloadWriteData(void *ptr, size_t size, size_t nmemb, void *stream) {
    return fwrite(ptr, size, nmemb, (FILE *)stream);
}

// UNPROMOTED: FIRMWAREEXE 0x0016c7a4
// UNPROMOTED_SYMBOL: _ZN12DownLoadFile18downloadSaveToFileERKSsS1_PFiPvddddES2_
int DownLoadFile::downloadSaveToFile(const std::string &url, const std::string &savePath,
                                     int (*progressCb)(void *, double, double, double, double),
                                     void *progressData) {
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    std::string tmpPath = savePath + ".part";
    FILE *fp = fopen(tmpPath.c_str(), "ab");
    int ret = -1;
    if (!fp) {
        remove(tmpPath.c_str());
        return -1;
    }

    int retries = 50;
    CURL *curl = NULL;
    while (!m_stop && retries > 0) {
        --retries;
        curl_off_t pos = ftell(fp);
        if (pos < 0) {
            break;
        }
        curl = curl_easy_init();
        if (!curl) {
            break;
        }
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        if (m_timeout > 0) {
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, m_timeout);
        }
        if (m_connectTimeout > 0) {
            curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, m_connectTimeout);
        }
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, downloadWriteData);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        if (progressCb) {
            curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
            curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progressCb);
            curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, progressData);
        }
        curl_easy_setopt(curl, CURLOPT_RESUME_FROM_LARGE, pos);
        CURLcode res = curl_easy_perform(curl);
        if (res == 0) {
            ret = res;
            break;
        }
        printf("download failed: %d, will try again\n", res);
        curl_easy_cleanup(curl);
        curl = NULL;
        sleep(1);
    }

    fclose(fp);
    if (curl) {
        curl_easy_cleanup(curl);
    }
    if (ret == 0) {
        remove(savePath.c_str());
        rename(tmpPath.c_str(), savePath.c_str());
    } else {
        remove(tmpPath.c_str());
        return -1;
    }
    return ret;
}
