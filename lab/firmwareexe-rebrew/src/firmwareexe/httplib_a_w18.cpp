// Wave 18 cpp-httplib 0.14.3 sweep (part A)
// Cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread
#include <algorithm>
#include <cassert>
#include <cctype>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <utility>
#include <vector>

namespace httplib {

namespace detail {

struct ci {
    bool operator()(const std::string &s1, const std::string &s2) const {
        return std::lexicographical_compare(
            s1.begin(), s1.end(), s2.begin(), s2.end(),
            [](unsigned char c1, unsigned char c2) {
                return ::tolower(c1) < ::tolower(c2);
            });
    }
};

inline bool has_crlf(const std::string &s) {
    auto p = s.c_str();
    while (*p) {
        if (*p == '\r' || *p == '\n') { return true; }
        p++;
    }
    return false;
}

} // namespace detail

using Headers = std::multimap<std::string, std::string, detail::ci>;

struct MultipartFormData {
    std::string name;
    std::string content;
    std::string filename;
    std::string content_type;
};

using MultipartFormDataMap = std::multimap<std::string, MultipartFormData>;

struct Request {};

struct Response {
    std::string version;
    int status = -1;
    std::string reason;
    Headers headers;
    std::string body;

    void set_header(const std::string &key, const std::string &val) {
        if (!detail::has_crlf(key) && !detail::has_crlf(val)) {
            headers.emplace(key, val);
        }
    }

    void set_content(const char *s, size_t n, const std::string &content_type);
};

// UNPROMOTED: 0x001fa954 (280 B)
// UNPROMOTED_SYMBOL: _ZN7httplib8Response11set_contentEPKcjRKSs
void Response::set_content(const char *s, size_t n,
                           const std::string &content_type) {
    body.assign(s, n);
    headers.erase("Content-Type");
    set_header("Content-Type", content_type);
}

class Stream {
public:
    virtual ~Stream();
    virtual bool is_readable() const;
    virtual bool is_writable() const;
    virtual ssize_t read(char *ptr, size_t size);
    virtual ssize_t write(const char *ptr, size_t size);
};

class TaskQueue {
public:
    TaskQueue() = default;
    virtual ~TaskQueue() = default;

    virtual void enqueue(std::function<void()> fn) = 0;
    virtual void shutdown() = 0;
    virtual void on_idle() {}
};

class ThreadPool : public TaskQueue {
public:
    explicit ThreadPool(size_t n);
    void enqueue(std::function<void()> fn) override;
    void shutdown() override;

    struct worker {
        explicit worker(ThreadPool &pool) : pool_(pool) {}

        void operator()() {
            for (;;) {
                std::function<void()> fn;
                {
                    std::unique_lock<std::mutex> lock(pool_.mutex_);

                    pool_.cond_.wait(
                        lock, [&] { return !pool_.jobs_.empty() || pool_.shutdown_; });

                    if (pool_.shutdown_ && pool_.jobs_.empty()) { break; }

                    fn = std::move(pool_.jobs_.front());
                    pool_.jobs_.pop_front();
                }

#line 646 "../source/httplib/httplib.h"
                assert(true == static_cast<bool>(fn));
#line 129 "src/firmwareexe/httplib_a_w18.cpp"
                fn();
            }
        }

        ThreadPool &pool_;
    };

    std::vector<std::thread> threads_;
    std::list<std::function<void()>> jobs_;
    bool shutdown_;
    std::condition_variable cond_;
    std::mutex mutex_;
};

namespace detail {

class MatcherBase {
public:
    virtual ~MatcherBase() = default;
    virtual bool match(Request &request) const = 0;
};

class PathParamsMatcher : public MatcherBase {
public:
    PathParamsMatcher(const std::string &pattern);
    bool match(Request &request) const override;
private:
    std::vector<std::string> param_names_;
    std::vector<std::string> fragments_;
};

class RegexMatcher : public MatcherBase {
public:
    RegexMatcher(const std::string &pattern);
    bool match(Request &request) const override;
private:
    char pad_[28];
};

template <class T, class... Args>
typename std::enable_if<!std::is_array<T>::value, std::unique_ptr<T>>::type
make_unique(Args &&...args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

// ADDRESS: FIRMWAREEXE 0x001f66c8
// SYMBOL: _ZN7httplib6detail27read_content_without_lengthERNS_6StreamESt8functionIFbPKcjyyEE
bool read_content_without_length(
    Stream &strm,
    std::function<bool(const char *data, size_t data_length, uint64_t offset, uint64_t total_length)> out) {
    char buf[4096];
    uint64_t r = 0;
    for (;;) {
        auto n = strm.read(buf, 4096);
        if (n < 0) {
            return false;
        } else if (n == 0) {
            return true;
        }
        if (!out(buf, n, r, 0)) { return false; }
        r += n;
    }
}

// Force second caller so GCC 4.9.4 doesn't single-use-inline std::function::operator()
bool _force_fn_ool(
    std::function<bool(const char *, size_t, uint64_t, uint64_t)> &out,
    const char *p, size_t n, uint64_t r) {
    return out(p, n, r, 0);
}

} // namespace detail

class Server {
public:
    using Handler = std::function<void(const Request &, Response &)>;
    using Handlers = std::vector<std::pair<std::unique_ptr<detail::MatcherBase>, Handler>>;

    char pad_[132];
    Handlers post_handlers_;

    std::unique_ptr<detail::MatcherBase> make_matcher(const std::string &pattern) {
        if (pattern.find("/:") != std::string::npos) {
            return std::unique_ptr<detail::MatcherBase>(
                new detail::PathParamsMatcher(pattern));
        } else {
            return detail::make_unique<detail::RegexMatcher>(pattern);
        }
    }

    Server &Post(const std::string &pattern, Handler handler);
    Server &Get(const std::string &pattern, Handler handler);
};

// ADDRESS: FIRMWAREEXE 0x0020b844
// SYMBOL: _ZN7httplib6Server4PostERKSsSt8functionIFvRKNS_7RequestERNS_8ResponseEEE
Server &Server::Post(const std::string &pattern, Handler handler) {
    post_handlers_.emplace_back(make_matcher(pattern), std::move(handler));
    return *this;
}

// Second caller so GCC keeps vector::emplace_back and make_unique<RegexMatcher> out-of-line
Server &Server::Get(const std::string &pattern, Handler handler) {
    post_handlers_.emplace_back(make_matcher(pattern), std::move(handler));
    return *this;
}

} // namespace httplib

// Exported instantiation triggers so GCC emits all template symbols
extern "C" void _w18_emit_templates(httplib::ThreadPool &pool) {
    const httplib::Headers ch;
    std::string k;
    (void)ch.equal_range(k);

    httplib::Headers h;
    (void)h.equal_range(k);

    httplib::MultipartFormDataMap m;
    httplib::MultipartFormData v;
    const std::string &ck = k;
    const httplib::MultipartFormData &cv = v;
    m.emplace(ck, cv);

    pool.threads_.emplace_back(httplib::ThreadPool::worker(pool));
    std::function<void()> fn;
    fn();
    std::function<bool(const char *, size_t, uint64_t, uint64_t)> out;
    (void)out(nullptr, 0, 0, 0);
    std::unique_lock<std::mutex> lk(pool.mutex_);
    lk.unlock();
    lk.unlock();
    lk.unlock();
}

// UNPROMOTED: 0x001f790c (310 B)
// UNPROMOTED_SYMBOL: _ZNKSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
static void _anchor_001f790c() {}
// UNPROMOTED: 0x001f86a8 (310 B)
// UNPROMOTED_SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsSsESt10_Select1stIS2_EN7httplib6detail2ciESaIS2_EE11equal_rangeERS1_
static void _anchor_001f86a8() {}
// ADDRESS: FIRMWAREEXE 0x001f98c0
// SYMBOL: _ZNSt8_Rb_treeISsSt4pairIKSsN7httplib17MultipartFormDataEESt10_Select1stIS4_ESt4lessISsESaIS4_EE16_M_emplace_equalIJRS1_RKS3_EEESt17_Rb_tree_iteratorIS4_EDpOT_
static void _anchor_001f98c0() {}
// UNPROMOTED: 0x001f7008 (308 B)
// UNPROMOTED_SYMBOL: _ZNSt6vectorISt6threadSaIS0_EE19_M_emplace_back_auxIJN7httplib10ThreadPool6workerEEEEvDpOT_
static void _anchor_001f7008() {}
// UNPROMOTED: 0x001f72d8 (392 B)
// UNPROMOTED_SYMBOL: _ZNSt6thread5_ImplISt12_Bind_simpleIFN7httplib10ThreadPool6workerEvEEE6_M_runEv
static void _anchor_001f72d8() {}
