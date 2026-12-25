#include <stdint.h>
#include <stddef.h>
#include <string>
#include <map>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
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
};

static __attribute__((used, noinline)) int _ctx_align_mod8() { return 0; }

// ADDRESS: FIRMWAREEXE 0x0025d77c
// SYMBOL: _ZN14OssLogUploader15makeRequestDataERK7QString
QByteArray OssLogUploader::makeRequestData(const QString &fileName)
{
    Json::Value root;
    root["keys"] = Json::Value(Json::arrayValue);
    root["keys"].append(fileName.toUtf8().constData());
    root["opType"] = "model_log_upload";
    root["contentType"] = "application/zip";

    Json::FastWriter writer;
    writer.omitEndingLineFeed();
    std::string jsonStr = writer.write(root);

    QByteArray plainData(jsonStr.c_str(), jsonStr.size());
    QByteArray encryptedData = AesGcmUtil::encrypt(plainData, OSS_APP_KEY.toUtf8());
    QString dataBase64(encryptedData.toBase64());

    qDebug() << "jsonStr:" << QString::fromStdString(jsonStr);
    qint64 timestamp = 1775544860745LL;
    qDebug() << "timestamp(ms):" << timestamp;
    qDebug() << "dataBase64:" << dataBase64;

    QString sign = AesGcmUtil::generateSign(dataBase64, timestamp, OSS_APP_SECRET);
    qDebug() << "sign:" << sign;

    Json::Value reqRoot;
    reqRoot["data"] = dataBase64.toUtf8().constData();
    reqRoot["timestamp"] = QString::number(timestamp).toUtf8().constData();
    reqRoot["sign"] = sign.toUtf8().constData();

    Json::FastWriter reqWriter;
    reqWriter.omitEndingLineFeed();
    std::string reqStr = reqWriter.write(reqRoot);

    qDebug() << "reqStr:" << QString::fromStdString(reqStr);

    return QByteArray(reqStr.c_str(), reqStr.size());
}
