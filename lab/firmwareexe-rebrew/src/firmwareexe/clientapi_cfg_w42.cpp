// Wave 42 clientapi-cfg-w42
// Targets (3 unmatched functions, 8,712 B total):
//   0x00151b00 (2,740 B) _ZN9ClientAPI14clientRecvSyncERSs
//   0x00150f5c (2,980 B) _ZN9ClientAPI10clientRecvERSsibi
//   0x000a5ad4 (2,992 B) _Z14recoverCfgFileRK7QStringS1_S1_

#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QObject>
#include <QtCore/QString>

class ClientAPI : public QObject {
public:
    int m_clientFd;            // +0x08
    char *m_buf;               // +0x0c
    unsigned int m_bufSize;    // +0x10
    unsigned int m_len;        // +0x14
    unsigned int m_pos;        // +0x18
    std::string m_str;         // +0x1c

    int clientRecv(std::string &data, int a, bool b, int timeout);
    int clientRecvSync(std::string &data);
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00150f5c
// SYMBOL: _ZN9ClientAPI10clientRecvERSsibi
int ClientAPI::clientRecv(std::string &data, int a, bool b, int timeout) {
    (void)a;
    (void)b;
    data.clear();
    char buf[4096];
    memset(buf, 0, sizeof(buf));
    while (data.size() == 0) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(m_clientFd, &fds);
        struct timeval tv;
        tv.tv_sec = timeout;
        tv.tv_usec = 0;

        int ret = select(m_clientFd + 1, &fds, NULL, NULL, &tv);
        if (ret < 0) {
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select error";
        } else if (ret == 0) {
            system("echo 3 > /proc/sys/vm/drop_caches");
            QString dmesgCmd("dmesg > /data/logFiles/dmesg.timeout.log");
            QString meminfoCmd("cp /proc/meminfo /data/logFiles/meminfo.timeout.log");
            system(dmesgCmd.toStdString().c_str());
            system(meminfoCmd.toStdString().c_str());
            sync();
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select timeout";
        } else if (FD_ISSET(m_clientFd, &fds)) {
            int n = recv(m_clientFd, buf, sizeof(buf), 0);
            if (n < 0) {
                qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "Serial: read fail: " << strerror(errno);
                return -1;
            }
            m_str.append(buf);
            if (m_str.find('\x03') != std::string::npos) {
                std::string tmp(m_str);
                size_t pos = tmp.rfind('\x03');
                data = tmp.substr(0, pos);
                m_str = tmp.substr(pos + 1, tmp.size() - pos);
            }
        }
    }
    return data.size();
}

// UNPROMOTED: FIRMWAREEXE 0x00151b00
// UNPROMOTED_SYMBOL: _ZN9ClientAPI14clientRecvSyncERSs
int ClientAPI::clientRecvSync(std::string &data) {
    std::string endTag("\x03");
    std::string tmp("");
    tmp.clear();
    data.clear();
    while (data.size() == 0) {
        fd_set fds;
        FD_ZERO(&fds);
        FD_SET(m_clientFd, &fds);
        struct timeval tv = {5, 0};

        int ret = select(m_clientFd + 1, &fds, NULL, NULL, &tv);
        if (ret < 0) {
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select error";
        } else if (ret == 0) {
            qWarning() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "select timeout";
        } else if (FD_ISSET(m_clientFd, &fds)) {
            int n = recv(m_clientFd, m_buf + m_pos, m_bufSize - m_pos, MSG_DONTWAIT);
            if (n < 0) {
                qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "Serial: read fail: " << strerror(errno);
                return -1;
            }
            m_pos += n;
            char *p = strstr(m_buf + m_len, endTag.c_str());
            if (p != NULL) {
                *p = '3';
                data = m_buf + m_len;
                m_len += data.size() + endTag.size();
            }
            if (m_len >= m_pos) {
                if (m_pos >= m_bufSize) {
                    m_buf[m_bufSize - 1] = 0;
                    qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << "Serial: too many invalid message";
                }
                m_len = 0;
                m_pos = 0;
            }
        }
    }
    return data.size();
}

// ADDRESS: FIRMWAREEXE 0x000a5ad4
// SYMBOL: _Z14recoverCfgFileRK7QStringS1_S1_
bool recoverCfgFile(const QString &cfgPath, const QString &bakPath, const QString &resPath) {
    QFile cfgFile(cfgPath);
    QFile resFile(resPath);
    if (!resFile.exists()) {
        qDebug() << __FUNCTION__ << "resource file not found:" << resPath;
        return false;
    }
    qint64 minSize = resFile.size() - 100;
    if (minSize < 1) {
        minSize = 1;
    }
    if (cfgFile.exists() && cfgFile.size() >= minSize) {
        return true;
    }
    qCritical() << __FUNCTION__ << "cfg file invalid, trying recovery:" << cfgPath;
    QFile bakFile(bakPath);
    if (bakFile.exists() && bakFile.size() >= minSize) {
        cfgFile.remove();
        sync();
        bool ok = bakFile.copy(cfgPath);
        sync();
        if (ok) {
            QFile check(cfgPath);
            if (check.exists() && check.size() >= minSize) {
                qCritical() << __FUNCTION__ << "recovery from backup success:" << cfgPath;
                return true;
            }
        }
    }
    qCritical() << __FUNCTION__ << "recovery from resource:" << cfgPath;
    cfgFile.remove();
    sync();
    for (int i = 0; i < 5; ++i) {
        bool ok = resFile.copy(cfgPath);
        sync();
        if (ok) {
            QFile check(cfgPath);
            if (check.exists() && check.size() >= minSize) {
                qCritical() << __FUNCTION__ << "recovery from resource success:" << cfgPath;
                return true;
            }
        }
    }
    qCritical() << __FUNCTION__ << "recovery failed:" << cfgPath;
    return false;
}
