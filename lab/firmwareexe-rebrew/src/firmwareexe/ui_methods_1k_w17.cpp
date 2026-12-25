#include <stdint.h>
#include <stdlib.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QDir>
#include <QtCore/QFileInfo>
#include <QtCore/QList>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QCheckBox>
#include <QtGui/QDialog>
#include <QtGui/QGroupBox>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    void *ui;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class ProgressDialog : public QDialog {
public:
    static ProgressDialog *instProgressDialog;
};

class MainWindow : public QWidget {
public:
    static MainWindow *instMainWindow;
    void mainUploadFileList();
    void showPrintWidget(QString fileName, bool flag1, bool flag2, int type);
};

class Ui_ShowFileList {
public:
    uint8_t pad_0[0x7c];
    QGroupBox *groupBox;    // +0x7c
    uint8_t pad_80[0x8c - 0x80];
    QGroupBox *groupBox2;   // +0x8c
};

class ShowFileList : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    QList<QString> m_selectedList;           // +0x14
    uint8_t pad_18[0x32 - 0x18];
    bool m_bSubDir;                          // +0x32
    bool m_bPreBuildCopy;                    // +0x33
    int m_printType;                         // +0x34
    QString m_curPath;                       // +0x38
    bool m_flag3c;                           // +0x3c
    uint8_t pad_3d[0x40 - 0x3d];
    Ui_ShowFileList *ui;                     // +0x40
    uint8_t pad_44[0x74 - 0x44];
    QCheckBox *m_checkBox[6];                // +0x74
    uint8_t pad_8c[0xd8 - 0x8c];
    bool m_bSelectMode;                      // +0xd8

    void slot_copySuccessful();
};

// UNPROMOTED: 0x0006a6fc
// UNPROMOTED_SYMBOL: _ZN12ShowFileList19slot_copySuccessfulEv
void ShowFileList::slot_copySuccessful() {
    qCritical() << "../source/UI/showFileList.cpp" << __FUNCTION__;
    m_selectedList.clear();
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setVisible(false);
    }
    for (int i = 0; i < 6; ++i) {
        m_checkBox[i]->setChecked(false);
    }
    m_bSelectMode = false;
    ui->groupBox->setVisible(true);
    ui->groupBox2->setVisible(false);
    if (ProgressDialog::instProgressDialog != NULL) {
        ProgressDialog::instProgressDialog->close();
        ProgressDialog::instProgressDialog = NULL;
    }
    if (!m_bSubDir) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_2, tr("Copied"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_2, tr("Copied"), tr("Ok"), NULL);
        }
        ConfirmDialog::instConfirmDialog->show();
        QCoreApplication::processEvents();
        MainWindow::instMainWindow->mainUploadFileList();
    } else {
        m_bSubDir = false;
        QString dstPath = QString("/data") + "/" + QFileInfo(m_curPath).fileName();
        qDebug() << "Print from USB name: " << dstPath;
        MainWindow::instMainWindow->showPrintWidget(dstPath, m_flag3c, true, m_printType);
        MainWindow::instMainWindow->mainUploadFileList();
    }
    update();
}

// =========================================================================
// NetworkMode::on_switchMode_clicked (0x1e6540, 862 B)
// =========================================================================
#include <QtCore/QTimer>
#include <QtGui/QIcon>
#include <QtGui/QPushButton>

class Config {
public:
    bool getLanModeStatus();
    void setLanModeStatus(bool on);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();

class ServerListener {
public:
    void setConnectMode(unsigned char mode);
};

class MainWindowNM : public QWidget {
public:
    static MainWindowNM *instMainWindow;
    uint8_t pad_14[0x2d0 - 0x14];
    ServerListener *m_serverListener; // +0x2d0
    void stopOrcaServer();
    void ensureAiliLiveStarted();
    QString getMainNetworkIp();
    void mainCloseAppClient(bool flag);
    void startOrcaServerAlwayOpen();
};

class Ui_NetworkMode {
public:
    uint8_t pad_0[0x10];
    QPushButton *switchMode; // +0x10
    uint8_t pad_14[0x1c - 0x14];
    QWidget *labelTip;       // +0x1c
};

class NetworkMode : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    Ui_NetworkMode *ui; // +0x14
    void on_switchMode_clicked();
};

// ADDRESS: FIRMWAREEXE 0x001e6540
// SYMBOL: _ZN11NetworkMode21on_switchMode_clickedEv
void NetworkMode::on_switchMode_clicked() {
    ui->switchMode->setEnabled(false);
    update();
    if (getConfigFile()->configFile()->getLanModeStatus()) {
        getConfigFile()->configFile()->setLanModeStatus(false);
        ui->switchMode->setIcon(QIcon(ICON_PATH + "settings/network/off.png"));
        ui->labelTip->setEnabled(true);
        reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->m_serverListener->setConnectMode(1);
        reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->stopOrcaServer();
        reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->ensureAiliLiveStarted();
    } else {
        if (reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->getMainNetworkIp().trimmed().isEmpty()) {
            if (ConfirmDialog::instConfirmDialog != NULL) {
                ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, tr("Please connect to\nthe network"));
            } else {
                ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please connect to\nthe network"), tr("Ok"), NULL);
            }
            ConfirmDialog::instConfirmDialog->show();
        } else {
            ui->labelTip->setEnabled(true);
            getConfigFile()->configFile()->setLanModeStatus(true);
            ui->switchMode->setIcon(QIcon(ICON_PATH + "settings/network/on.png"));
            reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->m_serverListener->setConnectMode(0);
            reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->mainCloseAppClient(false);
            reinterpret_cast<MainWindowNM *>(MainWindow::instMainWindow)->startOrcaServerAlwayOpen();
        }
    }
    QTimer::singleShot(2000, this, "1enableSwitch()");
}

// =========================================================================
// MachineInfo::on_btnLogs_clicked (0x1a15a8, 1130 B)
// =========================================================================
#include <pthread.h>

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class MainWindowMI : public QWidget {
public:
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_bUsbExist; // +0x1a9
};

extern void *pthreadCopyLogs(void *);

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void on_btnLogs_clicked();
};

// UNPROMOTED: 0x001a15a8
// UNPROMOTED_SYMBOL: _ZN11MachineInfo18on_btnLogs_clickedEv
void MachineInfo::on_btnLogs_clicked() {
    if (!reinterpret_cast<MainWindowMI *>(MainWindow::instMainWindow)->m_bUsbExist) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please insert USB Disk !"), tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Copying logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadCopyLogs, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stacksize = 0;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __FUNCTION__ << "pthread size: " << (unsigned int)stacksize;
}
