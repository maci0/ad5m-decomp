#include <string>
#ifdef MATCH_RESULTS_LINE_OFFSET
#include <assert.h>
#include <boost/regex/config.hpp>
#include <boost/regex/v4/regex_workaround.hpp>
#include <boost/regex_fwd.hpp>
#include <boost/regex/regex_traits.hpp>
#include <boost/regex/v4/error_type.hpp>
#include <boost/regex/v4/match_flags.hpp>
#include <boost/regex/v4/regex_raw_buffer.hpp>
#include <boost/regex/pattern_except.hpp>
#include <boost/regex/v4/char_regex_traits.hpp>
#include <boost/regex/v4/states.hpp>
#include <boost/regex/v4/regbase.hpp>
#include <boost/regex/v4/iterator_traits.hpp>
#include <boost/regex/v4/basic_regex.hpp>
#include <boost/regex/v4/basic_regex_creator.hpp>
#include <boost/regex/v4/basic_regex_parser.hpp>
#include <boost/regex/v4/sub_match.hpp>
#include <boost/regex/v4/regex_format.hpp>
#undef BOOST_ASSERT
#define BOOST_ASSERT(expr) ((expr) ? static_cast<void>(0) : __assert_fail(#expr, "/home/ubuntu/work/source/sdk/third-party-dev/boost-1_57/boost/regex/v4/match_results.hpp", __LINE__ + (MATCH_RESULTS_LINE_OFFSET), __ASSERT_FUNCTION))
#include <boost/regex/v4/match_results.hpp>
#undef BOOST_ASSERT
#else
#include "../../include/boost_regex_ad4.h"
#endif

// Emit match_results::set_first / set_second (0x286ac0..0x29720c, -O0)
template void boost::match_results<const char *>::set_first(const char *);
template void boost::match_results<const char *>::set_first(const char *, std::size_t, bool);
template void boost::match_results<const char *>::set_second(const char *);
template void boost::match_results<const char *>::set_second(const char *, std::size_t, bool, bool);

template void boost::match_results<std::string::const_iterator>::set_first(std::string::const_iterator);
template void boost::match_results<std::string::const_iterator>::set_first(std::string::const_iterator, std::size_t, bool);
template void boost::match_results<std::string::const_iterator>::set_second(std::string::const_iterator);
template void boost::match_results<std::string::const_iterator>::set_second(std::string::const_iterator, std::size_t, bool, bool);

#ifndef MATCH_RESULTS_LINE_OFFSET
// Emit repeater_count ctor (0x2737e8, 56B, -O0)
void _emit_repeater_count(boost::re_detail::repeater_count<std::string::const_iterator> **stack) {
    boost::re_detail::repeater_count<std::string::const_iterator> rc(stack);
    (void)rc;
}

// Emit sub_match::operator std::string() (0x27bb78, 104B, -O0)
std::string _emit_sub_match_str(const boost::sub_match<std::string::const_iterator> &sm) {
    return sm;
}

// Reference regex helpers to emit 32B BOOST_ASSERT cold blocks (0x032bdc..0x032cdc, -O2)
void _emit_regex_asserts(const boost::regex &re, const std::string &s, boost::smatch &m) {
    boost::regex_search(s, m, re);
}
#endif

// --- Anchors ---

// ADDRESS: FIRMWAREEXE 0x00032bdc
// SYMBOL: _ZNK5boost10shared_ptrINS_20regex_traits_wrapperINS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEEEEdeEv.isra.42.part.43
static void _anchor_00032bdc() {}

// ADDRESS: FIRMWAREEXE 0x00032bfc
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE15get_first_stateEv.part.46
static void _anchor_00032bfc() {}

// ADDRESS: FIRMWAREEXE 0x00032c5c
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE7get_mapEv.part.56
static void _anchor_00032c5c() {}

// ADDRESS: FIRMWAREEXE 0x00032c7c
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE11can_be_nullEv.part.58
static void _anchor_00032c7c() {}

// ADDRESS: FIRMWAREEXE 0x00032c9c
// SYMBOL: _ZNK5boost10shared_ptrIKNS_9re_detail31cpp_regex_traits_implementationIcEEEptEv.isra.59.part.60
static void _anchor_00032c9c() {}

// ADDRESS: FIRMWAREEXE 0x00032cbc
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE9set_firstES5_jb.part.26
static void _anchor_00032cbc() {}

// ADDRESS: FIRMWAREEXE 0x00032cdc
// SYMBOL: _ZNK5boost11basic_regexIcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEE8get_dataEv.part.79
static void _anchor_00032cdc() {}

// UNPROMOTED: FIRMWAREEXE 0x002737e8
// UNPROMOTED_SYMBOL: _ZN5boost9re_detail14repeater_countIN9__gnu_cxx17__normal_iteratorIPKcSsEEEC1EPPS7_
static void _anchor_002737e8() {}

// ADDRESS: FIRMWAREEXE 0x0027bb78
// SYMBOL: _ZNK5boost9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEEcvSbIcT_T0_EISt11char_traitsIcESaIcEEEv
static void _anchor_0027bb78() {}

// ADDRESS: FIRMWAREEXE 0x00286ac0
// SYMBOL: _ZN5boost13match_resultsIPKcSaINS_9sub_matchIS2_EEEE9set_firstES2_
static void _anchor_00286ac0() {}

// ADDRESS: FIRMWAREEXE 0x00286cf8
// SYMBOL: _ZN5boost13match_resultsIPKcSaINS_9sub_matchIS2_EEEE10set_secondES2_jbb
static void _anchor_00286cf8() {}

// ADDRESS: FIRMWAREEXE 0x002883ac
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE9set_firstES5_
static void _anchor_002883ac() {}

// ADDRESS: FIRMWAREEXE 0x00288498
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE10set_secondES5_jbb
static void _anchor_00288498() {}

// ADDRESS: FIRMWAREEXE 0x0028f2e4
// SYMBOL: _ZN5boost13match_resultsIPKcSaINS_9sub_matchIS2_EEEE9set_firstES2_jb
static void _anchor_0028f2e4() {}

// ADDRESS: FIRMWAREEXE 0x0028fc9c
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE9set_firstES5_jb
static void _anchor_0028fc9c() {}

// ADDRESS: FIRMWAREEXE 0x00296330
// SYMBOL: _ZN5boost13match_resultsIPKcSaINS_9sub_matchIS2_EEEE10set_secondES2_
static void _anchor_00296330() {}

// ADDRESS: FIRMWAREEXE 0x0029720c
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE10set_secondES5_
static void _anchor_0029720c() {}
