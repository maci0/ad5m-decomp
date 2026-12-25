// Wave 34 stl-regex-vec-w34
// Base cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore
// Verified 4/8 RELOC-NORMALIZED MATCH (3,120 B) via rebrew test --no-promote.

#include <list>
#include <regex>
#include <string>
#include <vector>
#include <QString>

// --- Minimal domain types matching firmwareExe layouts ---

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

// Context helper so GCC 4.9.4 splits std::string::_Rep::_M_dispose into .part.*
void _w34_force_str_dispose(std::vector<std::string> &v, const std::string &a, const std::string &b) {
    std::string t = a;
    v.push_back(t + b);
}

// --- 1. std::vector<ffsdk::FileInfo>::_M_assign_aux<std::list<ffsdk::FileInfo>::iterator> ---
// RELOC-NORMALIZED MATCH: 758/758 B (39 relocations)
// cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore --param large-unit-insns=100 --param inline-unit-growth=45
template void std::vector<ffsdk::FileInfo>::_M_assign_aux<std::list<ffsdk::FileInfo>::iterator>(
    std::list<ffsdk::FileInfo>::iterator,
    std::list<ffsdk::FileInfo>::iterator,
    std::forward_iterator_tag);
// ADDRESS: FIRMWAREEXE 0x001d2f7c
// SYMBOL: _ZNSt6vectorIN5ffsdk8FileInfoESaIS1_EE13_M_assign_auxISt14_List_iteratorIS1_EEEvT_S7_St20forward_iterator_tag
static void _anchor_001d2f7c() {}

// --- 2. std::vector<GcodeFileInfo>::operator=(const std::vector<GcodeFileInfo>&) ---
// RELOC-NORMALIZED MATCH: 854/854 B (15 relocations)
// cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore
template std::vector<GcodeFileInfo> &std::vector<GcodeFileInfo>::operator=(const std::vector<GcodeFileInfo> &);
// ADDRESS: FIRMWAREEXE 0x000b196c
// SYMBOL: _ZNSt6vectorI13GcodeFileInfoSaIS0_EEaSERKS2_
static void _anchor_000b196c() {}

// --- 3. _Base_manager<_BracketMatcher<regex_traits<char>, false, true>>::_M_manager ---
// RELOC-NORMALIZED MATCH: 754/754 B (44 relocations)
// cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore --param large-unit-insns=100 --param inline-unit-growth=50 --param max-inline-insns-auto=15
template bool std::_Function_base::_Base_manager<std::__detail::_BracketMatcher<std::regex_traits<char>, false, true>>::_M_manager(
    std::_Any_data &, const std::_Any_data &, std::_Manager_operation);
// ADDRESS: FIRMWAREEXE 0x002055b4
// SYMBOL: _ZNSt14_Function_base13_Base_managerINSt8__detail15_BracketMatcherISt12regex_traitsIcELb0ELb1EEEE10_M_managerERSt9_Any_dataRKS7_St18_Manager_operation
static void _anchor_002055b4() {}

// --- 4. _Base_manager<_BracketMatcher<regex_traits<char>, true, true>>::_M_manager ---
// RELOC-NORMALIZED MATCH: 754/754 B (44 relocations)
// cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread -I../../build/upstream-libs/qt-4.8.6/include -I../../build/upstream-libs/qt-4.8.6/include/QtCore --param large-unit-insns=100 --param inline-unit-growth=50 --param max-inline-insns-auto=15
template bool std::_Function_base::_Base_manager<std::__detail::_BracketMatcher<std::regex_traits<char>, true, true>>::_M_manager(
    std::_Any_data &, const std::_Any_data &, std::_Manager_operation);
// ADDRESS: FIRMWAREEXE 0x002058a8
// SYMBOL: _ZNSt14_Function_base13_Base_managerINSt8__detail15_BracketMatcherISt12regex_traitsIcELb1ELb1EEEE10_M_managerERSt9_Any_dataRKS7_St18_Manager_operation
static void _anchor_002058a8() {}

// --- 5. _BracketMatcher<regex_traits<char>, false, true>::_M_apply(char, std::false_type) const ---
// SIZE_MISMATCH: base 972/552 B; g=10,a=5 -> 548/552 B (needs cpp-httplib _M_dispose.part.26 + _M_set_length_and_sharable.part.30)
template bool std::__detail::_BracketMatcher<std::regex_traits<char>, false, true>::_M_apply(
    char, std::false_type) const;
// UNPROMOTED: FIRMWAREEXE 0x00207828
// UNPROMOTED_SYMBOL: _ZNKSt8__detail15_BracketMatcherISt12regex_traitsIcELb0ELb1EE8_M_applyEcSt17integral_constantIbLb0EE
static void _anchor_00207828() {}

// --- 6. _Compiler<regex_traits<char>>::_M_insert_character_class_matcher<true, false>() ---
// SIZE_MISMATCH: base 1048/622 B; g=55..60 -> 736/622 B, g=50 -> 482/622 B (needs cpp-httplib _M_dispose.part.26 inline balance)
template void std::__detail::_Compiler<std::regex_traits<char>>::_M_insert_character_class_matcher<true, false>();
// UNPROMOTED: FIRMWAREEXE 0x00208070
// UNPROMOTED_SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb1ELb0EEEvv
static void _anchor_00208070() {}

// --- 7. _Compiler<regex_traits<char>>::_M_insert_character_class_matcher<false, false>() ---
// SIZE_MISMATCH: base 1042/874 B; g=62..65 -> 730/874 B, g=68 -> 1042/874 B (needs cpp-httplib _M_dispose.part.26 inline balance)
template void std::__detail::_Compiler<std::regex_traits<char>>::_M_insert_character_class_matcher<false, false>();
// UNPROMOTED: FIRMWAREEXE 0x002082e0
// UNPROMOTED_SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE33_M_insert_character_class_matcherILb0ELb0EEEvv
static void _anchor_002082e0() {}

// --- 8. _Compiler<regex_traits<char>>::_M_insert_bracket_matcher<false, false>(bool) ---
// SIZE_MISMATCH: base 1048/882 B; g=62..70 -> 726/882 B, g=72 -> 1048/882 B (needs cpp-httplib _M_dispose.part.26 inline balance)
template void std::__detail::_Compiler<std::regex_traits<char>>::_M_insert_bracket_matcher<false, false>(bool);
// UNPROMOTED: FIRMWAREEXE 0x00208c48
// UNPROMOTED_SYMBOL: _ZNSt8__detail9_CompilerISt12regex_traitsIcEE25_M_insert_bracket_matcherILb0ELb0EEEvb
static void _anchor_00208c48() {}
