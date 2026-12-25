#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>
#include <QtCore/QObject>
#include <QtCore/QString>
#include <QtCore/QTimer>
#include <QtGui/QDialog>
#include <QtGui/QIcon>
#include <QtGui/QLabel>
#include <QtGui/QMainWindow>
#include <QtGui/QPushButton>
#include <QtGui/QTabWidget>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>
#include <stdint.h>

static const QString ICON_PATH = ":/res/icon/";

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

#include <QtCore/QScopedPointer>

class CameraFacade : public QObject {
public:
    explicit CameraFacade();
    static ffsdk::Mutex s_mutex;
    static QScopedPointer<CameraFacade> s_inst;
    static CameraFacade *getInstance() {
        if (s_inst.isNull()) {
            ffsdk::MutexLocker locker(&s_mutex);
            if (s_inst.isNull()) {
                s_inst.reset(new CameraFacade());
            }
        }
        return s_inst.data();
    }
    bool getCameraRunning();
private:
    uint8_t pad[0xa0 - sizeof(QObject)];
};

class Config {
public:
    void setCameraVideoStatus(bool status);
};

class GetConfigFile {
public:
    Config *configFile();
};

GetConfigFile *getConfigFile();

class WaitMovieDialog : public QDialog {
public:
    uint8_t pad[0x28 - sizeof(QDialog)];
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    static WaitMovieDialog *instWaitMovieDialog;
};

class MainWindow : public QMainWindow {
public:
    static MainWindow *instMainWindow;
    bool isCameraOpBusy();
    void closeCamera();
    void openCamera();
};

struct Ui_Settings {
    uint8_t pad_00[0x1b0];
    QToolButton *cameraSwitch;   // +0x1b0
    QToolButton *videoSwitch;    // +0x1b4
};

class Settings : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    uint8_t pad_14[0x04];            // +0x14
    Ui_Settings *ui;                 // +0x18
    QTimer *m_timer;                 // +0x1c
    int m_moveStep;                  // +0x20
    bool m_cameraStatus;             // +0x24
    bool m_cameraVideoStatus;        // +0x25
    uint8_t pad_26[0x1f1 - 0x26];
    bool m_isCameraInit;             // +0x1f1
    bool m_cameraOpenRequested;      // +0x1f2
    uint8_t pad_1f3;                 // +0x1f3
    QMutex m_cameraMutex;            // +0x1f4

    void on_camera_clicked();
};

// UNPROMOTED: near-miss, not verified: FIRMWAREEXE 0x00078980
// UNPROMOTED-SYMBOL: _ZN8Settings17on_camera_clickedEv
void Settings::on_camera_clicked() {
    m_cameraMutex.lock();
    if (m_isCameraInit) {
        m_cameraMutex.unlock();
        return;
    }
    if (MainWindow::instMainWindow->isCameraOpBusy()) {
        m_cameraMutex.unlock();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == 0) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Please wait..."));
        WaitMovieDialog::instWaitMovieDialog->show();
    }
    show();
    if (CameraFacade::getInstance()->getCameraRunning()) {
        m_cameraStatus = false;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->closeCamera();
        ui->cameraSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
        m_cameraVideoStatus = false;
        m_cameraOpenRequested = false;
        getConfigFile()->configFile()->setCameraVideoStatus(false);
        ui->videoSwitch->setIcon(QIcon(ICON_PATH + "OFF.png"));
    } else {
        m_cameraStatus = true;
        m_isCameraInit = true;
        ui->cameraSwitch->setEnabled(false);
        MainWindow::instMainWindow->openCamera();
    }
    QTimer::singleShot(2000, this, SLOT(closeWaitDialog()));
    m_cameraMutex.unlock();
}
