#include <pthread.h>
#include <stdint.h>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QMetaObject>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

enum Icon_Type {
    ICON_NONE = 0,
    ICON_WARN = 1,
    ICON_OK = 2
};

extern long long check_free_space(const char *path);
extern void *pthreadCopyBigCameraPicture(void *arg);
extern void *pthreadCopyCameraVideo(void *arg);

class MainWindow {
public:
    static MainWindow *instMainWindow;
    uint8_t pad[0x1a9];
    bool m_isUsbInserted; // +0x1a9
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    explicit WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
    uint8_t pad[0x28 - sizeof(QDialog)];
};

class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    QString m_filePath; // +0x14
    void *ui;           // +0x18

    void oneButtonDialogShow(Icon_Type type, QString msg);
    void on_exportBtn_clicked();
};

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    QString m_filePath; // +0x14
    void *ui;           // +0x18

    void oneButtonDialogShow(Icon_Type type, QString msg);
    void on_exportBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x00177840
// SYMBOL: _ZN14ShowBigPicture20on_exportBtn_clickedEv
void ShowBigPicture::on_exportBtn_clicked() {
    if (!MainWindow::instMainWindow->m_isUsbInserted) {
        oneButtonDialogShow(ICON_WARN, tr("Please insert USB Disk !"));
        return;
    }
    QFile file(m_filePath);
    int fileSize = file.size();
    long long freeSize = check_free_space("/media");
    if (freeSize < fileSize) {
        oneButtonDialogShow(ICON_WARN, tr("Insufficient RAM"));
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == 0) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying file..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying file..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadCopyBigCameraPicture, this) != 0) {
        qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
    pthread_detach(tid);
}

// ADDRESS: FIRMWAREEXE 0x0017a6bc
// SYMBOL: _ZN15PlayCameraVideo20on_exportBtn_clickedEv
void PlayCameraVideo::on_exportBtn_clicked() {
    if (!MainWindow::instMainWindow->m_isUsbInserted) {
        oneButtonDialogShow(ICON_WARN, tr("Please insert USB Disk !"));
        return;
    }
    QFile file(m_filePath);
    int fileSize = file.size();
    long long freeSize = check_free_space("/media");
    if (freeSize < fileSize) {
        oneButtonDialogShow(ICON_WARN, tr("Insufficient RAM"));
        return;
    }
    if (WaitMovieDialog::instWaitMovieDialog == 0) {
        WaitMovieDialog::instWaitMovieDialog = new WaitMovieDialog(tr("Copying file..."), 0);
    } else {
        WaitMovieDialog::instWaitMovieDialog->setLabelText(tr("Copying file..."));
    }
    WaitMovieDialog::instWaitMovieDialog->show();
    repaint();
    QCoreApplication::processEvents();
    pthread_t tid = 0;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 2 * 1024 * 1024);
    if (pthread_create(&tid, &attr, pthreadCopyCameraVideo, this) != 0) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "create pthread error";
    }
    size_t stackSize;
    pthread_attr_getstacksize(&attr, &stackSize);
    pthread_attr_destroy(&attr);
    qDebug() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "pthread size: " << stackSize;
    pthread_detach(tid);
}
