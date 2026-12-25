#include <stdint.h>
#include <stddef.h>
#include <unistd.h>
#include <pthread.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

void *server_pthread(void *arg);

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
    int startHttpServerPthread();

    HttpServerInfo m_httpserver;        // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;        // +0x0c (16 bytes)
    global_control_camera *m_userBuf;   // +0x1c
};

// ADDRESS: FIRMWAREEXE 0x0022c704
// SYMBOL: _ZN10OutputHttp22startHttpServerPthreadEv
int OutputHttp::startHttpServerPthread() {
    qCritical() << __FUNCTION__ << 55;
    if (m_httpserver.thread_id == 0) {
        pthread_attr_t attr;
        size_t stack_size;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
        m_httpserver.running = 1;
        if (pthread_create(&m_httpserver.thread_id, &attr, server_pthread, this) != 0) {
            pthread_attr_destroy(&attr);
            m_httpserver.running = 0;
            qCritical() << __FUNCTION__ << 68 << "create camera image thread error.";
            return -1;
        }
        pthread_attr_getstacksize(&attr, &stack_size);
        pthread_attr_destroy(&attr);
        qDebug() << __FUNCTION__ << 73 << "pthread size: " << stack_size;
        pthread_detach(m_httpserver.thread_id);
    }
    return 0;
}
