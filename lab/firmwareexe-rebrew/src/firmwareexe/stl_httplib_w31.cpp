// Wave 31 stl-httplib-small-w31
// Cflags: -std=c++11 -O2 -mthumb -mfloat-abi=soft -pthread
#include <cassert>
#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <sys/types.h>
#include <vector>

// --- 1. std::vector<std::string>::_M_emplace_back_aux<const std::string&> ---
template void std::vector<std::string>::_M_emplace_back_aux<const std::string &>(const std::string &);
// ADDRESS: FIRMWAREEXE 0x00150440
// SYMBOL: _ZNSt6vectorISsSaISsEE19_M_emplace_back_auxIJRKSsEEEvDpOT_
static void _anchor_00150440() {}

// Context helper so GCC 4.9.4 splits std::string::_Rep::_M_dispose into .part.*
void _w31_force_str_dispose(std::vector<std::string> &v, const std::string &a, const std::string &b) {
    std::string t = a;
    v.push_back(t + b);
}

// --- 2. std::operator+(std::string&&, std::string&&) ---
template std::string std::operator+(std::string &&, std::string &&);
// ADDRESS: FIRMWAREEXE 0x001d2b34
// SYMBOL: _ZStplIcSt11char_traitsIcESaIcEESbIT_T0_T1_EOS6_S7_
static void _anchor_001d2b34() {}

// --- 3. Vec2d ---
struct Vec2d {
    double x;
    double y;
    Vec2d(double x_ = 0, double y_ = 0) : x(x_), y(y_) {}
};

template void std::vector<Vec2d>::_M_emplace_back_aux<Vec2d>(Vec2d &&);
// ADDRESS: FIRMWAREEXE 0x00247714
// SYMBOL: _ZNSt6vectorI5Vec2dSaIS0_EE19_M_emplace_back_auxIIS0_EEEvDpOT_
static void _anchor_00247714() {}

// --- 4 & 5. PolarClient std::function constructors ---
namespace ssio {
class message {
public:
    class list {};
};
} // namespace ssio

class PolarClient {
public:
    void on_msg4(const std::string &, const std::shared_ptr<ssio::message> &, bool, ssio::message::list &);
    void on_msg1(const std::string &);
};

using _W31Fn4 = std::function<void(const std::string &, const std::shared_ptr<ssio::message> &, bool, ssio::message::list &)>;
using _W31B4 = decltype(std::bind(&PolarClient::on_msg4, (PolarClient *)0,
                                  std::placeholders::_1, std::placeholders::_2,
                                  std::placeholders::_3, std::placeholders::_4));
using _W31Fn1 = std::function<void(const std::string &)>;
using _W31B1 = decltype(std::bind(&PolarClient::on_msg1, (PolarClient *)0,
                                  std::placeholders::_1));

template _W31Fn4::function(_W31B4);
// ADDRESS: FIRMWAREEXE 0x0016b5dc
// SYMBOL: _ZNSt8functionIFvRKSsRKSt10shared_ptrIN4ssio7messageEEbRNS4_4listEEEC1ISt5_BindIFSt7_Mem_fnIM11PolarClientFvS1_S7_bS9_EEPSF_St12_PlaceholderILi1EESK_ILi2EESK_ILi3EESK_ILi4EEEEvEET_
static void _anchor_0016b5dc() {}

template _W31Fn1::function(_W31B1);
// ADDRESS: FIRMWAREEXE 0x0016b624
// SYMBOL: _ZNSt8functionIFvRKSsEEC2ISt5_BindIFSt7_Mem_fnIM11PolarClientFvS1_EEPS7_St12_PlaceholderILi1EEEEvEET_
static void _anchor_0016b624() {}

// --- 6. httplib::detail::stream_line_reader::getline() ---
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

class stream_line_reader {
public:
    stream_line_reader(Stream &strm, char *fixed_buffer, size_t fixed_buffer_size)
        : strm_(strm), fixed_buffer_(fixed_buffer),
          fixed_buffer_size_(fixed_buffer_size) {}

    bool getline();
    // Out-of-line second caller steers GCC 4.9.4 to split the assert tail into .part.*
    void force_append(char c);

private:
#line 2546 "../source/httplib/httplib.h"
    void append(char c) {
        if (fixed_buffer_used_size_ < fixed_buffer_size_ - 1) {
            fixed_buffer_[fixed_buffer_used_size_++] = c;
            fixed_buffer_[fixed_buffer_used_size_] = '\0';
        } else {
            if (glowable_buffer_.empty()) {
                assert(fixed_buffer_[fixed_buffer_used_size_] == '\0');
                glowable_buffer_.assign(fixed_buffer_, fixed_buffer_used_size_);
            }
            glowable_buffer_ += c;
        }
    }
#line 100 "src/firmwareexe/stl_httplib_w31.cpp"

    Stream &strm_;
    char *fixed_buffer_;
    const size_t fixed_buffer_size_;
    size_t fixed_buffer_used_size_ = 0;
    std::string glowable_buffer_;
};

void stream_line_reader::force_append(char c) {
    append(c);
}

// ADDRESS: FIRMWAREEXE 0x001f5d3c
// SYMBOL: _ZN7httplib6detail18stream_line_reader7getlineEv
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

} // namespace detail
} // namespace httplib
