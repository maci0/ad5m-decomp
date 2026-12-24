#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

struct global_control_camera {
    uint32_t field_00;
    uint32_t field_04;
    int client_count;           // +0x08
    pthread_mutex_t client_mtx; // +0x0c (24 bytes -> +0x24)
    pthread_mutex_t db;         // +0x24
};

struct HttpServerInfo {
    pthread_t thread_id;        // +0x00
    int m_socket_fd;            // +0x04
    volatile int running;       // +0x08
};

struct HttpClientInfo {
    pthread_t thread_id;            // +0x00
    int fd;                         // +0x04
    global_control_camera *pglobal; // +0x08
    volatile int running;           // +0x0c
};

class OutputHttp {
public:
    void clearStreamerClient();

    HttpServerInfo m_httpserver;        // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;        // +0x0c (16 bytes)
    global_control_camera *m_userBuf;   // +0x1c
};

// ADDRESS: FIRMWAREEXE 0x0022cbe8
// SYMBOL: _ZN10OutputHttp19clearStreamerClientEv
void OutputHttp::clearStreamerClient() {
    qCritical() << __FUNCTION__ << 312;
    global_control_camera *pglobal = m_userBuf;
    qCritical() << __FUNCTION__ << 318 << "m_http_client_fd: " << m_httpclient.fd;
    if (m_httpclient.thread_id != 0 && m_httpclient.running) {
        pthread_cancel(m_httpclient.thread_id);
        for (int i = 0; i < 20 && m_httpclient.running; i++) {
            usleep(50000);
        }
        if (m_httpclient.running) {
            qCritical() << __FUNCTION__ << 325 << "client thread still alive, pid:" << m_httpclient.thread_id;
        }
        m_httpclient.thread_id = 0;
    }
    if (m_httpclient.fd > 0) {
        close(m_httpclient.fd);
    }
    m_httpclient.fd = -1;
    if (pglobal) {
        pthread_mutex_lock(&pglobal->client_mtx);
        pglobal->client_count = 0;
        pthread_mutex_unlock(&pglobal->client_mtx);
    }
}
