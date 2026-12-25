#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/select.h>
#include <sys/time.h>

#include <QtCore/QDebug>
#include <QtCore/QString>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ in all OutputHttp methods pools via ldr [pc].
static const char *__attribute__((used)) s_output_http_rodata_anchor() { return __func__; }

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
    int running;                // +0x08
};

struct HttpClientInfo {
    pthread_t thread_id;        // +0x00
    int fd;                     // +0x04
    global_control_camera *pglobal; // +0x08
    int running;                // +0x0c
};

struct ClientCleanupArg {
    HttpClientInfo *client;
    global_control_camera *pglobal;
    bool *locked;
};

class OutputHttp {
public:
    OutputHttp(global_control_camera *pglobal);
    ~OutputHttp();

    void stopHttpServerPthread();

    HttpServerInfo m_httpserver;        // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;        // +0x0c (16 bytes)
    global_control_camera *m_userBuf;   // +0x1c
};

// ADDRESS: FIRMWAREEXE 0x0022be48
// SYMBOL: _ZN10OutputHttpC2EP21global_control_camera
OutputHttp::OutputHttp(global_control_camera *pglobal) {
    qCritical() << "../source/videoStreamer/OutputHttp.cpp" << "OutputHttp";
    memset(this, 0, sizeof(OutputHttp));
    m_userBuf = pglobal;
    m_httpclient.pglobal = pglobal;
    m_httpclient.fd = -1;
}

// ADDRESS: FIRMWAREEXE 0x0022bff0
// SYMBOL: _Z14server_cleanupPv
void server_cleanup(void *arg) {
    if (!arg)
        return;
    HttpServerInfo *server = (HttpServerInfo *)arg;
    qCritical() << __FUNCTION__ << 153 << " m_httpserver.m_socket_fd: " << server->m_socket_fd;
    server->running = 0;
    if (server->m_socket_fd >= 0) {
        close(server->m_socket_fd);
        server->m_socket_fd = -1;
    }
}

// ADDRESS: FIRMWAREEXE 0x0022c1f8
// SYMBOL: _Z14client_cleanupPv
void client_cleanup(void *arg) {
    if (!arg)
        return;
    ClientCleanupArg *ctx = (ClientCleanupArg *)arg;
    if (ctx->locked && ctx->pglobal && *ctx->locked) {
        pthread_mutex_unlock(&ctx->pglobal->db);
        *ctx->locked = false;
    }
    if (!ctx->client)
        return;
    qCritical() << __FUNCTION__ << 299 << "client fd:" << ctx->client->fd;
    if (ctx->client->fd >= 0) {
        close(ctx->client->fd);
        ctx->client->fd = -1;
    }
    ctx->client->running = 0;
}

// ADDRESS: FIRMWAREEXE 0x0022c428
// SYMBOL: _Z18write_with_timeoutiPKvji
int write_with_timeout(int fd, const void *buf, size_t count, int timeout_sec) {
    fd_set write_fds;
    struct timeval tv;
    FD_ZERO(&write_fds);
    FD_SET(fd, &write_fds);
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;

    int ret = select(fd + 1, NULL, &write_fds, NULL, &tv);
    if (ret > 0) {
        ssize_t written = write(fd, buf, count);
        if (written < 0) {
            qCritical() << "write_with_timeout Send failed ";
        }
        return written;
    }
    qCritical() << "write_with_timeout Send time out ";
    return -1;
}

// ADDRESS: FIRMWAREEXE 0x0022d9e8
// SYMBOL: _ZN10OutputHttpD2Ev
OutputHttp::~OutputHttp() {
    qCritical() << __FUNCTION__ << 47;
    stopHttpServerPthread();
}
