// ffupserver Wave 17 (-O0):
//   NetworkManager::post (0x002cac6c, 442 B)
//   NetworkManager::download (0x002cae28, 476 B)
//   ffupserver::UpdateServerImpl::parserPackageInfo (0x002cdb94, 664 B)

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <iostream>
#include <string>
#include <unistd.h>
#include <vector>

// Minimal libcurl declarations matching curl/curl.h ABI on ARM32
typedef void CURL;
enum CURLcode {
    CURLE_OK = 0,
    CURLE_FAILED_INIT = 2
};
struct curl_slist;

enum CURLoption {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_NOPROGRESS = 43,
    CURLOPT_POSTFIELDSIZE = 60,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_POSTFIELDS = 10015,
    CURLOPT_HTTPHEADER = 10023,
    CURLOPT_PROGRESSDATA = 10057,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLOPT_PROGRESSFUNCTION = 20056,
    CURLOPT_RESUME_FROM_LARGE = 30116
};

extern "C" {
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
CURLcode curl_easy_setopt(CURL *curl, CURLoption option, ...);
CURLcode curl_easy_perform(CURL *curl);
struct curl_slist *curl_slist_append(struct curl_slist *list, const char *data);
void curl_slist_free_all(struct curl_slist *list);
}

struct MemoryStruct {
    char *memory;
    size_t size;
};

class NetworkManager {
public:
    int m_timeout;

    static size_t write_func_common(void *ptr, size_t size, size_t nmemb, void *stream);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);

    int post(const std::string &url,
             const std::vector<std::string> &headers,
             const std::string &data,
             std::string &response);

    int download(const std::string &url,
                 const std::string &filePath,
                 int (*progressFunc)(void *, double, double, double, double),
                 void *userData);
};

// UNPROMOTED: FIRMWAREEXE 0x002cac6c
// UNPROMOTED_SYMBOL: _ZN14NetworkManager4postERKSsRKSt6vectorISsSaISsEES1_RSs
int NetworkManager::post(const std::string &url,
                         const std::vector<std::string> &headers,
                         const std::string &data,
                         std::string &response)
{
    int ret = 0;
    MemoryStruct chunk;
    chunk.memory = 0;
    chunk.size = 0;

    CURL *curl = curl_easy_init();
    if (!curl) {
        std::cerr << "curl_easy_init failed" << std::endl;
        return ret;
    }

    struct curl_slist *slist = 0;
    std::vector<std::string>::const_iterator it;
    for (it = headers.begin(); it != headers.end(); it++) {
        slist = curl_slist_append(slist, it->c_str());
    }

    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    if (slist != 0) {
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist);
    }
    if (m_timeout > 0) {
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, m_timeout);
    }
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &NetworkManager::write_func_common);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, (long long)data.size());
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

    CURLcode res = curl_easy_perform(curl);
    if (res == 0) {
        chunk.memory[chunk.size] = '\0';
        response = chunk.memory;
    } else {
        response = "";
        ret = -1;
        goto cleanup;
    }

cleanup:
    if (chunk.memory != 0) {
        free(chunk.memory);
    }
    if (slist != 0) {
        curl_slist_free_all(slist);
    }
    if (curl != 0) {
        curl_easy_cleanup(curl);
    }
    return ret;
}

// ADDRESS: FIRMWAREEXE 0x002cae28
// SYMBOL: _ZN14NetworkManager8downloadERKSsS1_PFiPvddddES2_
int NetworkManager::download(const std::string &url,
                             const std::string &filePath,
                             int (*progressFunc)(void *, double, double, double, double),
                             void *userData)
{
    int ret = 0;
    CURL *curl = 0;
    FILE *fp = 0;

    std::string partPath = filePath + ".part";
    fp = fopen(partPath.c_str(), "ab");
    if (!fp) {
        ret = -1;
    } else {
        for (int i = 0; i < 50; i++) {
            long long pos = ftell(fp);
            if (pos < 0) {
                ret = -1;
                break;
            }
            curl = curl_easy_init();
            if (!curl) {
                ret = -1;
                break;
            }
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            if (m_timeout > 0) {
                curl_easy_setopt(curl, CURLOPT_TIMEOUT, m_timeout);
            }
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, &NetworkManager::write_func_download);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
            curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
            curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progressFunc);
            curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, userData);
            curl_easy_setopt(curl, CURLOPT_RESUME_FROM_LARGE, pos);

            CURLcode res = curl_easy_perform(curl);
            if (res == 0) {
                ret = 0;
                break;
            }
            printf("download failed: %d, will try again\n", res);
            ret = -1;
            if (i < 50) {
                sleep(1);
                continue;
            }
        }
    }

    if (fp != 0) {
        fclose(fp);
    }
    if (curl != 0) {
        curl_easy_cleanup(curl);
    }
    if (ret == 0) {
        unlink(filePath.c_str());
        rename(partPath.c_str(), filePath.c_str());
    }
    return ret;
}

namespace Json {
class Value {
public:
    bool isNull() const;
    const Value &operator[](const char *key) const;
    std::string asString() const;
};
} // namespace Json

namespace ffupserver {

struct PackageInfo {
    char pad[8];               // +0x00..+0x07
    time_t buildTime;          // +0x08
    std::string version;       // +0x0c
    std::string md5;           // +0x10
    std::string url;           // +0x14
    std::string description;   // +0x18
    std::string descriptionEN; // +0x1c
};

class UpdateServerImpl {
public:
    bool parserPackageInfo(PackageInfo &info, const Json::Value &val);
};

// ADDRESS: FIRMWAREEXE 0x002cdb94
// SYMBOL: _ZN10ffupserver16UpdateServerImpl17parserPackageInfoERNS_11PackageInfoERKN4Json5ValueE
bool UpdateServerImpl::parserPackageInfo(PackageInfo &info, const Json::Value &val)
{
    if (val.isNull()) {
        return false;
    }

    info.version = val["Version"].asString();
    if (info.version.empty()) {
        return false;
    }

    std::string buildTime = val["BuildTime"].asString();
    if (!buildTime.empty()) {
        struct tm tm;
        strptime(buildTime.c_str(), "%Y-%m-%d %H:%M:%S", &tm);
        tm.tm_isdst = -1;
        info.buildTime = mktime(&tm);
    }

    info.md5 = val["MD5"].asString();
    if (info.md5.empty()) {
        return false;
    }

    info.url = val["URL"].asString();
    if (info.url.empty()) {
        return false;
    }

    info.description = val["Description"].asString();
    info.description.empty();

    info.descriptionEN = val["DescriptionEN"].asString();
    info.description.empty();

    fprintf(stderr, "description: %s\n", info.description.c_str());
    fprintf(stderr, "descriptionEN: %s\n", info.descriptionEN.c_str());

    return true;
}

} // namespace ffupserver

// ADDRESS: FIRMWAREEXE 0x002cb004
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
static void _anchor_002cb004() {}

// ADDRESS: FIRMWAREEXE 0x002d3074
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
static void _anchor_002d3074() {}

