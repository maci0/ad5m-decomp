#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#define RTMP_MAX_HEADER_SIZE 18

typedef struct RTMPPacket {
    uint8_t m_headerType;
    uint8_t m_packetType;
    uint8_t m_hasAbsTimestamp;
    int m_nChannel;
    uint32_t m_nTimeStamp;
    int32_t m_nInfoField2;
    uint32_t m_nBodySize;
    uint32_t m_nBytesRead;
    void *m_chunk;
    char *m_body;
} RTMPPacket;

extern void *TreeRemoveKeyIndex(void *aTree, void *key, int index);
extern int __xstat(int ver, const char *filename, void *stat_buf);
extern int __fxstat(int ver, int fildes, void *stat_buf);
extern int __xstat64(int ver, const char *filename, void *stat_buf);

// UNPROMOTED: 0x0039759c
// UNPROMOTED_SYMBOL: TreeRemoveKey
void *TreeRemoveKey(void *aTree, void *key) {
    return TreeRemoveKeyIndex(aTree, key, 0);
}

// UNPROMOTED: 0x0024bac4
// UNPROMOTED_SYMBOL: RTMPPacket_Alloc
int RTMPPacket_Alloc(RTMPPacket *p, uint32_t nSize) {
    char *ptr;
    if (nSize > SIZE_MAX - RTMP_MAX_HEADER_SIZE)
        return 0;
    ptr = (char *)calloc(1, nSize + RTMP_MAX_HEADER_SIZE);
    if (!ptr)
        return 0;
    p->m_body = ptr + RTMP_MAX_HEADER_SIZE;
    p->m_nBytesRead = 0;
    return 1;
}

// ADDRESS: FIRMWAREEXE 0x00397614
// SYMBOL: stat
int stat(const char *path, void *buf) {
    return __xstat(3, path, buf);
}

// ADDRESS: FIRMWAREEXE 0x00397620
// SYMBOL: __fstat
int __fstat(int fd, void *buf) {
    return __fxstat(3, fd, buf);
}

// ADDRESS: FIRMWAREEXE 0x0039762c
// SYMBOL: stat64
int stat64(const char *path, void *buf) {
    return __xstat64(3, path, buf);
}
