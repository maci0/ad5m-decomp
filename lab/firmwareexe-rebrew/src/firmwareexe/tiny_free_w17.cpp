#include <stdint.h>
#include <stdlib.h>
#include <QString>
#include <QReadWriteLock>

// UNPROMOTED: FIRMWAREEXE 0x0024bac4
// UNPROMOTED_SYMBOL: RTMPPacket_Alloc
struct RTMPPacket {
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
};

extern "C" int RTMPPacket_Alloc(RTMPPacket *p, uint32_t nSize) {
    char *ptr;
    if (nSize > (uint32_t)-1 - 18)
        return 0;
    ptr = (char *)calloc(1, nSize + 18);
    if (!ptr)
        return 0;
    p->m_body = ptr + 18;
    p->m_nBytesRead = 0;
    return 1;
}

// UNPROMOTED: FIRMWAREEXE 0x0024bac4
static void _anchor_0024bac4() {}

// Force RTMPPacket_Alloc.part.* split by adding a caller in the same TU:
extern "C" int _rtmp_alloc_caller(RTMPPacket *p) {
    return RTMPPacket_Alloc(p, 128);
}

// __tcf_0 (0x000e5024, 48B): static QString[26] destructor
// __tcf_1 (0x000e5054, 48B): static QString[26] destructor
// __tcf_2 (0x000e5084, 48B): static QString[27] destructor
static QString s_tcf_arr0[26] = {
    QString::fromLatin1("0"), QString::fromLatin1("1"), QString::fromLatin1("2"), QString::fromLatin1("3"),
    QString::fromLatin1("4"), QString::fromLatin1("5"), QString::fromLatin1("6"), QString::fromLatin1("7"),
    QString::fromLatin1("8"), QString::fromLatin1("9"), QString::fromLatin1("a"), QString::fromLatin1("b"),
    QString::fromLatin1("c"), QString::fromLatin1("d"), QString::fromLatin1("e"), QString::fromLatin1("f"),
    QString::fromLatin1("g"), QString::fromLatin1("h"), QString::fromLatin1("i"), QString::fromLatin1("j"),
    QString::fromLatin1("k"), QString::fromLatin1("l"), QString::fromLatin1("m"), QString::fromLatin1("n"),
    QString::fromLatin1("o"), QString::fromLatin1("p")
};

static QString s_tcf_arr1[26] = {
    QString::fromLatin1("0"), QString::fromLatin1("1"), QString::fromLatin1("2"), QString::fromLatin1("3"),
    QString::fromLatin1("4"), QString::fromLatin1("5"), QString::fromLatin1("6"), QString::fromLatin1("7"),
    QString::fromLatin1("8"), QString::fromLatin1("9"), QString::fromLatin1("a"), QString::fromLatin1("b"),
    QString::fromLatin1("c"), QString::fromLatin1("d"), QString::fromLatin1("e"), QString::fromLatin1("f"),
    QString::fromLatin1("g"), QString::fromLatin1("h"), QString::fromLatin1("i"), QString::fromLatin1("j"),
    QString::fromLatin1("k"), QString::fromLatin1("l"), QString::fromLatin1("m"), QString::fromLatin1("n"),
    QString::fromLatin1("o"), QString::fromLatin1("p")
};

static QString s_tcf_arr2[27] = {
    QString::fromLatin1("0"), QString::fromLatin1("1"), QString::fromLatin1("2"), QString::fromLatin1("3"),
    QString::fromLatin1("4"), QString::fromLatin1("5"), QString::fromLatin1("6"), QString::fromLatin1("7"),
    QString::fromLatin1("8"), QString::fromLatin1("9"), QString::fromLatin1("a"), QString::fromLatin1("b"),
    QString::fromLatin1("c"), QString::fromLatin1("d"), QString::fromLatin1("e"), QString::fromLatin1("f"),
    QString::fromLatin1("g"), QString::fromLatin1("h"), QString::fromLatin1("i"), QString::fromLatin1("j"),
    QString::fromLatin1("k"), QString::fromLatin1("l"), QString::fromLatin1("m"), QString::fromLatin1("n"),
    QString::fromLatin1("o"), QString::fromLatin1("p"), QString::fromLatin1("q")
};

// ADDRESS: FIRMWAREEXE 0x000e5024
// SYMBOL: __tcf_0
static void _anchor_000e5024() { (void)s_tcf_arr0; }

// ADDRESS: FIRMWAREEXE 0x000e5054
// SYMBOL: __tcf_1
static void _anchor_000e5054() { (void)s_tcf_arr1; }

// ADDRESS: FIRMWAREEXE 0x000e5084
// SYMBOL: __tcf_2
static void _anchor_000e5084() { (void)s_tcf_arr2; }

void (QReadLocker::*_ref_qrl_unlock)() = &QReadLocker::unlock;
// ADDRESS: FIRMWAREEXE 0x000b17e8
// SYMBOL: _ZN11QReadLocker6unlockEv
static void _anchor_000b17e8() {}

void (QWriteLocker::*_ref_qwl_unlock)() = &QWriteLocker::unlock;
// ADDRESS: FIRMWAREEXE 0x000b1800
// SYMBOL: _ZN12QWriteLocker6unlockEv
static void _anchor_000b1800() {}
