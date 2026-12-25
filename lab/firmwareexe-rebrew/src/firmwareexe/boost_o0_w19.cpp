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
#include <boost/regex.hpp>
#endif

template void boost::match_results<const char *>::maybe_assign(const boost::match_results<const char *> &);
template void boost::match_results<std::string::const_iterator>::maybe_assign(const boost::match_results<std::string::const_iterator> &);

// ADDRESS: FIRMWAREEXE 0x0027f6b0
// SYMBOL: _ZN5boost13match_resultsIPKcSaINS_9sub_matchIS2_EEEE12maybe_assignERKS6_
static void _anchor_0027f6b0() {}

// ADDRESS: FIRMWAREEXE 0x0027fca4
// SYMBOL: _ZN5boost13match_resultsIN9__gnu_cxx17__normal_iteratorIPKcSsEESaINS_9sub_matchIS5_EEEE12maybe_assignERKS9_
static void _anchor_0027fca4() {}
