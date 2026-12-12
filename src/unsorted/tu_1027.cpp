// Reconstruction of TU 1027 (0x996e00..0x997073, 6 functions) by o55-weap-1.
// No source-path string; the TU precedes ndlib/net/net-connection.cpp (TU 1028).  The ndlib per-TU
// helper pair and the base class of the net info object (the object behind g_1524a70 + 0x10,
// Unk_NdNetInfo in unk/sce-net.h; derived class in net-info.cpp, vt_14b2c30): its constructor,
// a setter and a getter of the two floats at +0xfc / +0x100, and vtable slot 0 (returns 0).
// The base vtable vt_14ea020 has 22 slots, slot 0 = sub_0997070 and slots 1..21 pure virtual
// (analysis/structures/vtable_slots.csv); like net-info.cpp, the functions are written as free
// functions and the vtable is not emitted here.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/sce-net.h"    // Unk_NdNetInfo, sub_0997030, sub_0997050
#include "unk/game-net.h"   // sub_0996fe0

extern void* vt_14ea020[];   // base vtable (2 header words, 22 slots) [V 0x996fe0]

// Constructor's view of the base (file-local overlay; offsets [V 0x996fe0]).
struct Unk_NetInfoBase
{
    void*    m_vtable;      // +0x000
    uint8_t  pad_008[0x28];
    uint16_t field_30;      // +0x030
    uint8_t  field_32;      // +0x032
    uint8_t  pad_033;
    uint32_t field_34[8];   // +0x034 (one 32-byte clear)
    uint32_t field_54[2];   // +0x054 (one 8-byte clear)
    uint8_t  pad_05c[0xf0 - 0x5c];
    uint32_t field_f0[4];   // +0x0f0 (one 16-byte clear; +0xfc is the first float)
    uint32_t field_100[2];  // +0x100 (one 8-byte clear; the second float and +0x104)
};

// @func 0x00996e00 sym=_ZL11sub_0996e00PcmPKcz
// @func 0x00996ec0 sym=_ZL11sub_0996ec0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0996e00, sub_0996ec0)

// @func 0x00996fe0
void sub_0996fe0(void* p)
{
    Unk_NetInfoBase* pBase = (Unk_NetInfoBase*)p;
    pBase->m_vtable = &vt_14ea020[2];
    pBase->field_30 = 0;
    pBase->field_32 = 0;
    for (int i = 0; i < 8; i++)
        pBase->field_34[i] = 0;
    pBase->field_54[0] = 0;
    pBase->field_54[1] = 0;
    for (int i = 0; i < 4; i++)
        pBase->field_f0[i] = 0;
    pBase->field_100[0] = 0;
    pBase->field_100[1] = 0;
}

// @func 0x00997030
void sub_0997030(Unk_NdNetInfo* pInfo, float a, float b)
{
    pInfo->field_fc = a;
    pInfo->field_100 = b;
}

// @func 0x00997050
void sub_0997050(const Unk_NdNetInfo* pInfo, float* pA, float* pB)
{
    *pA = pInfo->field_fc;
    *pB = pInfo->field_100;
}

// @func 0x00997070
// Base vtable slot 0 (vt_14ea020 + 0x10).
int sub_0997070(void*)
{
    return 0;
}
