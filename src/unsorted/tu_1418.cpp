// TU 1418 (0xc15200..0xc1699d, 6 functions; 3 here).  No source-path string: the TU holds the
// per-TU helper pair and rain-manager helpers called from ndlib/water/rain-mgr.cpp (TU 1417,
// Unk_RainMgr::SetupRain and sub_0c13bc0), which it directly follows; an ndlib water-area TU of
// unknown name.  Reconstruction by o55-ndanim-16.
//
// Not reconstructed (large; draw-list and debug-print structures not yet described):
//   sub_0c15430 (2978 bytes, type-0 unit setup with the 'Time: ...' / 'mtx wv: ...' debug dump),
//   sub_0c15fe0 (1442 bytes, type-1 unit setup),
//   sub_0c16590 (1037 bytes, no caller: per-unit draw records through sub_0b779f0 / sub_0b781e0).
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-water.h"

// @func 0x00c15200 sym=_ZL11sub_0c15200PcmPKcz
// @func 0x00c152c0 sym=_ZL11sub_0c152c0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c15200, sub_0c152c0)

// @func 0x00c153e0
// Selects material `index` for the unit, clamped to the material-name count (unsigned compare
// [V 0xc153f7]); without a name list the unit keeps its current index.  The material pointer is
// read again for the draw object's call (tail call).
void sub_0c153e0(Unk_RainMgr* pMgr, Unk_RainUnit* pUnit, uint32_t index)
{
    uint32_t cur = pUnit->m_10;
    if (cur == index)
        return;
    if (pMgr->m_2518 != NULL)
    {
        uint32_t count = (uint32_t)pMgr->m_2518->m_count;
        if (index < count)
        {
            cur = index;
            pUnit->m_10 = index;
        }
        else
        {
            cur = count - 1;
            pUnit->m_10 = count - 1;
        }
    }
    if (pMgr->m_5358[cur] != NULL)
    {
        pUnit->m_30 = pMgr->m_5358[cur];
        pUnit->m_1210->sub_0c14e30(pMgr->m_5358[cur]);
    }
}
