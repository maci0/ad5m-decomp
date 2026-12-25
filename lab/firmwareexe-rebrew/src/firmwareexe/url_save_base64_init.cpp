#include <iostream>
#include <string>

namespace UrlSaveBase64 {
extern const std::string g_Base64Chars;
const std::string g_Base64Chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";

// ADDRESS: FIRMWAREEXE 0x00038c40
// SYMBOL: _GLOBAL__sub_I__ZN13UrlSaveBase6413g_Base64CharsE
size_t _anchor() { return g_Base64Chars.size(); }
}
