// Reconstruction of TU 1423 (0x0c1a950..0x0c1aced, 4 functions) by render-100.
// No source-path string (only the two per-TU helper copies have strings); the TU sits among the
// water TUs after shared/src/ndlib/water/water-mgr.cpp (TU 1420), whose sub_0c193e0 is the only
// caller: it unpacks the three vertices of a water triangle and blends them with sub_0c50d10.
// The meaning of the fifteen unpacked values is UNRESOLVED.
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-fx.h"    // Unk_PackedWaterVertex
#include "unk/render.h"      // Unk_FloatBlock15

// @func 0x00c1a950 sym=_ZL11sub_0c1a950PcmPKcz
// @func 0x00c1aa10 sym=_ZL11sub_0c1aa10PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1a950, sub_0c1aa10)

// @func 0x00c1ab30
// Copies the 0x48 bytes of a vertex: the source is read as nine qwords, each stored as two dwords.
// INFERRED: the parameter types (no direct caller; the size is that of Unk_FloatBlock15).
void sub_0c1ab30(Unk_FloatBlock15* pOut, const uint64_t* pIn)
{
    uint32_t* p = (uint32_t*)pOut;
    for (uint32_t i = 0; i != 9; ++i) {
        const uint64_t v = pIn[i];
        p[i * 2] = (uint32_t)v;
        p[i * 2 + 1] = (uint32_t)(v >> 32);
    }
}

// @func 0x00c1abb0
// Unpacks a 0x28-byte vertex: position as it is, the rest from fixed point.
// (tlou.py abi reports xmm0 as read at 0xc1abd1: only the pass-through operand of vcvtsi2ss.)
void sub_0c1abb0(Unk_FloatBlock15* pOut, const Unk_PackedWaterVertex* pIn)
{
    uint32_t* pPos = (uint32_t*)pOut->pad_00;
    pPos[0] = pIn->m_00[0];
    pPos[1] = pIn->m_00[1];
    pPos[2] = pIn->m_00[2];
    pOut->m_0c[1]  = (float)pIn->m_0c * (1.0f / 16384.0f);
    pOut->m_0c[3]  = (float)pIn->m_0e * (1.0f / 16384.0f);
    pOut->m_0c[2]  = (float)pIn->m_10 * (1.0f / 4096.0f);
    pOut->m_0c[4]  = (float)pIn->m_12 * (1.0f / 16384.0f);
    pOut->m_0c[5]  = (float)pIn->m_14 * (1.0f / 32768.0f);
    pOut->m_0c[6]  = (float)pIn->m_16 * (1.0f / 32768.0f);
    pOut->m_0c[7]  = (float)pIn->m_18 * (1.0f / 32768.0f);
    pOut->m_0c[0]  = (float)pIn->m_1c * (1.0f / 128.0f);
    pOut->m_0c[8]  = (float)pIn->m_1a * (1.0f / 128.0f);
    pOut->m_0c[9]  = (float)pIn->m_1b * (1.0f / 128.0f);
    pOut->m_0c[13] = (float)pIn->m_1e * (1.0f / 4096.0f);
    pOut->m_0c[14] = (float)pIn->m_20 * (1.0f / 4096.0f);
    pOut->m_0c[10] = (float)pIn->m_22 * (1.0f / 16384.0f);
    pOut->m_0c[11] = (float)pIn->m_24 * (1.0f / 16384.0f);
    pOut->m_0c[12] = (float)pIn->m_26 * (1.0f / 16384.0f);
}
