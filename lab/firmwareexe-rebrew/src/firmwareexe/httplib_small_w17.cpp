#include <cassert>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace httplib {

struct Request {};
struct Response {};
struct ContentReader {};

class Stream {
public:
    virtual ~Stream();
    virtual bool is_readable() const;
    virtual bool is_writable() const;
    virtual ssize_t read(char *ptr, size_t size);
    virtual ssize_t write(const char *ptr, size_t size);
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
    std::string pattern_;
    std::vector<std::string> param_names_;
    std::vector<std::string> fragments_;
};

class RegexMatcher : public MatcherBase {
public:
    RegexMatcher(const std::string &pattern);
    bool match(Request &request) const override;
private:
    char pad_[24];
};

template <class T, class... Args>
typename std::enable_if<!std::is_array<T>::value, std::unique_ptr<T>>::type
make_unique(Args &&...args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

// 0x001f65a0 (258 B)
void split(const char *b, const char *e, char d,
           std::function<void(const char *, const char *)> fn) {
    int i = 0;
    int beg = 0;

    while (e ? (b + i < e) : (b[i] != '\0')) {
        if (b[i] == d) {
            auto r = std::make_pair(b + beg, b + i);
            while (e ? (r.first < e && (r.first[0] == ' ' || r.first[0] == '\t'))
                     : (r.first[0] == ' ' || r.first[0] == '\t')) {
                r.first++;
            }
            while (r.second > r.first && (r.second[-1] == ' ' || r.second[-1] == '\t')) {
                r.second--;
            }
            if (r.first < r.second) { fn(r.first, r.second); }
            beg = i + 1;
        }
        i++;
    }

    if (i) {
        auto r = std::make_pair(b + beg, b + i);
        while (e ? (r.first < e && (r.first[0] == ' ' || r.first[0] == '\t'))
                 : (r.first[0] == ' ' || r.first[0] == '\t')) {
            r.first++;
        }
        while (r.second > r.first && (r.second[-1] == ' ' || r.second[-1] == '\t')) {
            r.second--;
        }
        if (r.first < r.second) { fn(r.first, r.second); }
    }
}

// 0x001f66c8 (98 B)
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

// 0x001f7dc8 (150 B)
void parse_query_text(const std::string &s, std::multimap<std::string, std::string> &params) {
    std::set<std::string> cache;
    split(&s[0], &s[s.size()], '&', [&](const char *b, const char *e) {
        std::string kv(b, e);
        if (cache.find(kv) != cache.end()) { return; }
        cache.insert(kv);

        std::string key;
        std::string val;
        auto it = kv.find('=');
        if (it != std::string::npos) {
            key = kv.substr(0, it);
            val = kv.substr(it + 1);
        } else {
            key = kv;
        }
        params.emplace(std::move(key), std::move(val));
    });
}

// 0x001f5d3c (226 B) and 0x00032af0 (32 B)
class stream_line_reader {
public:
    stream_line_reader(Stream &strm, char *fixed_buffer, size_t fixed_buffer_size)
        : strm_(strm), fixed_buffer_(fixed_buffer),
          fixed_buffer_size_(fixed_buffer_size) {}

    bool getline();

private:
#line 2551 "../source/httplib/httplib.h"
    void append(char c) {
        if (fixed_buffer_used_size_ < fixed_buffer_size_ - 1) {
            fixed_buffer_[fixed_buffer_used_size_++] = c;
            fixed_buffer_[fixed_buffer_used_size_] = '\0';
        } else {
            if (glowable_buffer_.empty()) {
                assert(fixed_buffer_size_ > fixed_buffer_used_size_);
                glowable_buffer_.assign(fixed_buffer_, fixed_buffer_used_size_);
            }
            glowable_buffer_ += c;
        }
    }

    Stream &strm_;
    char *fixed_buffer_;
    const size_t fixed_buffer_size_;
    size_t fixed_buffer_used_size_ = 0;
    std::string glowable_buffer_;
};

bool stream_line_reader::getline() {
    fixed_buffer_used_size_ = 0;
    glowable_buffer_.clear();

    for (size_t i = 0;; i++) {
        char byte;
        auto n = strm_.read(&byte, 1);

        if (n < 0) {
            return false;
        } else if (n == 0) {
            if (i == 0) {
                return false;
            } else {
                break;
            }
        }

        append(byte);

        if (byte == '\n') { break; }
    }

    return true;
}

#line 171 "src/firmwareexe/httplib_small_w17.cpp"

} // namespace detail

class Server {
public:
    using Handler = std::function<void(const Request &, Response &)>;
    using HandlerWithContentReader = std::function<void(const Request &, Response &, const ContentReader &)>;
    using Handlers = std::vector<std::pair<std::unique_ptr<detail::MatcherBase>, Handler>>;
    using HandlersForContentReader = std::vector<std::pair<std::unique_ptr<detail::MatcherBase>, HandlerWithContentReader>>;

    char pad_[132];
    Handlers post_handlers_;

    Server &Post(const std::string &pattern, Handler handler);
    bool dispatch_request(Request &req, Response &res, const Handlers &handlers) const;
    bool dispatch_request_for_content_reader(Request &req, Response &res,
                                             ContentReader content_reader,
                                             const HandlersForContentReader &handlers) const;
};

// 0x0020b844 (122 B)
Server &Server::Post(const std::string &pattern, Handler handler) {
    if (pattern.find("/:") != std::string::npos) {
        post_handlers_.emplace_back(
            std::unique_ptr<detail::MatcherBase>(new detail::PathParamsMatcher(pattern)),
            handler);
    } else {
        post_handlers_.emplace_back(
            detail::make_unique<detail::RegexMatcher>(pattern),
            handler);
    }
    return *this;
}

// 0x001e8440 (66 B)
bool Server::dispatch_request(Request &req, Response &res, const Handlers &handlers) const {
    for (const auto &x : handlers) {
        const auto &matcher = x.first;
        const auto &handler = x.second;
        if (matcher->match(req)) {
            handler(req, res);
            return true;
        }
    }
    return false;
}

// 0x001e7a88 (78 B)
bool Server::dispatch_request_for_content_reader(Request &req, Response &res,
                                                 ContentReader content_reader,
                                                 const HandlersForContentReader &handlers) const {
    for (const auto &x : handlers) {
        const auto &matcher = x.first;
        const auto &handler = x.second;
        if (matcher->match(req)) {
            handler(req, res, content_reader);
            return true;
        }
    }
    return false;
}

} // namespace httplib

// Verified match (1 total: 1 RELOC)
// ADDRESS: FIRMWAREEXE 0x001f7dc8
// SYMBOL: _ZN7httplib6detail16parse_query_textERKSsRSt8multimapISsSsSt4lessISsESaISt4pairIS1_SsEEE
static void _anchor_001f7dc8() {}
