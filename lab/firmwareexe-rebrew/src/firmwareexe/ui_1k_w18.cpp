#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_TYPE_0 = 0,
    ICON_TYPE_1 = 1,
    ICON_TYPE_2 = 2
};

class ConfirmDialog : public QDialog {
public:
    static ConfirmDialog *instConfirmDialog;
    ConfirmDialog(Icon_Type icon, QString msg, QString btn, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    WaitMovieDialog(QString msg, QWidget *parent = 0);
    void setLabelText(QString msg);
};

class MainWindowMI : public QWidget {
public:
    static MainWindowMI *instMainWindow;
    uint8_t pad_14[0x1a9 - 0x14];
    bool m_bUsbExist; // +0x1a9
    QString getMainNetworkIp();
};

extern void *pthreadCopyLogs(void *);
extern void *pthreadUploadLogs(void *);

class MachineInfo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    void on_btnLogs_clicked();
    void on_btnUpload_clicked();
};

// UNPROMOTED: 0x001a15a8
// UNPROMOTED_SYMBOL: _ZN11MachineInfo18on_btnLogs_clickedEv
void MachineInfo::on_btnLogs_clicked() {
    if (!MainWindowMI::instMainWindow->m_bUsbExist) {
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

#include <QtCore/QTimer>

enum APIType { API_0 = 0, API_1 = 1 };

class SerialObjectGLP : public QObject {
public:
    QString sendGcodeCmd(QString cmd, bool wait = true, APIType api = API_0, bool a = false, bool b = false);
    void homeManager(bool x, bool y, bool z);
};

class Ui_GuiderLevelPrint {
public:
    void *pad_00[12];    // +0x00..0x2f
    QWidget *w30;        // +0x30
    QWidget *w34;        // +0x34
    QWidget *w38;        // +0x38
    QWidget *w3c;        // +0x3c
    QWidget *w40;        // +0x40
    QWidget *w44;        // +0x44
    void *pad_48;        // +0x48
    QWidget *w4c;        // +0x4c
    QWidget *w50;        // +0x50
};

class GuiderLevelPrint : public QDialog {
public:
    Ui_GuiderLevelPrint *ui;  // +0x14
    SerialObjectGLP *m_serial;// +0x18
    uint8_t pad_1c[0x15c - 0x1c];
    bool m_15c;               // +0x15c
    bool m_15d;               // +0x15d
    uint8_t pad_15e[0x164 - 0x15e];
    bool m_164;               // +0x164

    void homeFirst();
    void startTestShaper();
};

// ADDRESS: FIRMWAREEXE 0x00192d10
// SYMBOL: _ZN16GuiderLevelPrint9homeFirstEv
void GuiderLevelPrint::homeFirst() {
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__;
    m_serial->sendGcodeCmd("BED_MESH_CLEAR", true, API_0, false, false);
    m_serial->homeManager(true, true, true);
    m_serial->sendGcodeCmd("M400", true, API_0, false, false);
    ui->w34->setStyleSheet("background-image: url(:/res/icon/home/levelF.png);");
    ui->w40->setStyleSheet("background-image: url(:/res/icon/home/step2.png);");
    ui->w38->setStyleSheet("background-image: url(:/res/icon/home/step3.png);");
    ui->w4c->setStyleSheet("background-image: url(:/res/icon/home/step4.png);");
    ui->w44->setStyleSheet("font:20px;border:0px;color:#288C5D");
    ui->w30->setStyleSheet("font:20px;border:0px;color:#FFFFFF;");
    ui->w3c->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    ui->w50->setStyleSheet("font:20px;border:0px;color:rgba(255,255,255,95);");
    m_15c = false;
    m_15d = false;
    m_164 = true;
    QTimer::singleShot(100, this, "1doZCalibrationShowUI()");
}

extern void *pthreadTestShaper(void *);

// ADDRESS: FIRMWAREEXE 0x001936b8
// SYMBOL: _ZN16GuiderLevelPrint15startTestShaperEv
void GuiderLevelPrint::startTestShaper() {
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 1024 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadTestShaper, this);
    if (ret != 0) {
        qCritical() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/guider/guiderLevelPrint.cpp" << __func__ << "pthread size: " << (unsigned int)stacksize;
    pthread_detach(pid);
}

// UNPROMOTED: 0x001a0100
// UNPROMOTED_SYMBOL: _ZN11MachineInfo20on_btnUpload_clickedEv
void MachineInfo::on_btnUpload_clicked() {
    if (MainWindowMI::instMainWindow->getMainNetworkIp().trimmed().isEmpty()) {
        if (ConfirmDialog::instConfirmDialog != NULL) {
            ConfirmDialog::instConfirmDialog->setLabelText(ICON_TYPE_1, tr("Please connect to\nthe network"));
        } else {
            ConfirmDialog::instConfirmDialog = new ConfirmDialog(ICON_TYPE_1, tr("Please connect to\nthe network"), tr("Ok"), NULL);
        }
        ConfirmDialog::instConfirmDialog->show();
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog != NULL) {
        WaitMovieDialog::instWaitMovieDialog->setLabelText("Uploading logs,please wait...");
    } else {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Uploading logs,please wait..."), NULL);
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t pid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 256 * 1024);
    int ret = pthread_create(&pid, &attr, pthreadUploadLogs, this);
    if (ret != 0) {
        qCritical() << "../source/UI/machineInfo.cpp" << __func__ << "create pthread error";
    }
    size_t stacksize = 0;
    pthread_attr_getstacksize(&attr, &stacksize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/UI/machineInfo.cpp" << __func__ << "pthread size: " << (unsigned int)stacksize;
}
