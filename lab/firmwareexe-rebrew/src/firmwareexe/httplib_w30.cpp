// Wave 30 cpp-httplib 0.14.3 sweep
// Cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread
#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <sys/socket.h>
#include <utility>
#include <vector>

// .rodata anchor so string literals aren't placed at .rodata+0
static const char _rodata_anchor_httplib_w30[16] = "httplib_w30";
extern "C" const char *_get_rodata_anchor_httplib_w30() {
    return _rodata_anchor_httplib_w30;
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
using Params = std::multimap<std::string, std::string>;
using Range = std::pair<ssize_t, ssize_t>;
using Ranges = std::vector<Range>;

struct MultipartFormData {
    std::string name;
    std::string content;
    std::string filename;
    std::string content_type;
};

using MultipartFormDataMap = std::multimap<std::string, MultipartFormData>;

class Stream {
public:
    virtual ~Stream();
    virtual bool is_readable() const;
    virtual bool is_writable() const;
    virtual ssize_t read(char *ptr, size_t size);
    virtual ssize_t write(const char *ptr, size_t size);

    template <typename... Args>
    ssize_t write_format(const char *fmt, const Args &...args);
};

template <typename... Args>
ssize_t Stream::write_format(const char *fmt, const Args &...args) {
    const auto bufsiz = 2048;
    std::array<char, bufsiz> buf{};
    auto sn = snprintf(buf.data(), buf.size() - 1, fmt, args...);
    if (sn <= 0) { return sn; }
    auto n = static_cast<size_t>(sn);
    if (n >= buf.size() - 1) {
        std::vector<char> glowable_buf(buf.size());
        while (n >= glowable_buf.size() - 1) {
            glowable_buf.resize(glowable_buf.size() * 2);
            n = static_cast<size_t>(
                snprintf(&glowable_buf[0], glowable_buf.size() - 1, fmt, args...));
        }
        return write(&glowable_buf[0], n);
    }
    return write(buf.data(), n);
}

struct Request {
    std::string method;
    std::string path;
    Headers headers;
    std::string body;
    std::string remote_addr;
    int remote_port = -1;
    std::string local_addr;
    int local_port = -1;
    std::string version;
    std::string target;
    Params params;
    MultipartFormDataMap files;
    Ranges ranges;

    std::string get_header_value(const std::string &key, size_t id = 0) const;
};

struct Response {
    std::string version;
    int status = -1;
    std::string reason;
    Headers headers;
    std::string body;

    void set_header(const std::string &key, const std::string &val);
};

// ADDRESS: FIRMWAREEXE 0x001f36c8
// SYMBOL: _ZN7httplib22default_socket_optionsEi
void default_socket_options(int sock) {
    int yes = 1;
#ifdef SO_REUSEPORT
    setsockopt(sock, SOL_SOCKET, SO_REUSEPORT, reinterpret_cast<void *>(&yes),
               sizeof(yes));
#else
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<void *>(&yes),
               sizeof(yes));
#endif
}

// ADDRESS: FIRMWAREEXE 0x001f9e74
// SYMBOL: _ZN7httplib8Response10set_headerERKSsS2_
void Response::set_header(const std::string &key, const std::string &val) {
    if (!detail::has_crlf(key) && !detail::has_crlf(val)) {
        headers.emplace(key, val);
    }
}

inline const char *get_header_value_def(const Headers &headers,
                                        const std::string &key, size_t id,
                                        const char *def) {
    auto rng = headers.equal_range(key);
    auto it = rng.first;
    std::advance(it, static_cast<ssize_t>(id));
    if (it != rng.second) { return it->second.c_str(); }
    return def;
}

// ADDRESS: FIRMWAREEXE 0x001f7a44
// SYMBOL: _ZNK7httplib7Request16get_header_valueERKSsj
std::string Request::get_header_value(const std::string &key, size_t id) const {
    return get_header_value_def(headers, key, id, "");
}

namespace detail {

// ADDRESS: FIRMWAREEXE 0x001f5d04
// SYMBOL: _ZN7httplib6detail23trim_double_quotes_copyERKSs
std::string trim_double_quotes_copy(const std::string &s) {
    if (s.length() >= 2 && s.front() == '"' && s.back() == '"') {
        return s.substr(1, s.size() - 2);
    }
    return s;
}

// ADDRESS: FIRMWAREEXE 0x001f5ef0
// SYMBOL: _ZN7httplib6detail27get_range_offset_and_lengthERKNS_7RequestEjj
std::pair<size_t, size_t>
get_range_offset_and_length(const Request &req, size_t content_length,
                            size_t index) {
    auto r = req.ranges[index];

    if (r.first == -1 && r.second == -1) {
        return std::make_pair(0, content_length);
    }

    auto slen = static_cast<ssize_t>(content_length);

    if (r.first == -1) {
        r.first = (std::max)(static_cast<ssize_t>(0), slen - r.second);
        r.second = slen - 1;
    }

    if (r.second == -1) { r.second = slen - 1; }

    return std::make_pair(r.first, r.second - r.first + 1);
}

// ADDRESS: FIRMWAREEXE 0x001f5e20
// SYMBOL: _ZN7httplib6detail24skip_content_with_lengthERNS_6StreamEy
void skip_content_with_length(Stream &strm, uint64_t len) {
    char buf[4096];
    uint64_t r = 0;
    while (r < len) {
        auto read_len = static_cast<size_t>(len - r);
        auto n = strm.read(buf, (std::min)(read_len, sizeof(buf)));
        if (n <= 0) { break; }
        r += static_cast<uint64_t>(n);
    }
}

// ADDRESS: FIRMWAREEXE 0x001f6918
// SYMBOL: _ZN7httplib6detail13write_headersERNS_6StreamERKSt8multimapISsSsNS0_2ciESaISt4pairIKSsSsEEE
ssize_t write_headers(Stream &strm, const Headers &headers) {
    ssize_t write_len = 0;
    for (const auto &x : headers) {
        auto len = strm.write_format("%s: %s\r\n", x.first.c_str(),
                                     x.second.c_str());
        if (len < 0) { return len; }
        write_len += len;
    }
    auto len = strm.write("\r\n", 2);
    if (len < 0) { return len; }
    write_len += len;
    return write_len;
}

// UNPROMOTED: 0x001f5940 (152 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6detail13from_i_to_hexEj
std::string from_i_to_hex(size_t n) {
    static const auto charset = "0123456789abcdef";
    std::string ret;
    do {
        ret = charset[n & 15] + ret;
        n >>= 4;
    } while (n > 0);
    return ret;
}

} // namespace detail

} // namespace httplib
