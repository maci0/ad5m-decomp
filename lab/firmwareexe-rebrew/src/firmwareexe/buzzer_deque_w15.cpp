#include <deque>
#include <stdint.h>
#include <string>

class buzzerPlay {
public:
    enum TuneId {
        TUNE_NONE = 0
    };
};

// Explicit instantiations for the 3 std::deque<buzzerPlay::TuneId> helpers:
template void std::deque<buzzerPlay::TuneId>::_M_pop_front_aux();

// ADDRESS: FIRMWAREEXE 0x001a9974
// SYMBOL: _ZNSt5dequeIN10buzzerPlay6TuneIdESaIS1_EE16_M_pop_front_auxEv
static void _anchor_1() {}

template std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::~_Deque_base();

// ADDRESS: FIRMWAREEXE 0x001a9898
// SYMBOL: _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EED1Ev
static void _anchor_2() {}

template void std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::_M_initialize_map(size_t);

// ADDRESS: FIRMWAREEXE 0x001a98c0
// SYMBOL: _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EE17_M_initialize_mapEj
static void _anchor_3() {}
