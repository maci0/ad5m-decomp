#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <unistd.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

struct RTMP;
struct AVFrame;
struct AVCodecContext;
struct AVPacket;
struct x264_t;
struct x264_picture_t;

extern "C" {
int RTMP_IsConnected(RTMP *r);
void RTMP_Close(RTMP *r);
void RTMP_Free(RTMP *r);
void RTMP_LogSetCallback(void (*cb)(int, const char *, va_list));
void RTMP_LogSetLevel(int lvl);
void av_frame_unref(AVFrame *frame);
void av_frame_free(AVFrame **frame);
int avcodec_close(AVCodecContext *avctx);
void avcodec_free_context(AVCodecContext **avctx);
void av_packet_unref(AVPacket *pkt);
void av_packet_free(AVPacket **pkt);
void x264_picture_clean(x264_picture_t *pic);
void x264_encoder_close(x264_t *h);
}

void rtmp_log_callback(int level, const char *fmt, va_list args);

class RTMPControl : public QObject {
public:
    RTMPControl();
    virtual ~RTMPControl();

    inline void setIsConnect(bool v) {
        m_mutex.lock();
        m_isConnect = v;
        m_mutex.unlock();
    }

    int stop();
    void setStreamUrl(QString url);
    void release();
    int mjpegRelease();
    int X264Release();

private:
    QString m_streamUrl;        // +0x08
    QByteArray m_field_0c;      // +0x0c
    RTMP *m_rtmp;               // +0x10
    uint8_t pad_14[0x360];      // +0x14..+0x373
    void *m_field_374;          // +0x374
    uint8_t m_x264Pic[0xc0];    // +0x378..+0x437
    x264_t *m_x264Enc;          // +0x438
    uint32_t pad_43c;           // +0x43c
    void *m_spsBuf;             // +0x440
    void *m_ppsBuf;             // +0x444
    int m_spsLen;               // +0x448
    int m_ppsLen;               // +0x44c
    uint32_t pad_450;           // +0x450
    bool m_stopFlag;            // +0x454
    bool m_isConnect;           // +0x455
    uint8_t pad_456[2];         // +0x456..+0x457
    QMutex m_mutex;             // +0x458
    uint32_t pad_45c;           // +0x45c
    AVPacket *m_avPacket;       // +0x460
    void *m_avCodec;            // +0x464
    AVCodecContext *m_avCtx;    // +0x468
    AVFrame *m_avFrame;         // +0x46c
    void *m_yuvBuf;             // +0x470
};

// ADDRESS: FIRMWAREEXE 0x0022666c
// SYMBOL: _ZN11RTMPControl4stopEv
int RTMPControl::stop() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    m_stopFlag = true;
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00226804
// SYMBOL: _ZN11RTMPControl12setStreamUrlE7QString
void RTMPControl::setStreamUrl(QString url) {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    m_streamUrl = url;
}

// ADDRESS: FIRMWAREEXE 0x0022699c
// SYMBOL: _ZN11RTMPControl7releaseEv
void RTMPControl::release() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    if (m_rtmp) {
        if (RTMP_IsConnected(m_rtmp)) {
            RTMP_Close(m_rtmp);
            sleep(1);
        }
        RTMP_Free(m_rtmp);
        m_rtmp = 0;
    }
}

// ADDRESS: FIRMWAREEXE 0x00226b4c
// SYMBOL: _ZN11RTMPControlC1Ev
RTMPControl::RTMPControl() : m_rtmp(0) {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    RTMP_LogSetCallback(rtmp_log_callback);
    RTMP_LogSetLevel(1);
    m_stopFlag = false;
    setIsConnect(false);
    m_spsBuf = 0;
    m_ppsBuf = 0;
    m_x264Enc = 0;
    m_field_374 = 0;
    m_avPacket = 0;
    m_avCodec = 0;
    m_avCtx = 0;
    m_avFrame = 0;
    m_yuvBuf = 0;
}

// ADDRESS: FIRMWAREEXE 0x00226db4
// SYMBOL: _ZN11RTMPControl12mjpegReleaseEv
int RTMPControl::mjpegRelease() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    if (m_avFrame) {
        av_frame_unref(m_avFrame);
        av_frame_free(&m_avFrame);
        m_avFrame = 0;
    }
    if (m_avCtx) {
        avcodec_close(m_avCtx);
        avcodec_free_context(&m_avCtx);
        m_avCodec = 0;
        m_avCtx = 0;
    }
    if (m_avPacket) {
        av_packet_unref(m_avPacket);
        av_packet_free(&m_avPacket);
        m_avPacket = 0;
    }
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << " end ";
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x002275f0
// SYMBOL: _ZN11RTMPControl11X264ReleaseEv
int RTMPControl::X264Release() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << " m_isConnectRtmp: " << m_isConnect;
    if (m_yuvBuf) {
        free(m_yuvBuf);
        m_yuvBuf = 0;
    }
    if (m_spsBuf) {
        free(m_spsBuf);
        m_spsBuf = 0;
        m_spsLen = 0;
    }
    if (m_ppsBuf) {
        free(m_ppsBuf);
        m_ppsBuf = 0;
        m_ppsLen = 0;
    }
    if (m_x264Enc) {
        x264_picture_clean((x264_picture_t *)m_x264Pic);
        x264_encoder_close(m_x264Enc);
        m_x264Enc = 0;
        m_field_374 = 0;
    }
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << "end";
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x00227a20
// SYMBOL: _ZN11RTMPControlD1Ev
RTMPControl::~RTMPControl() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    stop();
    release();
    mjpegRelease();
    X264Release();
}
