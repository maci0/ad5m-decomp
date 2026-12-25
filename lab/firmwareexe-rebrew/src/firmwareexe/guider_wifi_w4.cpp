#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QApplication>
#include <QtGui/QDialog>
#include <QtGui/QHeaderView>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QTableWidget>
#include <QtGui/QTableWidgetItem>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <cstdlib>
static QString ICON_PATH;
#include <iostream>
#include <list>
#include <pthread.h>
#include <stdint.h>
#include <string>

#define GUIDER_WIFI_FILE "../source/guider/guiderWifi.cpp"

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2
};

enum NetworkType {
    NetworkType_0 = 0
};

class Ui_GuiderWifi {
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
    QLabel *network_wifi_icon;
    QToolButton *network_wifi;
    QLabel *title_2;
    QPushButton *drop;
    QToolButton *switchWifi;

    void setupUi(QDialog *GuiderWifi);
};

namespace Ui {
class GuiderWifi : public Ui_GuiderWifi {};
}

namespace WIFINAMESPACE {

enum WifiSignalLevel {
    SIGNAL_LEVEL_0 = 0
};

enum WifiLockFlag {
    LOCK_FLAG_0 = 0
};

enum eap_method {
    EAP_METHOD_0 = 0
};

enum eap_phase_authentication {
    EAP_PHASE2_0 = 0
};

enum WI_FI_key_mgmt {
    KEY_MGMT_0 = 0
};

struct wifi_ap_t {
    std::string ssid;
    std::string s1;
    int signalLevel;
    std::string auth;
    std::string s2;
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
    WifiInfo(QString ssid, WifiLockFlag locked, WifiSignalLevel level, WI_FI_key_mgmt mgmt);
    ~WifiInfo();
    WifiInfo &operator=(const WifiInfo &other);
    void setPassword(QString password);
    void setConnect(QString connect);
    QString ssid() const;
    QString connect() const;
    WifiLockFlag locked() const;
    WifiSignalLevel signalLevel() const;
    WI_FI_key_mgmt wifiMgmt() const;
};

class Wifi : public QObject {
public:
    void wifiStaStart();
    void wifiStaStop();
    void wifiAutoConnect();
    void wifiConnect(WifiInfo &info);
    void removeSsid(QString ssid);
    QString getCurConnect();
};

} // namespace WIFINAMESPACE

class Config {
public:
    void setWifiStationStatus(bool status);
    void setWifiHotspotStatus(bool status);
    void setEthernetStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class ConfirmDialog : public QDialog {
public:
    void *ui;
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1b0 - sizeof(QWidget)];
    WIFINAMESPACE::Wifi *m_wifi; // +0x1b0

    QString getMainNetworkIp();
    void setMainNetworkIp(std::string ip);
    void setNetworkType(NetworkType type);
};

class SelectDialog : public QDialog {
public:
    void *ui;
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }
    SelectDialog(Icon_Type type, QString text, QString yesText, QString noText, QWidget *parent = 0);
};

class Keyboard : public QDialog {
public:
    static Keyboard *instKeyboard;
    uint8_t pad[0xc8 - sizeof(QDialog)];
    Keyboard(bool a, QString b, QString c, bool d, bool e, int f, int g, QString h, QWidget *parent = 0);
};

class GuiderQrencode : public QDialog {
public:
    void *ui;
    static GuiderQrencode *instGuiderQrencode;
    GuiderQrencode(QWidget *parent = 0);
};

class GuiderWifi : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    virtual const QMetaObject *metaObject() const;
    virtual void *qt_metacast(const char *);
    virtual int qt_metacall(QMetaObject::Call, int, void **);
    explicit GuiderWifi(QWidget *parent = 0);
    virtual ~GuiderWifi();

    static GuiderWifi *instGuiderWifi;

    Ui::GuiderWifi *ui;                          // +0x14
    QList<WIFINAMESPACE::WifiInfo *> m_wifiList; // +0x18
    QList<WIFINAMESPACE::WifiInfo *> m_showList; // +0x1c
    QTableWidgetItem *m_curItem;                 // +0x20
    int m_wifiStationStatus;                     // +0x24
    std::list<WIFINAMESPACE::wifi_ap_t> m_apList;// +0x28
    pthread_t m_thread;                          // +0x30
    QString m_str34;                             // +0x34
    QString m_str38;                             // +0x38
    WIFINAMESPACE::WifiInfo m_info;              // +0x3c
    QTimer *m_timer;                             // +0x60
    WIFINAMESPACE::Wifi *m_wifi;                 // +0x64
    bool m_flag68;                               // +0x68
    bool m_flag69;                               // +0x69
    bool m_flag6a;                               // +0x6a
    bool m_flag6b;                               // +0x6b
    int m_curPage;                               // +0x6c
    int m_perPage;                               // +0x70
    int m_wifiListSize;                          // +0x74
    bool m_flag78;                               // +0x78

    static inline QString tr(const char *s, const char *c = 0)
    {
        return staticMetaObject.tr(s, c);
    }

    void openOneLabelDialog(QString text);
    void slot_connected();
    void receiveData(QString data);
    void getInitWIFIList();
    void changeUIForWIFIConnecting();
    void handleReceiveData();
    void changeUIForWIFIConnectFailed(QString ssid);
    void on_switchWifi_clicked();
    void itemDoubleClicked(QTableWidgetItem *item);
    void itemDoClicked(QTableWidgetItem *item);
    void on_up_pressed();
    void on_down_pressed();
    void closeMovieDialog();
    void timerOut();
    void getShowList(int page);
    void startSearchWifi();
    void getWIFIList();
    void showList();
    void itemClicked(QTableWidgetItem *item);
};

extern void *pthreadGuiderScanWifi(void *arg);

// Match original TU .bss layout: ICON_PATH (+0x00), std::__ioinit (+0x04),
// mqtt::VERSION_STR (+0x08), mqtt::COPYRIGHT (+0x0c), instGuiderWifi (+0x10).
namespace mqtt {
static std::string VERSION_STR;
static std::string COPYRIGHT;
}
GuiderWifi *GuiderWifi::instGuiderWifi = 0;

// Unanchored companion (822 B at 0x00237848; GCC outlines QString::free here)
void GuiderWifi::slot_connected()
{
    if (!m_flag78) {
        return;
    }
    m_flag78 = false;
    QString ip = MainWindow::instMainWindow->getMainNetworkIp().trimmed();
    QString msg = tr("SSID has been connected") + "\n\n" + tr("IP: ") + ip;
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_2, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, msg, ConfirmDialog::tr("Ok"), 0);
    }
    int ret = ConfirmDialog::instConfirmDialog->exec();
    repaint();
    QCoreApplication::processEvents();
    if (ret == QDialog::Accepted) {
        GuiderQrencode::instGuiderQrencode = new GuiderQrencode(0);
        GuiderQrencode::instGuiderQrencode->show();
        close();
    }
}

// ADDRESS: FIRMWAREEXE 0x00237dac
// SYMBOL: _ZN10GuiderWifi15getInitWIFIListEv
void GuiderWifi::getInitWIFIList()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    openOneLabelDialog(tr("Please wait..."));
    QTimer::singleShot(1000, this, SLOT(startSearchWifi()));
}

// ADDRESS: FIRMWAREEXE 0x00237f94
// SYMBOL: _ZN10GuiderWifi25changeUIForWIFIConnectingEv
void GuiderWifi::changeUIForWIFIConnecting()
{
    qDebug() << GUIDER_WIFI_FILE << __func__;
    openOneLabelDialog(tr("Please wait..."));
    ui->tableWidget->setEnabled(false);
    update();
}

// ADDRESS: FIRMWAREEXE 0x002381a8
// SYMBOL: _ZN10GuiderWifi17handleReceiveDataEv
void GuiderWifi::handleReceiveData()
{
    qCritical() << GUIDER_WIFI_FILE << __func__ << m_str34;
    if (instGuiderWifi == 0) {
        return;
    }
    if (!m_str34.isNull() && !m_str34.isEmpty()) {
        if (m_str34.length() >= 8) {
            m_str38 = "";
            changeUIForWIFIConnecting();
            QCoreApplication::processEvents();
            m_info.setPassword(m_str34);
            m_wifi->wifiStaStart();
            m_wifi->wifiConnect(m_info);
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, tr("Password is less than 8 characters"), ConfirmDialog::tr("Ok"), 0);
            ConfirmDialog::instConfirmDialog->show();
        }
    }
    m_str34 = "";
}

// ADDRESS: FIRMWAREEXE 0x00238518
// SYMBOL: _ZN10GuiderWifi28changeUIForWIFIConnectFailedE7QString
void GuiderWifi::changeUIForWIFIConnectFailed(QString ssid)
{
    qCritical() << GUIDER_WIFI_FILE << __func__ << "ssid=" << ssid;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    ui->tableWidget->setEnabled(true);
    ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, ssid + tr("\nconnection failed"), ConfirmDialog::tr("Ok"), 0);
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x0023883c
// SYMBOL: _ZN10GuiderWifi21on_switchWifi_clickedEv
void GuiderWifi::on_switchWifi_clicked()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    m_timer->stop();
    MainWindow::instMainWindow->setMainNetworkIp("");
    system("ipaddr flush dev wlan0");
    switch (m_wifiStationStatus) {
    case 0:
        MainWindow::instMainWindow->setNetworkType(NetworkType_0);
        MainWindow::instMainWindow->setMainNetworkIp("");
        getConfigFile()->configFile()->setWifiStationStatus(false);
        m_wifiStationStatus = 1;
        ui->label_2->hide();
        ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->tableWidget->clear();
        ui->tableWidget->hide();
        ui->widgetPage->hide();
        QCoreApplication::processEvents();
        m_wifi->wifiStaStop();
        break;
    case 1:
        m_wifiStationStatus = 0;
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
        update();
        repaint();
        if (instGuiderWifi == 0) {
            return;
        }
        m_flag68 = true;
        m_wifi->wifiStaStart();
        m_wifi->wifiAutoConnect();
        ui->tableWidget->setEnabled(true);
        m_curPage = 0;
        QTimer::singleShot(3000, this, SLOT(startSearchWifi()));
        break;
    default:
        break;
    }
}

// ADDRESS: FIRMWAREEXE 0x00238d88
// SYMBOL: _ZN10GuiderWifiD1Ev
GuiderWifi::~GuiderWifi()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    for (int i = 0; i < m_wifiList.size(); i++) {
        if (m_wifiList.at(i) != 0) {
            delete m_wifiList.at(i);
        }
    }
    if (m_thread != 0) {
        pthread_cancel(m_thread);
        pthread_join(m_thread, 0);
        m_thread = 0;
    }
    instGuiderWifi = 0;
    delete ui;
}

// ADDRESS: FIRMWAREEXE 0x00239008
// SYMBOL: _ZN10GuiderWifi11itemClickedEP16QTableWidgetItem
void GuiderWifi::itemClicked(QTableWidgetItem *item)
{
    if (m_flag6b || m_curItem == 0) {
        return;
    }
    m_curItem->setSelected(false);
    m_info = *m_showList.at(m_curItem->row());
    qDebug() << GUIDER_WIFI_FILE << __func__ << "select ssid:" << m_info.ssid();
    if (m_str38 == m_info.ssid()) {
        QString ip = MainWindow::instMainWindow->getMainNetworkIp().trimmed();
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, tr("SSID has been connected") + "\n\n" + tr("IP: ") + ip, ConfirmDialog::tr("Ok"), 0);
        ConfirmDialog::instConfirmDialog->show();
        m_flag6b = true;
        m_curItem = 0;
        return;
    }
    switch (m_showList.at(m_curItem->row())->locked()) {
    case 0:
        changeUIForWIFIConnecting();
        m_wifi->wifiStaStart();
        m_wifi->wifiConnect(m_info);
        m_curItem->setSelected(false);
        break;
    case 1:
        if (m_showList.at(m_curItem->row())->wifiMgmt() != 4) {
            if (Keyboard::instKeyboard != 0) {
                return;
            }
            ui->switchWifi->setEnabled(false);
            Keyboard::instKeyboard = new Keyboard(true, "", m_info.ssid(), false, false, 0, 30, "", 0);
            connect(Keyboard::instKeyboard, SIGNAL(sendData(QString)), this, SLOT(receiveData(QString)));
            connect(Keyboard::instKeyboard, SIGNAL(backDialog()), this, SLOT(closeKeyboard()));
            Keyboard::instKeyboard->show();
        }
        break;
    default:
        break;
    }
    m_flag6b = true;
    m_curItem = 0;
}

// ADDRESS: FIRMWAREEXE 0x002396e4
// SYMBOL: _ZN10GuiderWifi8timerOutEv
void GuiderWifi::timerOut()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    m_flag69 = false;
    m_timer->stop();
    if (m_flag6a) {
        m_flag6a = false;
        return;
    }
    itemClicked(m_curItem);
    m_curItem = 0;
}

// ADDRESS: FIRMWAREEXE 0x00239898
// SYMBOL: _ZN10GuiderWifi11getShowListEi
void GuiderWifi::getShowList(int page)
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    m_flag6b = true;
    m_curItem = 0;
    m_showList.clear();
    qCritical() << GUIDER_WIFI_FILE << __func__ << " WIFI item count per page: " << m_perPage;
    m_wifiListSize = m_wifiList.size();
    if (m_wifiListSize - page * m_perPage >= m_perPage) {
        for (int i = 0; i < m_perPage; i++) {
            m_showList.append(m_wifiList.at(page * m_perPage + i));
        }
    } else {
        for (int i = 0; i < m_wifiListSize - page * m_perPage; i++) {
            m_showList.append(m_wifiList.at(page * m_perPage + i));
        }
    }
    if (page <= 0) {
        ui->up->setEnabled(false);
    } else {
        ui->up->setEnabled(true);
    }
    if (m_wifiListSize - page * m_perPage <= m_perPage) {
        ui->down->setEnabled(false);
    } else {
        ui->down->setEnabled(true);
    }
    m_flag6b = true;
    m_curItem = 0;
}

// ADDRESS: FIRMWAREEXE 0x00239cfc
// SYMBOL: _ZN10GuiderWifi15startSearchWifiEv
void GuiderWifi::startSearchWifi()
{
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&tid, &attr, pthreadGuiderScanWifi, this);
    if (ret != 0) {
        qCritical() << GUIDER_WIFI_FILE << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << GUIDER_WIFI_FILE << __func__ << "pthread size: " << stacksize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x0023a140
// SYMBOL: _ZN10GuiderWifiC1EP7QWidget
GuiderWifi::GuiderWifi(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::GuiderWifi)
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    instGuiderWifi = this;
    getConfigFile()->configFile()->setWifiStationStatus(false);
    m_perPage = 7;
    ui->heatWidget->hide();
    ui->tableWidget->horizontalHeader()->setVisible(false);
    ui->tableWidget->verticalHeader()->setVisible(false);
    ui->tableWidget->setRowCount(0);
    ui->tableWidget->setColumnCount(4);
    ui->tableWidget->setIconSize(QSize(40, 40));
    ui->tableWidget->setShowGrid(false);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tableWidget->setFocusPolicy(Qt::NoFocus);
    ui->tableWidget->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->tableWidget->setColumnWidth(0, 1);
    ui->tableWidget->setColumnWidth(1, 40);
    ui->tableWidget->setColumnWidth(2, 250);
    ui->tableWidget->setColumnWidth(3, 40);
    m_wifi = MainWindow::instMainWindow->m_wifi;
    m_curItem = 0;
    m_thread = 0;
    m_curPage = 0;
    m_flag6b = false;
    m_flag78 = false;
    m_flag68 = false;
    ui->chooseTip->hide();
    ui->showIp->hide();
    ui->label_2->hide();
    ui->widgetPage->hide();
    m_wifiStationStatus = 1;
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    ui->label_2->hide();
    ui->tableWidget->clear();
    ui->switchWifi->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
    ui->tableWidget->hide();
    ui->widgetPage->hide();
    m_flag69 = false;
    m_flag6a = false;
    m_str34 = "";
    m_timer = new QTimer(0);
    m_timer->start(600);
    m_timer->stop();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(timerOut()));
    connect(ui->tableWidget, SIGNAL(itemClicked(QTableWidgetItem*)), this, SLOT(itemDoClicked(QTableWidgetItem*)));
    connect(this, SIGNAL(sig_hideOneLableDialog()), this, SLOT(hideOneLableDialog()));
    QTimer::singleShot(20, this, SLOT(doInitWifi()));
}

// Unanchored companion (3234 B at 0x0023a6a4; 3222/3234 NEAR_MATCHING; kept so QList::clear() stays out-of-line)
void GuiderWifi::getWIFIList()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    for (int i = 0; i < m_wifiList.size(); ++i) {
        if (m_wifiList.at(i) != 0) {
            delete m_wifiList.at(i);
        }
    }
    m_wifiList.clear();
    m_str38 = m_wifi->getCurConnect();
    qDebug() << GUIDER_WIFI_FILE << __func__ << 256 << m_str38;
    for (auto &ap : m_apList) {
        WIFINAMESPACE::WifiLockFlag locked = (ap.auth == "none") ? (WIFINAMESPACE::WifiLockFlag)0 : (WIFINAMESPACE::WifiLockFlag)1;
        WIFINAMESPACE::WifiSignalLevel level;
        if (ap.signalLevel <= 14) {
            level = (WIFINAMESPACE::WifiSignalLevel)0;
        } else if (ap.signalLevel <= 49) {
            level = (WIFINAMESPACE::WifiSignalLevel)1;
        } else if (ap.signalLevel < 75) {
            level = (WIFINAMESPACE::WifiSignalLevel)2;
        } else {
            level = (WIFINAMESPACE::WifiSignalLevel)3;
        }
        WIFINAMESPACE::WI_FI_key_mgmt mgmt;
        if (ap.auth == std::string("WPA") || ap.auth == std::string("PSK") || QString().fromStdString(ap.auth).contains("PSK")) {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)1;
        } else if (ap.auth == std::string("WPA2")) {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)2;
        } else if (ap.auth == std::string("mixed")) {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)3;
        } else if (ap.auth == std::string("802.1X") || ap.auth == std::string("802.1x")) {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)4;
        } else if (ap.auth == std::string("none")) {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)0;
        } else {
            mgmt = (WIFINAMESPACE::WI_FI_key_mgmt)0;
        }
        WIFINAMESPACE::WifiInfo *info = new WIFINAMESPACE::WifiInfo(QString::fromStdString(ap.ssid), locked, level, mgmt);
        if (m_str38 != NULL) {
            qDebug() << __func__ << "connectedSSID: " << m_str38 << " ssid: " << info->ssid();
            if (m_str38 == info->ssid()) {
                info->setConnect("connected");
                m_wifiList.insert(0, info);
                continue;
            }
        }
        m_wifiList.append(info);
    }
}

// ADDRESS: FIRMWAREEXE 0x0023b398
// SYMBOL: _ZN10GuiderWifi8showListEv
void GuiderWifi::showList()
{
    qCritical() << GUIDER_WIFI_FILE << __func__ << "size=" << m_showList.size();
    m_flag6b = true;
    m_curItem = 0;
    ui->tableWidget->clear();
    ui->tableWidget->setRowCount(m_showList.size());
    for (int i = 0; i < m_showList.size(); i++) {
        qDebug() << GUIDER_WIFI_FILE << __func__ << m_showList.at(i)->ssid()
                 << "is locked: " << m_showList.at(i)->locked()
                 << " level:" << m_showList.at(i)->signalLevel()
                 << m_showList.at(i)->wifiMgmt();
        ui->tableWidget->setItem(i, 0, new QTableWidgetItem(" "));
        ui->tableWidget->setRowHeight(i, 45);
        ui->tableWidget->setItem(i, 2, new QTableWidgetItem(m_showList.at(i)->ssid()));
        if (i == 0 && m_showList.at(0)->connect() == "connected") {
            ui->tableWidget->setItem(0, 3, new QTableWidgetItem(QIcon(ICON_PATH + "network/choose_c.png"), NULL));
        } else {
            ui->tableWidget->setItem(i, 3, new QTableWidgetItem(" "));
        }
        switch (m_showList.at(i)->locked()) {
        case 0:
            switch (m_showList.at(i)->signalLevel()) {
            case 0:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_1.png"), NULL));
                break;
            case 1:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_2.png"), NULL));
                break;
            case 2:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_3.png"), NULL));
                break;
            case 3:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_4.png"), NULL));
                break;
            default:
                break;
            }
            break;
        case 1:
            switch (m_showList.at(i)->signalLevel()) {
            case 0:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_key_1.png"), NULL));
                break;
            case 1:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_key_2.png"), NULL));
                break;
            case 2:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_key_3.png"), NULL));
                break;
            case 3:
                ui->tableWidget->setItem(i, 1, new QTableWidgetItem(QIcon(ICON_PATH + "network/wifi_dbm_key_4.png"), NULL));
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
    }
    ui->labelPage->setText(QString::number(m_curPage + 1) + "/" + QString::number((m_wifiListSize - 1) / m_perPage + 1));
    m_flag6b = true;
    qCritical() << GUIDER_WIFI_FILE << __func__ << " end";
    m_curItem = 0;
    qCritical() << GUIDER_WIFI_FILE << __func__ << " end after";
}

// ADDRESS: FIRMWAREEXE 0x0023c85c
// SYMBOL: _ZN10GuiderWifi17itemDoubleClickedEP16QTableWidgetItem
void GuiderWifi::itemDoubleClicked(QTableWidgetItem *item)
{
    qCritical() << GUIDER_WIFI_FILE << __func__ << "row=" << item->row();
    QString ssid = m_showList.at(item->row())->ssid();
    int idx = m_curPage * m_perPage + item->row();
    if (m_wifiList.at(idx) != 0) {
        delete m_wifiList.at(idx);
    }
    m_wifiList.removeAt(idx);
    m_wifi->removeSsid(ssid);
    m_curPage = 0;
    getShowList(0);
    showList();
    if (m_str38 == ssid) {
        m_str38 = "";
    }
    m_wifi->wifiStaStop();
}

// Unanchored companion (1828 B at 0x0023cc18; 1826/1828)
void GuiderWifi::itemDoClicked(QTableWidgetItem *item)
{
    if (!m_flag69) {
        if (m_curItem == 0) {
            m_curItem = item;
            m_flag6b = false;
            m_flag69 = true;
            m_timer->start();
        }
    } else {
        qCritical() << GUIDER_WIFI_FILE << __func__ << 306;
        m_flag6a = true;
        m_flag69 = false;
        m_timer->stop();
        m_curItem = 0;
        qCritical() << GUIDER_WIFI_FILE << __func__ << m_str38 << " " << m_showList.at(item->row())->ssid();
        if (m_str38 == m_showList.at(item->row())->ssid()) {
            SelectDialog::instSelectDialog = new SelectDialog(Icon_Type_1, tr("Forget SSID") + "\n" + m_showList.at(item->row())->ssid(), SelectDialog::tr("Yes"), SelectDialog::tr("No"), 0);
            m_flag69 = false;
            m_flag6a = false;
            if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
                itemDoubleClicked(item);
            }
            return;
        }
        m_flag69 = false;
        m_flag6a = false;
    }
}

// ADDRESS: FIRMWAREEXE 0x0023d33c
// SYMBOL: _ZN10GuiderWifi15on_down_pressedEv
void GuiderWifi::on_down_pressed()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    if (m_curPage < (m_wifiListSize - 1) / m_perPage) {
        m_curPage++;
        getShowList(m_curPage);
        showList();
    }
}

// ADDRESS: FIRMWAREEXE 0x0023d4ec
// SYMBOL: _ZN10GuiderWifi13on_up_pressedEv
void GuiderWifi::on_up_pressed()
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    if (m_curPage > 0) {
        m_curPage--;
        getShowList(m_curPage);
        showList();
    }
}

// ADDRESS: FIRMWAREEXE 0x0023d690
// SYMBOL: _ZN10GuiderWifi16closeMovieDialogEv
void GuiderWifi::closeMovieDialog()
{
    qCritical() << GUIDER_WIFI_FILE << __func__ << " protect: " << m_flag68;
    qCritical() << GUIDER_WIFI_FILE << __func__ << " getIp: " << MainWindow::instMainWindow->getMainNetworkIp();
    if (m_flag68 || MainWindow::instMainWindow->getMainNetworkIp().isEmpty()) {
        QTimer::singleShot(1000, this, SLOT(closeMovieDialog()));
        return;
    }
    qCritical() << GUIDER_WIFI_FILE << __func__ << "ssid=" << m_str38;
    m_flag6b = true;
    m_curItem = 0;
    ui->tableWidget->setEnabled(true);
    if (WaitMovieDialog::instWaitMovieDialog != 0) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    if (m_wifiList.size() == 0) {
        qCritical() << GUIDER_WIFI_FILE << __func__ << " wifiList=0";
        m_curPage = 0;
        return;
    }
    if (m_wifiList.at(0)->ssid() != m_str38) {
        m_wifiList.move(0, 1);
    }
    for (int i = 0; i < m_wifiListSize; i++) {
        if (m_str38 == m_wifiList.at(i)->ssid()) {
            if (i != 0) {
                m_wifiList.move(i, 0);
            }
            break;
        }
    }
    for (int i = 0; i < m_wifiListSize; i++) {
        if (i == 0) {
            m_wifiList.at(i)->setConnect("connected");
        } else {
            m_wifiList.at(i)->setConnect("");
        }
    }
    m_flag6b = true;
    m_curItem = 0;
    m_curPage = 0;
    getShowList(0);
    showList();
    QTimer::singleShot(1000, this, SLOT(slot_connected()));
}

// ADDRESS: FIRMWAREEXE 0x00237bec
// SYMBOL: _ZN10GuiderWifi11receiveDataE7QString
void GuiderWifi::receiveData(QString data)
{
    qCritical() << GUIDER_WIFI_FILE << __func__;
    m_str34 = data;
    QTimer::singleShot(10, this, SLOT(handleReceiveData()));
    QTimer::singleShot(500, this, SLOT(enableSwitch()));
}
