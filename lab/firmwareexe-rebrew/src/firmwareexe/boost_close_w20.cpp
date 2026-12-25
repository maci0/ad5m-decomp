#include <string>
#include <vector>
#include <boost/regex.hpp>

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

template std::string::const_iterator boost::re_detail::re_is_set_member(
    std::string::const_iterator,
    std::string::const_iterator,
    const boost::re_detail::re_set_long<boost::regex_traits<char>::char_class_type> *,
    const boost::re_detail::regex_data<char, boost::regex_traits<char> > &,
    bool);

// ADDRESS: FIRMWAREEXE 0x00217060
// SYMBOL: _ZN5Utils5splitERKSsRKN5boost11basic_regexIcNS2_12regex_traitsIcNS2_16cpp_regex_traitsIcEEEEEEb
static void _anchor_00217060() {}

// UNPROMOTED: FIRMWAREEXE 0x0021af5c
// UNPROMOTED_SYMBOL: _ZN5boost9re_detail16re_is_set_memberIN9__gnu_cxx17__normal_iteratorIPKcSsEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEjEET_SB_SB_PKNS0_11re_set_longIT2_EERKNS0_10regex_dataIT0_T1_EEb
static void _anchor_0021af5c() {}
