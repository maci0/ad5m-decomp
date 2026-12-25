// Wave 45 stl-vec-char-w45: 0x001e7e64 (134 B) std::vector<char>::_M_default_append(unsigned int).part.*
// Base cflags: -std=c++11 -march=armv7-a -mtune=cortex-a9 -mfloat-abi=soft -mfpu=vfpv3-d16 -mthumb -mtls-dialect=gnu -O2 -pthread

#include <vector>

void _w45_vc1(std::vector<char> &v, unsigned int n) { v.resize(n); }
void _w45_vc2(std::vector<char> &v, unsigned int n) { v.resize(v.size() + n); }
void _w45_vc3(std::vector<char> &v) { v.resize(16); }
void _w45_vc4(std::vector<char> &v) { v.resize(64); }

// ADDRESS: FIRMWAREEXE 0x001e7e64
// SYMBOL: _ZNSt6vectorIcSaIcEE17_M_default_appendEj.part.20
static void _anchor_001e7e64() {}
