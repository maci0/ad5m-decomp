// Wave 18 (-O0):
//   __static_initialization_and_destruction_0(int, int) (0x002cef50, 72 B)
//   Standalone TU with NO <iostream> so only httpHeaders (.bss 0x6a2cc8) is constructed.

#include <string>
#include <vector>

namespace ffupserver { struct UpdateServerImpl { static std::vector<std::string> httpHeaders; }; } std::vector<std::string> ffupserver::UpdateServerImpl::httpHeaders;

// ADDRESS: FIRMWAREEXE 0x002cef50
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
static void _anchor_002cef50()
{
    (void)&ffupserver::UpdateServerImpl::httpHeaders;
}
