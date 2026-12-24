#include <pthread.h>
#include <stddef.h>
#include <stdint.h>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace rebrew_string_internal {

struct Rep {
    size_t _M_length;
    size_t _M_capacity;
    int _M_refcount;

    char *_M_refdata() throw() {
        return reinterpret_cast<char *>(this + 1);
    }

    void _M_destroy(const std::allocator<char> &a) throw();
    void _M_set_length_and_sharable(size_t __n) throw();
    void _M_dispose(const std::allocator<char> &__a) throw();
};

// ADDRESS: FIRMWAREEXE 0x001e79e4
// SYMBOL: _ZN22rebrew_string_internal3Rep26_M_set_length_and_sharableEj
void Rep::_M_set_length_and_sharable(size_t __n) throw() {
    this->_M_refcount = 0;
    this->_M_length = __n;
    this->_M_refdata()[__n] = '\0';
}

// UNPROMOTED: 0x0020fdf0
// UNPROMOTED_SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// UNPROMOTED: 0x00216ad4
// UNPROMOTED_SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.2
void Rep::_M_dispose(const std::allocator<char> &__a) throw() {
    if (__gnu_cxx::__exchange_and_add_dispatch(&this->_M_refcount, -1) <= 0)
        this->_M_destroy(__a);
}

} // namespace rebrew_string_internal

// QStringList destructor matches Qt5 QList<QString>::~QList()
// (atomic deref of d->ref, freeing via QList<QString>::free on 0).
extern "C" void _ZN5QListI7QStringE4freeEPN9QListData4DataE(void *d);

struct QListData {
    struct Data {
        int ref;
        int alloc;
        int begin;
        int end;
        void *array[1];
    };
    Data *d;
};

struct QStringList {
    QListData p;
    ~QStringList();
};

// UNPROMOTED: 0x000cf9f0
// UNPROMOTED_SYMBOL: _ZN11QStringListD1Ev
QStringList::~QStringList() {
    if (!__atomic_sub_fetch(&p.d->ref, 1, __ATOMIC_RELAXED))
        _ZN5QListI7QStringE4freeEPN9QListData4DataE(p.d);
}

class AppClient {
public:
    char _pad0[0x2dc];
    bool m_fastUpdate;
    char _pad1[0x334 - 0x2dd];
    pthread_mutex_t m_mutex;

    void appFastUpdateStatus();
};

// ADDRESS: FIRMWAREEXE 0x001b0968
// SYMBOL: _ZN9AppClient19appFastUpdateStatusEv
void AppClient::appFastUpdateStatus() {
    pthread_mutex_lock(&m_mutex);
    m_fastUpdate = true;
    pthread_mutex_unlock(&m_mutex);
}

class FanRunInfo {
public:
    ~FanRunInfo();
};

// ADDRESS: FIRMWAREEXE 0x000448f8
// SYMBOL: _Z19delete_fan_run_infoP10FanRunInfo
// ADDRESS: FIRMWAREEXE 0x0008ca24
// SYMBOL: _Z19delete_fan_run_infoP10FanRunInfo
// ADDRESS: FIRMWAREEXE 0x000b52d8
// SYMBOL: _Z19delete_fan_run_infoP10FanRunInfo
// ADDRESS: FIRMWAREEXE 0x000f9884
// SYMBOL: _Z19delete_fan_run_infoP10FanRunInfo
// ADDRESS: FIRMWAREEXE 0x0012ed28
// SYMBOL: _Z19delete_fan_run_infoP10FanRunInfo
void delete_fan_run_info(FanRunInfo *p) {
    std::default_delete<FanRunInfo>()(p);
}

struct SubMatchCstr {
    const char *first;
    const char *second;
    bool matched;
};

struct SubMatchIter {
    __gnu_cxx::__normal_iterator<const char *, std::string> first;
    __gnu_cxx::__normal_iterator<const char *, std::string> second;
    bool matched;
};

typedef std::vector<std::pair<long, std::vector<SubMatchCstr>>> ResultsCstr;
typedef std::vector<std::pair<long, std::vector<SubMatchIter>>> ResultsIter;

// UNPROMOTED: 0x00032b10
// UNPROMOTED_SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIPKcESaIS5_EEESaIS8_EEEclEPSA_.isra.850
void delete_results_cstr(ResultsCstr *p) {
    std::default_delete<ResultsCstr>()(p);
}

// UNPROMOTED: 0x00032b44
// UNPROMOTED_SYMBOL: _ZNKSt14default_deleteISt6vectorISt4pairIlS0_ISt9sub_matchIN9__gnu_cxx17__normal_iteratorIPKcSsEEESaIS8_EEESaISB_EEEclEPSD_.isra.875
void delete_results_iter(ResultsIter *p) {
    std::default_delete<ResultsIter>()(p);
}
