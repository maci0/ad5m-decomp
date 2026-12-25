#include <cstddef>
#include <string>

#ifdef REPEATER_COUNT_ONLY
namespace boost {
namespace re_detail {

template <class BidiIterator>
class repeater_count
{
   repeater_count** stack;
   repeater_count* next;
   int state_id;
   std::size_t count;
   BidiIterator start_pos;
public:
   repeater_count(repeater_count** s)
   {
      stack = s;
      next = 0;
      state_id = -1;
      count = 0;
   }
};

} // namespace re_detail
} // namespace boost

template boost::re_detail::repeater_count<std::string::const_iterator>::repeater_count(
    boost::re_detail::repeater_count<std::string::const_iterator>**);

#else
#include <vector>
#include <boost/regex.hpp>

template std::string::const_iterator boost::re_detail::re_is_set_member(
    std::string::const_iterator,
    std::string::const_iterator,
    const boost::re_detail::re_set_long<boost::regex_traits<char>::char_class_type> *,
    const boost::re_detail::regex_data<char, boost::regex_traits<char> > &,
    bool);
#endif

// ADDRESS: FIRMWAREEXE 0x002737e8
// SYMBOL: _ZN5boost9re_detail14repeater_countIN9__gnu_cxx17__normal_iteratorIPKcSsEEEC1EPPS7_
static void _anchor_002737e8() {}

// UNPROMOTED: FIRMWAREEXE 0x0021af5c
// UNPROMOTED_SYMBOL: _ZN5boost9re_detail16re_is_set_memberIN9__gnu_cxx17__normal_iteratorIPKcSsEEcNS_12regex_traitsIcNS_16cpp_regex_traitsIcEEEEjEET_SA_SA_PKNS0_11re_set_longIT2_EERKNS0_10regex_dataIT0_T1_EEb
static void _anchor_0021af5c() {}
