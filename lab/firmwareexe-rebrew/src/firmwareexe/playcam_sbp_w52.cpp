#include <stdint.h>
#include <string>

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";

struct AVFormatContext;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;
struct SwsContext;

extern "C" {
void sws_freeContext(SwsContext *swsContext);
void av_frame_free(AVFrame **frame);
int avcodec_close(AVCodecContext *avctx);
void avformat_close_input(AVFormatContext **s);
void av_free(void *ptr);
}

namespace ffsdk {
class FileManager {
public:
    explicit FileManager(const std::string &path);
    ~FileManager();
    const std::string &fileName() const;
    static std::string fileName(const std::string &path);
private:
    std::string m_fileName;
    unsigned long m_thread;
};
}

class Ui_ShowBigPicture {
public:
    QWidget *dataWidget;    // +0x00
    QToolButton *exportBtn; // +0x04
    QToolButton *back;      // +0x08
    QToolButton *delectBtn; // +0x0c
    QLabel *label;          // +0x10
    QLabel *fileName;       // +0x14

    void setupUi(QDialog *ShowBigPicture);
};

namespace Ui {
class ShowBigPicture : public Ui_ShowBigPicture {};
}

class ShowBigPicture : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    explicit ShowBigPicture(QString filePath, QWidget *parent = 0);

private:
    QString m_filePath;     // +0x14
    Ui::ShowBigPicture *ui; // +0x18
};

class Ui_PlayCameraVideo {
public:
    QWidget *dataWidget;    // +0x00
    QToolButton *playBtn;   // +0x04
    QToolButton *exportBtn; // +0x08
    QToolButton *back;      // +0x0c
    QLabel *label;          // +0x10
    QLabel *fileName;       // +0x14
    QToolButton *delectBtn; // +0x18

    void setupUi(QDialog *PlayCameraVideo);
};

namespace Ui {
class PlayCameraVideo : public Ui_PlayCameraVideo {};
}

class PlayCameraVideo : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    explicit PlayCameraVideo(QString filePath, QWidget *parent = 0);

    void setEnableBtn(bool enable);
    void finishPlayVideo(AVFormatContext *pFormatCtx,
                         AVCodecContext *pCodecCtx,
                         AVFrame *pFrame,
                         AVFrame *pFrameRGB,
                         uint8_t *out_buffer,
                         AVPacket *packet,
                         SwsContext *sws_ctx);

private:
    QString m_filePath;      // +0x14
    Ui::PlayCameraVideo *ui; // +0x18
};

// ADDRESS: FIRMWAREEXE 0x00178a40
// SYMBOL: _ZN15PlayCameraVideo15finishPlayVideoEP15AVFormatContextP14AVCodecContextP7AVFrameS5_PhP8AVPacketP10SwsContext
void PlayCameraVideo::finishPlayVideo(AVFormatContext *pFormatCtx,
                                      AVCodecContext *pCodecCtx,
                                      AVFrame *pFrame,
                                      AVFrame *pFrameRGB,
                                      uint8_t *out_buffer,
                                      AVPacket *packet,
                                      SwsContext *sws_ctx) {
    if (sws_ctx) {
        sws_freeContext(sws_ctx);
    }
    if (pFrameRGB) {
        av_frame_free(&pFrameRGB);
    }
    if (pFrame) {
        av_frame_free(&pFrame);
    }
    if (pCodecCtx) {
        avcodec_close(pCodecCtx);
    }
    if (pFormatCtx) {
        avformat_close_input(&pFormatCtx);
    }
    if (packet) {
        av_free(packet);
    }
    if (out_buffer) {
        av_free(out_buffer);
    }

    qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "free and close av_frame";

    ui->playBtn->setVisible(true);
    setEnableBtn(true);

    QFileInfo fileInfo(m_filePath);
    QString picPath = QString("/data/camera/video") + "/" + fileInfo.completeBaseName().trimmed() + ".bmp";
    QFile file(picPath);
    if (file.exists()) {
        ui->label->setPixmap(QPixmap(picPath).scaled(ui->label->width(), ui->label->height(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
    } else {
        picPath = ICON_PATH + "G_File.png";
        ui->label->setPixmap(QPixmap(picPath).scaled(ui->label->width(), ui->label->height(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
    }
}

// ADDRESS: FIRMWAREEXE 0x001766bc
// SYMBOL: _ZN14ShowBigPictureC1E7QStringP7QWidget
ShowBigPicture::ShowBigPicture(QString filePath, QWidget *parent)
    : QDialog(parent),
      m_filePath(filePath),
      ui(new Ui::ShowBigPicture) {
    qCritical() << "../source/dialog/showBigPicture.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);

    ui->label->setPixmap(QPixmap(m_filePath).scaled(ui->label->width(), ui->label->height(), Qt::IgnoreAspectRatio, Qt::FastTransformation));

    QString pathCopy = m_filePath;
    ffsdk::FileManager fileManager(pathCopy.toStdString());
    QString strFileName = QString().fromStdString(fileManager.fileName());
    QFont font;
    QFontMetrics fontMetrics(font);
    QFileInfo fileInfo(strFileName);
    QString elided = fontMetrics.elidedText(fileInfo.fileName().trimmed(), Qt::ElideRight, ui->fileName->width());
    ui->fileName->setText(elided);

    update();
    connect(this, SIGNAL(sig_copyFailed()), this, SLOT(slot_copyFailed()));
    connect(this, SIGNAL(sig_copySuccessful()), this, SLOT(slot_copySuccessful()));
}

// ADDRESS: FIRMWAREEXE 0x0017986c
// SYMBOL: _ZN15PlayCameraVideoC2E7QStringP7QWidget
PlayCameraVideo::PlayCameraVideo(QString filePath, QWidget *parent)
    : QDialog(parent),
      m_filePath(filePath),
      ui(new Ui::PlayCameraVideo) {
    qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__;
    ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose, true);
    setWindowFlags(Qt::FramelessWindowHint);
    move(0, 0);

    ui->playBtn->setVisible(true);
    ui->label->setVisible(true);
    setEnableBtn(true);

    QFontMetrics fontMetrics(ui->fileName->font());
    QString name = QString().fromStdString(ffsdk::FileManager::fileName(m_filePath.toStdString()));
    QString elided = fontMetrics.elidedText(name, Qt::ElideRight, ui->fileName->width());
    ui->fileName->setText(elided);

    QFileInfo fileInfo(m_filePath);
    QString picPath = QString("/data/camera/video") + "/" + fileInfo.completeBaseName().trimmed() + ".bmp";
    QFile file(picPath);
    if (file.exists()) {
        ui->label->setPixmap(QPixmap(picPath).scaled(ui->label->width(), ui->label->height(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
    } else {
        picPath = ICON_PATH + "G_File.png";
        ui->label->setPixmap(QPixmap(picPath).scaled(ui->label->width(), ui->label->height(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
    }

    connect(this, SIGNAL(sig_copyFail()), this, SLOT(slot_copyFail()));
    connect(this, SIGNAL(sig_copyFinished()), this, SLOT(slot_copyFinished()));
}
