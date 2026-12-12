// Reconstruction of TU 1228 (0xa85900..0xa85af8, 4 functions) by o55-weap-1.
// No source-path string; module ndlib/profiling (tu_modules.csv).  The ndlib per-TU helper pair
// and the two accessors of the built-in GPU profile category table (0x7f entries in
// .data.rel.ro, not reproduced: it holds game strings), used by profile-mgr.cpp.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/profiling.h"   // Unk_ProfileCategory, sub_0a85ae0, sub_0a85af0

extern const Unk_ProfileCategory g_14ee490[];   // the table, owned by this TU [V 0xa85af0]

// @func 0x00a85900 sym=_ZL11sub_0a85900PcmPKcz
// @func 0x00a859c0 sym=_ZL11sub_0a859c0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a85900, sub_0a859c0)

// @func 0x00a85ae0
uint32_t sub_0a85ae0(void)
{
    return 0x7f;
}

// @func 0x00a85af0
const Unk_ProfileCategory* sub_0a85af0(void)
{
    return g_14ee490;
}
