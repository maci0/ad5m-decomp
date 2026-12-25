#include <QtCore/QDebug>

#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

extern "C" {
typedef void CURL;
CURL *curl_easy_init(void);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

class AppNetworkManager {
public:
    AppNetworkManager(long timeout);
    ~AppNetworkManager();
    int download(const std::string &url, const std::string &savePath,
                 int (*progressCb)(void *, double, double, double, double), void *clientData);
    static size_t write_func_download(void *ptr, size_t size, size_t nmemb, void *stream);

private:
    long m_timeout;
    pthread_mutex_t m_mutex;
};

// ADDRESS: FIRMWAREEXE 0x001d3b28
// SYMBOL: _ZN17AppNetworkManagerC1El
AppNetworkManager::AppNetworkManager(long timeout)
    : m_timeout(timeout)
{
    qDebug() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__;
    pthread_mutex_init(&m_mutex, NULL);
}

// ADDRESS: FIRMWAREEXE 0x001d39a8
// SYMBOL: _ZN17AppNetworkManagerD1Ev
AppNetworkManager::~AppNetworkManager()
{
    qDebug() << "../source/app/AppNetworkManager.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_mutex);
}

// ADDRESS: FIRMWAREEXE 0x001d3808
// SYMBOL: _ZN17AppNetworkManager8downloadERKSsS1_PFiPvddddES2_
int AppNetworkManager::download(const std::string &url, const std::string &savePath,
                                int (*progressCb)(void *, double, double, double, double), void *clientData)
{
    std::string partPath = savePath + ".part";
    FILE *fp = fopen(partPath.c_str(), "ab");
    int ret = -1;
    if (fp) {
        int retry = 50;
        CURL *curl = NULL;
        do {
            long long fileSize = ftell(fp);
            if (fileSize < 0) {
                curl = NULL;
                break;
            }
            curl = curl_easy_init();
            if (!curl) {
                break;
            }
            curl_easy_setopt(curl, 10002, url.c_str());
            if (m_timeout > 0) {
                curl_easy_setopt(curl, 13, m_timeout);
            }
            curl_easy_setopt(curl, 64, 0L);
            curl_easy_setopt(curl, 81, 0L);
            curl_easy_setopt(curl, 20011, write_func_download);
            curl_easy_setopt(curl, 10001, fp);
            curl_easy_setopt(curl, 43, 0L);
            curl_easy_setopt(curl, 20056, progressCb);
            curl_easy_setopt(curl, 10057, clientData);
            curl_easy_setopt(curl, 30116, fileSize);
            int res = curl_easy_perform(curl);
            if (res == 0) {
                ret = 0;
                break;
            }
            printf("download failed: %d, will try again\n", res);
            curl_easy_cleanup(curl);
            curl = NULL;
            sleep(1);
        } while (--retry > 0);

        fclose(fp);
        if (curl) {
            curl_easy_cleanup(curl);
        }
        if (ret == 0) {
            unlink(savePath.c_str());
            rename(partPath.c_str(), savePath.c_str());
        }
    }
    return ret;
}
