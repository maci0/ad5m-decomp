// Wave 18 (-O0):
//   __static_initialization_and_destruction_0(int, int) (0x002cef50, 72 B)
//   Standalone TU with NO <iostream> so only s_vec is constructed.

#include <string>
#include <vector>

static std::vector<std::string> s_vec;

// ADDRESS: FIRMWAREEXE 0x002cef50
// SYMBOL: _Z41__static_initialization_and_destruction_0ii
static void _anchor_002cef50()
{
    (void)&s_vec;
}
