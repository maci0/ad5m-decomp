#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include <QtCore/QDebug>
#include <QtCore/QMutex>
#include <QtCore/QObject>
#include <QtCore/QString>

#define RTMP_HEAD_SIZE (sizeof(RTMPPacket) + 18)

struct RTMPChunk;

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
    uint8_t pad_00[0x18];
    int32_t m_stream_id;        // +0x18
};

struct sps_pps {
    uint8_t *sps;               // +0x00
    uint8_t *pps;               // +0x04
    uint32_t sps_size;          // +0x08
    uint32_t pps_size;          // +0x0c
};

struct x264_t;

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
int RTMP_IsConnected(RTMP *r);
int RTMP_SendPacket(RTMP *r, RTMPPacket *packet, int queue);
uint32_t RTMP_GetTime(void);

AVPacket *av_packet_alloc(void);
AVCodec *avcodec_find_decoder(int id);
AVCodecContext *avcodec_alloc_context3(const AVCodec *codec);
int avcodec_get_context_defaults3(AVCodecContext *s, const AVCodec *codec);
int avcodec_open2(AVCodecContext *avctx, const AVCodec *codec, void **options);
AVFrame *av_frame_alloc(void);
int avcodec_send_packet(AVCodecContext *avctx, const AVPacket *avpkt);
int avcodec_receive_frame(AVCodecContext *avctx, AVFrame *frame);

void x264_picture_init(x264_picture_t *pic);
int x264_encoder_encode(x264_t *h, x264_nal_t **pp_nal, int *pi_nal,
                        x264_picture_t *pic_in, x264_picture_t *pic_out);
}

class RTMPControl : public QObject {
public:
    inline void setIsConnect(bool v) {
        m_mutex.lock();
        m_isConnect = v;
        m_mutex.unlock();
    }

    int RTMPSendPacket(RTMP *rtmp, RTMPPacket *packet, int queue);
    int sendSpsPacket(sps_pps *sp);
    int sendSetChunkSize(unsigned int chunkSize);
    int sendH264Packet(unsigned char *data, unsigned int size, int bIsKeyFrame, int nTimeStamp);
    int sendVideoByRtmp(unsigned char *data, int nTimeStamp, int size);
    int initMjpeg();

private:
    QString m_streamUrl;        // +0x08
    QByteArray m_field_0c;      // +0x0c
    RTMP *m_rtmp;               // +0x10
    uint8_t pad_14[0x360];      // +0x14..+0x373
    x264_nal_t *m_nals;         // +0x374
    x264_picture_t m_picIn;     // +0x378..+0x437
    x264_t *m_x264Enc;          // +0x438
    uint32_t pad_43c;           // +0x43c
    sps_pps m_spsPps;           // +0x440..+0x44f
    uint32_t pad_450;           // +0x450
    bool m_stopFlag;            // +0x454
    bool m_isConnect;           // +0x455
    uint8_t pad_456[2];         // +0x456..+0x457
    QMutex m_mutex;             // +0x458
    uint32_t pad_45c;           // +0x45c
    AVPacket *m_mjpeg_avPkt;    // +0x460
    AVCodec *m_avCodec;         // +0x464
    AVCodecContext *m_mpeg_avcodecCtx; // +0x468
    AVFrame *m_YUVFrame;        // +0x46c
    RTMPPacket *m_packet;       // +0x470
};

static QString ICON_PATH;
static const char *__attribute__((used)) s_rtmp_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00227c18
// SYMBOL: _ZN11RTMPControl14RTMPSendPacketEP4RTMPP10RTMPPacketi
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

// ADDRESS: FIRMWAREEXE 0x002281ec
// SYMBOL: _ZN11RTMPControl13sendSpsPacketEP7sps_pps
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

// UNPROMOTED: FIRMWAREEXE 0x00228728
// UNPROMOTED_SYMBOL: _ZN11RTMPControl16sendSetChunkSizeEj
int RTMPControl::sendSetChunkSize(unsigned int chunkSize) {
    if (!m_rtmp || chunkSize == 0) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "invalid param: rtmp=" << (m_rtmp != 0)
                   << "chunkSize=" << chunkSize;
        return 0;
    }
    RTMPPacket packet;
    char body[4];
    body[0] = (chunkSize >> 24) & 0xff;
    body[1] = (chunkSize >> 16) & 0xff;
    body[2] = (chunkSize >> 8) & 0xff;
    body[3] = chunkSize & 0xff;
    packet.m_headerType = 0x01;
    packet.m_packetType = 0x01;
    packet.m_hasAbsTimestamp = 0;
    packet.m_nChannel = 0x02;
    packet.m_nTimeStamp = 0;
    packet.m_nInfoField2 = 0;
    packet.m_nBodySize = 4;
    packet.m_body = body;
    int ret = RTMP_SendPacket(m_rtmp, &packet, 0);
    if (!ret) {
        qWarning() << "../source/videoStreamer/RTMPControl.cpp" << __FUNCTION__
                   << "RTMP_SendPacket(Set Chunk Size) failed! chunkSize=" << chunkSize;
        return 0;
    }
    return 1;
}

// UNPROMOTED: FIRMWAREEXE 0x00228c68
// UNPROMOTED_SYMBOL: _ZN11RTMPControl14sendH264PacketEPhjii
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

// ADDRESS: FIRMWAREEXE 0x00229194
// SYMBOL: _ZN11RTMPControl15sendVideoByRtmpEPhii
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

// ADDRESS: FIRMWAREEXE 0x00229708
// SYMBOL: _ZN11RTMPControl9initMjpegEv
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
