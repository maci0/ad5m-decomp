#include <pthread.h>
#include <vector>

// Wave 16 (ffsdk-stl-w16): naturally trigger GCC 4.9.4 (-O0 -std=gnu++11)
// to emit std::vector<unsigned long> (std::vector<pthread_t>) symbols
// from 0x279f18..0x27aa98.

namespace {

static void _ffsdk_vec_ul_instantiate()
{
    std::vector<pthread_t> v;
    pthread_t tid = 0;
    v.push_back(tid);
    (void)v.size();
    (void)v[0];
    for (std::vector<pthread_t>::iterator it = v.begin(); it != v.end(); ++it) {
        if (*it == tid) {
            v.erase(it);
            break;
        }
    }
    v.clear();
}

static void (*_keep_ffsdk_vec_ul_instantiate)() __attribute__((used)) = &_ffsdk_vec_ul_instantiate;

} // namespace

// Verified Wave 16 STL template anchors (-O0 -std=gnu++11, linaro-arm-4.9.4-g++)

// ADDRESS: FIRMWAREEXE 0x00279f18
// SYMBOL: _ZNSt6vectorImSaImEEC1Ev
static void _anchor_00279f18() {}

// ADDRESS: FIRMWAREEXE 0x00279f34
// SYMBOL: _ZNSt6vectorImSaImEED1Ev
static void _anchor_00279f34() {}

// ADDRESS: FIRMWAREEXE 0x00279f6c
// SYMBOL: _ZNKSt6vectorImSaImEE4sizeEv
static void _anchor_00279f6c() {}

// ADDRESS: FIRMWAREEXE 0x00279f8c
// SYMBOL: _ZNSt6vectorImSaImEEixEj
static void _anchor_00279f8c() {}

// ADDRESS: FIRMWAREEXE 0x00279fac
// SYMBOL: _ZNSt6vectorImSaImEE5clearEv
static void _anchor_00279fac() {}

// ADDRESS: FIRMWAREEXE 0x00279ff0
// SYMBOL: _ZNSt6vectorImSaImEE5beginEv
static void _anchor_00279ff0() {}

// ADDRESS: FIRMWAREEXE 0x0027a010
// SYMBOL: _ZNSt6vectorImSaImEE3endEv
static void _anchor_0027a010() {}

// ADDRESS: FIRMWAREEXE 0x0027a034
// SYMBOL: _ZN9__gnu_cxxneIPmSt6vectorImSaImEEEEbRKNS_17__normal_iteratorIT_T0_EESA_
static void _anchor_0027a034() {}

// ADDRESS: FIRMWAREEXE 0x0027a064
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEdeEv
static void _anchor_0027a064() {}

// ADDRESS: FIRMWAREEXE 0x0027a07c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEppEv
static void _anchor_0027a07c() {}

// ADDRESS: FIRMWAREEXE 0x0027a09c
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEEC1IPmEERKNS0_IT_NS_11__enable_ifIXsrSt10__are_sameIS9_S8_E7__valueES5_E6__typeEEE
static void _anchor_0027a09c() {}

// ADDRESS: FIRMWAREEXE 0x0027a0c0
// SYMBOL: _ZNSt6vectorImSaImEE5eraseEN9__gnu_cxx17__normal_iteratorIPKmS1_EE
static void _anchor_0027a0c0() {}

// ADDRESS: FIRMWAREEXE 0x0027a110
// SYMBOL: _ZNSt6vectorImSaImEE9push_backERKm
static void _anchor_0027a110() {}

// ADDRESS: FIRMWAREEXE 0x0027a168
// SYMBOL: _ZNSt12_Vector_baseImSaImEE12_Vector_implD1Ev
static void _anchor_0027a168() {}

// ADDRESS: FIRMWAREEXE 0x0027a180
// SYMBOL: _ZNSt12_Vector_baseImSaImEEC1Ev
static void _anchor_0027a180() {}

// ADDRESS: FIRMWAREEXE 0x0027a19c
// SYMBOL: _ZNSt12_Vector_baseImSaImEED1Ev
static void _anchor_0027a19c() {}

// ADDRESS: FIRMWAREEXE 0x0027a1d0
// SYMBOL: _ZNSt12_Vector_baseImSaImEE19_M_get_Tp_allocatorEv
static void _anchor_0027a1d0() {}

// ADDRESS: FIRMWAREEXE 0x0027a1e4
// SYMBOL: _ZSt8_DestroyIPmmEvT_S1_RSaIT0_E
static void _anchor_0027a1e4() {}

// ADDRESS: FIRMWAREEXE 0x0027a200
// SYMBOL: _ZNSt6vectorImSaImEE15_M_erase_at_endEPm
static void _anchor_0027a200() {}

// ADDRESS: FIRMWAREEXE 0x0027a230
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEC1ERKS1_
static void _anchor_0027a230() {}

// ADDRESS: FIRMWAREEXE 0x0027a250
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEE4baseEv
static void _anchor_0027a250() {}

// ADDRESS: FIRMWAREEXE 0x0027a264
// SYMBOL: _ZNKSt6vectorImSaImEE6cbeginEv
static void _anchor_0027a264() {}

// ADDRESS: FIRMWAREEXE 0x0027a28c
// SYMBOL: _ZN9__gnu_cxxmiIPKmSt6vectorImSaImEEEENS_17__normal_iteratorIT_T0_E15difference_typeERKS9_SC_
static void _anchor_0027a28c() {}

// ADDRESS: FIRMWAREEXE 0x0027a2b8
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEplEi
static void _anchor_0027a2b8() {}

// ADDRESS: FIRMWAREEXE 0x0027a2e8
// SYMBOL: _ZNSt6vectorImSaImEE8_M_eraseEN9__gnu_cxx17__normal_iteratorIPmS1_EE
static void _anchor_0027a2e8() {}

// ADDRESS: FIRMWAREEXE 0x0027a360
// SYMBOL: _ZSt7forwardIRKmEOT_RNSt16remove_referenceIS2_E4typeE
static void _anchor_0027a360() {}

// ADDRESS: FIRMWAREEXE 0x0027a374
// SYMBOL: _ZNSt16allocator_traitsISaImEE9constructImIRKmEEEvRS0_PT_DpOT0_
static void _anchor_0027a374() {}

// ADDRESS: FIRMWAREEXE 0x0027a398
// SYMBOL: _ZNSt6vectorImSaImEE19_M_emplace_back_auxIIRKmEEEvDpOT_
static void _anchor_0027a398() {}

// ADDRESS: FIRMWAREEXE 0x0027a4d4
// SYMBOL: _ZNSt12_Vector_baseImSaImEE12_Vector_implC1Ev
static void _anchor_0027a4d4() {}

// ADDRESS: FIRMWAREEXE 0x0027a518
// SYMBOL: _ZNSt12_Vector_baseImSaImEE13_M_deallocateEPmj
static void _anchor_0027a518() {}

// ADDRESS: FIRMWAREEXE 0x0027a53c
// SYMBOL: _ZSt8_DestroyIPmEvT_S1_
static void _anchor_0027a53c() {}

// ADDRESS: FIRMWAREEXE 0x0027a554
// SYMBOL: _ZN9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEEC1ERKS2_
static void _anchor_0027a554() {}

// ADDRESS: FIRMWAREEXE 0x0027a574
// SYMBOL: _ZNK9__gnu_cxx17__normal_iteratorIPKmSt6vectorImSaImEEE4baseEv
static void _anchor_0027a574() {}

// ADDRESS: FIRMWAREEXE 0x0027a588
// SYMBOL: _ZSt4moveIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEES6_ET0_T_S8_S7_
static void _anchor_0027a588() {}

// ADDRESS: FIRMWAREEXE 0x0027a5b8
// SYMBOL: _ZNSt16allocator_traitsISaImEE7destroyImEEvRS0_PT_
static void _anchor_0027a5b8() {}

// ADDRESS: FIRMWAREEXE 0x0027a5d0
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE9constructImIRKmEEEvPT_DpOT0_
static void _anchor_0027a5d0() {}

// ADDRESS: FIRMWAREEXE 0x0027a600
// SYMBOL: _ZNKSt6vectorImSaImEE12_M_check_lenEjPKc
static void _anchor_0027a600() {}

// ADDRESS: FIRMWAREEXE 0x0027a690
// SYMBOL: _ZNSt12_Vector_baseImSaImEE11_M_allocateEj
static void _anchor_0027a690() {}

// ADDRESS: FIRMWAREEXE 0x0027a6b8
// SYMBOL: _ZSt34__uninitialized_move_if_noexcept_aIPmS0_SaImEET0_T_S3_S2_RT1_
static void _anchor_0027a6b8() {}

// ADDRESS: FIRMWAREEXE 0x0027a718
// SYMBOL: _ZNSt16allocator_traitsISaImEE10deallocateERS0_Pmj
static void _anchor_0027a718() {}

// ADDRESS: FIRMWAREEXE 0x0027a734
// SYMBOL: _ZNSt12_Destroy_auxILb1EE9__destroyIPmEEvT_S3_
static void _anchor_0027a734() {}

// ADDRESS: FIRMWAREEXE 0x0027a748
// SYMBOL: _ZSt12__miter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEEENSt11_Miter_baseIT_E13iterator_typeES8_
static void _anchor_0027a748() {}

// ADDRESS: FIRMWAREEXE 0x0027a760
// SYMBOL: _ZSt14__copy_move_a2ILb1EN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEES6_ET1_T0_S8_S7_
static void _anchor_0027a760() {}

// ADDRESS: FIRMWAREEXE 0x0027a7ac
// SYMBOL: _ZN9__gnu_cxx13new_allocatorImE7destroyImEEvPT_
static void _anchor_0027a7ac() {}

// ADDRESS: FIRMWAREEXE 0x0027a7c0
// SYMBOL: _ZNKSt6vectorImSaImEE8max_sizeEv
static void _anchor_0027a7c0() {}

// ADDRESS: FIRMWAREEXE 0x0027a7e4
// SYMBOL: _ZNSt16allocator_traitsISaImEE8allocateERS0_j
static void _anchor_0027a7e4() {}

// ADDRESS: FIRMWAREEXE 0x0027a804
// SYMBOL: _ZSt32__make_move_if_noexcept_iteratorIPmSt13move_iteratorIS0_EET0_T_
static void _anchor_0027a804() {}

// ADDRESS: FIRMWAREEXE 0x0027a824
// SYMBOL: _ZSt22__uninitialized_copy_aISt13move_iteratorIPmES1_mET0_T_S4_S3_RSaIT1_E
static void _anchor_0027a824() {}

// ADDRESS: FIRMWAREEXE 0x0027a874
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEELb0EE7_S_baseES6_
static void _anchor_0027a874() {}

// ADDRESS: FIRMWAREEXE 0x0027a888
// SYMBOL: _ZSt12__niter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEEENSt11_Niter_baseIT_E13iterator_typeES8_
static void _anchor_0027a888() {}

// ADDRESS: FIRMWAREEXE 0x0027a8a0
// SYMBOL: _ZSt13__copy_move_aILb1EPmS0_ET1_T0_S2_S1_
static void _anchor_0027a8a0() {}

// ADDRESS: FIRMWAREEXE 0x0027a8c4
// SYMBOL: _ZNSt16allocator_traitsISaImEE8max_sizeERKS0_
static void _anchor_0027a8c4() {}

// ADDRESS: FIRMWAREEXE 0x0027a8dc
// SYMBOL: _ZNKSt12_Vector_baseImSaImEE19_M_get_Tp_allocatorEv
static void _anchor_0027a8dc() {}

// ADDRESS: FIRMWAREEXE 0x0027a92c
// SYMBOL: _ZNSt13move_iteratorIPmEC1ES0_
static void _anchor_0027a92c() {}

// ADDRESS: FIRMWAREEXE 0x0027a948
// SYMBOL: _ZSt18uninitialized_copyISt13move_iteratorIPmES1_ET0_T_S4_S3_
static void _anchor_0027a948() {}

// ADDRESS: FIRMWAREEXE 0x0027a96c
// SYMBOL: _ZNSt10_Iter_baseIN9__gnu_cxx17__normal_iteratorIPmSt6vectorImSaImEEEELb1EE7_S_baseES6_
static void _anchor_0027a96c() {}

// ADDRESS: FIRMWAREEXE 0x0027a988
// SYMBOL: _ZNSt11__copy_moveILb1ELb1ESt26random_access_iterator_tagE8__copy_mImEEPT_PKS3_S6_S4_
static void _anchor_0027a988() {}

// ADDRESS: FIRMWAREEXE 0x0027a9dc
// SYMBOL: _ZNSt20__uninitialized_copyILb1EE13__uninit_copyISt13move_iteratorIPmES3_EET0_T_S6_S5_
static void _anchor_0027a9dc() {}

// ADDRESS: FIRMWAREEXE 0x0027a9fc
// SYMBOL: _ZSt4copyISt13move_iteratorIPmES1_ET0_T_S4_S3_
static void _anchor_0027a9fc() {}

// ADDRESS: FIRMWAREEXE 0x0027aa2c
// SYMBOL: _ZSt12__miter_baseISt13move_iteratorIPmEENSt11_Miter_baseIT_E13iterator_typeES4_
static void _anchor_0027aa2c() {}

// ADDRESS: FIRMWAREEXE 0x0027aa44
// SYMBOL: _ZSt14__copy_move_a2ILb1EPmS0_ET1_T0_S2_S1_
static void _anchor_0027aa44() {}

// ADDRESS: FIRMWAREEXE 0x0027aa7c
// SYMBOL: _ZNSt10_Iter_baseISt13move_iteratorIPmELb1EE7_S_baseES2_
static void _anchor_0027aa7c() {}

// ADDRESS: FIRMWAREEXE 0x0027aa98
// SYMBOL: _ZNKSt13move_iteratorIPmE4baseEv
static void _anchor_0027aa98() {}
