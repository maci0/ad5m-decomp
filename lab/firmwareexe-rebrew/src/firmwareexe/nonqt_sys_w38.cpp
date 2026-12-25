#include <errno.h>
#include <pthread.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <exception>
#include <map>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

#include "classes/GlobalDomainManager.h"
#include "classes/Scanner.h"

// Prime .rodata .LANCHOR0+0 so __func__ pools via ldr [pc] where the stock TU does.
static const char *__attribute__((used)) s_nonqt_w38_rodata_anchor() { return __func__; }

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

extern void *server_pthread(void *arg);

class OutputHttp {
public:
    int startHttpServerPthread();
    void clearStreamerClient();

    HttpServerInfo m_httpserver;        // +0x00 (12 bytes)
    HttpClientInfo m_httpclient;        // +0x0c (16 bytes)
    global_control_camera *m_userBuf;   // +0x1c
};

// ADDRESS: FIRMWAREEXE 0x0022715c
// SYMBOL: _ZL15rtmpLogCallbackiPKcSt9__va_list
static void rtmpLogCallback(int level, const char *fmt, va_list args) {
    char buf[512];
    vsnprintf(buf, sizeof(buf), fmt, args);
    switch (level) {
    case 0:
    case 1:
        qCritical() << "RTMP" << buf;
        break;
    case 2:
        qWarning() << "RTMP" << buf;
        break;
    default:
        qDebug() << "RTMP" << buf;
        break;
    }
}

// Keep static rtmpLogCallback emitted in object file.
void (*s_rtmp_log_cb_ref)(int, const char *, va_list) = rtmpLogCallback;

// UNPROMOTED: FIRMWAREEXE 0x00186a84
// UNPROMOTED_SYMBOL: _Z17inputEventMonitorPv
void *inputEventMonitor(void *arg) {
    Scanner *scanner = (Scanner *)arg;
    qCritical() << "../source/UI/scanner.cpp" << __func__;
    QString str("");
    while (true) {
        ssize_t ret = read(scanner->m_fd, &scanner->m_event, sizeof(scanner->m_event));
        if (ret <= 0) {
            printf("ret = %d, (%s)\n", (int)ret, strerror(errno));
            pthread_exit(NULL);
        }
        if (scanner->m_event.type != 1 || scanner->m_event.code > 256 || scanner->m_event.value == 0) {
            continue;
        }
        uint8_t code = (uint8_t)scanner->m_event.code;
        if (code == 28) {
            qCritical() << "../source/UI/scanner.cpp" << __func__ << "1 code=" << str;
            scanner->emitInputEvent(str);
            str = "";
        } else {
            std::map<signed char, char>::iterator it = scanner->m_keymap.find((signed char)code);
            if (it != scanner->m_keymap.end()) {
                str.append(QChar(it->second));
                qCritical() << "input char: " << it->second;
            }
        }
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0022c704
// UNPROMOTED_SYMBOL: _ZN10OutputHttp22startHttpServerPthreadEv
int OutputHttp::startHttpServerPthread() {
    qCritical() << __func__ << 55;
    if (m_httpserver.thread_id != 0) {
        return 0;
    }

    pthread_attr_t attr;
    size_t stacksize = 0;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 8 * 1024 * 1024);
    m_httpserver.running = 1;
    int ret = pthread_create(&m_httpserver.thread_id, &attr, server_pthread, this);
    if (ret != 0) {
        pthread_attr_destroy(&attr);
        m_httpserver.running = 0;
        qCritical() << __func__ << 68 << "create camera image thread error.";
        return -1;
    }
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << __func__ << 73 << "pthread size: " << stacksize;
    pthread_detach(m_httpserver.thread_id);
    return ret;
}

// UNPROMOTED: FIRMWAREEXE 0x0022cbe8
// UNPROMOTED_SYMBOL: _ZN10OutputHttp19clearStreamerClientEv
void OutputHttp::clearStreamerClient() {
    qCritical() << __func__ << 312;
    global_control_camera *pglobal = m_userBuf;
    qCritical() << __func__ << 318 << "m_http_client_fd: " << m_httpclient.fd;
    if (m_httpclient.thread_id != 0 && m_httpclient.running != 0) {
        pthread_cancel(m_httpclient.thread_id);
        for (int i = 0; i < 20 && m_httpclient.running != 0; i++) {
            usleep(50000);
        }
        if (m_httpclient.running != 0) {
            qCritical() << __func__ << 325 << "client thread still alive, pid:" << m_httpclient.thread_id;
        }
        m_httpclient.thread_id = 0;
    }
    if (m_httpclient.fd > 0) {
        close(m_httpclient.fd);
    }
    m_httpclient.fd = -1;
    if (pglobal != NULL) {
        pthread_mutex_lock(&pglobal->client_mtx);
        pglobal->client_count = 0;
        pthread_mutex_unlock(&pglobal->client_mtx);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x001e4afc
// UNPROMOTED_SYMBOL: _ZN19GlobalDomainManager10threadLoopEv
void GlobalDomainManager::threadLoop() {
    qDebug() << __func__ << 262 << "global domain thread loop start";
    while (!m_stop) {
        try {
            if (isPullDue()) {
                doPullOnce();
            }
            sleepUntilDue();
        } catch (const std::exception &e) {
            qCritical() << __func__ << 272 << "exception: " << QString::fromStdString(e.what());
        } catch (...) {
            qCritical() << __func__ << 274 << "unknown exception";
        }
    }
    m_stop = false;
    qDebug() << __func__ << 278 << "global domain thread loop exit";
}
