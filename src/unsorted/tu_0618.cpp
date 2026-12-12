// tu_0618.cpp
//
// TU 618 (0x6259f0..0x6261a1, 6 functions; all reconstructed here).  Reconstruction by render-50;
// the draw slot 0x625ad0 by render-74.
// No source-path string; db/curated/tu_modules.csv places it in game/render/gui by neighbour
// interpolation (between TU 617 and TU 619, HUD element TUs used by hud.cpp, TU 606).
//
// One HUD element, Unk_Hud14c7f90 (unk/render.h), and a colour-curve lookup with no callers in
// the image (probably the out-of-line copy of a helper inlined in the draw).  Names are
// placeholders; roles INFERRED.
//
// The draw (render-74) reads the health-bar layout record *(LookupPointer(0x9353ed16) +0x90) through
// byte offsets; the constants 0x10fd380..0x10fd3a0 are the unsigned int-to-float idiom of the
// segment index.
#include <stddef.h>
#include <stdint.h>

#include "unk/render.h"     // Unk_Hud14c7f90
#include "unk/simd-vec.h"   // Unk_Vec4
#include "unk/game-hud.h"   // HudGameState, sub_0af9ce0
#include "unk/game-net.h"   // sub_0610870
#include "unk/process.h"    // GetProcessDeltaTime
#include "unk/script.h"     // LookupPointer
#include <string.h>         // memcpy

// INFERRED: key of a descending colour curve (key, rgba, next), 0x20 bytes [V 0x625a03..0x625a45].
struct Unk_HudCurveKey
{
    float            m_key;      // +0x00
    float            m_value[4]; // +0x04 (unaligned)
    uint8_t          pad_14[4];
    Unk_HudCurveKey* m_next;     // +0x18
};

// @func 0x006259f0
// Walks forward while the next key is greater than t, then interpolates linearly towards the next
// key (or returns the last value).  An empty curve gives (1, 1, 1, 1) (0x10fd350).  [V]
Unk_Vec4 sub_06259f0(const Unk_HudCurveKey* pKey, float t)
{
    if (pKey == NULL)
        return Unk_Vec4(_mm_set1_ps(1.0f));
    const Unk_HudCurveKey* pNext;
    while ((pNext = pKey->m_next) != NULL && pNext->m_key > t)
        pKey = pNext;
    const __m128 v = _mm_setr_ps(pKey->m_value[0], pKey->m_value[1], pKey->m_value[2], pKey->m_value[3]);
    if (pNext == NULL)
        return Unk_Vec4(v);
    const float f = (pKey->m_key - t) / (pKey->m_key - pNext->m_key);
    const __m128 d = _mm_sub_ps(_mm_loadu_ps(pNext->m_value), v);
    return Unk_Vec4(_mm_add_ps(v, _mm_mul_ps(_mm_set1_ps(f), d)));
}

// @func 0x00625a90
// Element bit 0x100; the base members are written here.  [V]
Unk_Hud14c7f90::Unk_Hud14c7f90()
{
    m_1c = 0;
    m_30.m[0] = 1.0f;
    m_30.m[1] = 1.0f;
    m_30.m[2] = 1.0f;
    m_30.m[3] = 1.0f;
    m_08 = 0x100u;
    m_0c = 1;
    m_10 = 0;
    m_14 = 0;
    m_40 = 1.0f;
}

// Copies of a sprite record of the layout (the image copies 0x60 bytes).  INFERRED helpers (inlined
// at each use).  Fill: [0, ext] (size.x scaled, texcoord u1 = ext); Bar: [u0, u1] (position moved to
// u0, size.x scaled by u1 - u0, texcoords u0 / u1).  The colour comes from pColor.
static inline void Tu618_Fill(Unk_NdHudSprite* pOut, const Unk_NdHudSprite* pSrc, float ext, const void* pColor)
{
    *pOut = *pSrc;
    pOut->m_size.x = ext * pOut->m_size.x;
    pOut->m_uv[2] = ext;
    memcpy(pOut->m_color, pColor, 0x10);
}
static inline void Tu618_Bar(Unk_NdHudSprite* pOut, const Unk_NdHudSprite* pSrc, float u0, float u1,
                             const void* pColor)
{
    *pOut = *pSrc;
    pOut->m_pos.x = pOut->m_size.x * u0 + pOut->m_pos.x;
    pOut->m_size.x = (u1 - u0) * pOut->m_size.x;
    pOut->m_uv[0] = u0;
    pOut->m_uv[2] = u1;
    memcpy(pOut->m_color, pColor, 0x10);
}

// @func 0x00625ad0 sym=_ZN14Unk_Hud14c7f904DrawEPv
// Slot +0x18: the health bar.  Layout record *(LookupPointer(0x9353ed16) +0x90); offset = hud +0x5c8
// + layout +0x00; alpha = max(HudGameState +0x11a8, +0x1180).  First +0x11b4 segment quads (texture
// of layout +0x20 -> +0x00, step layout +0x10, size layout +0x20 -> +0x14).  Then the bar of
// sprite *(layout +0x78): value cur = +0x118c / +0x1194; target +0x1190 / +0x1194 only while
// layout +0x68 > +0x119c; m_40 follows it (jumps when +0x11c4, which also calls sub_0610870,
// else approaches at layout +0x6c per second).  The bar shows [0, min(cur, m_40)] in colour
// layout +0x28 and the difference up to max in layout +0x48 (gain, cur + +0x11b0 when +0x118c >= 0)
// or +0x38 (loss); then sprite *(layout +0x70), and with +0x11ac >= 0 sprites *(layout +0x80) and
// *(layout +0x88) (extent +0x11ac).  The display window aspect is set and not restored here.  The
// quad state has no batch.  Roles INFERRED.  [V]
void Unk_Hud14c7f90::Draw(void* pWin)
{
    Unk_HudQuadState state;
    state.m_batch = NULL;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);
    g_15ffd00->SetDisplayWindowAspect((Unk_WindowContext*)pWin, true, 0, 0, 400.0f);
    const uint8_t* L = *(const uint8_t* const*)((const uint8_t*)LookupPointer(0x9353ed16) + 0x90);
    Unk_GameHud* pHud = g_15ffd00;
    Unk_HudVec2 offset;
    offset.x = ((const Unk_HudVec2*)((const uint8_t*)pHud + 0x5c8))->x + ((const Unk_HudVec2*)L)->x;
    offset.y = ((const Unk_HudVec2*)((const uint8_t*)pHud + 0x5c8))->y + ((const Unk_HudVec2*)L)->y;
    HudGameState* gs = pHud->m_gameState;
    const uint8_t* pSeg = *(const uint8_t* const*)(L + 0x20);
    const float alpha = gs->m_11a8 > gs->m_1180 ? gs->m_11a8 : gs->m_1180;
    if (sub_0af9ce0(&state, sub_0af6920(sub_0af54e0(*(const uint32_t*)pSeg, 0)), NULL, NULL))
    {
        const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha}};
        for (uint32_t i = 0; i < (uint32_t)gs->m_11b4; ++i)
        {
            const float f = (float)i;
            Unk_HudVec2 p0;
            p0.x = (((const float*)L)[0] + ((const float*)L)[2]) + f * ((const float*)L)[4];
            p0.y = (((const float*)L)[1] + ((const float*)L)[3]) + f * ((const float*)L)[5];
            const Unk_HudVec2* pSize = (const Unk_HudVec2*)(*(const uint8_t* const*)(L + 0x20) + 0x14);
            Unk_HudVec2 p1;
            p1.x = pSize->x + p0.x;
            p1.y = pSize->y + p0.y;
            const Unk_HudVec2 uv0 = {0.0f, 0.0f};
            const Unk_HudVec2 uv1 = {1.0f, 1.0f};
            const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
            Unk_HudQuad quad;
            sub_0af8000(&quad, &p0, &p1, &color, &color, &uv0, &uv1, &color1);
            sub_0af9970(&state, &quad, 1.0f);
        }
        sub_0af9ab0(&state, false);
    }
    float cur = (float)gs->m_118c / (float)gs->m_1194;
    const float tgt = (float)gs->m_1190 / (float)gs->m_1194;
    float v = cur;
    if (tgt > cur && *(const float*)(L + 0x68) > gs->m_119c)
        v = tgt;
    if (gs->m_11c4 != 0)
    {
        m_40 = v;
        sub_0610870(g_15ffd00, false);
    }
    else
    {
        const float rate = *(const float*)(L + 0x6c);
        float step = GetProcessDeltaTime() * rate;
        step = step > 0.0f ? step : 0.0f;
        const float d = v - m_40;
        float move;
        if (0.0f > d)
            move = d > -step ? d : -step;
        else
            move = d < step ? d : step;
        m_40 = m_40 + move;
    }
    if (gs->m_118c >= 0)
    {
        const float c = cur + gs->m_11b0;
        cur = c < 1.0f ? c : 1.0f;
    }
    const float m = m_40;
    const Unk_NdHudSprite* pBar = *(const Unk_NdHudSprite* const*)(L + 0x78);
    Unk_NdHudSprite a;
    if (cur > m)
    {
        Tu618_Fill(&a, pBar, m, L + 0x28);
        sub_0af69d0(NULL, &a, &offset, alpha);
        Unk_NdHudSprite b;
        Tu618_Bar(&b, *(const Unk_NdHudSprite* const*)(L + 0x78), m_40, cur, L + 0x48);
        sub_0af69d0(NULL, &b, &offset, alpha);
    }
    else if (m > cur)
    {
        Tu618_Fill(&a, pBar, cur, L + 0x28);
        sub_0af69d0(NULL, &a, &offset, alpha);
        Unk_NdHudSprite b;
        Tu618_Bar(&b, *(const Unk_NdHudSprite* const*)(L + 0x78), cur, m_40, L + 0x38);
        sub_0af69d0(NULL, &b, &offset, alpha);
    }
    else
    {
        Tu618_Fill(&a, pBar, m, L + 0x28);
        sub_0af69d0(NULL, &a, &offset, alpha);
    }
    sub_0af69d0(NULL, *(Unk_NdHudSprite* const*)(L + 0x70), &offset, alpha);
    if (gs->m_11ac >= 0.0f)
    {
        sub_0af69d0(NULL, *(Unk_NdHudSprite* const*)(L + 0x80), &offset, alpha);
        Unk_NdHudSprite c = **(const Unk_NdHudSprite* const*)(L + 0x88);
        const float e = gs->m_11ac;
        c.m_size.x = e * c.m_size.x;
        c.m_uv[2] = e;
        sub_0af69d0(NULL, &c, &offset, alpha);
    }
}

// @func 0x00626190 sym=_ZN14Unk_Hud14c7f90D0Ev
// @func 0x00626180 sym=_ZN14Unk_Hud14c7f90D2Ev
Unk_Hud14c7f90::~Unk_Hud14c7f90()
{
}

// @func 0x006261a0
void Unk_Hud14c7f90::vf_10()
{
}
