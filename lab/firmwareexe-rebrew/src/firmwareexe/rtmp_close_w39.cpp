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

extern "C" {
int RTMP_IsConnected(RTMP *r);
int RTMP_SendPacket(RTMP *r, RTMPPacket *packet, int queue);
uint32_t RTMP_GetTime(void);
}

class RTMPControl : public QObject {
public:
    inline void setIsConnect(bool v) {
        m_mutex.lock();
        m_isConnect = v;
        m_mutex.unlock();
    }

    int RTMPSendPacket(RTMP *rtmp, RTMPPacket *packet, int queue);
    int sendSetChunkSize(unsigned int chunkSize);
    int sendH264Packet(unsigned char *data, unsigned int size, int bIsKeyFrame, int nTimeStamp);

private:
    QString m_streamUrl;        // +0x08
    QByteArray m_field_0c;      // +0x0c
    RTMP *m_rtmp;               // +0x10
    uint8_t pad_14[0x440];      // +0x14..+0x453
    bool m_stopFlag;            // +0x454
    bool m_isConnect;           // +0x455
    uint8_t pad_456[2];         // +0x456..+0x457
    QMutex m_mutex;             // +0x458
    uint32_t pad_45c[5];        // +0x45c..+0x46f
    RTMPPacket *m_packet;       // +0x470
};

static QString ICON_PATH;
static const char *__attribute__((used)) s_rtmp_close_w39_rodata_anchor() { return __func__; }

// ADDRESS: FIRMWAREEXE 0x00228728
// SYMBOL: _ZN11RTMPControl16sendSetChunkSizeEj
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
