// Reconstruction of TU 1067 (0x9b5ad0..0x9b5cd1, 4 functions) by o55-weap-1.
// No source-path string; module ndlib (tu_modules.csv, neighbour interpolation + library
// signature).  The ndlib per-TU helper pair, an init called by GameSystemInitInternal that hands
// the clock at +0x48 of the frame-timing block (g_1524a70.field_18) to sub_09dc4f0, and an empty
// shutdown called by GameCloseInternal.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/startup.h"      // g_1524a70
#include "unk/anim-layer.h"   // sub_09dc4f0

// @func 0x009b5ad0 sym=_ZL11sub_09b5ad0PcmPKcz
// @func 0x009b5b90 sym=_ZL11sub_09b5b90PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09b5ad0, sub_09b5b90)

// @func 0x009b5cb0
void sub_09b5cb0()
{
    sub_09dc4f0((uint8_t*)g_1524a70.field_18 + 0x48);
}

// @func 0x009b5cd0
void sub_09b5cd0()
{
}
