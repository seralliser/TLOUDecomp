// Reconstruction of TU 1270 (0xad4030..0xadc0c2, 4 functions): render-target set-up.
// Reconstruction by render-1 (sub_0ad4030, sub_0ad40f0, sub_0adb4e0) and render-69 (sub_0ad4210).
//
// Path UNRESOLVED.  The TU has no path string of its own: the only file string is the inlined
// '.\corelib/memory/heaparena.h' of HeapArena::SetHeapCurrent.  It sits between TU 1269 (no path)
// and ndlib/render/vis-probe.cpp (TU 1271); db/curated/tu_modules.csv gives ndlib/render.  The
// file name stays tu_1270.cpp (src/unsorted/AGENTS.md).
//
// sub_0ad4210 (29385 bytes, render-69) is not a debug menu: its single caller is sub_0abf090
// (render-target-mgr.cpp, `sub_0ad4210(self, pDevice, true)`), and it is a straight-line list of
// render-target creations (sub_0abcc40 colour, sub_0abcfa0 depth, sub_0abd350 alias) with their view
// / UAV set-up, framed by HeapArena rewinds of the context-0x11 arena.  Settings bytes of g_181a770
// (+0x195, +0x216, +0x218, +0x21a, +0x471, +0x7d0) and g_1524a70 +0xd8 select sizes or skip blocks;
// +0x216 decides whether sub_0adb4e0 runs before or after the 0xa2..0x34 group.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/assert.h"
#include "unk/startup.h"     // Unk_AllocContext
#include "unk/memory.h"      // HeapArena
#include "unk/render.h"      // Unk_RenderTargetMgr, sub_0abcc40, sub_0abc160, sub_0abc2a0, sub_0b85...
#include "unk/ndlib-fx.h"    // g_17a1290, g_1a75f30
#include "unk/ndlib-io.h"    // g_179f820
#include "unk/gnmx.h"        // sub_0ddf8b0
#include "../shared/corelib/memory/allocator-heap.h"   // AllocatorHeap

// @func 0x00ad4030 sym=_ZL11sub_0ad4030PcmPKcz
// @func 0x00ad40f0 sym=_ZL11sub_0ad40f0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0ad4030, sub_0ad40f0)

// Largest number of arena bytes in use seen after sub_0adb4e0 [V: written only when larger].
// Accessed rip-relative, so internal [V].
static uint32_t s_180cba4;

// One render target of sub_0adb4e0: 1 mip, 1 slice by default, a30 1, a38 0, type as passed,
// a50 0, context 0x11 [V].
static inline void T1270_Create(Unk_RenderTargetMgr* mgr, Unk_GfxDevice* pDevice, uint32_t index, uint32_t w,
                                uint32_t h, uint32_t slices, uint32_t format, uint32_t a40, uint32_t type)
{
    Unk_AllocContext ctx = { 0x11 };
    sub_0abcc40(mgr, pDevice, &ctx, index, w, h, 1, slices, format, format, 1, 0, a40, type, 0, false);
}

// HeapArena::SetHeapCurrent (heaparena.h lines 0xab / 0xac), inlined [V].
static inline void T1270_SetHeapCurrent(HeapArena* a, uint8_t* newCurrent)
{
    RECON_ASSERTF((a->field_18 & 2) != 0, "IsExternalModificationAllowed()",
                  ".\\corelib/memory/heaparena.h", "SetHeapCurrent", 0xab,
                  "You may not call SetHeapCurrent() on a HeapArena that has not been flagged "
                  "to allow external modification!");
    RECON_ASSERT(a->field_10 <= newCurrent && newCurrent <= a->field_08 &&
                     a->field_08 <= a->field_10 + a->field_18_size,
                 "m_pMemory <= newCurrent && newCurrent <= m_pStack && m_pStack <= m_pMemory + m_info.m_size",
                 ".\\corelib/memory/heaparena.h", "SetHeapCurrent", 0xac);
    a->m_pTop = newCurrent;
}

// ---- sub_0ad4210 helpers (render-69) -------------------------------------------------------
// Every target of sub_0ad4210 except 0xb4 is created with allocation context 0x11 stored in its own
// stack slot right before the call [V]; the sub_0abcc40 / sub_0abcfa0 results are not used.
static inline __attribute__((always_inline)) void T1270_Color(Unk_RenderTargetMgr* m, Unk_GfxDevice* d,
    uint32_t index, uint32_t w, uint32_t h, uint32_t numMips, uint32_t numSlices, uint32_t a20, uint32_t format,
    uint32_t a30, uint32_t a38, uint32_t a40, uint32_t type, uint32_t a50, bool wholeArray)
{
    Unk_AllocContext ctx = { 0x11 };
    sub_0abcc40(m, d, &ctx, index, w, h, numMips, numSlices, a20, format, a30, a38, a40, type, a50, wholeArray);
}

static inline __attribute__((always_inline)) void T1270_Depth(Unk_RenderTargetMgr* m, Unk_GfxDevice* d,
    uint32_t index, uint32_t w, uint32_t h, uint32_t numMips, uint32_t numSlices, uint32_t a20, uint32_t format,
    uint32_t a30, uint32_t a38, uint32_t a40, uint32_t type, uint32_t a50, bool wholeArray)
{
    Unk_AllocContext ctx = { 0x11 };
    sub_0abcfa0(m, d, &ctx, index, w, h, numMips, numSlices, a20, format, a30, a38, a40, type, a50, wholeArray);
}

// sub_0b85350 on the Unk_PostBuffer* stored at g_1a75f30 + offset, context 0x11 [V].
static inline __attribute__((always_inline)) void T1270_PostBuffer(uint32_t offset, Unk_GfxDevice* d, uint32_t w,
    uint32_t h, uint32_t a, uint32_t b, uint8_t c, uint8_t e)
{
    Unk_AllocContext ctx = { 0x11 };
    sub_0b85350(*(Unk_PostBuffer**)(g_1a75f30 + offset), d, &ctx, w, h, a, b, c, e);
}

// Peak arena use, as at the end of sub_0adb4e0 [V: 32-bit subtract, unsigned compare].
static inline __attribute__((always_inline)) void T1270_UpdatePeak(HeapArena* a)
{
    const uint32_t used = (uint32_t)(a->m_pTop - a->field_10);
    if (used > s_180cba4)
        s_180cba4 = used;
}

// Inlined rewrite of a texture's data format (dword 1 bits 20..29, dword 3 bits 0..11 from the four
// sub_0ddf8b0 channel selects) [V 0xad454c..0xad45d8].  INFERRED: a Gnm texture-descriptor setter
// (SDK code, not reconstructed beyond this inline copy).
static inline __attribute__((always_inline)) void T1270_SetDataFormat(void* pTex, uint32_t fmt)
{
    uint32_t* const t = (uint32_t*)pTex;
    uint32_t df = fmt;
    t[1] = ((fmt & 0x3f) << 20) | ((fmt << 18) & 0x3c000000) | (t[1] & 0xc00fffff);
    uint32_t w3 = t[3] & 0xfffff000;
    w3 |= sub_0ddf8b0(&df, 0) & 7;
    w3 |= (sub_0ddf8b0(&df, 1) & 7) << 3;
    w3 |= (sub_0ddf8b0(&df, 2) & 7) << 6;
    w3 |= (sub_0ddf8b0(&df, 3) & 7) << 9;
    t[3] = w3;
}

void sub_0adb4e0(Unk_GfxDevice* pDevice, HeapArena* pArena, uint32_t type, uint32_t w, uint32_t h);   // below

// @func 0x00ad4210
// Creates the frame's render targets (about 150 colour and depth targets of g_17a1290, the three
// back buffers m_7a00..m_7a38 and several g_1a75f30 buffers) from the arena of allocation context
// 0x11, rewinding the arena at fixed points (peak use kept in s_180cba4).  `type` = a + 5 is passed to
// every target.  Many calls go through g_17a1290 directly instead of self [V: lea of the global];
// both are kept as in the image.  Sizes come from g_179f820 (w = field_08 >> g_181a770 +0x7d0,
// h = field_0c) and from self->m_7a44..m_7a54.  The meaning of the formats and creation flags is
// UNRESOLVED (see sub_0abcc40 / sub_0abcfa0 in render-target-mgr.cpp).
void sub_0ad4210(Unk_RenderTargetMgr* self, Unk_GfxDevice* pDevice, bool a)
{
    Unk_RenderTargetMgr* const mgr = (Unk_RenderTargetMgr*)g_17a1290;
    const uint32_t type = (uint32_t)a + 5;
    const uint32_t h    = g_179f820.field_0c;
    const uint32_t w    = g_179f820.field_08 >> g_181a770[0x7d0];
    const uint32_t s60  = g_179f820.field_60;
    const uint32_t s64  = g_179f820.field_64;

    // Allocator of context 0x35: slot +0x18, then flag its arena for SetHeapCurrent [V 0xad4295..0xad42c1].
    {
        Unk_AllocContext ctx = { 0x35 };
        ((AllocatorHeap*)sub_0c7d170(&ctx))->vf_18();   // UNRESOLVED: meaning of allocator slot +0x18
    }
    {
        Unk_AllocContext ctx = { 0x35 };
        ((AllocatorHeap*)sub_0c7d170(&ctx))->sub_0c7ebb0()->field_18 |= 2;
    }
    HeapArena* pArena;   // arena of context 0x11: every target below is allocated from it
    {
        Unk_AllocContext ctx = { 0x11 };
        pArena = ((AllocatorHeap*)sub_0c7d170(&ctx))->sub_0c7ebb0();
        pArena->field_18 |= 2;
    }

    T1270_Color(self, pDevice, 0x5f, 0x80, 0x80, 7, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0x2000, false);
    sub_0abc160(&self->m_colors[0x5f], pDevice, 0xa);
    sub_0abc2a0(&self->m_colors[0x5f], pDevice, 0xa);

    // Three back buffers (frame % 3) on the device of sub_0b3a610, not pDevice, and through
    // g_17a1290 rather than self [V 0xad438e, 0xad439c].  Descriptor words packed here [V 0xad43b5..0xad43ee];
    // their fields are UNRESOLVED (unshifted field_08 / field_0c, sub_0ac0580 format at bit 48).
    Unk_GfxDevice* const pDev2 = (Unk_GfxDevice*)sub_0b3a610();
    uint64_t desc[2];
    desc[0] = (uint64_t)(uint16_t)g_179f820.field_08 | ((uint64_t)(uint16_t)g_179f820.field_0c << 16) |
              ((uint64_t)sub_0ac0580(mgr) << 48) | 0x10100000000ull;
    desc[1] = 0x10a000000001ull;
    for (uint32_t i = 0; i < 3; i++)
    {
        sub_0b3fbf0(&mgr->m_7a28[i]);
        {
            Unk_AllocContext ctx = { 0x11 };
            sub_0b3fae0(&mgr->m_7a28[i], pDev2, &ctx, desc, NULL, NULL);
        }
        sub_0b41620(&mgr->m_7a30[i]);
        sub_0b40af0(&mgr->m_7a30[i], pDev2, mgr->m_7a28[i], sub_0ac0580(mgr), 0);
        sub_0b42bb0(&mgr->m_7a00[i]);
        {
            Unk_AllocContext ctx = { 0x11 };
            sub_0b42b60(&mgr->m_7a00[i], pDev2, &ctx, mgr->m_7a28[i], sub_0ac0580(mgr), 0, 0, 1);
        }
        sub_0b421e0(&mgr->m_7a10[i]);
        sub_0b419a0(&mgr->m_7a10[i], pDev2, mgr->m_7a28[i], sub_0ac0580(mgr));

        // Alternative views of the same texture with format 0x1c when the manager's format is 0x1d
        // [V 0xad4521..0xad4533: sub_0ac0580 is called again when it is not 0x1d].
        const uint32_t fmt = (sub_0ac0580(mgr) == 0x1d) ? 0x1c : sub_0ac0580(mgr);
        T1270_SetDataFormat(mgr->m_7a28[i], GetFormat(fmt));
        sub_0b41620(&mgr->m_7a38[i]);
        sub_0b40af0(&mgr->m_7a38[i], pDev2, mgr->m_7a28[i], fmt, 0);
        sub_0b42bb0(&mgr->m_7a08[i]);
        {
            Unk_AllocContext ctx = { 0x11 };
            sub_0b42b60(&mgr->m_7a08[i], pDev2, &ctx, mgr->m_7a28[i], fmt, 0, 0, 1);
        }
        sub_0b421e0(&mgr->m_7a18[i]);
        sub_0b419a0(&mgr->m_7a18[i], pDev2, mgr->m_7a28[i], fmt);
        T1270_SetDataFormat(mgr->m_7a28[i], GetFormat(sub_0ac0580(mgr)));
    }

    // Four buffers of g_1a75f30; the arena top after them is kept in m_7a60, then the arena is
    // returned to where it was [V 0xad47a4, 0xad48bb, 0xad4988].
    {
        uint8_t* const pTop = pArena->m_pTop;
        T1270_PostBuffer(0x7b0, pDevice, 0x780, 0x438, 0x3d, 7, 0, 1);
        T1270_PostBuffer(0x7b8, pDevice, 0x3c0, 0x21c, 0x31, 7, 0, 1);
        T1270_PostBuffer(0x7c0, pDevice, 0x500, 0x2d0, 0x3d, 7, 0, 1);
        T1270_PostBuffer(0x7c8, pDevice, 0x280, 0x168, 0x31, 7, 0, 1);
        self->m_7a60 = (uint64_t)pArena->m_pTop;
        T1270_SetHeapCurrent(pArena, pTop);
    }

    T1270_Color(self, pDevice, 0x3b, w, h, 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x3b], pDevice, 0x36);
    sub_0abc2a0(&self->m_colors[0x3b], pDevice, 0x36);
    T1270_Color(self, pDevice, 0x3d, w, h, 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x3d], pDevice, 0x36);
    sub_0abc2a0(&self->m_colors[0x3d], pDevice, 0x36);
    T1270_Depth(self, pDevice, 1, w, h, 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0x1], pDevice, 0, 0x15);
    CreateTexture(&self->m_depths[0x1], pDevice, 1, 0x15);
    if (g_181a770[0x7d0])
    {
        T1270_Depth(self, pDevice, 0, w, h, 1, 1, 0x13, 0x14, 2, s64, 0x48, type, 0, false);
        CreateTexture(&self->m_depths[0x0], pDevice, 0, 0x15);
        CreateTexture(&self->m_depths[0x0], pDevice, 1, 0x15);
    }
    {
        // [V 0xad4c49: sub_0b28670() selects half size, otherwise 1 x 1]
        uint32_t w17 = 1, h17 = 1;
        if (sub_0b28670())
        {
            w17 = w >> 1;
            h17 = h >> 1;
        }
        T1270_Depth(self, pDevice, 0x17, w17, h17, 1, 1, 0x13, 0x14, s60, s64, 0x48, type, 0, false);
    }
    CreateTexture(&self->m_depths[0x17], pDevice, 0, 0x15);
    T1270_Depth(self, pDevice, 0x18, (w >> 2), (h >> 2), 1, 1, 0x13, 0x14, s60, s64, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0x18], pDevice, 0, 0x15);
    T1270_Depth(self, pDevice, 0x16, w, h, 1, 1, 0x13, 0x14, s60, s64, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0x16], pDevice, 0, 0x15);
    CreateTexture(&self->m_depths[0x16], pDevice, 1, 0x15);
    T1270_Depth(self, pDevice, 2, w, h, 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0x2], pDevice, 0, 0x15);
    CreateTexture(&self->m_depths[0x2], pDevice, 1, 0x15);
    {
        Unk_AllocContext ctx = { 0x11 };
        sub_0abd350(self, pDevice, &ctx, 3, 1, 0x14, 1);
    }
    CreateTexture(&self->m_depths[0x3], pDevice, 0, 0x15);
    T1270_Color(self, pDevice, 4, w, h, 1, 1, 0xa, 0xa, s60, s64, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0x4], pDevice, 0xa);
    if (g_181a770[0x7d0])
    {
        T1270_Color(self, pDevice, 0xb5, w, h, 1, 1, 0x39, 0x39, 2, 1, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0xb5], pDevice, 0x39);
    }
    T1270_Color(self, pDevice, 0x23, 1, 1, 1, 1, 0x36, 0x36, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x23], pDevice, 0x36);

    // m_7a44 .. m_7a54 are read once here [V 0xad5181..0xad51b3].
    const uint32_t m7a44 = self->m_7a44;
    const uint32_t m7a48 = self->m_7a48;
    const uint32_t m7a4c = self->m_7a4c;
    const uint32_t m7a50 = self->m_7a50;
    const uint32_t m7a54 = self->m_7a54;
    uint8_t* pTop = pArena->m_pTop;
    T1270_Depth(self, pDevice, 5, 0xa00, 0x500, 1, 3, 0x35, 0x37, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x5], pDevice, 0, 0x38);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Depth(self, pDevice, 4, m7a44, m7a48, 1, 3, 0x35, 0x37, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x4], pDevice, 0, 0x38);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Depth(self, pDevice, 6, 0x1000, 0x800, 1, 6, 0x35, 0x37, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x6], pDevice, 0, 0x38);
    T1270_Depth(self, pDevice, 0x15, 0x200, 0x200, 1, 1, 0x35, 0x37, 1, 0, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0x15], pDevice, 0, 0x38);
    T1270_Color(self, pDevice, 0x19, 0x100, 8, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x19], pDevice, 0xa);
    if (g_181a770[0x471])   // else created later [V 0xad92aa]
    {
        T1270_Color(self, pDevice, 0x9b, (w >> 2), (h >> 2), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
        sub_0abc160(&self->m_colors[0x9b], pDevice, 0xa);
    }
    pTop = pArena->m_pTop;
    T1270_Depth(self, pDevice, 7, m7a4c * 4, m7a4c * 4, 1, 1, 0x27, 0x28, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x7], pDevice, 0, 0x29);
    T1270_SetHeapCurrent(pArena, pTop);
    {
        // 1.3f [V rodata 0x116f07c]; sizes rounded down to a multiple of 64.
        const uint32_t s = (uint32_t)((float)(m7a4c * 2) * 1.3f) & ~0x3fu;
        T1270_Depth(self, pDevice, 0x11, s, s, 1, 2, 0x27, 0x28, 1, 0, 0x48, type, 0, true);
    }
    CreateTexture(&self->m_depths[0x11], pDevice, 0, 0x29);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Depth(self, pDevice, 0x12, m7a4c * 2, m7a4c * 2, 1, 4, 0x27, 0x28, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x12], pDevice, 0, 0x29);
    T1270_SetHeapCurrent(pArena, pTop);
    {
        const uint32_t s = (uint32_t)((float)m7a4c * 1.3f) & ~0x3fu;
        T1270_Depth(self, pDevice, 0x13, s, s, 1, 8, 0x27, 0x28, 1, 0, 0x48, type, 0, true);
    }
    CreateTexture(&self->m_depths[0x13], pDevice, 0, 0x29);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Depth(self, pDevice, 0x14, m7a4c, m7a4c, 1, m7a50, 0x27, 0x28, 1, 0, 0x48, type, 0, true);
    CreateTexture(&self->m_depths[0x14], pDevice, 0, 0x29);
    pTop = pArena->m_pTop;
    T1270_Depth(self, pDevice, 0xa, 0x400, 0x400, 1, (m7a54 >> 2) * 6, 0x2c, 0x2d, 1, 0, 0x48, type, 4, true);
    CreateTexture(&self->m_depths[0xa], pDevice, 0, 0x2e);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Depth(self, pDevice, 0xb, 0x200, 0x200, 1, m7a54 * 6, 0x2c, 0x2d, 1, 0, 0x48, type, 4, true);
    CreateTexture(&self->m_depths[0xb], pDevice, 0, 0x2e);
    T1270_Color(self, pDevice, 0x4e, (w >> 1), (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0x4e], pDevice, 0xa);
    T1270_Color(self, pDevice, 0xad, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0xad], pDevice, 0xa);
    T1270_Color(self, pDevice, 0xae, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0xae], pDevice, 0xa);
    {
        // [V 0xad6103: g_181a770 +0x218 selects w x h, otherwise 4 x 4]
        const bool full = g_181a770[0x218] != 0;
        const uint32_t w4 = full ? w : 4;
        const uint32_t h4 = full ? h : 4;
        T1270_Color(self, pDevice, 0x8a, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x8a], pDevice, 0x3d);
        T1270_Color(self, pDevice, 0x8b, (w4 >> 1), (h4 >> 1), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x8b], pDevice, 0x3d);
        T1270_Color(self, pDevice, 0x8c, w4, h4, 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x8c], pDevice, 0x3d);
        T1270_Color(self, pDevice, 0x93, w4, h4, 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0x8000, false);
        sub_0abc160(&self->m_colors[0x93], pDevice, 0x3d);
        T1270_Color(self, pDevice, 0x94, (w4 >> 2), (h4 >> 2), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x94], pDevice, 0x1c);
        T1270_Color(self, pDevice, 0x95, (w4 >> 1), (h4 >> 1), 1, 1, 0x31, 0x31, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x95], pDevice, 0x31);
    }
    T1270_Color(self, pDevice, 0x3f, (w >> 2), (h >> 2), 1, 1, 0x31, 0x31, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x3f], pDevice, 0x31);
    pTop = pArena->m_pTop;
    T1270_Color(mgr, pDevice, 0x1d, w, h, 1, 1, 0x1d, 0x1d, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x1d], pDevice, 0x1d);
    T1270_Color(mgr, pDevice, 0x1e, w, h, 1, 1, 0x1d, 0x1d, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x1e], pDevice, 0x1d);
    T1270_Depth(self, pDevice, 0x19, w << g_181a770[0x7d0], h, 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
    T1270_SetHeapCurrent(pArena, pTop);
    {
        // [V 0xad6816: g_181a770 +0x21a selects w x h, otherwise 1 x 1]
        const bool full = g_181a770[0x21a] != 0;
        T1270_Color(self, pDevice, 0x42, full ? w : 1, full ? h : 1, 1, 1, 0xa, 0xa, s60, s64, 0x28, type, 0x8000, false);
    }
    sub_0abc160(&self->m_colors[0x42], pDevice, 0xa);
    T1270_Color(self, pDevice, 6, w, h, 1, 1, 0x1c, 0x1c, s60, s64, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x6], pDevice, 0x1c);
    T1270_Color(self, pDevice, 0xa1, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0xa1], pDevice, 0xa);
    T1270_Color(self, pDevice, 0x7c, 0x22, (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x7c], pDevice, 0x36);
    T1270_Color(self, pDevice, 0x7a, (w >> 1), (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x7a], pDevice, 0x36);
    T1270_Color(self, pDevice, 0x7b, (w >> 1), (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x7b], pDevice, 0x36);
    uint8_t* const pTop5 = pArena->m_pTop;   // [V 0xad6b81] restored after targets 0xd and 0x46
    T1270_Color(self, pDevice, 5, 1, 1, 1, 1, 0x1c, 0x1c, s60, s64, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x5], pDevice, 0x1c);
    T1270_Color(self, pDevice, 7, w, h, 1, 1, 0x1c, 0x1c, s60, s64, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x7], pDevice, 0x1c);
    T1270_Color(self, pDevice, 0x15, (w >> 2), (h >> 2), 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x15], pDevice, 0x1a);
    sub_0abc2a0(&self->m_colors[0x15], pDevice, 0x1a);
    T1270_Color(self, pDevice, 0x16, (w >> 2), (h >> 2), 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&self->m_colors[0x16], pDevice, 0x1a);
    sub_0abc2a0(&self->m_colors[0x16], pDevice, 0x1a);
    T1270_Color(self, pDevice, 0x13, (w >> 2), (h >> 2), 1, 1, 2, 2, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x13], pDevice, 2);
    T1270_Color(self, pDevice, 0x17, (w >> 2), (h >> 2), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0x17], pDevice, 0x1c);
    T1270_Color(self, pDevice, 0x18, (w >> 2), (h >> 2), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x18], pDevice, 0x1c);
    T1270_Color(self, pDevice, 0x41, w, h, 1, 1, 0x31, 0x31, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x41], pDevice, 0x31);
    pTop = pArena->m_pTop;
    T1270_Color(mgr, pDevice, 8, 0x100, 0x100, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x8], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 9, 0x100, 0x100, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x9], pDevice, 0xa);
    T1270_Depth(mgr, pDevice, 8, 0x100, 0x100, 1, 1, 0x27, 0x27, 1, 0, 0x40, type, 0, false);
    T1270_Color(mgr, pDevice, 0xa, 0x80, 0x80, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xa], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xb, 0x80, 0x80, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xb], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xc, 0x40, 0x40, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xc], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xd, 0x40, 0x40, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xd], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xe, 0x20, 0x20, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xe], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xf, 0x20, 0x20, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xf], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x10, 0x10, 0x10, 1, 1, 2, 2, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x10], pDevice, 2);
    T1270_Color(mgr, pDevice, 0x11, 0x10, 0x10, 1, 1, 2, 2, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x11], pDevice, 2);
    T1270_Color(mgr, pDevice, 0x12, 0x10, 0x10, 1, 1, 2, 2, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x12], pDevice, 2);
    sub_0b0fa00(g_1959c20);
    T1270_Color(mgr, pDevice, 0x14, (w >> 2), (h >> 2), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x14], pDevice, 0xa);
    T1270_SetHeapCurrent(pArena, pTop);
    {
        // [V 0xad77cc: g_181a770 +0x195 selects half size]
        const bool half = g_181a770[0x195] != 0;
        const uint32_t w9c = half ? (w >> 1) : w;
        const uint32_t h9c = half ? (h >> 1) : h;
        T1270_Color(self, pDevice, 0x9c, w9c, h9c, 1, 1, 0x66, 0x66, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x9c], pDevice, 0x66);
        sub_0abc2a0(&self->m_colors[0x9c], pDevice, 0x66);
        T1270_Color(self, pDevice, 0x7d, w9c, h9c, 1, 1, 0x66, 0x66, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&self->m_colors[0x7d], pDevice, 0x66);
        sub_0abc2a0(&self->m_colors[0x7d], pDevice, 0x66);
    }
    uint8_t* const pTopA = pArena->m_pTop;
    T1270_PostBuffer(0x760, pDevice, 0x40, 0x40, 0x29, 0, 0, 0);
    T1270_PostBuffer(0x758, pDevice, 0x400, 0x400, 0x3e, 0, 0, 0);
    T1270_PostBuffer(0x768, pDevice, 0x10, 0x10, 0x29, 0, 0, 0);
    uint8_t* const pTopB = pArena->m_pTop;
    T1270_Color(mgr, pDevice, 0x8d, w, h, 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x8d], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x8d], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x8e, w, h, 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x8e], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x8e], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x8f, w, h, 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x8f], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x8f], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x90, w, h, 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x90], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x90], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x91, w, h, 1, 1, 0x3d, 0x3d, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x91], pDevice, 0x3d);
    sub_0abc2a0(&mgr->m_colors[0x91], pDevice, 0x3d);
    T1270_Color(mgr, pDevice, 0x92, w, h, 1, 1, 0x3d, 0x3d, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x92], pDevice, 0x3d);
    sub_0abc2a0(&mgr->m_colors[0x92], pDevice, 0x3d);
    T1270_Color(mgr, pDevice, 0x2c, w, h, 1, 1, 0x29, 0x29, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x2c], pDevice, 0x29);
    sub_0abc2a0(&mgr->m_colors[0x2c], pDevice, 0x29);
    T1270_Color(mgr, pDevice, 0x2d, (w >> 1), (h >> 1), 1, 1, 0x29, 0x29, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x2d], pDevice, 0x29);
    sub_0abc2a0(&mgr->m_colors[0x2d], pDevice, 0x29);
    T1270_Color(mgr, pDevice, 0x28, w, h, 1, 1, 3, 3, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x28], pDevice, 3);
    T1270_Color(mgr, pDevice, 0x29, (w >> 1), (h >> 1), 1, 1, 3, 3, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x29], pDevice, 3);
    T1270_Color(mgr, pDevice, 0x2a, w, h, 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x2a], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x2b, w, h, 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x2b], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x31, (w >> 1), (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x31], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x32, (w >> 1), (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x32], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x35, w, h, 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x35], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x35], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x36, w, h, 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x36], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x36], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x37, (w >> 1), (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x37], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x37], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x38, (w >> 1), (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x38], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x38], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x39, w, h, 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x39], pDevice, 0x36);
    sub_0abc2a0(&mgr->m_colors[0x39], pDevice, 0x36);
    T1270_Color(mgr, pDevice, 0x3a, (w >> 1), (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x3a], pDevice, 0x36);
    sub_0abc2a0(&mgr->m_colors[0x3a], pDevice, 0x36);
    T1270_Color(mgr, pDevice, 0x3c, (w >> 1), (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x3c], pDevice, 0x36);
    sub_0abc2a0(&mgr->m_colors[0x3c], pDevice, 0x36);
    T1270_Color(mgr, pDevice, 0x3e, (w >> 1), (h >> 1), 1, 1, 0x36, 0x36, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x3e], pDevice, 0x36);
    sub_0abc2a0(&mgr->m_colors[0x3e], pDevice, 0x36);
    T1270_Color(mgr, pDevice, 0x47, (w >> 1), (h >> 1), 1, 1, 0x31, 0x31, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x47], pDevice, 0x31);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTopB);
    T1270_SetHeapCurrent(pArena, pTopA);
    T1270_Color(mgr, pDevice, 0x40, (w >> 2), (h >> 2), 1, 1, 0x31, 0x31, 1, 0, 0xa8, type, 0x2000, false);
    sub_0abc160(&mgr->m_colors[0x40], pDevice, 0x31);
    sub_0abc2a0(&mgr->m_colors[0x40], pDevice, 0x31);
    T1270_UpdatePeak(pArena);
    T1270_Depth(self, pDevice, 0xc, (w >> 1), (h >> 1), 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0xc], pDevice, 0, 0x15);
    T1270_Color(self, pDevice, 0x6c, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&self->m_colors[0x6c], pDevice, 0xa);
    T1270_Depth(self, pDevice, 0xd, w, h, 1, 1, 0x2c, 0x2d, 1, 0, 0x48, type, 0, false);
    CreateTexture(&self->m_depths[0xd], pDevice, 0, 0x2e);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTop5);
    T1270_Color(mgr, pDevice, 0x43, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x43], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x44, w, h, 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x44], pDevice, 0x22);
    T1270_Color(mgr, pDevice, 0x45, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x45], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x46, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x46], pDevice, 0xa);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTop5);
    T1270_Color(self, pDevice, 0xb1, (w >> 3), (h >> 3), 1, 1, 0x1c, 0x1c, 1, 0, 0x20, type, 0, false);
    T1270_Color(self, pDevice, 0xb2, 0x20, 0x20, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0xb2], pDevice, 0xa);
    T1270_Color(self, pDevice, 0xb3, 0x10, 0x10, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0xb3], pDevice, 0xa);
    {
        Unk_AllocContext ctx = { 0x35 };   // the only target of this function not in context 0x11 [V 0xad9280]
        sub_0abcc40(self, pDevice, &ctx, 0xb4, 1, 1, 1, 1, 0x29, 0x29, 1, 0, 0x28, type, 0, false);
    }
    sub_0abc160(&self->m_colors[0xb4], pDevice, 0x29);
    if (!g_181a770[0x471])   // else created earlier [V 0xad5611]
    {
        T1270_Color(self, pDevice, 0x9b, (w >> 2), (h >> 2), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
        sub_0abc160(&self->m_colors[0x9b], pDevice, 0xa);
    }
    if (g_181a770[0x216])   // otherwise called after targets 0xa2..0x34 [V 0xad9e97]
        sub_0adb4e0(pDevice, pArena, type, w, h);
    // UNRESOLVED: byte +0xd8 of g_1524a70 (inside Unk_1524a70::pad_cc) skips this block when set.
    if (((const uint8_t*)&g_1524a70)[0xd8] == 0)
    {
        pTop = pArena->m_pTop;
        T1270_Color(mgr, pDevice, 0x6a, w, h, 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0x8000, false);
        sub_0abc160(&mgr->m_colors[0x6a], pDevice, 0x22);
        sub_0abc2a0(&mgr->m_colors[0x6a], pDevice, 0x22);
        T1270_Color(mgr, pDevice, 0x6b, w, h, 1, 1, 0x22, 0x22, 1, 0, 0xa8, type, 0x8000, false);
        sub_0abc160(&mgr->m_colors[0x6b], pDevice, 0x22);
        sub_0abc2a0(&mgr->m_colors[0x6b], pDevice, 0x22);
        {
            Unk_AllocContext ctx = { 0x11 };
            sub_0b85680(*(Unk_PostBuffer**)(g_1a75f30 + 0x798), pDevice, &ctx, ((w * 4 + 0x1c) & ~0x1fu) * ((h + 7) & ~7u),
                        0, 0x88, 0, NULL);
        }
        {
            Unk_AllocContext ctx = { 0x11 };
            sub_0b85760(*(Unk_PostBuffer**)(g_1a75f30 + 0x7a0), pDevice, &ctx, 0xc, h * w * 8, 1, NULL);
        }
        T1270_UpdatePeak(pArena);
        T1270_SetHeapCurrent(pArena, pTop);
    }
    T1270_Color(mgr, pDevice, 0x4b, (w >> 2), (h >> 2), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0x4b], pDevice, 0xa);
    T1270_Depth(mgr, pDevice, 0xe, (w >> 2), (h >> 2), 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
    CreateTexture(&mgr->m_depths[0xe], pDevice, 0, 0x15);
    T1270_Color(self, pDevice, 0x1a, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&self->m_colors[0x1a], pDevice, 0xa);
    pTop = pArena->m_pTop;
    T1270_Color(mgr, pDevice, 0x1b, w, h, 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x1b], pDevice, 0x1a);
    sub_0abc2a0(&mgr->m_colors[0x1b], pDevice, 0x1a);
    {
        // [V 0xad98e1: with g_181a770 +0x7d0 set the arena is not rewound and target 0x1c is twice as wide]
        uint32_t w1c;
        if (g_181a770[0x7d0])
        {
            w1c = w * 2;
        }
        else
        {
            T1270_SetHeapCurrent(pArena, pTop);
            w1c = w;
        }
        T1270_Color(mgr, pDevice, 0x1c, w1c, h, 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    }
    sub_0abc160(&mgr->m_colors[0x1c], pDevice, 0x1a);
    sub_0abc2a0(&mgr->m_colors[0x1c], pDevice, 0x1a);
    pTop = pArena->m_pTop;
    T1270_Color(mgr, pDevice, 0xa2, w, h, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0x8000, false);
    sub_0abc160(&mgr->m_colors[0xa2], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0xa3, (w >> 2), (h >> 2), 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xa3], pDevice, 0xa);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_Color(mgr, pDevice, 0x33, 0x40, 0x40, 1, 1, 0x36, 0x36, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x33], pDevice, 0x36);
    T1270_Color(mgr, pDevice, 0x34, 0x40, 1, 1, 1, 0x29, 0x29, 1, 0, 0xa8, 0, 0, false);
    sub_0abc160(&mgr->m_colors[0x34], pDevice, 0x29);
    sub_0abc2a0(&mgr->m_colors[0x34], pDevice, 0x29);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTop);
    if (!g_181a770[0x216])
        sub_0adb4e0(pDevice, pArena, type, w, h);
    {
        // Halved width only when the screen is not taller than wide [V 0xad9ee8 setae; shr].
        const uint32_t wa5 = w >> (w >= h);
        T1270_Color(mgr, pDevice, 0xa5, wa5, (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xa5], pDevice, 0x22);
        T1270_Color(mgr, pDevice, 0xa6, wa5, (h >> 1), 1, 1, 0x22, 0x22, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xa6], pDevice, 0x22);
        T1270_Depth(mgr, pDevice, 0x10, wa5, (h >> 1), 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
        CreateTexture(&mgr->m_depths[0x10], pDevice, 0, 0x15);
        T1270_Color(mgr, pDevice, 0xa7, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xa7], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xa7], pDevice, 0xa);
        T1270_Color(mgr, pDevice, 0xa9, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xa9], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xa9], pDevice, 0xa);
        T1270_Color(mgr, pDevice, 0xa8, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xa8], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xa8], pDevice, 0xa);
        T1270_Color(mgr, pDevice, 0xaa, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xaa], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xaa], pDevice, 0xa);
        T1270_Color(mgr, pDevice, 0xac, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xac], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xac], pDevice, 0xa);
        T1270_Color(mgr, pDevice, 0xab, wa5, (h >> 1), 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
        sub_0abc160(&mgr->m_colors[0xab], pDevice, 0xa);
        sub_0abc2a0(&mgr->m_colors[0xab], pDevice, 0xa);
    }
    {
        // [V 0xada449: g_181a770 +0x218 again selects w x h, otherwise 4 x 4]
        const bool full = g_181a770[0x218] != 0;
        const uint32_t w4 = full ? w : 4;
        const uint32_t h4 = full ? h : 4;
        pTop = pArena->m_pTop;
        T1270_Color(mgr, pDevice, 0x80, w4, h4, 1, 1, 0x31, 0x31, 1, 0, 0xa8, type, 0x8000, false);
        sub_0abc160(&mgr->m_colors[0x80], pDevice, 0x31);
        T1270_Depth(mgr, pDevice, 0xf, w4, h4, 1, 1, 0x13, 0x14, 1, 0, 0x48, type, 0, false);
        CreateTexture(&mgr->m_depths[0xf], pDevice, 0, 0x15);
        T1270_Color(mgr, pDevice, 0x81, (w4 >> 1), (h4 >> 1), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x81], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x82, (w4 >> 1), (h4 >> 1), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x82], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x83, (w4 >> 1), (h4 >> 1), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x83], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x84, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x84], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x85, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x85], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x86, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x86], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x87, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x87], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x88, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x88], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x89, (w4 >> 2), (h4 >> 2), 1, 1, 0x3d, 0x3d, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x89], pDevice, 0x3d);
        T1270_Color(mgr, pDevice, 0x96, w4, h4, 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0x8000, false);
        sub_0abc160(&mgr->m_colors[0x96], pDevice, 0x1c);
        T1270_Color(mgr, pDevice, 0x97, (w4 >> 1), (h4 >> 1), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x97], pDevice, 0x1c);
        T1270_Color(mgr, pDevice, 0x98, (w4 >> 1), (h4 >> 1), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x98], pDevice, 0x1c);
        T1270_Color(mgr, pDevice, 0x99, (w4 >> 2), (h4 >> 2), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x99], pDevice, 0x1c);
        T1270_Color(mgr, pDevice, 0x9a, (w4 >> 2), (h4 >> 2), 1, 1, 0x1c, 0x1c, 1, 0, 0x28, type, 0, false);
        sub_0abc160(&mgr->m_colors[0x9a], pDevice, 0x1c);
        T1270_UpdatePeak(pArena);
        T1270_SetHeapCurrent(pArena, pTop);
    }
    // UNRESOLVED: result discarded (call kept) [V 0xadae37: rax overwritten right after].
    sub_0ac0580(mgr);
    sub_0b854f0(*(Unk_PostBuffer**)(g_1a75f30 + 0x6f8));
    {
        Unk_AllocContext ctx = { 0x11 };
        sub_0b85680(*(Unk_PostBuffer**)(g_1a75f30 + 0x6f8), pDevice, &ctx, (h >> 1) * 4, 0, 0x88, 0, NULL);
    }
    T1270_Color(mgr, pDevice, 0x4c, 0x1e0, 0x10e, 1, 1, 0xa, 0xa, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x4c], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x4c], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x4a, 0x1e0, 0x10e, 7, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x4a], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x7e, 0x80, (((h+0x3f) >> 6) * ((w+0x7f) >> 7)), 1, 1, 3, 3, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x7e], pDevice, 3);
    sub_0abc2a0(&mgr->m_colors[0x7e], pDevice, 3);
    T1270_Color(mgr, pDevice, 0x7f, 0x80, 0x40, 1, 1, 3, 3, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x7f], pDevice, 3);
    sub_0abc2a0(&mgr->m_colors[0x7f], pDevice, 3);
    T1270_Color(mgr, pDevice, 0x4d, 0x1e0, 0x10e, 1, 1, 0xa, 0xa, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x4d], pDevice, 0xa);
    T1270_Color(mgr, pDevice, 0x26, w, h, 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x26], pDevice, 0x1a);
    sub_0abc2a0(&mgr->m_colors[0x26], pDevice, 0x1a);
    T1270_Color(mgr, pDevice, 0x25, w, h, 1, 1, 0x1a, 0x1a, 1, 0, 0xa8, type, 0, false);
    sub_0abc160(&mgr->m_colors[0x25], pDevice, 0x1a);
    sub_0abc2a0(&mgr->m_colors[0x25], pDevice, 0x1a);
    T1270_Color(mgr, pDevice, 0xb0, 0x100, 0x5a, 1, 1, 0x36, 0x36, 1, 0, 0x28, type, 0, false);
    sub_0abc160(&mgr->m_colors[0xb0], pDevice, 0x36);
    sub_0abc2a0(&mgr->m_colors[0xb0], pDevice, 0x36);
    T1270_UpdatePeak(pArena);
    T1270_SetHeapCurrent(pArena, pTop);
    T1270_UpdatePeak(pArena);
    self->m_7a20[0] = self->m_depths[1].m_surfaces[0];   // [V 0xadb44b..0xadb45c]

    // UNRESOLVED: the arenas of contexts 0xd, 0xf and 0x10 are fetched and the results dropped.
    {
        Unk_AllocContext ctx = { 0xd };
        ((AllocatorHeap*)sub_0c7d170(&ctx))->sub_0c7ebb0();
    }
    {
        Unk_AllocContext ctx = { 0xf };
        ((AllocatorHeap*)sub_0c7d170(&ctx))->sub_0c7ebb0();
    }
    {
        Unk_AllocContext ctx = { 0x10 };
        ((AllocatorHeap*)sub_0c7d170(&ctx))->sub_0c7ebb0();
    }
}

// @func 0x00adb4e0
// Creates a fixed set of render targets in g_17a1290 from the arena pArena and then returns the
// arena to where it started (its peak use kept in s_180cba4).  Recreates the two buffers at
// g_1a75f30 +0x720 (0x10000 bytes) and +0x790 first.  Targets 0x9d, 0xa0, 0x1f..0x22, 0x9e and
// 0x9f are sized from w x h (/8, /2, /16, /128, /1024 rounded up); the others are fixed.  Each
// colour target then gets its views through sub_0abc160 / sub_0abc2a0 with the format.  The
// formats and the meaning of `type` are UNRESOLVED.  Caller sub_0ad4210.
void sub_0adb4e0(Unk_GfxDevice* pDevice, HeapArena* pArena, uint32_t type, uint32_t w, uint32_t h)
{
    Unk_RenderTargetMgr* mgr = (Unk_RenderTargetMgr*)g_17a1290;
    uint8_t* const pSaved = pArena->m_pTop;

    Unk_PostBuffer* pBuf = *(Unk_PostBuffer**)(g_1a75f30 + 0x720);
    sub_0b854f0(pBuf);
    {
        Unk_AllocContext ctx = { 0x11 };
        sub_0b85680(*(Unk_PostBuffer**)(g_1a75f30 + 0x720), pDevice, &ctx, 0x10000, 0, 0x88, 0, NULL);
    }
    sub_0b854f0(*(Unk_PostBuffer**)(g_1a75f30 + 0x790));
    {
        Unk_AllocContext ctx = { 0x11 };
        sub_0b85550(*(Unk_PostBuffer**)(g_1a75f30 + 0x790), pDevice, &ctx, 0x80, 0x20, 0x80, 0xa, 0);
    }

    T1270_Create(mgr, pDevice, 0xaf, 0x10, 0x800, 1, 2, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0xaf], pDevice, 2);
    sub_0abc2a0(&mgr->m_colors[0xaf], pDevice, 2);
    T1270_Create(mgr, pDevice, 0x71, 0x200, 4, 1, 2, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x71], pDevice, 2);
    sub_0abc2a0(&mgr->m_colors[0x71], pDevice, 2);
    T1270_Create(mgr, pDevice, 0x73, 0x200, 4, 0x20, 2, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x73], pDevice, 2);
    sub_0abc2a0(&mgr->m_colors[0x73], pDevice, 2);
    T1270_Create(mgr, pDevice, 0x72, 0x200, 4, 1, 2, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x72], pDevice, 2);
    sub_0abc2a0(&mgr->m_colors[0x72], pDevice, 2);
    T1270_Create(mgr, pDevice, 0x74, 0x200, 0x200, 1, 0x22, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x74], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x74], pDevice, 0x22);
    T1270_Create(mgr, pDevice, 0x76, 0x200, 0x200, 0x20, 0x22, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x76], pDevice, 0x22);
    sub_0abc2a0(&mgr->m_colors[0x76], pDevice, 0x22);
    T1270_Create(mgr, pDevice, 0x75, 0x200, 0x200, 1, 0xa, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x75], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x75], pDevice, 0xa);
    T1270_Create(mgr, pDevice, 0x77, 0x200, 0x200, 1, 2, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x77], pDevice, 2);
    sub_0abc2a0(&mgr->m_colors[0x77], pDevice, 2);
    T1270_Create(mgr, pDevice, 0x78, 0x200, 0x200, 1, 0xa, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x78], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x78], pDevice, 0xa);

    T1270_Create(mgr, pDevice, 0x9d, w, h, 1, 0xa, 0x28, type);
    sub_0abc160(&mgr->m_colors[0x9d], pDevice, 0xa);
    T1270_Create(mgr, pDevice, 0xa0, w >> 3, h >> 3, 1, 0xa, 0x28, type);
    sub_0abc160(&mgr->m_colors[0xa0], pDevice, 0xa);
    T1270_Create(mgr, pDevice, 0x1f, (w + 1) >> 1, (h + 1) >> 1, 1, 0x36, 0x28, type);
    sub_0abc160(&mgr->m_colors[0x1f], pDevice, 0x36);
    T1270_Create(mgr, pDevice, 0x20, (w + 0xf) >> 4, (h + 0xf) >> 4, 1, 0x36, 0x28, type);
    sub_0abc160(&mgr->m_colors[0x20], pDevice, 0x36);
    T1270_Create(mgr, pDevice, 0x21, (w + 0x7f) >> 7, (h + 0x7f) >> 7, 1, 0x36, 0x28, type);
    sub_0abc160(&mgr->m_colors[0x21], pDevice, 0x36);
    T1270_Create(mgr, pDevice, 0x22, (w + 0x3ff) >> 10, (h + 0x3ff) >> 10, 1, 0x36, 0x28, type);
    sub_0abc160(&mgr->m_colors[0x22], pDevice, 0x36);

    T1270_Create(mgr, pDevice, 0x9e, w, h, 1, 0xa, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x9e], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x9e], pDevice, 0xa);
    T1270_Create(mgr, pDevice, 0x9f, w, h, 1, 0xa, 0xa8, type);
    sub_0abc160(&mgr->m_colors[0x9f], pDevice, 0xa);
    sub_0abc2a0(&mgr->m_colors[0x9f], pDevice, 0xa);

    const uint32_t used = (uint32_t)(pArena->m_pTop - pArena->field_10);
    if (used > s_180cba4)
        s_180cba4 = used;
    T1270_SetHeapCurrent(pArena, pSaved);
}
