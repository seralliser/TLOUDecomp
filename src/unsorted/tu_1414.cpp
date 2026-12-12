// TU 1414 (0xc108c0..0xc10af1, 8 functions; all 8 here).  No source-path string: besides the
// per-TU helper pair the TU holds only empty or constant functions and a forwarder to the water
// manager (Unk_WaterMgr::sub_0c192c0, ndlib/water/water-mgr.cpp TU 1420), so it is an ndlib
// water-area TU of unknown name.  Reconstruction by o55-ndanim-15.
//
// Four functions have no caller and no data reference in the image; their parameters cannot be
// recovered (UNRESOLVED) and they are written without any.  Roles [I]; evidence [V].
//
// Not reconstructed: none.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/ndlib-water.h"

// @func 0x00c108c0 sym=_ZL11sub_0c108c0PcmPKcz
// @func 0x00c10980 sym=_ZL11sub_0c10980PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c108c0, sub_0c10980)

// @func 0x00c10aa0
// Empty; no caller.  UNRESOLVED: parameters.
void sub_0c10aa0()
{
}

// @func 0x00c10ab0
// Empty; no caller.  UNRESOLVED: parameters.
void sub_0c10ab0()
{
}

// @func 0x00c10ac0
// Called by RenderFrameJob with &g_1a999a0 [V 0xe9d8].
void sub_0c10ac0(void* pWaterMgr)
{
    static_cast<Unk_WaterMgr*>(pWaterMgr)->sub_0c192c0();
}

// @func 0x00c10ad0
// Returns 0; no caller.  UNRESOLVED: parameters and return type (32-bit zero).
int32_t sub_0c10ad0()
{
    return 0;
}

// @func 0x00c10ae0
// Returns 0; no caller.  UNRESOLVED: parameters and return type (32-bit zero).
int32_t sub_0c10ae0()
{
    return 0;
}

// @func 0x00c10af0
// Empty in this build; Unk_WaterMgr::sub_0c18da0 calls it with (this, false) [V 0xc18df7].
void sub_0c10af0(void* pWaterMgr, bool a)
{
    (void)pWaterMgr;
    (void)a;
}
