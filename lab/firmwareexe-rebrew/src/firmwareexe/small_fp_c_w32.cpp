#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#include <string>
#include <vector>

#include <QtCore/QChar>
#include <QtCore/QCoreApplication>
#include <QtCore/QEventLoop>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char _rodata_anchor_small_fp_c_w32[] = "x";
extern "C" const char *_get_rodata_anchor_small_fp_c_w32() { return _rodata_anchor_small_fp_c_w32; }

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
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(bool t) { stream->ts << (t ? "true" : "false"); return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned long t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << t; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

enum APIType {
    API_TYPE_0 = 0
};

namespace ffsdk {
class CommServer {
public:
    struct DeviceEvent;
    class CommListener {
    public:
        virtual ~CommListener();
        virtual void cmdReceived(const std::string &ip, int port,
                                 const std::string &cmd, std::string &rsp,
                                 bool &handled);
        virtual void dataReceived(const char *data, int len, bool &ok) = 0;
        virtual void deviceEvent(const DeviceEvent &event);
        virtual int cmd_default(const std::string &cmd, int id,
                                const std::string &arg, std::string &resp);
    };
};
}

namespace ffupserver {
struct PackageInfo {
    int type;                      // +0x00
    int forceUpdate;               // +0x04
    time_t buildTime;              // +0x08
    std::string ver;               // +0x0c
    std::string md5;               // +0x10
    std::string url;               // +0x14
    std::string changelistZhCN;    // +0x18
    std::string changelistEn;      // +0x1c

    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo(PackageInfo &&other);
    ~PackageInfo();
    PackageInfo &operator=(const PackageInfo &other);
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c

    PackageUpdateInfo() : code(0), msg(), sessionId(), pkgs() {}
    ~PackageUpdateInfo();
};
}

class Config {
public:
    std::string getPrinterName();
    bool getLanModeStatus();
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class SerialObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait, APIType api, bool b1, bool b2);
    bool checkLevelPinStatus();
    void setNozzleHeat(int temp);
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad_cd[24 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString btnText, QWidget *parent = 0);
    void setLabelText(Icon_Type type, QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    uint8_t pad_sd[24 - sizeof(QDialog)];
    SelectDialog(Icon_Type type, QString text, QString btnYes, QString btnNo, QWidget *parent = 0);
};

class UpdateManager {
public:
    void getPackageUpdateInfo(ffupserver::PackageUpdateInfo &info);
};

class UpdateMainDialog : public QDialog {
public:
    static UpdateMainDialog *instUpdateMainDialog;
    uint8_t pad_umd[0x30 - sizeof(QDialog)];
    UpdateMainDialog(bool b1, bool b2, QWidget *parent = 0);
};

class OrcaServer {
public:
    void setLanMode(bool lan);
};

class GlobalDomainManager {
public:
    void requestRefreshNow();
};

class AppClient : public QObject {
public:
    bool m_isCnt;                               // +0x08
    uint8_t pad09[0x25f];                       // +0x09..+0x267
    bool m_b268;                                // +0x268
    bool m_b269;                                // +0x269
    uint8_t pad26a[0x92];                       // +0x26a..+0x2fb
    GlobalDomainManager *m_globalDomainManager; // +0x2fc
    unsigned long m_tid;                        // +0x300

    int appExistOut();
    void tellMainDisconnectFailed();
    void tellMainDisconnect();
    void tellExistOutFinished();
    void doExistOut();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_mw[0x140 - sizeof(QMainWindow)];
    bool m_flag140;               // +0x140
    uint8_t pad141[0x03];         // +0x141..+0x143
    AppClient *m_appClient;       // +0x144
    OrcaServer *m_orcaServer;     // +0x148
    uint8_t pad14c[0x198];        // +0x14c..+0x2e3
    UpdateManager *m_updateMgr;   // +0x2e4

    int getMainMachineStatus();
    void setOperationFilament(bool op);
    void setPrinterStatus(bool b1, bool b2);
    void doNotifyWanBind();
};

class ServerListener : public QObject, public ffsdk::CommServer::CommListener {
public:
    uint8_t pad_sl[0x118 - sizeof(QObject) - sizeof(ffsdk::CommServer::CommListener)];
    SerialObject *m_serial; // +0x118

    int cmd_G92(const std::string &cmd, std::string &rsp);
};

class WeightAdjust : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    uint8_t pad_wa[0x18 - sizeof(QWidget)];
    SerialObject *m_serial; // +0x18

    void on_H1_clicked();
};

class ChangeFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    uint8_t pad_cf[0x18 - sizeof(QWidget)];
    QTimer *m_timer;        // +0x18
    SerialObject *m_serial; // +0x1c
    uint8_t pad20[0x0c];    // +0x20..+0x2b
    bool m_flag2c;          // +0x2c
    uint8_t pad2d[0x0b];    // +0x2d..+0x37
    int m_state38;          // +0x38

    void initWidget();
    void closeWidget();
};

namespace WIFINAMESPACE {
class Wifi : public QObject {
public:
    uint8_t pad_wf[0x11 - sizeof(QObject)];
    bool m_wifiApRunning; // +0x11

    bool wifiApStop();
};
}

class Print : public QWidget {
public:
    static Print *instPrint;
    uint8_t pad_pr[0x54 - sizeof(QWidget)];
    QString m_fileName; // +0x54

    void startPthreadUncompress();
    void getPrintFileDetailMsg(QString path);
    void initWidget();
};

namespace Ui {
struct MachineInfo {
    uint8_t pad_ui[0x64];
    QPushButton *btnPrinterName; // +0x64
};
}

class MachineInfo : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    Ui::MachineInfo *ui; // +0x14

    void on_btnUpdate_clicked();
    void updatePrinterName();
};

// UNPROMOTED: FIRMWAREEXE 0x000fa5f4
// UNPROMOTED_SYMBOL: _ZN14ServerListener7cmd_G92ERKSsRSs
int ServerListener::cmd_G92(const std::string &cmd, std::string &rsp) {
    cmd_default("G", 92, "", rsp);
    if (MainWindow::instMainWindow->getMainMachineStatus() == 0) {
        m_serial->sendGcodeCmd("G92 " + QString::fromStdString(cmd).trimmed(), true, API_TYPE_0, false, false);
    }
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x00189978
// UNPROMOTED_SYMBOL: _ZN12WeightAdjust13on_H1_clickedEv
void WeightAdjust::on_H1_clicked() {
    if (m_serial->checkLevelPinStatus())
        return;
    QString msg = staticMetaObject.tr("Level probe can not clear.\nPlease check the level probe.", 0);
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents(QEventLoop::AllEvents);
}

// UNPROMOTED: FIRMWAREEXE 0x001a6570
// UNPROMOTED_SYMBOL: _ZN14ChangeFilament11closeWidgetEv
void ChangeFilament::closeWidget() {
    if (m_flag2c || m_state38 == 5) {
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        MainWindow::instMainWindow->setOperationFilament(false);
    } else {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Type_1,
            staticMetaObject.tr("Are you sure to\n cancel load?", 0),
            SelectDialog::staticMetaObject.tr("Yes", 0),
            SelectDialog::staticMetaObject.tr("No", 0),
            0);
        if (SelectDialog::instSelectDialog->exec() != QDialog::Accepted)
            return;
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == 0) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
    }
    initWidget();
}

// ADDRESS: FIRMWAREEXE 0x001b97a4
// SYMBOL: _ZN9AppClient10doExistOutEv
void AppClient::doExistOut() {
    qDebug() << "../source/app/appClient.cpp" << __func__ << "start";
    m_b268 = false;
    m_b269 = false;
    int retry = 3;
    while (retry > 0) {
        if (appExistOut() >= 0)
            break;
        sleep(5);
        retry--;
    }
    if (retry == 0) {
        tellMainDisconnectFailed();
        return;
    }
    int count = 50;
    while (!m_b269) {
        usleep(100000);
        if (--count == 0)
            break;
    }
    qDebug() << "../source/app/appClient.cpp" << __func__ << "logOut time out: " << m_b269;
    if (!m_b269) {
        tellMainDisconnect();
        tellExistOutFinished();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000d4104
// UNPROMOTED_SYMBOL: _ZN13WIFINAMESPACE4Wifi10wifiApStopEv
bool WIFINAMESPACE::Wifi::wifiApStop() {
    qDebug() << "../source/common/Wifi.cpp" << QString::fromAscii(__func__) << 239 << QString::fromAscii("WifiApRunning=") << m_wifiApRunning;
    if (m_wifiApRunning) {
        system("killall hostapd");
        system("killall udhcpd");
        system("ifconfig wlan0 down");
        sync();
        m_wifiApRunning = false;
    }
    return true;
}

// UNPROMOTED: FIRMWAREEXE 0x00146fe8
// UNPROMOTED_SYMBOL: _ZN5Print10initWidgetEv
void Print::initWidget() {
    QString suffix = m_fileName.split("/").last().split('.').last().trimmed();
    QString path;
    if (suffix == "3mf") {
        startPthreadUncompress();
    } else {
        path = m_fileName;
        getPrintFileDetailMsg(path);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0019c644
// UNPROMOTED_SYMBOL: _ZN11MachineInfo20on_btnUpdate_clickedEv
void MachineInfo::on_btnUpdate_clicked() {
    if (Print::instPrint != 0) {
        QString msg = staticMetaObject.tr("Printing now.\nPlease try again later.", 0);
        if (ConfirmDialog::instConfirmDialog == 0) {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::staticMetaObject.tr("Ok", 0), 0);
        } else {
            ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (UpdateMainDialog::instUpdateMainDialog != 0)
        return;
    ffupserver::PackageUpdateInfo info;
    MainWindow::instMainWindow->m_updateMgr->getPackageUpdateInfo(info);
    bool hasForce = false;
    for (int i = 0; i < (int)info.pkgs.size(); i++) {
        if (info.pkgs[i].forceUpdate == 1) {
            hasForce = true;
        }
    }
    UpdateMainDialog::instUpdateMainDialog = new UpdateMainDialog(false, hasForce, 0);
    UpdateMainDialog::instUpdateMainDialog->show();
}

// UNPROMOTED: FIRMWAREEXE 0x0019bf70
// UNPROMOTED_SYMBOL: _ZN11MachineInfo17updatePrinterNameEv
void MachineInfo::updatePrinterName() {
    QString tmp;
    QString name = QString::fromStdString(getConfigFile()->configFile()->getPrinterName()).trimmed();
    QString elided;
    QFontMetrics fm(ui->btnPrinterName->font());
    elided = fm.elidedText(name, Qt::ElideRight, ui->btnPrinterName->width());
    ui->btnPrinterName->setText(elided);
}

// UNPROMOTED: FIRMWAREEXE 0x0004de84
// UNPROMOTED_SYMBOL: _ZN10MainWindow15doNotifyWanBindEv
void MainWindow::doNotifyWanBind() {
    qDebug() << __func__ << 1740;
    m_flag140 = false;
    if (getConfigFile()->configFile()->getLanModeStatus() == 0) {
        m_flag140 = true;
        if (m_orcaServer != 0) {
            m_orcaServer->setLanMode(false);
        }
        if (m_appClient != 0 && m_appClient->m_globalDomainManager != 0) {
            m_appClient->m_globalDomainManager->requestRefreshNow();
        }
        unsigned long tid = m_appClient->m_tid;
        bool isCnt = m_appClient->m_isCnt;
        qDebug() << __func__ << 1755 << "get tid: " << tid << " isCnt: " << isCnt;
        if (tid == 0 && !isCnt) {
            QTimer::singleShot(2000, this, "1delayNotifyWanBind()");
        }
    }
}
