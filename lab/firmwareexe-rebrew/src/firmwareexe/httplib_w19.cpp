// Wave 19 cpp-httplib 0.14.3 sweep
// Cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cctype>
#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>
#include <list>
#include <map>
#include <memory>
#include <mutex>
#include <random>
#include <set>
#include <string>
#include <thread>
#include <utility>
#include <vector>

// .rodata anchor so __PRETTY_FUNCTION__ isn't at .rodata+0
static const char _rodata_anchor_httplib_w19[16] = "httplib_w19";
extern "C" const char *_get_rodata_anchor_httplib_w19() {
    return _rodata_anchor_httplib_w19;
}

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

} // namespace detail

using Headers = std::multimap<std::string, std::string, detail::ci>;
using Params = std::multimap<std::string, std::string>;

class Stream {
public:
    virtual ~Stream();
    virtual bool is_readable() const;
    virtual bool is_writable() const;
    virtual ssize_t read(char *ptr, size_t size);
    virtual ssize_t write(const char *ptr, size_t size);
};

struct Request {
    std::string method;
    std::string path;
    Headers headers;
    std::string body;
    char pad_matches_[16];
    std::string version;
    std::string target;
    Params params;
};

namespace detail {

inline bool is_hex(char c, int &v) {
    if (0x20 <= c && isdigit(c)) {
        v = c - '0';
        return true;
    } else if ('A' <= c && c <= 'F') {
        v = c - 'A' + 10;
        return true;
    } else if ('a' <= c && c <= 'f') {
        v = c - 'a' + 10;
        return true;
    }
    return false;
}

inline bool from_hex_to_i(const std::string &s, size_t i, size_t cnt, int &val) {
    if (i >= s.size()) { return false; }

    val = 0;
    for (; cnt; i++, cnt--) {
        if (!s[i]) { return false; }
        auto v = 0;
        if (is_hex(s[i], v)) {
            val = val * 16 + v;
        } else {
            return false;
        }
    }
    return true;
}

inline size_t to_utf8(int code, char *buff) {
    if (code < 0x0080) {
        buff[0] = (code & 0x7F);
        return 1;
    } else if (code < 0x0800) {
        buff[0] = static_cast<char>(0xC0 | ((code >> 6) & 0x1F));
        buff[1] = static_cast<char>(0x80 | (code & 0x3F));
        return 2;
    } else if (code < 0xD800) {
        buff[0] = static_cast<char>(0xE0 | ((code >> 12) & 0xF));
        buff[1] = static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        buff[2] = static_cast<char>(0x80 | (code & 0x3F));
        return 3;
    } else if (code < 0xE000) {
        return 0;
    } else if (code < 0x10000) {
        buff[0] = static_cast<char>(0xE0 | ((code >> 12) & 0xF));
        buff[1] = static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        buff[2] = static_cast<char>(0x80 | (code & 0x3F));
        return 3;
    } else if (code < 0x110000) {
        buff[0] = static_cast<char>(0xF0 | ((code >> 18) & 0x7));
        buff[1] = static_cast<char>(0x80 | ((code >> 12) & 0x3F));
        buff[2] = static_cast<char>(0x80 | ((code >> 6) & 0x3F));
        buff[3] = static_cast<char>(0x80 | (code & 0x3F));
        return 4;
    }
    return 0;
}

inline std::string decode_url(const std::string &s, bool convert_plus_to_space) {
    std::string result;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 1 < s.size()) {
            if (s[i + 1] == 'u') {
                auto val = 0;
                if (from_hex_to_i(s, i + 2, 4, val)) {
                    char buff[4];
                    size_t len = to_utf8(val, buff);
                    if (len > 0) { result.append(buff, len); }
                    i += 5;
                } else {
                    result += s[i];
                }
            } else {
                auto val = 0;
                if (from_hex_to_i(s, i + 1, 2, val)) {
                    result += static_cast<char>(val);
                    i += 2;
                } else {
                    result += s[i];
                }
            }
        } else if (convert_plus_to_space && s[i] == '+') {
            result += ' ';
        } else {
            result += s[i];
        }
    }
    return result;
}

inline bool is_space_or_tab(char c) { return c == ' ' || c == '\t'; }

inline std::pair<size_t, size_t> trim(const char *b, const char *e, size_t left,
                                      size_t right) {
    while (b + left < e && is_space_or_tab(b[left])) {
        left++;
    }
    while (right > 0 && is_space_or_tab(b[right - 1])) {
        right--;
    }
    return std::make_pair(left, right);
}

inline void split(const char *b, const char *e, char d,
                  std::function<void(const char *, const char *)> fn) {
    size_t i = 0;
    size_t beg = 0;

    while (e ? (b + i < e) : (b[i] != '\0')) {
        if (b[i] == d) {
            auto r = trim(b, e, beg, i);
            if (r.first < r.second) { fn(&b[r.first], &b[r.second]); }
            beg = i + 1;
        }
        i++;
    }

    if (i) {
        auto r = trim(b, e, beg, i);
        if (r.first < r.second) { fn(&b[r.first], &b[r.second]); }
    }
}

class stream_line_reader {
public:
    stream_line_reader(Stream &strm, char *fixed_buffer, size_t fixed_buffer_size)
        : strm_(strm), fixed_buffer_(fixed_buffer),
          fixed_buffer_size_(fixed_buffer_size) {}

    const char *ptr() const {
        if (glowable_buffer_.empty()) {
            return fixed_buffer_;
        } else {
            return glowable_buffer_.data();
        }
    }

    size_t size() const {
        if (glowable_buffer_.empty()) {
            return fixed_buffer_used_size_;
        } else {
            return glowable_buffer_.size();
        }
    }

    bool end_with_crlf() const {
        auto end = ptr() + size();
        return size() >= 2 && end[-2] == '\r' && end[-1] == '\n';
    }

    bool getline();

private:
#line 2546 "../source/httplib/httplib.h"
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

#line 256 "src/firmwareexe/httplib_w19.cpp"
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

inline bool parse_header(const char *beg, const char *end,
                         std::function<void(std::string &&, std::string &&)> fn) {
    // Skip trailing spaces and tabs.
    while (beg < end && is_space_or_tab(end[-1])) {
        end--;
    }

    auto p = beg;
    while (p < end && *p != ':') {
        p++;
    }

    auto name = std::string(beg, p);
    if (name.empty()) { return false; }

    auto key_end = p;

    if (p == end) { return false; }

    p++; // skip ':'

    while (p < end && is_space_or_tab(*p)) {
        p++;
    }

    if (p < end) {
        auto key = std::string(beg, key_end);
        auto val = std::string(p, end);
        fn(std::move(key), std::move(val));
        return true;
    }

    return false;
}

// UNPROMOTED: 0x001faf38 (834 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6detail12read_headersERNS_6StreamERSt8multimapISsSsNS0_2ciESaISt4pairIKSsSsEEE
bool read_headers(Stream &strm, Headers &headers) {
    const auto bufsiz = 2048;
    char buf[bufsiz];
    stream_line_reader line_reader(strm, buf, bufsiz);

    for (;;) {
        if (!line_reader.getline()) { return false; }

        // Check if the line ends with CRLF.
        auto line_terminator_len = 2;
        if (line_reader.end_with_crlf()) {
            // Blank line indicates end of headers.
            if (line_reader.size() == 2) { break; }
        } else {
            // Skip invalid line.
            line_terminator_len = 1;
            if (line_reader.size() == 1) { break; }
        }

        // Exclude line terminator
        auto end = line_reader.ptr() + line_reader.size() - line_terminator_len;

        auto beg = line_reader.ptr();
        while (beg < end && is_space_or_tab(end[-1])) {
            end--;
        }
        auto p = beg;
        while (p < end && *p != ':') {
            p++;
        }
        if (p == end) { continue; }
        auto key_end = p;
        p++; // skip ':'
        while (p < end && is_space_or_tab(*p)) {
            p++;
        }
        if (p < end) {
            auto key = std::string(beg, key_end);
            if (key == "Location") {
                auto val = decode_url(std::string(p, end), false);
                headers.emplace(std::move(key), std::move(val));
            } else {
                auto val = std::string(p, end);
                headers.emplace(std::move(key), std::move(val));
            }
        }
    }

    return true;
}

inline void parse_query_text(const std::string &s, Params &params) {
    std::set<std::string> cache;
    split(s.data(), s.data() + s.size(), '&', [&](const char *b, const char *e) {
        std::string key;
        std::string val;
        split(b, e, '=', [&](const char *b2, const char *e2) {
            if (key.empty()) {
                key.assign(b2, e2);
            } else {
                val.assign(b2, e2);
            }
        });
        if (!key.empty() && cache.find(key) == cache.end()) {
            cache.insert(key);
            params.emplace(decode_url(key, true), decode_url(val, true));
        }
    });
}

// UNPROMOTED: 0x001fc9d4 (1316 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6detail28make_multipart_data_boundaryEv
inline std::string make_multipart_data_boundary() {
    static const char data[] =
        "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";

    std::random_device seed_gen;
    std::seed_seq seed_sequence{seed_gen(), seed_gen(), seed_gen(), seed_gen()};
    std::mt19937 engine(seed_sequence);

    std::string result = "--cpp-httplib-multipart-data-";

    for (auto i = 0; i < 16; i++) {
        result += data[engine() % (sizeof(data) - 1)];
    }

    return result;
}

} // namespace detail

class Server {
public:
    bool parse_request_line(const char *s, Request &req) const;
    bool process_and_close_socket(int sock);
    bool process_request(Stream &strm, bool close_connection,
                         bool &connection_closed,
                         const std::function<void(Request &)> &setup_request);

private:
    char pad_[20];
    std::atomic<bool> is_running_{false};
    size_t keep_alive_max_count_ = 5;
    time_t keep_alive_timeout_sec_ = 5;
    time_t read_timeout_sec_ = 5;
    time_t read_timeout_usec_ = 0;
    time_t write_timeout_sec_ = 5;
    time_t write_timeout_usec_ = 0;
};

// UNPROMOTED: 0x001fa21c (834 B)
// UNPROMOTED_SYMBOL: _ZNK7httplib6Server18parse_request_lineEPKcRNS_7RequestE
bool Server::parse_request_line(const char *s, Request &req) const {
    auto len = strlen(s);
    if (len < 2 || s[len - 2] != '\r' || s[len - 1] != '\n') { return false; }
    len -= 2;

    {
        size_t count = 0;

        detail::split(s, s + len, ' ', [&](const char *b, const char *e) {
            switch (count) {
            case 0: req.method = std::string(b, e); break;
            case 1: req.target = std::string(b, e); break;
            case 2: req.version = std::string(b, e); break;
            default: break;
            }
            count++;
        });

        if (count != 3) { return false; }
    }

    static const std::set<std::string> methods{
        "GET", "HEAD", "POST", "PUT", "DELETE",
        "CONNECT", "OPTIONS", "TRACE", "PATCH", "PRI"};

    if (methods.find(req.method) == methods.end()) { return false; }

    if (req.version != "HTTP/1.1" && req.version != "HTTP/1.0") { return false; }

    // Skip URL fragment
    for (size_t i = 0; i < req.target.size(); i++) {
        if (req.target[i] == '#') {
            req.target.erase(i);
            break;
        }
    }

    size_t count = 0;
    detail::split(req.target.data(), req.target.data() + req.target.size(), '?',
                  [&](const char *b, const char *e) {
                      switch (count) {
                      case 0:
                          req.path = detail::decode_url(std::string(b, e), false);
                          break;
                      case 1:
                          if (e - b > 0) {
                              detail::parse_query_text(std::string(b, e), req.params);
                          }
                          break;
                      default: break;
                      }
                      count++;
                  });

    return count <= 2;
}

using socket_t = int;

namespace detail {

class SocketStream : public Stream {
public:
    SocketStream(socket_t sock, time_t read_timeout_sec,
                 time_t read_timeout_usec, time_t write_timeout_sec,
                 time_t write_timeout_usec)
        : sock_(sock), read_timeout_sec_(read_timeout_sec),
          read_timeout_usec_(read_timeout_usec),
          write_timeout_sec_(write_timeout_sec),
          write_timeout_usec_(write_timeout_usec) {}
    ~SocketStream() override = default;
    bool is_readable() const override;
    bool is_writable() const override;
    ssize_t read(char *ptr, size_t size) override;
    ssize_t write(const char *ptr, size_t size) override;

private:
    socket_t sock_;
    time_t read_timeout_sec_;
    time_t read_timeout_usec_;
    time_t write_timeout_sec_;
    time_t write_timeout_usec_;
    std::vector<char> read_buff_;
    size_t read_buff_off_ = 0;
    size_t read_buff_content_size_ = 0;
};

inline int select_read(socket_t sock, time_t sec, time_t usec) {
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(sock, &fds);

    timeval tv;
    tv.tv_sec = static_cast<long>(sec);
    tv.tv_usec = static_cast<decltype(tv.tv_usec)>(usec);

    return select(static_cast<int>(sock + 1), &fds, nullptr, nullptr, &tv);
}

template <typename T>
inline bool process_server_socket_core(const std::atomic<bool> &svr_running,
                                       socket_t sock,
                                       size_t keep_alive_max_count,
                                       time_t keep_alive_timeout_sec,
                                       T callback) {
    assert(keep_alive_max_count > 0);
    auto ret = false;
    auto count = keep_alive_max_count;
    while (svr_running && count > 0 &&
           select_read(sock, keep_alive_timeout_sec, 0) > 0) {
        auto last_connection = count == 1;
        auto connection_close = false;
        ret = callback(last_connection, connection_close);
        if (!ret || connection_close) { break; }
        count--;
    }
    return ret;
}

template <typename T>
inline bool process_server_socket(const std::atomic<bool> &svr_running,
                                  socket_t sock, size_t keep_alive_max_count,
                                  time_t keep_alive_timeout_sec,
                                  time_t read_timeout_sec,
                                  time_t read_timeout_usec,
                                  time_t write_timeout_sec,
                                  time_t write_timeout_usec, T callback) {
    return process_server_socket_core(
        svr_running, sock, keep_alive_max_count, keep_alive_timeout_sec,
        [&](bool close_connection, bool &connection_closed) {
            SocketStream strm(sock, read_timeout_sec, read_timeout_usec,
                              write_timeout_sec, write_timeout_usec);
            return callback(strm, close_connection, connection_closed);
        });
}

} // namespace detail

// UNPROMOTED: 0x0020e05c (548 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6Server24process_and_close_socketEi
bool Server::process_and_close_socket(socket_t sock) {
    auto ret = detail::process_server_socket(
        is_running_, sock, keep_alive_max_count_, keep_alive_timeout_sec_,
        read_timeout_sec_, read_timeout_usec_, write_timeout_sec_,
        write_timeout_usec_,
        [this](Stream &strm, bool close_connection, bool &connection_closed) {
            return process_request(strm, close_connection, connection_closed,
                                   nullptr);
        });
    close(sock);
    return ret;
}

} // namespace httplib

// Exported instantiation triggers
extern "C" void _w19_emit_templates(httplib::Stream &strm,
                                    httplib::Headers &hdrs,
                                    const httplib::Server &srv,
                                    httplib::Request &req) {
    (void)httplib::detail::make_multipart_data_boundary();
    (void)httplib::detail::read_headers(strm, hdrs);
    (void)srv.parse_request_line("", req);
    // Second caller for split/decode_url
    httplib::detail::split(nullptr, nullptr, ' ',
                           [](const char *, const char *) {});
    (void)httplib::detail::decode_url(req.path, false);
}

// ADDRESS: FIRMWAREEXE 0x001fc9d4
// SYMBOL: _ZN7httplib6detail28make_multipart_data_boundaryEv
static void _anchor_001fc9d4() {}
// UNPROMOTED: 0x001faf38 (834 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6detail12read_headersERNS_6StreamERSt8multimapISsSsNS0_2ciESaISt4pairIKSsSsEEE
static void _anchor_001faf38() {}
// ADDRESS: FIRMWAREEXE 0x001fa21c
// SYMBOL: _ZNK7httplib6Server18parse_request_lineEPKcRNS_7RequestE
static void _anchor_001fa21c() {}
// ADDRESS: FIRMWAREEXE 0x001fadd4
// SYMBOL: _ZNSt17_Function_handlerIFvPKcS1_EZNK7httplib6Server18parse_request_lineES1_RNS3_7RequestEEUlS1_S1_E0_E9_M_invokeERKSt9_Any_dataS1_S1_
static void _anchor_001fadd4() {}
