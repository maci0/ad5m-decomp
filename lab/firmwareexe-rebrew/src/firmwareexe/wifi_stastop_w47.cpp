#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

#include <list>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>
#include <string>
#include <unistd.h>

static const char *__attribute__((used)) s_wifi_stastop_w47_rodata_anchor() {
    return __func__;
}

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
    std::string m_08;
    std::string m_0c;
    bool m_wifiStaRunning;
    bool m_wifiApRunning;
    bool m_dhcpTimeout;
    bool m_13;
    pthread_t m_wifiThread;
    int m_18;
    bool m_1c;
    QString m_20;
    QString m_24;
    QList<wifi_ap_t> m_savedList;
    QTimer *m_wifiTimer;
    QMutex m_mutex;
    std::list<wifi_ap_t> m_scanResult;
    QMutex m_3c;
    QMutex m_40;
    bool m_44;
    bool m_45;
    bool m_46;

    Wifi(const std::string &s1, const std::string &s2, QObject *parent = 0);
    ~Wifi();

    bool wifiStaStop();
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000d453c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiStaStopEv
bool WIFINAMESPACE::Wifi::wifiStaStop()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 327 << "WifiStaRunning=" << m_wifiStaRunning;
    if (m_wifiStaRunning) {
        if (m_wifiThread) {
            pthread_cancel(m_wifiThread);
            pthread_join(m_wifiThread, NULL);
            m_wifiThread = 0;
            qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread cancel";
        }
        system("killall wpa_supplicant");
        system("killall wpa_cli");
        system("killall udhcpc");
        sync();
        m_wifiStaRunning = false;
    }
    return true;
}
