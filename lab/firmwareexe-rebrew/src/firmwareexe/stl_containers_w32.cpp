// Wave 32 stl-containers-w32
// Cflags: -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -std=gnu++11 -ffunction-sections -DQT_NO_EXCEPTIONS -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore

#include <list>
#include <string>
#include <vector>
#include <QList>
#include <QString>
#include <QVector>
#include <QXmlStreamAttribute>

// --- Minimal domain types matching firmwareExe layouts ---

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};
} // namespace WIFINAMESPACE

struct GcodeFileInfo {
    int f00;
    int f04;
    int f08;
    int arr1[4];
    float arr2[4];
    float f2c;
    QString s30;
    QString s34;
    QString s38;
};

namespace ffsdk {
enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;     // +0x00
    unsigned int size; // +0x04
    long mtime;        // +0x08
    std::string name;  // +0x0c
    std::string user;  // +0x10
};
} // namespace ffsdk

struct compare_character_AZ {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return QString().fromStdString(a.name).toUpper() < QString().fromStdString(b.name).toUpper();
    }
};

namespace ffupserver {
enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgDownloadInfo {
    PackageType type;     // +0x00
    std::string ver;      // +0x04
    std::string url;      // +0x08
    std::string savePath; // +0x0c (sizeof = 0x10)
};
} // namespace ffupserver

// --- 1. QList<WIFINAMESPACE::wifi_ap_t>::detach_helper_grow(int, int) ---
template QList<WIFINAMESPACE::wifi_ap_t>::Node *QList<WIFINAMESPACE::wifi_ap_t>::detach_helper_grow(int, int);
// ADDRESS: FIRMWAREEXE 0x000dbefc
// SYMBOL: _ZN5QListIN13WIFINAMESPACE9wifi_ap_tEE18detach_helper_growEii
static void _anchor_000dbefc() {}

// --- 2. QVector<QXmlStreamAttribute>::realloc(int, int) ---
template void QVector<QXmlStreamAttribute>::realloc(int, int);
// ADDRESS: FIRMWAREEXE 0x000b2c04
// SYMBOL: _ZN7QVectorI19QXmlStreamAttributeE7reallocEii
static void _anchor_000b2c04() {}

// --- 3. std::list<ffsdk::FileInfo>::sort<compare_character_AZ>(compare_character_AZ) ---
template void std::list<ffsdk::FileInfo>::sort<compare_character_AZ>(compare_character_AZ);
// ADDRESS: FIRMWAREEXE 0x000752c0
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI20compare_character_AZEEvT_
static void _anchor_000752c0() {}

// --- 4. std::list<ffsdk::FileInfo>::merge<compare_character_AZ>(std::list<ffsdk::FileInfo>&&, compare_character_AZ) ---
template void std::list<ffsdk::FileInfo>::merge<compare_character_AZ>(std::list<ffsdk::FileInfo> &&, compare_character_AZ);
// ADDRESS: FIRMWAREEXE 0x00075130
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI20compare_character_AZEEvOS3_T_
static void _anchor_00075130() {}

// --- 5. std::vector<GcodeFileInfo>::insert(const_iterator, const GcodeFileInfo&) ---
template std::vector<GcodeFileInfo>::iterator std::vector<GcodeFileInfo>::insert(std::vector<GcodeFileInfo>::const_iterator, const GcodeFileInfo &);
// ADDRESS: FIRMWAREEXE 0x000b26e4
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE6insertEN9__gnu_cxx17__normal_iteratorIPKS0_S2_EERS5_
static void _anchor_000b26e4() {}

// --- 6. std::list<WIFINAMESPACE::wifi_ap_t>::_M_assign_dispatch<iterator>(iterator, iterator, std::__false_type) ---
template void std::list<WIFINAMESPACE::wifi_ap_t>::_M_assign_dispatch<std::list<WIFINAMESPACE::wifi_ap_t>::iterator>(
    std::list<WIFINAMESPACE::wifi_ap_t>::iterator,
    std::list<WIFINAMESPACE::wifi_ap_t>::iterator,
    std::__false_type);
// ADDRESS: FIRMWAREEXE 0x000dbcfc
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE18_M_assign_dispatchISt14_List_iteratorIS1_EEEvT_S7_St12__false_type
static void _anchor_000dbcfc() {}

// --- 7. std::list<WIFINAMESPACE::wifi_ap_t>::operator=(const std::list<WIFINAMESPACE::wifi_ap_t>&) ---
template std::list<WIFINAMESPACE::wifi_ap_t> &std::list<WIFINAMESPACE::wifi_ap_t>::operator=(const std::list<WIFINAMESPACE::wifi_ap_t> &);
// ADDRESS: FIRMWAREEXE 0x000dbaf0
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EEaSERKS3_
static void _anchor_000dbaf0() {}

// --- 8. std::vector<ffsdk::FileInfo>::_M_emplace_back_aux<const ffsdk::FileInfo&>(const ffsdk::FileInfo&) ---
template void std::vector<ffsdk::FileInfo>::_M_emplace_back_aux<const ffsdk::FileInfo &>(const ffsdk::FileInfo &);
// ADDRESS: FIRMWAREEXE 0x00074a24
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
static void _anchor_00074a24() {}

// --- 9. std::vector<GcodeFileInfo>::_M_emplace_back_aux<const GcodeFileInfo&>(const GcodeFileInfo&) ---
template void std::vector<GcodeFileInfo>::_M_emplace_back_aux<const GcodeFileInfo &>(const GcodeFileInfo &);
// ADDRESS: FIRMWAREEXE 0x000b2898
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EE19_M_emplace_back_auxIJRKS0_EEEvDpOT_
static void _anchor_000b2898() {}

// --- 10. std::vector<ffupserver::PkgDownloadInfo>::_M_emplace_back_aux<const ffupserver::PkgDownloadInfo&>(const ffupserver::PkgDownloadInfo&) ---
template void std::vector<ffupserver::PkgDownloadInfo>::_M_emplace_back_aux<const ffupserver::PkgDownloadInfo &>(const ffupserver::PkgDownloadInfo &);
// ADDRESS: FIRMWAREEXE 0x0015b948
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE19_M_emplace_back_auxIJRKS1_EEEvDpOT_
static void _anchor_0015b948() {}

// Context helpers so GCC 4.9.4 -O2 outlines QList::free and QVector::free into .isra.* clones
void _w32_emit_qlist_wifi(QList<WIFINAMESPACE::wifi_ap_t> &l, QList<WIFINAMESPACE::wifi_ap_t> &l2,
                          const WIFINAMESPACE::wifi_ap_t &ap) {
    l.append(ap);
    l2.clear();
    QList<WIFINAMESPACE::wifi_ap_t> tmp(l);
    tmp.append(ap);
}

void _w32_emit_qvector_xml(QVector<QXmlStreamAttribute> &v, QVector<QXmlStreamAttribute> &v2,
                           const QXmlStreamAttribute &a) {
    v.append(a);
    v2.clear();
    QVector<QXmlStreamAttribute> tmp(v);
    tmp.append(a);
}
