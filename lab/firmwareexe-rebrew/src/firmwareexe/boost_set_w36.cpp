#include <string>
#include <vector>
#include <boost/regex.hpp>

// Needs --param large-function-insns=300 together with the TU's regex_search /
// perl_matcher instantiations so GCC keeps both boost::cpp_regex_traits<char>::isctype
// calls out-of-line, matching stock firmwareExe byte-for-byte.
// Extra flag: --param large-function-insns=300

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

void _emit_boost_regex_o2(const boost::regex &re, const std::string &s, boost::smatch &m,
                          boost::regex_constants::match_flag_type flags) {
    boost::regex_search(s, m, re, flags);
}

// Explicit template instantiations matching the stock Utils/regex TU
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

// ADDRESS: FIRMWAREEXE 0x0021af5c
// SYMBOL: _ZN5boost9re_detail16re_is_set_memberIN9__gnu_cxx17__normal_iteratorIPKcSsEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEjEET_SB_SB_PKNS0_11re_set_longIT2_EERKNS0_10regex_dataIT0_T1_EEb
static void _anchor_0021af5c() {}
