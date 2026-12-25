#include <iostream>
#include <string>

class CloudClient {
public:
    CloudClient(const std::string &a, int b, long c);
};

// ADDRESS: FIRMWAREEXE 0x002c9fe0
// SYMBOL: _GLOBAL__sub_I__ZN11CloudClientC2ERKSsil
CloudClient::CloudClient(const std::string &a, int b, long c) {
    (void)a; (void)b; (void)c;
}
