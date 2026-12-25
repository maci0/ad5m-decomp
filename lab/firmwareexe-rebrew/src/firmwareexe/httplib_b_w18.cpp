// Wave 18 cpp-httplib 0.14.3 sweep (part B)
// Cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread
#include <algorithm>
#include <cassert>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>

namespace httplib {

class Stream {
public:
    virtual ~Stream();
    virtual bool is_readable() const;
    virtual bool is_writable() const;
    virtual ssize_t read(char *ptr, size_t size);
    virtual ssize_t write(const char *ptr, size_t size);
};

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
        // D800 - DFFF is invalid...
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

    // NOTREACHED
    return 0;
}

// ADDRESS: FIRMWAREEXE 0x001f59d8
// SYMBOL: _ZN7httplib6detail10decode_urlERKSsb
std::string decode_url(const std::string &s, bool convert_plus_to_space) {
    std::string result;

    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '%' && i + 1 < s.size()) {
            if (s[i + 1] == 'u') {
                auto val = 0;
                if (from_hex_to_i(s, i + 2, 4, val)) {
                    // 4 digits Unicode codes
                    char buff[4];
                    size_t len = to_utf8(val, buff);
                    if (len > 0) { result.append(buff, len); }
                    i += 5; // 'u0000'
                } else {
                    result += s[i];
                }
            } else {
                auto val = 0;
                if (from_hex_to_i(s, i + 1, 2, val)) {
                    // 2 digits hex codes
                    result += static_cast<char>(val);
                    i += 2; // '00'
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

// UNPROMOTED: 0x001f5d3c (226 B)
// UNPROMOTED_SYMBOL: _ZN7httplib6detail18stream_line_reader7getlineEv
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

#line 195 "src/firmwareexe/httplib_b_w18.cpp"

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

inline std::string trim_copy(const std::string &s) {
    auto r = trim(s.data(), s.data() + s.size(), 0, s.size());
    return s.substr(r.first, r.second - r.first);
}

// ADDRESS: FIRMWAREEXE 0x001f65a0
// SYMBOL: _ZN7httplib6detail5splitEPKcS2_cSt8functionIFvS2_S2_EE
void split(const char *b, const char *e, char d,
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

inline bool is_field_name(const std::string &s) {
    if (s.empty()) { return false; }
    for (auto c : s) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

inline bool is_field_value(const std::string &s) {
    for (auto c : s) {
        if (c == '\r' || c == '\n') { return false; }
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
    if (!is_field_name(name)) { return false; }

    if (p == end) { return false; }

    auto key_end = p;

    if (*p++ != ':') { return false; }

    while (p < end && is_space_or_tab(*p)) {
        p++;
    }

    if (p < end) {
        auto key = std::string(beg, key_end);
        auto val = trim_copy(std::string(p, end));
        if (!is_field_value(val)) { return false; }
        fn(std::move(key), std::move(val));
        return true;
    }

    // Header field value can be empty
    fn(std::string(beg, key_end), std::string());
    return true;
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

        parse_header(line_reader.ptr(), end,
                     [&](std::string &&key, std::string &&val) {
                         headers.emplace(std::move(key), std::move(val));
                     });
    }

    return true;
}

} // namespace detail
} // namespace httplib
