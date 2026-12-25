#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string>

#include <QtCore/QMetaObject>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTextStream>
#include <QtGui/QDialog>
#include <QtGui/QMainWindow>
#include <QtGui/QWidget>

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
    QDebug(QtMsgType t);
    ~QDebug();
    inline QDebug &maybeSpace() { if (stream->space) stream->ts << ' '; return *this; }
    QDebug &operator<<(const char *t);
    inline QDebug &operator<<(char t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(unsigned int t) { stream->ts << t; return maybeSpace(); }
    inline QDebug &operator<<(const QString &t) { stream->ts << '"' << t << '"'; return maybeSpace(); }
};

inline QDebug qDebug() { return QDebug(QtDebugMsg); }
inline QDebug qWarning() { return QDebug(QtWarningMsg); }
inline QDebug qCritical() { return QDebug(QtCriticalMsg); }

static const char *__attribute__((used)) s_main_window_w10_rodata_anchor() { return __func__; }

enum Icon_Type {
    Icon_Type_0 = 0,
    Icon_Type_1 = 1,
    Icon_Type_2 = 2,
    Icon_Type_3 = 3,
    Icon_Type_4 = 4
};

class Config {
public:
    bool getCheckAppFrist();
    void setInternalFilter(bool enable);
    void setExternalFilter(bool enable);
};

class SerialObject {
public:
    void openInternalLoopFan();
    void openExternalLoopFan();
    void closeLoopFan();
};

class Print : public QDialog {
public:
    static Print *instPrint;
};

class Settings : public QDialog {
public:
    static Settings *instSettings;
    void appDoCircleFanControl(std::string internal, std::string external);
    void appDoCalibration(std::string a, std::string b);
};

class GetConfigFile {
public:
    Config *configFile();
};

extern GetConfigFile *getConfigFile();
extern void *cameraOpThread(void *);

struct CameraOpArg {
    void *mainWindow;
    bool open;
};

namespace ffsdk {
class Mutex {
public:
    pthread_mutex_t m_mutex;
    Mutex();
    ~Mutex();
    void lock();
    void unlock();
};
} // namespace ffsdk

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    void *ui; // +0x14 (sizeof(ConfirmDialog) = 0x18)
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
};

class QrencodeApp : public QDialog {
public:
    static QrencodeApp *instQrencodeApp;
    void showExistOutFailed();
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    SerialObject *m_serial;            // +0x14
    uint8_t pad_18[0x28 - 0x18];
    int m_machineStatus;               // +0x28
    uint8_t pad_2c[0x60 - 0x2c];
    ffsdk::Mutex m_statusMutex;        // +0x60 (0x18 -> +0x78)
    ffsdk::Mutex m_calibMutex;         // +0x78 (0x18 -> +0x90)
    uint8_t pad_90[0x174 - 0x90];
    ffsdk::Mutex m_cameraOpMutex;      // +0x174 (0x18 -> +0x18c)
    bool m_cameraOpBusy;               // +0x18c
    uint8_t pad_18d[0x1e4 - 0x18d];
    bool m_wifi_disconnect;            // +0x1e4
    uint8_t pad_1e5[0x1ec - 0x1e5];
    QString m_noticeTitle;             // +0x1ec
    QString m_noticeType;              // +0x1f0

    void sigCameraOpFinished(bool isOpen, bool success);
    void on_settings_clicked();

    int getMainMachineStatus() {
        m_statusMutex.lock();
        int status = m_machineStatus;
        m_statusMutex.unlock();
        return status;
    }

    void checkAppTip();
    void slotPrivateNoticeMsg(QString title, QString type, QString msg);
    void doMainAppDisconnectFailed();
    void mainDoCircleFanControl(std::string internal, std::string external);
    void mainDoCalibration(std::string a, std::string b);
    int openCamera();
};

// UNPROMOTED: near-miss 190/276 B (exact size, ~QString inline/outline swap): FIRMWAREEXE 0x00044b60
// UNPROMOTED-SYMBOL: _ZN10MainWindow11checkAppTipEv
void MainWindow::checkAppTip() {
    if (!getConfigFile()->configFile()->getCheckAppFrist()) {
        return;
    }
    QString msg = tr("Please upgrade the slicer software to version V1.7.3 or later.");
    if (ConfirmDialog::instConfirmDialog == 0) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_1, QString(msg), ConfirmDialog::tr("Ok"), 0);
    } else {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_1, msg);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x000453ac
// SYMBOL: _ZN10MainWindow20slotPrivateNoticeMsgE7QStringS0_S0_
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=10
void MainWindow::slotPrivateNoticeMsg(QString title, QString type, QString msg) {
    m_noticeTitle = title;
    m_noticeType = type;
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_4, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_4, msg, tr("Ok"), NULL);
        ConfirmDialog::instConfirmDialog->show();
    }
    connect(ConfirmDialog::instConfirmDialog, SIGNAL(sigClose()), this, SLOT(slotClose()));
}

// ADDRESS: FIRMWAREEXE 0x0004563c
// SYMBOL: _ZN10MainWindow25doMainAppDisconnectFailedEv
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=10
void MainWindow::doMainAppDisconnectFailed() {
    if (QrencodeApp::instQrencodeApp != NULL) {
        QrencodeApp::instQrencodeApp->showExistOutFailed();
    }
    QString msg = tr("Unbinding failed");
    if (ConfirmDialog::instConfirmDialog != NULL) {
        ConfirmDialog::instConfirmDialog->setLabelText(Icon_Type_3, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(Icon_Type_3, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
}

// ADDRESS: FIRMWAREEXE 0x000489f0
// SYMBOL: _ZN10MainWindow22mainDoCircleFanControlESsSs
// CFLAGS-EXTRA: --param large-unit-insns=100 --param inline-unit-growth=12
void MainWindow::mainDoCircleFanControl(std::string internal, std::string external) {
    if (internal == "open") {
        getConfigFile()->configFile()->setInternalFilter(true);
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->openInternalLoopFan();
    }
    if (external == "open") {
        getConfigFile()->configFile()->setInternalFilter(false);
        getConfigFile()->configFile()->setExternalFilter(true);
        m_serial->openExternalLoopFan();
    }
    if (internal == "close" && external == "close") {
        getConfigFile()->configFile()->setInternalFilter(false);
        getConfigFile()->configFile()->setExternalFilter(false);
        m_serial->closeLoopFan();
    }
    if (Settings::instSettings != NULL) {
        Settings::instSettings->appDoCircleFanControl(internal, external);
    }
}

// UNPROMOTED: near-miss 324/328 B (exact size, r6/r7 swap only): FIRMWAREEXE 0x00058d04
// UNPROMOTED-SYMBOL: _ZN10MainWindow17mainDoCalibrationESsSs
void MainWindow::mainDoCalibration(std::string a, std::string b) {
    m_calibMutex.lock();
    if (Print::instPrint == NULL) {
        if (MainWindow::instMainWindow->getMainMachineStatus() == 0) {
            on_settings_clicked();
            if (Settings::instSettings != NULL) {
                Settings::instSettings->appDoCalibration(a, b);
            }
        }
    }
    m_calibMutex.unlock();
}

// UNPROMOTED: near-miss 215/288 B (exact size, r6/r7 swap + mov.w r8,#1 order): FIRMWAREEXE 0x00051c28
// UNPROMOTED-SYMBOL: _ZN10MainWindow10openCameraEv
int MainWindow::openCamera() {
    m_cameraOpMutex.lock();
    bool busy = m_cameraOpBusy;
    m_cameraOpMutex.unlock();
    if (busy) {
        qDebug() << "../source/mainWindow.cpp" << __FUNCTION__ << "camera op busy, ignore";
        sigCameraOpFinished(true, false);
        return -1;
    }
    m_cameraOpMutex.lock();
    m_cameraOpBusy = true;
    m_cameraOpMutex.unlock();

    CameraOpArg *arg = new CameraOpArg;
    arg->open = true;
    arg->mainWindow = this;

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 0x200000);
    pthread_t tid = 0;
    int ret = pthread_create(&tid, &attr, cameraOpThread, arg);
    if (ret != 0) {
        qCritical() << "../source/mainWindow.cpp" << __FUNCTION__ << "create pthread error";
        delete arg;
        m_cameraOpMutex.lock();
        m_cameraOpBusy = false;
        m_cameraOpMutex.unlock();
        return -1;
    }
    pthread_attr_destroy(&attr);
    pthread_detach(tid);
    return ret;
}
