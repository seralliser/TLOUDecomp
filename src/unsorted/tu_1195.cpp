// Reconstruction of TU 1195 (0xa69f30..0xa6a25e, 6 functions, all reconstructed).
//
// Path UNRESOLVED: no source-path string.  It sits between
// ndlib/lights/dynamic-light-game-interface.cpp (TU 1194) and ndlib/ndphys/wind.cpp (TU 1196).
//
// What it is [I]: the list of god-ray quads (g_17585f0, Unk_GodRayList in unk/ndlib-fx.h).
// GodRayEmitter::Active::Update adds a quad per frame; when a view collects its lights
// (sub_0abb470) every quad becomes a light of runtime type 3 (sub_0a666a0).  Renderer code of
// ndlib/lights.  No names with image evidence.
//
// Reconstructed by render-101.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/startup.h"      // g_1524a70
#include "unk/process.h"      // Unk_1524a70_18, Unk_1524a70_20
#include "unk/render.h"       // sub_0a6a190, sub_0abb420
#include "unk/ndlib-fx.h"     // Unk_GodRayList, sub_0a666a0

// @func 0x00a69f30 sym=_ZL11sub_0a69f30PcmPKcz
// @func 0x00a69ff0 sym=_ZL11sub_0a69ff0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a69f30, sub_0a69ff0)

alignas(16) U8 g_17585f0[sizeof(Unk_GodRayList)];   // a Unk_GodRayList (declared as bytes in the header)

// @func 0x00a6a110
// Appends a quad; ignored when the list is full.  Caller: GodRayEmitter::Active::Update.
void sub_0a6a110(void* pList, U32 id, const Unk_Vec4* pCorners, const Unk_Vec4* pColor,
                 float a, float b, float c, float d, float e, float f, bool flag)
{
    Unk_GodRayList* p = (Unk_GodRayList*)pList;
    const U32 index = p->m_count;
    if (index >= 24)
        return;
    Unk_GodRayQuad& q = p->m_quads[index];
    q.m_id = id;
    q.m_44 = a;
    q.m_48 = b;
    q.m_color = *pColor;
    q.m_60 = c;
    q.m_64 = d;
    q.m_68 = e;
    q.m_6c = f;
    q.m_70 = flag;
    for (U32 i = 0; i < 4; ++i)
        q.m_corners[i] = pCorners[i];
    p->m_count = index + 1;
}

// @func 0x00a6a190
// Registers 'count' quads in the view's light list.  The first argument is never read: the caller
// passes count and quads from the frame block (+0x828, +0xf8).  Caller: sub_0abb470.
void sub_0a6a190(uint8_t*, Unk_RenderViewCtx* pView, uint32_t count, void* pQuads)
{
    const Unk_GodRayQuad* q = (const Unk_GodRayQuad*)pQuads;
    for (; count != 0; --count, ++q) {
        Unk_RuntimeLightList* pList = (Unk_RuntimeLightList*)sub_0abb420(pView);
        const Unk_Vec4 color = q->m_color;
        sub_0a666a0(pList, pView, q->m_id, (const Unk_Vec4f*)q->m_corners, (const Unk_Vec4f*)&color, q->m_70,
                    q->m_44, q->m_48, q->m_60, q->m_64, q->m_68, q->m_6c);
    }
}

// @func 0x00a6a220
// Empties the list unless the clocks are stopped (g_1524a70.field_20 +0x17) or the float at
// g_1524a70.field_18 +0xa8 (clock +0x90, +0x18) is 0.  Caller: 0xef90 (common-drawscript.cpp).
void sub_0a6a220(U32* pCount)
{
    if (g_1524a70.field_20->field_17)
        return;
    if (*(const float*)((const U8*)g_1524a70.field_18 + 0xa8) != 0.0f)
        *pCount = 0;
}

// @func 0x00a6a250
// Static initialiser (init-table slot 0x1555320) of the list.
void sub_0a6a250()
{
    ((Unk_GodRayList*)g_17585f0)->m_count = 0;
}
