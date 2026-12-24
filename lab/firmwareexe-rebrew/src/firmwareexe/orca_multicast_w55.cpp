#include <stdint.h>
#include <pthread.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QString>

namespace ffsdk {
class Mutex {
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
    pthread_mutex_t m_mutex;
};
} // namespace ffsdk

class OrcaMulticast {
public:
    enum ConnectStatus {};

    std::string m_printerName;    // +0x00
    std::string m_sn;             // +0x04
    std::string s2;               // +0x08
    std::string s3;               // +0x0c
    uint16_t m_port;              // +0x10
    uint16_t m_mcport;            // +0x12
    uint16_t m_bcport;            // +0x14
    uint16_t m_httpPort;          // +0x16
    uint16_t m_vid;               // +0x18
    uint16_t m_pid;               // +0x1a
    uint16_t m_magic;             // +0x1c
    uint16_t m_u16_1e;            // +0x1e
    uint8_t m_connectMode;        // +0x20
    uint8_t m_bindStatus;         // +0x21
    bool m_flag22;                // +0x22
    uint8_t m_pad_23;             // +0x23
    mutable ffsdk::Mutex m_mutex; // +0x24 (0x18 -> +0x3c)
    pthread_t m_tid;              // +0x3c
    int m_fd1;                    // +0x40
    int m_fd2;                    // +0x44
    int m_fd3;                    // +0x48
    int m_fd4;                    // +0x4c
    ConnectStatus m_status;       // +0x50

    OrcaMulticast(const std::string &printerName,
                  unsigned short vid,
                  unsigned short pid,
                  unsigned short port,
                  unsigned short mcport,
                  unsigned short bcport,
                  unsigned short magic,
                  unsigned char connectMode,
                  unsigned short httpPort,
                  unsigned char bindStatus,
                  const std::string &sn);
};

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00210d9c
// SYMBOL: _ZN13OrcaMulticastC1ERKSstttttththS1_
OrcaMulticast::OrcaMulticast(const std::string &printerName,
                             unsigned short vid,
                             unsigned short pid,
                             unsigned short port,
                             unsigned short mcport,
                             unsigned short bcport,
                             unsigned short magic,
                             unsigned char connectMode,
                             unsigned short httpPort,
                             unsigned char bindStatus,
                             const std::string &sn)
    : m_printerName(printerName),
      m_sn(sn),
      m_port(port),
      m_mcport(mcport),
      m_bcport(bcport),
      m_httpPort(httpPort),
      m_vid(vid),
      m_pid(pid),
      m_magic(magic),
      m_u16_1e(magic),
      m_connectMode(connectMode),
      m_bindStatus(bindStatus),
      m_flag22(true),
      m_tid(0),
      m_fd1(0),
      m_fd2(0),
      m_fd3(0),
      m_fd4(0),
      m_status((ConnectStatus)0)
{
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "sn: " << QString().fromStdString(m_sn);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "pname: " << QString().fromStdString(m_printerName);
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_port: " << m_port;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_mcport: " << m_mcport;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_bcport: " << m_bcport;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_magic: " << m_magic;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_connectMode: " << m_connectMode;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_bindStatus: " << m_bindStatus;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_vid: " << m_vid;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_pid: " << m_pid;
    qDebug() << "../source/httplib/orcaMulticast.cpp" << __func__ << "m_httpPort: " << m_httpPort;
}
