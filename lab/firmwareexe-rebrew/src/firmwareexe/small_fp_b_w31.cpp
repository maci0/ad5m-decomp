#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <string>

#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtCore/QTimer>
#include <QtGui/QAbstractButton>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QWidget>

static const char _rodata_anchor_small_fp_b_w31[] = "x";
extern "C" const char *_get_rodata_anchor_small_fp_b_w31() { return _rodata_anchor_small_fp_b_w31; }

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
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1
};

static QString ICON_PATH;

class Config {
public:
    bool getCheckAppFrist();
    bool getRightFilamentDetect();
    void setRightFilamentDetect(bool);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class AppClient : public QObject {
public:
    void updatePrivateMessage(std::string, std::string);
};

class SerialObject : public QObject {
public:
    void setRightFilamentDetect(bool);
    void setNozzleHeat(int);
};

class Print : public QWidget {
public:
    static Print *instPrint;
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    uint8_t pad[0x18 - sizeof(QDialog)];
    SelectDialog(Icon_Type icon, QString msg, QString btn1, QString btn2, QWidget *parent = 0);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class NetworkWifi : public QWidget {
public:
    static NetworkWifi *instNetworkWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
};

class GuiderWifi : public QWidget {
public:
    static GuiderWifi *instGuiderWifi;
    void changeUIForWIFIConnectFailed(QString ssid);
};

class MainWindow;

struct CameraOpArgs {
    MainWindow *self;
    bool open;
};

extern void *cameraOpThread(void *arg);

class MainWindow : public QMainWindow {
public:
    static const QMetaObject staticMetaObject;
    static MainWindow *instMainWindow;

    uint8_t pad0[0x144 - sizeof(QMainWindow)];
    AppClient *m_appClient;            // 0x144
    uint8_t pad1[0x174 - 0x148];
    pthread_mutex_t m_cameraMutex;     // 0x174 (24 bytes)
    bool m_cameraBusy;                 // 0x18c
    uint8_t pad2[0x1d8 - 0x18d];
    QString m_connectingSsid;          // 0x1d8
    uint8_t pad3[0x1e0 - 0x1dc];
    int m_wifiRetryCount;              // 0x1e0
    bool m_wifi_disconnect;            // 0x1e4
    uint8_t pad4[0x1ec - 0x1e5];
    QString m_privateMsg1;             // 0x1ec
    QString m_privateMsg2;             // 0x1f0

    void checkAppTip();
    void checkWifiDisconnect();
    int openCamera();
    void mainEndUncompress(QString filePath, bool isLocalPrint, bool isPrint, bool isLevel);
    void connectWifiFailed(QString ssid);
    void showDynamicWaitingDialog(QString msg);
    void slotClose();

    void setWifiNoNetStatus(bool status);
    void setOperationFilament(bool op);
    void setPrinterStatus(bool a, bool b);
    void sigCameraOpFinished(bool ok, bool open);
    void emitEndUncompress(QString filePath, bool isLocalPrint, bool isPrint, bool isLevel);
};

namespace Ui {
class MachineInfo {
public:
    uint8_t pad[0x1c];
    QPushButton *btnFilament;          // 0x1c
};
}

class MachineInfo : public QWidget {
public:
    uint8_t pad0[0x14 - sizeof(QWidget)];
    Ui::MachineInfo *ui;               // 0x14
    SerialObject *m_serial;            // 0x18

    void on_btnFilament_clicked();
    void deleteLogFile(QString filePath);
};

class LoadFilament : public QWidget {
public:
    static const QMetaObject staticMetaObject;
    uint8_t pad0[0x18 - sizeof(QWidget)];
    QTimer *m_timer;                   // 0x18
    SerialObject *m_serial;            // 0x1c
    uint8_t pad1[0x2c - 0x20];
    bool m_isDone;                     // 0x2c
    uint8_t pad2[0x34 - 0x2d];
    int m_step;                        // 0x34

    void closeWidget();
    void initWidget();
};

// UNPROMOTED: FIRMWAREEXE 0x00044b60
// UNPROMOTED_SYMBOL: _ZN10MainWindow11checkAppTipEv
void MainWindow::checkAppTip() {
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    QString msg = MainWindow::staticMetaObject.tr("Please upgrade the slicer software to version V1.7.3 or later.", 0);
    if (ConfirmDialog::instConfirmDialog == NULL) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, msg, ConfirmDialog::staticMetaObject.tr("Ok", 0));
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    }
    ConfirmDialog::instConfirmDialog->setVisible(true);
}

// UNPROMOTED: FIRMWAREEXE 0x0004ba48
// UNPROMOTED_SYMBOL: _ZN10MainWindow19checkWifiDisconnectEv
void MainWindow::checkWifiDisconnect() {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "m_wifi_disconnect: " << m_wifi_disconnect;
}

// UNPROMOTED: FIRMWAREEXE 0x00051c28
// UNPROMOTED_SYMBOL: _ZN10MainWindow10openCameraEv
int MainWindow::openCamera() {
    pthread_mutex_lock(&m_cameraMutex);
    bool busy = m_cameraBusy;
    pthread_mutex_unlock(&m_cameraMutex);
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "camera op busy, ignore";
        sigCameraOpFinished(true, false);
        return -1;
    }
    pthread_mutex_lock(&m_cameraMutex);
    m_cameraBusy = true;
    pthread_mutex_unlock(&m_cameraMutex);

    CameraOpArgs *args = new CameraOpArgs;
    args->self = this;
    args->open = true;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    pthread_t tid = 0;
    int ret = pthread_create(&tid, &attr, cameraOpThread, args);
    if (ret != 0) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "create pthread error";
        delete args;
        pthread_mutex_lock(&m_cameraMutex);
        m_cameraBusy = false;
        pthread_mutex_unlock(&m_cameraMutex);
        return -1;
    }
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x0019e93c
// SYMBOL: _ZN11MachineInfo22on_btnFilament_clickedEv
void MachineInfo::on_btnFilament_clicked() {
    if (getConfigFile()->configFile()->getRightFilamentDetect()) {
        ui->btnFilament->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(false);
        m_serial->setRightFilamentDetect(false);
    } else {
        ui->btnFilament->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
        getConfigFile()->configFile()->setRightFilamentDetect(true);
        m_serial->setRightFilamentDetect(true);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0019ca58
// UNPROMOTED_SYMBOL: _ZN11MachineInfo13deleteLogFileE7QString
void MachineInfo::deleteLogFile(QString filePath) {
    QFileInfo info(filePath);
    if (info.exists() && info.isFile()) {
        QString cmd = QString::fromAscii("rm ");
        cmd += filePath;
        system(cmd.toStdString().c_str());
        sync();
    }
}

// UNPROMOTED: FIRMWAREEXE 0x000545ac
// UNPROMOTED_SYMBOL: _ZN10MainWindow17mainEndUncompressE7QStringbbb
void MainWindow::mainEndUncompress(QString filePath, bool isLocalPrint, bool isPrint, bool isLevel) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    emitEndUncompress(filePath, isLocalPrint, isPrint, isLevel);
}

// ADDRESS: FIRMWAREEXE 0x0004bb60
// SYMBOL: _ZN10MainWindow17connectWifiFailedE7QString
void MainWindow::connectWifiFailed(QString ssid) {
    qDebug() << __FUNCTION__ << "ssid: " << ssid;
    m_wifiRetryCount = 0;
    m_connectingSsid = "";
    m_wifi_disconnect = false;
    setWifiNoNetStatus(false);
    if (NetworkWifi::instNetworkWifi) {
        NetworkWifi::instNetworkWifi->changeUIForWIFIConnectFailed(ssid);
    }
    if (GuiderWifi::instGuiderWifi) {
        GuiderWifi::instGuiderWifi->changeUIForWIFIConnectFailed(ssid);
    }
}

// UNPROMOTED: FIRMWAREEXE 0x00052710
// UNPROMOTED_SYMBOL: _ZN10MainWindow24showDynamicWaitingDialogE7QString
void MainWindow::showDynamicWaitingDialog(QString msg) {
    qDebug() << "../source/mainWindow.cpp" << __FUNCTION__;
    if (WaitMovieDialog::instWaitMovieDialog == NULL) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(msg);
        WaitMovieDialog::instWaitMovieDialog->setVisible(true);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(msg);
    }
}

// ADDRESS: FIRMWAREEXE 0x000454b4
// SYMBOL: _ZN10MainWindow9slotCloseEv
void MainWindow::slotClose() {
    QObject::disconnect(ConfirmDialog::instConfirmDialog, "2sigClose()", this, "1slotClose()");
    if (m_appClient) {
        m_appClient->updatePrivateMessage(m_privateMsg1.toStdString(), m_privateMsg2.toStdString());
        m_privateMsg1 = "";
        m_privateMsg2 = "";
    }
}

// UNPROMOTED: FIRMWAREEXE 0x0011b3e0
// UNPROMOTED_SYMBOL: _ZN12LoadFilament11closeWidgetEv
void LoadFilament::closeWidget() {
    if (!m_isDone && m_step != 5) {
        SelectDialog::instSelectDialog = new SelectDialog(
            Icon_Type_1,
            LoadFilament::staticMetaObject.tr("Are you sure to\n cancel load?", 0),
            SelectDialog::staticMetaObject.tr("Yes", 0),
            SelectDialog::staticMetaObject.tr("No", 0));
        if (SelectDialog::instSelectDialog->exec() != 1) {
            return;
        }
        m_timer->stop();
        m_serial->setNozzleHeat(0);
        MainWindow::instMainWindow->setOperationFilament(false);
        if (Print::instPrint == NULL) {
            MainWindow::instMainWindow->setPrinterStatus(false, false);
        }
        initWidget();
        return;
    }
    m_timer->stop();
    m_serial->setNozzleHeat(0);
    if (Print::instPrint == NULL) {
        MainWindow::instMainWindow->setPrinterStatus(false, false);
    }
    MainWindow::instMainWindow->setOperationFilament(false);
    initWidget();
}
