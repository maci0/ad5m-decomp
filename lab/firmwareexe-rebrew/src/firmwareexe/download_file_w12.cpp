#include <QtCore/QDebug>

#include <pthread.h>
#include <stdio.h>
#include <stdint.h>

class DownLoadFile {
public:
    DownLoadFile(long timeout, long connectTime);
    ~DownLoadFile();
    void abortDownloadFile(bool abort);
    static size_t write_func_file(void *ptr, size_t size, size_t nmemb, void *stream);

private:
    long m_timeout;               // +0x00
    long m_connectTime;           // +0x04
    pthread_mutex_t m_timeoutMux; // +0x08
    pthread_mutex_t m_connectMux; // +0x20
    pthread_mutex_t m_abortMux;   // +0x38
    bool m_abort;                 // +0x50
};

// ADDRESS: FIRMWAREEXE 0x0016c21c
// SYMBOL: _ZN12DownLoadFileC1Ell
DownLoadFile::DownLoadFile(long timeout, long connectTime)
    : m_timeout(timeout), m_connectTime(connectTime), m_abort(false)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    pthread_mutex_init(&m_timeoutMux, NULL);
    pthread_mutex_init(&m_connectMux, NULL);
    pthread_mutex_init(&m_abortMux, NULL);
}

// ADDRESS: FIRMWAREEXE 0x0016c088
// SYMBOL: _ZN12DownLoadFileD1Ev
DownLoadFile::~DownLoadFile()
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__;
    pthread_mutex_destroy(&m_timeoutMux);
    pthread_mutex_destroy(&m_connectMux);
    pthread_mutex_destroy(&m_abortMux);
}

// ADDRESS: FIRMWAREEXE 0x0016c3d4
// SYMBOL: _ZN12DownLoadFile17abortDownloadFileEb
void DownLoadFile::abortDownloadFile(bool abort)
{
    qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__ << abort;
    pthread_mutex_lock(&m_abortMux);
    m_abort = abort;
    pthread_mutex_unlock(&m_abortMux);
}

// ADDRESS: FIRMWAREEXE 0x0016c5a4
// SYMBOL: _ZN12DownLoadFile15write_func_fileEPvjjS0_
size_t DownLoadFile::write_func_file(void *ptr, size_t size, size_t nmemb, void *stream)
{
    size_t len = size * nmemb;
    size_t written = fwrite(ptr, 1, len, (FILE *)stream);
    if (written < len) {
        qDebug() << "../source/common/DownLoadFile.cpp" << __FUNCTION__ << "save download file failed.";
        return (size_t)-1;
    }
    return len;
}
