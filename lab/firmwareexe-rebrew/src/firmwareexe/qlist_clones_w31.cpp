#include <stdint.h>
#include <string>
#include <QList>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QXmlStreamAttribute>

struct MainWindowBar {
    int f00;
};

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};
} // namespace WIFINAMESPACE

struct EXCLUDE_OBJECT {
    std::string s0;
    bool b04;
    uint32_t pair08[2];
    bool b10;
    std::string s1;
};

// Emit helpers forcing GCC 4.9 -O2 to outline .isra.* free() clones and ~QList()
void _emit_qstring_list(QStringList &sl, QStringList &sl2, QStringList &sl3) {
    sl.append(QString());
    sl2.clear();
    QStringList tmp = sl3;
    tmp.append(QString());
}

void _emit_qpair_qstring_list(QList<QPair<QString, QString> > &l, QList<QPair<QString, QString> > &l2,
                              const QPair<QString, QString> &p) {
    l.append(p);
    l2.clear();
}

void _emit_exclude_object_list(QList<EXCLUDE_OBJECT> &l, QList<EXCLUDE_OBJECT> &l2,
                               QList<EXCLUDE_OBJECT> &l3, const EXCLUDE_OBJECT &e) {
    l.append(e);
    l2.clear();
    QList<EXCLUDE_OBJECT> tmp(l3);
    tmp.append(e);
}

void _emit_wifi_ap_list(QList<WIFINAMESPACE::wifi_ap_t> &l, QList<WIFINAMESPACE::wifi_ap_t> &l2,
                        QList<WIFINAMESPACE::wifi_ap_t> &l3, const WIFINAMESPACE::wifi_ap_t &ap) {
    l.append(ap);
    l2.clear();
    QList<WIFINAMESPACE::wifi_ap_t> tmp(l3);
    tmp.append(ap);
}

void _emit_mwb_list(QList<MainWindowBar> &l, QList<MainWindowBar> &l2, const MainWindowBar &item) {
    l.append(item);
    l2.clear();
}

void _emit_xmlattr_vec(QVector<QXmlStreamAttribute> &v, QVector<QXmlStreamAttribute> &v2,
                       const QXmlStreamAttribute &a) {
    v.append(a);
    v2.clear();
}

// --- Verified RELOC matches (16/22 VAs, compiled with linaro-arm-4.9.4-g++ -O2 -std=gnu++11 -ffunction-sections -DQT_NO_EXCEPTIONS) ---

// 9x QList<QString>::free(QListData::Data*) [clone .isra.*] (70B each)
// ADDRESS: FIRMWAREEXE 0x0003b1c4
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_0003b1c4() {}

// ADDRESS: FIRMWAREEXE 0x00067850
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_00067850() {}

// ADDRESS: FIRMWAREEXE 0x000a20e4
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_000a20e4() {}

// ADDRESS: FIRMWAREEXE 0x000b54b8
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_000b54b8() {}

// ADDRESS: FIRMWAREEXE 0x000cd3ec
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_000cd3ec() {}

// ADDRESS: FIRMWAREEXE 0x000cf11c
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_000cf11c() {}

// ADDRESS: FIRMWAREEXE 0x0012ee14
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_0012ee14() {}

// ADDRESS: FIRMWAREEXE 0x00152d20
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_00152d20() {}

// ADDRESS: FIRMWAREEXE 0x0016cb40
// SYMBOL: _ZN5QListI7QStringE4freeEPN9QListData4DataE.isra.13
static void _anchor_0016cb40() {}

// 2x QList<QPair<QString,QString>>::free(QListData::Data*) [clone .isra.*] (108B each)
// ADDRESS: FIRMWAREEXE 0x00067898
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE4freeEPN9QListData4DataE.isra.19
static void _anchor_00067898() {}

// ADDRESS: FIRMWAREEXE 0x0016cb88
// SYMBOL: _ZN5QListI5QPairI7QStringS1_EE4freeEPN9QListData4DataE.isra.19
static void _anchor_0016cb88() {}

// 2x QList<EXCLUDE_OBJECT>::free(QListData::Data*) [clone .isra.*] (210B each)
// ADDRESS: FIRMWAREEXE 0x0012ed40
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE4freeEPN9QListData4DataE.isra.23
static void _anchor_0012ed40() {}

// ADDRESS: FIRMWAREEXE 0x00243b38
// SYMBOL: _ZN5QListI14EXCLUDE_OBJECTE4freeEPN9QListData4DataE.isra.23
static void _anchor_00243b38() {}

// QList<WIFINAMESPACE::wifi_ap_t>::~QList() (36B)
// ADDRESS: FIRMWAREEXE 0x000db9a4
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEED2Ev
static void _anchor_000db9a4() {}

// QList<MainWindowBar>::free(QListData::Data*) [clone .isra.49] (46B)
// ADDRESS: FIRMWAREEXE 0x000448c8
// SYMBOL: _ZN5QListI13MainWindowBarE4freeEPN9QListData4DataE.isra.31
static void _anchor_000448c8() {}

// QVector<QXmlStreamAttribute>::free(QVectorTypedData<QXmlStreamAttribute>*) [clone .isra.39] (54B)
// ADDRESS: FIRMWAREEXE 0x000aa4d8
// SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE4freeEP16QVectorTypedDataIS0_E.isra.16
static void _anchor_000aa4d8() {}
