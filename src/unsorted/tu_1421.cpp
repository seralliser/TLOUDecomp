// Reconstruction of TU 1421 (0x0c196c0..0x0c19b58, 3 functions) by render-100.
// No source-path string (only the two per-TU helper copies have strings); the TU sits between
// shared/src/ndlib/water/water-mgr.cpp (TU 1420) and the water manager accessors (TU 1422).
// tu_modules.csv labels it plain ndlib, but it is water code: its only function sets the defaults
// of the settings block at +0x13c of the water manager g_1a999a0, called from the manager's
// constructor in water-mgr.cpp (sub_0c17510, 0xc176b7).  The names of the settings are UNRESOLVED.
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-fx.h"

// @func 0x00c196c0 sym=_ZL11sub_0c196c0PcmPKcz
// @func 0x00c19780 sym=_ZL11sub_0c19780PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c196c0, sub_0c19780)

// @func 0x00c198a0
// Defaults of the water settings, in the order of the stores.  Bytes +0x08..+0x13 and the other
// gaps of the structure are not written.
void sub_0c198a0(Unk_WaterSettings* p)
{
    p->m_000 = true;
    p->m_001 = true;
    p->m_002 = false;
    p->m_003 = false;
    p->m_004 = true;
    p->m_005 = true;
    p->m_0ff = false;
    p->m_014 = false;
    p->m_07c = 0;
    p->m_080 = 0;
    p->m_017 = true;
    p->m_09c = false;
    p->m_09d = false;
    p->m_015 = false;
    p->m_016 = false;
    p->m_024 = 0;
    p->m_029 = false;
    p->m_02a = false;
    p->m_02c = 0;
    p->m_030 = 0;
    p->m_0a4 = false;
    p->m_0a5 = false;
    p->m_0a6 = false;
    p->m_020 = false;
    p->m_021 = false;
    p->m_018 = 0;
    p->m_01c = 0;
    p->m_0a8 = 0.8f;
    p->m_0ac = 0;
    p->m_070 = 0;
    p->m_074 = 0;
    p->m_084 = false;
    p->m_088 = 0;
    p->m_06e = false;
    p->m_06c = false;
    p->m_06d = false;
    p->m_068 = 0;
    p->m_0b2[0] = false;
    p->m_0b2[1] = false;
    p->m_0b2[2] = false;
    p->m_0b2[3] = false;
    p->m_08c = 1.0f;
    p->m_090 = 0;
    p->m_094 = 0;
    p->m_098 = 0;
    p->m_0b6 = false;
    p->m_078 = 0;
    p->m_0b7 = true;
    p->m_04c = true;
    p->m_050 = 0.5f;
    p->m_054 = 5.0f;
    p->m_0d0 = true;
    p->m_0d2 = false;
    p->m_0d4[0] = 0.5f;
    p->m_0d4[1] = 1.0f;
    p->m_0d4[2] = 1.0f;
    p->m_0d4[3] = 1.0f;
    p->m_0e4 = -1.0f;
    p->m_0e8 = 1.0f;
    p->m_0ec[0] = -0.2f;
    p->m_0ec[1] = 2.0f;
    p->m_0ec[2] = 5.0f;
    p->m_0ec[3] = 0.2f;
    p->m_108 = 0;
    p->m_034[0] = true;
    p->m_034[1] = true;
    p->m_034[2] = true;
    p->m_034[3] = true;
    p->m_10c = false;
    p->m_040 = false;
    p->m_028 = false;
    p->m_006 = false;
    p->m_007 = false;
    p->m_100 = false;
    p->m_104 = 2.3f;
    p->m_09e = false;
    p->m_0a0 = 0;
    p->m_038 = false;
    p->m_03c = 1.0f;
    p->m_10f = false;
    p->m_041 = true;
    p->m_042 = false;
    p->m_043 = false;
    p->m_046 = false;
    p->m_048 = 0;
    p->m_05c = 0;
    p->m_060 = 3;
    p->m_058 = false;
    p->m_064 = true;
    p->m_065 = false;
    p->m_0d1 = false;
    p->m_0b8 = 1.0f;
    p->m_0bc = 1.0f;
    p->m_0c0 = 1.0f;
    p->m_0c4 = 1.0f;
    p->m_0c8 = 1.0f;
    p->m_0cc = 8;
    p->m_044 = true;
    p->m_045 = true;
    p->m_066 = false;
    p->m_067 = false;
    p->m_0fc = false;
    p->m_0fd = false;
    p->m_0fe = false;
    p->m_10d = true;
    p->m_10e = true;
    p->m_12c = 0;
    p->m_114 = false;
    p->m_115 = false;
    p->m_118 = 0.98f;
    p->m_11c[0] = 0.36f;
    p->m_11c[1] = 10.0f;
    p->m_11c[2] = 1.0f;
    p->m_11c[3] = 1.0f;
    p->m_130 = 0.5f;
    p->m_134 = 15.0f;
    p->m_138 = false;
}
