// Reconstruction of TU 1045 (0x9ab340..0x9ab543, 5 functions) by o55-weap-1.
// No source-path string; the TU precedes ndlib/net/entitlements.cpp (TU 1046).  Module ndlib/net
// (tu_modules.csv, neighbour interpolation).  The ndlib per-TU helper pair, then three stubs that
// return 0 (compiled-out net features [I]); 0x9ab530 also clears +0x04 of its argument (callers
// sub_0361390, sub_03b55b0).  The empty functions have no references: parameters UNRESOLVED.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"

// @func 0x009ab340 sym=_ZL11sub_09ab340PcmPKcz
// @func 0x009ab400 sym=_ZL11sub_09ab400PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09ab340, sub_09ab400)

// @func 0x009ab520
int sub_09ab520()
{
    return 0;
}

// @func 0x009ab530
int sub_09ab530(uint32_t* p)
{
    p[1] = 0;
    return 0;
}

// @func 0x009ab540
int sub_09ab540()
{
    return 0;
}
