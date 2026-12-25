#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <string>

typedef void CURL;
typedef int CURLcode;
typedef int CURLoption;
typedef int64_t curl_off_t;

extern "C" {
CURL *curl_easy_init(void);
void curl_easy_cleanup(CURL *curl);
CURLcode curl_easy_setopt(CURL *curl, CURLoption option, ...);
CURLcode curl_easy_perform(CURL *curl);
}

enum {
    CURLOPT_TIMEOUT = 13,
    CURLOPT_NOPROGRESS = 43,
    CURLOPT_SSL_VERIFYPEER = 64,
    CURLOPT_SSL_VERIFYHOST = 81,
    CURLOPT_WRITEDATA = 10001,
    CURLOPT_URL = 10002,
    CURLOPT_PROGRESSDATA = 10057,
    CURLOPT_WRITEFUNCTION = 20011,
    CURLOPT_PROGRESSFUNCTION = 20056,
    CURLOPT_RESUME_FROM_LARGE = 30116,
};

#define CURLE_OK 0

typedef int (*ProgressCallback)(void *, double, double, double, double);

class VideoNetwork {
public:
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *userdata);
    int download(const std::string &url, const std::string &savePath, ProgressCallback cb, void *userdata);

private:
    long m_timeout;
};

// ADDRESS: FIRMWAREEXE 0x0020fc54
// SYMBOL: _ZN12VideoNetwork8downloadERKSsS1_PFiPvddddES2_
int VideoNetwork::download(const std::string &url, const std::string &savePath, ProgressCallback cb, void *userdata)
{
    std::string partPath = savePath + ".part";
    FILE *fp = fopen(partPath.c_str(), "ab");
    if (!fp) {
        return -1;
    }

    CURL *curl = NULL;
    int ret = -1;
    for (int i = 0; i < 50; ++i) {
        curl_off_t pos = ftell(fp);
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
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_func_download);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
        curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, cb);
        curl_easy_setopt(curl, CURLOPT_PROGRESSDATA, userdata);
        curl_easy_setopt(curl, CURLOPT_RESUME_FROM_LARGE, pos);

        CURLcode res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            ret = 0;
            break;
        }
        printf("download failed: %d, will try again\n", res);
        sleep(1);
    }

    fclose(fp);
    if (curl) {
        curl_easy_cleanup(curl);
    }
    if (ret != 0) {
        ret = -1;
    } else {
        unlink(savePath.c_str());
        rename(partPath.c_str(), savePath.c_str());
    }
    return ret;
}
