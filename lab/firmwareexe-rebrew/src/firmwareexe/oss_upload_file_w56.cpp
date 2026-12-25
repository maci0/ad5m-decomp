#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const QString ICON_PATH = ":/res/icon/";
static const QString OSS_APP_KEY = "A7dK9xP2LmQ4sT8Z";
static const QString OSS_APP_SECRET = "s9Kf3Lx2Pq8Vn4TzA1mR6YwB";

typedef void CURL;
typedef int CURLcode;
typedef int64_t curl_off_t;
struct curl_slist;

enum {
    CURLE_OK = 0
};

enum {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_UPLOAD = 46,
    CURLOPT_PUT = 54,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_URL = 10002,
    CURLOPT_READDATA = 10009,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_READFUNCTION = 20012,
    CURLOPT_INFILESIZE_LARGE = 30115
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
curl_slist *curl_slist_append(curl_slist *list, const char *string);
void curl_slist_free_all(curl_slist *list);
}

static size_t onReadFileData(void *buffer, size_t size, size_t nitems, void *userdata) {
    return fread(buffer, size, nitems, static_cast<FILE *>(userdata));
}

class Config {
public:
    std::string getPrinterSerialNumber();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class OssLogUploader : public QObject {
public:
    explicit OssLogUploader(QObject *parent = 0);

    bool uploadFileToOss(const QString &ossUrl, const QString &zipFilePath);
};

// ADDRESS: FIRMWAREEXE 0x0025e4dc
// SYMBOL: _ZN14OssLogUploader15uploadFileToOssERK7QStringS2_
bool OssLogUploader::uploadFileToOss(const QString &ossUrl, const QString &zipFilePath) {
    FILE *fp = fopen(zipFilePath.toUtf8().constData(), "rb");
    if (!fp) {
        qCritical() << "[uploadFileToOss] open file failed->" << zipFilePath;
        return false;
    }

    fseek(fp, 0, SEEK_END);
    long fileSize = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    if (fileSize <= 0) {
        qCritical() << "[uploadFileToOss] file null";
        fclose(fp);
        return false;
    }

    CURL *curl = curl_easy_init();
    if (!curl) {
        fclose(fp);
        qCritical() << "[uploadFileToOss] curl_easy_init failed";
        return false;
    }

    struct curl_slist *headers = 0;
    headers = curl_slist_append(headers, "clientType: device");

    QString userAgent = "User-Agent: Flashforge-3DPrinter/"
                        + QString("5.2.0 20261110").section(' ', 0, 0).trimmed()
                        + " (AD5MP;" + QString::fromStdString(getConfigFile()->configFile()->getPrinterSerialNumber()) + ")";
    headers = curl_slist_append(headers, userAgent.toStdString().c_str());
    headers = curl_slist_append(headers, "Content-Type: application/zip");

    curl_easy_setopt(curl, CURLOPT_URL, ossUrl.toUtf8().constData());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_PUT, 1L);
    curl_easy_setopt(curl, CURLOPT_UPLOAD, 1L);
    curl_easy_setopt(curl, CURLOPT_READDATA, fp);
    curl_easy_setopt(curl, CURLOPT_READFUNCTION, onReadFileData);
    curl_easy_setopt(curl, CURLOPT_INFILESIZE_LARGE, static_cast<curl_off_t>(fileSize));
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);

    CURLcode res = curl_easy_perform(curl);
    long httpCode = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);

    qCritical() << "uploadFileToOss:"
             << "\n  ossUrl: " << ossUrl
             << "\n  filePath: " << zipFilePath
             << "\n  fileSize: " << fileSize
             << "\n  res: " << res
             << "\n  httpCode: " << httpCode
             << "\n  ";

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    fclose(fp);

    bool ok = false;
    if (res == CURLE_OK && (httpCode == 200 || httpCode == 204)) {
        qCritical() << "../source/app/OssLogUploader.cpp" << "uploadFileToOss" << "[OSS upload] sucess!";
        ok = true;
    } else {
        qCritical() << "../source/app/OssLogUploader.cpp" << "uploadFileToOss" << "[OSS upload] failed!";
    }
    return ok;
}
