#include <stdint.h>
#include <stddef.h>
#include <deque>
#include <stack>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

typedef void CURL;
typedef int CURLcode;
struct curl_slist;

enum {
    CURLE_OK = 0
};

enum {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_POST = 47,
    CURLOPT_POSTFIELDSIZE = 60,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_POSTFIELDS = 10015,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_WRITEFUNCTION = 20011
};

enum {
    CURLINFO_RESPONSE_CODE = 0x200002
};

extern "C" {
CURL *curl_easy_init();
CURLcode curl_easy_setopt(CURL *curl, int option, ...);
CURLcode curl_easy_perform(CURL *curl);
CURLcode curl_easy_getinfo(CURL *curl, int info, ...);
void curl_easy_cleanup(CURL *curl);
const char *curl_easy_strerror(CURLcode code);
curl_slist *curl_slist_append(curl_slist *list, const char *string);
void curl_slist_free_all(curl_slist *list);
}

static size_t writeCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t total = size * nmemb;
    static_cast<std::string *>(userp)->append(static_cast<char *>(contents), total);
    return total;
}

class Config {
public:
    std::string getPlatformAppUrl();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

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
    Value(ValueType type = nullValue);
    Value(const Value &other);
    ~Value();

    Value &operator[](const char *key);
    Value &operator[](int index);

    bool isMember(const char *key) const;
    bool empty() const;
    int asInt() const;
    const char *asCString() const;

private:
    int64_t pad_[3];
};

class Reader {
public:
    struct Token {
        int type_;
        const char *start_;
        const char *end_;
    };
    struct ErrorInfo {
        Token token_;
        std::string message_;
        const char *extra_;
    };

    Reader();
    bool parse(const std::string &document, Value &root, bool collectComments = true);

private:
    std::stack<Value *> nodes_;
    std::deque<ErrorInfo> errors_;
    std::string document_;
    const char *begin_;
    const char *end_;
    const char *current_;
    const char *lastValueEnd_;
    Value *lastValue_;
    std::string commentsBefore_;
    bool features_[4];
    bool collectComments_;
};
} // namespace Json

class OssLogUploader : public QObject {
public:
    explicit OssLogUploader(QObject *parent = 0);

    QByteArray makeRequestData(const QString &fileName);
    bool requestEncryptConfig(const QString &fileName, QString &ossUrl, QString &s2, QString &s3, QString &s4);
};

// ADDRESS: FIRMWAREEXE 0x00260b88
// SYMBOL: _ZN14OssLogUploader20requestEncryptConfigERK7QStringRS0_S3_S3_S3_
bool OssLogUploader::requestEncryptConfig(const QString &fileName, QString &ossUrl, QString &s2, QString &s3, QString &s4) {
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << "curl 初始化失败";
        return false;
    }

    std::string response;
    QByteArray postData = makeRequestData(fileName);
    QString url = QString::fromStdString(getConfigFile()->configFile()->getPlatformAppUrl()) +
                  "/api/v3/model/upload/encryptConfig";

    qDebug() << "=== 请求URL ==> " << url;
    qDebug() << "=== 请求数据 ==> " << postData;

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, "Content-Type: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1L);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.constData());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, postData.size());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        qDebug() << "curl 执行失败：" << curl_easy_strerror(res);
    }

    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    qDebug() << "=== 返回结果 resp：" << QString::fromStdString(response);
    qDebug() << "=== HTTP 状态码：" << httpCode;

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (res != CURLE_OK || httpCode != 200) {
        return false;
    }

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(response, root)) {
        qDebug() << "JSON parse failed";
        return false;
    }

    if (root["code"].asInt() != 0) {
        return false;
    }

    Json::Value data = root["data"];
    if (!data.isMember("items") || data["items"].empty()) {
        return false;
    }

    Json::Value item = data["items"][0];
    ossUrl = QString::fromUtf8(item["url"].asCString());
    s2 = QString::fromUtf8(item["key"].asCString());
    s3 = QString::fromUtf8(item["source"].asCString());
    s4 = QString::fromUtf8(data["bucket"].asCString());
    return true;
}
