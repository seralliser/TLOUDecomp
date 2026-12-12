// Reconstruction of TU 1151 (0xa24970..0xa24bdd, 3 functions) by o55-weap-1.
// No source-path string; the TU follows ndlib/anim/plugin/weapon-ik-solver.plugin.cpp (TU 1150).
// The ndlib per-TU helper pair and the default constructor of a settings record (no recorded
// callers; field roles UNRESOLVED, types from the store widths).
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"

// File-local overlay.  [V 0xa24b50]
struct Unk_a24b50_Rec
{
    uint32_t field_00;      // +0x00 0
    bool     field_04;      // +0x04
    bool     field_05;      // +0x05
    uint8_t  pad_06[2];
    float    field_08;      // +0x08 1
    float    field_0c;      // +0x0c 1
    float    field_10;      // +0x10 -1
    uint32_t pad_14;
    float    field_18;      // +0x18 1
    float    field_1c;      // +0x1c 1
    bool     field_20;      // +0x20
    bool     field_21;      // +0x21 true
    bool     field_22;      // +0x22
    bool     field_23;      // +0x23
    bool     field_24;      // +0x24
    bool     field_25;      // +0x25 true.  UNRESOLVED: +0x25..+0x28 are one dword store (0x01010101) in the image
    bool     field_26;      // +0x26 true
    bool     field_27;      // +0x27 true
    bool     field_28;      // +0x28 true
    uint8_t  pad_29[3];
    float    field_2c;      // +0x2c 0.08
    bool     field_30;      // +0x30
    bool     field_31;      // +0x31
    bool     field_32;      // +0x32
    bool     field_33;      // +0x33 true
    bool     field_34;      // +0x34
    bool     field_35;      // +0x35
    bool     field_36;      // +0x36
    uint8_t  pad_37;
    uint32_t field_38;      // +0x38 0
    uint32_t field_3c;      // +0x3c 0
    float    field_40;      // +0x40 70
    bool     field_44;      // +0x44
    uint8_t  pad_45[0x2b];
    bool     field_70;      // +0x70

    Unk_a24b50_Rec();
};

// @func 0x00a24970 sym=_ZL11sub_0a24970PcmPKcz
// @func 0x00a24a30 sym=_ZL11sub_0a24a30PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a24970, sub_0a24a30)

// @func 0x00a24b50 sym=_ZN14Unk_a24b50_RecC2Ev
Unk_a24b50_Rec::Unk_a24b50_Rec()
    : field_00(0), field_04(false), field_05(false), field_08(1.0f), field_0c(1.0f), field_10(-1.0f),
      field_18(1.0f), field_1c(1.0f), field_20(false), field_21(true), field_22(false), field_23(false),
      field_24(false), field_25(true), field_26(true), field_27(true), field_28(true), field_2c(0.08f),
      field_30(false), field_31(false), field_32(false), field_33(true), field_34(false), field_35(false),
      field_36(false), field_38(0), field_3c(0), field_40(70.0f), field_44(false), field_70(false)
{
}
