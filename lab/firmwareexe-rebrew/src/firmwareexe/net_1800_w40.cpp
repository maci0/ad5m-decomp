// Wave 40 net-1800-w40
// Targets (4 unmatched functions, 7,480 B total):
//   0x001525b4 (1,872 B) _ZN9ClientAPI10clientOpenEv
//   0x001dd80c (1,908 B) _ZN14HttpCmdManager10threadLoopEv
//   0x00110478 (1,908 B) _ZN10NetworkHotC2EP7QWidget
//   0x0010dbc8 (1,792 B) _ZN10NetworkHot11receiveDataE7QString

#include <exception>
#include <pthread.h>
#include <stdint.h>
#include <string>
#include <sys/time.h>
#include <unistd.h>
#include <vector>

#include <QtCore/QChar>
#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QPushButton>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

extern QString ICON_PATH;

namespace WIFINAMESPACE {
class Wifi;
}

class MainWindow {
public:
    static MainWindow *instMainWindow;
    char pad_00[0x1b0];
    WIFINAMESPACE::Wifi *m_wifi; // +0x1b0
};

class Config {
public:
    bool getWifiHotspotStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString okText, QWidget *parent = 0);
};

// ============================================================
// ClientAPI
// ============================================================
class ClientAPI : public QObject {
public:
    int m_clientFd; // +0x08

    static int startOpen();
    int clientOpen();
};

// ADDRESS: FIRMWAREEXE 0x001525b4
// SYMBOL: _ZN9ClientAPI10clientOpenEv
int ClientAPI::clientOpen() {
    qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__;
    if (m_clientFd >= 0) {
        qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << " API already opened";
        return 0;
    }
    int fd = startOpen();
    if (fd < 0) {
        qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << " API open failed";
        return -1;
    }
    m_clientFd = fd;
    qDebug() << "../source/serial/clientAPI.cpp" << __FUNCTION__ << " m_clientFd: " << m_clientFd;
    return 0;
}

// ============================================================
// HttpCmdManager
// ============================================================
class AppNetworkManager;

class HttpCmdManager : public QObject {
public:
    struct AckItem {
        std::string a;
        std::string b;
        std::string c;
        std::string d;
        std::string e;
    };
    bool m_stop;                  // +0x08
    volatile bool m_mqttOnline;   // +0x09
    pthread_t m_thread;           // +0x0c
    bool m_threadStarted;         // +0x10
    QMutex m_mutex;               // +0x14
    std::vector<AckItem> m_acks;  // +0x18
    std::string m_baseUrl;        // +0x24
    std::string m_authToken;      // +0x28
    std::string m_clientId;       // +0x2c
    uint64_t m_cmdLastMsgId;      // +0x30
    uint32_t m_pollIntervalSec;   // +0x38
    uint64_t m_lastPullMs;        // +0x40
    uint64_t m_lastHeartbeatMs;   // +0x48
    AppNetworkManager *m_net;     // +0x50

    void doFlushAcks();
    bool doHeartbeat();
    void doPullCmdList();
    void threadLoop();
};

// UNPROMOTED: FIRMWAREEXE 0x001dd80c
// UNPROMOTED_SYMBOL: _ZN14HttpCmdManager10threadLoopEv
void HttpCmdManager::threadLoop() {
    qDebug() << __func__ << 231 << "http cmd thread loop start";
    while (!m_stop) {
        try {
            uint32_t intervalSec;
            uint64_t wakeVer;
            {
                QMutexLocker locker(&m_mutex);
                intervalSec = m_pollIntervalSec;
                wakeVer = m_lastHeartbeatMs;
            }
            if (intervalSec == 0 || intervalSec > 600) {
                intervalSec = 3;
            }
            doFlushAcks();

            bool online;
            {
                QMutexLocker locker(&m_mutex);
                online = m_mqttOnline;
            }

            if (!online) {
                struct timeval tv;
                gettimeofday(&tv, 0);
                uint64_t nowMs = static_cast<uint64_t>(
                    static_cast<int64_t>(tv.tv_sec) * 1000LL + tv.tv_usec / 1000);
                bool shouldHb;
                {
                    QMutexLocker locker(&m_mutex);
                    uint32_t hbInterval = m_pollIntervalSec;
                    if (hbInterval == 0 || hbInterval > 600) {
                        hbInterval = 3;
                    }
                    shouldHb = (m_lastPullMs == 0) ||
                        (nowMs - m_lastPullMs >= static_cast<uint64_t>(static_cast<int64_t>(hbInterval) * 1000LL));
                }
                if (shouldHb) {
                    if (doHeartbeat()) {
                        doPullCmdList();
                    }
                    QMutexLocker locker(&m_mutex);
                    m_lastPullMs = nowMs;
                }
            }

            int ticks = static_cast<int>(intervalSec * 10);
            for (int i = 0; i < ticks && !m_stop; ++i) {
                usleep(100000);
                QMutexLocker locker(&m_mutex);
                if (m_lastHeartbeatMs != wakeVer) {
                    break;
                }
            }
        } catch (const std::exception &e) {
            qCritical() << __func__ << 302 << "exception: " << QString::fromStdString(e.what());
        } catch (...) {
            qCritical() << __func__ << 304 << "unknown exception";
        }
    }
    m_stop = false;
    qDebug() << __func__ << 308 << "http cmd thread loop exit";
}

// ============================================================
// NetworkHot
// ============================================================
class Ui_NetworkHot {
public:
    QWidget *widget;
    QToolButton *hidePasswd;
    QLabel *name;
    QLabel *labelIPAddress;
    QLabel *password;
    QLabel *labelPassword;
    QLabel *IPAddress;
    QLabel *labelName;
    QToolButton *switchHot;
    QLabel *label;
    QPushButton *title;

    void setupUi(QDialog *NetworkHot);
};

namespace Ui {
class NetworkHot : public Ui_NetworkHot {};
} // namespace Ui

class NetworkHot : public QDialog {
public:
    static NetworkHot *instNetworkHot;
    static const QMetaObject staticMetaObject;
    WIFINAMESPACE::Wifi *m_wifi; // +0x14
    Ui::NetworkHot *ui;          // +0x18
    QString m_ssid;              // +0x1c
    QString m_password;          // +0x20
    QString m_ssidEdit;          // +0x24
    QString m_passwordEdit;      // +0x28
    bool m_passwordVisible;      // +0x2c
    bool m_hotspotOn;            // +0x2d
    uint8_t pad_2e[2];           // +0x2e
    pthread_t m_thread;          // +0x30
    int m_editTarget;            // +0x34

    NetworkHot(QWidget *parent = 0);
    void initShowMsgPage();
    void enableInputStatus(bool enable);
    QString getSSIDName();
    QString getPassword();
    void receiveData(QString data);
};

// UNPROMOTED: FIRMWAREEXE 0x00110478
// UNPROMOTED_SYMBOL: _ZN10NetworkHotC2EP7QWidget
NetworkHot::NetworkHot(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NetworkHot)
{
    qCritical() << "../source/UI/networkHot.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(250, 2);
    m_thread = 0;
    instNetworkHot = this;
    initShowMsgPage();
    m_wifi = MainWindow::instMainWindow->m_wifi;
    m_ssid = getSSIDName();
    m_password = getPassword();
    if (m_password.isEmpty()) {
        m_password = "";
    }
    if (m_password.length() < 8) {
        m_password = "";
    }
    m_ssidEdit = m_ssid;
    m_passwordEdit = m_password;
    m_hotspotOn = getConfigFile()->configFile()->getWifiHotspotStatus();
    if (m_hotspotOn) {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        enableInputStatus(false);
    } else {
        ui->switchHot->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        enableInputStatus(true);
    }
    QFont font;
    QFontMetrics fmName(font);
    ui->name->setText(fmName.elidedText(m_ssid, Qt::ElideRight, ui->name->width()));
    m_passwordVisible = false;
    ui->hidePasswd->setIcon(QIcon(QString::fromUtf8(":/res/icon/hide.png")));
    QString masked(m_password.length(), QChar('*'));
    QFont font2;
    QFontMetrics fmPass(font2);
    QString elidedPass = fmPass.elidedText(masked, Qt::ElideRight, ui->password->width());
    ui->password->setText(elidedPass);
    connect(this, SIGNAL(apThreadEnd()), this, SLOT(doApThreadEnd()));
}

// UNPROMOTED: FIRMWAREEXE 0x0010dbc8
// UNPROMOTED_SYMBOL: _ZN10NetworkHot11receiveDataE7QString
void NetworkHot::receiveData(QString data) {
    qCritical() << "../source/UI/networkHot.cpp" << __FUNCTION__ << data;
    if (m_editTarget == 4) {
        if (data.trimmed().length() > 32) {
            m_ssidEdit = data.trimmed().left(32);
            QFont font;
            QFontMetrics fm(font);
            ui->name->setText(fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width()));
        } else {
            m_ssidEdit = data.trimmed();
            QFont font;
            QFontMetrics fm(font);
            ui->name->setText(fm.elidedText(m_ssidEdit, Qt::ElideRight, ui->name->width()));
        }
    } else if (m_editTarget == 5) {
        QString trimmed = data.trimmed();
        if (trimmed.isEmpty()) {
            m_passwordEdit = "";
            ui->password->setText(QString::fromUtf8(""));
        } else if (trimmed.length() < 8) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(
                Icon_Type_1,
                tr("Password is less than 8 characters"),
                ConfirmDialog::tr("Ok"),
                0);
            ConfirmDialog::instConfirmDialog->show();
        } else if (trimmed.length() > 32) {
            m_passwordEdit = trimmed.left(32);
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
            if (m_passwordVisible) {
                ui->password->setText(elided);
            } else {
                ui->password->setText(QString(m_passwordEdit.length(), QChar('*')));
            }
        } else {
            m_passwordEdit = trimmed;
            QFont font;
            QFontMetrics fm(font);
            QString elided = fm.elidedText(m_passwordEdit, Qt::ElideRight, ui->password->width());
            if (m_passwordVisible) {
                ui->password->setText(elided);
            } else {
                ui->password->setText(QString(m_passwordEdit.length(), QChar('*')));
            }
        }
    }
}
