#include <QtCore/QList>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>

#include <fstream>
#include <list>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <unistd.h>

extern "C" {
typedef void CURL;
int curl_global_init(long flags);
CURL *curl_easy_init(void);
int curl_easy_setopt(CURL *curl, int option, ...);
int curl_easy_perform(CURL *curl);
void curl_easy_cleanup(CURL *curl);
}

// Prime .rodata .LANCHOR0+0 so __FUNCTION__ pools via ldr [pc],
// and 16B .bss pad so static bools sit at .bss+16/+17 matching Wifi.cpp.
static uint8_t s_wifi_ns_w4_bss_pad[16];
static const char *__attribute__((used)) s_wifi_ns_w4_rodata_anchor() {
    s_wifi_ns_w4_bss_pad[0] = 1;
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
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(const QString &t) { stream->ts << '\"' << t << '\"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

namespace WIFINAMESPACE {

size_t wifiCountryWriteCb(void *contents, size_t size, size_t nmemb, void *userp);
bool isCountryKeyLine(const std::string &line);
void *Wifi_Monite(void *arg);
void *pthreadScanWifi(void *arg);
void *pthreadWifiNoNetMonitor(void *arg);

enum WifiSignalLevel { SIGNAL_LEVEL_0 = 0 };
enum WifiLockFlag { LOCK_FLAG_0 = 0 };
enum eap_method { EAP_METHOD_0 = 0 };
enum eap_phase_authentication { EAP_PHASE2_0 = 0 };
enum WI_FI_key_mgmt { KEY_MGMT_0 = 0 };

class WifiInfo {
public:
    QString m_ssid;
    QString m_password;
    QString m_identity;
    eap_method m_eapMethod;
    eap_phase_authentication m_eapPhase2;
    WifiLockFlag m_locked;
    WifiSignalLevel m_signalLevel;
    WI_FI_key_mgmt m_wifiMgmt;
    QString m_connect;

    WifiInfo();
    WifiInfo(QString ssid, WifiLockFlag locked, WifiSignalLevel signal, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    QString ssid() const;
    QString password() const;
    QString identity() const;
    QString connect() const;
};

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
    bool wifiApConfig(std::string ssid, std::string psword);
    bool wifiStaStop();
    bool wifiApStart();
    bool startWifiPthread();
    int HotPointManager();
    QString getCurConnect();
    int wifiAutoConnect();
    static int exec_cmd_get_output(const std::string &cmd, std::string &output);
    static int ping_net_address(const std::string &addr);
    int setCountry(const std::string &country);
    int writeCountryToConfig(const std::string &country);
    std::string getCountry();
    bool wifiStaStart();
    std::string getUrlCountry();
    void startWifiNoNetMonitor();
    void doWifiNoNetMonitor();
    void removeOldSsid();
    int wpaScanResults(std::list<wifi_ap_t> &result);
    int scan();

public slots:
    void slt_dhcp_check();

signals:
    void evt_wificonnecting(QString ssid);
    void evt_wificonnect_success(QString ssid);
    void evt_wificonnect_failed(QString ssid);
    void evt_wifidisconnect(QString ssid);
    void evt_delay_start();
    void emitScanFinished(int count);
    void sigWifiNoNet(bool noNet);
};

} // namespace WIFINAMESPACE

// ADDRESS: FIRMWAREEXE 0x000d3c78
// SYMBOL: _ZN13WIFINAMESPACE4WifiD2Ev
WIFINAMESPACE::Wifi::~Wifi()
{
}

// ADDRESS: FIRMWAREEXE 0x000d3d9c
// SYMBOL: _ZN13WIFINAMESPACE4WifiC2ERKSsS2_P7QObject
WIFINAMESPACE::Wifi::Wifi(const std::string &s1, const std::string &s2, QObject *parent)
    : QObject(parent),
      m_08(s1),
      m_0c(s2),
      m_wifiStaRunning(false),
      m_wifiApRunning(false),
      m_dhcpTimeout(true),
      m_13(true),
      m_18(-1),
      m_1c(false)
{
    m_44 = false;
    m_46 = false;
    m_wifiThread = 0;
    m_45 = true;
    m_scanResult.clear();
    m_wifiTimer = new QTimer(0);
    m_wifiTimer->setInterval(30000);
    connect(m_wifiTimer, SIGNAL(timeout()), this, SLOT(slt_dhcp_check()));
    connect(this, SIGNAL(evt_delay_start()), m_wifiTimer, SLOT(start()), Qt::QueuedConnection);
}

// ADDRESS: FIRMWAREEXE 0x000d42a4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi12wifiApConfigESsSs
bool WIFINAMESPACE::Wifi::wifiApConfig(std::string ssid, std::string psword)
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "ssid:" << QString::fromStdString(ssid);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "psword:" << QString::fromStdString(psword);
    system("sed -i '/ssid=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_passphrase=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_key_mgmt=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wpa_pairwise=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wep_key0=/d'  /etc/rtl_hostapd_2G.conf");
    system("sed -i '/wep_default_key=/d'  /etc/rtl_hostapd_2G.conf");
    sync();
    system("echo -e '\n' >> /etc/rtl_hostapd_2G.conf");
    sync();
    char cmd[128];
    memset(cmd, 0, sizeof(cmd));
    sprintf(cmd, "echo ssid=%s >> /etc/rtl_hostapd_2G.conf", ssid.c_str());
    system(cmd);
    sync();
    memset(cmd, 0, sizeof(cmd));
    if (psword != "" && psword.size() >= 8) {
        sprintf(cmd, "echo wpa_passphrase='%s' >> /etc/rtl_hostapd_2G.conf", psword.c_str());
        system(cmd);
        system("echo  wpa=2 >> /etc/rtl_hostapd_2G.conf");
        system("echo  wpa_key_mgmt=WPA-PSK >> /etc/rtl_hostapd_2G.conf");
        system("echo  wpa_pairwise=CCMP >> /etc/rtl_hostapd_2G.conf");
        sync();
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000d472c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi11wifiApStartEv
bool WIFINAMESPACE::Wifi::wifiApStart()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 211 << "WifiApRunning=" << m_wifiApRunning;
    if (!m_wifiApRunning) {
        if (m_wifiStaRunning) {
            wifiStaStop();
        }
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 219;
        system("ifconfig wlan0 down");
        system("ifconfig wlan0 up");
        system("sleep 2");
        system("ifconfig wlan0 192.168.0.240");
        system("mkdir -p /var/lib/misc/");
        system("touch /var/lib/misc/udhcpd.leases");
        system("udhcpd -I 192.168.0.240");
        system("grep -q '^country_code=' /etc/rtl_hostapd_2G.conf || echo 'country_code=CN' >> /etc/rtl_hostapd_2G.conf");
        system("hostapd -B /etc/rtl_hostapd_2G.conf");
        system("sleep 1");
        sync();
        m_wifiApRunning = true;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000d4914
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16startWifiPthreadEv
bool WIFINAMESPACE::Wifi::startWifiPthread()
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    int ret = pthread_create(&tid, &attr, pthreadScanWifi, this);
    if (ret != 0) {
        qCritical() << "../source/common/Wifi.cpp" << __FUNCTION__ << "create pthread error";
        return false;
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
    pthread_detach(tid);
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000d6f04
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getCurConnectEv
QString WIFINAMESPACE::Wifi::getCurConnect()
{
    HotPointManager();
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[CURRENT]") != std::string::npos) {
            qDebug() << __FUNCTION__ << QString::fromStdString(m_savedList.at(i).ssid);
            return QString::fromStdString(m_savedList.at(i).ssid);
        }
    }
    return "";
}

// ADDRESS: FIRMWAREEXE 0x000d7060
// SYMBOL: _ZN13WIFINAMESPACE4Wifi15wifiAutoConnectEv
int WIFINAMESPACE::Wifi::wifiAutoConnect()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 930;
    if (!m_wifiStaRunning) {
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 932 << "-1";
        return -1;
    }
    HotPointManager();
    if (!m_24.isEmpty()) {
        for (int i = 0; i < m_savedList.size(); ++i) {
            if (QString::fromStdString(m_savedList.at(i).ssid) == m_24) {
                char cmd[128];
                snprintf(cmd, sizeof(cmd), "wpa_cli -i wlan0 select_network %d", m_savedList.at(i).id);
                system(cmd);
                snprintf(cmd, sizeof(cmd), "wpa_cli -i wlan0 save_config");
                system(cmd);
                break;
            }
        }
    }
    sync();
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000d736c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi16ping_net_addressERKSs
int WIFINAMESPACE::Wifi::ping_net_address(const std::string &addr)
{
    if (addr.empty()) {
        return -1;
    }
    char cmd[192];
    snprintf(cmd, sizeof(cmd), "/bin/ping -c 2 -W 1 %s | grep packets", addr.c_str());
    std::string output;
    if (exec_cmd_get_output(cmd, output) != 0) {
        return -1;
    }
    if (output.find("0%") != std::string::npos && output.find("100%") == std::string::npos) {
        return 0;
    }
    return -1;
}

// ADDRESS: FIRMWAREEXE 0x000d74a8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi10setCountryERKSs
int WIFINAMESPACE::Wifi::setCountry(const std::string &country)
{
    if (country.size() != 2 || country[0] < 'A' || country[0] > 'Z' || country[1] < 'A' || country[1] > 'Z') {
        qDebug() << __FUNCTION__ << 996 << "invalid country code:" << QString::fromStdString(country);
        return -1;
    }
    char cmd[128];
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s set country %s", m_0c.c_str(), country.c_str());
    qDebug() << __FUNCTION__ << 1002 << "cmd:" << cmd;
    int ret = system(cmd);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 1006 << "set country failed, ret:" << ret;
        return -1;
    }
    snprintf(cmd, sizeof(cmd), "wpa_cli -i %s save_config", m_0c.c_str());
    ret = system(cmd);
    if (ret != 0) {
        qDebug() << __FUNCTION__ << 1014 << "save_config failed, ret:" << ret;
        return -1;
    }
    sync();
    qDebug() << __FUNCTION__ << 1018 << "set country:" << QString::fromStdString(country);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000d77b4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi20writeCountryToConfigERKSs
int WIFINAMESPACE::Wifi::writeCountryToConfig(const std::string &country)
{
    if (country.size() != 2 || country[0] < 'A' || country[0] > 'Z' || country[1] < 'A' || country[1] > 'Z') {
        qDebug() << __FUNCTION__ << 1044 << "invalid country code:" << QString::fromStdString(country);
        return -1;
    }
    std::string confPath = "/etc/wpa_supplicant.conf";
    std::string content;
    bool found = false;
    {
        std::ifstream ifs(confPath);
        if (ifs.is_open()) {
            std::string line;
            while (std::getline(ifs, line)) {
                if (!line.empty() && line.back() == '\r') {
                    line.pop_back();
                }
                if (isCountryKeyLine(line)) {
                    content += "country=" + country + "\n";
                    found = true;
                } else {
                    content += line + "\n";
                }
            }
        }
    }
    if (!found) {
        if (!content.empty() && content.back() != '\n') {
            content += "\n";
        }
        content += "country=" + country + "\n";
    }
    std::ofstream ofs(confPath, std::ios::out | std::ios::trunc);
    if (!ofs.is_open()) {
        qDebug() << __FUNCTION__ << 1081 << "open conf failed:" << QString::fromStdString(confPath);
        return -1;
    }
    ofs << content;
    ofs.close();
    sync();
    qDebug() << __FUNCTION__ << 1087 << "write country to conf:" << QString::fromStdString(country);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x000d81c4
// SYMBOL: _ZN13WIFINAMESPACE4Wifi12wifiStaStartEv
bool WIFINAMESPACE::Wifi::wifiStaStart()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 286 << "WifiStaRunning=" << m_wifiStaRunning;
    if (!m_wifiStaRunning) {
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << 290;
        if (m_wifiApRunning) {
            wifiApStop();
        }
        system("ipaddr flush dev eth0");
        system("ifconfig wlan0 down");
        system("killall wpa_supplicant");
        system("killall udhcpc");
        system("ifconfig wlan0 up");
        system("wpa_supplicant -d -Dnl80211 -iwlan0 -c/etc/wpa_supplicant.conf -B");
        sync();
        sleep(1);
        if (getCountry().empty()) {
            setCountry("CN");
        }
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_setstacksize(&attr, 0x400000);
        int ret = pthread_create(&m_wifiThread, &attr, Wifi_Monite, this);
        if (ret != 0) {
            qCritical() << "../source/common/Wifi.cpp" << __FUNCTION__ << "create pthread error";
            pthread_attr_destroy(&attr);
            return false;
        }
        size_t stacksize;
        pthread_attr_getstacksize(&attr, &stacksize);
        pthread_attr_destroy(&attr);
        qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__ << "pthread size: " << stacksize;
        pthread_detach(m_wifiThread);
        m_wifiStaRunning = true;
    }
    return true;
}

// ADDRESS: FIRMWAREEXE 0x000d855c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13getUrlCountryEv
std::string WIFINAMESPACE::Wifi::getUrlCountry()
{
    static bool curlInit = false;
    if (!curlInit) {
        curl_global_init(3);
        curlInit = true;
    }
    CURL *curl = curl_easy_init();
    if (!curl) {
        qDebug() << __FUNCTION__ << 1168 << "curl_easy_init failed";
        return "";
    }
    std::string response;
    curl_easy_setopt(curl, 10002, "https://ipinfo.io/country");
    curl_easy_setopt(curl, 13, 5L);
    curl_easy_setopt(curl, 78, 3L);
    curl_easy_setopt(curl, 64, 0L);
    curl_easy_setopt(curl, 81, 0L);
    curl_easy_setopt(curl, 20011, wifiCountryWriteCb);
    curl_easy_setopt(curl, 10001, &response);
    int res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    if (res != 0) {
        qDebug() << __FUNCTION__ << 1184 << "request ipinfo failed, res:" << res;
        return "";
    }
    while (!response.empty() && (response.back() == '\n' || response.back() == '\r' || response.back() == ' ')) {
        response.pop_back();
    }
    if (response.size() == 2 && response[0] >= 'A' && response[0] <= 'Z' && response[1] >= 'A' && response[1] <= 'Z') {
        qDebug() << __FUNCTION__ << 1197 << "detected country:" << QString::fromStdString(response);
        return response;
    }
    qDebug() << __FUNCTION__ << 1201 << "invalid country:" << QString::fromStdString(response);
    return "";
}

// ADDRESS: FIRMWAREEXE 0x000d8908
// SYMBOL: _ZN13WIFINAMESPACE4Wifi21startWifiNoNetMonitorEv
void WIFINAMESPACE::Wifi::startWifiNoNetMonitor()
{
    QMutexLocker locker(&m_40);
    if (m_44) {
        return;
    }
    pthread_t tid = 0;
    int ret = pthread_create(&tid, NULL, pthreadWifiNoNetMonitor, this);
    if (ret != 0) {
        qCritical() << __FUNCTION__ << 1253 << "create wifi no-net monitor pthread error, ret:" << ret;
        return;
    }
    m_44 = true;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x000d8acc
// SYMBOL: _ZN13WIFINAMESPACE4Wifi18doWifiNoNetMonitorEv
void WIFINAMESPACE::Wifi::doWifiNoNetMonitor()
{
    qDebug() << __FUNCTION__ << 1269 << "enter";
    while (true) {
        pthread_testcancel();
        if (!m_wifiStaRunning) {
            sleep(10);
            continue;
        }
        QString ssid = getCurConnect();
        if (ssid.isEmpty()) {
            sleep(10);
            continue;
        }
        bool netOk = (ping_net_address("8.8.8.8") == 0);
        qDebug() << __FUNCTION__ << 1289 << "ssid:" << ssid << " netOk:" << netOk;
        if (m_45 || m_46 != netOk) {
            m_46 = netOk;
            m_45 = false;
            emit sigWifiNoNet(!netOk);
        }
        static bool countryChecked = false;
        if (netOk && !countryChecked) {
            std::string current = getCountry();
            std::string urlCountry = getUrlCountry();
            qDebug() << __FUNCTION__ << 1302 << "current:" << QString::fromStdString(current) << " urlCountry:" << QString::fromStdString(urlCountry);
            if (urlCountry.empty()) {
                qDebug() << __FUNCTION__ << 1307 << "get url country empty, retry next time";
            } else if (current != urlCountry) {
                int ret = setCountry(urlCountry);
                qDebug() << __FUNCTION__ << 1310 << "setCountry ret:" << ret;
                if (ret == 0) {
                    countryChecked = true;
                } else {
                    qDebug() << __FUNCTION__ << 1314 << "set country failed, retry next time";
                }
            } else {
                qDebug() << __FUNCTION__ << 1317 << "country same, no need set";
                countryChecked = true;
            }
        }
        sleep(10);
    }
}

// ADDRESS: FIRMWAREEXE 0x000d91a8
// SYMBOL: _ZN13WIFINAMESPACE4Wifi13removeOldSsidEv
void WIFINAMESPACE::Wifi::removeOldSsid()
{
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    HotPointManager();
    for (int i = 0; i < m_savedList.size(); ++i) {
        if (m_savedList.at(i).s_2.find("[DISABLED]") != std::string::npos) {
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
}

// ADDRESS: FIRMWAREEXE 0x000db41c
// SYMBOL: _ZN13WIFINAMESPACE4Wifi4scanEv
int WIFINAMESPACE::Wifi::scan()
{
    QMutexLocker locker(&m_mutex);
    qDebug() << "../source/common/Wifi.cpp" << __FUNCTION__;
    m_scanResult.clear();
    std::string pidOut;
    if (exec_cmd_get_output("pidof wpa_supplicant", pidOut) != 0 || pidOut.empty()) {
        system("killall wpa_supplicant 2>/dev/null");
        system("wpa_supplicant -B -Dnl80211 -iwlan0 -c/etc/wpa_supplicant.conf");
        sleep(1);
        qDebug() << __FUNCTION__ << 511 << "wpa_supplicant started";
    }
    if (wpaScanResults(m_scanResult) != 0) {
        qCritical() << __FUNCTION__ << 515 << "wpa scan failed";
        emit emitScanFinished(-1);
        return -1;
    }
    emit emitScanFinished(m_scanResult.size());
    return 0;
}
