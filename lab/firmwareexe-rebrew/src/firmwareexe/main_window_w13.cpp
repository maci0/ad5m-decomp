#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <string>

#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

extern "C" void curl_global_cleanup();

enum Icon_Type {
    Icon_Type_2 = 2,
    Icon_Type_4 = 4
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog; static const QMetaObject staticMetaObject;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
};
} // namespace ffsdk

class CameraRun {
public:
    uint8_t pad[8];
    ~CameraRun();
};

class LcdDisplay {
public:
    uint8_t pad[1];
    ~LcdDisplay();
};

class MainWindowBar {
public:
    int dummy;
};

namespace Ui {
class MainWindow {
public:
    uint8_t pad_0[0x78];
    QAbstractButton *ipLabel; // +0x78
};
} // namespace Ui

class Config {
public:
    std::string getPrinterOsCode();
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ServerListener {
public:
    void startMultiCase(std::string iface);
    void stopMultiCase();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    uint8_t pad_14[0x18 - 0x14];
    QString m_s18;                     // +0x18
    uint8_t pad_1c[0x20 - 0x1c];
    QString m_s20;                     // +0x20
    uint8_t pad_24[0x2c - 0x24];
    ffsdk::Mutex m_m2c;                // +0x2c
    ffsdk::Mutex m_m44;                // +0x44
    QString m_s5c;                     // +0x5c
    ffsdk::Mutex m_m60;                // +0x60
    ffsdk::Mutex m_m78;                // +0x78
    uint8_t pad_90[0x94 - 0x90];
    ffsdk::Mutex m_m94;                // +0x94
    pthread_mutex_t m_pmac;            // +0xac
    QString m_sc4;                     // +0xc4
    QMutex m_qmc8;                     // +0xc8
    ffsdk::Mutex m_mcc;                // +0xcc
    ffsdk::Mutex m_me4;                // +0xe4
    uint8_t pad_fc[0x100 - 0xfc];
    std::string m_st100;               // +0x100
    std::string m_st104;               // +0x104
    std::string m_st108;               // +0x108
    std::string m_st10c;               // +0x10c
    std::string m_st110;               // +0x110
    std::string m_st114;               // +0x114
    std::string m_st118;               // +0x118
    std::string m_st11c;               // +0x11c
    uint8_t pad_120[0x128 - 0x120];
    std::string m_st128;               // +0x128
    std::string m_st12c;               // +0x12c
    uint8_t pad_130[0x15c - 0x130];
    QString m_s15c;                    // +0x15c
    QString m_s160;                    // +0x160
    QString m_s164;                    // +0x164
    QMutex m_qm168;                    // +0x168
    uint8_t pad_16c[0x170 - 0x16c];
    QMutex m_qm170;                    // +0x170
    pthread_mutex_t m_pm174;           // +0x174
    uint8_t pad_18c[0x198 - 0x18c];
    Ui::MainWindow *ui;                // +0x198
    uint8_t pad_19c[0x1b4 - 0x19c];
    int m_wifiVal;                     // +0x1b4
    uint8_t pad_1b8[0x1d8 - 0x1b8];
    QString m_wifiIp;                  // +0x1d8
    uint8_t pad_1dc[0x1e8 - 0x1dc];
    QString m_s1e8;                    // +0x1e8
    QString m_s1ec;                    // +0x1ec
    QString m_s1f0;                    // +0x1f0
    uint8_t pad_1f4[0x1fc - 0x1f4];
    QMutex m_qm1fc;                    // +0x1fc
    CameraRun m_cam200;                // +0x200
    uint8_t pad_208[0x209 - 0x208];
    LcdDisplay m_lcd209;               // +0x209
    uint8_t pad_20a[0x20c - 0x20a];
    pthread_mutex_t m_wifiMutex;       // +0x20c
    pthread_mutex_t m_netIpMutex;      // +0x224
    pthread_mutex_t m_pm23c;           // +0x23c
    pthread_mutex_t m_pm254;           // +0x254
    pthread_mutex_t m_pm26c;           // +0x26c
    uint8_t pad_284[0x288 - 0x284];
    pthread_mutex_t m_pm288;           // +0x288
    pthread_mutex_t m_pm2a0;           // +0x2a0
    uint8_t pad_2b8[0x2bc - 0x2b8];
    QList<MainWindowBar> m_bars2bc;    // +0x2bc
    uint8_t pad_2c0[0x2d0 - 0x2c0];
    ServerListener *m_serverListener;  // +0x2d0

    ~MainWindow();
    void mainCloseAppClient(bool flag);
    void startOrcaServerAlwayOpen();
    void slotsystemNoticeMsg(QString title, QString msg);
    void printerOSAllocRegCodeSuccessful();
    void setMainNetworkIp(std::string ip);
};

// ADDRESS: FIRMWAREEXE 0x000451d4
// SYMBOL: _ZN10MainWindow19slotsystemNoticeMsgE7QStringS0_
void MainWindow::slotsystemNoticeMsg(QString title, QString msg) {
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_4, title + "\n" + msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_4, title + "\n" + msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00045ec4
// UNPROMOTED_SYMBOL: _ZN10MainWindow31printerOSAllocRegCodeSuccessfulEv
void MainWindow::printerOSAllocRegCodeSuccessful() {
    std::string code = getConfigFile()->configFile()->getPrinterOsCode();
    QString text = tr("Please re-register the printer\nwith the registration code:") + "\n" + QString().fromStdString(code);
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_2, text);
        ConfirmDialog::instConfirmDialog->show();
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_2, text, ConfirmDialog::staticMetaObject.tr("Ok", 0), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
}

// ADDRESS: FIRMWAREEXE 0x00050558
// SYMBOL: _ZN10MainWindow16setMainNetworkIpESs
void MainWindow::setMainNetworkIp(std::string ip) {
    pthread_mutex_lock(&m_netIpMutex);
    pthread_mutex_lock(&m_wifiMutex);
    int val = m_wifiVal;
    pthread_mutex_unlock(&m_wifiMutex);
    if (val == 1 || val == 3) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("wlan0");
        }
    } else if (val == 2) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("eth0");
        }
    } else if (val == 4) {
        if (m_serverListener != NULL) {
            m_serverListener->startMultiCase("eth0");
        }
    } else if (val == 0) {
        m_wifiIp = "";
        if (m_serverListener != NULL) {
            m_serverListener->stopMultiCase();
        }
    }
    m_wifiIp = QString().fromStdString(ip);
    ui->ipLabel->setText(m_wifiIp);
    if (!m_wifiIp.isEmpty()) {
        startOrcaServerAlwayOpen();
    }
    if (m_wifiIp.isEmpty() || m_wifiIp == "192.168.0.240") {
        mainCloseAppClient(true);
    }
    pthread_mutex_unlock(&m_netIpMutex);
}

// UNPROMOTED: FIRMWAREEXE 0x00048ee8
// UNPROMOTED_SYMBOL: _ZN10MainWindowD2Ev
MainWindow::~MainWindow() {
    curl_global_cleanup();
    pthread_mutex_destroy(&m_wifiMutex);
    pthread_mutex_destroy(&m_netIpMutex);
    pthread_mutex_destroy(&m_pm23c);
    pthread_mutex_destroy(&m_pm254);
    pthread_mutex_destroy(&m_pm288);
    pthread_mutex_destroy(&m_pm2a0);
    pthread_mutex_destroy(&m_pmac);
    pthread_mutex_destroy(&m_pm174);
    pthread_mutex_destroy(&m_pm26c);
    delete ui;
}
