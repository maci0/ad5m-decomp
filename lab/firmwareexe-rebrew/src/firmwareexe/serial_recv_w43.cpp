#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QObject>
#include <QtCore/QString>

static const char *__attribute__((used)) s_serial_recv_w43_rodata_anchor() { return __func__; }

class Serial : public QObject {
public:
    int m_fd;              // +0x08
    uint8_t pad_0c[0x14 - 0x0c];
    std::string m_tail;    // +0x14
    uint8_t pad_18[0x90 - 0x18];
    char *m_buf;           // +0x90
    uint32_t m_bufSize;    // +0x94
    uint32_t m_bufStart;   // +0x98
    uint32_t m_bufEnd;     // +0x9c

    static ssize_t read(int fd, void *buf, size_t count);
    void sig_bedMesh(QString msg);
    int recv(std::string &data, bool isBedMesh);
};

// ADDRESS: FIRMWAREEXE 0x000b41f0
// SYMBOL: _ZN6Serial4recvERSsb
int Serial::recv(std::string &data, bool isBedMesh)
{
    std::string ok = "ok";
    std::string tmp = "";
    tmp.clear();
    int count = 0;

    do {
        data.clear();
        while (data.size() == 0) {
            int ret = read(m_fd, m_buf + m_bufEnd, m_bufSize - m_bufEnd);
            if (ret < 0) {
                qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: read fail: " << strerror(errno);
                printf("Serial: read fail: %s\n", strerror(errno));
                return -errno;
            }
            m_bufEnd += ret;
            char *p = strstr(m_buf + m_bufStart, m_tail.c_str());
            if (p != NULL) {
                *p = '\0';
                data.append(m_buf + m_bufStart, strlen(m_buf + m_bufStart));
                m_bufStart += data.size() + m_tail.size();
                if (isBedMesh) {
                    emit sig_bedMesh(QString().fromStdString(data));
                }
            }
            if (m_bufStart >= m_bufEnd) {
                if (m_bufEnd >= m_bufSize) {
                    m_buf[m_bufSize - 1] = '\0';
                    qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << "Serial: too many invalid message";
                    printf("Serial: too many invalid message\n");
                }
                m_bufStart = 0;
                m_bufEnd = 0;
            }
            count++;
            if (count > 6000000) {
                printf("m_buf: \"%s\", m_bufsart (%i), m_bufend (%i)\n", m_buf + m_bufStart, m_bufStart, m_bufEnd);
                qDebug() << "../source/serial/Serial.cpp" << __FUNCTION__ << " error count > usleep = 500 * 1000";
                m_bufStart = 0;
                m_bufEnd = 0;
                return -1;
            }
            usleep(100);
        }
        tmp.append(data);
    } while (!QString().fromStdString(tmp).contains("ok"));

    data = tmp;
    {
        QString str = QString().fromStdString(data);
        if (str != "ok") {
            str.replace("ok", "").trimmed();
        }
        data = str.toStdString();
    }
    return data.size();
}
