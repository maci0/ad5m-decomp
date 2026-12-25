#include <functional>
#include <stdint.h>
#include <string>
#include <time.h>
#include <vector>

namespace ffupserver {

enum PackageType {
    PKG_KERNEL = 0,
    PKG_CONTROL = 1,
    PKG_LIBRARY = 2,
    PKG_SOFTWARE = 3
};

struct PkgVersionInfo {
    PackageType type; // +0x00
    int major;        // +0x04
    int minor;        // +0x08
    int patch;        // +0x0c
    int appId;        // +0x10
    int platform;     // +0x14
    time_t buildTime; // +0x18 (sizeof = 0x1c)
};

struct PkgDownloadInfo {
    PackageType type;     // +0x00
    std::string ver;      // +0x04
    std::string url;      // +0x08
    std::string savePath; // +0x0c (sizeof = 0x10)

    PkgDownloadInfo(const PkgDownloadInfo &other);
    PkgDownloadInfo &operator=(const PkgDownloadInfo &other);
};

struct PackageInfo {
    PackageType type;           // +0x00
    int forceUpdate;            // +0x04
    time_t buildTime;           // +0x08
    std::string ver;            // +0x0c
    std::string md5;            // +0x10
    std::string url;            // +0x14
    std::string changelistZhCN; // +0x18
    std::string changelistEn;   // +0x1c (sizeof = 0x20)

    PackageInfo();
    PackageInfo(const PackageInfo &other);
    PackageInfo(PackageInfo &&other) noexcept;
    PackageInfo &operator=(const PackageInfo &other);
};

struct PackageUpdateInfo {
    int code;                      // +0x00
    std::string msg;               // +0x04
    std::string sessionId;         // +0x08
    std::vector<PackageInfo> pkgs; // +0x0c

    PackageUpdateInfo();
    PackageUpdateInfo &operator=(const PackageUpdateInfo &other);
};

#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
typedef char ffup_assert_pkgVersionInfo[(sizeof(PkgVersionInfo) == 0x1c) ? 1 : -1];
typedef char ffup_assert_pkgDownloadInfo[(sizeof(PkgDownloadInfo) == 0x10) ? 1 : -1];
typedef char ffup_assert_packageInfo[(sizeof(PackageInfo) == 0x20) ? 1 : -1];
#endif

} // namespace ffupserver

// Helper to force emission of std::vector, std::function, and iterator helpers
// at -O0 -std=gnu++11.
static void _trigger_ffupserver_stl()
{
    // 1. std::vector<ffupserver::PkgVersionInfo>
    {
        std::vector<ffupserver::PkgVersionInfo> v1;
        std::vector<ffupserver::PkgVersionInfo> v2;
        ffupserver::PkgVersionInfo item = {};
        v1.push_back(item);
        v2 = v1;
        (void)v1.empty();
        (void)v1.size();
        (void)v1[0];
        v1.clear();
        for (std::vector<ffupserver::PkgVersionInfo>::iterator it = v2.begin(); it != v2.end(); ++it) {
            (void)*it;
        }
        const std::vector<ffupserver::PkgVersionInfo> &cv = v2;
        for (std::vector<ffupserver::PkgVersionInfo>::const_iterator it = cv.begin(); it != cv.end(); ++it) {
            (void)*it;
        }
        (void)(cv.begin() == cv.end());
    }

    // 2. std::vector<ffupserver::PkgDownloadInfo>
    {
        std::vector<ffupserver::PkgDownloadInfo> v1;
        std::vector<ffupserver::PkgDownloadInfo> v2;
        ffupserver::PkgDownloadInfo *p = 0;
        v1.push_back(*p);
        v2 = v1;
        (void)v1.empty();
        (void)v1.size();
        (void)v1[0];
        v1.clear();
        const std::vector<ffupserver::PkgDownloadInfo> &cv = v2;
        for (std::vector<ffupserver::PkgDownloadInfo>::const_iterator it = cv.begin(); it != cv.end(); ++it) {
            (void)*it;
        }
        (void)(cv.begin() == cv.end());
    }

    // 3. std::vector<ffupserver::PackageInfo>
    {
        std::vector<ffupserver::PackageInfo> v1;
        std::vector<ffupserver::PackageInfo> v2;
        ffupserver::PackageInfo item;
        v1.push_back(item);
        v1.push_back(std::move(item));
        v2 = v1;
        (void)v1.empty();
        (void)v1.size();
        (void)v1[0];
        v1.clear();
        const std::vector<ffupserver::PackageInfo> &cv = v2;
        for (std::vector<ffupserver::PackageInfo>::const_iterator it = cv.begin(); it != cv.end(); ++it) {
            (void)*it;
        }
        (void)(cv.begin() == cv.end());
    }

    // 4. std::function callbacks used by UpdateServerImpl
    {
        std::string s;
        std::function<void(int, const std::string &)> f1;
        std::function<void(int, const std::string &)> f1b(f1);
        f1 = f1b;
        if (f1) {
            f1(0, s);
        }

        ffupserver::PackageUpdateInfo info;
        std::function<void(const ffupserver::PackageUpdateInfo &)> f2;
        std::function<void(const ffupserver::PackageUpdateInfo &)> f2b(f2);
        f2 = f2b;
        if (f2) {
            f2(info);
        }

        std::function<void(ffupserver::PackageType, double, double)> f3;
        std::function<void(ffupserver::PackageType, double, double)> f3b(f3);
        f3 = f3b;
        if (f3) {
            f3(ffupserver::PKG_KERNEL, 0.0, 0.0);
        }
    }

    // 5. std::vector<std::string>::const_iterator postfix ++ and ->
    {
        std::vector<std::string> vs;
        std::vector<std::string>::const_iterator it = vs.begin();
        if (it != vs.end()) {
            (void)it->size();
            it++;
        }
    }
}

// === UNPROMOTED ANCHORS ===
// ADDRESS: FIRMWAREEXE 0x002cb05c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEppEi
static void _anchor_002cb05c() {}

// ADDRESS: FIRMWAREEXE 0x002cb08c
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKSsSt6vectorISsSaISsEEEptEv
static void _anchor_002cb08c() {}

// ADDRESS: FIRMWAREEXE 0x002cefec
// SYMBOL: _ZNSt8functionIFviRKSsEED1Ev
static void _anchor_002cefec() {}

// ADDRESS: FIRMWAREEXE 0x002cf088
// SYMBOL: _ZNSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEED1Ev
static void _anchor_002cf088() {}

// ADDRESS: FIRMWAREEXE 0x002cf0f8
// SYMBOL: _ZNSt8functionIFvN10ffupserver11PackageTypeEddEED1Ev
static void _anchor_002cf0f8() {}

// ADDRESS: FIRMWAREEXE 0x002cf3cc
// SYMBOL: _ZNSt15binary_functionIiRKSsvEC1Ev
static void _anchor_002cf3cc() {}

// ADDRESS: FIRMWAREEXE 0x002cf3e0
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvJiRKSsEEC1Ev
static void _anchor_002cf3e0() {}

// ADDRESS: FIRMWAREEXE 0x002cf3f8
// SYMBOL: _ZNSt8functionIFviRKSsEEC1Ev
static void _anchor_002cf3f8() {}

// ADDRESS: FIRMWAREEXE 0x002cf418
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EEC1Ev
static void _anchor_002cf418() {}

// ADDRESS: FIRMWAREEXE 0x002cf434
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EED1Ev
static void _anchor_002cf434() {}

// ADDRESS: FIRMWAREEXE 0x002cf46c
// SYMBOL: _ZNSt14unary_functionIRKN10ffupserver17PackageUpdateInfoEvEC1Ev
static void _anchor_002cf46c() {}

// ADDRESS: FIRMWAREEXE 0x002cf480
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvJRKN10ffupserver17PackageUpdateInfoEEEC1Ev
static void _anchor_002cf480() {}

// ADDRESS: FIRMWAREEXE 0x002cf498
// SYMBOL: _ZNSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEEC1Ev
static void _anchor_002cf498() {}

// ADDRESS: FIRMWAREEXE 0x002cf4b8
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EEC1Ev
static void _anchor_002cf4b8() {}

// ADDRESS: FIRMWAREEXE 0x002cf4d4
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EED1Ev
static void _anchor_002cf4d4() {}

// ADDRESS: FIRMWAREEXE 0x002cf50c
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvJN10ffupserver11PackageTypeEddEEC1Ev
static void _anchor_002cf50c() {}

// ADDRESS: FIRMWAREEXE 0x002cf520
// SYMBOL: _ZNSt8functionIFvN10ffupserver11PackageTypeEddEEC1Ev
static void _anchor_002cf520() {}

// ADDRESS: FIRMWAREEXE 0x002cf540
// SYMBOL: _ZNSt8functionIFviRKSsEEaSERKS3_
static void _anchor_002cf540() {}

// ADDRESS: FIRMWAREEXE 0x002cf578
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver14PkgVersionInfoEEE27_S_propagate_on_copy_assignEv
static void _anchor_002cf578() {}

// ADDRESS: FIRMWAREEXE 0x002cf588
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver14PkgVersionInfoEEE15_S_always_equalEv
static void _anchor_002cf588() {}

// ADDRESS: FIRMWAREEXE 0x002cf598
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EEaSERKS3_
static void _anchor_002cf598() {}

// ADDRESS: FIRMWAREEXE 0x002cf7b0
// SYMBOL: _ZNSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEEaSERKS5_
static void _anchor_002cf7b0() {}

// ADDRESS: FIRMWAREEXE 0x002cf7e8
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE5clearEv
static void _anchor_002cf7e8() {}

// ADDRESS: FIRMWAREEXE 0x002cf804
// SYMBOL: _ZNKSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE5emptyEv
static void _anchor_002cf804() {}

// ADDRESS: FIRMWAREEXE 0x002cf83c
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE5beginEv
static void _anchor_002cf83c() {}

// ADDRESS: FIRMWAREEXE 0x002cf85c
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE3endEv
static void _anchor_002cf85c() {}

// ADDRESS: FIRMWAREEXE 0x002cf880
// SYMBOL: _ZN9__gnu_cxxneIPN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_002cf880() {}

// ADDRESS: FIRMWAREEXE 0x002cf8b0
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002cf8b0() {}

// ADDRESS: FIRMWAREEXE 0x002cf8d0
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002cf8d0() {}

// ADDRESS: FIRMWAREEXE 0x002cf918
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE9push_backERKS1_
static void _anchor_002cf918() {}

// ADDRESS: FIRMWAREEXE 0x002cf958
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EEC1Ev
static void _anchor_002cf958() {}

// ADDRESS: FIRMWAREEXE 0x002cf974
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EED1Ev
static void _anchor_002cf974() {}

// ADDRESS: FIRMWAREEXE 0x002cf9ac
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver11PackageInfoEEE27_S_propagate_on_copy_assignEv
static void _anchor_002cf9ac() {}

// ADDRESS: FIRMWAREEXE 0x002cf9bc
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver11PackageInfoEEE15_S_always_equalEv
static void _anchor_002cf9bc() {}

// ADDRESS: FIRMWAREEXE 0x002cf9cc
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE5emptyEv
static void _anchor_002cf9cc() {}

// ADDRESS: FIRMWAREEXE 0x002cfa04
// SYMBOL: _ZNKSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE5beginEv
static void _anchor_002cfa04() {}

// ADDRESS: FIRMWAREEXE 0x002cfa2c
// SYMBOL: _ZNKSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE3endEv
static void _anchor_002cfa2c() {}

// ADDRESS: FIRMWAREEXE 0x002cfa54
// SYMBOL: _ZN9__gnu_cxxneIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002cfa54() {}

// ADDRESS: FIRMWAREEXE 0x002cfa84
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002cfa84() {}

// ADDRESS: FIRMWAREEXE 0x002cfaa4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002cfaa4() {}

// ADDRESS: FIRMWAREEXE 0x002cfabc
// SYMBOL: _ZNKSt8functionIFviRKSsEEcvbEv
static void _anchor_002cfabc() {}

// ADDRESS: FIRMWAREEXE 0x002cfadc
// SYMBOL: _ZNKSt8functionIFviRKSsEEclEiS1_
static void _anchor_002cfadc() {}

// ADDRESS: FIRMWAREEXE 0x002cfb24
// SYMBOL: _ZNKSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEEcvbEv
static void _anchor_002cfb24() {}

// ADDRESS: FIRMWAREEXE 0x002cfb44
// SYMBOL: _ZSt7forwardIRKN10ffupserver17PackageUpdateInfoEEOT_RNSt16remove_referenceIS4_E4typeE
static void _anchor_002cfb44() {}

// ADDRESS: FIRMWAREEXE 0x002cfb58
// SYMBOL: _ZNKSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEEclES3_
static void _anchor_002cfb58() {}

// ADDRESS: FIRMWAREEXE 0x002cfb90
// SYMBOL: _ZNKSt8functionIFvN10ffupserver11PackageTypeEddEEcvbEv
static void _anchor_002cfb90() {}

// ADDRESS: FIRMWAREEXE 0x002cfbb0
// SYMBOL: _ZSt7forwardIN10ffupserver11PackageTypeEEOT_RNSt16remove_referenceIS2_E4typeE
static void _anchor_002cfbb0() {}

// ADDRESS: FIRMWAREEXE 0x002cfbc4
// SYMBOL: _ZSt7forwardIdEOT_RNSt16remove_referenceIS0_E4typeE
static void _anchor_002cfbc4() {}

// ADDRESS: FIRMWAREEXE 0x002cfbd8
// SYMBOL: _ZNKSt8functionIFvN10ffupserver11PackageTypeEddEEclES1_dd
static void _anchor_002cfbd8() {}

// ADDRESS: FIRMWAREEXE 0x002cfc48
// SYMBOL: _ZNKSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE5emptyEv
static void _anchor_002cfc48() {}

// ADDRESS: FIRMWAREEXE 0x002cfc80
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver15PkgDownloadInfoEEE27_S_propagate_on_copy_assignEv
static void _anchor_002cfc80() {}

// ADDRESS: FIRMWAREEXE 0x002cfc90
// SYMBOL: _ZN9__gnu_cxx14__alloc_traitsISaIN10ffupserver15PkgDownloadInfoEEE15_S_always_equalEv
static void _anchor_002cfc90() {}

// ADDRESS: FIRMWAREEXE 0x002cfca0
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EEaSERKS3_
static void _anchor_002cfca0() {}

// ADDRESS: FIRMWAREEXE 0x002cfe90
// SYMBOL: _ZNSt8functionIFvN10ffupserver11PackageTypeEddEEaSERKS3_
static void _anchor_002cfe90() {}

// ADDRESS: FIRMWAREEXE 0x002cfec8
// SYMBOL: _ZNKSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE5beginEv
static void _anchor_002cfec8() {}

// ADDRESS: FIRMWAREEXE 0x002cfef0
// SYMBOL: _ZNKSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE3endEv
static void _anchor_002cfef0() {}

// ADDRESS: FIRMWAREEXE 0x002cff18
// SYMBOL: _ZN9__gnu_cxxneIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002cff18() {}

// ADDRESS: FIRMWAREEXE 0x002cff48
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002cff48() {}

// ADDRESS: FIRMWAREEXE 0x002cff68
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002cff68() {}

// ADDRESS: FIRMWAREEXE 0x002cff80
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE12_Vector_implD1Ev
static void _anchor_002cff80() {}

// ADDRESS: FIRMWAREEXE 0x002cff98
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EEC1Ev
static void _anchor_002cff98() {}

// ADDRESS: FIRMWAREEXE 0x002cffb4
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EED1Ev
static void _anchor_002cffb4() {}

// ADDRESS: FIRMWAREEXE 0x002cfff4
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002cfff4() {}

// ADDRESS: FIRMWAREEXE 0x002d0008
// SYMBOL: _ZSt8_DestroyIPN10ffupserver14PkgVersionInfoES1_EvT_S3_RSaIT0_E
static void _anchor_002d0008() {}

// ADDRESS: FIRMWAREEXE 0x002d0024
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE12_Vector_implD1Ev
static void _anchor_002d0024() {}

// ADDRESS: FIRMWAREEXE 0x002d003c
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EEC1Ev
static void _anchor_002d003c() {}

// ADDRESS: FIRMWAREEXE 0x002d0058
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EED1Ev
static void _anchor_002d0058() {}

// ADDRESS: FIRMWAREEXE 0x002d008c
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002d008c() {}

// ADDRESS: FIRMWAREEXE 0x002d00a0
// SYMBOL: _ZSt8_DestroyIPN10ffupserver15PkgDownloadInfoES1_EvT_S3_RSaIT0_E
static void _anchor_002d00a0() {}

// ADDRESS: FIRMWAREEXE 0x002d00bc
// SYMBOL: _ZNSt8functionIFviRKSsEEC1ERKS3_
static void _anchor_002d00bc() {}

// ADDRESS: FIRMWAREEXE 0x002d0114
// SYMBOL: _ZNSt8functionIFviRKSsEE4swapERS3_
static void _anchor_002d0114() {}

// ADDRESS: FIRMWAREEXE 0x002d0154
// SYMBOL: _ZNKSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002d0154() {}

// ADDRESS: FIRMWAREEXE 0x002d0168
// SYMBOL: _ZStneIN10ffupserver14PkgVersionInfoEEbRKSaIT_ES5_
static void _anchor_002d0168() {}

// ADDRESS: FIRMWAREEXE 0x002d0180
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE5clearEv
static void _anchor_002d0180() {}

// ADDRESS: FIRMWAREEXE 0x002d019c
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE13_M_deallocateEPS1_j
static void _anchor_002d019c() {}

// ADDRESS: FIRMWAREEXE 0x002d01c0
// SYMBOL: _ZSt15__alloc_on_copyISaIN10ffupserver14PkgVersionInfoEEEvRT_RKS3_
static void _anchor_002d01c0() {}

// ADDRESS: FIRMWAREEXE 0x002d01dc
// SYMBOL: _ZNKSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE4sizeEv
static void _anchor_002d01dc() {}

// ADDRESS: FIRMWAREEXE 0x002d0208
// SYMBOL: _ZNKSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE8capacityEv
static void _anchor_002d0208() {}

// ADDRESS: FIRMWAREEXE 0x002d0234
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS1_S3_EEEEPS1_jT_SB_
static void _anchor_002d0234() {}

// ADDRESS: FIRMWAREEXE 0x002d0290
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET0_T_SD_SC_
static void _anchor_002d0290() {}

// ADDRESS: FIRMWAREEXE 0x002d02c0
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEES3_EvT_S9_RSaIT0_E
static void _anchor_002d02c0() {}

// ADDRESS: FIRMWAREEXE 0x002d02dc
// SYMBOL: _ZSt4copyIPN10ffupserver14PkgVersionInfoES2_ET0_T_S4_S3_
static void _anchor_002d02dc() {}

// ADDRESS: FIRMWAREEXE 0x002d030c
// SYMBOL: _ZSt22__uninitialized_copy_aIPN10ffupserver14PkgVersionInfoES2_S1_ET0_T_S4_S3_RSaIT1_E
static void _anchor_002d030c() {}

// ADDRESS: FIRMWAREEXE 0x002d0330
// SYMBOL: _ZNSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEEC1ERKS5_
static void _anchor_002d0330() {}

// ADDRESS: FIRMWAREEXE 0x002d0388
// SYMBOL: _ZNSt8functionIFvRKN10ffupserver17PackageUpdateInfoEEE4swapERS5_
static void _anchor_002d0388() {}

// ADDRESS: FIRMWAREEXE 0x002d03c8
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE15_M_erase_at_endEPS1_
static void _anchor_002d03c8() {}

// ADDRESS: FIRMWAREEXE 0x002d03f8
// SYMBOL: _ZN9__gnu_cxxeqIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002d03f8() {}

// ADDRESS: FIRMWAREEXE 0x002d0428
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEC1ERKS3_
static void _anchor_002d0428() {}

// ADDRESS: FIRMWAREEXE 0x002d0448
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d0448() {}

// ADDRESS: FIRMWAREEXE 0x002d045c
// SYMBOL: _ZSt7forwardIRKN10ffupserver11PackageInfoEEOT_RNSt16remove_referenceIS4_E4typeE
static void _anchor_002d045c() {}

// ADDRESS: FIRMWAREEXE 0x002d0470
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver11PackageInfoEEE9constructIS1_IRKS1_EEEvRS2_PT_DpOT0_
static void _anchor_002d0470() {}

// ADDRESS: FIRMWAREEXE 0x002d0494
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE19_M_emplace_back_auxIIRKS1_EEEvDpOT_
static void _anchor_002d0494() {}

// ADDRESS: FIRMWAREEXE 0x002d05bc
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE12_Vector_implD1Ev
static void _anchor_002d05bc() {}

// ADDRESS: FIRMWAREEXE 0x002d05d4
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EEC1Ev
static void _anchor_002d05d4() {}

// ADDRESS: FIRMWAREEXE 0x002d05f0
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EED1Ev
static void _anchor_002d05f0() {}

// ADDRESS: FIRMWAREEXE 0x002d0624
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002d0624() {}

// ADDRESS: FIRMWAREEXE 0x002d0638
// SYMBOL: _ZSt8_DestroyIPN10ffupserver11PackageInfoES1_EvT_S3_RSaIT0_E
static void _anchor_002d0638() {}

// ADDRESS: FIRMWAREEXE 0x002d0654
// SYMBOL: _ZNKSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002d0654() {}

// ADDRESS: FIRMWAREEXE 0x002d0668
// SYMBOL: _ZStneIN10ffupserver11PackageInfoEEbRKSaIT_ES5_
static void _anchor_002d0668() {}

// ADDRESS: FIRMWAREEXE 0x002d0680
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE13_M_deallocateEPS1_j
static void _anchor_002d0680() {}

// ADDRESS: FIRMWAREEXE 0x002d06a4
// SYMBOL: _ZSt15__alloc_on_copyISaIN10ffupserver11PackageInfoEEEvRT_RKS3_
static void _anchor_002d06a4() {}

// ADDRESS: FIRMWAREEXE 0x002d06c0
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE4sizeEv
static void _anchor_002d06c0() {}

// ADDRESS: FIRMWAREEXE 0x002d06e0
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE8capacityEv
static void _anchor_002d06e0() {}

// ADDRESS: FIRMWAREEXE 0x002d0700
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE5beginEv
static void _anchor_002d0700() {}

// ADDRESS: FIRMWAREEXE 0x002d0728
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE3endEv
static void _anchor_002d0728() {}

// ADDRESS: FIRMWAREEXE 0x002d0750
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS1_S3_EEEEPS1_jT_SB_
static void _anchor_002d0750() {}

// ADDRESS: FIRMWAREEXE 0x002d07ac
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE5beginEv
static void _anchor_002d07ac() {}

// ADDRESS: FIRMWAREEXE 0x002d07cc
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET0_T_SD_SC_
static void _anchor_002d07cc() {}

// ADDRESS: FIRMWAREEXE 0x002d07fc
// SYMBOL: _ZNSt6vectorIN10ffupserver11PackageInfoESaIS1_EE3endEv
static void _anchor_002d07fc() {}

// ADDRESS: FIRMWAREEXE 0x002d0820
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEES3_EvT_S9_RSaIT0_E
static void _anchor_002d0820() {}

// ADDRESS: FIRMWAREEXE 0x002d083c
// SYMBOL: _ZSt4copyIPN10ffupserver11PackageInfoES2_ET0_T_S4_S3_
static void _anchor_002d083c() {}

// ADDRESS: FIRMWAREEXE 0x002d086c
// SYMBOL: _ZSt22__uninitialized_copy_aIPN10ffupserver11PackageInfoES2_S1_ET0_T_S4_S3_RSaIT1_E
static void _anchor_002d086c() {}

// ADDRESS: FIRMWAREEXE 0x002d0890
// SYMBOL: _ZN9__gnu_cxxeqIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002d0890() {}

// ADDRESS: FIRMWAREEXE 0x002d08c0
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEEC1ERKS4_
static void _anchor_002d08c0() {}

// ADDRESS: FIRMWAREEXE 0x002d08e0
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d08e0() {}

// ADDRESS: FIRMWAREEXE 0x002d08f4
// SYMBOL: _ZN9__gnu_cxxeqIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002d08f4() {}

// ADDRESS: FIRMWAREEXE 0x002d0924
// SYMBOL: _ZNKSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002d0924() {}

// ADDRESS: FIRMWAREEXE 0x002d0938
// SYMBOL: _ZStneIN10ffupserver15PkgDownloadInfoEEbRKSaIT_ES5_
static void _anchor_002d0938() {}

// ADDRESS: FIRMWAREEXE 0x002d0950
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE5clearEv
static void _anchor_002d0950() {}

// ADDRESS: FIRMWAREEXE 0x002d096c
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE13_M_deallocateEPS1_j
static void _anchor_002d096c() {}

// ADDRESS: FIRMWAREEXE 0x002d0990
// SYMBOL: _ZSt15__alloc_on_copyISaIN10ffupserver15PkgDownloadInfoEEEvRT_RKS3_
static void _anchor_002d0990() {}

// ADDRESS: FIRMWAREEXE 0x002d09ac
// SYMBOL: _ZNKSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE4sizeEv
static void _anchor_002d09ac() {}

// ADDRESS: FIRMWAREEXE 0x002d09cc
// SYMBOL: _ZNKSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE8capacityEv
static void _anchor_002d09cc() {}

// ADDRESS: FIRMWAREEXE 0x002d09ec
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKS1_S3_EEEEPS1_jT_SB_
static void _anchor_002d09ec() {}

// ADDRESS: FIRMWAREEXE 0x002d0a48
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE5beginEv
static void _anchor_002d0a48() {}

// ADDRESS: FIRMWAREEXE 0x002d0a68
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET0_T_SD_SC_
static void _anchor_002d0a68() {}

// ADDRESS: FIRMWAREEXE 0x002d0a98
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE3endEv
static void _anchor_002d0a98() {}

// ADDRESS: FIRMWAREEXE 0x002d0abc
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEES3_EvT_S9_RSaIT0_E
static void _anchor_002d0abc() {}

// ADDRESS: FIRMWAREEXE 0x002d0ad8
// SYMBOL: _ZSt4copyIPN10ffupserver15PkgDownloadInfoES2_ET0_T_S4_S3_
static void _anchor_002d0ad8() {}

// ADDRESS: FIRMWAREEXE 0x002d0b08
// SYMBOL: _ZSt22__uninitialized_copy_aIPN10ffupserver15PkgDownloadInfoES2_S1_ET0_T_S4_S3_RSaIT1_E
static void _anchor_002d0b08() {}

// ADDRESS: FIRMWAREEXE 0x002d0b2c
// SYMBOL: _ZNSt8functionIFvN10ffupserver11PackageTypeEddEEC1ERKS3_
static void _anchor_002d0b2c() {}

// ADDRESS: FIRMWAREEXE 0x002d0b84
// SYMBOL: _ZNSt8functionIFvN10ffupserver11PackageTypeEddEE4swapERS3_
static void _anchor_002d0b84() {}

// ADDRESS: FIRMWAREEXE 0x002d0bc4
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEC1ERKS4_
static void _anchor_002d0bc4() {}

// ADDRESS: FIRMWAREEXE 0x002d0be4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d0be4() {}

// ADDRESS: FIRMWAREEXE 0x002d0bf8
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE12_Vector_implC1Ev
static void _anchor_002d0bf8() {}

// ADDRESS: FIRMWAREEXE 0x002d0c24
// SYMBOL: _ZNSaIN10ffupserver14PkgVersionInfoEED1Ev
static void _anchor_002d0c24() {}

// ADDRESS: FIRMWAREEXE 0x002d0c3c
// SYMBOL: _ZSt8_DestroyIPN10ffupserver14PkgVersionInfoEEvT_S3_
static void _anchor_002d0c3c() {}

// ADDRESS: FIRMWAREEXE 0x002d0c54
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE12_Vector_implC1Ev
static void _anchor_002d0c54() {}

// ADDRESS: FIRMWAREEXE 0x002d0c80
// SYMBOL: _ZNSaIN10ffupserver15PkgDownloadInfoEED1Ev
static void _anchor_002d0c80() {}

// ADDRESS: FIRMWAREEXE 0x002d0c98
// SYMBOL: _ZSt8_DestroyIPN10ffupserver15PkgDownloadInfoEEvT_S3_
static void _anchor_002d0c98() {}

// ADDRESS: FIRMWAREEXE 0x002d0cb0
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiRKSsEEONSt16remove_referenceIT_E4typeEOS9_
static void _anchor_002d0cb0() {}

// ADDRESS: FIRMWAREEXE 0x002d0cc4
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiRKSsEEvRT_S8_
static void _anchor_002d0cc4() {}

// ADDRESS: FIRMWAREEXE 0x002d0d00
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE15_M_erase_at_endEPS1_
static void _anchor_002d0d00() {}

// ADDRESS: FIRMWAREEXE 0x002d0d30
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver14PkgVersionInfoEEE10deallocateERS2_PS1_j
static void _anchor_002d0d30() {}

// ADDRESS: FIRMWAREEXE 0x002d0d4c
// SYMBOL: _ZSt18__do_alloc_on_copyISaIN10ffupserver14PkgVersionInfoEEEvRT_RKS3_St17integral_constantIbLb0EE
static void _anchor_002d0d4c() {}

// ADDRESS: FIRMWAREEXE 0x002d0d60
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver14PkgVersionInfoESaIS1_EE11_M_allocateEj
static void _anchor_002d0d60() {}

// ADDRESS: FIRMWAREEXE 0x002d0d88
// SYMBOL: _ZSt22__uninitialized_copy_aIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEPS3_S3_ET0_T_SC_SB_RSaIT1_E
static void _anchor_002d0d88() {}

// ADDRESS: FIRMWAREEXE 0x002d0dac
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEENSt11_Miter_baseIT_E13iterator_typeESB_
static void _anchor_002d0dac() {}

// ADDRESS: FIRMWAREEXE 0x002d0dc4
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET1_T0_SD_SC_
static void _anchor_002d0dc4() {}

// ADDRESS: FIRMWAREEXE 0x002d0e10
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEEvT_S9_
static void _anchor_002d0e10() {}

// ADDRESS: FIRMWAREEXE 0x002d0e28
// SYMBOL: _ZSt12__miter_baseIPN10ffupserver14PkgVersionInfoEENSt11_Miter_baseIT_E13iterator_typeES4_
static void _anchor_002d0e28() {}

// ADDRESS: FIRMWAREEXE 0x002d0e40
// SYMBOL: _ZSt14__copy_move_a2ILb0EPN10ffupserver14PkgVersionInfoES2_ET1_T0_S4_S3_
static void _anchor_002d0e40() {}

// ADDRESS: FIRMWAREEXE 0x002d0e78
// SYMBOL: _ZSt18uninitialized_copyIPN10ffupserver14PkgVersionInfoES2_ET0_T_S4_S3_
static void _anchor_002d0e78() {}

// ADDRESS: FIRMWAREEXE 0x002d0e9c
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataRKN10ffupserver17PackageUpdateInfoEEEONSt16remove_referenceIT_E4typeEOSB_
static void _anchor_002d0e9c() {}

// ADDRESS: FIRMWAREEXE 0x002d0eb0
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataRKN10ffupserver17PackageUpdateInfoEEEvRT_SA_
static void _anchor_002d0eb0() {}

// ADDRESS: FIRMWAREEXE 0x002d0fa8
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEE9constructIS2_IRKS2_EEEvPT_DpOT0_
static void _anchor_002d0fa8() {}

// ADDRESS: FIRMWAREEXE 0x002d0fec
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE12_M_check_lenEjPKc
static void _anchor_002d0fec() {}

// ADDRESS: FIRMWAREEXE 0x002d107c
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE11_M_allocateEj
static void _anchor_002d107c() {}

// ADDRESS: FIRMWAREEXE 0x002d10a4
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPN10ffupserver11PackageInfoES2_SaIS1_EET0_T_S5_S4_RT1_
static void _anchor_002d10a4() {}

// ADDRESS: FIRMWAREEXE 0x002d10d8
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver11PackageInfoEEE7destroyIS1_EEvRS2_PT_
static void _anchor_002d10d8() {}

// ADDRESS: FIRMWAREEXE 0x002d10f0
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver11PackageInfoESaIS1_EE12_Vector_implC1Ev
static void _anchor_002d10f0() {}

// ADDRESS: FIRMWAREEXE 0x002d111c
// SYMBOL: _ZNSaIN10ffupserver11PackageInfoEED1Ev
static void _anchor_002d111c() {}

// ADDRESS: FIRMWAREEXE 0x002d1134
// SYMBOL: _ZSt8_DestroyIPN10ffupserver11PackageInfoEEvT_S3_
static void _anchor_002d1134() {}

// ADDRESS: FIRMWAREEXE 0x002d114c
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver11PackageInfoEEE10deallocateERS2_PS1_j
static void _anchor_002d114c() {}

// ADDRESS: FIRMWAREEXE 0x002d1168
// SYMBOL: _ZSt18__do_alloc_on_copyISaIN10ffupserver11PackageInfoEEEvRT_RKS3_St17integral_constantIbLb0EE
static void _anchor_002d1168() {}

// ADDRESS: FIRMWAREEXE 0x002d117c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEC1ERKS4_
static void _anchor_002d117c() {}

// ADDRESS: FIRMWAREEXE 0x002d119c
// SYMBOL: _ZSt22__uninitialized_copy_aIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEPS3_S3_ET0_T_SC_SB_RSaIT1_E
static void _anchor_002d119c() {}

// ADDRESS: FIRMWAREEXE 0x002d11c0
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEC1ERKS3_
static void _anchor_002d11c0() {}

// ADDRESS: FIRMWAREEXE 0x002d11e0
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEENSt11_Miter_baseIT_E13iterator_typeESB_
static void _anchor_002d11e0() {}

// ADDRESS: FIRMWAREEXE 0x002d11f8
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET1_T0_SD_SC_
static void _anchor_002d11f8() {}

// ADDRESS: FIRMWAREEXE 0x002d1244
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEEvT_S9_
static void _anchor_002d1244() {}

// ADDRESS: FIRMWAREEXE 0x002d125c
// SYMBOL: _ZSt12__miter_baseIPN10ffupserver11PackageInfoEENSt11_Miter_baseIT_E13iterator_typeES4_
static void _anchor_002d125c() {}

// ADDRESS: FIRMWAREEXE 0x002d1274
// SYMBOL: _ZSt14__copy_move_a2ILb0EPN10ffupserver11PackageInfoES2_ET1_T0_S4_S3_
static void _anchor_002d1274() {}

// ADDRESS: FIRMWAREEXE 0x002d12ac
// SYMBOL: _ZSt18uninitialized_copyIPN10ffupserver11PackageInfoES2_ET0_T_S4_S3_
static void _anchor_002d12ac() {}

// ADDRESS: FIRMWAREEXE 0x002d12d0
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d12d0() {}

// ADDRESS: FIRMWAREEXE 0x002d12e4
// SYMBOL: _ZNSt6vectorIN10ffupserver15PkgDownloadInfoESaIS1_EE15_M_erase_at_endEPS1_
static void _anchor_002d12e4() {}

// ADDRESS: FIRMWAREEXE 0x002d1314
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver15PkgDownloadInfoEEE10deallocateERS2_PS1_j
static void _anchor_002d1314() {}

// ADDRESS: FIRMWAREEXE 0x002d1330
// SYMBOL: _ZSt18__do_alloc_on_copyISaIN10ffupserver15PkgDownloadInfoEEEvRT_RKS3_St17integral_constantIbLb0EE
static void _anchor_002d1330() {}

// ADDRESS: FIRMWAREEXE 0x002d1344
// SYMBOL: _ZNSt12_Vector_baseIN10ffupserver15PkgDownloadInfoESaIS1_EE11_M_allocateEj
static void _anchor_002d1344() {}

// ADDRESS: FIRMWAREEXE 0x002d136c
// SYMBOL: _ZSt22__uninitialized_copy_aIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEPS3_S3_ET0_T_SC_SB_RSaIT1_E
static void _anchor_002d136c() {}

// ADDRESS: FIRMWAREEXE 0x002d1390
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEC1ERKS3_
static void _anchor_002d1390() {}

// ADDRESS: FIRMWAREEXE 0x002d13b0
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEENSt11_Miter_baseIT_E13iterator_typeESB_
static void _anchor_002d13b0() {}

// ADDRESS: FIRMWAREEXE 0x002d13c8
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEENS1_IPS3_S8_EEET1_T0_SD_SC_
static void _anchor_002d13c8() {}

// ADDRESS: FIRMWAREEXE 0x002d1414
// SYMBOL: _ZSt8_DestroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEEvT_S9_
static void _anchor_002d1414() {}

// ADDRESS: FIRMWAREEXE 0x002d142c
// SYMBOL: _ZSt12__miter_baseIPN10ffupserver15PkgDownloadInfoEENSt11_Miter_baseIT_E13iterator_typeES4_
static void _anchor_002d142c() {}

// ADDRESS: FIRMWAREEXE 0x002d1444
// SYMBOL: _ZSt14__copy_move_a2ILb0EPN10ffupserver15PkgDownloadInfoES2_ET1_T0_S4_S3_
static void _anchor_002d1444() {}

// ADDRESS: FIRMWAREEXE 0x002d147c
// SYMBOL: _ZSt18uninitialized_copyIPN10ffupserver15PkgDownloadInfoES2_ET0_T_S4_S3_
static void _anchor_002d147c() {}

// ADDRESS: FIRMWAREEXE 0x002d14a0
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataN10ffupserver11PackageTypeEddEEONSt16remove_referenceIT_E4typeEOS9_
static void _anchor_002d14a0() {}

// ADDRESS: FIRMWAREEXE 0x002d14b4
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataN10ffupserver11PackageTypeEddEEvRT_S8_
static void _anchor_002d14b4() {}

// ADDRESS: FIRMWAREEXE 0x002d14f0
// SYMBOL: _ZNSaIN10ffupserver14PkgVersionInfoEEC1Ev
static void _anchor_002d14f0() {}

// ADDRESS: FIRMWAREEXE 0x002d1508
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver14PkgVersionInfoEED1Ev
static void _anchor_002d1508() {}

// ADDRESS: FIRMWAREEXE 0x002d151c
// SYMBOL: _ZNSt12_Destroy_auxILb1EE9__destroyIPN10ffupserver14PkgVersionInfoEEEvT_S5_
static void _anchor_002d151c() {}

// ADDRESS: FIRMWAREEXE 0x002d1530
// SYMBOL: _ZNSaIN10ffupserver15PkgDownloadInfoEEC1Ev
static void _anchor_002d1530() {}

// ADDRESS: FIRMWAREEXE 0x002d1548
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver15PkgDownloadInfoEED1Ev
static void _anchor_002d1548() {}

// ADDRESS: FIRMWAREEXE 0x002d155c
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN10ffupserver15PkgDownloadInfoEEEvT_S5_
static void _anchor_002d155c() {}

// ADDRESS: FIRMWAREEXE 0x002d158c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver14PkgVersionInfoEE10deallocateEPS2_j
static void _anchor_002d158c() {}

// ADDRESS: FIRMWAREEXE 0x002d15a4
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver14PkgVersionInfoEEE8allocateERS2_j
static void _anchor_002d15a4() {}

// ADDRESS: FIRMWAREEXE 0x002d15c4
// SYMBOL: _ZSt18uninitialized_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEPS3_ET0_T_SC_SB_
static void _anchor_002d15c4() {}

// ADDRESS: FIRMWAREEXE 0x002d15e8
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEELb0EE7_S_baseES9_
static void _anchor_002d15e8() {}

// ADDRESS: FIRMWAREEXE 0x002d15fc
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESB_
static void _anchor_002d15fc() {}

// ADDRESS: FIRMWAREEXE 0x002d1614
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESA_
static void _anchor_002d1614() {}

// ADDRESS: FIRMWAREEXE 0x002d162c
// SYMBOL: _ZSt13__copy_move_aILb0EPKN10ffupserver14PkgVersionInfoEPS1_ET1_T0_S6_S5_
static void _anchor_002d162c() {}

// ADDRESS: FIRMWAREEXE 0x002d1650
// SYMBOL: _ZNSt12_Destroy_auxILb1EE9__destroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS5_SaIS5_EEEEEEvT_SB_
static void _anchor_002d1650() {}

// ADDRESS: FIRMWAREEXE 0x002d1664
// SYMBOL: _ZNSt10_Iter_baseIPN10ffupserver14PkgVersionInfoELb0EE7_S_baseES2_
static void _anchor_002d1664() {}

// ADDRESS: FIRMWAREEXE 0x002d1678
// SYMBOL: _ZSt12__niter_baseIPN10ffupserver14PkgVersionInfoEENSt11_Niter_baseIT_E13iterator_typeES4_
static void _anchor_002d1678() {}

// ADDRESS: FIRMWAREEXE 0x002d1690
// SYMBOL: _ZSt13__copy_move_aILb0EPN10ffupserver14PkgVersionInfoES2_ET1_T0_S4_S3_
static void _anchor_002d1690() {}

// ADDRESS: FIRMWAREEXE 0x002d16b4
// SYMBOL: _ZNSt20__uninitialized_copyILb1EE13__uninit_copyIPN10ffupserver14PkgVersionInfoES4_EET0_T_S6_S5_
static void _anchor_002d16b4() {}

// ADDRESS: FIRMWAREEXE 0x002d16d4
// SYMBOL: _ZNKSt6vectorIN10ffupserver11PackageInfoESaIS1_EE8max_sizeEv
static void _anchor_002d16d4() {}

// ADDRESS: FIRMWAREEXE 0x002d16f8
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver11PackageInfoEEE8allocateERS2_j
static void _anchor_002d16f8() {}

// ADDRESS: FIRMWAREEXE 0x002d1718
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPN10ffupserver11PackageInfoESt13move_iteratorIS2_EET0_T_
static void _anchor_002d1718() {}

// ADDRESS: FIRMWAREEXE 0x002d1738
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPN10ffupserver11PackageInfoEES3_S2_ET0_T_S6_S5_RSaIT1_E
static void _anchor_002d1738() {}

// ADDRESS: FIRMWAREEXE 0x002d175c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEE7destroyIS2_EEvPT_
static void _anchor_002d175c() {}

// ADDRESS: FIRMWAREEXE 0x002d1774
// SYMBOL: _ZNSaIN10ffupserver11PackageInfoEEC1Ev
static void _anchor_002d1774() {}

// ADDRESS: FIRMWAREEXE 0x002d178c
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEED1Ev
static void _anchor_002d178c() {}

// ADDRESS: FIRMWAREEXE 0x002d17a0
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN10ffupserver11PackageInfoEEEvT_S5_
static void _anchor_002d17a0() {}

// ADDRESS: FIRMWAREEXE 0x002d17d0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEE10deallocateEPS2_j
static void _anchor_002d17d0() {}

// ADDRESS: FIRMWAREEXE 0x002d17e8
// SYMBOL: _ZSt18uninitialized_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEPS3_ET0_T_SC_SB_
static void _anchor_002d17e8() {}

// ADDRESS: FIRMWAREEXE 0x002d180c
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEELb0EE7_S_baseES9_
static void _anchor_002d180c() {}

// ADDRESS: FIRMWAREEXE 0x002d1820
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESB_
static void _anchor_002d1820() {}

// ADDRESS: FIRMWAREEXE 0x002d1838
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESA_
static void _anchor_002d1838() {}

// ADDRESS: FIRMWAREEXE 0x002d1850
// SYMBOL: _ZSt13__copy_move_aILb0EPKN10ffupserver11PackageInfoEPS1_ET1_T0_S6_S5_
static void _anchor_002d1850() {}

// ADDRESS: FIRMWAREEXE 0x002d1874
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS5_SaIS5_EEEEEEvT_SB_
static void _anchor_002d1874() {}

// ADDRESS: FIRMWAREEXE 0x002d18b8
// SYMBOL: _ZNSt10_Iter_baseIPN10ffupserver11PackageInfoELb0EE7_S_baseES2_
static void _anchor_002d18b8() {}

// ADDRESS: FIRMWAREEXE 0x002d18cc
// SYMBOL: _ZSt12__niter_baseIPN10ffupserver11PackageInfoEENSt11_Niter_baseIT_E13iterator_typeES4_
static void _anchor_002d18cc() {}

// ADDRESS: FIRMWAREEXE 0x002d18e4
// SYMBOL: _ZSt13__copy_move_aILb0EPN10ffupserver11PackageInfoES2_ET1_T0_S4_S3_
static void _anchor_002d18e4() {}

// ADDRESS: FIRMWAREEXE 0x002d1908
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIPN10ffupserver11PackageInfoES4_EET0_T_S6_S5_
static void _anchor_002d1908() {}

// ADDRESS: FIRMWAREEXE 0x002d1968
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver15PkgDownloadInfoEE10deallocateEPS2_j
static void _anchor_002d1968() {}

// ADDRESS: FIRMWAREEXE 0x002d1980
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver15PkgDownloadInfoEEE8allocateERS2_j
static void _anchor_002d1980() {}

// ADDRESS: FIRMWAREEXE 0x002d19a0
// SYMBOL: _ZSt18uninitialized_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEPS3_ET0_T_SC_SB_
static void _anchor_002d19a0() {}

// ADDRESS: FIRMWAREEXE 0x002d19c4
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEELb0EE7_S_baseES9_
static void _anchor_002d19c4() {}

// ADDRESS: FIRMWAREEXE 0x002d19d8
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESB_
static void _anchor_002d19d8() {}

// ADDRESS: FIRMWAREEXE 0x002d19f0
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESA_
static void _anchor_002d19f0() {}

// ADDRESS: FIRMWAREEXE 0x002d1a08
// SYMBOL: _ZSt13__copy_move_aILb0EPKN10ffupserver15PkgDownloadInfoEPS1_ET1_T0_S6_S5_
static void _anchor_002d1a08() {}

// ADDRESS: FIRMWAREEXE 0x002d1a2c
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS5_SaIS5_EEEEEEvT_SB_
static void _anchor_002d1a2c() {}

// ADDRESS: FIRMWAREEXE 0x002d1a70
// SYMBOL: _ZNSt10_Iter_baseIPN10ffupserver15PkgDownloadInfoELb0EE7_S_baseES2_
static void _anchor_002d1a70() {}

// ADDRESS: FIRMWAREEXE 0x002d1a84
// SYMBOL: _ZSt12__niter_baseIPN10ffupserver15PkgDownloadInfoEENSt11_Niter_baseIT_E13iterator_typeES4_
static void _anchor_002d1a84() {}

// ADDRESS: FIRMWAREEXE 0x002d1a9c
// SYMBOL: _ZSt13__copy_move_aILb0EPN10ffupserver15PkgDownloadInfoES2_ET1_T0_S4_S3_
static void _anchor_002d1a9c() {}

// ADDRESS: FIRMWAREEXE 0x002d1ac0
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIPN10ffupserver15PkgDownloadInfoES4_EET0_T_S6_S5_
static void _anchor_002d1ac0() {}

// ADDRESS: FIRMWAREEXE 0x002d1b20
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver14PkgVersionInfoEEC1Ev
static void _anchor_002d1b20() {}

// ADDRESS: FIRMWAREEXE 0x002d1b34
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver15PkgDownloadInfoEEC1Ev
static void _anchor_002d1b34() {}

// ADDRESS: FIRMWAREEXE 0x002d1b48
// SYMBOL: _ZSt11__addressofIN10ffupserver15PkgDownloadInfoEEPT_RS2_
static void _anchor_002d1b48() {}

// ADDRESS: FIRMWAREEXE 0x002d1b5c
// SYMBOL: _ZSt8_DestroyIN10ffupserver15PkgDownloadInfoEEvPT_
static void _anchor_002d1b5c() {}

// ADDRESS: FIRMWAREEXE 0x002d1b70
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver14PkgVersionInfoEE8allocateEjPKv
static void _anchor_002d1b70() {}

// ADDRESS: FIRMWAREEXE 0x002d1bb0
// SYMBOL: _ZNSt20__uninitialized_copyILb1EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS5_SaIS5_EEEEPS5_EET0_T_SE_SD_
static void _anchor_002d1bb0() {}

// ADDRESS: FIRMWAREEXE 0x002d1bd0
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES9_
static void _anchor_002d1bd0() {}

// ADDRESS: FIRMWAREEXE 0x002d1bec
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES8_
static void _anchor_002d1bec() {}

// ADDRESS: FIRMWAREEXE 0x002d1c08
// SYMBOL: _ZNSt11__copy_moveILb0ELb1ESt26random_access_iterator_tagE8__copy_mIN10ffupserver14PkgVersionInfoEEEPT_PKS5_S8_S6_
static void _anchor_002d1c08() {}

// ADDRESS: FIRMWAREEXE 0x002d1c58
// SYMBOL: _ZNSt16allocator_traitsISaIN10ffupserver11PackageInfoEEE8max_sizeERKS2_
static void _anchor_002d1c58() {}

// ADDRESS: FIRMWAREEXE 0x002d1c70
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEE8allocateEjPKv
static void _anchor_002d1c70() {}

// ADDRESS: FIRMWAREEXE 0x002d1cac
// SYMBOL: _ZNSt13move_iteratorIPN10ffupserver11PackageInfoEEC1ES2_
static void _anchor_002d1cac() {}

// ADDRESS: FIRMWAREEXE 0x002d1cc8
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPN10ffupserver11PackageInfoEES3_ET0_T_S6_S5_
static void _anchor_002d1cc8() {}

// ADDRESS: FIRMWAREEXE 0x002d1cec
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEEC1Ev
static void _anchor_002d1cec() {}

// ADDRESS: FIRMWAREEXE 0x002d1d00
// SYMBOL: _ZSt11__addressofIN10ffupserver11PackageInfoEEPT_RS2_
static void _anchor_002d1d00() {}

// ADDRESS: FIRMWAREEXE 0x002d1d14
// SYMBOL: _ZSt8_DestroyIN10ffupserver11PackageInfoEEvPT_
static void _anchor_002d1d14() {}

// ADDRESS: FIRMWAREEXE 0x002d1d28
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS5_SaIS5_EEEEPS5_EET0_T_SE_SD_
static void _anchor_002d1d28() {}

// ADDRESS: FIRMWAREEXE 0x002d1da4
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES9_
static void _anchor_002d1da4() {}

// ADDRESS: FIRMWAREEXE 0x002d1dc0
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES8_
static void _anchor_002d1dc0() {}

// ADDRESS: FIRMWAREEXE 0x002d1e64
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPKN10ffupserver11PackageInfoEPS4_EET0_T_S9_S8_
static void _anchor_002d1e64() {}

// ADDRESS: FIRMWAREEXE 0x002d1ea8
// SYMBOL: _ZN9__gnu_cxxneIPN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_002d1ea8() {}

// ADDRESS: FIRMWAREEXE 0x002d1ed8
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002d1ed8() {}

// ADDRESS: FIRMWAREEXE 0x002d1ef8
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002d1ef8() {}

// ADDRESS: FIRMWAREEXE 0x002d1f10
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPN10ffupserver11PackageInfoES5_EET0_T_S7_S6_
static void _anchor_002d1f10() {}

// ADDRESS: FIRMWAREEXE 0x002d1f54
// SYMBOL: _ZSt7forwardIRN10ffupserver11PackageInfoEEOT_RNSt16remove_referenceIS3_E4typeE
static void _anchor_002d1f54() {}

// ADDRESS: FIRMWAREEXE 0x002d1f68
// SYMBOL: _ZSt10_ConstructIN10ffupserver11PackageInfoEIRS1_EEvPT_DpOT0_
static void _anchor_002d1f68() {}

// ADDRESS: FIRMWAREEXE 0x002d1fa8
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN10ffupserver15PkgDownloadInfoEE8allocateEjPKv
static void _anchor_002d1fa8() {}

// ADDRESS: FIRMWAREEXE 0x002d1fe4
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS5_SaIS5_EEEEPS5_EET0_T_SE_SD_
static void _anchor_002d1fe4() {}

// ADDRESS: FIRMWAREEXE 0x002d2060
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES9_
static void _anchor_002d2060() {}

// ADDRESS: FIRMWAREEXE 0x002d207c
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES8_
static void _anchor_002d207c() {}

// ADDRESS: FIRMWAREEXE 0x002d20e8
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPKN10ffupserver15PkgDownloadInfoEPS4_EET0_T_S9_S8_
static void _anchor_002d20e8() {}

// ADDRESS: FIRMWAREEXE 0x002d212c
// SYMBOL: _ZN9__gnu_cxxneIPN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_002d212c() {}

// ADDRESS: FIRMWAREEXE 0x002d215c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002d215c() {}

// ADDRESS: FIRMWAREEXE 0x002d217c
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002d217c() {}

// ADDRESS: FIRMWAREEXE 0x002d2194
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPN10ffupserver15PkgDownloadInfoES5_EET0_T_S7_S6_
static void _anchor_002d2194() {}

// ADDRESS: FIRMWAREEXE 0x002d21d8
// SYMBOL: _ZSt7forwardIRN10ffupserver15PkgDownloadInfoEEOT_RNSt16remove_referenceIS3_E4typeE
static void _anchor_002d21d8() {}

// ADDRESS: FIRMWAREEXE 0x002d21ec
// SYMBOL: _ZSt10_ConstructIN10ffupserver15PkgDownloadInfoEIRS1_EEvPT_DpOT0_
static void _anchor_002d21ec() {}

// ADDRESS: FIRMWAREEXE 0x002d222c
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN10ffupserver14PkgVersionInfoEE8max_sizeEv
static void _anchor_002d222c() {}

// ADDRESS: FIRMWAREEXE 0x002d2248
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEPS3_ET0_T_SC_SB_
static void _anchor_002d2248() {}

// ADDRESS: FIRMWAREEXE 0x002d2278
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN10ffupserver11PackageInfoEE8max_sizeEv
static void _anchor_002d2278() {}

// ADDRESS: FIRMWAREEXE 0x002d2290
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPN10ffupserver11PackageInfoEES5_EET0_T_S8_S7_
static void _anchor_002d2290() {}

// ADDRESS: FIRMWAREEXE 0x002d230c
// SYMBOL: _ZN9__gnu_cxxneIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESD_
static void _anchor_002d230c() {}

// ADDRESS: FIRMWAREEXE 0x002d233c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_002d233c() {}

// ADDRESS: FIRMWAREEXE 0x002d235c
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_002d235c() {}

// ADDRESS: FIRMWAREEXE 0x002d2374
// SYMBOL: _ZSt10_ConstructIN10ffupserver11PackageInfoEIRKS1_EEvPT_DpOT0_
static void _anchor_002d2374() {}

// ADDRESS: FIRMWAREEXE 0x002d23b4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver11PackageInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d23b4() {}

// ADDRESS: FIRMWAREEXE 0x002d23c8
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN10ffupserver15PkgDownloadInfoEE8max_sizeEv
static void _anchor_002d23c8() {}

// ADDRESS: FIRMWAREEXE 0x002d23e0
// SYMBOL: _ZSt7forwardIRKN10ffupserver15PkgDownloadInfoEEOT_RNSt16remove_referenceIS4_E4typeE
static void _anchor_002d23e0() {}

// ADDRESS: FIRMWAREEXE 0x002d23f4
// SYMBOL: _ZSt10_ConstructIN10ffupserver15PkgDownloadInfoEIRKS1_EEvPT_DpOT0_
static void _anchor_002d23f4() {}

// ADDRESS: FIRMWAREEXE 0x002d2434
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN10ffupserver15PkgDownloadInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002d2434() {}

// ADDRESS: FIRMWAREEXE 0x002d2448
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPKN10ffupserver14PkgVersionInfoESt6vectorIS3_SaIS3_EEEEPS3_ET1_T0_SC_SB_
static void _anchor_002d2448() {}

// ADDRESS: FIRMWAREEXE 0x002d2480
// SYMBOL: _ZStneIPN10ffupserver11PackageInfoEEbRKSt13move_iteratorIT_ES7_
static void _anchor_002d2480() {}

// ADDRESS: FIRMWAREEXE 0x002d24a4
// SYMBOL: _ZNSt13move_iteratorIPN10ffupserver11PackageInfoEEppEv
static void _anchor_002d24a4() {}

// ADDRESS: FIRMWAREEXE 0x002d24c4
// SYMBOL: _ZSt4moveIRN10ffupserver11PackageInfoEEONSt16remove_referenceIT_E4typeEOS4_
static void _anchor_002d24c4() {}

// ADDRESS: FIRMWAREEXE 0x002d24d8
// SYMBOL: _ZNKSt13move_iteratorIPN10ffupserver11PackageInfoEEdeEv
static void _anchor_002d24d8() {}

// ADDRESS: FIRMWAREEXE 0x002d24f4
// SYMBOL: _ZSt7forwardIN10ffupserver11PackageInfoEEOT_RNSt16remove_referenceIS2_E4typeE
static void _anchor_002d24f4() {}

// ADDRESS: FIRMWAREEXE 0x002d2590
// SYMBOL: _ZSt10_ConstructIN10ffupserver11PackageInfoEIS1_EEvPT_DpOT0_
static void _anchor_002d2590() {}

// ADDRESS: FIRMWAREEXE 0x002d25c0
// SYMBOL: _ZSteqIPN10ffupserver11PackageInfoEEbRKSt13move_iteratorIT_ES7_
static void _anchor_002d25c0() {}

// ADDRESS: FIRMWAREEXE 0x002d25ec
// SYMBOL: _ZNKSt13move_iteratorIPN10ffupserver11PackageInfoEE4baseEv
static void _anchor_002d25ec() {}

