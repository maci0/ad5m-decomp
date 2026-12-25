#include <stdint.h>
#include <stddef.h>
#include <ctype.h>
#include <algorithm>
#include <functional>
#include <string>
#include <vector>

// Wave 16 (ffsdk-stl-w16): naturally trigger GCC 4.9.4 (-O0 -std=gnu++11)
// to emit STL / template symbols from 0x275420..0x278cf8 and 0x27bac4:
//   - std::function<void(int, int)>
//   - std::function<void(int)>
//   - std::function<void(int, const std::vector<ffsdk::FileInfo>&)>
//   - std::vector<ffsdk::FileInfo>
//   - std::sort<std::vector<ffsdk::FileInfo>::iterator, bool(*)(const FileInfo&, const FileInfo&)>
//   - std::vector<std::string> copy assignment and const operator[]
//   - std::operator+(const std::string&, const char*)
//   - std::transform for Utils::toUpper/toLower

namespace ffsdk {

enum FileType {
    TYPE_NONE = 0,
    TYPE_FILE = 1,
    TYPE_DIR = 2
};

struct FileInfo {
    FileType type;      // +0x00
    unsigned int size;  // +0x04
    long mtime;         // +0x08
    std::string name;   // +0x0c
    std::string user;   // +0x10

    FileInfo();
    FileInfo(const FileInfo &other);
    FileInfo(FileInfo &&other) noexcept;
    FileInfo &operator=(const FileInfo &other);
    FileInfo &operator=(FileInfo &&other);
};

bool compareFileInfo(const FileInfo &a, const FileInfo &b);

} // namespace ffsdk

namespace {

static void _ffsdk_stl_instantiate()
{
    // std::function<void(int, int)>
    {
        std::function<void(int, int)> f1;
        std::function<void(int, int)> f2(nullptr);
        std::function<void(int, int)> f3(f1);
        f1 = f2;
        f1.swap(f3);
        if (f1) {
            f1(1, 2);
        }
    }

    // std::function<void(int)>
    {
        std::function<void(int)> f1;
        std::function<void(int)> f2(f1);
        f1 = f2;
        f1.swap(f2);
        if (f1) {
            f1(1);
        }
    }

    // std::function<void(int, const std::vector<ffsdk::FileInfo>&)>
    {
        std::function<void(int, const std::vector<ffsdk::FileInfo> &)> f1;
        std::function<void(int, const std::vector<ffsdk::FileInfo> &)> f2(f1);
        std::vector<ffsdk::FileInfo> v;
        f1 = f2;
        f1.swap(f2);
        if (f1) {
            f1(0, v);
        }
    }

    // std::vector<ffsdk::FileInfo> + std::sort
    {
        std::vector<ffsdk::FileInfo> v1;
        std::vector<ffsdk::FileInfo> v2;
        ffsdk::FileInfo info;
        v1.push_back(std::move(info));
        std::vector<ffsdk::FileInfo>::const_iterator cit = v1.begin();
        (void)cit;
        v1.insert(v1.cbegin(), v2.begin(), v2.end());
        (void)v1.size();
        std::sort(v1.begin(), v1.end(), &ffsdk::compareFileInfo);
        v1.clear();
    }

    // std::vector<std::string> copy assignment + const operator[] + string operator+
    {
        std::vector<std::string> s1;
        const std::vector<std::string> s2;
        s1 = s2;
        if (!s2.empty()) {
            std::string tmp = s2[0] + "/";
            (void)tmp;
        }
    }

    // std::transform (Utils::toUpper / toLower)
    {
        const std::string src;
        std::string dst;
        std::transform(src.begin(), src.end(), dst.begin(), ::toupper);
    }
}

static void (*_keep_ffsdk_stl_instantiate)() __attribute__((used)) = &_ffsdk_stl_instantiate;

} // namespace

// Verified Wave 16 STL template anchors (-O0 -std=gnu++11, linaro-arm-4.9.4-g++)

// ADDRESS: FIRMWAREEXE 0x00275420
// SYMBOL: _ZNSt8functionIFviiEED1Ev
static void _anchor_00275420() {}

// ADDRESS: FIRMWAREEXE 0x0027543c
// SYMBOL: _ZNSt8functionIFviEED1Ev
static void _anchor_0027543c() {}

// ADDRESS: FIRMWAREEXE 0x002754a0
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEED1Ev
static void _anchor_002754a0() {}

// ADDRESS: FIRMWAREEXE 0x00275738
// SYMBOL: _ZNSt15binary_functionIiivEC1Ev
static void _anchor_00275738() {}

// ADDRESS: FIRMWAREEXE 0x0027574c
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvIiiEEC1Ev
static void _anchor_0027574c() {}

// ADDRESS: FIRMWAREEXE 0x00275764
// SYMBOL: _ZNSt8functionIFviiEEC1Ev
static void _anchor_00275764() {}

// ADDRESS: FIRMWAREEXE 0x00275784
// SYMBOL: _ZNSt14unary_functionIivEC1Ev
static void _anchor_00275784() {}

// ADDRESS: FIRMWAREEXE 0x00275798
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvIiEEC1Ev
static void _anchor_00275798() {}

// ADDRESS: FIRMWAREEXE 0x002757b0
// SYMBOL: _ZNSt8functionIFviEEC1Ev
static void _anchor_002757b0() {}

// ADDRESS: FIRMWAREEXE 0x002757d0
// SYMBOL: _ZNSt8functionIFviiEEaSERKS1_
static void _anchor_002757d0() {}

// ADDRESS: FIRMWAREEXE 0x00275808
// SYMBOL: _ZNSt8functionIFviEEaSERKS1_
static void _anchor_00275808() {}

// ADDRESS: FIRMWAREEXE 0x00275840
// SYMBOL: _ZNSt15binary_functionIiRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEvEC1Ev
static void _anchor_00275840() {}

// ADDRESS: FIRMWAREEXE 0x00275854
// SYMBOL: _ZNSt31_Maybe_unary_or_binary_functionIvIiRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC1Ev
static void _anchor_00275854() {}

// ADDRESS: FIRMWAREEXE 0x0027586c
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC1Ev
static void _anchor_0027586c() {}

// ADDRESS: FIRMWAREEXE 0x002758ac
// SYMBOL: _ZNSt6vectorISsSaISsEEaSERKS1_
static void _anchor_002758ac() {}

// ADDRESS: FIRMWAREEXE 0x00275a9c
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEaSERKS8_
static void _anchor_00275a9c() {}

// ADDRESS: FIRMWAREEXE 0x00275ad4
// SYMBOL: _ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_ERKS6_PKS3_
static void _anchor_00275ad4() {}

// ADDRESS: FIRMWAREEXE 0x00275b48
// SYMBOL: _ZNKSt8functionIFviiEEcvbEv
static void _anchor_00275b48() {}

// ADDRESS: FIRMWAREEXE 0x00275b7c
// SYMBOL: _ZNKSt8functionIFviiEEclEii
static void _anchor_00275b7c() {}

// ADDRESS: FIRMWAREEXE 0x00275bc8
// SYMBOL: _ZNSt8functionIFviiEEC1EDn
static void _anchor_00275bc8() {}

// ADDRESS: FIRMWAREEXE 0x00275bec
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE5clearEv
static void _anchor_00275bec() {}

// ADDRESS: FIRMWAREEXE 0x00275c08
// SYMBOL: _ZSt4moveIRN5ffsdk8FileInfoEEONSt16remove_referenceIT_E4typeEOS4_
static void _anchor_00275c08() {}

// ADDRESS: FIRMWAREEXE 0x00275c1c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE9push_backEOS1_
static void _anchor_00275c1c() {}

// ADDRESS: FIRMWAREEXE 0x00275c3c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EEC1Ev
static void _anchor_00275c3c() {}

// ADDRESS: FIRMWAREEXE 0x00275c58
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE3endEv
static void _anchor_00275c58() {}

// ADDRESS: FIRMWAREEXE 0x00275c7c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE5beginEv
static void _anchor_00275c7c() {}

// ADDRESS: FIRMWAREEXE 0x00275c9c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1IPS2_EERKNS0_IT_NS_11__enable_ifIXsrSt10__are_sameISB_SA_E7__valueES7_E6__typeEEE
static void _anchor_00275c9c() {}

// ADDRESS: FIRMWAREEXE 0x00275cc0
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE6insertIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEvEES8_NS6_IPKS1_S3_EET_SC_
static void _anchor_00275cc0() {}

// ADDRESS: FIRMWAREEXE 0x00275d88
// SYMBOL: _ZNKSt6vectorISsSaISsEEixEj
static void _anchor_00275d88() {}

// ADDRESS: FIRMWAREEXE 0x00275da8
// SYMBOL: _ZSt4sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEPFbRKS3_SA_EEvT_SD_T0_
static void _anchor_00275da8() {}

// ADDRESS: FIRMWAREEXE 0x00275dcc
// SYMBOL: _ZNSt8functionIFviiEEC1ERKS1_
static void _anchor_00275dcc() {}

// ADDRESS: FIRMWAREEXE 0x00275e24
// SYMBOL: _ZNSt8functionIFviEEC1ERKS1_
static void _anchor_00275e24() {}

// ADDRESS: FIRMWAREEXE 0x00275e7c
// SYMBOL: _ZNKSt8functionIFviEEcvbEv
static void _anchor_00275e7c() {}

// ADDRESS: FIRMWAREEXE 0x00275f34
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEC1ERKS8_
static void _anchor_00275f34() {}

// ADDRESS: FIRMWAREEXE 0x00275f8c
// SYMBOL: _ZNKSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEcvbEv
static void _anchor_00275f8c() {}

// ADDRESS: FIRMWAREEXE 0x00275fac
// SYMBOL: _ZSt7forwardIRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEOT_RNSt16remove_referenceIS7_E4typeE
static void _anchor_00275fac() {}

// ADDRESS: FIRMWAREEXE 0x00275fc0
// SYMBOL: _ZNKSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEEclEiS6_
static void _anchor_00275fc0() {}

// ADDRESS: FIRMWAREEXE 0x002760a0
// SYMBOL: _ZNSt8functionIFviiEE4swapERS1_
static void _anchor_002760a0() {}

// ADDRESS: FIRMWAREEXE 0x002760e0
// SYMBOL: _ZNSt8functionIFviEE4swapERS1_
static void _anchor_002760e0() {}

// ADDRESS: FIRMWAREEXE 0x00276218
// SYMBOL: _ZNSt6vectorISsSaISsEE20_M_allocate_and_copyIN9__gnu_cxx17__normal_iteratorIPKSsS1_EEEEPSsjT_S9_
static void _anchor_00276218() {}

// ADDRESS: FIRMWAREEXE 0x00276358
// SYMBOL: _ZNSt8functionIFviRKSt6vectorIN5ffsdk8FileInfoESaIS2_EEEE4swapERS8_
static void _anchor_00276358() {}

// ADDRESS: FIRMWAREEXE 0x00276398
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE15_M_erase_at_endEPS1_
static void _anchor_00276398() {}

// ADDRESS: FIRMWAREEXE 0x002763c8
// SYMBOL: _ZSt7forwardIN5ffsdk8FileInfoEEOT_RNSt16remove_referenceIS2_E4typeE
static void _anchor_002763c8() {}

// ADDRESS: FIRMWAREEXE 0x002763dc
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE12emplace_backIIS1_EEEvDpOT_
static void _anchor_002763dc() {}

// ADDRESS: FIRMWAREEXE 0x00276430
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE12_Vector_implD1Ev
static void _anchor_00276430() {}

// ADDRESS: FIRMWAREEXE 0x00276448
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EEC1Ev
static void _anchor_00276448() {}

// ADDRESS: FIRMWAREEXE 0x00276464
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EED1Ev
static void _anchor_00276464() {}

// ADDRESS: FIRMWAREEXE 0x002764a4
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_002764a4() {}

// ADDRESS: FIRMWAREEXE 0x002764b8
// SYMBOL: _ZSt8_DestroyIPN5ffsdk8FileInfoES1_EvT_S3_RSaIT0_E
static void _anchor_002764b8() {}

// ADDRESS: FIRMWAREEXE 0x002764d4
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1ERKS3_
static void _anchor_002764d4() {}

// ADDRESS: FIRMWAREEXE 0x002764f4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_002764f4() {}

// ADDRESS: FIRMWAREEXE 0x00276508
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE6cbeginEv
static void _anchor_00276508() {}

// ADDRESS: FIRMWAREEXE 0x00276530
// SYMBOL: _ZN9__gnu_cxxmiIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEENS_17__normal_iteratorIT_T0_E15difference_typeERKSB_SE_
static void _anchor_00276530() {}

// ADDRESS: FIRMWAREEXE 0x00276568
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEplEi
static void _anchor_00276568() {}

// ADDRESS: FIRMWAREEXE 0x0027659c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE18_M_insert_dispatchIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEEEvS8_T_S9_St12__false_type
static void _anchor_0027659c() {}

// ADDRESS: FIRMWAREEXE 0x002765f0
// SYMBOL: _ZN9__gnu_cxx5__ops16__iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEENS0_15_Iter_comp_iterIT_EES9_
static void _anchor_002765f0() {}

// ADDRESS: FIRMWAREEXE 0x00276610
// SYMBOL: _ZSt6__sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_00276610() {}

// ADDRESS: FIRMWAREEXE 0x002767ec
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiiEEONSt16remove_referenceIT_E4typeEOS7_
static void _anchor_002767ec() {}

// ADDRESS: FIRMWAREEXE 0x00276800
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiiEEvRT_S6_
static void _anchor_00276800() {}

// ADDRESS: FIRMWAREEXE 0x0027683c
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiEEONSt16remove_referenceIT_E4typeEOS7_
static void _anchor_0027683c() {}

// ADDRESS: FIRMWAREEXE 0x00276850
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiEEvRT_S6_
static void _anchor_00276850() {}

// ADDRESS: FIRMWAREEXE 0x00276a44
// SYMBOL: _ZSt4moveIRPFvRKSt9_Any_dataiRKSt6vectorIN5ffsdk8FileInfoESaIS5_EEEEONSt16remove_referenceIT_E4typeEOSE_
static void _anchor_00276a44() {}

// ADDRESS: FIRMWAREEXE 0x00276a58
// SYMBOL: _ZSt4swapIPFvRKSt9_Any_dataiRKSt6vectorIN5ffsdk8FileInfoESaIS5_EEEEvRT_SD_
static void _anchor_00276a58() {}

// ADDRESS: FIRMWAREEXE 0x00276a94
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE9constructIS1_IS1_EEEvRS2_PT_DpOT0_
static void _anchor_00276a94() {}

// ADDRESS: FIRMWAREEXE 0x00276ab8
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE19_M_emplace_back_auxIIS1_EEEvDpOT_
static void _anchor_00276ab8() {}

// ADDRESS: FIRMWAREEXE 0x00276bf8
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE12_Vector_implC1Ev
static void _anchor_00276bf8() {}

// ADDRESS: FIRMWAREEXE 0x00276c24
// SYMBOL: _ZNSaIN5ffsdk8FileInfoEED1Ev
static void _anchor_00276c24() {}

// ADDRESS: FIRMWAREEXE 0x00276c3c
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE13_M_deallocateEPS1_j
static void _anchor_00276c3c() {}

// ADDRESS: FIRMWAREEXE 0x00276c60
// SYMBOL: _ZSt8_DestroyIPN5ffsdk8FileInfoEEvT_S3_
static void _anchor_00276c60() {}

// ADDRESS: FIRMWAREEXE 0x00276c78
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEC1ERKS4_
static void _anchor_00276c78() {}

// ADDRESS: FIRMWAREEXE 0x00276c98
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEE4baseEv
static void _anchor_00276c98() {}

// ADDRESS: FIRMWAREEXE 0x00276cac
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE15_M_range_insertIN9__gnu_cxx17__normal_iteratorIPS1_S3_EEEEvS8_T_S9_St20forward_iterator_tag
static void _anchor_00276cac() {}

// ADDRESS: FIRMWAREEXE 0x00276f5c
// SYMBOL: _ZN9__gnu_cxx5__ops15_Iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEC1ES7_
static void _anchor_00276f5c() {}

// ADDRESS: FIRMWAREEXE 0x00276f78
// SYMBOL: _ZN9__gnu_cxxneIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_00276f78() {}

// ADDRESS: FIRMWAREEXE 0x00276fa8
// SYMBOL: _ZN9__gnu_cxxmiIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEENS_17__normal_iteratorIT_T0_E15difference_typeERKSA_SD_
static void _anchor_00276fa8() {}

// ADDRESS: FIRMWAREEXE 0x00276fe0
// SYMBOL: _ZSt16__introsort_loopIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiNS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_T1_
static void _anchor_00276fe0() {}

// ADDRESS: FIRMWAREEXE 0x00277050
// SYMBOL: _ZSt22__final_insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_00277050() {}

// ADDRESS: FIRMWAREEXE 0x002772e0
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIPSsS2_EET0_T_S4_S3_
static void _anchor_002772e0() {}

// ADDRESS: FIRMWAREEXE 0x00277340
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE9constructIS2_IS2_EEEvPT_DpOT0_
static void _anchor_00277340() {}

// ADDRESS: FIRMWAREEXE 0x00277374
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE12_M_check_lenEjPKc
static void _anchor_00277374() {}

// ADDRESS: FIRMWAREEXE 0x00277404
// SYMBOL: _ZNSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE11_M_allocateEj
static void _anchor_00277404() {}

// ADDRESS: FIRMWAREEXE 0x0027742c
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE4sizeEv
static void _anchor_0027742c() {}

// ADDRESS: FIRMWAREEXE 0x00277458
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPN5ffsdk8FileInfoES2_SaIS1_EET0_T_S5_S4_RT1_
static void _anchor_00277458() {}

// ADDRESS: FIRMWAREEXE 0x0027748c
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE7destroyIS1_EEvRS2_PT_
static void _anchor_0027748c() {}

// ADDRESS: FIRMWAREEXE 0x002774a4
// SYMBOL: _ZNSaIN5ffsdk8FileInfoEEC1Ev
static void _anchor_002774a4() {}

// ADDRESS: FIRMWAREEXE 0x002774bc
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEED1Ev
static void _anchor_002774bc() {}

// ADDRESS: FIRMWAREEXE 0x002774d0
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE10deallocateERS2_PS1_j
static void _anchor_002774d0() {}

// ADDRESS: FIRMWAREEXE 0x002774ec
// SYMBOL: _ZNSt12_Destroy_auxILb0EE9__destroyIPN5ffsdk8FileInfoEEEvT_S5_
static void _anchor_002774ec() {}

// ADDRESS: FIRMWAREEXE 0x0027751c
// SYMBOL: _ZSt8distanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E15difference_typeESA_SA_
static void _anchor_0027751c() {}

// ADDRESS: FIRMWAREEXE 0x00277544
// SYMBOL: _ZSt22__uninitialized_move_aIPN5ffsdk8FileInfoES2_SaIS1_EET0_T_S5_S4_RT1_
static void _anchor_00277544() {}

// ADDRESS: FIRMWAREEXE 0x00277578
// SYMBOL: _ZSt13move_backwardIPN5ffsdk8FileInfoES2_ET0_T_S4_S3_
static void _anchor_00277578() {}

// ADDRESS: FIRMWAREEXE 0x002775a8
// SYMBOL: _ZSt4copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET0_T_SA_S9_
static void _anchor_002775a8() {}

// ADDRESS: FIRMWAREEXE 0x002775d8
// SYMBOL: _ZSt7advanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEjEvRT_T0_
static void _anchor_002775d8() {}

// ADDRESS: FIRMWAREEXE 0x002775fc
// SYMBOL: _ZSt22__uninitialized_copy_aIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES4_S3_ET0_T_SA_S9_RSaIT1_E
static void _anchor_002775fc() {}

// ADDRESS: FIRMWAREEXE 0x00277620
// SYMBOL: _ZSt14__partial_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
static void _anchor_00277620() {}

// ADDRESS: FIRMWAREEXE 0x0027764c
// SYMBOL: _ZSt27__unguarded_partition_pivotIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEET_SG_SG_T0_
static void _anchor_0027764c() {}

// ADDRESS: FIRMWAREEXE 0x00277720
// SYMBOL: _ZSt16__insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_00277720() {}

// ADDRESS: FIRMWAREEXE 0x00277814
// SYMBOL: _ZSt26__unguarded_insertion_sortIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_00277814() {}

// ADDRESS: FIRMWAREEXE 0x00277aa4
// SYMBOL: _ZSt10_ConstructISsIRSsEEvPT_DpOT0_
static void _anchor_00277aa4() {}

// ADDRESS: FIRMWAREEXE 0x00277ae4
// SYMBOL: _ZNKSt6vectorIN5ffsdk8FileInfoESaIS1_EE8max_sizeEv
static void _anchor_00277ae4() {}

// ADDRESS: FIRMWAREEXE 0x00277b30
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE8allocateERS2_j
static void _anchor_00277b30() {}

// ADDRESS: FIRMWAREEXE 0x00277b50
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPN5ffsdk8FileInfoESt13move_iteratorIS2_EET0_T_
static void _anchor_00277b50() {}

// ADDRESS: FIRMWAREEXE 0x00277b70
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPN5ffsdk8FileInfoEES3_S2_ET0_T_S6_S5_RSaIT1_E
static void _anchor_00277b70() {}

// ADDRESS: FIRMWAREEXE 0x00277b94
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE7destroyIS2_EEvPT_
static void _anchor_00277b94() {}

// ADDRESS: FIRMWAREEXE 0x00277bac
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEEC1Ev
static void _anchor_00277bac() {}

// ADDRESS: FIRMWAREEXE 0x00277bc0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE10deallocateEPS2_j
static void _anchor_00277bc0() {}

// ADDRESS: FIRMWAREEXE 0x00277bd8
// SYMBOL: _ZSt11__addressofIN5ffsdk8FileInfoEEPT_RS2_
static void _anchor_00277bd8() {}

// ADDRESS: FIRMWAREEXE 0x00277bec
// SYMBOL: _ZSt8_DestroyIN5ffsdk8FileInfoEEvPT_
static void _anchor_00277bec() {}

// ADDRESS: FIRMWAREEXE 0x00277c00
// SYMBOL: _ZSt19__iterator_categoryIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E17iterator_categoryERKSA_
static void _anchor_00277c00() {}

// ADDRESS: FIRMWAREEXE 0x00277c14
// SYMBOL: _ZSt10__distanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt15iterator_traitsIT_E15difference_typeESA_SA_St26random_access_iterator_tag
static void _anchor_00277c14() {}

// ADDRESS: FIRMWAREEXE 0x00277c3c
// SYMBOL: _ZSt18make_move_iteratorIPN5ffsdk8FileInfoEESt13move_iteratorIT_ES4_
static void _anchor_00277c3c() {}

// ADDRESS: FIRMWAREEXE 0x00277c5c
// SYMBOL: _ZSt12__miter_baseIPN5ffsdk8FileInfoEENSt11_Miter_baseIT_E13iterator_typeES4_
static void _anchor_00277c5c() {}

// ADDRESS: FIRMWAREEXE 0x00277c74
// SYMBOL: _ZSt23__copy_move_backward_a2ILb1EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
static void _anchor_00277c74() {}

// ADDRESS: FIRMWAREEXE 0x00277cac
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt11_Miter_baseIT_E13iterator_typeESA_
static void _anchor_00277cac() {}

// ADDRESS: FIRMWAREEXE 0x00277cc4
// SYMBOL: _ZSt14__copy_move_a2ILb0EN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET1_T0_SA_S9_
static void _anchor_00277cc4() {}

// ADDRESS: FIRMWAREEXE 0x00277d10
// SYMBOL: _ZSt9__advanceIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiEvRT_T0_St26random_access_iterator_tag
static void _anchor_00277d10() {}

// ADDRESS: FIRMWAREEXE 0x00277d2c
// SYMBOL: _ZSt18uninitialized_copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES4_ET0_T_SA_S9_
static void _anchor_00277d2c() {}

// ADDRESS: FIRMWAREEXE 0x00277d50
// SYMBOL: _ZSt13__heap_selectIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
static void _anchor_00277d50() {}

// ADDRESS: FIRMWAREEXE 0x00277db0
// SYMBOL: _ZSt11__sort_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_00277db0() {}

// ADDRESS: FIRMWAREEXE 0x00277dfc
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEmiEi
static void _anchor_00277dfc() {}

// ADDRESS: FIRMWAREEXE 0x00277e34
// SYMBOL: _ZSt22__move_median_to_firstIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_SG_T0_
static void _anchor_00277e34() {}

// ADDRESS: FIRMWAREEXE 0x00277edc
// SYMBOL: _ZSt21__unguarded_partitionIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEET_SG_SG_SG_T0_
static void _anchor_00277edc() {}

// ADDRESS: FIRMWAREEXE 0x00277f6c
// SYMBOL: _ZN9__gnu_cxxeqIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_00277f6c() {}

// ADDRESS: FIRMWAREEXE 0x00277f9c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEppEv
static void _anchor_00277f9c() {}

// ADDRESS: FIRMWAREEXE 0x00277fbc
// SYMBOL: _ZN9__gnu_cxx5__ops15_Iter_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEclINS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEESF_EEbT_T0_
static void _anchor_00277fbc() {}

// ADDRESS: FIRMWAREEXE 0x00277ff4
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEdeEv
static void _anchor_00277ff4() {}

// ADDRESS: FIRMWAREEXE 0x0027800c
// SYMBOL: _ZSt13move_backwardIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET0_T_SA_S9_
static void _anchor_0027800c() {}

// ADDRESS: FIRMWAREEXE 0x0027803c
// SYMBOL: _ZN9__gnu_cxx5__ops15__val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEENS0_14_Val_comp_iterIT_EENS0_15_Iter_comp_iterIS9_EE
static void _anchor_0027803c() {}

// ADDRESS: FIRMWAREEXE 0x0027805c
// SYMBOL: _ZSt25__unguarded_linear_insertIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops14_Val_comp_iterIPFbRKS3_SC_EEEEvT_T0_
static void _anchor_0027805c() {}

// ADDRESS: FIRMWAREEXE 0x00278204
// SYMBOL: _ZNSt16allocator_traitsISaIN5ffsdk8FileInfoEEE8max_sizeERKS2_
static void _anchor_00278204() {}

// ADDRESS: FIRMWAREEXE 0x0027821c
// SYMBOL: _ZNKSt12_Vector_baseIN5ffsdk8FileInfoESaIS1_EE19_M_get_Tp_allocatorEv
static void _anchor_0027821c() {}

// ADDRESS: FIRMWAREEXE 0x00278230
// SYMBOL: _ZN9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE8allocateEjPKv
static void _anchor_00278230() {}

// ADDRESS: FIRMWAREEXE 0x00278270
// SYMBOL: _ZNSt13move_iteratorIPN5ffsdk8FileInfoEEC1ES2_
static void _anchor_00278270() {}

// ADDRESS: FIRMWAREEXE 0x0027828c
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPN5ffsdk8FileInfoEES3_ET0_T_S6_S5_
static void _anchor_0027828c() {}

// ADDRESS: FIRMWAREEXE 0x002782b0
// SYMBOL: _ZNSt10_Iter_baseIPN5ffsdk8FileInfoELb0EE7_S_baseES2_
static void _anchor_002782b0() {}

// ADDRESS: FIRMWAREEXE 0x002782c4
// SYMBOL: _ZSt12__niter_baseIPN5ffsdk8FileInfoEENSt11_Niter_baseIT_E13iterator_typeES4_
static void _anchor_002782c4() {}

// ADDRESS: FIRMWAREEXE 0x002782dc
// SYMBOL: _ZSt22__copy_move_backward_aILb1EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
static void _anchor_002782dc() {}

// ADDRESS: FIRMWAREEXE 0x00278300
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEELb0EE7_S_baseES8_
static void _anchor_00278300() {}

// ADDRESS: FIRMWAREEXE 0x00278314
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEENSt11_Niter_baseIT_E13iterator_typeESA_
static void _anchor_00278314() {}

// ADDRESS: FIRMWAREEXE 0x0027832c
// SYMBOL: _ZSt13__copy_move_aILb0EPN5ffsdk8FileInfoES2_ET1_T0_S4_S3_
static void _anchor_0027832c() {}

// ADDRESS: FIRMWAREEXE 0x00278350
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEpLEi
static void _anchor_00278350() {}

// ADDRESS: FIRMWAREEXE 0x00278378
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS5_SaIS5_EEEES6_EET0_T_SC_SB_
static void _anchor_00278378() {}

// ADDRESS: FIRMWAREEXE 0x002783f4
// SYMBOL: _ZSt11__make_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_T0_
static void _anchor_002783f4() {}

// ADDRESS: FIRMWAREEXE 0x002784e8
// SYMBOL: _ZN9__gnu_cxxltIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEEbRKNS_17__normal_iteratorIT_T0_EESC_
static void _anchor_002784e8() {}

// ADDRESS: FIRMWAREEXE 0x00278518
// SYMBOL: _ZSt10__pop_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEENS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_SG_SG_T0_
static void _anchor_00278518() {}

// ADDRESS: FIRMWAREEXE 0x002785e0
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS2_SaIS2_EEEmmEv
static void _anchor_002785e0() {}

// ADDRESS: FIRMWAREEXE 0x00278600
// SYMBOL: _ZSt9iter_swapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_EvT_T0_
static void _anchor_00278600() {}

// ADDRESS: FIRMWAREEXE 0x0027862c
// SYMBOL: _ZSt23__copy_move_backward_a2ILb1EN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEES8_ET1_T0_SA_S9_
static void _anchor_0027862c() {}

// ADDRESS: FIRMWAREEXE 0x00278678
// SYMBOL: _ZN9__gnu_cxx5__ops14_Val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEC1ES7_
static void _anchor_00278678() {}

// ADDRESS: FIRMWAREEXE 0x00278694
// SYMBOL: _ZN9__gnu_cxx5__ops14_Val_comp_iterIPFbRKN5ffsdk8FileInfoES5_EEclIS3_NS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEEEEbRT_T0_
static void _anchor_00278694() {}

// ADDRESS: FIRMWAREEXE 0x002786c0
// SYMBOL: _ZNK9__gnu_cxx13new_allocatorIN5ffsdk8FileInfoEE8max_sizeEv
static void _anchor_002786c0() {}

// ADDRESS: FIRMWAREEXE 0x002786dc
// SYMBOL: _ZNSt20__uninitialized_copyILb0EE13__uninit_copyISt13move_iteratorIPN5ffsdk8FileInfoEES5_EET0_T_S8_S7_
static void _anchor_002786dc() {}

// ADDRESS: FIRMWAREEXE 0x00278758
// SYMBOL: _ZNSt20__copy_move_backwardILb1ELb0ESt26random_access_iterator_tagE13__copy_move_bIPN5ffsdk8FileInfoES5_EET0_T_S7_S6_
static void _anchor_00278758() {}

// ADDRESS: FIRMWAREEXE 0x002787b0
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEELb1EE7_S_baseES8_
static void _anchor_002787b0() {}

// ADDRESS: FIRMWAREEXE 0x0027881c
// SYMBOL: _ZNSt11__copy_moveILb0ELb0ESt26random_access_iterator_tagE8__copy_mIPN5ffsdk8FileInfoES5_EET0_T_S7_S6_
static void _anchor_0027881c() {}

// ADDRESS: FIRMWAREEXE 0x0027886c
// SYMBOL: _ZSt7forwardIRN5ffsdk8FileInfoEEOT_RNSt16remove_referenceIS3_E4typeE
static void _anchor_0027886c() {}

// ADDRESS: FIRMWAREEXE 0x002788e0
// SYMBOL: _ZSt10_ConstructIN5ffsdk8FileInfoEIRS1_EEvPT_DpOT0_
static void _anchor_002788e0() {}

// ADDRESS: FIRMWAREEXE 0x00278920
// SYMBOL: _ZSt13__adjust_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiS3_NS0_5__ops15_Iter_comp_iterIPFbRKS3_SC_EEEEvT_T0_SH_T1_T2_
static void _anchor_00278920() {}

// ADDRESS: FIRMWAREEXE 0x00278a98
// SYMBOL: _ZSt4swapIN5ffsdk8FileInfoEEvRT_S3_
static void _anchor_00278a98() {}

// ADDRESS: FIRMWAREEXE 0x00278afc
// SYMBOL: _ZStneIPN5ffsdk8FileInfoEEbRKSt13move_iteratorIT_ES7_
static void _anchor_00278afc() {}

// ADDRESS: FIRMWAREEXE 0x00278b20
// SYMBOL: _ZNSt13move_iteratorIPN5ffsdk8FileInfoEEppEv
static void _anchor_00278b20() {}

// ADDRESS: FIRMWAREEXE 0x00278b40
// SYMBOL: _ZNKSt13move_iteratorIPN5ffsdk8FileInfoEEdeEv
static void _anchor_00278b40() {}

// ADDRESS: FIRMWAREEXE 0x00278b5c
// SYMBOL: _ZSt10_ConstructIN5ffsdk8FileInfoEIS1_EEvPT_DpOT0_
static void _anchor_00278b5c() {}

// ADDRESS: FIRMWAREEXE 0x00278b8c
// SYMBOL: _ZN9__gnu_cxx5__ops15__iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEENS0_14_Iter_comp_valIT_EENS0_15_Iter_comp_iterIS9_EE
static void _anchor_00278b8c() {}

// ADDRESS: FIRMWAREEXE 0x00278bac
// SYMBOL: _ZSt11__push_heapIN9__gnu_cxx17__normal_iteratorIPN5ffsdk8FileInfoESt6vectorIS3_SaIS3_EEEEiS3_NS0_5__ops14_Iter_comp_valIPFbRKS3_SC_EEEEvT_T0_SH_T1_T2_
static void _anchor_00278bac() {}

// ADDRESS: FIRMWAREEXE 0x00278c84
// SYMBOL: _ZSteqIPN5ffsdk8FileInfoEEbRKSt13move_iteratorIT_ES7_
static void _anchor_00278c84() {}

// ADDRESS: FIRMWAREEXE 0x00278cb0
// SYMBOL: _ZN9__gnu_cxx5__ops14_Iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEC1ES7_
static void _anchor_00278cb0() {}

// ADDRESS: FIRMWAREEXE 0x00278ccc
// SYMBOL: _ZN9__gnu_cxx5__ops14_Iter_comp_valIPFbRKN5ffsdk8FileInfoES5_EEclINS_17__normal_iteratorIPS3_St6vectorIS3_SaIS3_EEEES3_EEbT_RT0_
static void _anchor_00278ccc() {}

// ADDRESS: FIRMWAREEXE 0x00278cf8
// SYMBOL: _ZNKSt13move_iteratorIPN5ffsdk8FileInfoEE4baseEv
static void _anchor_00278cf8() {}

// ADDRESS: FIRMWAREEXE 0x0027bac4
// SYMBOL: _ZSt9transformIN9__gnu_cxx17__normal_iteratorIPKcSsEENS1_IPcSsEEPFiiEET0_T_SA_S9_T1_
static void _anchor_0027bac4() {}
