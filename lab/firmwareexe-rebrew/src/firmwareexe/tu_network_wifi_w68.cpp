#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QRect>
#include <QtCore/QSize>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QBrush>
#include <QtGui/QColor>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QHeaderView>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPalette>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>
#include <unistd.h>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <list>
#include <string>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }
static const QString ICON_PATH = ":/res/icon/";

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum NetworkType {
    NetworkType_0 = 0
};

namespace WIFINAMESPACE {
class Wifi;
}

namespace ffsdk {
class Mutex {
public:
    uint8_t pad[0x18];
};
class MutexLocker {
public:
    explicit MutexLocker(Mutex *m);
    ~MutexLocker();
    Mutex *m_mutex;
};
}

class CameraFacade : public QObject {
public:
    CameraFacade();
    static ffsdk::Mutex s_mutex;
    static CameraFacade *s_inst;
    static CameraFacade *getInstance() {
        if (s_inst == 0) {
            ffsdk::MutexLocker locker(&s_mutex);
            if (s_inst == 0) {
                CameraFacade *n = new CameraFacade();
                CameraFacade *old = s_inst;
                s_inst = n;
                if (old != 0) {
                    delete old;
                }
            }
        }
        return s_inst;
    }
    void clearCameraStreamer();
private:
    uint8_t pad[0xa0 - sizeof(QObject)];
};

class Config {
public:
    int getWifiStationStatus();
    void setWifiStationStatus(bool);
    void setWifiHotspotStatus(bool);
    void setEthernetStatus(bool);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_14[0x1b0 - sizeof(QWidget)];
    WIFINAMESPACE::Wifi *m_wifi;  // +0x1b0
    QString getMainNetworkIp();
    void setNetworkType(NetworkType);
    void setMainNetworkIp(std::string);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
private:
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static ConfirmDialog *instConfirmDialog;
    explicit ConfirmDialog(Icon_Type icon, QString text, QString okText, QWidget *parent = 0);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    static SelectDialog *instSelectDialog;
    explicit SelectDialog(Icon_Type icon, QString text, QString yesText, QString noText, QWidget *parent = 0);
private:
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    Keyboard(bool, QString, QString, bool, bool, int, int, QString, QWidget *parent = 0);
private:
    uint8_t pad[0xc8 - sizeof(QDialog)];
};

namespace WIFINAMESPACE {
enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0,
    SIGNAL_LEVEL_3 = 3
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0,
    LOCK_FLAG_1 = 1
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0,
    KEY_MGMT_2 = 2
};

enum eap_method {
    EAP_METHOD_0 = 0
};

enum eap_phase_authentication {
    EAP_PHASE2_0 = 0
};

struct wifi_ap_t {
    std::string bssid;
    std::string ssid;
    std::string flags;
    int freq;
    int signal;
};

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
    WifiInfo(QString ssid, WifiLockFlag lock, WifiSignalLevel level, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    void setSSIDName(QString ssid);
    void setPassword(QString password);
    void setWifiMgmt(WI_FI_key_mgmt mgmt);
    void setConnect(QString connect);
    QString ssid() const;
};

class Wifi : public QObject {
public:
    bool startWifiPthread();
    void getScanResult(std::list<wifi_ap_t> &list);
    void removeSsid(QString ssid);
    void wifiStaStop();
    void wifiStaStart();
    void wifiConnect(WifiInfo &info);
    void wifiAutoConnect();
};
}

class Ui_NetworkWifi {
public:
    QWidget *heatWidget;
    QLabel *label_2;
    QTableWidget *tableWidget;
    QLabel *chooseTip;
    QLabel *showIp;
    QWidget *widgetPage;
    QToolButton *labelPage;
    QToolButton *up;
    QToolButton *down;
    QToolButton *switchWifi;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkWifi);

    void retranslateUi(QDialog *NetworkWifi) {
        NetworkWifi->setWindowTitle(QApplication::translate("NetworkWifi", "Dialog", 0, QApplication::UnicodeUTF8));
        label_2->setText(QApplication::translate("NetworkWifi", "No connect wifi", 0, QApplication::UnicodeUTF8));
        chooseTip->setText(QApplication::translate("NetworkWifi", "Select a network", 0, QApplication::UnicodeUTF8));
        showIp->setText(QApplication::translate("NetworkWifi", "Ip: 10.33.23.222", 0, QApplication::UnicodeUTF8));
        labelPage->setText(QApplication::translate("NetworkWifi", "1 / 1", 0, QApplication::UnicodeUTF8));
        up->setText(QString());
        down->setText(QString());
        switchWifi->setText(QString());
        label->setText(QString());
        title->setText(QApplication::translate("NetworkWifi", "WiFi", 0, QApplication::UnicodeUTF8));
    }
};

namespace Ui {
class NetworkWifi : public Ui_NetworkWifi {};
}

class NetworkWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) { return staticMetaObject.tr(s, c); }
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    explicit NetworkWifi(QWidget *parent = 0);
    virtual ~NetworkWifi();

    static NetworkWifi *instNetworkWifi;

    Ui::NetworkWifi *ui;                            // +0x14
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList18; // +0x18
    QList<WIFINAMESPACE::WifiInfo *> m_wifiInfoList1c; // +0x1c
    QTableWidgetItem *m_curItem;                    // +0x20
    int m_wifiStationStatusCache;                   // +0x24
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList;   // +0x28 (8B)
    uint8_t pad_30[0x34 - 0x30];
    QString m_receiveData;                          // +0x34
    QString m_ssid38;                               // +0x38
    WIFINAMESPACE::WifiInfo m_info;                 // +0x3c
    QTimer *m_wifiTimer;                            // +0x60
    WIFINAMESPACE::Wifi *m_wifi;                    // +0x64
    bool m_flag68;                                  // +0x68
    bool m_flag69;                                  // +0x69
    bool m_flag6a;                                  // +0x6a
    bool m_flag6b;                                  // +0x6b
    bool m_flag6c;                                  // +0x6c
    uint8_t pad_6d[0x70 - 0x6d];
    int m_curPage;                                  // +0x70
    int m_perPage;                                  // +0x74
    int m_wifiListSize;                             // +0x78
    int m_pageCount;                                // +0x7c
    WIFINAMESPACE::WifiInfo *m_otherWifiInfo;       // +0x80
    int m_connectState;                             // +0x84

    void sig_hideOneLableDialog();
    void closeOneLabelDialog();
    void openOneLabelDialog(QString text);
    void closeKeyboard();
    void enableSwitch();
    void changeUIForWIFIConnected(QString ssid);
    std::string trim(const std::string &str);
    std::string getPasswordBySSID(const std::string &filePath, const std::string &targetSSID);
    void startSearchWifi();
    void getWIFIList();
    void getShowList(int page);
    void showList();
    void itemClicked(QTableWidgetItem *item);
    void ensureConnectedWifiListed();
    void hideOneLableDialog();
    void closeMovieDialog();
    void changeUIForWIFIDisconnect();
    void on_up_pressed();
    void onAddOtherNetworkClicked();
    void receiveData(QString data);
    void getInitWIFIList();
    void changeUIForWIFIConnecting();
    void connectedEapWifi();
    void timerOut();
    void on_down_pressed();
    void getWifiScanResult(int ret);
    void handleReceiveData();
    void changeUIForWIFIConnectFailed(QString ssid);
    void on_switchWifi_clicked();
    void itemDoubleClicked(QTableWidgetItem *item);
    void itemDoClicked(QTableWidgetItem *item);
};

NetworkWifi *__attribute__((aligned(16))) NetworkWifi::instNetworkWifi = 0;

static std::string decodeSsid(const std::string &raw) {
    std::string s = raw;
    if (s.size() >= 2 && s[0] == '"' && s[s.size() - 1] == '"') {
        return s.substr(1, s.size() - 2);
    }
    if (!s.empty() && s.size() % 2 == 0) {
        bool allHex = true;
        for (size_t i = 0; i < s.size(); ++i) {
            if (!std::isxdigit(static_cast<unsigned char>(s[i]))) {
                allHex = false;
                break;
            }
        }
        if (allHex) {
            std::string decoded;
            decoded.reserve(s.size() / 2);
            for (size_t i = 0; i < s.size(); i += 2) {
                char c = static_cast<char>(std::strtol(s.substr(i, 2).c_str(), 0, 16));
                decoded.push_back(c);
            }
            return decoded;
        }
    }
    return s;
}

// ============================================================================
// CONTEXT-ONLY matched NetworkWifi methods in original VA order
// ============================================================================

// CONTEXT-ONLY 0x000dc678 _ZN11NetworkWifi19closeOneLabelDialogEv
void NetworkWifi::closeOneLabelDialog()
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        QWidget *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        w->hide();
    }
}

// CONTEXT-ONLY 0x000dc690 _ZN11NetworkWifi18openOneLabelDialogE7QString
void NetworkWifi::openOneLabelDialog(QString text)
{
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(text);
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(text, 0);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    update();
}

// CONTEXT-ONLY 0x000dc750 _ZN11NetworkWifi13closeKeyboardEv
void NetworkWifi::closeKeyboard()
{
    m_connectState = 0;
    ui->switchWifi->setEnabled(true);
}

// CONTEXT-ONLY 0x000dc760 _ZN11NetworkWifi12enableSwitchEv
void NetworkWifi::enableSwitch()
{
    ui->switchWifi->setEnabled(true);
}

// CONTEXT-ONLY 0x000dc76c _ZN11NetworkWifi24changeUIForWIFIConnectedE7QString
void NetworkWifi::changeUIForWIFIConnected(QString ssid)
{
    m_ssid38 = ssid;
    QTimer::singleShot(1000, this, "1showWifiList()");
}

// CONTEXT-ONLY 0x000dc78c _ZN11NetworkWifi4trimERKSs
std::string NetworkWifi::trim(const std::string &str)
{
    if (str.empty()) {
        return str;
    }
    std::string::const_iterator first = str.begin();
    while (first != str.end() && std::isspace(static_cast<unsigned char>(*first))) {
        ++first;
    }
    std::string::const_iterator last = str.end();
    while ((last - 1) - first > 0 && std::isspace(static_cast<unsigned char>(*(last - 1)))) {
        --last;
    }
    return std::string(first, last);
}

// CONTEXT-ONLY 0x000dc834 _ZN11NetworkWifi17getPasswordBySSIDERKSsS1_
std::string NetworkWifi::getPasswordBySSID(const std::string &filePath, const std::string &targetSSID) {
    std::ifstream file(filePath.c_str());
    if (!file.is_open()) {
        std::cerr << "\xe6\x97\xa0\xe6\xb3\x95\xe6\x89\x93\xe5\xbc\x80\xe9\x85\x8d\xe7\xbd\xae\xe6\x96\x87\xe4\xbb\xb6: " << filePath << std::endl;
        return "";
    }
    std::string line;
    std::string currentSSID;
    std::string currentPSK;
    bool inNetwork = false;
    while (std::getline(file, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        if (line.find("network={") == 0) {
            inNetwork = true;
            currentSSID.clear();
            currentPSK.clear();
        } else if (inNetwork) {
            if (line == "}") {
                if (currentSSID == targetSSID) {
                    return currentPSK;
                }
                inNetwork = false;
            } else {
                size_t pos = line.find('=');
                if (pos != std::string::npos) {
                    std::string key = trim(line.substr(0, pos));
                    std::string rawValue = trim(line.substr(pos + 1));
                    std::string value = rawValue;
                    if (!value.empty() && (value[0] == '"' || value[0] == '\'')) {
                        value = value.substr(1, value.size() - 2);
                    }
                    if (key == "ssid") {
                        currentSSID = decodeSsid(rawValue);
                    } else if (key == "psk") {
                        currentPSK = value;
                    }
                }
            }
        }
    }
    return "";
}

// ============================================================================
// TARGET 6: 0x000dd038 (1,532 B) _ZN11NetworkWifiC1EP7QWidget
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000dd038
// UNPROMOTED_SYMBOL: _ZN11NetworkWifiC1EP7QWidget
NetworkWifi::NetworkWifi(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::NetworkWifi)
{
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instNetworkWifi = this;
    move(250, 2);
    m_perPage = 6;
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->horizontalHeader()->setVisible(false);
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setIconSize(QSize(40, 40));
    ui->tableWidget->setShowGrid(false);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setFrameShape(QFrame::NoFrame);
    ui->tableWidget->setFocusPolicy(Qt::TabFocus);
    ui->tableWidget->setColumnWidth(0, 1);
    ui->tableWidget->setColumnWidth(1, 40);
    ui->tableWidget->setColumnWidth(2, 250);
    ui->tableWidget->setColumnWidth(3, 40);
    m_curPage = 0;
    m_wifiListSize = 0;
    m_wifi = MainWindow::instMainWindow->m_wifi;
    m_pageCount = 1;
    m_otherWifiInfo = new WIFINAMESPACE::WifiInfo(
        tr("add_other_network"),
        WIFINAMESPACE::LOCK_FLAG_0,
        WIFINAMESPACE::SIGNAL_LEVEL_0,
        WIFINAMESPACE::KEY_MGMT_0);
    m_curItem = 0;
    m_connectState = 0;
    m_flag6c = false;
    m_flag68 = false;
    m_flag69 = false;
    ui->chooseTip->setVisible(false);
    ui->showIp->setVisible(false);
    ui->label_2->setVisible(false);
    ui->widgetPage->setVisible(false);
    m_flag6a = false;
    m_flag6b = false;
    m_receiveData = "";
    m_wifiTimer = new QTimer(this);
    m_wifiTimer->setInterval(600);
    m_wifiTimer->setSingleShot(true);
    connect(m_wifiTimer, SIGNAL(timeout()), this, SLOT(timerOut()));
    connect(ui->tableWidget, SIGNAL(itemClicked(QTableWidgetItem*)), this, SLOT(itemDoClicked(QTableWidgetItem*)));
    connect(m_wifi, SIGNAL(emitScanFinished(int)), this, SLOT(getWifiScanResult(int)));
    connect(this, SIGNAL(sig_hideOneLableDialog()), this, SLOT(hideOneLableDialog()));
    int status = getConfigFile()->configFile()->getWifiStationStatus();
    if (status == 0) {
        m_wifiStationStatusCache = 1;
        if (WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
            WaitMovieDialog::instWaitMovieDialog = 0;
            delete w;
        }
        ui->label_2->setVisible(false);
        ui->tableWidget->clear();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->tableWidget->setVisible(false);
        ui->widgetPage->setVisible(false);
    } else {
        m_wifiStationStatusCache = 0;
        ui->label_2->setVisible(false);
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        QTimer::singleShot(1, this, SLOT(getInitWIFIList()));
    }
}

// CONTEXT-ONLY 0x000dd634 _ZN11NetworkWifi15startSearchWifiEv
void NetworkWifi::startSearchWifi() {
    if (m_flag69) {
        qDebug() << __FUNCTION__ << 153 << "scan in progress, ignore this trigger";
        return;
    }
    if (m_wifiStationStatusCache == 1) {
        qDebug() << __FUNCTION__ << 158 << "wifi switch off, skip scan";
        return;
    }
    m_flag69 = true;
    m_apList.clear();
    if (!m_wifi->startWifiPthread()) {
        qWarning() << __FUNCTION__ << 165 << "wifi scan pthread create failed, reset searching flag";
        m_flag69 = false;
    } else {
        qDebug() << __FUNCTION__ << 168 << "wifi scan pthread started";
    }
}

// ============================================================================
// TARGET 2: 0x000de260 (800 B) _ZN11NetworkWifi25ensureConnectedWifiListedEv
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000de260
// UNPROMOTED_SYMBOL: _ZN11NetworkWifi25ensureConnectedWifiListedEv
void NetworkWifi::ensureConnectedWifiListed() {
#line 344 "../source/UI/networkWifi.cpp"
    qDebug() << __FILE__ << __FUNCTION__ << __LINE__ << "connectedSSID:" << m_ssid38;
    if (m_ssid38.isEmpty()) {
        return;
    }

    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        if (m_wifiInfoList18.at(i) && m_wifiInfoList18.at(i)->ssid() == m_ssid38) {
            if (i > 0) {
                m_wifiInfoList18.move(i, 0);
            }
            return;
        }
    }

    WIFINAMESPACE::WifiInfo *info = new WIFINAMESPACE::WifiInfo(
        m_ssid38,
        WIFINAMESPACE::LOCK_FLAG_1,
        WIFINAMESPACE::SIGNAL_LEVEL_3,
        WIFINAMESPACE::KEY_MGMT_2);
    info->setConnect("connected");
    m_wifiInfoList18.insert(0, info);
}

// CONTEXT-ONLY 0x000df9fc _ZN11NetworkWifi18hideOneLableDialogEv
void NetworkWifi::hideOneLableDialog()
{
    NetworkWifi **instSlot = reinterpret_cast<NetworkWifi **>(reinterpret_cast<char *>(const_cast<QString *>(&ICON_PATH)) + 16);
    if (*instSlot == 0)
        return;
    if (m_wifiStationStatusCache == 1)
        return;
    showList();
    sleep(1);
    if (m_pageCount <= 1)
        ui->widgetPage->setVisible(false);
    else
        ui->widgetPage->setVisible(true);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete w;
    }
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY 0x000dfa5c _ZN11NetworkWifi16closeMovieDialogEv
void NetworkWifi::closeMovieDialog() {
    if (m_flag68 || MainWindow::instMainWindow->getMainNetworkIp().isEmpty()) {
        QTimer::singleShot(1000, this, SLOT(closeMovieDialog()));
        return;
    }
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "ssid=" << m_ssid38;
    m_flag6c = true;
    m_curItem = 0;
    ui->tableWidget->setEnabled(true);
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete w;
    }
    if (m_wifiInfoList18.isEmpty()) {
        qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << " wifiList=0";
        m_curPage = 0;
        return;
    }
    ensureConnectedWifiListed();
    bool matchedFirst = !m_ssid38.isEmpty() && m_wifiInfoList18.at(0) != 0 && m_wifiInfoList18.at(0)->ssid() == m_ssid38;
    for (int i = 0; i < m_wifiInfoList18.size(); i++) {
        WIFINAMESPACE::WifiInfo *info = m_wifiInfoList18.at(i);
        if (info != 0) {
            info->setConnect((i == 0 && matchedFirst) ? "connected" : "");
        }
    }
    m_flag6c = true;
    m_curItem = 0;
    m_curPage = 0;
    getShowList(0);
    showList();
}

// CONTEXT-ONLY 0x000dfdbc _ZN11NetworkWifi25changeUIForWIFIDisconnectEv
void NetworkWifi::changeUIForWIFIDisconnect() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_ssid38 = "";
    m_flag6c = true;
    m_curItem = 0;
    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        m_wifiInfoList18.at(i)->setConnect("");
    }
    if (ui->tableWidget->rowCount() > 0) {
        ui->tableWidget->setItem(0, 3, new QTableWidgetItem(" "));
    }
}

// CONTEXT-ONLY 0x000dffcc _ZN11NetworkWifi13on_up_pressedEv
void NetworkWifi::on_up_pressed() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    if (m_curPage > 0) {
        m_curPage--;
        getShowList(m_curPage);
        showList();
    }
}

// CONTEXT-ONLY 0x000e0170 _ZN11NetworkWifi24onAddOtherNetworkClickedEv
void NetworkWifi::onAddOtherNetworkClicked() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    if (Keyboard::instKeyboard == 0) {
        ui->switchWifi->setEnabled(false);
        m_connectState = 1;
        Keyboard::instKeyboard = new Keyboard(false, "", tr("SSID"), true, false, 0, 30, tr("Enter network name (SSID)"), 0);
        connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
        connect(Keyboard::instKeyboard, SIGNAL(backDialog()), this, SLOT(closeKeyboard()));
        Keyboard::instKeyboard->setVisible(true);
    }
}

// CONTEXT-ONLY 0x000e0454 _ZN11NetworkWifi11receiveDataE7QString
void NetworkWifi::receiveData(QString data) {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_receiveData = data;
    QTimer::singleShot(10, this, SLOT(handleReceiveData()));
    QTimer::singleShot(500, this, SLOT(enableSwitch()));
}

// CONTEXT-ONLY 0x000e0614 _ZN11NetworkWifi15getInitWIFIListEv
void NetworkWifi::getInitWIFIList() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    openOneLabelDialog(tr("Please wait..."));
    QTimer::singleShot(1000, this, SLOT(startSearchWifi()));
}

// CONTEXT-ONLY 0x000e07fc _ZN11NetworkWifi25changeUIForWIFIConnectingEv
void NetworkWifi::changeUIForWIFIConnecting() {
    qDebug() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    openOneLabelDialog(tr("Please wait..."));
    ui->tableWidget->setEnabled(false);
    update();
}

// CONTEXT-ONLY 0x000e09e4 _ZN11NetworkWifi16connectedEapWifiEv
void NetworkWifi::connectedEapWifi()
{
    changeUIForWIFIConnecting();
    QCoreApplication::processEvents();
    m_wifi->wifiStaStart();
    m_wifi->wifiConnect(m_info);
}

// CONTEXT-ONLY 0x000e1320 _ZN11NetworkWifi8timerOutEv
void NetworkWifi::timerOut() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_flag6a = false;
    m_wifiTimer->stop();
    if (m_flag6b) {
        m_flag6b = false;
        return;
    }
    itemClicked(m_curItem);
    m_curItem = 0;
}

// CONTEXT-ONLY 0x000e14d4 _ZN11NetworkWifi15on_down_pressedEv
void NetworkWifi::on_down_pressed() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    if (m_curPage < m_pageCount - 1) {
        m_curPage++;
        qDebug() << __FUNCTION__ << 579 << " [DEBUG] down -> page=" << m_curPage << " pageCount=" << m_pageCount;
        getShowList(m_curPage);
        showList();
    }
}

// ============================================================================
// TARGET 3: 0x000e180c (948 B) _ZN11NetworkWifiD2Ev
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000e180c
// UNPROMOTED_SYMBOL: _ZN11NetworkWifiD2Ev
NetworkWifi::~NetworkWifi() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "m_wifiList.size(): " << m_wifiInfoList18.size();
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *dlg = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete dlg;
    }
    for (int i = 0; i < m_wifiInfoList18.size(); ++i) {
        qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "i:" << i;
        if (m_wifiInfoList18.at(i)) {
            delete m_wifiInfoList18.at(i);
        }
    }
    if (m_otherWifiInfo) {
        delete m_otherWifiInfo;
        m_otherWifiInfo = 0;
    }
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "end";
    instNetworkWifi = 0;
    delete ui;
}

// ============================================================================
// TARGET 4: 0x000e1be4 (1,000 B) _ZN11NetworkWifi17getWifiScanResultEi
// ============================================================================
// ADDRESS: FIRMWAREEXE 0x000e1be4
// SYMBOL: _ZN11NetworkWifi17getWifiScanResultEi
void NetworkWifi::getWifiScanResult(int ret) {
    qDebug() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "scan wifi ret: " << ret;
    if (ret > 0) {
        m_apList.clear();
        m_wifi->getScanResult(m_apList);
        if (instNetworkWifi == 0) {
            m_flag69 = false;
            return;
        }
        if (m_wifiStationStatusCache == 1) {
            qDebug() << __FUNCTION__ << 191 << "wifi switch off, close dialog and reset flags";
            if (WaitMovieDialog::instWaitMovieDialog) {
                WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
                WaitMovieDialog::instWaitMovieDialog = 0;
                delete w;
            }
            m_flag68 = false;
            m_flag69 = false;
            return;
        }
        getWIFIList();
        getShowList(m_curPage);
    } else {
        if (instNetworkWifi == 0) {
            m_flag69 = false;
            return;
        }
        if (m_wifiStationStatusCache == 1) {
            qDebug() << __FUNCTION__ << 207 << "wifi switch off, close dialog and reset flags";
            if (WaitMovieDialog::instWaitMovieDialog) {
                WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
                WaitMovieDialog::instWaitMovieDialog = 0;
                delete w;
            }
            m_flag68 = false;
            m_flag69 = false;
            return;
        }
        m_apList.clear();
        m_wifiListSize = 0;
        m_curPage = 0;
        getShowList(0);
    }
    sig_hideOneLableDialog();
    m_flag68 = false;
    m_flag69 = false;
}

// CONTEXT-ONLY 0x000e1fcc _ZN11NetworkWifi17handleReceiveDataEv
void NetworkWifi::handleReceiveData() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    if (instNetworkWifi == 0) {
        return;
    }
    if (!m_receiveData.isNull() && !m_receiveData.isEmpty()) {
        if (m_connectState == 1) {
            QString trimmed = m_receiveData.trimmed();
            if (trimmed.isEmpty()) {
                m_connectState = 0;
                m_receiveData = "";
                return;
            }
            m_info = WIFINAMESPACE::WifiInfo();
            m_info.setSSIDName(trimmed);
            m_info.setWifiMgmt(WIFINAMESPACE::KEY_MGMT_2);
            m_connectState = 2;
            if (Keyboard::instKeyboard == 0) {
                ui->switchWifi->setEnabled(false);
                Keyboard::instKeyboard = new Keyboard(true, "", m_info.ssid(), true, false, 0, 30, tr("Enter password"), 0);
                connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
                connect(Keyboard::instKeyboard, SIGNAL(backDialog()), this, SLOT(closeKeyboard()));
                Keyboard::instKeyboard->setVisible(true);
            } else {
                m_connectState = 0;
            }
            m_receiveData = "";
            return;
        }
        if (m_connectState == 2) {
            m_connectState = 0;
            if (m_receiveData.size() < 8) {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Password is less than 8 characters"), ConfirmDialog::tr("Ok"), 0);
                ConfirmDialog::instConfirmDialog->setVisible(true);
                m_receiveData = "";
                return;
            }
            m_ssid38 = "";
            ui->tableWidget->setItem(0, 3, new QTableWidgetItem(" "));
            changeUIForWIFIConnecting();
            QCoreApplication::processEvents();
            m_info.setPassword(m_receiveData);
            m_wifi->wifiStaStart();
            m_wifi->wifiConnect(m_info);
            m_receiveData = "";
            return;
        }
        if (m_receiveData.size() < 8) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Password is less than 8 characters"), ConfirmDialog::tr("Ok"), 0);
            ConfirmDialog::instConfirmDialog->setVisible(true);
            m_receiveData = "";
            return;
        }
        m_ssid38 = "";
        ui->tableWidget->setItem(0, 3, new QTableWidgetItem(" "));
        changeUIForWIFIConnecting();
        QCoreApplication::processEvents();
        m_info.setPassword(m_receiveData);
        m_wifi->wifiStaStart();
        m_wifi->wifiConnect(m_info);
    }
    m_receiveData = "";
}

// CONTEXT-ONLY 0x000e26e4 _ZN11NetworkWifi28changeUIForWIFIConnectFailedE7QString
void NetworkWifi::changeUIForWIFIConnectFailed(QString ssid) {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "ssid=" << ssid;
    m_ssid38 = "";
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
        WaitMovieDialog::instWaitMovieDialog = 0;
        delete w;
    }
    ui->tableWidget->setEnabled(true);
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, ssid + tr("\nconnection failed"), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->setVisible(true);
}

// ============================================================================
// TARGET 5: 0x000e2a40 (1,490 B) _ZN11NetworkWifi21on_switchWifi_clickedEv
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000e2a40
// UNPROMOTED_SYMBOL: _ZN11NetworkWifi21on_switchWifi_clickedEv
void NetworkWifi::on_switchWifi_clicked() {
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__;
    m_wifiTimer->stop();
    MainWindow::instMainWindow->setMainNetworkIp("");
    system("ipaddr flush dev wlan0");
    CameraFacade::getInstance()->clearCameraStreamer();
    switch (m_wifiStationStatusCache) {
    case 0:
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        getConfigFile()->configFile()->setWifiStationStatus(false);
        m_wifiStationStatusCache = 1;
        ui->label_2->hide();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->tableWidget->clear();
        ui->tableWidget->hide();
        ui->widgetPage->hide();
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        m_wifi->wifiStaStop();
        if (WaitMovieDialog::instWaitMovieDialog) {
            WaitMovieDialog *w = WaitMovieDialog::instWaitMovieDialog;
            WaitMovieDialog::instWaitMovieDialog = 0;
            delete w;
        }
        m_flag68 = false;
        break;
    case 1:
        m_wifiStationStatusCache = 0;
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        getConfigFile()->configFile()->setWifiStationStatus(true);
        getConfigFile()->configFile()->setWifiHotspotStatus(false);
        getConfigFile()->configFile()->setEthernetStatus(false);
        ui->label_2->hide();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        ui->tableWidget->clear();
        ui->tableWidget->show();
        changeUIForWIFIConnecting();
        QCoreApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
        if (instNetworkWifi == 0) {
            return;
        }
        m_flag68 = true;
        m_wifi->wifiStaStart();
        m_wifi->wifiAutoConnect();
        ui->tableWidget->setEnabled(true);
        m_curPage = 0;
        QTimer::singleShot(1000, this, SLOT(startSearchWifi()));
        break;
    default:
        break;
    }
}

// CONTEXT-ONLY 0x000e3014 _ZN11NetworkWifi17itemDoubleClickedEP16QTableWidgetItem
void NetworkWifi::itemDoubleClicked(QTableWidgetItem *item) {
    if (item != 0 && item->row() >= 0 && item->row() < m_wifiInfoList1c.size() &&
        m_wifiInfoList1c.at(item->row()) == m_otherWifiInfo) {
        return;
    }
    qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << "row=" << item->row();
    QString ssid = m_wifiInfoList1c.at(item->row())->ssid();
    int idx = m_curPage * m_perPage + item->row();
    if (m_wifiInfoList18.at(idx) != 0) {
        delete m_wifiInfoList18.at(idx);
    }
    m_wifiInfoList18.removeAt(idx);
    m_wifi->removeSsid(ssid);
    m_curPage = 0;
    getShowList(0);
    showList();
    if (m_ssid38 == ssid) {
        m_ssid38 = "";
    }
    m_wifi->wifiStaStop();
}

// CONTEXT-ONLY 0x000e3470 _ZN11NetworkWifi13itemDoClickedEP16QTableWidgetItem
void NetworkWifi::itemDoClicked(QTableWidgetItem *item) {
    if (item != 0 && item->row() >= 0 && item->row() < m_wifiInfoList1c.size() &&
        m_wifiInfoList1c.at(item->row()) == m_otherWifiInfo) {
        onAddOtherNetworkClicked();
        return;
    }
    if (m_flag6a) {
        qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << 376;
        m_flag6a = false;
        m_flag6b = true;
        m_wifiTimer->stop();
        m_curItem = 0;
        qCritical() << "../source/UI/networkWifi.cpp" << __FUNCTION__ << m_ssid38 << " " << m_wifiInfoList1c.at(item->row())->ssid();
        if (m_ssid38 == m_wifiInfoList1c.at(item->row())->ssid()) {
            SelectDialog::instSelectDialog = new SelectDialog(Icon_Type_1, tr("Forget SSID") + "\n" + m_wifiInfoList1c.at(item->row())->ssid(), SelectDialog::tr("Yes"), SelectDialog::tr("No"), 0);
            m_flag6a = false;
            m_flag6b = false;
            if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
                itemDoubleClicked(item);
            }
        } else {
            m_flag6a = false;
            m_flag6b = false;
        }
    } else if (m_curItem == 0) {
        m_curItem = item;
        m_flag6c = false;
        m_flag6a = true;
        m_wifiTimer->start();
    }
}

// ============================================================================
// TARGET 1: 0x000e3acc (3,294 B) _ZN14Ui_NetworkWifi7setupUiEP7QDialog
// ============================================================================
// UNPROMOTED: FIRMWAREEXE 0x000e3acc
// UNPROMOTED_SYMBOL: _ZN14Ui_NetworkWifi7setupUiEP7QDialog
void Ui_NetworkWifi::setupUi(QDialog *NetworkWifi) {
    if (NetworkWifi->objectName().isEmpty())
        NetworkWifi->setObjectName(QString::fromUtf8("NetworkWifi"));
    NetworkWifi->resize(443, 353);
    NetworkWifi->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    heatWidget = new QWidget(NetworkWifi);
    heatWidget->setObjectName(QString::fromUtf8("heatWidget"));
    heatWidget->setGeometry(QRect(3, 3, 435, 353));
    heatWidget->setStyleSheet(QString::fromUtf8("background-color:#303030;\nborder:none;\nborder-radius:10px;"));
    label_2 = new QLabel(heatWidget);
    label_2->setObjectName(QString::fromUtf8("label_2"));
    label_2->setGeometry(QRect(50, 130, 351, 31));
    label_2->setStyleSheet(QString::fromUtf8("color:#8EA2BF;\nfont: 24px;"));
    label_2->setAlignment(Qt::AlignLeading | Qt::AlignLeft | Qt::AlignVCenter);
    tableWidget = new QTableWidget(heatWidget);
    tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
    tableWidget->setGeometry(QRect(10, 72, 331, 278));
    tableWidget->setStyleSheet(QString::fromUtf8("QTableWidget{\nfont: 24px;\nborder:0px;\ncolor:#FFFFFF;\n\tbackground-color: #303030;\n}\nQTableWidget::Item{\nborder:0px solid #000000;\nborder-bottom:0px solid #303030;\n}\nQTableWidget::item:selected{\ncolor:#3993FA;\nbackground:#303030;\n}\nQTableWidget::item:!selected{\ncolor:#FFFFFF;\nbackground:#303030;\n}"));
    tableWidget->setIconSize(QSize(0, 0));
    chooseTip = new QLabel(heatWidget);
    chooseTip->setObjectName(QString::fromUtf8("chooseTip"));
    chooseTip->setGeometry(QRect(30, 410, 221, 41));
    QPalette palette;
    QBrush brush(QColor(255, 255, 255, 255));
    brush.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::WindowText, brush);
    QBrush brush1(QColor(48, 48, 48, 255));
    brush1.setStyle(Qt::SolidPattern);
    palette.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette.setBrush(QPalette::Active, QPalette::Text, brush);
    palette.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    chooseTip->setPalette(palette);
    QFont font;
    font.setBold(false);
    font.setItalic(false);
    font.setWeight(50);
    chooseTip->setFont(font);
    chooseTip->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 24px;border:0px"));
    showIp = new QLabel(heatWidget);
    showIp->setObjectName(QString::fromUtf8("showIp"));
    showIp->setGeometry(QRect(30, 310, 221, 31));
    QPalette palette1;
    palette1.setBrush(QPalette::Active, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Text, brush);
    palette1.setBrush(QPalette::Active, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Active, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Active, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Text, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Inactive, QPalette::Window, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::WindowText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Button, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Text, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::ButtonText, brush);
    palette1.setBrush(QPalette::Disabled, QPalette::Base, brush1);
    palette1.setBrush(QPalette::Disabled, QPalette::Window, brush1);
    showIp->setPalette(palette1);
    showIp->setFont(font);
    showIp->setStyleSheet(QString::fromUtf8("color: #FFFFFF;\nfont: 24px;border:0px"));
    widgetPage = new QWidget(heatWidget);
    widgetPage->setObjectName(QString::fromUtf8("widgetPage"));
    widgetPage->setGeometry(QRect(330, 81, 91, 311));
    widgetPage->setStyleSheet(QString::fromUtf8("background-color: #303030;"));
    labelPage = new QToolButton(widgetPage);
    labelPage->setObjectName(QString::fromUtf8("labelPage"));
    labelPage->setGeometry(QRect(22, 110, 81, 51));
    labelPage->setStyleSheet(QString::fromUtf8("QToolButton{\nbackground-color: #303030;\nborder: 0px;\ncolor:#FFFFFF;\nfont:22px;\nfont-weight:bold;\n}\n"));
    labelPage->setIconSize(QSize(60, 60));
    labelPage->setCheckable(true);
    up = new QToolButton(widgetPage);
    up->setObjectName(QString::fromUtf8("up"));
    up->setGeometry(QRect(23, -3, 71, 101));
    up->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #303030;\n\tbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/previous_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/previous.png);\n}"));
    up->setIconSize(QSize(60, 60));
    up->setCheckable(false);
    down = new QToolButton(widgetPage);
    down->setObjectName(QString::fromUtf8("down"));
    down->setGeometry(QRect(23, 170, 71, 101));
    down->setStyleSheet(QString::fromUtf8("QToolButton{\nborder:0px;\nbackground-color: #303030;\n\tbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:pressed{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next_c.png);\n}\nQToolButton:released{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}\nQToolButton:disabled{\nborder:0px;\nbackground-color:#303030;\nbackground-image: url(:/res/icon/build/next_d.png);\n}\nQToolButton:enabled{\nborder:0px;\nbackground-color: #303030;\nbackground-image: url(:/res/icon/build/next.png);\n}"));
    down->setIconSize(QSize(60, 60));
    down->setCheckable(false);
    switchWifi = new QToolButton(heatWidget);
    switchWifi->setObjectName(QString::fromUtf8("switchWifi"));
    switchWifi->setGeometry(QRect(290, 0, 131, 64));
    switchWifi->setStyleSheet(QString::fromUtf8("border:0px;\nborder-radius:0px;"));
    QIcon icon;
    icon.addFile(QString::fromUtf8(":/res/icon/settings/network/on.png"), QSize(), QIcon::Normal, QIcon::Off);
    switchWifi->setIcon(icon);
    switchWifi->setIconSize(QSize(120, 64));
    label = new QLabel(heatWidget);
    label->setObjectName(QString::fromUtf8("label"));
    label->setGeometry(QRect(20, 70, 400, 2));
    label->setStyleSheet(QString::fromUtf8("background-color: #4B4B4B;"));
    title = new QPushButton(heatWidget);
    title->setObjectName(QString::fromUtf8("title"));
    title->setGeometry(QRect(20, 10, 261, 51));
    title->setStyleSheet(QString::fromUtf8("QPushButton{color:#FFFFFF;\nfont:20px;\nborder:none;\nbackground-color:#303030;\ntext-align:left;\n}\nQPushButton:focus{outline:none;}"));
    title->setIconSize(QSize(28, 28));
    label_2->raise();
    chooseTip->raise();
    showIp->raise();
    widgetPage->raise();
    tableWidget->raise();
    switchWifi->raise();
    label->raise();
    title->raise();

    retranslateUi(NetworkWifi);

    QMetaObject::connectSlotsByName(NetworkWifi);
}
