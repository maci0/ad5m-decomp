#include <iostream>
#include <string>

class Serial {
public:
    Serial(const std::string &a, const std::string &b, const std::string &c);
};

// ADDRESS: FIRMWAREEXE 0x0003605c
// SYMBOL: _GLOBAL__sub_I__ZN6SerialC2ERKSsS1_S1_
Serial::Serial(const std::string &a, const std::string &b, const std::string &c) {
    (void)a;
    (void)b;
    (void)c;
}
