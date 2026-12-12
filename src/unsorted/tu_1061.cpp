// Reconstruction of TU 1061 (0x9b2e40..0x9b303d, 3 functions) by o55-weap-1.
// No source-path string; module ndlib (tu_modules.csv, neighbour interpolation; TU 1059 is
// ndlib/frame-params.cpp).  The ndlib per-TU helper pair and the constructor of a small settings
// record (no recorded callers; roles UNRESOLVED).
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"

// File-local overlay.  [V 0x9b3020]
struct Unk_9b3020_Rec
{
    bool     field_00;   // +0x00 [V] true
    bool     field_01;   // +0x01 [V]
    bool     field_02;   // +0x02 [V]
    uint8_t  pad_03;
    bool     field_04;   // +0x04 [V]
    uint8_t  pad_05[3];
    float    field_08;   // +0x08 [V] 10.0
    uint16_t field_0c;   // +0x0c [V] 1

    Unk_9b3020_Rec();
};

// @func 0x009b2e40 sym=_ZL11sub_09b2e40PcmPKcz
// @func 0x009b2f00 sym=_ZL11sub_09b2f00PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09b2e40, sub_09b2f00)

// @func 0x009b3020 sym=_ZN14Unk_9b3020_RecC2Ev
Unk_9b3020_Rec::Unk_9b3020_Rec()
    : field_00(true), field_01(false), field_02(false), field_04(false), field_08(10.0f), field_0c(1)
{
}
