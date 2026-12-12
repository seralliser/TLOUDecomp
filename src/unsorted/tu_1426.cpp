// TU 1426 (0xc1b210..0xc1ba61, 6 functions; 5 here).  No source-path string: the TU holds the
// per-TU helper pair and members of the rain simulation object (Unk_RainSim, unk/ndlib-water.h),
// whose only caller is the rain job body sub_0c1af10 (TU 1424).  It follows the rain TUs 1424 and
// 1425, so it is an ndlib water-area TU of unknown name.  Reconstruction by o55-ndanim-16.
//
// Not reconstructed: sub_0c1b3f0 (1606 bytes; builds the rain particle grid around the camera:
// cell loop with idiv, per-cell hash, six-plane cull through vminps/vmovmskps, 0x40-byte
// records, count stored at m_018).  Its vector arithmetic needs a dedicated pass.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-water.h"

// @func 0x00c1b210 sym=_ZL11sub_0c1b210PcmPKcz
// @func 0x00c1b2d0 sym=_ZL11sub_0c1b2d0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1b210, sub_0c1b2d0)

// @func 0x00c1ba40
// No caller in the image.  INFERRED: a member of Unk_RainSim (the TU's other code writes the same
// offset of that object [V 0xc1ba20]).
void sub_0c1ba40(Unk_RainSim* pSim, uint32_t value)
{
    pSim->m_018 = value;
}

// @func 0x00c1ba50
// Empty in this build; no caller in the image, so its arguments are UNRESOLVED.
void sub_0c1ba50()
{
}

// @func 0x00c1ba60
// Empty in this build; called by sub_0c1af10 with the simulation object [V 0xc1af55].
void sub_0c1ba60(Unk_RainSim* pSim)
{
    (void)pSim;
}
