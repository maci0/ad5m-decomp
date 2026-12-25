#include <string>
#include <vector>
#include "../../include/boost_regex_ad4.h"

namespace Utils {
    std::string trim(const std::string &s);
    std::vector<std::string> split(const std::string &str, const boost::regex &reg, bool keepEmpty);
}

std::vector<std::string> Utils::split(const std::string &str, const boost::regex &reg, bool keepEmpty)
{
    std::vector<std::string> res;
    std::string cur = str;
    std::string item;
    boost::smatch what;
    while (boost::regex_search(cur, what, reg)) {
        item = trim(std::string(what.prefix()));
        if (!item.empty() || keepEmpty) {
            res.push_back(item);
        }
        cur = std::string(what.suffix());
    }
    item = trim(cur);
    if (!item.empty() || keepEmpty) {
        res.push_back(item);
    }
    return res;
}

// UNPROMOTED: FIRMWAREEXE 0x00217060
// UNPROMOTED_SYMBOL: _ZN5Utils5splitERKSsRKN5boost11basic_regexIcNS2_12regex_traitsIcNS2_16cpp_regex_traitsIcEEEEEEb
static void _anchor_00217060() {}

void _emit_boost_regex_o2(const boost::regex &re, const std::string &s, boost::smatch &m,
                          boost::regex_constants::match_flag_type flags) {
    boost::regex_search(s, m, re, flags);
}

// Explicit template instantiations for symbols that may otherwise be inlined or omitted
template bool boost::regex_search(
    std::string::const_iterator,
    std::string::const_iterator,
    boost::smatch &,
    const boost::regex &,
    boost::regex_constants::match_flag_type,
    std::string::const_iterator);

typedef boost::re_detail::perl_matcher<
    std::string::const_iterator,
    std::allocator<boost::sub_match<std::string::const_iterator> >,
    boost::regex_traits<char> > smatch_matcher;

template bool smatch_matcher::find_imp();
template bool smatch_matcher::match_word_boundary();
template bool smatch_matcher::match_within_word();
template bool smatch_matcher::match_word_start();
template bool smatch_matcher::match_word_end();
template bool smatch_matcher::match_recursion();
template bool smatch_matcher::match_endmark();
template bool smatch_matcher::match_match();
template bool smatch_matcher::find_restart_word();
template bool smatch_matcher::match_startmark();

template void boost::re_detail::raise_error<boost::regex_traits_wrapper<boost::regex_traits<char> > >(
    const boost::regex_traits_wrapper<boost::regex_traits<char> > &,
    boost::regex_constants::error_type);

template std::string::const_iterator boost::re_detail::re_is_set_member(
    std::string::const_iterator,
    std::string::const_iterator,
    const boost::re_detail::re_set_long<boost::regex_traits<char>::char_class_type> *,
    const boost::re_detail::regex_data<char, boost::regex_traits<char> > &,
    bool);

// --- Anchors (all UNPROMOTED) ---

// ADDRESS: FIRMWAREEXE 0x002194d4
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEED1Ev
static void _anchor_002194d4() {}

// ADDRESS: FIRMWAREEXE 0x00219ff8
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE19match_word_boundaryEv
static void _anchor_00219ff8() {}

// ADDRESS: FIRMWAREEXE 0x0021a184
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE17match_within_wordEv
static void _anchor_0021a184() {}

// ADDRESS: FIRMWAREEXE 0x0021a31c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE16match_word_startEv
static void _anchor_0021a31c() {}

// ADDRESS: FIRMWAREEXE 0x0021a464
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE14match_word_endEv
static void _anchor_0021a464() {}

// ADDRESS: FIRMWAREEXE 0x0021a86c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE8find_impEv
static void _anchor_0021a86c() {}

// ADDRESS: FIRMWAREEXE 0x0021ad74
// SYMBOL: _ZN5boost12regex_searchIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEbT_SD_RNS_13match_resultsISD_T0_EERKNS_11basic_regexIT1_T2_EENS_15regex_constants12_match_flagsESD_
static void _anchor_0021ad74() {}

// UNPROMOTED: FIRMWAREEXE 0x0021af5c
// UNPROMOTED_SYMBOL: _ZN5boost9re_detail16re_is_set_memberIN9__gnu_cxx17__normal_iteratorIPKcSsEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEjEET_SB_SB_PKNS0_11re_set_longIT2_EERKNS0_10regex_dataIT0_T1_EEb
static void _anchor_0021af5c() {}

// ADDRESS: FIRMWAREEXE 0x0021b7d8
// SYMBOL: _ZNSt6vectorIN5boost9re_detail14recursion_infoINS0_13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS0_9sub_matchIS8_EEEEEEESaISD_EE19_M_emplace_back_auxIISD_EEEvDpOT_
static void _anchor_0021b7d8() {}

// ADDRESS: FIRMWAREEXE 0x0021be98
// SYMBOL: _ZN5boost9re_detail11raise_errorINS_20regex_traits_wrapperINS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEEEvRKT_NS_15regex_constants10error_typeE
static void _anchor_0021be98() {}

// ADDRESS: FIRMWAREEXE 0x0021bfd4
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15match_recursionEv
static void _anchor_0021bfd4() {}

// ADDRESS: FIRMWAREEXE 0x0021c430
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE13match_endmarkEv
static void _anchor_0021c430() {}

// ADDRESS: FIRMWAREEXE 0x0021c70c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE11match_matchEv
static void _anchor_0021c70c() {}

// ADDRESS: FIRMWAREEXE 0x0021d53c
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE17find_restart_wordEv
static void _anchor_0021d53c() {}

// ADDRESS: FIRMWAREEXE 0x0021d714
// SYMBOL: _ZN5boost9re_detail12perl_matcherIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS6_EEENS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15match_startmarkEv
static void _anchor_0021d714() {}
