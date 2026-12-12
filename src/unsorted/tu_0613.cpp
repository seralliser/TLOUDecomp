// tu_0613.cpp
//
// TU 613 (0x61bc60..0x61cc80, 5 functions; 5 reconstructed here).  Reconstruction by render-50;
// 0x61bc60 / 0x61bdd0 by render-74; 0x61c240 by render-80.
// No source-path string; db/curated/tu_modules.csv places it in game/render/gui by neighbour
// interpolation (between TU 612 and TU 614, HUD element TUs used by hud.cpp, TU 606).
//
// Helpers of a list object embedded in the TU 623 HUD element (hud.cpp passes element +0x580's
// +0x7d0 to sub_061c100).  Names are placeholders; roles INFERRED.
//
// render-74: 0x61bdd0 takes the texture reference (rdi, esi), the colour by hidden reference (a
// copied Unk_Vec4), position and direction (xmm0, xmm1 as 8-byte vectors) and four floats (size,
// path start / end, depth); 0x61bc60 (no callers) animates the path window from the clock.
// render-80: 0x61c240 draws the list (one projected icon per entry, an edge arrow when off
// screen, sub_0644a10 and two texts); Unk_Tu613Node gained the fields it reads.  Open: the layout
// records behind +0x28 / +0x5f0 / +0x78 stay byte offsets; on the fallback path the local node's
// +0x34 is read uninitialised (original behaviour); the text id string is passed to snprintf as
// the format (rcx also holds it).
#include <stddef.h>
#include <stdint.h>

#include "unk/render.h"     // sub_061c100
#include "unk/startup.h"    // g_156a480
#include "unk/joint-modifiers.h"   // sub_0a74fc0 (Clock)
#include "unk/process.h"    // Clock
#include "unk/game-hud.h"   // sub_0af9680
#include <math.h>           // atan2f, sinf / cosf (_FSin)
#include <stdio.h>          // snprintf (render-80)
#include "unk/script.h"     // LookupPointer (render-80)
#include "unk/text.h"       // sub_0be50f0, g_1a89460 (render-80)
#include "unk/ndlib-gui.h"  // Unk_HudTextParams (render-80)

// FILE-LOCAL INFERRED views: only this TU reads these layouts.
struct Unk_Tu613Entry                   // 0x50 bytes [V 0x61c127, 0x61c19f..0x61c1ee]
{
    uint8_t  m_00[0x10];                // +0x00 copy of *c
    int32_t  m_key;                     // +0x10 0 = free
    int32_t  m_14;                      // +0x14
    float    m_18;                      // +0x18
    uint8_t  pad_1c[4];
    int32_t  m_frame;                   // +0x20 frame stamp when the entry was (re)used
    uint8_t  m_24[0x10];                // +0x24 copy of *d (flag 1)
    uint8_t  m_34[0x10];                // +0x34 copy of *e (flag 2)
    uint8_t  m_flags;                   // +0x44 bit 0 d, bit 1 e, bit 2 set
    uint8_t  pad_45[0xb];
};
struct Unk_Tu613List
{
    Unk_Tu613Entry m_entries[8];        // +0x000
    int32_t        m_count;             // +0x280
};
struct Unk_Tu613Node                    // 0x40 bytes (fields +0x04..+0x34: render-80, 0x61c240)
{
    int32_t        m_key;               // +0x00
    uint32_t       m_texId;             // +0x04 sub_0af54e0(id, 1) [V 0x61c388]
    uint8_t        m_08;                // +0x08 0 in the local default [V 0x61c414]
    uint8_t        pad_09[3];
    float          m_scale;             // +0x0c icon scale; 1.2 in the local default [V 0x61c56e]
    int32_t        m_number;            // +0x10 drawn with "%i" when >= 0; -1 in the local default
    Unk_Vec4f      m_colorA;            // +0x14 icon / text colour unless entry flag 1
    Unk_Vec4f      m_colorB;            // +0x24 sub_0644a10 colour unless entry flag 2
    uint32_t       m_textId;            // +0x34 "common" text id drawn when non-zero
    Unk_Tu613Node* m_next;              // +0x38
};

static inline void Tu613_Copy16(uint8_t* pDst, const void* pSrc)
{
    for (int i = 0; i < 0x10; ++i)
        pDst[i] = ((const uint8_t*)pSrc)[i];
}

void sub_061bdd0(Unk_HudTexRef ref, Unk_Vec4 color, Unk_HudVec2 pos, Unk_HudVec2 dir, float size, float t0,
                 float t1, float depth);

// @func 0x0061bc60
// No callers in the image.  Phase r = (clock ticks / 300 * 200) mod 300 (unsigned); nothing when
// r > 100.  With f = r / 100 the window [max(0, f - 0.1), min(1, f + 0.1)] is drawn by sub_061bdd0;
// a window that straddles 0.5 is split into two calls at 0.5.  [V]
void sub_061bc60(Unk_HudTexRef ref, const Unk_Vec4* pColor, const Unk_HudVec2* pPos, const Unk_HudVec2* pDir,
                 float size, float depth)
{
    const Clock* pClock = sub_0a74fc0();
    const uint32_t ticks = (uint32_t)(int64_t)((float)pClock->m_frame / 300.0f * 200.0f);
    const uint32_t r = ticks % 300;
    if (r > 100)
        return;
    const float f = (float)r / 100.0f;
    const float x0 = f + -0.1f;
    const float x1 = f + 0.1f;
    const float lo = 0.0f > x0 ? 0.0f : x0;
    const float hi = 1.0f < x1 ? 1.0f : x1;
    if (lo < 0.5f && hi > 0.5f)
    {
        sub_061bdd0(ref, *pColor, *pPos, *pDir, size, lo, 0.5f, depth);
        sub_061bdd0(ref, *pColor, *pPos, *pDir, size, 0.5f, hi, depth);
    }
    else
    {
        sub_061bdd0(ref, *pColor, *pPos, *pDir, size, lo, hi, depth);
    }
}

// @func 0x0061bdd0
// One textured square of side `size` centred on pos, rotated to face dir (3*pi/2 - atan2(-dir.y,
// dir.x)), covering the part [t0, t1] of a path that runs along one edge for t < 0.5 and along
// the other for t >= 0.5 (texcoord a = 2t or 2(t - 0.5), clamped to 1; each corner's position is
// the square's corner plus texcoord * size).  depth > 0 is stored in the quad's +0x100 word.
// Roles of t0/t1/depth INFERRED.  [V]
void sub_061bdd0(Unk_HudTexRef ref, Unk_Vec4 color, Unk_HudVec2 pos, Unk_HudVec2 dir, float size, float t0,
                 float t1, float depth)
{
    Unk_HudVec2 center = pos;
    Unk_HudQuadState state;
    state.m_batch = NULL;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);

    float a0;
    if (t0 < 0.5f)
        a0 = t0 + t0;
    else if (t0 < 1.0f)
    {
        a0 = t0 + -0.5f;
        a0 = a0 + a0;
    }
    else
        a0 = 1.0f;
    float a1;
    if (t0 != 0.5f && t1 <= 0.5f)
        a1 = t1 + t1;
    else if (t1 < 1.0f)
    {
        a1 = t1 + -0.5f;
        a1 = a1 + a1;
    }
    else
        a1 = 1.0f;

    Unk_HudVertex v[4];
    if (t1 > 0.5f)
    {
        v[0].m_uv.x = a0;   v[0].m_uv.y = 1.0f;
        v[1].m_uv.x = 1.0f; v[1].m_uv.y = a0;
        v[2].m_uv.x = 1.0f; v[2].m_uv.y = a1;
        v[3].m_uv.x = a1;   v[3].m_uv.y = 1.0f;
    }
    else
    {
        v[0].m_uv.x = a0;   v[0].m_uv.y = 0.0f;
        v[1].m_uv.x = a1;   v[1].m_uv.y = 0.0f;
        v[2].m_uv.x = 0.0f; v[2].m_uv.y = a1;
        v[3].m_uv.x = 0.0f; v[3].m_uv.y = a0;
    }
    const float h = size * 0.5f;
    const float x0 = pos.x - h;
    const float y0 = pos.y - h;
    for (int i = 0; i < 4; ++i)   // INFERRED loop: four unrolled copies in the image
    {
        v[i].m_pos[0] = x0 + v[i].m_uv.x * size;
        v[i].m_pos[1] = y0 + v[i].m_uv.y * size;
        v[i].m_pos[2] = 0.0f;
        v[i].m_color0 = color;
    }
    Unk_HudQuad quad;
    sub_0af7f30(&quad, &v[0], &v[1], &v[2], &v[3]);
    sub_0af8420(&quad, &center, 4.712389f - atan2f(-dir.y, dir.x));
    if (depth > 0.0f)
        *(float*)&quad.m_100 = depth;   // INFERRED: the word is a float here
    sub_0af9680(&state, sub_0af6920(ref), &quad, NULL);
}

// @func 0x0061c100
// Updates the entry with key a, or takes the first free one (key 0), or appends while fewer than
// eight are used; a new or reused free entry gets the current frame stamp.  With eight used and no
// match nothing happens.  [V]
void sub_061c100(void* p, int32_t a, int32_t b, void* c, void* d, void* e, float f)
{
    Unk_Tu613List* pList = (Unk_Tu613List*)p;
    const int64_t n = pList->m_count;
    Unk_Tu613Entry* pEntry = NULL;
    for (int64_t i = 0; i < n; ++i)
    {
        if (pList->m_entries[i].m_key == a)
        {
            pEntry = &pList->m_entries[i];
            break;
        }
    }
    if (pEntry == NULL)
    {
        for (int64_t i = 0; i < n; ++i)
        {
            if (pList->m_entries[i].m_key == 0)
            {
                pEntry = &pList->m_entries[i];
                break;
            }
        }
        if (pEntry == NULL)
        {
            if (n > 7)
                return;
            pEntry = &pList->m_entries[n];
            pList->m_count = (int32_t)n + 1;
        }
        pEntry->m_frame = *(const int32_t*)((const uint8_t*)g_156a480 + 0xa0);
    }
    pEntry->m_key = a;
    pEntry->m_14 = b;
    Tu613_Copy16(pEntry->m_00, c);
    pEntry->m_18 = f;
    uint8_t flags = pEntry->m_flags & 0xfc;
    pEntry->m_flags = flags;
    if (d != NULL)
    {
        flags |= 1;
        pEntry->m_flags = flags;
        Tu613_Copy16(pEntry->m_24, d);
    }
    if (e != NULL)
    {
        flags |= 2;
        pEntry->m_flags = flags;
        Tu613_Copy16(pEntry->m_34, e);
    }
    pEntry->m_flags = flags | 4;
}

// @func 0x0061c200
// No callers in the image.  Finds the node with the given key in the list at (*(p + 0x5f0)) + 8.
// The owner type of p is UNRESOLVED.  [V]
Unk_Tu613Node* sub_061c200(const void* p, int32_t key)
{
    const uint8_t* pOwner = *(const uint8_t* const*)((const uint8_t*)p + 0x5f0);
    for (Unk_Tu613Node* pNode = *(Unk_Tu613Node* const*)(pOwner + 8); pNode != NULL; pNode = pNode->m_next)
    {
        if (pNode->m_key == key)
            return pNode;
    }
    return NULL;
}

// render-80: clamp to [0, 1] as the image does it (vmaxss with 0, then vminss with 1).
static inline float Tu613_Clamp01(float x)
{
    x = x > 0.0f ? x : 0.0f;
    return x < 1.0f ? x : 1.0f;
}

// @func 0x0061c240
// Draw of the list (called by TU 623's Draw slot 0x63f580 on element +0x7d0).  Layout =
// LookupPointer(0x9353ed16); its +0x5f0 record gives two texture ids (+0x00 for sub_0644a10,
// +0x04 for the edge arrow) and the node list +0x08.  Every entry without flag 4 is freed (key 0);
// the others lose flag 4 and are drawn once: the node whose key is the entry's m_14 (or, when
// there is none, a local default built from the layout +0x28 record list (+0xa8, next +0xd0,
// key +0x08, texture name +0x30, aspect +0x44 / +0x48) with the layout +0x78 colour +0x9c) gives
// the texture, scale, colours, number and text id; entry flags 1 / 2 override the two colours.
// The entry's point is projected with sub_0af7260 (margins 170 / 110); the icon is a quad of
// (aspect, 1) * scale * 60 * m_38 centred there; off screen (m_3c) a pulsing arrow
// ((cos(frame / 300 * 4) + 3) * m_38 * 16) points out along m_30 - pi, pushed out by
// scale * 30 * m_38 along the marker direction; a non-negative entry m_18 adds sub_0644a10; the
// number (node +0x10 >= 0, "%i") and the text (node +0x34) are drawn above it.
// Roles INFERRED from the computation; the layout record types are UNRESOLVED.  [V]
void sub_061c240(void* p)
{
    Unk_Tu613List* pList = (Unk_Tu613List*)p;
    const float frame = (float)*(const int32_t*)((const uint8_t*)g_156a480 + 0xa0);
    const uint8_t* pLayout = (const uint8_t*)LookupPointer(0x9353ed16);
    if (pLayout == NULL)
        return;
    const Unk_HudTexRef refA = sub_0af54e0(**(const uint32_t* const*)(pLayout + 0x5f0), 1);
    const Unk_HudTexRef refB = sub_0af54e0(*(const uint32_t*)(*(const uint8_t* const*)(pLayout + 0x5f0) + 4), 1);
    if (pList->m_count <= 0)
        return;
    const float phase = frame / 300.0f * 4.0f;
    for (int64_t i = 0; i < pList->m_count; ++i)
    {
        Unk_Tu613Entry* pEntry = &pList->m_entries[i];
        if ((pEntry->m_flags & 4) == 0)
        {
            pEntry->m_key = 0;
            continue;
        }
        pEntry->m_flags &= 0xfb;

        const int32_t key = pEntry->m_14;
        const Unk_Tu613Node* pNode =
            *(const Unk_Tu613Node* const*)(*(const uint8_t* const*)(pLayout + 0x5f0) + 8);
        while (pNode != NULL && pNode->m_key != key)
            pNode = pNode->m_next;

        Unk_Tu613Node local;
        // The image stores (0, 0, 0, 1) into both colours of the local before the test [V 0x61c376].
        const Unk_Vec4f defColor = {{0.0f, 0.0f, 0.0f, 1.0f}};
        local.m_colorA = defColor;
        local.m_colorB = defColor;
        Unk_HudTexRef refIcon;
        float aspect;
        if (pNode != NULL)
        {
            refIcon = sub_0af54e0(pNode->m_texId, 1);
            aspect = 1.0f;
        }
        else
        {
            const uint8_t* pRec = *(const uint8_t* const*)(*(const uint8_t* const*)(pLayout + 0x28) + 0xa8);
            while (true)
            {
                if (pRec == NULL)
                    goto next;
                if (*(const int32_t*)(pRec + 8) == key)
                    break;
                pRec = *(const uint8_t* const*)(pRec + 0xd0);
            }
            local.m_colorA = *(const Unk_Vec4f*)(*(const uint8_t* const*)(pLayout + 0x78) + 0x9c);
            const Unk_Vec4f white = {{1.0f, 1.0f, 1.0f, 1.0f}};   // rodata 0x10fc920
            local.m_colorB = white;
            local.m_08 = 0;
            local.m_texId = 0;
            local.m_key = key;
            local.m_next = NULL;
            local.m_scale = 1.2f;
            local.m_number = -1;
            // UNRESOLVED: local.m_textId (+0x34) is never written on this path but is read below
            // [V 0x61ca9a] (original behaviour; uninitialised stack).
            aspect = *(const float*)(pRec + 0x44) / *(const float*)(pRec + 0x48);
            refIcon = sub_0af6720(*(const char* const*)(pRec + 0x30), 0);
            pNode = &local;
        }

        {
            const uint8_t flags = pEntry->m_flags;
            const Unk_Vec4f* pColA = (flags & 1) ? (const Unk_Vec4f*)pEntry->m_24 : &pNode->m_colorA;
            const Unk_Vec4f* pColB = (flags & 2) ? (const Unk_Vec4f*)pEntry->m_34 : &pNode->m_colorB;
            const float r = pColA->m[0];
            const float g = pColA->m[1];
            const float b = pColA->m[2];
            const float a = pColA->m[3];
            const float br = pColB->m[0];
            const float bg = pColB->m[1];
            const float bb = pColB->m[2];
            const float ba = pColB->m[3];
            Unk_Vec4f colA = *pColA;

            Unk_NdHudScreenMarker marker;
            sub_0af7260(&marker, g_15ffd00->m_508, (const Unk_Vec4f*)pEntry->m_00, true, 170.0f, 110.0f);

            const float scale = pNode->m_scale;
            const float s = scale * 60.0f * marker.m_38;
            const Unk_HudVec2 size = {aspect * s, s};
            const Unk_HudVec2 pos = {marker.m_00.m[0] - size.x * 0.5f, marker.m_00.m[1] - size.y * 0.5f};
            const Unk_HudVec2 dir = {0.0f, 1.0f};
            const Unk_HudVec2 uv0 = {0.0f, 0.0f};
            const Unk_HudVec2 uv1 = {1.0f, 1.0f};
            sub_0af6de0(NULL, refIcon, &colA, false, marker.m_34, pos, size, dir, uv0, uv1);

            if (marker.m_3c != 0)
            {
                float d = scale * 0.5f * 30.0f * marker.m_38;
                d = d + d;
                const Unk_HudVec2 arrowPos = {d * marker.m_10.m[0] + marker.m_00.m[0],
                                              d * marker.m_10.m[1] + marker.m_00.m[1]};
                const uint8_t a8 = (uint8_t)(int32_t)(Tu613_Clamp01(a) * 255.0f);
                const uint8_t r8 = (uint8_t)(int32_t)(Tu613_Clamp01(r) * 255.0f);
                const uint8_t g8 = (uint8_t)(int32_t)(Tu613_Clamp01(g) * 255.0f);
                const uint8_t b8 = (uint8_t)(int32_t)(Tu613_Clamp01(b) * 255.0f);
                const float pulse = (cosf(phase) + 3.0f) * marker.m_38 * 16.0f;
                const float angle = (-1.5707964f + marker.m_30) + -1.5707964f;
                const float c = cosf(angle);
                const float sn = sinf(angle);
                const Unk_Vec4f arrowColor = {{(float)r8 * (1.0f / 255.0f), (float)g8 * (1.0f / 255.0f),
                                               (float)b8 * (1.0f / 255.0f), (float)a8 * (1.0f / 255.0f)}};
                const Unk_HudVec2 arrowSize = {pulse, pulse};
                const Unk_HudVec2 arrowDir = {c, -sn};
                const Unk_HudVec2 arrowUv0 = {0.0f, 1.0f};
                const Unk_HudVec2 arrowUv1 = {1.0f, 0.0f};
                sub_0af6c00(NULL, refB, &arrowColor, true, true, arrowPos, arrowSize, arrowDir, arrowUv0,
                            arrowUv1);
            }

            if (pEntry->m_18 >= 0.0f)
            {
                const Unk_HudVec2 center = {marker.m_00.m[0], marker.m_00.m[1]};
                const Unk_Vec4f colB = {{br, bg, bb, ba}};
                // The image passes three more floats (30, 50, marker m_34) that 0x644a10 does not
                // read [V 0x61c836..0x61c891]; see the declaration in unk/render.h (render-80).
                sub_0644a10(&center, refA, &colB, 1.25f * marker.m_38, pEntry->m_18, 30.0f, 50.0f, marker.m_34);
            }

            char buf[16];
            if (pNode->m_number >= 0)
            {
                Unk_HudTextParams params;
                const float k = marker.m_38 + marker.m_38;
                params.m_20[1] = k;
                params.m_20[0] = k;
                params.m_30 = 1;
                params.m_28 = ((uint32_t)(int32_t)(Tu613_Clamp01(r) * 255.0f) << 24) |
                              ((uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(g) * 255.0f) << 16) |
                              ((uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(b) * 255.0f) << 8) |
                              (uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(a) * 255.0f);
                params.m_94[0] = 400.0f;
                params.m_94[1] = 400.0f;
                params.m_00[0] = marker.m_00.m[0] + -200.0f;
                params.m_00[1] = marker.m_00.m[1] + marker.m_38 * -100.0f;
                params.m_34 = 1;
                params.m_2c = 1.0f;
                snprintf(buf, sizeof(buf), "%i", pNode->m_number);
                buf[15] = 0;
                sub_0baeca0(&params, buf);
            }
            if (pNode->m_textId != 0)
            {
                Unk_HudTextParams params;
                params.m_20[1] = marker.m_38;
                params.m_20[0] = marker.m_38;
                params.m_30 = 1;
                params.m_28 = ((uint32_t)(int32_t)(Tu613_Clamp01(r) * 255.0f) << 24) |
                              ((uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(g) * 255.0f) << 16) |
                              ((uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(b) * 255.0f) << 8) |
                              (uint32_t)(uint8_t)(int32_t)(Tu613_Clamp01(a) * 255.0f);
                params.m_94[0] = 400.0f;
                params.m_94[1] = 400.0f;
                params.m_00[0] = marker.m_00.m[0] + -200.0f;
                params.m_00[1] = marker.m_00.m[1] + marker.m_38 * -90.0f;
                params.m_34 = 1;
                params.m_2c = 1.0f;
                const char* text = sub_0be50f0(&g_1a89460, pNode->m_textId);
                // The text is the format string; rcx also holds it at the call [V 0x61cc26], so it
                // is passed again as the first variadic argument.  INFERRED.
                snprintf(buf, sizeof(buf), text, text);
                buf[15] = 0;
                sub_0baeca0(&params, buf);
            }
        }
    next:;
    }
}
