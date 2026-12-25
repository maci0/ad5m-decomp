#include <stdint.h>
#include <fstream>
#include <functional>
#include <iostream>
#include <list>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include <QString>
#include <QObject>

extern "C" void MQTTProperties_free(void *props);

struct MQTTProperties {
    int count;
    int max_count;
    int length;
    void *array;
};

namespace mqtt {
class message {
public:
    uint8_t pad00[0x30];
    std::shared_ptr<const std::string> payload_; // +0x30 (_M_pi @ +0x34 -> +0x40 in _Sp_counted)
    std::shared_ptr<const std::string> topic_;   // +0x38 (_M_pi @ +0x3c -> +0x48 in _Sp_counted)
    MQTTProperties props_;                       // +0x40 (-> +0x4c in _Sp_counted)

    ~message() {
        MQTTProperties_free(&props_);
    }
};
} // namespace mqtt

namespace ssio {
class message {
public:
    enum flag {
        flag_integer,
        flag_double,
        flag_string = 2,
        flag_binary,
        flag_array,
        flag_object,
        flag_boolean,
        flag_null
    };
    typedef std::shared_ptr<message> ptr;
    typedef std::vector<ptr> list;
    flag _flag;
    message(flag f) : _flag(f) {}
    virtual ~message() {}
};

class int_message : public message {
public:
    int64_t _v;
    int_message(int64_t v) : message(flag_integer), _v(v) {}
    __attribute__((noinline)) virtual ~int_message();
};

class double_message : public message {
public:
    double _v;
    double_message(double v) : message(flag_double), _v(v) {}
    __attribute__((noinline)) virtual ~double_message();
};

class string_message : public message {
public:
    std::string _v;
    string_message(const std::string &v) : message(flag_string), _v(v) {}
    __attribute__((noinline)) virtual ~string_message();
};
} // namespace ssio

class FanRunInfo {
public:
    ~FanRunInfo();
};

class CameraFacade : public QObject {
public:
    virtual ~CameraFacade();
};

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
enum FileType { FILE_TYPE_0 = 0 };
struct FileInfo {
    FileType type;
    unsigned int size;
    long mtime;
    std::string name;
    std::string user;
};
} // namespace ffsdk

namespace WIFINAMESPACE {
struct wifi_ap_t {
    std::string ssid;
    int signalStrength;
    int frequency;
    std::string bssid;
    std::string auth;
};

struct compare_dbm {
    bool operator()(const wifi_ap_t &a, const wifi_ap_t &b) const {
        return a.frequency > b.frequency;
    }
};
} // namespace WIFINAMESPACE

// --- std::unique_ptr & std::default_delete ---

template std::unique_ptr<CameraFacade>::~unique_ptr();
// ADDRESS: FIRMWAREEXE 0x0005dbd4
// SYMBOL: _ZNSt10unique_ptrI12CameraFacadeSt14default_deleteIS0_EED1Ev
static void _anchor_0005dbd4() {}

template std::unique_ptr<FanRunInfo>::~unique_ptr();
// ADDRESS: FIRMWAREEXE 0x0005dc9c
// SYMBOL: _ZNSt10unique_ptrI10FanRunInfoSt14default_deleteIS0_EED1Ev
static void _anchor_0005dc9c() {}

template void std::default_delete<FanRunInfo>::operator()(FanRunInfo *) const;
// UNPROMOTED: FIRMWAREEXE 0x000448f8
// UNPROMOTED_SYMBOL: _ZNKSt14default_deleteI10FanRunInfoEclEPS0_.isra.51
static void _anchor_000448f8() {}

// --- std::_Sp_counted_ptr_inplace<mqtt::message> ---

template class std::_Sp_counted_ptr_inplace<mqtt::message, std::allocator<mqtt::message>, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x00043064
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceIN4mqtt7messageESaIS1_ELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
static void _anchor_00043064() {}

// ADDRESS: FIRMWAREEXE 0x00043164
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceIN4mqtt7messageESaIS1_ELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_00043164() {}

// --- std::_Sp_counted_ptr_inplace<std::string> ---

template class std::_Sp_counted_ptr_inplace<std::string, std::allocator<std::string>, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x00043080
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISsSaISsELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
static void _anchor_00043080() {}

// ADDRESS: FIRMWAREEXE 0x0004309c
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISsSaISsELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_0004309c() {}

// --- std::_Sp_counted_ptr_inplace<std::basic_fstream<char>> ---

template class std::_Sp_counted_ptr_inplace<std::fstream, std::allocator<std::fstream>, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x001d0798
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISt13basic_fstreamIcSt11char_traitsIcEESaIS3_ELN9__gnu_cxx12_Lock_policyE2EED1Ev
static void _anchor_001d0798() {}

// ADDRESS: FIRMWAREEXE 0x001d079c
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISt13basic_fstreamIcSt11char_traitsIcEESaIS3_ELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_001d079c() {}

// ADDRESS: FIRMWAREEXE 0x001d07a4
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISt13basic_fstreamIcSt11char_traitsIcEESaIS3_ELN9__gnu_cxx12_Lock_policyE2EED0Ev
static void _anchor_001d07a4() {}

// ADDRESS: FIRMWAREEXE 0x001d07b0
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISt13basic_fstreamIcSt11char_traitsIcEESaIS3_ELN9__gnu_cxx12_Lock_policyE2EE10_M_destroyEv
static void _anchor_001d07b0() {}

// ADDRESS: FIRMWAREEXE 0x001d07b4
// SYMBOL: _ZNSt23_Sp_counted_ptr_inplaceISt13basic_fstreamIcSt11char_traitsIcEESaIS3_ELN9__gnu_cxx12_Lock_policyE2EE14_M_get_deleterERKSt9type_info
static void _anchor_001d07b4() {}

// --- std::_Sp_counted_ptr<ssio::*_message*> ---

template class std::_Sp_counted_ptr<ssio::string_message *, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x0016afc4
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14string_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_0016afc4() {}

template class std::_Sp_counted_ptr<ssio::double_message *, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x0016afd4
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio14double_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_0016afd4() {}

template class std::_Sp_counted_ptr<ssio::int_message *, (__gnu_cxx::_Lock_policy)2>;
// ADDRESS: FIRMWAREEXE 0x0016afe4
// SYMBOL: _ZNSt15_Sp_counted_ptrIPN4ssio11int_messageELN9__gnu_cxx12_Lock_policyE2EE10_M_disposeEv
static void _anchor_0016afe4() {}

// --- std::vector ---

template std::vector<std::string>::~vector();
// ADDRESS: FIRMWAREEXE 0x000608f4
// SYMBOL: _ZNSt6vectorISsSaISsEED1Ev
static void _anchor_000608f4() {}

template void std::vector<std::string>::_M_emplace_back_aux<const std::string &>(const std::string &);
// UNPROMOTED: FIRMWAREEXE 0x00150440
// UNPROMOTED_SYMBOL: _ZNSt6vectorISsSaISsEE19_M_emplace_back_auxIIRKSsEEEvDpOT_
static void _anchor_00150440() {}

template std::vector<ffsdk::FileInfo>::~vector();
// ADDRESS: FIRMWAREEXE 0x000609f8
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EED1Ev
static void _anchor_000609f8() {}

template std::vector<GcodeFileInfo>::~vector();
// ADDRESS: FIRMWAREEXE 0x000b18f8
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EED1Ev
static void _anchor_000b18f8() {}

template std::vector<std::shared_ptr<ssio::message> >::~vector();
// ADDRESS: FIRMWAREEXE 0x0016b534
// SYMBOL: _ZNSt6vectorISt10shared_ptrIN4ssio7messageEESaIS3_EED1Ev
static void _anchor_0016b534() {}

// --- std::shared_ptr<std::iostream>::operator=<std::stringstream> ---

template std::shared_ptr<std::iostream> &std::shared_ptr<std::iostream>::operator=<std::stringstream>(std::shared_ptr<std::stringstream> &&);
// UNPROMOTED: FIRMWAREEXE 0x002dcc94
// UNPROMOTED_SYMBOL: _ZNSt10shared_ptrISdEaSISt18basic_stringstreamIcSt11char_traitsIcESaIcEEEERS0_OS_IT_E
static void _anchor_002dcc94() {}

template std::__shared_ptr<std::iostream, (__gnu_cxx::_Lock_policy)2> &std::__shared_ptr<std::iostream, (__gnu_cxx::_Lock_policy)2>::operator=<std::stringstream>(std::__shared_ptr<std::stringstream, (__gnu_cxx::_Lock_policy)2> &&);
// UNPROMOTED: FIRMWAREEXE 0x002dcd34
// UNPROMOTED_SYMBOL: _ZNSt12__shared_ptrISdLN9__gnu_cxx12_Lock_policyE2EEaSISt18basic_stringstreamIcSt11char_traitsIcESaIcEEEERS2_OS_IT_LS1_2EE
static void _anchor_002dcd34() {}

// --- std::_Rb_tree ---

template void std::_Rb_tree<signed char, std::pair<const signed char, char>, std::_Select1st<std::pair<const signed char, char> >, std::less<signed char>, std::allocator<std::pair<const signed char, char> > >::_M_erase(std::_Rb_tree_node<std::pair<const signed char, char> > *);
// ADDRESS: FIRMWAREEXE 0x00189560
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE8_M_eraseEPSt13_Rb_tree_nodeIS2_E
static void _anchor_00189560() {}

template std::pair<std::_Rb_tree_node_base *, std::_Rb_tree_node_base *> std::_Rb_tree<signed char, std::pair<const signed char, char>, std::_Select1st<std::pair<const signed char, char> >, std::less<signed char>, std::allocator<std::pair<const signed char, char> > >::_M_get_insert_unique_pos(const signed char &);
// ADDRESS: FIRMWAREEXE 0x00189580
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE24_M_get_insert_unique_posERS1_
static void _anchor_00189580() {}

template void std::_Rb_tree<std::string, std::string, std::_Identity<std::string>, std::less<std::string>, std::allocator<std::string> >::_M_erase(std::_Rb_tree_node<std::string> *);
// ADDRESS: FIRMWAREEXE 0x001de664
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE8_M_eraseEPSt13_Rb_tree_nodeISsE
static void _anchor_001de664() {}

template std::_Rb_tree_const_iterator<std::string> std::_Rb_tree<std::string, std::string, std::_Identity<std::string>, std::less<std::string>, std::allocator<std::string> >::find(const std::string &) const;
// ADDRESS: FIRMWAREEXE 0x001de6ec
// SYMBOL: _ZNKSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE4findERKSs
static void _anchor_001de6ec() {}

template std::pair<std::_Rb_tree_iterator<std::string>, bool> std::_Rb_tree<std::string, std::string, std::_Identity<std::string>, std::less<std::string>, std::allocator<std::string> >::_M_insert_unique<const std::string &>(const std::string &);
// ADDRESS: FIRMWAREEXE 0x001de754
// SYMBOL: _ZNSt8_Rb_treeISsSsSt9_IdentityISsESt4lessISsESaISsEE16_M_insert_uniqueIRKSsEESt4pairISt17_Rb_tree_iteratorISsEbEOT_
static void _anchor_001de754() {}

typedef std::pair<const std::string, std::shared_ptr<ssio::message> > SsioPair;
template void std::_Rb_tree<std::string, SsioPair, std::_Select1st<SsioPair>, std::less<std::string>, std::allocator<SsioPair> >::_M_erase(std::_Rb_tree_node<SsioPair> *);
// UNPROMOTED: FIRMWAREEXE 0x0016b66c
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE8_M_eraseEPSt13_Rb_tree_nodeIS6_E
static void _anchor_0016b66c() {}

template std::_Rb_tree_iterator<SsioPair> std::_Rb_tree<std::string, SsioPair, std::_Select1st<SsioPair>, std::less<std::string>, std::allocator<SsioPair> >::find(const std::string &);
// ADDRESS: FIRMWAREEXE 0x0016b900
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE4findERS1_
static void _anchor_0016b900() {}

template std::pair<std::_Rb_tree_node_base *, std::_Rb_tree_node_base *> std::_Rb_tree<std::string, SsioPair, std::_Select1st<SsioPair>, std::less<std::string>, std::allocator<SsioPair> >::_M_get_insert_unique_pos(const std::string &);
// ADDRESS: FIRMWAREEXE 0x0016b968
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE24_M_get_insert_unique_posERS1_
static void _anchor_0016b968() {}

// --- std::_List_base / std::list ---

template void std::_List_base<WIFINAMESPACE::wifi_ap_t, std::allocator<WIFINAMESPACE::wifi_ap_t> >::_M_clear();
// ADDRESS: FIRMWAREEXE 0x000db9c8
// SYMBOL: _ZNSt10_List_baseIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE8_M_clearEv
static void _anchor_000db9c8() {}

template void std::list<WIFINAMESPACE::wifi_ap_t>::merge<WIFINAMESPACE::compare_dbm>(std::list<WIFINAMESPACE::wifi_ap_t> &&, WIFINAMESPACE::compare_dbm);
// ADDRESS: FIRMWAREEXE 0x000dc114
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE5mergeINS0_11compare_dbmEEEvOS3_T_
static void _anchor_000dc114() {}

template void std::list<WIFINAMESPACE::wifi_ap_t>::sort<WIFINAMESPACE::compare_dbm>(WIFINAMESPACE::compare_dbm);
// ADDRESS: FIRMWAREEXE 0x000dc160
// SYMBOL: _ZNSt4listIN13WIFINAMESPACE9wifi_ap_tESaIS1_EE4sortINS0_11compare_dbmEEEvT_
static void _anchor_000dc160() {}

template void std::_List_base<ffsdk::FileInfo, std::allocator<ffsdk::FileInfo> >::_M_clear();
// ADDRESS: FIRMWAREEXE 0x000746d8
// SYMBOL: _ZNSt10_List_baseIN5ffsdk8FileInfoESaIS1_EE8_M_clearEv
static void _anchor_000746d8() {}

// --- std::_Function_base / std::_Function_handler ---

typedef void (*VoidIntIntFn)(int, int);
typedef std::_Bind<VoidIntIntFn(std::_Placeholder<1>, std::_Placeholder<2>)> BindIntInt;

template void std::_Function_handler<void(int, int), BindIntInt>::_M_invoke(const std::_Any_data &, int, int);
// UNPROMOTED: FIRMWAREEXE 0x000725ec
// UNPROMOTED_SYMBOL: _ZNSt17_Function_handlerIFviiESt5_BindIFPS0_St12_PlaceholderILi1EES3_ILi2EEEEE9_M_invokeERKSt9_Any_dataii
static void _anchor_000725ec() {}

template bool std::_Function_base::_Base_manager<BindIntInt>::_M_manager(std::_Any_data &, const std::_Any_data &, std::_Manager_operation);
// UNPROMOTED: FIRMWAREEXE 0x000725f8
// UNPROMOTED_SYMBOL: _ZNSt14_Function_base13_Base_managerISt5_BindIFPFviiESt12_PlaceholderILi1EES4_ILi2EEEEE10_M_managerERSt9_Any_dataRKSA_St18_Manager_operation
static void _anchor_000725f8() {}

typedef void (*CbFn4)(unsigned int, long long, long long, void *);
template bool std::_Function_base::_Base_manager<CbFn4>::_M_manager(std::_Any_data &, const std::_Any_data &, std::_Manager_operation);
// UNPROMOTED: FIRMWAREEXE 0x001d076c
// UNPROMOTED_SYMBOL: _ZNSt14_Function_base13_Base_managerIPFvjxxPvEE10_M_managerERSt9_Any_dataRKS5_St18_Manager_operation
static void _anchor_001d076c() {}

// --- Additional Wave 17 STL instantiations (Batch 2) ---

#include <deque>
#include <tuple>

namespace Json {
class Reader {
public:
    struct ErrorInfo {
        uint32_t data[4];
    };
};
} // namespace Json

namespace ffupserver {
struct PkgVersionInfo {
    uint32_t data[7];
};
} // namespace ffupserver

struct Vec2d {
    double x;
    double y;
};

// _Deque_base<Json::Reader::ErrorInfo>::~_Deque_base
template std::_Deque_base<Json::Reader::ErrorInfo, std::allocator<Json::Reader::ErrorInfo> >::~_Deque_base();
// ADDRESS: FIRMWAREEXE 0x000445f0
// SYMBOL: _ZNSt11_Deque_baseIN4Json6Reader9ErrorInfoESaIS2_EED1Ev
static void _anchor_000445f0() {}

// vector<ffupserver::PkgVersionInfo>::_M_emplace_back_aux
template void std::vector<ffupserver::PkgVersionInfo>::_M_emplace_back_aux<const ffupserver::PkgVersionInfo &>(const ffupserver::PkgVersionInfo &);
// ADDRESS: FIRMWAREEXE 0x0015b644
// SYMBOL: _ZNSt6vectorIN10ffupserver14PkgVersionInfoESaIS1_EE19_M_emplace_back_auxIIRKS1_EEEvDpOT_
static void _anchor_0015b644() {}

// vector<Vec2d>::_M_emplace_back_aux
template void std::vector<Vec2d>::_M_emplace_back_aux<Vec2d>(Vec2d &&);
// UNPROMOTED: FIRMWAREEXE 0x00247714
// UNPROMOTED_SYMBOL: _ZNSt6vectorI5Vec2dSaIS0_EE19_M_emplace_back_auxIIS0_EEEvDpOT_
static void _anchor_00247714() {}

// vector<shared_ptr<ssio::message>>::_M_emplace_back_aux
template void std::vector<std::shared_ptr<ssio::message> >::_M_emplace_back_aux<const std::shared_ptr<ssio::message> &>(const std::shared_ptr<ssio::message> &);
// ADDRESS: FIRMWAREEXE 0x0016b774
// SYMBOL: _ZNSt6vectorISt10shared_ptrIN4ssio7messageEESaIS3_EE19_M_emplace_back_auxIIRKS3_EEEvDpOT_
static void _anchor_0016b774() {}

// map<string, shared_ptr<ssio::message>>::operator[](string&&)
template std::shared_ptr<ssio::message> &std::map<std::string, std::shared_ptr<ssio::message> >::operator[](std::string &&);
// UNPROMOTED: FIRMWAREEXE 0x0016bbf4
// UNPROMOTED_SYMBOL: _ZNSt3mapISsSt10shared_ptrIN4ssio7messageEESt4lessISsESaISt4pairIKSsS3_EEEixEOSs
static void _anchor_0016bbf4() {}

// _Rb_tree<string, pair<const string, shared_ptr<ssio::message>>>::_M_insert_ / _M_insert_unique
typedef std::pair<const char *, std::shared_ptr<ssio::message> > SsioCstrPair;
template std::_Rb_tree_iterator<SsioPair> std::_Rb_tree<std::string, SsioPair, std::_Select1st<SsioPair>, std::less<std::string>, std::allocator<SsioPair> >::_M_insert_<SsioCstrPair>(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, SsioCstrPair &&);
// UNPROMOTED: FIRMWAREEXE 0x0016bc88
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE10_M_insert_IS0_IPKcS5_EEESt17_Rb_tree_iteratorIS6_EPSt18_Rb_tree_node_baseSK_OT_
static void _anchor_0016bc88() {}

template std::pair<std::_Rb_tree_iterator<SsioPair>, bool> std::_Rb_tree<std::string, SsioPair, std::_Select1st<SsioPair>, std::less<std::string>, std::allocator<SsioPair> >::_M_insert_unique<SsioCstrPair>(SsioCstrPair &&);
// UNPROMOTED: FIRMWAREEXE 0x0016bd40
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSt10shared_ptrIN4ssio7messageEEESt10_Select1stIS6_ESt4lessISsESaIS6_EE16_M_insert_uniqueIS0_IPKcS5_EEES0_ISt17_Rb_tree_iteratorIS6_EbEOT_
static void _anchor_0016bd40() {}

// _Rb_tree<signed char, pair<const signed char, char>>::_M_emplace_hint_unique
typedef std::pair<const signed char, char> SCharPair;
template std::_Rb_tree_iterator<SCharPair> std::_Rb_tree<signed char, SCharPair, std::_Select1st<SCharPair>, std::less<signed char>, std::allocator<SCharPair> >::_M_emplace_hint_unique<const std::piecewise_construct_t &, std::tuple<signed char &&>, std::tuple<> >(std::_Rb_tree_const_iterator<SCharPair>, const std::piecewise_construct_t &, std::tuple<signed char &&> &&, std::tuple<> &&);
// ADDRESS: FIRMWAREEXE 0x001895e8
// SYMBOL: _ZNSt8_Rb_treeIaSt4pairIKacESt10_Select1stIS2_ESt4lessIaESaIS2_EE22_M_emplace_hint_uniqueIIRKSt21piecewise_construct_tSt5tupleIIOaEESD_IIEEEEESt17_Rb_tree_iteratorIS2_ESt23_Rb_tree_const_iteratorIS2_EDpOT_
static void _anchor_001895e8() {}

// _Function_handler<void(uint, ll, ll, void*), CbFn4>::_M_invoke
template void std::_Function_handler<void(unsigned int, long long, long long, void *), CbFn4>::_M_invoke(const std::_Any_data &, unsigned int, long long, long long, void *);
// UNPROMOTED: FIRMWAREEXE 0x001d0760
// UNPROMOTED_SYMBOL: _ZNSt17_Function_handlerIFvjxxPvEPS1_E9_M_invokeERKSt9_Any_datajxxS0_
static void _anchor_001d0760() {}

// _Rb_tree<string, pair<const string, string>>::_M_emplace_equal
typedef std::pair<const std::string, std::string> StrStrPair;
template std::_Rb_tree_iterator<StrStrPair> std::_Rb_tree<std::string, StrStrPair, std::_Select1st<StrStrPair>, std::less<std::string>, std::allocator<StrStrPair> >::_M_emplace_equal<std::string, std::string>(std::string &&, std::string &&);
// ADDRESS: FIRMWAREEXE 0x001f7ec8
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_ESt4lessISsESaIS2_EE16_M_emplace_equalIISsSsEEESt17_Rb_tree_iteratorIS2_EDpOT_
static void _anchor_001f7ec8() {}

// list<ffsdk::FileInfo>::merge / sort comparators
struct compare_time {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.mtime < b.mtime;
    }
};
template void std::list<ffsdk::FileInfo>::merge<compare_time>(std::list<ffsdk::FileInfo> &&, compare_time);
// ADDRESS: FIRMWAREEXE 0x000b2adc
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI12compare_timeEEvOS3_T_
static void _anchor_000b2adc() {}

template void std::list<ffsdk::FileInfo>::sort<compare_time>(compare_time);
// ADDRESS: FIRMWAREEXE 0x000b2b28
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI12compare_timeEEvT_
static void _anchor_000b2b28() {}

struct compare_character_time {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.mtime < b.mtime;
    }
};
template void std::list<ffsdk::FileInfo>::merge<compare_character_time>(std::list<ffsdk::FileInfo> &&, compare_character_time);
// ADDRESS: FIRMWAREEXE 0x00075008
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI22compare_character_timeEEvOS3_T_
static void _anchor_00075008() {}

template void std::list<ffsdk::FileInfo>::sort<compare_character_time>(compare_character_time);
// ADDRESS: FIRMWAREEXE 0x00075054
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI22compare_character_timeEEvT_
static void _anchor_00075054() {}

struct compare_character_time_orca {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.mtime < b.mtime;
    }
};
template void std::list<ffsdk::FileInfo>::merge<compare_character_time_orca>(std::list<ffsdk::FileInfo> &&, compare_character_time_orca);
// ADDRESS: FIRMWAREEXE 0x001fab90
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE5mergeI27compare_character_time_orcaEEvOS3_T_
static void _anchor_001fab90() {}

template void std::list<ffsdk::FileInfo>::sort<compare_character_time_orca>(compare_character_time_orca);
// ADDRESS: FIRMWAREEXE 0x001fabdc
// SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI27compare_character_time_orcaEEvT_
static void _anchor_001fabdc() {}

struct compare_character_AZ {
    bool operator()(const ffsdk::FileInfo &a, const ffsdk::FileInfo &b) const {
        return a.name < b.name;
    }
};
template void std::list<ffsdk::FileInfo>::sort<compare_character_AZ>(compare_character_AZ);
// UNPROMOTED: FIRMWAREEXE 0x000752c0
// UNPROMOTED_SYMBOL: _ZNSt4listIN5ffsdk8FileInfoESaIS1_EE4sortI20compare_character_AZEEvT_
static void _anchor_000752c0() {}
