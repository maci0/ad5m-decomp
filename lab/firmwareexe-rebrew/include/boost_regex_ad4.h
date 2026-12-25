// <boost/regex.hpp> 1.58.0 for the -O2 functions, included header by header so
// that every BOOST_ASSERT carries the path of the vendor's boost install, as in
// stock. Same headers in the same order as boost/regex/v4/regex.hpp.
// __FILE__ stays undefined afterwards.
#ifndef BOOST_REGEX_AD4_H
#define BOOST_REGEX_AD4_H

#define BOOST_AD4 "/opt/AD4/boost/include/boost/"

#undef __FILE__
#define __FILE__ BOOST_AD4 "smart_ptr/scoped_ptr.hpp"
#include <boost/scoped_ptr.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "smart_ptr/scoped_array.hpp"
#include <boost/scoped_array.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "smart_ptr/shared_ptr.hpp"
#include <boost/shared_ptr.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/pending/object_cache.hpp"
#include <boost/regex/config.hpp>
#include <boost/regex/v4/regex_workaround.hpp>
#include <boost/regex_fwd.hpp>
#include <boost/regex/pending/object_cache.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/cpp_regex_traits.hpp"
#include <boost/regex/regex_traits.hpp>
#include <boost/regex/v4/error_type.hpp>
#include <boost/regex/v4/match_flags.hpp>
#include <boost/regex/v4/regex_raw_buffer.hpp>
#include <boost/regex/pattern_except.hpp>
#include <boost/regex/v4/char_regex_traits.hpp>
#include <boost/regex/v4/states.hpp>
#include <boost/regex/v4/regbase.hpp>
#include <boost/regex/v4/iterator_traits.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/basic_regex.hpp"
#include <boost/regex/v4/basic_regex.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/basic_regex_creator.hpp"
#include <boost/regex/v4/basic_regex_creator.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/basic_regex_parser.hpp"
#include <boost/regex/v4/basic_regex_parser.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/regex_format.hpp"
#include <boost/regex/v4/sub_match.hpp>
#include <boost/regex/v4/regex_format.hpp>

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/match_results.hpp"
#include <boost/regex/v4/match_results.hpp>

// perl_matcher.hpp includes both implementation files; hold back the second.
#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/perl_matcher_non_recursive.hpp"
#include <boost/regex/v4/protected_call.hpp>
#define BOOST_REGEX_V4_PERL_MATCHER_COMMON_HPP
#include <boost/regex/v4/perl_matcher.hpp>
#undef BOOST_REGEX_V4_PERL_MATCHER_COMMON_HPP

#undef __FILE__
#define __FILE__ BOOST_AD4 "regex/v4/perl_matcher_common.hpp"
#include <boost/regex/v4/perl_matcher_common.hpp>

#undef __FILE__
#include <boost/regex.hpp>

#endif
