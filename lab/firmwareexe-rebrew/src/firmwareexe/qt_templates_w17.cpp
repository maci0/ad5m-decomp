#include <stdint.h>
#include <string>
#include <QList>
#include <QMap>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QXmlStreamAttribute>

struct MainWindowBar {
    int f00;
};

struct MFConfig {
    int f00;
    QString s0;
    QString s1;
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};

struct WifiInfo;
} // namespace WIFINAMESPACE

struct EXCLUDE_OBJECT {
    std::string s0;
    bool b04;
    uint32_t pair08[2];
    bool b10;
    std::string s1;
};

struct thumbnailMgr {
    QString s0;
    QString s1;
    QString s2;
    QString s3;
};

// --- Explicit template instantiations + anchors ---

// QStringList / QList<QString>
template void QList<QString>::append(const QString &);
// ADDRESS: FIRMWAREEXE 0x0003d074
// SYMBOL: _ZN5QListI7QStringE6appendERKS0_
static void _anchor_0003d074() {}

// UNPROMOTED: FIRMWAREEXE 0x000cf9f0
// UNPROMOTED_SYMBOL: _ZN11QStringListD1Ev
static void _anchor_000cf9f0() {
    QStringList sl;
    sl.append(QString());
}

// QList<QPair<std::string, int>>
template QList<QPair<std::string, int> >::~QList();
// ADDRESS: FIRMWAREEXE 0x00043cd8
// SYMBOL: _ZN5QListI5QPairISsiEED1Ev
static void _anchor_00043cd8() {}

template QList<QPair<std::string, int> >::Node *QList<QPair<std::string, int> >::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x000444ac
// SYMBOL: _ZN5QListI5QPairISsiEE18detach_helper_growEii
static void _anchor_000444ac() {}

template void QList<QPair<std::string, int> >::append(const QPair<std::string, int> &);
// ADDRESS: FIRMWAREEXE 0x00044598
// SYMBOL: _ZN5QListI5QPairISsiEE6appendERKS1_
static void _anchor_00044598() {}

// QList<MainWindowBar>
template QList<MainWindowBar>::~QList();
// ADDRESS: FIRMWAREEXE 0x00060974
// SYMBOL: _ZN5QListI13MainWindowBarED1Ev
static void _anchor_00060974() {}

template QList<MainWindowBar>::Node *QList<MainWindowBar>::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x00060b48
// SYMBOL: _ZN5QListI13MainWindowBarE18detach_helper_growEii
static void _anchor_00060b48() {}

template void QList<MainWindowBar>::append(const MainWindowBar &);
// ADDRESS: FIRMWAREEXE 0x00060c10
// SYMBOL: _ZN5QListI13MainWindowBarE6appendERKS0_
static void _anchor_00060c10() {}

// QMap<int, MFConfig>
template QMap<int, MFConfig>::~QMap();
// UNPROMOTED: FIRMWAREEXE 0x00060ac8
// UNPROMOTED_SYMBOL: _ZN4QMapIi8MFConfigED1Ev
static void _anchor_00060ac8() {}

// freeData @ 0x000a212c is a local .isra.13 clone in stock; removing explicit
// instantiation lets ~QMap and detach_helper inline freeData.
// template void QMap<int, MFConfig>::freeData(QMapData *);

template void QMap<int, MFConfig>::detach_helper();
// ADDRESS: FIRMWAREEXE 0x000aa3c0
// SYMBOL: _ZN4QMapIi8MFConfigE13detach_helperEv
static void _anchor_000aa3c0() {}

// QList<QPair<QString, QString>>
template QList<QPair<QString, QString> >::~QList();
// ADDRESS: FIRMWAREEXE 0x0007461c
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EED1Ev
static void _anchor_0007461c() {}

template void QList<QPair<QString, QString> >::clear();
// ADDRESS: FIRMWAREEXE 0x00074640
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE5clearEv
static void _anchor_00074640() {}

template QList<QPair<QString, QString> >::Node *QList<QPair<QString, QString> >::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x000747ac
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE18detach_helper_growEii
static void _anchor_000747ac() {}

template void QList<QPair<QString, QString> >::append(const QPair<QString, QString> &);
// ADDRESS: FIRMWAREEXE 0x000748c0
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE6appendERKS2_
static void _anchor_000748c0() {}

template void QList<QPair<QString, QString> >::detach_helper(int);
// ADDRESS: FIRMWAREEXE 0x000753b8
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE13detach_helperEi
static void _anchor_000753b8() {}

// QVector<QXmlStreamAttribute>
template void QVector<QXmlStreamAttribute>::realloc(int, int);
// UNPROMOTED: FIRMWAREEXE 0x000b2c04
// UNPROMOTED_SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE7reallocEii
static void _anchor_000b2c04() {}

// QList<WIFINAMESPACE::wifi_ap_t>
template QList<WIFINAMESPACE::wifi_ap_t>::~QList();
// UNPROMOTED: FIRMWAREEXE 0x000db9a4
// UNPROMOTED_SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED1Ev
static void _anchor_000db9a4() {}

template QList<WIFINAMESPACE::wifi_ap_t>::Node *QList<WIFINAMESPACE::wifi_ap_t>::detach_helper_grow(int, int);
// UNPROMOTED: FIRMWAREEXE 0x000dbefc
// UNPROMOTED_SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE18detach_helper_growEii
static void _anchor_000dbefc() {}

template void QList<WIFINAMESPACE::wifi_ap_t>::append(const WIFINAMESPACE::wifi_ap_t &);
// ADDRESS: FIRMWAREEXE 0x000dc04c
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE6appendERKS1_
static void _anchor_000dc04c() {}

// QList<WIFINAMESPACE::WifiInfo*>
template QList<WIFINAMESPACE::WifiInfo *>::~QList();
// ADDRESS: FIRMWAREEXE 0x000e47ac
// SYMBOL: _ZN5QListIPN13WIFINAMESPACE8WifiInfoEED1Ev
static void _anchor_000e47ac() {}

template void QList<WIFINAMESPACE::WifiInfo *>::clear();
// ADDRESS: FIRMWAREEXE 0x000e47d0
// SYMBOL: _ZN5QListIPN13WIFINAMESPACE8WifiInfoEE5clearEv
static void _anchor_000e47d0() {}

template void QList<WIFINAMESPACE::WifiInfo *>::append(WIFINAMESPACE::WifiInfo * const &);
// ADDRESS: FIRMWAREEXE 0x000e48ac
// SYMBOL: _ZN5QListIPN13WIFINAMESPACE8WifiInfoEE6appendERKS2_
static void _anchor_000e48ac() {}

// QList<EXCLUDE_OBJECT>
template QList<EXCLUDE_OBJECT>::~QList();
// ADDRESS: FIRMWAREEXE 0x001503e4
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTED1Ev
static void _anchor_001503e4() {}

template void QList<EXCLUDE_OBJECT>::clear();
// ADDRESS: FIRMWAREEXE 0x00150408
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE5clearEv
static void _anchor_00150408() {}

template QList<EXCLUDE_OBJECT>::Node *QList<EXCLUDE_OBJECT>::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x00150578
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE18detach_helper_growEii
static void _anchor_00150578() {}

template void QList<EXCLUDE_OBJECT>::append(const EXCLUDE_OBJECT &);
// ADDRESS: FIRMWAREEXE 0x001506c0
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE6appendERKS0_
static void _anchor_001506c0() {}

template void QList<EXCLUDE_OBJECT>::detach_helper(int);
// ADDRESS: FIRMWAREEXE 0x001507f4
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE13detach_helperEi
static void _anchor_001507f4() {}

// QList<thumbnailMgr>
template QList<thumbnailMgr>::~QList();
// ADDRESS: FIRMWAREEXE 0x001d2bd4
// SYMBOL: _ZN5QListI12thumbnailMgrED1Ev
static void _anchor_001d2bd4() {}

template QList<thumbnailMgr>::Node *QList<thumbnailMgr>::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x001d2cd4
// SYMBOL: _ZN5QListI12thumbnailMgrE18detach_helper_growEii
static void _anchor_001d2cd4() {}

template void QList<thumbnailMgr>::append(const thumbnailMgr &);
// ADDRESS: FIRMWAREEXE 0x001d2e40
// SYMBOL: _ZN5QListI12thumbnailMgrE6appendERKS0_
static void _anchor_001d2e40() {}

template void QList<thumbnailMgr>::detach();
// ADDRESS: FIRMWAREEXE 0x001d2ec0
// SYMBOL: _ZN5QListI12thumbnailMgrE6detachEv
static void _anchor_001d2ec0() {}
