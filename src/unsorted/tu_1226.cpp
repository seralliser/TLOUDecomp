// Reconstruction of TU 1226 (0xa85030..0xa852c7, 3 functions) by o55-weap-1.
// No source-path string; the TU follows ndlib/profiling/replay-mgr.cpp (TU 1225).  The ndlib
// per-TU helper pair and the default constructor of a settings record (no recorded callers):
// eight counts, flags, a scale of 1, a count with three colours, one more colour, twenty values
// 0, 10, .., 190, 35.0 and a -1 id.  Field roles UNRESOLVED; types from the store widths.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"

// File-local overlay.  [V 0xa85210]
struct Unk_a85210_Rec
{
    uint32_t field_00[8];   // +0x00 30, 3, 8, 8, 1, 1, 20, 4
    bool     field_20;      // +0x20
    bool     field_21;      // +0x21
    uint8_t  pad_22[2];
    float    field_24;      // +0x24 1
    uint32_t field_28;      // +0x28 0
    uint16_t field_2c;      // +0x2c 0
    bool     field_2e;      // +0x2e
    uint8_t  pad_2f[2];
    bool     field_31;      // +0x31.  UNRESOLVED: +0x31..+0x34 are one dword store in the image
    bool     field_32;      // +0x32
    bool     field_33;      // +0x33
    bool     field_34;      // +0x34
    bool     field_35;      // +0x35
    uint8_t  pad_36[2];
    uint32_t field_38;      // +0x38 4
    uint32_t field_3c[3];   // +0x3c 0x00ff00ff, 0x80ff80ff, 0xffc0c0ff (colours [I])
    uint32_t field_48;      // +0x48 0xff0000ff
    uint32_t field_4c[20];  // +0x4c 0, 10, .., 190
    float    field_9c;      // +0x9c 35
    uint32_t field_a0;      // +0xa0 0
    bool     field_a4;      // +0xa4
    bool     field_a5;      // +0xa5
    bool     field_a6;      // +0xa6
    bool     field_a7;      // +0xa7 true
    uint8_t  pad_a8[5];
    bool     field_ad;      // +0xad
    uint8_t  pad_ae[2];
    int32_t  field_b0;      // +0xb0 -1

    Unk_a85210_Rec();
};

// @func 0x00a85030 sym=_ZL11sub_0a85030PcmPKcz
// @func 0x00a850f0 sym=_ZL11sub_0a850f0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a85030, sub_0a850f0)

// @func 0x00a85210 sym=_ZN14Unk_a85210_RecC2Ev
Unk_a85210_Rec::Unk_a85210_Rec()
    : field_00{30, 3, 8, 8, 1, 1, 20, 4}, field_20(false), field_21(false), field_24(1.0f), field_28(0),
      field_2c(0), field_2e(false), field_31(false), field_32(false), field_33(false), field_34(false),
      field_35(false), field_38(4), field_3c{0x00ff00ff, 0x80ff80ff, 0xffc0c0ff}, field_48(0xff0000ff),
      field_4c{0, 10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160, 170, 180, 190},
      field_9c(35.0f), field_a0(0), field_a4(false), field_a5(false), field_a6(false), field_a7(true),
      field_ad(false), field_b0(-1)
{
}
