#include <string>
#include <vector>

namespace ffupserver {
class UpdateServerImpl {
public:
    static std::vector<std::string> httpHeaders;
};
}

std::vector<std::string> ffupserver::UpdateServerImpl::httpHeaders;

// ADDRESS: FIRMWAREEXE 0x002cef98
// SYMBOL: _GLOBAL__sub_I__ZN10ffupserver16UpdateServerImpl11httpHeadersE
static void _sub_i_anchor() {}
