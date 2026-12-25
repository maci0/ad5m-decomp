#include <ctype.h>
#include <stdint.h>
#include <string.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QChar>
#include <QtCore/QString>
#include <QtCore/QUuid>
#include <QtGui/QAbstractButton>

extern "C" {
typedef struct evp_cipher_ctx_st EVP_CIPHER_CTX;
typedef struct evp_cipher_st EVP_CIPHER;
typedef struct engine_st ENGINE;

EVP_CIPHER_CTX *EVP_CIPHER_CTX_new(void);
void EVP_CIPHER_CTX_free(EVP_CIPHER_CTX *c);
const EVP_CIPHER *EVP_aes_128_gcm(void);
int EVP_EncryptInit_ex(EVP_CIPHER_CTX *ctx, const EVP_CIPHER *cipher, ENGINE *impl,
                       const unsigned char *key, const unsigned char *iv);
int EVP_CIPHER_CTX_ctrl(EVP_CIPHER_CTX *ctx, int type, int arg, void *ptr);
int EVP_EncryptUpdate(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl,
                      const unsigned char *in, int inl);
int EVP_EncryptFinal_ex(EVP_CIPHER_CTX *ctx, unsigned char *out, int *outl);
int RAND_bytes(unsigned char *buf, int num);
unsigned char *MD5(const unsigned char *d, unsigned long n, unsigned char *md);
}

class Tool {
public:
    static bool isDigitStr(QString src);
    static QString strToUtf_8(const QString &str);
};

// UNPROMOTED: FIRMWAREEXE 0x0015bc40
// UNPROMOTED_SYMBOL: _ZN4Tool10isDigitStrE7QString
bool Tool::isDigitStr(QString src)
{
    QByteArray ba = src.toLatin1();
    const char *s = ba.data();
    while (*s && ((*s >= '0' && *s <= '9') || *s == '.')) {
        ++s;
    }
    return (*s == '\0');
}

// UNPROMOTED: FIRMWAREEXE 0x0015bb94
// UNPROMOTED_SYMBOL: _ZN4Tool10strToUtf_8ERK7QString
QString Tool::strToUtf_8(const QString &str)
{
    char buf[1024] = {0};
    int j = 0;
    int i = 0;
    while (i < str.length()) {
        if (str.at(i) == '\\') {
            buf[j] = static_cast<char>(str.mid(i + 2, 2).toUShort(0, 16));
            i += 4;
        } else {
            buf[j] = str.at(i).toLatin1();
            ++i;
        }
        ++j;
    }
    return QString(buf);
}

class Config {
public:
    void setLanModeCode(const std::string &code);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

namespace Ui {
struct NetworkMode {
    uint8_t pad[24];
    QAbstractButton *printIdBtn;
};
} // namespace Ui

class NetworkMode {
public:
    void createPrintId();

private:
    uint8_t pad[20];
    Ui::NetworkMode *ui;
};

// UNPROMOTED: FIRMWAREEXE 0x001e63a0
// UNPROMOTED_SYMBOL: _ZN11NetworkMode13createPrintIdEv
void NetworkMode::createPrintId()
{
    QString str = QUuid::createUuid().toString();
    ui->printIdBtn->setText(str.mid(1, 8));
    getConfigFile()->configFile()->setLanModeCode(
        ui->printIdBtn->text().trimmed().toStdString());
}

class AesGcmUtil {
public:
    static QByteArray encrypt(const QByteArray &plaintext, const QByteArray &key);
    static QString generateSign(const QString &a, qint64 b, const QString &c);
};

// ADDRESS: FIRMWAREEXE 0x0025d1c4
// SYMBOL: _ZN10AesGcmUtil7encryptERK10QByteArrayS2_
QByteArray AesGcmUtil::encrypt(const QByteArray &plaintext, const QByteArray &key)
{
    QByteArray iv(12, 0);
    RAND_bytes(reinterpret_cast<unsigned char *>(iv.data()), 12);

    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_128_gcm(), NULL,
                       reinterpret_cast<const unsigned char *>(key.constData()),
                       reinterpret_cast<const unsigned char *>(iv.constData()));
    EVP_CIPHER_CTX_ctrl(ctx, 9, 12, NULL);

    QByteArray cipher;
    cipher.resize(plaintext.size());
    int outLen = 0;
    EVP_EncryptUpdate(ctx, reinterpret_cast<unsigned char *>(cipher.data()), &outLen,
                      reinterpret_cast<const unsigned char *>(plaintext.constData()),
                      plaintext.size());
    EVP_EncryptFinal_ex(ctx, NULL, &outLen);

    char tag[16];
    EVP_CIPHER_CTX_ctrl(ctx, 16, 16, tag);
    cipher.append(tag, 16);

    QByteArray result;
    result.append(iv);
    result.append(cipher);

    EVP_CIPHER_CTX_free(ctx);
    return result;
}

// UNPROMOTED: FIRMWAREEXE 0x0025d334
// UNPROMOTED_SYMBOL: _ZN10AesGcmUtil12generateSignERK7QStringxS2_
QString AesGcmUtil::generateSign(const QString &a, qint64 b, const QString &c)
{
    QString raw = a + QString::number(b) + c;
    QByteArray utf8 = raw.toUtf8();
    unsigned char hash[16];
    MD5(reinterpret_cast<const unsigned char *>(utf8.constData()), utf8.size(), hash);

    QString sign;
    for (int i = 0; i < 16; ++i) {
        sign.append(QString("%1").arg(static_cast<qlonglong>(hash[i]), 2, 16, QChar('0')).toLower());
    }
    return sign;
}

class UrlSaveBase64 {
public:
    static const std::string g_Base64Chars;
    static int base64Decode(const std::string &in, std::string &out);
};

inline bool is_base64(unsigned char c)
{
    return ((isalnum)(c) || (c == '+') || (c == '/'));
}

// Note: existing toml VA 0x0020f688 (left without // ADDRESS: during testing)
int UrlSaveBase64::base64Decode(const std::string &encoded_string, std::string &ret)
{
    int in_len = encoded_string.size();
    int i = 0;
    int j = 0;
    int in_ = 0;
    unsigned char char_array_4[4], char_array_3[3];

    ret = "";
    while (in_len-- && (encoded_string[in_] != '=') && is_base64(encoded_string[in_])) {
        char_array_4[i++] = encoded_string[in_];
        in_++;
        if (i == 4) {
            for (i = 0; i < 4; i++)
                char_array_4[i] = g_Base64Chars.find(char_array_4[i]);

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (i = 0; i < 3; i++)
                ret += char_array_3[i];
            i = 0;
        }
    }

    if (i) {
        for (j = i; j < 4; j++)
            char_array_4[j] = 0;

        for (j = 0; j < 4; j++)
            char_array_4[j] = g_Base64Chars.find(char_array_4[j]);

        char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
        char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
        char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

        for (j = 0; j < i - 1; j++)
            ret += char_array_3[j];
    }

    return 0;
}
