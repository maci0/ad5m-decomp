#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/time.h>

#include <QtCore/QByteArray>
#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

#define RTMP_HEAD_SIZE (sizeof(RTMPPacket) + 18)

struct RTMPChunk;

struct AVal {
    char *av_val;
    int av_len;
};

struct RTMPPacket {
    uint8_t m_headerType;       // +0x00
    uint8_t m_packetType;       // +0x01
    uint8_t m_hasAbsTimestamp;  // +0x02
    int m_nChannel;             // +0x04
    uint32_t m_nTimeStamp;      // +0x08
    int32_t m_nInfoField2;      // +0x0c
    uint32_t m_nBodySize;       // +0x10
    uint32_t m_nBytesRead;      // +0x14
    RTMPChunk *m_chunk;         // +0x18
    char *m_body;               // +0x1c
};

struct RTMP {
    int m_inChunkSize;          // +0x00
    int m_outChunkSize;         // +0x04
    uint8_t pad_08[0x10];
    int32_t m_stream_id;        // +0x18
    uint8_t pad_1c[0xc4];
    struct {
        int sb_socket;          // +0xe0
    } m_sb;
    uint8_t pad_e4[0x4010];
    struct {
        AVal hostname;          // +0x40f4
        uint8_t pad_40fc[0x10];
        AVal playpath;          // +0x410c
        AVal tcUrl;             // +0x4114
        uint8_t pad_411c[0x10];
        AVal app;               // +0x412c
        uint8_t pad_4134[0x62];
        uint16_t port;          // +0x4196
    } Link;
};

struct sps_pps {
    uint8_t *sps;               // +0x00
    uint8_t *pps;               // +0x04
    uint32_t sps_size;          // +0x08
    uint32_t pps_size;          // +0x0c
};

struct x264_t;

struct x264_param_t {
    uint8_t pad_000[0x004];
    int i_threads;              // +0x004 (this+0x01c)
    uint8_t pad_008[0x010];
    int i_sync_lookahead;       // +0x018 (this+0x030)
    int i_width;                // +0x01c (this+0x034)
    int i_height;               // +0x020 (this+0x038)
    int i_csp;                  // +0x024 (this+0x03c)
    int i_level_idc;            // +0x028 (this+0x040)
    int i_frame_total;          // +0x02c (this+0x044)
    uint8_t pad_030[0x030];
    int i_keyint_max;           // +0x060 (this+0x078)
    int i_keyint_min;           // +0x064 (this+0x07c)
    int i_scenecut_threshold;   // +0x068 (this+0x080)
    int b_intra_refresh;        // +0x06c (this+0x084)
    int i_bframe;               // +0x070 (this+0x088)
    int i_bframe_adaptive;      // +0x074 (this+0x08c)
    int i_bframe_bias;          // +0x078 (this+0x090)
    int i_bframe_pyramid;       // +0x07c (this+0x094)
    int b_open_gop;             // +0x080 (this+0x098)
    uint8_t pad_084[0x1ec];
    struct {
        int i_rc_method;        // +0x270 (this+0x288)
        uint8_t pad_274[0x010];
        int i_bitrate;          // +0x284 (this+0x29c)
        uint8_t pad_288[0x00c];
        int i_vbv_max_bitrate;  // +0x294 (this+0x2ac)
        int i_vbv_buffer_size;  // +0x298 (this+0x2b0)
        uint8_t pad_29c[0x01c];
        int i_lookahead;        // +0x2b8 (this+0x2d0)
        uint8_t pad_2bc[0x040];
    } rc;
    int b_repeat_headers;       // +0x2fc (this+0x314)
    int b_annexb;               // +0x300 (this+0x318)
    uint8_t pad_304[0x00c];
    int i_fps_num;              // +0x310 (this+0x328)
    int i_fps_den;              // +0x314 (this+0x32c)
    int i_timebase_num;         // +0x318 (this+0x330)
    int i_timebase_den;         // +0x31c (this+0x334)
    uint8_t pad_320[0x03c];     // total size 0x35c
};

struct x264_nal_t {
    int i_ref_idc;              // +0x00
    int i_type;                 // +0x04
    int b_long_startcode;       // +0x08
    int i_first_mb;             // +0x0c
    int i_last_mb;              // +0x10
    int i_payload;              // +0x14
    uint8_t *p_payload;         // +0x18
    int i_padding;              // +0x1c
};

struct x264_image_t {
    int i_csp;                  // +0x00
    int i_plane;                // +0x04
    int i_stride[4];            // +0x08
    uint8_t *plane[4];          // +0x18
};

struct x264_picture_t {
    int i_type;                 // +0x00
    int i_qpplus1;              // +0x04
    int i_pic_struct;           // +0x08
    int b_keyframe;             // +0x0c
    int64_t i_pts;              // +0x10
    int64_t i_dts;              // +0x18
    void *param;                // +0x20
    x264_image_t img;           // +0x24 -> plane[0] at +0x3c (+0x378+0x3c = +0x3b4)
    uint8_t pad_4c[0x74];       // +0x4c..+0xbf
};

struct AVPacket {
    uint8_t pad_00[0x18];
    uint8_t *data;              // +0x18
    int size;                   // +0x1c
};

struct AVCodec;

struct AVCodecContext {
    uint8_t pad_00[0x5c];
    int width;                  // +0x5c
    int height;                 // +0x60
    uint8_t pad_64[0x0c];
    int pix_fmt;                // +0x70
    uint8_t pad_74[0x28c];
    int thread_count;           // +0x300
};

struct AVFrame {
    uint8_t *data[8];           // +0x00
};

extern "C" {
RTMP *RTMP_Alloc(void);
void RTMP_Init(RTMP *r);
int RTMP_SetupURL(RTMP *r, char *url);
void RTMP_EnableWrite(RTMP *r);
int RTMP_Connect(RTMP *r, void *cp);
int RTMP_ConnectStream(RTMP *r, int seekTime);
int RTMP_IsConnected(RTMP *r);
int RTMP_SendPacket(RTMP *r, RTMPPacket *packet, int queue);
uint32_t RTMP_GetTime(void);
void RTMP_Close(RTMP *r);
void RTMP_Free(RTMP *r);
void RTMP_LogSetCallback(void (*cb)(int, const char *, va_list));
void RTMP_LogSetLevel(int lvl);
int RTMPPacket_Alloc(RTMPPacket *p, uint32_t nSize);

AVPacket *av_packet_alloc(void);
void av_packet_unref(AVPacket *pkt);
void av_packet_free(AVPacket **pkt);
AVCodec *avcodec_find_decoder(int id);
AVCodecContext *avcodec_alloc_context3(const AVCodec *codec);
int avcodec_get_context_defaults3(AVCodecContext *s, const AVCodec *codec);
int avcodec_open2(AVCodecContext *avctx, const AVCodec *codec, void **options);
int avcodec_close(AVCodecContext *avctx);
void avcodec_free_context(AVCodecContext **avctx);
AVFrame *av_frame_alloc(void);
void av_frame_unref(AVFrame *frame);
void av_frame_free(AVFrame **frame);
int avcodec_send_packet(AVCodecContext *avctx, const AVPacket *avpkt);
int avcodec_receive_frame(AVCodecContext *avctx, AVFrame *frame);

void x264_param_default(x264_param_t *param);
int x264_param_default_preset(x264_param_t *param, const char *preset, const char *tune);
x264_t *x264_encoder_open_148(x264_param_t *param);
int x264_encoder_headers(x264_t *h, x264_nal_t **pp_nal, int *pi_nal);
int x264_encoder_encode(x264_t *h, x264_nal_t **pp_nal, int *pi_nal,
                        x264_picture_t *pic_in, x264_picture_t *pic_out);
void x264_encoder_close(x264_t *h);
void x264_picture_init(x264_picture_t *pic);
int x264_picture_alloc(x264_picture_t *pic, int i_csp, int i_width, int i_height);
void x264_picture_clean(x264_picture_t *pic);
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
    int RTMPSendPacket(RTMP *rtmp, RTMPPacket *packet, int queue);
    int sendSpsPacket(sps_pps *sp);
    int sendSetChunkSize(unsigned int chunkSize);
    int sendH264Packet(unsigned char *data, unsigned int size, int bIsKeyFrame, int nTimeStamp);
    int sendVideoByRtmp(unsigned char *data, int nTimeStamp, int size);
    int initMjpeg();
    int X264Init();
    int connectRtmp();

private:
    QString m_streamUrl;                // +0x08
    QByteArray m_field_0c;              // +0x0c
    RTMP *m_rtmp;                       // +0x10
    uint32_t pad_14;                    // +0x14
    x264_param_t m_param;               // +0x18..+0x373
    x264_nal_t *m_nals;                 // +0x374
    x264_picture_t m_picIn;             // +0x378..+0x437
    x264_t *m_x264Enc;                  // +0x438
    uint32_t pad_43c;                   // +0x43c
    sps_pps m_spsPps;                   // +0x440..+0x44f
    uint32_t pad_450;                   // +0x450
    bool m_stopFlag;                    // +0x454
    bool m_isConnect;                   // +0x455
    uint8_t pad_456[2];                 // +0x456..+0x457
    QMutex m_mutex;                     // +0x458
    uint32_t pad_45c;                   // +0x45c
    AVPacket *m_mjpeg_avPkt;            // +0x460
    AVCodec *m_avCodec;                 // +0x464
    AVCodecContext *m_mpeg_avcodecCtx;  // +0x468
    AVFrame *m_YUVFrame;                // +0x46c
    RTMPPacket *m_packet;               // +0x470
};

static QString ICON_PATH;
static const char *__attribute__((used)) s_tu_rtmp_w67_rodata_anchor() { return __func__; }

// CONTEXT-ONLY (already matched: 0x0022666c _ZN11RTMPControl4stopEv)
int RTMPControl::stop() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    m_stopFlag = true;
    return 0;
}

// CONTEXT-ONLY (already matched: 0x00226804 _ZN11RTMPControl12setStreamUrlE7QString)
void RTMPControl::setStreamUrl(QString url) {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    m_streamUrl = url;
}

// CONTEXT-ONLY (already matched: 0x0022699c _ZN11RTMPControl7releaseEv)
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

// CONTEXT-ONLY (already matched: 0x00226b4c _ZN11RTMPControlC1Ev)
RTMPControl::RTMPControl() : m_rtmp(0) {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    RTMP_LogSetCallback(rtmp_log_callback);
    RTMP_LogSetLevel(1);
    m_stopFlag = false;
    setIsConnect(false);
    m_spsPps.sps = 0;
    m_spsPps.pps = 0;
    m_x264Enc = 0;
    m_nals = 0;
    m_mjpeg_avPkt = 0;
    m_avCodec = 0;
    m_mpeg_avcodecCtx = 0;
    m_YUVFrame = 0;
    m_packet = 0;
}

// CONTEXT-ONLY (already matched: 0x00226db4 _ZN11RTMPControl12mjpegReleaseEv)
int RTMPControl::mjpegRelease() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    if (m_YUVFrame) {
        av_frame_unref(m_YUVFrame);
        av_frame_free(&m_YUVFrame);
        m_YUVFrame = 0;
    }
    if (m_mpeg_avcodecCtx) {
        avcodec_close(m_mpeg_avcodecCtx);
        avcodec_free_context(&m_mpeg_avcodecCtx);
        m_avCodec = 0;
        m_mpeg_avcodecCtx = 0;
    }
    if (m_mjpeg_avPkt) {
        av_packet_unref(m_mjpeg_avPkt);
        av_packet_free(&m_mjpeg_avPkt);
        m_mjpeg_avPkt = 0;
    }
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << " end ";
    return 0;
}

// CONTEXT-ONLY (already matched: 0x002275f0 _ZN11RTMPControl11X264ReleaseEv)
int RTMPControl::X264Release() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << " m_isConnectRtmp: " << m_isConnect;
    if (m_packet) {
        free(m_packet);
        m_packet = 0;
    }
    if (m_spsPps.sps) {
        free(m_spsPps.sps);
        m_spsPps.sps = 0;
        m_spsPps.sps_size = 0;
    }
    if (m_spsPps.pps) {
        free(m_spsPps.pps);
        m_spsPps.pps = 0;
        m_spsPps.pps_size = 0;
    }
    if (m_x264Enc) {
        x264_picture_clean(&m_picIn);
        x264_encoder_close(m_x264Enc);
        m_x264Enc = 0;
        m_nals = 0;
    }
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__ << "end";
    return 0;
}

// CONTEXT-ONLY (already matched: 0x00227a20 _ZN11RTMPControlD1Ev)
RTMPControl::~RTMPControl() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    stop();
    release();
    mjpegRelease();
    X264Release();
}

// CONTEXT-ONLY (already matched: 0x00227c18 _ZN11RTMPControl14RTMPSendPacketEP4RTMPP10RTMPPacketi)
int RTMPControl::RTMPSendPacket(RTMP *rtmp, RTMPPacket *packet, int queue) {
    int ret = 0;
    if (m_stopFlag || !packet || !rtmp || !RTMP_IsConnected(rtmp)) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "RTMP send invalid: stop=" << m_stopFlag
                   << " rtmp=" << (rtmp != 0)
                   << " packet=" << (packet != 0);
    } else {
        ret = RTMP_SendPacket(rtmp, packet, queue);
        if (!ret) {
            qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                        << "RTMP_SendPacket failed! size:" << packet->m_nBodySize;
            setIsConnect(false);
        }
    }
    return ret;
}

// CONTEXT-ONLY (already matched: 0x002281ec _ZN11RTMPControl13sendSpsPacketEP7sps_pps)
int RTMPControl::sendSpsPacket(sps_pps *sp) {
    if (m_stopFlag) {
        return 0;
    }
    if (!m_rtmp) {
        return 0;
    }
    if (!m_packet || !sp) {
        return 0;
    }
    if (!RTMP_IsConnected(m_rtmp)) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "RTMP is not connected!";
        setIsConnect(false);
        return 0;
    }
    if (!m_packet) {
        qDebug() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                 << "get packet malloc";
        return 0;
    }
    m_packet->m_body = (char *)m_packet + RTMP_HEAD_SIZE;
    int i = 0;
    m_packet->m_body[i++] = 0x17;
    m_packet->m_body[i++] = 0x00;
    m_packet->m_body[i++] = 0x00;
    m_packet->m_body[i++] = 0x00;
    m_packet->m_body[i++] = 0x00;
    m_packet->m_body[i++] = 0x01;
    m_packet->m_body[i++] = sp->sps[1];
    m_packet->m_body[i++] = sp->sps[2];
    m_packet->m_body[i++] = sp->sps[3];
    m_packet->m_body[i++] = 0xff;
    m_packet->m_body[i++] = 0xe1;
    m_packet->m_body[i++] = (sp->sps_size >> 8) & 0xff;
    m_packet->m_body[i++] = sp->sps_size & 0xff;
    memcpy(&m_packet->m_body[i], sp->sps, sp->sps_size);
    i += sp->sps_size;
    m_packet->m_body[i++] = 0x01;
    m_packet->m_body[i++] = (sp->pps_size >> 8) & 0xff;
    m_packet->m_body[i++] = sp->pps_size & 0xff;
    memcpy(&m_packet->m_body[i], sp->pps, sp->pps_size);
    i += sp->pps_size;

    m_packet->m_headerType = 0x00;
    m_packet->m_packetType = 0x09;
    m_packet->m_hasAbsTimestamp = 0;
    m_packet->m_nBodySize = i;
    m_packet->m_nTimeStamp = 0;
    m_packet->m_nInfoField2 = m_rtmp->m_stream_id;
    m_packet->m_nChannel = 0x06;

    return RTMPSendPacket(m_rtmp, m_packet, 0);
}

// CONTEXT-ONLY (already matched: 0x00228728 _ZN11RTMPControl16sendSetChunkSizeEj)
int RTMPControl::sendSetChunkSize(unsigned int chunkSize) {
    if (!m_rtmp || chunkSize == 0) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "invalid param: rtmp=" << (m_rtmp != 0)
                   << "chunkSize=" << chunkSize;
        return 0;
    }
    RTMPPacket packet;
    char pbuf[22];
    char *body = pbuf + 18;
    body[0] = (chunkSize >> 24) & 0xff;
    body[1] = (chunkSize >> 16) & 0xff;
    body[2] = (chunkSize >> 8) & 0xff;
    body[3] = chunkSize & 0xff;
    packet.m_nChannel = 0x02;
    packet.m_headerType = 0x01;
    packet.m_packetType = 0x01;
    packet.m_nTimeStamp = 0;
    packet.m_nInfoField2 = 0;
    packet.m_hasAbsTimestamp = 0;
    packet.m_body = body;
    packet.m_nBodySize = 4;
    int ret = RTMP_SendPacket(m_rtmp, &packet, 0);
    if (!ret) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "RTMP_SendPacket(Set Chunk Size) failed! chunkSize=" << chunkSize;
        return 0;
    }
    return 1;
}

// CONTEXT-ONLY (not targeted in w86: 0x00228c68 _ZN11RTMPControl14sendH264PacketEPhjii)
int RTMPControl::sendH264Packet(unsigned char *data, unsigned int size, int bIsKeyFrame, int nTimeStamp) {
    (void)nTimeStamp;
    if (m_stopFlag) {
        return 0;
    }
    if (!m_rtmp) {
        return 0;
    }
    if (!data || size == 0) {
        return 0;
    }
    if (!RTMP_IsConnected(m_rtmp)) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "RTMP is not connected!";
        setIsConnect(false);
        return 0;
    }
    RTMPPacket *packet = (RTMPPacket *)malloc(RTMP_HEAD_SIZE + size + 9);
    if (!packet) {
        qDebug() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                 << "get packet malloc";
        return 0;
    }
    static uint32_t timer = 0;
    timer += 66;
    static uint64_t startTime = RTMP_GetTime();

    packet->m_body = (char *)packet + RTMP_HEAD_SIZE;
    int i = 0;
    if (bIsKeyFrame == 1) {
        packet->m_body[i++] = 0x17;
        packet->m_body[i++] = 0x01;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = size >> 24;
        packet->m_body[i++] = size >> 16;
        packet->m_body[i++] = size >> 8;
        packet->m_body[i++] = size;
    } else {
        packet->m_body[i++] = 0x27;
        packet->m_body[i++] = 0x01;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = 0x00;
        packet->m_body[i++] = size >> 24;
        packet->m_body[i++] = size >> 16;
        packet->m_body[i++] = size >> 8;
        packet->m_body[i++] = size;
    }
    memcpy(&packet->m_body[i], data, size);

    packet->m_packetType = 0x09;
    packet->m_nChannel = 0x06;
    packet->m_headerType = 0x00;
    packet->m_hasAbsTimestamp = 0;
    packet->m_nTimeStamp = RTMP_GetTime() - startTime;
    packet->m_nBodySize = size + 9;
    packet->m_nInfoField2 = m_rtmp->m_stream_id;

    int ret = RTMPSendPacket(m_rtmp, packet, 0);
    free(packet);
    return ret;
}

// CONTEXT-ONLY (already matched: 0x00229194 _ZN11RTMPControl15sendVideoByRtmpEPhii)
int RTMPControl::sendVideoByRtmp(unsigned char *data, int nTimeStamp, int size) {
    if (m_stopFlag) {
        return 0;
    }
    if (!m_rtmp) {
        return 0;
    }
    if (!data || size <= 0) {
        return 0;
    }
    if (!RTMP_IsConnected(m_rtmp)) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "rtmp connect error, no connected";
        setIsConnect(false);
        return 0;
    }
    int i_nal = 0;
    m_mjpeg_avPkt->size = size;
    m_mjpeg_avPkt->data = data;
    int ret = avcodec_send_packet(m_mpeg_avcodecCtx, m_mjpeg_avPkt);
    if (ret >= 0) {
        ret = avcodec_receive_frame(m_mpeg_avcodecCtx, m_YUVFrame);
        if (ret >= 0) {
            for (int i = 0; i < 240; i++) {
                memcpy(m_YUVFrame->data[1] + i * 320, m_YUVFrame->data[1] + i * 640, 320);
                memcpy(m_YUVFrame->data[2] + i * 320, m_YUVFrame->data[2] + i * 640, 320);
            }
            memcpy(m_picIn.img.plane[0], m_YUVFrame->data[0], 640 * 480);
            memcpy(m_picIn.img.plane[1], m_YUVFrame->data[1], 320 * 240);
            memcpy(m_picIn.img.plane[2], m_YUVFrame->data[2], 320 * 240);
        }
    }
    x264_picture_t pic_out;
    x264_picture_init(&pic_out);
    ret = x264_encoder_encode(m_x264Enc, &m_nals, &i_nal, &m_picIn, &pic_out);
    if (i_nal > 0 && ret > 0) {
        for (int i = 0; i < i_nal; i++) {
            if (m_nals[i].i_type == 1 || m_nals[i].i_type == 5) {
                ret = sendSpsPacket(&m_spsPps);
                if (ret > 0) {
                    ret = sendH264Packet(m_nals[i].p_payload + 4, m_nals[i].i_payload - 4, 1, nTimeStamp);
                }
            } else {
                ret = sendH264Packet(m_nals[i].p_payload + 4, m_nals[i].i_payload - 4, 0, nTimeStamp);
            }
            if (ret == 0) {
                qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                            << "send H264 packet failed!";
                setIsConnect(false);
                return 0;
            }
        }
    }
    return ret;
}

// CONTEXT-ONLY (already matched: 0x00229708 _ZN11RTMPControl9initMjpegEv)
int RTMPControl::initMjpeg() {
    m_mjpeg_avPkt = av_packet_alloc();
    if (!m_mjpeg_avPkt) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "m_mjpeg_avPkt is NULL";
        return -1;
    }
    m_avCodec = avcodec_find_decoder(7);
    m_mpeg_avcodecCtx = avcodec_alloc_context3(m_avCodec);
    if (!m_mpeg_avcodecCtx) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "m_mpeg_avcodecCtx is NULL";
        return -1;
    }
    avcodec_get_context_defaults3(m_mpeg_avcodecCtx, m_avCodec);
    m_mpeg_avcodecCtx->width = 640;
    m_mpeg_avcodecCtx->height = 480;
    m_mpeg_avcodecCtx->thread_count = 4;
    m_mpeg_avcodecCtx->pix_fmt = 4;
    if (avcodec_open2(m_mpeg_avcodecCtx, m_avCodec, 0) < 0) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "avcodec_open2 failed!";
        return -1;
    }
    m_YUVFrame = av_frame_alloc();
    if (!m_YUVFrame) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "m_YUVFrame is NULL";
        return -1;
    }
    return 0;
}

// UNPROMOTED: FIRMWAREEXE 0x00229ea8
// UNPROMOTED_SYMBOL: _ZN11RTMPControl8X264InitEv
int RTMPControl::X264Init() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    if (m_x264Enc) {
        x264_encoder_close(m_x264Enc);
        m_x264Enc = 0;
    }
    if (m_packet) {
        free(m_packet);
        m_packet = 0;
    }
    x264_param_default(&m_param);
    x264_param_default_preset(&m_param, "ultrafast", "zerolatency");
    m_param.i_threads = 1;
    m_param.i_sync_lookahead = 0;
    m_param.i_width = 640;
    m_param.i_height = 480;
    m_param.i_csp = 1;
    m_param.i_frame_total = 0;
    m_param.i_keyint_max = 15;
    m_param.i_keyint_min = 0;
    m_param.i_bframe = 0;
    m_param.i_bframe_adaptive = 1;
    m_param.i_bframe_pyramid = 0;
    m_param.b_open_gop = 0;
    m_param.rc.i_rc_method = 2;
    m_param.rc.i_bitrate = 512;
    m_param.rc.i_vbv_max_bitrate = 512;
    m_param.rc.i_vbv_buffer_size = 512;
    m_param.rc.i_lookahead = 0;
    m_param.b_repeat_headers = 0;
    m_param.b_annexb = 1;
    m_param.i_fps_num = 15;
    m_param.i_fps_den = 1;
    m_param.i_timebase_num = 1;
    m_param.i_timebase_den = 1000;

    m_x264Enc = x264_encoder_open_148(&m_param);
    if (!m_x264Enc) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "x264_encoder_open failed!";
        return -1;
    }

    x264_picture_init(&m_picIn);
    if (x264_picture_alloc(&m_picIn, 1, 640, 480) < 0) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "x264_picture_alloc failed!";
        x264_encoder_close(m_x264Enc);
        m_x264Enc = 0;
        return -1;
    }

    m_picIn.i_pts = 0;
    int i_nal = 0;
    x264_encoder_headers(m_x264Enc, &m_nals, &i_nal);
    for (unsigned int i = 0; i < i_nal; i++) {
        if (m_nals[i].i_type == 7) {
            if (m_nals[i].i_payload <= 4) {
                qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                           << "SPS data is too short!";
            } else {
                int len = m_nals[i].i_payload - 4;
                m_spsPps.sps = (uint8_t *)malloc(len);
                m_spsPps.sps_size = len;
                memcpy(m_spsPps.sps, m_nals[i].p_payload + 4, len);
            }
        }
        if (m_nals[i].i_type == 8) {
            if (m_nals[i].i_payload <= 4) {
                qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                           << "PPS data is too short!";
            } else {
                int len = m_nals[i].i_payload - 4;
                m_spsPps.pps = (uint8_t *)malloc(len);
                m_spsPps.pps_size = len;
                memcpy(m_spsPps.pps, m_nals[i].p_payload + 4, len);
            }
        }
    }

    m_packet = (RTMPPacket *)malloc(RTMP_HEAD_SIZE + 1024);
    if (!m_packet) {
        qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                    << "m_sps_packet malloc failed!";
        return -1;
    }
    RTMPPacket_Alloc(m_packet, 1024);
    if (initMjpeg() < 0) {
        X264Release();
        return -1;
    }
    sleep(1);
    setIsConnect(true);
    return 0;
}

static inline QString avToQString(const AVal &av) {
    return (!av.av_val || av.av_len <= 0) ? QString() : QString::fromUtf8(av.av_val, av.av_len);
}

// ADDRESS: FIRMWAREEXE 0x0022ab50
// SYMBOL: _ZN11RTMPControl11connectRtmpEv
int RTMPControl::connectRtmp() {
    qCritical() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__;
    m_stopFlag = false;
    m_rtmp = RTMP_Alloc();
    if (!m_rtmp) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "RTMP_Alloc error";
        return -1;
    }
    RTMP_Init(m_rtmp);
    m_field_0c = m_streamUrl.toUtf8();
    RTMP_SetupURL(m_rtmp, m_field_0c.data());
    RTMP_EnableWrite(m_rtmp);
    if (!RTMP_Connect(m_rtmp, 0)) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "RTMP_Connect error";
        return -1;
    }
    if (!RTMP_ConnectStream(m_rtmp, 0)) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "RTMP_ConnectStream error"
                   << "errno:" << errno << "(" << strerror(errno) << ")"
                   << "stream_id:" << m_rtmp->m_stream_id;
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "sent data:"
                   << "url:" << m_streamUrl
                   << "host:" << avToQString(m_rtmp->Link.hostname)
                   << "port:" << m_rtmp->Link.port
                   << "app:" << avToQString(m_rtmp->Link.app)
                   << "playpath:" << avToQString(m_rtmp->Link.playpath)
                   << "tcUrl:" << avToQString(m_rtmp->Link.tcUrl);
        return -1;
    }
    struct timeval tv;
    tv.tv_sec = 2;
    tv.tv_usec = 0;
    if (m_rtmp->m_sb.sb_socket > 0) {
        setsockopt(m_rtmp->m_sb.sb_socket, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        setsockopt(m_rtmp->m_sb.sb_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    }
    if (sendSetChunkSize(4096) == 1) {
        m_rtmp->m_outChunkSize = 4096;
    } else {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "Set Chunk Size failed, keep default chunk size" << 128;
    }
    return 0;
}
