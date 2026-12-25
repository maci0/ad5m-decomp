#include <deque>
#include <stdint.h>
#include <string>

#include <QtCore/QMutex>
#include <QtCore/QMutexLocker>

class buzzerPlay {
public:
    enum TuneId {
        TUNE_NONE = 0
    };

    static buzzerPlay *getInstance(std::string path);
    buzzerPlay(std::string path);

    static buzzerPlay *instance;

private:
    uint8_t pad[88 - sizeof(std::deque<TuneId>)];
    std::deque<TuneId> m_queue;
};

buzzerPlay *buzzerPlay::instance = 0;

// ADDRESS: FIRMWAREEXE 0x001a9458
// SYMBOL: _ZN10buzzerPlay11getInstanceESs
buzzerPlay *buzzerPlay::getInstance(std::string path)
{
    static QMutex mutex;
    if (!instance) {
        QMutexLocker locker(&mutex);
        if (!instance) {
            instance = new buzzerPlay(path);
        }
    }
    return instance;
}

// Explicit instantiations for the 3 std::deque<buzzerPlay::TuneId> helpers:
// 0x001a9974 (30): _ZNSt5dequeIN10buzzerPlay6TuneIdESaIS1_EE16_M_pop_front_auxEv
// 0x001a9898 (40): _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EED1Ev
// 0x001a98c0 (178): _ZNSt11_Deque_baseIN10buzzerPlay6TuneIdESaIS1_EE17_M_initialize_mapEj
template void std::deque<buzzerPlay::TuneId>::_M_pop_front_aux();
template std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::~_Deque_base();
template void std::_Deque_base<buzzerPlay::TuneId, std::allocator<buzzerPlay::TuneId> >::_M_initialize_map(size_t);
