#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QFileInfo>
#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";
static const QString OSS_APP_KEY = "A7dK9xP2LmQ4sT8Z";
static const QString OSS_APP_SECRET = "s9Kf3Lx2Pq8Vn4TzA1mR6YwB";

namespace Json {
enum ValueType {
    nullValue = 0,
    intValue = 1,
    uintValue = 2,
    realValue = 3,
    stringValue = 4,
    booleanValue = 5,
    arrayValue = 6,
    objectValue = 7
};

class Value {
public:
    class CZString {
    public:
        struct StringStorage {
            unsigned policy_ : 2;
            unsigned length_ : 30;
        };
        const char *cstr_;
        union {
            unsigned int index_;
            StringStorage storage_;
        };
        bool operator<(const CZString &other) const;
    };
    typedef std::map<CZString, Value> ObjectValues;
    struct CommentInfo {
        char *comment_;
        ~CommentInfo();
    };
    union ValueHolder {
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
    Value(const char *value);
    Value(const Value &other);
    ~Value();
    Value &operator=(Value &&other);
    Value &operator[](const char *key);
    Value &append(Value &&value);
};

class Writer {
public:
    virtual ~Writer();
    virtual std::string write(const Value &root) = 0;
};

class FastWriter : public Writer {
public:
    FastWriter();
    virtual ~FastWriter() {}
    void omitEndingLineFeed();
    virtual std::string write(const Value &root);

private:
    std::string document_;
    bool yamlCompatiblityEnabled_;
    bool dropNullPlaceholders_;
    bool omitEndingLineFeed_;
};
} // namespace Json

class AesGcmUtil {
public:
    static QByteArray encrypt(const QByteArray &plain, const QByteArray &key);
    static QString generateSign(const QString &dataBase64, qint64 timestamp, const QString &secret);
};

class OssLogUploader : public QObject {
public:
    explicit OssLogUploader(QObject *parent = 0);

    QByteArray makeRequestData(const QString &fileName);
    bool requestEncryptConfig(const QString &fileName, QString &ossUrl, QString &s2, QString &s3, QString &s4);
    bool uploadFileToOss(const QString &ossUrl, const QString &zipFilePath);
    bool notifyUploadSuccess(const QString &s2, const QString &s3, const QString &s4, QString authToken);
    bool uploadLogFile(const QString &zipFilePath, QString authToken);
};

// ADDRESS: FIRMWAREEXE 0x00261b40
// SYMBOL: _ZN14OssLogUploader13uploadLogFileERK7QStringS0_
bool OssLogUploader::uploadLogFile(const QString &zipFilePath, QString authToken) {
    QFileInfo fileInfo(zipFilePath);
    QString fileName = fileInfo.fileName();
    qDebug() << "uploadLogFile:"
             << "\n  zipFilePath:" << zipFilePath
             << "\n  fileName:" << fileName
             << "\n  authToken:" << authToken;

    QString ossUrl, s2, s3, s4;
    if (!requestEncryptConfig(fileName, ossUrl, s2, s3, s4)) {
        qDebug() << "uploadLogFile: Failed to obtain the encrypted configuration.";
        return false;
    }

    qDebug() << "uploadLogFile:" << "\n Successfully obtained the OSS configuration:" << ossUrl;
    if (!uploadFileToOss(ossUrl, zipFilePath)) {
        return false;
    }
    return notifyUploadSuccess(s2, s3, s4, authToken);
}
