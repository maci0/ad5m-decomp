#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <list>
#include <pthread.h>
#include <sstream>
#include <stdint.h>
#include <string>
#include <unistd.h>

extern QString strToUtf_8(const QString &str);

static const char *__attribute__((used)) s_rodata_anchor_wifi() {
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

static bool __attribute__((noinline)) isCountryKeyLine(const std::string &line)
{
    return line.find("country=") == 0;
}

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

    void HotPointManager();
    int exec_cmd_get_output(const std::string &cmd, std::string &output);

    bool wifiApStop();
    int removeSsid(QString ssid);
    std::string getConfigCountry();
    std::string getCountry();
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000d4104
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10wifiApStopEv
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

// UNPROMOTED: FIRMWAREEXE 0x000d9308
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi10removeSsidE7QString
int WIFINAMESPACE::Wifi::removeSsid(QString ssid)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after hotPointManager";
    for (int i = 0; i < m_savedList.size(); ++i) {
        QString cur = QString::fromStdString(m_savedList.at(i).ssid);
        qDebug() << __FUNCTION__ << cur << " will remove: " << ssid << " utf8: " << strToUtf_8(cur);
        if (cur == ssid) {
            char cmd[128];
            snprintf(cmd, 128, "wpa_cli disable_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            snprintf(cmd, 128, "wpa_cli remove_network %d", m_savedList.at(i).id);
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            strcpy(cmd, "wpa_cli save_config\n");
            qDebug("cmd = %s\n", cmd);
            system(cmd);
            sync();
            break;
        }
    }
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "after for";
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x000d393c
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi16getConfigCountryEv
std::string WIFINAMESPACE::Wifi::getConfigCountry()
{
    std::ifstream ifs("/etc/wpa_supplicant.conf");
    if (!ifs.is_open()) {
        return "";
    }
    std::string line;
    while (std::getline(ifs, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1, 1);
        }
        if (isCountryKeyLine(line)) {
            size_t pos = line.find("country=");
            std::string val = line.substr(pos + 8);
            while (!val.empty() && (val[val.size() - 1] == ' ' || val[val.size() - 1] == '\t')) {
                val.erase(val.size() - 1, 1);
            }
            return val;
        }
    }
    return "";
}

// UNPROMOTED: FIRMWAREEXE 0x000d7e78
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi10getCountryEv
std::string WIFINAMESPACE::Wifi::getCountry()
{
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s get country", m_0c.c_str());
    std::string output;
    if (exec_cmd_get_output(cmd, output) != 0) {
        return "";
    }
    std::istringstream iss(output);
    std::string line;
    std::getline(iss, line);
    while (!line.empty() && (line[line.size() - 1] == '\n' || line[line.size() - 1] == '\r')) {
        line.erase(line.size() - 1, 1);
    }
    if (line.empty() || line == "FAIL") {
        return "";
    }
    qDebug() << __FUNCTION__ << 1140 << "country:" << QString::fromStdString(line);
    return line;
}
