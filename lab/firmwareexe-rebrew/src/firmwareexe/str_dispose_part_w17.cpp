#include <string>

void _emit_str_dispose_helper(std::string &s) {
    s.clear();
}

void _emit_str_dispose_a(std::string a, std::string b) {
    if (a.size() > 10) {
        std::string c = a + b;
        _emit_str_dispose_helper(c);
    }
    if (b.size() > 20) {
        std::string d = b + a;
        _emit_str_dispose_helper(d);
    }
}

void _emit_str_dispose_b(std::string *arr, int n) {
    for (int i = 0; i < n; ++i) {
        std::string tmp = arr[i];
        if (tmp.empty()) continue;
        _emit_str_dispose_helper(tmp);
    }
}

// Verified RELOC matches via _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
// (68 B uses -O2 -fno-reorder-blocks; 70 B uses plain -O2)

// ADDRESS: FIRMWAREEXE 0x000325e4
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000325e4() {}

// ADDRESS: FIRMWAREEXE 0x00032628
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032628() {}

// ADDRESS: FIRMWAREEXE 0x0003266c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0003266c() {}

// ADDRESS: FIRMWAREEXE 0x000326b0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000326b0() {}

// ADDRESS: FIRMWAREEXE 0x000326f4
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000326f4() {}

// ADDRESS: FIRMWAREEXE 0x00032738
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032738() {}

// ADDRESS: FIRMWAREEXE 0x0003277c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0003277c() {}

// ADDRESS: FIRMWAREEXE 0x000327c0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000327c0() {}

// ADDRESS: FIRMWAREEXE 0x00032804
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032804() {}

// ADDRESS: FIRMWAREEXE 0x00032848
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032848() {}

// ADDRESS: FIRMWAREEXE 0x000328d0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000328d0() {}

// ADDRESS: FIRMWAREEXE 0x00032914
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032914() {}

// ADDRESS: FIRMWAREEXE 0x00032958
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032958() {}

// ADDRESS: FIRMWAREEXE 0x0003299c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0003299c() {}

// ADDRESS: FIRMWAREEXE 0x000329e0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000329e0() {}

// ADDRESS: FIRMWAREEXE 0x00032a24
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032a24() {}

// ADDRESS: FIRMWAREEXE 0x00032a68
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032a68() {}

// ADDRESS: FIRMWAREEXE 0x00032aac
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032aac() {}

// ADDRESS: FIRMWAREEXE 0x00032b78
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032b78() {}

// ADDRESS: FIRMWAREEXE 0x00032cfc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032cfc() {}

// ADDRESS: FIRMWAREEXE 0x00032d40
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032d40() {}

// ADDRESS: FIRMWAREEXE 0x00032d84
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032d84() {}

// ADDRESS: FIRMWAREEXE 0x00032dc8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032dc8() {}

// ADDRESS: FIRMWAREEXE 0x00032e0c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032e0c() {}

// ADDRESS: FIRMWAREEXE 0x00032e50
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032e50() {}

// ADDRESS: FIRMWAREEXE 0x00032e94
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032e94() {}

// ADDRESS: FIRMWAREEXE 0x00032ed8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032ed8() {}

// ADDRESS: FIRMWAREEXE 0x00032f1c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032f1c() {}

// ADDRESS: FIRMWAREEXE 0x00032f60
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032f60() {}

// ADDRESS: FIRMWAREEXE 0x00032fa4
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032fa4() {}

// ADDRESS: FIRMWAREEXE 0x00032fe8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00032fe8() {}

// ADDRESS: FIRMWAREEXE 0x00067808
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00067808() {}

// ADDRESS: FIRMWAREEXE 0x00099994
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00099994() {}

// ADDRESS: FIRMWAREEXE 0x000aa47c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000aa47c() {}

// ADDRESS: FIRMWAREEXE 0x000b5290
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000b5290() {}

// ADDRESS: FIRMWAREEXE 0x000d3748
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000d3748() {}

// ADDRESS: FIRMWAREEXE 0x000dc630
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000dc630() {}

// ADDRESS: FIRMWAREEXE 0x000ec1fc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000ec1fc() {}

// ADDRESS: FIRMWAREEXE 0x000f983c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_000f983c() {}

// ADDRESS: FIRMWAREEXE 0x001020a8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001020a8() {}

// ADDRESS: FIRMWAREEXE 0x0015eeb8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0015eeb8() {}

// ADDRESS: FIRMWAREEXE 0x0016caf8
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0016caf8() {}

// ADDRESS: FIRMWAREEXE 0x0019b548
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0019b548() {}

// ADDRESS: FIRMWAREEXE 0x001a8ebc
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001a8ebc() {}

// ADDRESS: FIRMWAREEXE 0x001b0988
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001b0988() {}

// ADDRESS: FIRMWAREEXE 0x001d565c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001d565c() {}

// ADDRESS: FIRMWAREEXE 0x001de8a0
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001de8a0() {}

// ADDRESS: FIRMWAREEXE 0x001e7e1c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_001e7e1c() {}

// ADDRESS: FIRMWAREEXE 0x00230e18
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_00230e18() {}

// ADDRESS: FIRMWAREEXE 0x0027038c
// SYMBOL: _ZNSs4_Rep10_M_disposeERKSaIcE.part.0
static void _anchor_0027038c() {}

