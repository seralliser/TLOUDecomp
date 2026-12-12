// tu_0611.cpp
//
// TU 611 (0x618a00..0x61b845, 11 functions, all reconstructed here).  Reconstruction by render-50;
// the draw slot 0x61b440 and its helpers 0x61a980, 0x61a400, 0x61b0d0 by render-74; the icon draw
// 0x618f30 by render-81.
// No source-path string; db/curated/tu_modules.csv places it in game/render/gui by neighbour
// interpolation (between TU 610 and TU 612, HUD element TUs used by hud.cpp, TU 606).
//
// The interaction-icon HUD element Unk_Hud14c7bd8 (unk/render.h).  Its update fades the icon
// records of the current HUD's HudGameState (m_records, unk/game-hud.h) in and out.  Names are
// placeholders; roles INFERRED.
//
// The draw (render-74) reads the layout record LookupPointer(0x9353ed16) through byte offsets: +0x28
// material list, +0x58 icon layout (default position +0x00, text boxes +0xe8 / +0x118, text colours
// +0x148 / +0x158, weapon prompt entries +0x1b0 / +0x218 / +0x280 / +0x2e8; icon entries in its
// list +0x168, next +0xf0), +0x5d8 override record.  g_1526220 is indexed by screen there.
// The icon draw 0x618f30 (render-81) reads the icon entry (pNode) at +0x04..+0xec, the bar record
// at entry +0xb8 and the sprite sheet LookupPointer(0x068cd459) (Unk_6274b0Sheet).  The roles of
// the pickup callees (TU 510 sub_04e6dc0 / sub_04e6ba0 / sub_04e6c70, TU 684 sub_06bf0a0 /
// sub_06bf2a0, TU 660 sub_06755c0), of the MeleeWeapon counts (slots +0x740 / +0x748,
// sub_06c97c0 / sub_06c97d0) and of the object behind NdGameObject slot +0x1e8 are UNRESOLVED.
#include <stddef.h>
#include <stdint.h>

#include "unk/bound-frame.h"   // BoundFrame::GetLocatorWs
#include "unk/game-hud.h"      // HudGameState, Unk_HudInteractRecord
#include "unk/process.h"       // GetProcessDeltaTime
#include "unk/render.h"        // Unk_Hud14c7bd8, g_15ffd00, sub_0af6800, sub_0af7260, g_1600110
#include "unk/script.h"        // LookupPointer
#include "unk/startup.h"       // g_156a480
#include "unk/game-player.h"   // sub_04e6af0, sub_04e6dc0, sub_04e6ba0, sub_04e6c70 (render-74)
#include "unk/game-weapon.h"   // sub_06bf0a0; sub_06c93a0, sub_06c97c0, sub_06c97d0, sub_06755c0, sub_06bf2a0 (render-81)
#include "unk/game-ai.h"       // GetPlayer (render-81)
#include "unk/game-net.h"      // g_151dbf8 (Unk_NetBuffManager::sub_038d710) (render-81)
#include "unk/msg.h"           // sub_0c84640 (PrintToActiveMsgOutput)
#include "unk/text.h"          // sub_0be50f0, g_1a89460
#include <math.h>              // sqrtf

// INFERRED helper (the same sequence is inlined at every use): moves cur towards target by at most
// step (step clamped to >= 0).  [V 0x618d85..0x618dcd]
static inline float Tu611_Approach(float cur, float target, float step)
{
    step = step > 0.0f ? step : 0.0f;
    const float d = target - cur;
    float move;
    if (d < 0.0f)
        move = d > -step ? d : -step;
    else
        move = d < step ? d : step;
    return cur + move;
}

// Defined below (same TU).
void sub_0618cf0(Unk_HudInteractRecord* pRec, uint32_t flags);

// @func 0x00618a00
// Element bit 0x200; note m_0c = 0 here.  [V]
Unk_Hud14c7bd8::Unk_Hud14c7bd8(const void* pDef)
{
    m_1c = 0;
    m_30.m[0] = 1.0f;
    m_30.m[1] = 1.0f;
    m_30.m[2] = 1.0f;
    m_30.m[3] = 1.0f;
    m_40.m_words[0] = 0;
    m_40.m_words[1] = 0;
    m_40.m_index = 0xffffffffu;
    m_08 = 0x200u;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0;
    m_40 = sub_0af6800(*(uint8_t* const*)((const uint8_t*)pDef + 0x58) + 8);
}

// @func 0x00618a70
// Slot +0x10.  Records 0 and 3 are paired: when record 0 is shown and both refer to the same
// interactable (m_pRec and m_id), record 3 gets flag 4 and record 0 is updated with flags 0.  Record
// 0 is shown when its icon's layout entry (layout +0x58 -> +0x168 list, next +0xf0, key +0x00) has
// +0xae set, or when no entry matches.  Then records 4, 1, 5, 2 are updated, and the group of eight
// from record 6 fades towards 0.5 / 1.0 (field_24 set / clear) for the m_1070 entries registered
// this frame and towards 0 for the rest; m_1070 is then cleared.  [V]
void Unk_Hud14c7bd8::vf_10()
{
    HudGameState* gs = g_15ffd00->m_gameState;
    bool show = gs->m_records[0].m_icon != 0;
    if (show)
    {
        const uint8_t* pLayout = (const uint8_t*)LookupPointer(0x9353ed16);
        const uint32_t icon = gs->m_records[0].m_icon;
        if (icon != 0)
        {
            const uint8_t* pIcons = *(const uint8_t* const*)(pLayout + 0x58);
            for (const uint8_t* pNode = *(const uint8_t* const*)(pIcons + 0x168); pNode != NULL;
                 pNode = *(const uint8_t* const*)(pNode + 0xf0))
            {
                if (*(const uint32_t*)pNode == icon)
                {
                    show = pNode[0xae] != 0;
                    break;
                }
            }
        }
    }
    Unk_HudInteractRecord* pRec0 = &gs->m_records[0];
    Unk_HudInteractRecord* pRec3 = &gs->m_records[3];
    if (show)
    {
        const bool same = pRec0->m_pRec == pRec3->m_pRec && pRec0->m_id == pRec3->m_id;
        if (pRec3->m_icon != 0)
        {
            sub_0618cf0(pRec3, same * 4 + 3);
            sub_0618cf0(pRec0, same ? 0 : 3);
        }
        else
        {
            sub_0618cf0(pRec3, same ? 7 : 3);
            sub_0618cf0(pRec0, 3);
        }
    }
    else
    {
        sub_0618cf0(pRec3, 3);
        sub_0618cf0(pRec0, 3);
    }
    sub_0618cf0(&gs->m_records[4], 3);
    sub_0618cf0(&gs->m_records[1], 3);
    sub_0618cf0(&gs->m_records[5], 3);
    sub_0618cf0(&gs->m_records[2], 3);

    uint32_t i = 0;
    if (gs->m_1070 != 0)
    {
        do
        {
            Unk_HudInteractRecord* pRec = &gs->m_records[6 + i];
            const float target = pRec->field_24 != 0 ? 0.5f : 1.0f;
            pRec->field_b4 = Tu611_Approach(pRec->field_b4, target, GetProcessDeltaTime() * 4.0f);
            ++i;
        } while (i < (uint32_t)gs->m_1070);
        if (i > 7)
        {
            gs->m_1070 = 0;
            return;
        }
    }
    for (; i < 8; ++i)
    {
        Unk_HudInteractRecord* pRec = &gs->m_records[6 + i];
        pRec->field_b4 = Tu611_Approach(pRec->field_b4, 0.0f, GetProcessDeltaTime() * 4.0f);
    }
    gs->m_1070 = 0;
}

// @func 0x00618cf0
// Fades one icon record.  A record not refreshed this frame (field_18 differs from the frame stamp)
// whose field_b0 and field_b4 are both below 0.001 is cleared.  field_b0 fades to 1 (refreshed) or
// 0 when flags is non-zero without bit 2, otherwise it jumps there; field_b8 always fades to 1.
// field_b4 fades (rate 4, or 6 with bit 2) to 0.5 / 1.0 (field_24 set / clear), or 0 when not
// refreshed, if bit 1 is set while refreshed or bit 0 while not; otherwise it jumps there.  The
// world locator computed at the end is not used (debug flag g_1600110).  [V]
void sub_0618cf0(Unk_HudInteractRecord* pRec, uint32_t flags)
{
    static const float kRate[2] = {4.0f, 6.0f};   // 0x10fc800
    if (pRec->m_icon == 0)
        return;
    const int32_t stamp = pRec->field_18;
    const int32_t now = *(const int32_t*)((const uint8_t*)g_156a480 + 0xa0);
    if (stamp != now && pRec->field_b0 < 0.001f && pRec->field_b4 < 0.001f)
    {
        pRec->m_icon = 0;
        return;
    }
    const uint32_t bit2 = flags & 4;
    if (flags != 0 && bit2 == 0)
    {
        const float target = stamp == now ? 1.0f : 0.0f;
        pRec->field_b0 = Tu611_Approach(pRec->field_b0, target, GetProcessDeltaTime() * 4.0f);
    }
    else
    {
        pRec->field_b0 = stamp == now ? 1.0f : 0.0f;
    }
    pRec->field_b8 = Tu611_Approach(pRec->field_b8, 1.0f, GetProcessDeltaTime() * 5.0f);
    float shown = 1.0f;
    if (pRec->field_24 != 0)
        shown = 0.5f;
    const bool stale = stamp != now;
    if (((flags & 2) != 0 && !stale) || ((flags & 1) != 0 && stale))
    {
        const bool fast = bit2 != 0;
        const float target = stale ? 0.0f : shown;
        pRec->field_b4 = Tu611_Approach(pRec->field_b4, target, GetProcessDeltaTime() * kRate[fast]);
    }
    else
    {
        pRec->field_b4 = stale ? 0.0f : shown;
    }
    if (g_1600110 != 0 && pRec->field_2d != 0)
        pRec->m_frame.GetLocatorWs();
}

// @func 0x00618f00
// Screen position of a world point, with the same margin on both axes.  [V]
__m128 sub_0618f00(const Unk_Vec4f* pPoint, uint32_t camIndex, bool clampToEdge, float margin)
{
    Unk_NdHudScreenMarker marker;
    sub_0af7260(&marker, camIndex, pPoint, clampToEdge, margin, margin);
    return UnkR_Load(marker.m_00);
}

// INFERRED helpers for sub_0618f30 (each sequence is inlined at every use in the image).
static inline Unk_HudVec2 Tu611_Add(Unk_HudVec2 a, Unk_HudVec2 b)
{
    Unk_HudVec2 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    return r;
}
static inline Unk_HudVec2 Tu611_Mul(Unk_HudVec2 a, float k)
{
    Unk_HudVec2 r;
    r.x = a.x * k;
    r.y = a.y * k;
    return r;
}
static inline Unk_HudVec2 Tu611_V2(const uint8_t* p, uint32_t off)
{
    return *(const Unk_HudVec2*)(p + off);
}
static inline Unk_Vec4f Tu611_Mul4(const Unk_Vec4f& a, const uint8_t* p, uint32_t off)
{
    const Unk_Vec4f* b = (const Unk_Vec4f*)(p + off);
    Unk_Vec4f r = {{a.m[0] * b->m[0], a.m[1] * b->m[1], a.m[2] * b->m[2], a.m[3] * b->m[3]}};
    return r;
}
// A rotated icon quad: centred on pos (flag +0xad of the entry) or with its corner at pos, texcoords
// pUv0 / pUv1, rotated by entry +0xec degrees about its centre.  The quad is built into a
// temporary and copied (0x104 bytes) [V 0x6195fa, 0x61a097].
static void Tu611_RotatedQuad(Unk_HudQuadState* pState, const uint8_t* pNode, Unk_HudVec2 pos, Unk_HudVec2 size,
                              const Unk_Vec4f* pColor, const Unk_HudVec2* pUv0, const Unk_HudVec2* pUv1)
{
    Unk_HudQuad quad;
    quad.m_100 = 0;   // [V 0x61956b, 0x619fe6] stored before the copy overwrites it
    Unk_HudVec2 center;
    float angle;
    if (pNode[0xad] != 0)
    {
        const Unk_HudVec2 half = Tu611_Mul(size, 0.5f);
        Unk_HudVec2 p0;
        p0.x = pos.x - half.x;
        p0.y = pos.y - half.y;
        const Unk_HudVec2 p1 = Tu611_Add(half, pos);
        const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
        Unk_HudQuad tmp;
        sub_0af8000(&tmp, &p0, &p1, pColor, pColor, pUv0, pUv1, &color1);
        quad = tmp;
        center = pos;
        angle = *(const float*)(pNode + 0xec) * 6.2831855f / 360.0f;
    }
    else
    {
        const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
        const Unk_HudVec2 p1 = Tu611_Add(size, pos);
        Unk_HudQuad tmp;
        sub_0af8000(&tmp, &pos, &p1, pColor, pColor, pUv0, pUv1, &color1);
        quad = tmp;
        center = Tu611_Add(Tu611_Mul(size, 0.5f), pos);
        angle = *(const float*)(pNode + 0xec) * 6.2831855f / 360.0f;
    }
    sub_0af8420(&quad, &center, angle);
    sub_0af9970(pState, &quad, 1.0f);
    sub_0af9ab0(pState, false);
}
// A row of count pips from the bar record pBar: rectangle pBar + rectOff (size, position), spacing
// pBar + rectOff + 0x10, centred on *pPos; the first `filled` in pBar +0x40, the rest in +0x50,
// each times *pTint.  (float)(count - 1) is a signed conversion, the index an unsigned one [V].
static void Tu611_Pips(Unk_HudQuadState* pState, const uint8_t* pBar, uint32_t rectOff, Unk_HudVec2 origin,
                       int32_t count, int32_t filled, const Unk_Vec4f* pTint)
{
    const float half = (float)(count - 1) * 0.5f;
    Unk_HudVec2 base;
    base.x = origin.x - half * *(const float*)(pBar + rectOff + 0x10);
    base.y = origin.y - half * *(const float*)(pBar + rectOff + 0x14);
    for (uint32_t i = 0; i < (uint32_t)count; ++i)
    {
        const Unk_Vec4f color = Tu611_Mul4(*pTint, pBar, i < (uint32_t)filled ? 0x40 : 0x50);
        const Unk_HudVec2 uv0 = {0.0f, 0.0f};
        const Unk_HudVec2 uv1 = {1.0f, 1.0f};
        const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
        const Unk_HudVec2 step = Tu611_V2(pBar, rectOff + 0x10);
        Unk_HudVec2 pos;
        pos.x = (float)i * step.x + base.x;
        pos.y = (float)i * step.y + base.y;
        Unk_HudQuad quad;
        sub_0af8210(&quad, (const Unk_HudRect*)(pBar + rectOff), &pos, &color, &uv0, &uv1, &color1);
        sub_0af9970(pState, &quad, 1.0f);
    }
}

// @func 0x00618f30
// Prototype from the only call (0x61addb): batch, &screen position, icon layout (*(layout +0x58)),
// the layout entry of the icon, record field_20, the eighth argument of sub_061a980, the record's
// handle by value on the stack, then three floats (alpha of field_b0, alpha of field_b4, field_b8)
// [V abi].
// Draws the icon of one record at *pPos (pIcons = icon layout, pNode = its entry in the list
// +0x168).  With entry +0xa8 >= 0 only the sprite sheet LookupPointer(0x068cd459) is drawn: the
// quarter quads of sub_0626e30 (mask 1 / 3 / 7 / 15 for a = 1..4) and cell +0xa8 (sub_06274b0),
// alpha alpha1, then nothing else.  Otherwise, with b, the icon of pIcons +0x170 (colour +0x180,
// size +0x190 scaled by f when entry +0xaf is set, offset +0x198 + entry +0x04, texcoords -2..2,
// centred with +0xad); without b, with entry +0xac, three backing quads (pIcons +0x38 / +0x58 /
// +0x78 rectangles, colours pIcons +0x98, entry +0x7c, pIcons +0xa8), then the entry's icon (+0x0c,
// rotated) and, with a bar record at entry +0xb8, two rows of pips for the record's process: a
// MeleeWeapon (slots +0x740 / +0x748, sub_06c97c0 / sub_06c97d0) or a weapon pickup (+0x500 id,
// +0x506, +0x520, +0x524 and the net buff 0xa92deceb of player 0).  Both cases then draw the
// entry's second icon (+0x4c, alpha alpha0, rotated) and, unless entry +0xa4 is set, the number a
// ("%d", text box pIcons +0xb8).  Roles INFERRED.  [V]
void sub_0618f30(void* pBatch, const Unk_HudVec2* pPos, const uint8_t* pIcons, const uint8_t* pNode,
                 uint32_t a, bool b, Unk_ProcessHandle handle, float alpha0, float alpha1, float f)
{
    Unk_HudQuadState state;
    state.m_batch = pBatch;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);

    if (*(const int32_t*)(pNode + 0xa8) >= 0)
    {
        const Unk_6274b0Sheet* pSheet = (const Unk_6274b0Sheet*)LookupPointer(0x068cd459);
        uint8_t mask;
        switch (a)
        {
        case 1:  mask = 0x01; break;
        case 2:  mask = 0x03; break;
        case 3:  mask = 0x07; break;
        case 4:  mask = 0x0f; break;
        default: mask = 0; break;
        }
        if (sub_0af9d10(&state, (void*)((const uint8_t*)pSheet + 0x1c), NULL))
        {
            const Unk_HudVec2 pos = Tu611_Add(*pPos, Tu611_V2(pNode, 0x24));
            const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha1}};
            sub_0626e30(&state, pSheet, mask, 0, (const Unk_HudVec2*)(pNode + 0x1c), &pos, &color, 0.0f);
            sub_0af9ab0(&state, false);
        }
        if (sub_0af9d10(&state, (void*)pSheet, NULL))
        {
            const Unk_HudVec2 pos = Tu611_Add(*pPos, Tu611_V2(pNode, 0x24));
            const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha1}};
            // a3 receives the mask byte itself in the image (zero-extended); the callee does not read it.
            sub_06274b0(&state, pSheet, *(const uint32_t*)(pNode + 0xa8), (bool)mask, false,
                        (const Unk_HudVec2*)(pNode + 0x1c), &pos, &color, 0.0f);
            sub_0af9ab0(&state, false);
        }
        return;
    }

    if (b)
    {
        if (pNode[0xae] != 0 && *(const uint32_t*)(pIcons + 0x170) != 0)
        {
            const Unk_Vec4f* pTint = (const Unk_Vec4f*)(pIcons + 0x180);
            Unk_Vec4f tint = {{pTint->m[0], pTint->m[1], pTint->m[2], 0.0f}};
            if (sub_0af9d10(&state, (void*)(pIcons + 0x170), &tint))
            {
                const Unk_HudVec2 pos = Tu611_Add(Tu611_Add(*pPos, Tu611_V2(pIcons, 0x198)), Tu611_V2(pNode, 0x04));
                const float scale = pNode[0xaf] != 0 ? f : 1.0f;
                const Unk_HudVec2 size = Tu611_Mul(Tu611_V2(pIcons, 0x190), scale);
                const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha1}};
                Unk_HudQuad quad;
                if (pNode[0xad] != 0)
                {
                    const Unk_HudVec2 half = Tu611_Mul(size, 0.5f);
                    Unk_HudVec2 p0;
                    p0.x = pos.x - half.x;
                    p0.y = pos.y - half.y;
                    const Unk_HudVec2 p1 = Tu611_Add(half, pos);
                    const Unk_HudVec2 uv0 = {-2.0f, -2.0f};
                    const Unk_HudVec2 uv1 = {2.0f, 2.0f};
                    const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
                    sub_0af8000(&quad, &p0, &p1, &color, &color, &uv0, &uv1, &color1);
                }
                else
                {
                    const Unk_HudVec2 p1 = Tu611_Add(size, pos);
                    const Unk_HudVec2 uv0 = {-2.0f, -2.0f};
                    const Unk_HudVec2 uv1 = {2.0f, 2.0f};
                    const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
                    sub_0af8000(&quad, &pos, &p1, &color, &color, &uv0, &uv1, &color1);
                }
                sub_0af9970(&state, &quad, 1.0f);
                sub_0af9ab0(&state, false);
            }
        }
    }
    else
    {
        if (pNode[0xac] != 0 && sub_0af9d10(&state, (void*)(pIcons + 0x28), NULL))
        {
            // Three backing quads; each rectangle is size, position and texcoords (Unk_HudRect).
            const Unk_Vec4f tint = {{1.0f, 1.0f, 1.0f, alpha1}};
            const uint8_t* const pColors[3] = {pIcons + 0x98, pNode + 0x7c, pIcons + 0xa8};
            for (int k = 0; k < 3; ++k)   // INFERRED loop: three unrolled copies in the image
            {
                const Unk_HudRect rect = *(const Unk_HudRect*)(pIcons + 0x38 + k * 0x20);
                const Unk_HudVec2 p0 = Tu611_Add(*pPos, Unk_HudVec2{rect.m_x, rect.m_y});
                const Unk_HudVec2 p1 = Tu611_Add(p0, Unk_HudVec2{rect.m_w, rect.m_h});
                const Unk_Vec4f color = Tu611_Mul4(tint, pColors[k], 0);
                const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
                Unk_HudQuad quad;
                sub_0af8000(&quad, &p0, &p1, &color, &color, &rect.m_uv0, &rect.m_uv1, &color1);
                sub_0af9970(&state, &quad, 1.0f);
            }
            sub_0af9ab0(&state, false);
        }
        if (sub_0af9d10(&state, (void*)(pNode + 0x0c), NULL))
        {
            const Unk_HudVec2 pos = Tu611_Add(*pPos, Tu611_V2(pNode, 0x24));
            const float scale = pNode[0xaf] != 0 ? f : 1.0f;
            const Unk_HudVec2 size = Tu611_Mul(Tu611_V2(pNode, 0x1c), scale);
            const Unk_Vec4f tint = {{1.0f, 1.0f, 1.0f, alpha1}};
            const Unk_Vec4f color = Tu611_Mul4(tint, pNode, 0x3c);
            Tu611_RotatedQuad(&state, pNode, pos, size, &color, (const Unk_HudVec2*)(pNode + 0x2c),
                              (const Unk_HudVec2*)(pNode + 0x34));

            const uint8_t* pBar = *(const uint8_t* const*)(pNode + 0xb8);
            if (pBar != NULL)
            {
                int32_t countA;
                int32_t filledA;
                int32_t countB;
                int32_t filledB;
                MeleeWeapon* pMelee = sub_06c93a0(Unk_ProcessFromHandle(handle.m_pRec, handle.m_id));
                if (pMelee != NULL)
                {
                    // MeleeWeapon slots +0x740 / +0x748 return u32 fields; the class is not declared
                    // (Character's slots at these offsets are other functions).
                    typedef uint32_t (*Slot)(MeleeWeapon*);
                    void* const* vt = *(void* const* const*)pMelee;
                    filledA = (int32_t)((Slot)vt[0x740 / 8])(pMelee);
                    countA = (int32_t)sub_06c97c0(pMelee);
                    filledB = (int32_t)((Slot)vt[0x748 / 8])(pMelee);
                    countB = sub_06c97d0(pMelee);
                }
                else
                {
                    countB = 0;
                    const uint8_t* pPickup =
                        (const uint8_t*)sub_06755c0(Unk_ProcessFromHandle(handle.m_pRec, handle.m_id));
                    const int32_t* pInfo;
                    if (pPickup != NULL &&
                        (pInfo = (const int32_t*)sub_06bf2a0(*(const uint32_t*)(pPickup + 0x500))) != NULL)
                    {
                        countA = pInfo[0];
                        filledA = *(const int32_t*)(pPickup + 0x524);
                        if (filledA < 0)
                            filledA = countA;
                        if (*(const uint16_t*)(pPickup + 0x506) == 0)
                        {
                            filledB = 0;
                        }
                        else if (GetPlayer(0) == NULL)
                        {
                            filledB = 0;
                            countB = 0;
                        }
                        else
                        {
                            filledB = *(const int32_t*)(pPickup + 0x520);
                            Character* pPlayer = GetPlayer(0);
                            Unk_ProcessHandle h;
                            h.m_pRec = NULL;
                            h.m_id = 0;
                            if (pPlayer != NULL)
                            {
                                h.m_pRec = pPlayer->m_pHandle;
                                h.m_id = pPlayer->field_8c;
                            }
                            countB = g_151dbf8.sub_038d710(0xa92deceb, h, 0, NULL) + pInfo[1];
                            if (filledB < 0)
                                filledB = countB;
                        }
                    }
                    else
                    {
                        filledB = 0;
                        countA = 0;
                        filledA = 0;
                    }
                }
                if (sub_0af9d10(&state, (void*)pBar, NULL))
                {
                    if (countA != 0)
                        Tu611_Pips(&state, pBar, 0x10, *pPos, countA, filledA, &tint);
                    if (countB != 0)
                        Tu611_Pips(&state, pBar, 0x28, *pPos, countB, filledB, &tint);
                    sub_0af9ab0(&state, false);
                }
            }
        }
    }

    if (*(const uint32_t*)(pNode + 0x4c) != 0 && sub_0af9d10(&state, (void*)(pNode + 0x4c), NULL))
    {
        const Unk_HudVec2 pos = Tu611_Add(*pPos, Tu611_V2(pNode, 0x64));
        const float scale = pNode[0xaf] != 0 ? f : 1.0f;
        const Unk_HudVec2 size = Tu611_Mul(Tu611_V2(pNode, 0x5c), scale);
        const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha0}};
        Tu611_RotatedQuad(&state, pNode, pos, size, &color, (const Unk_HudVec2*)(pNode + 0x6c),
                          (const Unk_HudVec2*)(pNode + 0x74));
    }
    if (pNode[0xa4] == 0)
        sub_0af5c70((const Unk_NdHudTextBox*)(pIcons + 0xb8), pPos, alpha1, "%d", a);
}

// Same TU, defined below.
void sub_061b0d0(const uint8_t* pLayout, const uint8_t* pEntry, const Unk_HudInteractRecord* pRec, uint32_t idA,
                 uint32_t idB);

// INFERRED helper (each vertex is written field by field in the image).
static inline void Tu611_Vertex(Unk_HudVertex* v, float x, float y, float u, float w, const Unk_Vec4f& color)
{
    v->m_pos[0] = x;
    v->m_pos[1] = y;
    v->m_pos[2] = 0.0f;
    v->m_uv.x = u;
    v->m_uv.y = w;
    v->m_color0 = Unk_Vec4(UnkR_Load(color));
}

// @func 0x0061a400
// A textured strip of width pNode +0xd4 from *pFrom towards *pTo: the part beyond the cap length
// (pNode +0xe8) with texture pNode +0xc4 when that part is not empty, then the cap (at most the
// distance) with texture pNode +0xd8, its far texcoord scaled by how much of the cap is shown.
// Colour (1, 1, 1, alpha).  rcx and r9 are not read (the callers pass 0 in r9); roles INFERRED.  [V]
void sub_061a400(void* pBatch, const Unk_HudVec2* pFrom, const Unk_HudVec2* pTo, const void* pUnused,
                 const uint8_t* pNode, uint32_t unused, float alpha)
{
    (void)pUnused;
    (void)unused;
    Unk_HudVec2 d;
    d.x = pTo->x - pFrom->x;
    d.y = pTo->y - pFrom->y;
    const float len = sqrtf(d.x * d.x + d.y * d.y);
    if (len > 1.0842022e-19f)
    {
        const float s = 1.0f / len;
        d.x *= s;
        d.y *= s;
    }
    float nx = -d.y;
    float ny = d.x;
    const float nlen = sqrtf(d.y * d.y + d.x * d.x);
    if (nlen > 1.0842022e-19f)
    {
        const float s = 1.0f / nlen;
        nx = s * nx;
        ny = d.x * s;
    }
    const float halfW = *(const float*)(pNode + 0xd4) * 0.5f;
    const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha}};
    Unk_HudQuadState state;
    state.m_batch = pBatch;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);
    float body = len - *(const float*)(pNode + 0xe8);
    body = 0.0f > body ? 0.0f : body;
    const float wx = halfW * nx;
    const float wy = halfW * ny;
    const float ex = d.x * body;
    const float ey = d.y * body;
    if (body > 0.0f)
    {
        const float fx = 0.0f + pFrom->x;
        const float fy = 0.0f + pFrom->y;
        const float endX = ex + fx;
        const float endY = ey + fy;
        const float startX = d.x * 0.0f + fx;
        const float startY = d.y * 0.0f + fy;
        Unk_HudVertex v[4];
        Tu611_Vertex(&v[0], wx + endX, wy + endY, 0.03125f, 0.03125f, color);
        Tu611_Vertex(&v[1], wx + startX, wy + startY, 0.96875f, 0.03125f, color);
        Tu611_Vertex(&v[2], startX - wx, startY - wy, 0.96875f, 0.96875f, color);
        Tu611_Vertex(&v[3], endX - wx, endY - wy, 0.03125f, 0.96875f, color);
        Unk_HudQuad quad;
        sub_0af7f30(&quad, &v[0], &v[1], &v[2], &v[3]);
        sub_0af9d10(&state, (void*)(pNode + 0xc4), NULL);
        sub_0af9970(&state, &quad, 1.0f);
        sub_0af9ab0(&state, false);
    }
    const float cap = *(const float*)(pNode + 0xe8);
    const float m = len < cap ? len : cap;
    const float t = m / (cap + 0.001f);
    const float k = body + m;
    const float u = t * 0.96875f + (1.0f - t) * 0.03125f;
    const float fx = 0.0f + pFrom->x;
    const float fy = 0.0f + pFrom->y;
    const float farX = fx + d.x * k;
    const float farY = fy + d.y * k;
    const float nearX = ex + fx;
    const float nearY = ey + fy;
    Unk_HudVertex v[4];
    Tu611_Vertex(&v[0], wx + farX, wy + farY, 0.03125f, 0.03125f, color);
    Tu611_Vertex(&v[1], wx + nearX, wy + nearY, u, 0.03125f, color);
    Tu611_Vertex(&v[2], nearX - wx, nearY - wy, u, 0.96875f, color);
    Tu611_Vertex(&v[3], farX - wx, farY - wy, 0.03125f, 0.96875f, color);
    Unk_HudQuad quad;
    sub_0af7f30(&quad, &v[0], &v[1], &v[2], &v[3]);
    sub_0af9d10(&state, (void*)(pNode + 0xd8), NULL);
    sub_0af9970(&state, &quad, 1.0f);
    sub_0af9ab0(&state, false);
}

// Locator transform of a direction vector with w forced to 0 (pos + q v; w of the rotated vector
// taken from v), as inlined at 0x61aaef..0x61ab45.  INFERRED helper.
static inline __m128 Tu611_ToWorld(const Locator& loc, __m128 v)
{
    v = _mm_blend_ps(_mm_setzero_ps(), v, 7);
    return _mm_add_ps(loc.m_pos.m, _mm_blend_ps(UnkQ_Rotate(loc.m_rot.m, v), v, 8));
}

// @func 0x0061a980
// Draws one interaction-icon record.  Screen positions default to *(pIcons +0); with a world
// interactable (field_2d) they are the projected locator (sub_0af7260, margin x `margin`, y 32) and
// the projections of the locator, of locator + field_90 and of locator + field_a0.  The icon id is
// that of the override record at *(layout +0x5d8) +0x10 when its first word is set, else the
// record's; its layout entry (list layout +0x58 -> +0x168, next +0xf0) must exist (message
// otherwise).  Alpha is g_1526220[screen] times field_b0 / field_b4, quartered unless m_avail == 1.
// Draws the two strips of sub_061a400 (field_90 / field_a0 non-zero and entry +0xc0), the icon
// (entry +0xa5, sub_0618f30), and with `drawText` the prompt: either the weapon pair of
// sub_061b0d0 or a text from the common db.  r9 is not read (callers pass 0).  Roles INFERRED.  [V]
void sub_061a980(void* pBatch, const uint8_t* pLayout, const uint8_t* pIcons, Unk_HudInteractRecord* pRec,
                 uint32_t screen, uint32_t unused, bool drawText, bool b, float margin)
{
    (void)unused;
    Unk_HudVec2 posA = *(const Unk_HudVec2*)pIcons;
    Unk_HudVec2 posB = posA;
    Unk_HudVec2 posC = posA;
    Unk_HudVec2 posD = posA;
    bool hasDirs = true;
    if (!(_mm_cvtss_f32(UnkV_SafeSqrt(UnkV_Dot3(pRec->field_90.m, pRec->field_90.m))) > 0.0f))
        hasDirs = _mm_cvtss_f32(UnkV_SafeSqrt(UnkV_Dot3(pRec->field_a0.m, pRec->field_a0.m))) > 0.0f;
    if (pRec->field_2d != 0)
    {
        const Locator loc = pRec->m_frame.GetLocatorWs();
        Unk_Vec4f p0;
        Unk_Vec4f p1;
        Unk_Vec4f p2;
        UnkR_Store(p0, loc.m_pos.m);
        UnkR_Store(p1, Tu611_ToWorld(loc, pRec->field_90.m));
        UnkR_Store(p2, Tu611_ToWorld(loc, pRec->field_a0.m));
        Unk_NdHudScreenMarker marker;
        sub_0af7260(&marker, 0, &p0, true, margin, 32.0f);
        posA.x = marker.m_00.m[0];
        posA.y = marker.m_00.m[1];
        posB = sub_0af7220(0, &p0);
        posC = sub_0af7220(0, &p1);
        posD = sub_0af7220(0, &p2);
    }
    const uint8_t* pOverride = *(const uint8_t* const*)(pLayout + 0x5d8);
    const uint8_t* pIconRec = *(const uint32_t*)pOverride != 0 ? pOverride + 0x10 : (const uint8_t*)pRec;
    const uint32_t icon = *(const uint32_t*)pIconRec;
    if (icon == 0)
        return;
    const uint8_t* pNode = *(const uint8_t* const*)(*(const uint8_t* const*)(pLayout + 0x58) + 0x168);
    for (; pNode != NULL; pNode = *(const uint8_t* const*)(pNode + 0xf0))
    {
        if (*(const uint32_t*)pNode == icon)
            break;
    }
    if (pNode == NULL)
    {
        MsgSetThreadChannel(2);
        sub_0c84640("Interact/pickup icon %s not found in hud settings\n", "");
        return;
    }
    // g_1526220 is indexed by screen here (an array of per-screen scales).  INFERRED.
    const float* pScale = &g_1526220;
    float alpha0 = pScale[screen] * pRec->field_b0;
    float alpha1 = pScale[screen] * pRec->field_b4;
    if (pRec->m_avail != 1)
    {
        alpha0 *= 0.25f;
        alpha1 *= 0.25f;
    }
    if (hasDirs && pNode[0xc0] != 0)
    {
        sub_061a400(pBatch, &posB, &posC, NULL, pNode, 0, alpha1 * pScale[g_15ffd00->m_508]);
        sub_061a400(pBatch, &posB, &posD, NULL, pNode, 0, alpha1 * pScale[g_15ffd00->m_508]);
    }
    if (pNode[0xa5] != 0)
    {
        Unk_ProcessHandle handle;
        handle.m_pRec = pRec->m_pRec;
        handle.m_id = pRec->m_id;
        sub_0618f30(pBatch, &posA, pIcons, pNode, pRec->field_20, b, handle, alpha0,
                    alpha1 * pScale[g_15ffd00->m_508], pRec->field_b8);
    }
    Process* pProc = Unk_ProcessFromHandle(pRec->m_pRec, pRec->m_id);
    const bool b1 = sub_04e6dc0(pProc, screen);
    const bool b2 = sub_04e6af0(pProc);
    const uint32_t idA = sub_04e6ba0(pProc);
    const uint32_t idB = sub_04e6c70(idA);
    bool flag = false;
    if (pProc != NULL)
    {
        // UNRESOLVED: type of the object returned by slot +0x1e8; its slot +0xe8 returns a bool.
        void* pObj = (void*)static_cast<NdGameObject*>(pProc)->vf_1e8();
        if (pObj != NULL)
            flag = ((bool (*)(void*))(*(void* const* const*)pObj)[0xe8 / 8])(pObj);
    }
    if (!drawText)
        return;
    if (pProc != NULL && sub_0a7f1e0(pProc, 0x8eb432dc))
        return;
    const int32_t avail = pRec->m_avail;
    if (avail == 0)
    {
        if (*(const uint32_t*)(pNode + 0xa0) == 0)
            return;
    }
    else if (avail != 1 || *(const uint32_t*)(pNode + 0x98) == 0)
        return;
    const Unk_Vec4f* pTextColor = (const Unk_Vec4f*)(pIcons + (avail == 1 ? 0x148 : 0x158));
    const uint32_t textId = *(const uint32_t*)(pNode + (avail == 1 ? 0x98 : 0xa0));
    Unk_Vec4f color;
    color.m[0] = pTextColor->m[0];
    color.m[1] = pTextColor->m[1];
    color.m[2] = pTextColor->m[2];
    color.m[3] = pScale[screen] * pRec->field_b0 * pTextColor->m[3];
    if (b2 && idA != 0 && idB != 0)
    {
        const uint8_t* pEntry;
        bool swap;
        if (b1)
        {
            pEntry = pIcons + 0x218;
            swap = true;
        }
        else
        {
            const uint8_t* pAlt = flag ? pIcons + 0x2e8 : pIcons + 0x280;
            pEntry = sub_06bf0a0(idA) != NULL ? pAlt : pIcons + 0x1b0;
            swap = sub_06bf0a0(idA) != NULL;
        }
        sub_061b0d0(pLayout, pEntry, pRec, swap ? idB : idA, swap ? idA : idB);
        return;
    }
    if (avail != 0 && pNode[0x9c] == 0)
        return;
    const char* text = sub_0be50f0(&g_1a89460, textId);
    const bool fixed = pNode[0xb0] != 0;
    const uint8_t* pBox = (fixed || pRec->field_2d == 0) ? pIcons + 0x118 : pIcons + 0xe8;
    Unk_HudVec2 offset = fixed ? *(const Unk_HudVec2*)pIcons : posA;
    sub_0af6470((const Unk_NdHudTextBox*)pBox, &offset, &color, 1.0f, text);
}

// @func 0x0061b0d0
// Weapon prompt of an icon (nothing while hud bit 4 is set): pEntry's sprites (+0x18 count, +0x20
// array of 0x60-byte records) and common-db texts (+0x08 count, +0x10 array of 0x34-byte records:
// id, text box) at offset *(pEntry +0), alpha field_b0 * g_1526220; then the textures named by the
// layout +0x28 material list (+0xa8, next +0xd0, key +0x08, name +0x30) for idB and idA in the
// rectangles pEntry +0x28 and +0x48 (the idA quad is drawn whether or not the idB one was).  [V]
void sub_061b0d0(const uint8_t* pLayout, const uint8_t* pEntry, const Unk_HudInteractRecord* pRec, uint32_t idA,
                 uint32_t idB)
{
    if ((g_15ffd00->m_08 & 4) != 0)
        return;
    Unk_HudQuadState state;
    state.m_batch = NULL;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);
    Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, pRec->field_b0 * g_1526220}};
    Unk_HudVec2 offset = *(const Unk_HudVec2*)pEntry;
    for (uint32_t i = 0; i < *(const uint32_t*)(pEntry + 0x18); ++i)
    {
        Unk_NdHudSprite* pSprite = (Unk_NdHudSprite*)(*(uint8_t* const*)(pEntry + 0x20) + i * 0x60);
        sub_0af69d0(NULL, pSprite, &offset, g_1526220 * pRec->field_b0);
    }
    for (uint32_t i = 0; i < *(const uint32_t*)(pEntry + 0x08); ++i)
    {
        const uint8_t* pText = *(const uint8_t* const*)(pEntry + 0x10) + i * 0x34;
        const float alpha = g_1526220 * pRec->field_b0;
        sub_0af5c70((const Unk_NdHudTextBox*)(pText + 4), &offset, alpha,
                    sub_0be50f0(&g_1a89460, *(const uint32_t*)pText));
    }
    const uint8_t* pMats = *(const uint8_t* const*)(pLayout + 0x28);
    const uint8_t* pMat = *(const uint8_t* const*)(pMats + 0xa8);
    for (; pMat != NULL; pMat = *(const uint8_t* const*)(pMat + 0xd0))
    {
        if (*(const uint32_t*)(pMat + 8) == idB)
            break;
    }
    if (pMat != NULL &&
        sub_0af9ce0(&state, sub_0af6920(sub_0af6720(*(const char* const*)(pMat + 0x30), 0)), NULL, NULL))
    {
        const Unk_HudVec2 uv0 = {0.0f, 0.0f};
        const Unk_HudVec2 uv1 = {1.0f, 1.0f};
        const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
        Unk_HudQuad quad;
        sub_0af8320(&quad, (const Unk_HudColorRect*)(pEntry + 0x28), &offset, &color, &uv0, &uv1, &color1);
        sub_0af9970(&state, &quad, 1.0f);
        sub_0af9ab0(&state, false);
    }
    for (pMat = *(const uint8_t* const*)(pMats + 0xa8); pMat != NULL; pMat = *(const uint8_t* const*)(pMat + 0xd0))
    {
        if (*(const uint32_t*)(pMat + 8) == idA)
            break;
    }
    if (pMat == NULL)
        return;
    if (!sub_0af9ce0(&state, sub_0af6920(sub_0af6720(*(const char* const*)(pMat + 0x30), 0)), NULL, NULL))
        return;
    const Unk_HudVec2 uv0 = {0.0f, 0.0f};
    const Unk_HudVec2 uv1 = {1.0f, 1.0f};
    const Unk_Vec4f color1 = {{1.0f, 1.0f, 1.0f, 1.0f}};
    Unk_HudQuad quad;
    sub_0af8320(&quad, (const Unk_HudColorRect*)(pEntry + 0x48), &offset, &color, &uv0, &uv1, &color1);
    sub_0af9970(&state, &quad, 1.0f);
    sub_0af9ab0(&state, false);
}

// @func 0x0061b440 sym=_ZN14Unk_Hud14c7bd84DrawEPv
// Slot +0x18: draws records 0, 3, 1, 4, 2, 5 and those of the group of eight (6..13) whose field_b4
// is positive, inside a 400-unit display window aspect.  [V]
void Unk_Hud14c7bd8::Draw(void* pBatch)
{
    g_15ffd00->SetDisplayWindowAspect((Unk_WindowContext*)pBatch, true, 1, 2, 400.0f);
    const uint8_t* pLayout = (const uint8_t*)LookupPointer(0x9353ed16);
    Unk_GameHud* pHud = g_15ffd00;
    const uint8_t* pIcons = *(const uint8_t* const*)(pLayout + 0x58);
    const uint32_t screen = pHud->m_508;
    HudGameState* gs = pHud->m_gameState;
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[0], screen, 0, false, true, 30.0f);
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[3], screen, 0, true, false, 30.0f);
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[1], screen, 0, false, true, 30.0f);
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[4], screen, 0, false, false, 30.0f);
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[2], screen, 0, false, true, 30.0f);
    sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[5], screen, 0, false, false, 30.0f);
    for (int i = 6; i < 14; ++i)   // INFERRED loop: eight unrolled copies in the image
    {
        if (gs->m_records[i].field_b4 > 0.0f)
            sub_061a980(pBatch, pLayout, pIcons, &gs->m_records[i], screen, 0, false, false, 30.0f);
    }
    g_15ffd00->SetDisplayWindowAspect((Unk_WindowContext*)pBatch, false, 1, 2, 400.0f);
}

// @func 0x0061b840 sym=_ZN14Unk_Hud14c7bd8D0Ev
// @func 0x0061b830 sym=_ZN14Unk_Hud14c7bd8D2Ev
Unk_Hud14c7bd8::~Unk_Hud14c7bd8()
{
}
