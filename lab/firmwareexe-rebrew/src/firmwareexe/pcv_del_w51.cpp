#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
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

namespace ffsdk {
class FileManager {
public:
    static int remove(const std::string &path);
};
}

class SelectDialog : public QDialog {
public:
    static SelectDialog *instSelectDialog;
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    explicit SelectDialog(Icon_Type icon, QString text, QString yesText, QString noText, QWidget *parent = 0);
    uint8_t pad[0x18 - sizeof(QDialog)];
};

class ShowCameraPicture : public QDialog {
public:
    static ShowCameraPicture *instShowCameraPicture;
    void showVideoPage();
};

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    QString m_filePath; // +0x14
    void *ui;           // +0x18

    void on_delectBtn_clicked();
};

// ADDRESS: FIRMWAREEXE 0x0017a084
// SYMBOL: _ZN15PlayCameraVideo20on_delectBtn_clickedEv
void PlayCameraVideo::on_delectBtn_clicked() {
    if (SelectDialog::instSelectDialog != 0) {
        return;
    }
    SelectDialog::instSelectDialog = new SelectDialog(
        ICON_WARN,
        tr("Delete file ?"),
        SelectDialog::tr("Yes"),
        SelectDialog::tr("No"),
        0);
    if (SelectDialog::instSelectDialog->exec() == QDialog::Accepted) {
        int ret = ffsdk::FileManager::remove(m_filePath.toStdString());
        if (ret != 0) {
            qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "delete error ret : " << ret;
        }
        QFileInfo fileInfo(m_filePath);
        QString bmpPath = QString("/data/camera/video") + "/" + fileInfo.completeBaseName().trimmed() + ".bmp";
        QFile file(bmpPath);
        if (file.exists()) {
            ffsdk::FileManager::remove(bmpPath.toStdString());
        }
        if (ShowCameraPicture::instShowCameraPicture != 0) {
            ShowCameraPicture::instShowCameraPicture->showVideoPage();
        }
        close();
    }
}

static void __attribute__((used)) ctx_remove_file(const QString &s) {
    ffsdk::FileManager::remove(s.toStdString());
}
