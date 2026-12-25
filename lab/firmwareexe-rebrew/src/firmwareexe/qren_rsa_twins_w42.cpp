#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <stdint.h>
#include <string>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QWidget>

extern "C" {
struct rsa_st;
typedef struct rsa_st RSA;
typedef int pem_password_cb(char *buf, int size, int rwflag, void *userdata);

#define RSA_PKCS1_PADDING 1

RSA *PEM_read_RSA_PUBKEY(FILE *fp, RSA **x, pem_password_cb *cb, void *u);
int RSA_size(const RSA *rsa);
int RSA_public_encrypt(int flen, const unsigned char *from, unsigned char *to, RSA *rsa, int padding);
void RSA_free(RSA *r);
void ERR_print_errors_fp(FILE *fp);
}

class Config {
public:
    std::string getPrinterSerialNumber();
    std::string getPrinterName();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();
unsigned long long getDeviceCapability();
QPixmap createQrenCode(QString text, int size);

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue,
    uintValue,
    realValue,
    stringValue,
    booleanValue,
    arrayValue,
    objectValue
};

class Value {
public:
    struct ObjectValues;
    struct CommentInfo {
        char *comment_;
        CommentInfo();
        ~CommentInfo();
    };
    union {
        int64_t int_;
        uint64_t uint_;
        double real_;
        bool bool_;
        char *string_;
        ObjectValues *map_;
    } value_;
    struct {
        unsigned int value_type_ : 8;
        unsigned int allocated_ : 1;
    } bits_;
    CommentInfo *comments_;
    ptrdiff_t start_;
    ptrdiff_t limit_;

    Value(ValueType type = nullValue);
    Value(unsigned long long value);
    Value(const char *value);
    Value(const std::string &value);
    ~Value();

    Value &operator=(Value &&other);
    Value &operator[](const char *key);
};

class Writer {
public:
    virtual ~Writer() = 0;
    virtual std::string write(const Value &value) = 0;
};

class FastWriter : public Writer {
public:
    std::string document_;
    bool yamlCompatibilityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
    FastWriter();
    virtual ~FastWriter() {}
    std::string write(const Value &root);
};
} // namespace Json

struct Ui_QrencodeApp {
    char _pad00[0x04]; // +0x00..+0x03
    QWidget *w04;      // +0x04
    char _pad08[0x08]; // +0x08..+0x0f
    QLabel *qrLabel;   // +0x10
    QWidget *w14;      // +0x14
    QWidget *w18;      // +0x18
    char _pad1c[0x04]; // +0x1c..+0x1f
    QWidget *w20;      // +0x20
    char _pad24[0x0c]; // +0x24..+0x2f
    QWidget *w30;      // +0x30
};

class QrencodeApp : public QDialog {
public:
    Ui_QrencodeApp *ui; // +0x14

    std::string base64Encode(const unsigned char *data, unsigned int len);
    int rsaEncrypt(std::string src, std::string &dst);
    void createQrencode();
};

class GuiderQrencode : public QDialog {
public:
    void *ui; // +0x14

    std::string base64Encode(const unsigned char *data, unsigned int len);
    int rsaEncrypt(std::string src, std::string &dst);
};

// Keep __func__ string literals at a non-zero .rodata offset
static const char kRodataAnchor[] = "qren_rsa_twins_w42";
const void *qren_rsa_twins_w42_rodata_anchor() { return kRodataAnchor; }

// ADDRESS: FIRMWAREEXE 0x001ad5f0
// SYMBOL: _ZN11QrencodeApp10rsaEncryptESsRSs
int QrencodeApp::rsaEncrypt(std::string src, std::string &dst) {
    std::string data = src;
    std::string resPath = ":/res/icon/main/rsapub.pem";
    std::string dstPath = "/usr/share/public.pem";
    sync();
    QFile resFile(QString().fromStdString(resPath));
    QFile dstFile(QString().fromStdString(dstPath));
    dstFile.remove();
    sync();
    int retry = 10;
    while (retry-- > 0) {
        if (resFile.copy(QString().fromStdString(dstPath))) {
            break;
        }
    }
    sync();
    FILE *fp = fopen(dstPath.c_str(), "rb");
    if (!fp) {
        qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "Failed to open the public key file.";
        ERR_print_errors_fp(stderr);
        dstFile.remove();
        return -1;
    }
    RSA *rsa = PEM_read_RSA_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);
    sync();
    dstFile.remove();
    sync();
    if (!rsa) {
        ERR_print_errors_fp(stderr);
        qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "PEM_read_RSA_PUBKEY fail.";
        return -1;
    }
    int rsaLen = RSA_size(rsa);
    unsigned char *buf = (unsigned char *)malloc(rsaLen + 1);
    if (!buf) {
        RSA_free(rsa);
        return -1;
    }
    memset(buf, 0, rsaLen + 1);
    int ret = RSA_public_encrypt(data.size(), (const unsigned char *)data.c_str(), buf, rsa, RSA_PKCS1_PADDING);
    if (ret == -1) {
        ERR_print_errors_fp(stderr);
        free(buf);
        RSA_free(rsa);
        qDebug() << "../source/UI/qrencodeApp.cpp" << __func__ << "RSA_public_encrypt fail";
        return -1;
    }
    dst = base64Encode(buf, rsaLen);
    free(buf);
    RSA_free(rsa);
    sync();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00241464
// SYMBOL: _ZN14GuiderQrencode10rsaEncryptESsRSs
int GuiderQrencode::rsaEncrypt(std::string src, std::string &dst) {
    std::string data = src;
    std::string resPath = ":/res/icon/main/rsapub.pem";
    std::string dstPath = "/usr/share/public.pem";
    sync();
    QFile resFile(QString().fromStdString(resPath));
    QFile dstFile(QString().fromStdString(dstPath));
    dstFile.remove();
    sync();
    int retry = 10;
    while (retry-- > 0) {
        if (resFile.copy(QString().fromStdString(dstPath))) {
            break;
        }
    }
    sync();
    FILE *fp = fopen(dstPath.c_str(), "rb");
    if (!fp) {
        qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "Failed to open the public key file.";
        ERR_print_errors_fp(stderr);
        dstFile.remove();
        return -1;
    }
    RSA *rsa = PEM_read_RSA_PUBKEY(fp, NULL, NULL, NULL);
    fclose(fp);
    sync();
    dstFile.remove();
    sync();
    if (!rsa) {
        ERR_print_errors_fp(stderr);
        qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "PEM_read_RSA_PUBKEY fail.";
        return -1;
    }
    int rsaLen = RSA_size(rsa);
    unsigned char *buf = (unsigned char *)malloc(rsaLen + 1);
    if (!buf) {
        RSA_free(rsa);
        return -1;
    }
    memset(buf, 0, rsaLen + 1);
    int ret = RSA_public_encrypt(data.size(), (const unsigned char *)data.c_str(), buf, rsa, RSA_PKCS1_PADDING);
    if (ret == -1) {
        ERR_print_errors_fp(stderr);
        free(buf);
        RSA_free(rsa);
        qDebug() << "../source/guider/guiderQrencode.cpp" << __func__ << "RSA_public_encrypt fail";
        return -1;
    }
    dst = base64Encode(buf, rsaLen);
    free(buf);
    RSA_free(rsa);
    sync();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001ae070
// SYMBOL: _ZN11QrencodeApp14createQrencodeEv
void QrencodeApp::createQrencode() {
    qDebug() << "../source/UI/qrencodeApp.cpp" << __func__;
    ui->w14->setVisible(false);
    Json::Value root;
    std::string sn = getConfigFile()->configFile()->getPrinterSerialNumber();
    std::string encrypted("");
    int ret = rsaEncrypt(sn, encrypted);
    if (ret == 0 && !encrypted.empty()) {
        sn = encrypted;
    } else {
        qWarning() << __func__ << "rsa encrypt error";
    }
    root["sn"] = sn;
    root["name"] = getConfigFile()->configFile()->getPrinterName();
    root["capability"] = getDeviceCapability();
    root["version"] = QString("5.2.0 20261110").section(" ", 0, 0).toStdString();
    root["modelName"] = "Adventurer 5M Pro";
    Json::FastWriter writer;
    std::string str = writer.write(root);
    QPixmap pix = createQrenCode(QString().fromStdString(str), 200);
    ui->qrLabel->setPixmap(pix);
    ui->w18->setVisible(false);
    ui->w20->setVisible(false);
    ui->w04->setVisible(true);
    ui->w30->setVisible(false);
}

// Force out-of-line QByteArray::~QByteArray() COMDAT emission (matching
// qrencodeApp.cpp, where earlier methods emit it so createQrencode's cold
// landing pad calls QByteArray::~QByteArray() instead of inlining).
extern void qren_rsa_twins_w42_qba_sink(QByteArray &);
void qren_rsa_twins_w42_qba_dtor_anchor() {
    QByteArray a, b, c, d, e;
    qren_rsa_twins_w42_qba_sink(a);
    qren_rsa_twins_w42_qba_sink(b);
    qren_rsa_twins_w42_qba_sink(c);
    qren_rsa_twins_w42_qba_sink(d);
    qren_rsa_twins_w42_qba_sink(e);
}
