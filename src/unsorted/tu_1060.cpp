// Reconstruction of TU 1060 (0x9b2c30..0x9b2e38, 3 functions) by o55-weap-1.
// No source-path string; the TU follows ndlib/frame-params.cpp (TU 1059).  Module ndlib
// (tu_modules.csv, neighbour interpolation).  The ndlib per-TU helper pair and a function (caller
// sub_0061d60) that calls seven empty functions of other ndlib TUs in turn (compiled-out
// per-subsystem hooks [I]).
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-util.h"   // sub_09bb950, sub_09b4e40, sub_0a42940, sub_0a26f50, sub_0bb9a30, sub_09d0fd0
#include "unk/render.h"       // sub_0aeddd0

// @func 0x009b2c30 sym=_ZL11sub_09b2c30PcmPKcz
// @func 0x009b2cf0 sym=_ZL11sub_09b2cf0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09b2c30, sub_09b2cf0)

// @func 0x009b2e10
void sub_09b2e10()
{
    sub_09bb950();
    sub_09b4e40();
    sub_0a42940();
    sub_0a26f50();
    sub_0aeddd0();
    sub_0bb9a30();
    sub_09d0fd0();
}
