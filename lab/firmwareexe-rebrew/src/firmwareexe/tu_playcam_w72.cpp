#include <stdint.h>
#include <pthread.h>
#include <string>

#include <QtCore/QCoreApplication>
#include <QtCore/QDebug>
#include <QtCore/QEventLoop>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QMetaObject>
#include <QtCore/QPoint>
#include <QtCore/QString>
#include <QtCore/QTime>
#include <QtGui/QDialog>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QImage>
#include <QtGui/QLabel>
#include <QtGui/QPixmap>
#include <QtGui/QToolButton>
#include <QtGui/QWidget>

static const char *__attribute__((used)) s_rodata_anchor() { return __func__; }

static const QString ICON_PATH = ":/res/icon/";

enum Icon_Type {
    Icon_Type_Success = 0,
    ICON_WARN = 1,
    Icon_Type_Error = 2
};

enum AVMediaType {
    AVMEDIA_TYPE_VIDEO = 0
};

enum AVCodecID {
    AV_CODEC_ID_NONE = 0
};

enum AVPixelFormat {
    AV_PIX_FMT_RGB32 = 28
};

#define SWS_BICUBIC 4

struct AVCodec;
struct AVInputFormat;
struct AVDictionary;
struct SwsContext;
struct SwsFilter;

struct AVPacket {
    uint8_t pad0[32];
    int stream_index;
    uint8_t pad1[36];
};

struct AVFrame {
    uint8_t *data[8];
    int linesize[8];
};

struct AVCodecContext {
    uint8_t pad0[8];
    AVMediaType codec_type;
    uint8_t pad1[4];
    AVCodecID codec_id;
    uint8_t pad2[72];
    int width;
    int height;
    uint8_t pad3[12];
    AVPixelFormat pix_fmt;
};

struct AVStream {
    uint8_t pad0[8];
    AVCodecContext *codec;
};

struct AVFormatContext {
    uint8_t pad0[24];
    unsigned int nb_streams;
    AVStream **streams;
};

extern "C" {
void av_register_all(void);
AVFormatContext *avformat_alloc_context(void);
int avformat_open_input(AVFormatContext **ps, const char *url, AVInputFormat *fmt, AVDictionary **options);
int avformat_find_stream_info(AVFormatContext *ic, AVDictionary **options);
void av_dump_format(AVFormatContext *ic, int index, const char *url, int is_output);
int av_read_frame(AVFormatContext *s, AVPacket *pkt);
void av_free_packet(AVPacket *pkt);
AVCodec *avcodec_find_decoder(AVCodecID id);
int avcodec_open2(AVCodecContext *avctx, const AVCodec *codec, AVDictionary **options);
int avcodec_decode_video2(AVCodecContext *avctx, AVFrame *picture, int *got_picture_ptr, const AVPacket *avpkt);
AVFrame *av_frame_alloc(void);
void av_frame_free(AVFrame **frame);
void *av_malloc(size_t size);
void av_free(void *ptr);
int avcodec_close(AVCodecContext *avctx);
void avformat_close_input(AVFormatContext **s);
int av_image_get_buffer_size(AVPixelFormat pix_fmt, int width, int height, int align);
int av_image_fill_arrays(uint8_t *dst_data[4], int dst_linesize[4], const uint8_t *src, AVPixelFormat pix_fmt, int width, int height, int align);
SwsContext *sws_getContext(int srcW, int srcH, AVPixelFormat srcFormat, int dstW, int dstH, AVPixelFormat dstFormat, int flags, SwsFilter *srcFilter, SwsFilter *dstFilter, const double *param);
void sws_freeContext(SwsContext *swsContext);
int sws_scale(SwsContext *c, const uint8_t *const srcSlice[], const int srcStride[], int srcSliceY, int srcSliceH, uint8_t *const dst[], const int dstStride[]);

long long check_free_space(const char *path);
void *pthreadCopyCameraVideo(void *arg);
}

namespace ffsdk {
class FileManager {
public:
    explicit FileManager(const std::string &path);
    ~FileManager();
    const std::string &fileName() const;
    static std::string fileName(const std::string &path);
    static int remove(const std::string &path);
private:
    std::string m_fileName;
    unsigned long m_thread;
};
}

class MainWindow : public QDialog {
public:
    static MainWindow *instMainWindow;
    uint8_t pad_mw[0x1f0 - sizeof(QDialog)];
    bool m_isUsbInserted;
};

class Print {
public:
    static Print *instPrint;
};

class ShowCameraPicture : public QDialog {
public:
    static ShowCameraPicture *instShowCameraPicture;
    void showVideoPage();
};

class ConfirmDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static ConfirmDialog *instConfirmDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    char pad[0x18 - sizeof(QDialog)];
    ConfirmDialog(Icon_Type type, QString text, QString okText, QWidget *parent = 0);
    void setLabelText(Icon_Type icon, QString msg);
};

class AutoCloseDialog : public QDialog {
public:
    static AutoCloseDialog *instAutoCloseDialog;
    char pad[0x1c - sizeof(QDialog)];
    AutoCloseDialog(QString text, int timeout, QWidget *parent = 0);
};

class WaitMovieDialog : public QDialog {
public:
    static WaitMovieDialog *instWaitMovieDialog;
    char pad[0x1c - sizeof(QDialog)];
    WaitMovieDialog(QString text, QWidget *parent = 0);
    void setLabelText(QString text);
};

class SelectDialog : public QDialog {
public:
    static const QMetaObject staticMetaObject;
    static SelectDialog *instSelectDialog;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }
    SelectDialog(Icon_Type icon, QString msg, QString yesText, QString noText, QWidget *parent = 0);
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
    static PlayCameraVideo *instPlayCameraVideo;
    static inline QString tr(const char *s, const char *c = 0) {
        return staticMetaObject.tr(s, c);
    }

    explicit PlayCameraVideo(QString filePath, QWidget *parent = 0);
    virtual ~PlayCameraVideo();

    void on_playBtn_clicked();
    void playVideo();
    void on_exportBtn_clicked();
    void on_delectBtn_clicked();
    void finishPlayVideo(AVFormatContext *pFormatCtx,
                         AVCodecContext *pCodecCtx,
                         AVFrame *pFrame,
                         AVFrame *pFrameRGB,
                         uint8_t *out_buffer,
                         AVPacket *packet,
                         SwsContext *sws_ctx);
    void setEnableBtn(bool enable);
    void delayTime(int msec);
    void copyProcess(int cur, int total);
    void slot_copyFail();
    void slot_copyFinished();
    void copyFail();
    void copyFinished();
    void oneButtonDialogShow(Icon_Type icon, QString msg);
    void on_back_clicked();

    void sig_copyFinished();
    void sig_copyFail();

private:
    QString m_filePath;      // +0x14
    Ui::PlayCameraVideo *ui; // +0x18
};

PlayCameraVideo *PlayCameraVideo::instPlayCameraVideo = 0;

// CONTEXT-ONLY: _ZN15PlayCameraVideo18on_playBtn_clickedEv (0x0017c5ec)
void PlayCameraVideo::on_playBtn_clicked() {
    if (Print::instPrint != 0) {
        QString msg = tr("Printing,operation not allowed.");
        AutoCloseDialog::instAutoCloseDialog = new AutoCloseDialog(msg, 2, 0);
        AutoCloseDialog::instAutoCloseDialog->show();
        return;
    }
    QFileInfo info(m_filePath);
    int kb = info.size() / 1024;
    if (kb <= 30) {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(
            (Icon_Type)1,
            tr("The file corruption !"),
            ConfirmDialog::tr("Ok"),
            0);
        ConfirmDialog::instConfirmDialog->show();
        QCoreApplication::processEvents();
    } else {
        ui->playBtn->hide();
        ui->label->show();
        setEnableBtn(false);
        playVideo();
    }
}

// ADDRESS: FIRMWAREEXE 0x0017ac90
// SYMBOL: _ZN15PlayCameraVideo9playVideoEv
void PlayCameraVideo::playVideo() {
    AVFormatContext *pFormatCtx = NULL;
    AVCodecContext *pCodecCtx = NULL;
    AVCodec *pCodec = NULL;
    AVFrame *pFrame = NULL;
    AVFrame *pFrameRGB = NULL;
    uint8_t *out_buffer = NULL;
    AVPacket *packet = NULL;
    SwsContext *sws_ctx = NULL;
    int got_picture = 0;
    int videoStream = -1;

    av_register_all();
    pFormatCtx = avformat_alloc_context();
    if (avformat_open_input(&pFormatCtx, m_filePath.toStdString().c_str(), NULL, NULL) != 0) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Couldn't open input stream.";
        goto finish;
    }

    if (avformat_find_stream_info(pFormatCtx, NULL) < 0) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Couldn't find stream information.";
        goto finish;
    }

    for (int i = 0; i < pFormatCtx->nb_streams; i++) {
        if (pFormatCtx->streams[i]->codec->codec_type == AVMEDIA_TYPE_VIDEO) {
            videoStream = i;
            break;
        }
    }
    if (videoStream == -1) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Didn't find a video stream.";
        goto finish;
    }
    pCodecCtx = pFormatCtx->streams[videoStream]->codec;
    pCodec = avcodec_find_decoder(pCodecCtx->codec_id);
    if (pCodec == NULL) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Codec not found.";
        goto finish;
    }

    if (avcodec_open2(pCodecCtx, pCodec, NULL) < 0) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Could not open codec.";
        goto finish;
    }

    pFrame = av_frame_alloc();
    pFrameRGB = av_frame_alloc();
    out_buffer = (uint8_t *)av_malloc(av_image_get_buffer_size(AV_PIX_FMT_RGB32, pCodecCtx->width, pCodecCtx->height, 1));
    if (!out_buffer) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "av_malloc out_buffer failed.";
        goto finish;
    }

    av_image_fill_arrays(pFrameRGB->data, pFrameRGB->linesize, out_buffer, AV_PIX_FMT_RGB32, pCodecCtx->width, pCodecCtx->height, 1);

    packet = (AVPacket *)av_malloc(sizeof(AVPacket));
    if (!packet) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "av_malloc packet failed.";
        goto finish;
    }

    qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "--------------- File Information ----------------";
    av_dump_format(pFormatCtx, 0, m_filePath.toStdString().c_str(), 0);
    qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "-------------------------------------------------";

    sws_ctx = sws_getContext(pCodecCtx->width, pCodecCtx->height, pCodecCtx->pix_fmt, pCodecCtx->width, pCodecCtx->height, AV_PIX_FMT_RGB32, SWS_BICUBIC, NULL, NULL, NULL);
    if (!sws_ctx) {
        qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "sws_getContext failed.";
        goto finish;
    }

    while (av_read_frame(pFormatCtx, packet) >= 0) {
        if (packet->stream_index == videoStream) {
            int ret = avcodec_decode_video2(pCodecCtx, pFrame, &got_picture, packet);
            if (ret < 0) {
                qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "Decode Error.";
                goto finish;
            }
            if (got_picture) {
                sws_scale(sws_ctx, (const uint8_t *const *)pFrame->data, pFrame->linesize, 0, pCodecCtx->height, pFrameRGB->data, pFrameRGB->linesize);
                QImage img((uchar *)pFrameRGB->data[0], pCodecCtx->width, pCodecCtx->height, QImage::Format_RGB32);
                ui->label->setPixmap(QPixmap::fromImage(img).scaled(ui->label->size(), Qt::IgnoreAspectRatio, Qt::FastTransformation));
                delayTime(40);
            }
        }
        av_free_packet(packet);
    }

    qCritical() << "../source/dialog/playCameraVideo.cpp" << __FUNCTION__ << "play video finished";

finish:
    finishPlayVideo(pFormatCtx, pCodecCtx, pFrame, pFrameRGB, out_buffer, packet, sws_ctx);
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo20on_exportBtn_clickedEv (0x0017a6bc)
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

// CONTEXT-ONLY: _ZN15PlayCameraVideo20on_delectBtn_clickedEv (0x0017a084)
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

// CONTEXT-ONLY: _ZN15PlayCameraVideoC2E7QStringP7QWidget (0x0017986c)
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

// CONTEXT-ONLY: _ZN15PlayCameraVideo15finishPlayVideoEP15AVFormatContextP14AVCodecContextP7AVFrameS5_PhP8AVPacketP10SwsContext (0x00178a40)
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

// CONTEXT-ONLY: _ZN15PlayCameraVideoD2Ev (0x0017885c)
PlayCameraVideo::~PlayCameraVideo() {
    qCritical() << "../source/dialog/playCameraVideo.cpp" << "~PlayCameraVideo";
    instPlayCameraVideo = 0;
    delete ui;
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo12setEnableBtnEb (0x0017882c)
void PlayCameraVideo::setEnableBtn(bool enable) {
    ui->delectBtn->setEnabled(enable);
    ui->exportBtn->setEnabled(enable);
    ui->playBtn->setEnabled(enable);
    ui->back->setEnabled(enable);
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo9delayTimeEi (0x001787f4)
void PlayCameraVideo::delayTime(int msec) {
    QTime dieTime = QTime::currentTime().addMSecs(msec);
    while (QTime::currentTime() < dieTime) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 100);
    }
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo11copyProcessEii (0x001787f0)
void PlayCameraVideo::copyProcess(int, int) {
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo13slot_copyFailEv (0x00178788)
void PlayCameraVideo::slot_copyFail() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(Icon_Type_Error, tr("Copy failed, please try again."));
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo17slot_copyFinishedEv (0x00178720)
void PlayCameraVideo::slot_copyFinished() {
    if (WaitMovieDialog::instWaitMovieDialog) {
        WaitMovieDialog::instWaitMovieDialog->close();
        WaitMovieDialog::instWaitMovieDialog = 0;
    }
    oneButtonDialogShow(Icon_Type_Success, tr("Copied"));
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo8copyFailEv (0x0017871c)
void PlayCameraVideo::copyFail() {
    sig_copyFail();
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo12copyFinishedEv (0x00178718)
void PlayCameraVideo::copyFinished() {
    sig_copyFinished();
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo19oneButtonDialogShowE9Icon_Type7QString (0x001785ec)
void PlayCameraVideo::oneButtonDialogShow(Icon_Type icon, QString msg) {
    if (ConfirmDialog::instConfirmDialog != 0) {
        ConfirmDialog::instConfirmDialog->setLabelText(icon, msg);
    } else {
        ConfirmDialog::instConfirmDialog = new ConfirmDialog(icon, QString(msg), ConfirmDialog::tr("Ok"), 0);
    }
    ConfirmDialog::instConfirmDialog->show();
    repaint();
    QCoreApplication::processEvents();
}

// CONTEXT-ONLY: _ZN15PlayCameraVideo15on_back_clickedEv (0x001785e8)
void PlayCameraVideo::on_back_clicked() {
    close();
}
