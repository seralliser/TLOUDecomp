// Reconstruction of TU 1222 (0xa815e0..0xa81868, 13 functions) by o55-weap-1.
// No source-path string; the TU sits between ndlib/process/new-process.cpp (TU 1221) and
// ndlib/profiling/profile-mgr.cpp (TU 1223).  It starts with the ndlib per-TU helper pair
// (unk/nd-tu-statics.h).  Module: ndlib (tu_modules.csv, medium).
//
// The rest are stubs with no work in this build (compiled-out instrumentation [I]): nine empty
// functions (0xa81830 is called by RenderFrameJob with the object g_17717f0), one that forwards
// its second argument to the empty sub_0a84c20 (TU 1224), and the accessor of g_17717f0.  Only
// 0xa81830's parameter has evidence (rdi = &g_17717f0 at 0xeb18); the other empty functions have
// no references, so their parameters are UNRESOLVED and they are written without any.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/render.h"      // sub_0a81830, sub_0a81860
#include "unk/profiling.h"   // sub_0a84c20

extern uint8_t g_17717f0[];   // .bss object (layout UNRESOLVED) [V 0xa81860]

// @func 0x00a815e0 sym=_ZL11sub_0a815e0PcmPKcz
// @func 0x00a816a0 sym=_ZL11sub_0a816a0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a815e0, sub_0a816a0)

// @func 0x00a817c0
void sub_0a817c0()
{
}

// @func 0x00a817d0
void sub_0a817d0()
{
}

// @func 0x00a817e0
void sub_0a817e0()
{
}

// @func 0x00a817f0
void sub_0a817f0()
{
}

// @func 0x00a81800
void sub_0a81800()
{
}

// @func 0x00a81810
void sub_0a81810()
{
}

// @func 0x00a81820
void sub_0a81820()
{
}

// @func 0x00a81830
void sub_0a81830(void*)
{
}

// @func 0x00a81840
void sub_0a81840()
{
}

// @func 0x00a81850
// The first argument is not read.
void sub_0a81850(void*, void* p)
{
    sub_0a84c20(p);
}

// @func 0x00a81860
void* sub_0a81860(void)
{
    return g_17717f0;
}
