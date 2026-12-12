// TU 1424 (0xc1acf0..0xc1af6b, 4 functions; all 4 here).  No source-path string: besides the
// per-TU helper pair the TU holds the set-up and the job body of the rain simulation object
// (Unk_RainSim, unk/ndlib-water.h), called only from ndlib/water/rain-mgr.cpp (TU 1417), so it is an
// ndlib water-area TU of unknown name.  Reconstruction by o55-ndanim-15.
//
// The simulation step itself is sub_0c1b3f0 (TU 1426, not reconstructed).  Roles [I]; evidence [V].
//
// Not reconstructed: none.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-water.h"

// @func 0x00c1acf0 sym=_ZL11sub_0c1acf0PcmPKcz
// @func 0x00c1adb0 sym=_ZL11sub_0c1adb0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1acf0, sub_0c1adb0)

// @func 0x00c1aed0
// Stores the parameters and binds m_b88 to pBuf (size bytes, alignment 0x80).
// UNRESOLVED: a6 (the caller passes 0 on the stack) is not read.
void sub_0c1aed0(Unk_RainSim* pSim, uint32_t a1, uint32_t a2, uint32_t size, void* pBuf, uint32_t a5,
                 uint64_t a6)
{
    (void)a6;
    pSim->m_b30 = a1;
    pSim->m_b38 = a2;
    pSim->m_b34 = size;
    pSim->m_b3c = a5;
    pSim->m_b88.sub_0c1b150(pBuf, size, 0x80);
}

// @func 0x00c1af10
// Rain job body (RainJob and SetupRain): clears +0xc94..+0xcb0, resets m_b88's first table entry to
// the buffer size, runs the simulation step (TU 1426) and finishes m_b88.
void sub_0c1af10(Unk_RainSim* pSim)
{
    // The image clears +0xc94..+0xcb0 with two overlapping 16-byte stores [V 0xc1af25].
    for (uint32_t i = 0; i < 7; ++i)
        pSim->m_c94[i] = 0;
    pSim->m_b88.sub_0c1b1c0(0, pSim->m_b34, 0x10);
    sub_0c1b3f0(pSim);
    sub_0c1ba60(pSim);
    pSim->m_b88.sub_0c1b1b0(1);
}
