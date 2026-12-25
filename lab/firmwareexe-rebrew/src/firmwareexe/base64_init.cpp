#include <iostream>
#include <string>

static const std::string g_Base64Chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// ADDRESS: FIRMWAREEXE 0x00038804
// SYMBOL: _GLOBAL__sub_I__Z12base64EncodePKhjRSs
void base64Encode(const unsigned char *bytes_to_encode, unsigned int in_len, std::string &ret) {
    (void)bytes_to_encode;
    (void)in_len;
    ret = g_Base64Chars;
}
