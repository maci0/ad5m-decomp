#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>

#include <list>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <unistd.h>

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc].
static const char *__attribute__((used)) s_wifi_ns_w12_rodata_anchor() {
    return __func__;
}

class QDebug {
    struct Stream {
        Stream(QtMsgType t) : ts(&buffer, QIODevice::WriteOnly), ref(1), type(t), space(true), message_output(true) {}
        QTextStream ts;
        QString buffer;
        int ref;
        QtMsgType type;
        bool space;
        bool message_output;
    } *stream;
public:
    inline QDebug(QtMsgType t) : stream(new Stream(t)) {}
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const char *t) { stream->ts << QString::fromAscii(t); return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }
QString strToUtf_8(const QString &str);

namespace WIFINAMESPACE {

struct wifi_ap_t {
    std::string ssid;
    int id;
    int quality;
    std::string s_1;
    std::string s_2;
};

class Wifi : public QObject {
    Q_OBJECT
public:
    std::string m_08;                  // +0x08
    std::string m_0c;                  // +0x0c
    bool m_wifiStaRunning;             // +0x10
    bool m_wifiApRunning;              // +0x11
    bool m_dhcpTimeout;                // +0x12
    bool m_13;                         // +0x13
    pthread_t m_wifiThread;            // +0x14
    int m_18;                          // +0x18
    bool m_1c;                         // +0x1c
    QString m_20;                      // +0x20
    QString m_24;                      // +0x24
    QList<wifi_ap_t> m_savedList;      // +0x28
    QTimer *m_wifiTimer;               // +0x2c
    QMutex m_mutex;                    // +0x30
    std::list<wifi_ap_t> m_scanResult; // +0x34
    QMutex m_3c;                       // +0x3c
    QMutex m_40;                       // +0x40
    bool m_44;                         // +0x44
    bool m_45;                         // +0x45
    bool m_46;                         // +0x46

    Wifi(const std::string &s1, const std::string &s2, QObject *parent = 0);
    ~Wifi();

    bool wifiApStop();
    bool wifiStaStop();
    int HotPointManager();
    QString getDisConnect();
    void removeSsid(QString ssid);
    void send_evt_wificonnecting(QString ssid);
    void send_evt_wificonnect_success(QString ssid);
    void send_evt_wificonnect_failed(QString ssid);
    void send_evt_delay_start();
    void send_evt_wifidisconnect(QString ssid);

public slots:
    void slt_dhcp_check();

signals:
    void evt_wificonnecting(QString ssid);
    void evt_wificonnect_success(QString ssid);
    void evt_wificonnect_failed(QString ssid);
    void evt_wifidisconnect(QString ssid);
    void evt_delay_start();
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000d6e68
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getDisConnectEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=0
QString WIFINAMESPACE::Wifi::getDisConnect()
{
    QString ssid;
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[CURRENT]", 0, 9) != std::string::npos) {
            ssid = QString::fromAscii(m_savedList.at(i).ssid.data(), m_savedList.at(i).ssid.size());
            break;
        }
    }
    HotPointManager();
    return ssid;
}

// ADDRESS: FIRMWAREEXE 0x000d628c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi20send_evt_delay_startEv
void WIFINAMESPACE::Wifi::send_evt_delay_start()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    emit evt_delay_start();
}

// ADDRESS: FIRMWAREEXE 0x000d3fe4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi14slt_dhcp_checkEv
void WIFINAMESPACE::Wifi::slt_dhcp_check()
{
    qDebug() << "../source/common/Wifi.cpp" << "slt_dhcp_check";
    m_dhcpTimeout = true;
    system("killall udhcpc");
    sync();
    m_wifiTimer->stop();
}

// ADDRESS: FIRMWAREEXE 0x000d5ea0
// SYMBOL: _ZN13WIFINAMESPACE4Wifi23send_evt_wificonnectingE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnecting(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
}

// ADDRESS: FIRMWAREEXE 0x000d6140
// SYMBOL: _ZN13WIFINAMESPACE4Wifi27send_evt_wificonnect_failedE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnect_failed(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    emit evt_wificonnect_failed(ssid);
}

// ADDRESS: FIRMWAREEXE 0x000d6394
// SYMBOL: _ZN13WIFINAMESPACE4Wifi23send_evt_wifidisconnectE7QString
void WIFINAMESPACE::Wifi::send_evt_wifidisconnect(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
    emit evt_wifidisconnect(ssid);
}

// ADDRESS: FIRMWAREEXE 0x000d5fcc
// SYMBOL: _ZN13WIFINAMESPACE4Wifi28send_evt_wificonnect_successE7QString
void WIFINAMESPACE::Wifi::send_evt_wificonnect_success(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << ssid;
    sleep(3);
    emit evt_wificonnect_success(ssid);
}

// UNPROMOTED: wifiApStop (0x000d4104/416) - mixed inline/out-of-line QDebug::operator<<
bool WIFINAMESPACE::Wifi::wifiApStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 239 << "WifiApRunning=" << m_wifiApRunning;
    if (m_wifiApRunning) {
        system("killall hostapd");
        system("killall udhcpd");
        system("ifconfig wlan0 down");
        sync();
        m_wifiApRunning = false;
    }
    return true;
}

// UNPROMOTED: wifiStaStop (0x000d453c/496) - mixed inline/out-of-line QDebug::operator<<
bool WIFINAMESPACE::Wifi::wifiStaStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 327 << "WifiStaRunning=" << m_wifiStaRunning;
    if (m_wifiStaRunning) {
        if (m_wifiThread) {
            pthread_cancel(m_wifiThread);
            pthread_join(m_wifiThread, NULL);
            m_wifiThread = 0;
        }
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread cancel";
        system("killall wpa_supplicant");
        system("killall wpa_cli");
        system("killall udhcpc");
        sync();
        m_wifiStaRunning = false;
    }
    return true;
}

// UNPROMOTED: removeSsid (0x000d9308/744) - out-of-line QDebug ctor/operator<< in full TU
void WIFINAMESPACE::Wifi::removeSsid(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after hotPointManager";
    for (int i = 0; i < m_savedList.size(); ++i) {
        QString cur = QString::fromAscii(m_savedList.at(i).ssid.data(), m_savedList.at(i).ssid.size());
        qDebug() << __FUNCTION__ << cur << " will remove: " << ssid << " utf8: " << strToUtf_8(cur);
        if (cur == ssid) {
            char cmd[128];
            snprintf(cmd, sizeof(cmd), "wpa_cli disable_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, sizeof(cmd), "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, sizeof(cmd), "wpa_cli save_config\n");
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
        }
    }
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after for";
}
