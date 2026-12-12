// tu_0615.cpp
//
// TU 615 (0x61ceb0..0x61e005, 9 functions; all reconstructed here).  Reconstruction by render-50;
// the record draw 0x61d580 by render-82.
// No source-path string; db/curated/tu_modules.csv places it in game/render/gui by neighbour
// interpolation (between TU 614 and TU 616, HUD element TUs used by hud.cpp, TU 606).
//
// One HUD element, Unk_Hud14c7d10 (unk/render.h), kept by hud.cpp at Unk_GameHud +0x588: eight
// message records and a queue of up to eight of them ordered by a signed priority.  It draws only
// in network games while the net game manager's +0x57a8 is 3.  Names are placeholders; roles
// INFERRED.
//
// 0x61d580 reads the layout record *(LookupPointer(0x9353ed16) +0x80) through byte offsets (it
// has the shape of TU 619's trophy layout: frame sprite +0x08..+0x2c, box +0x30..+0x3c, colour
// +0x48..+0x54, text boxes *(+0x58) / *(+0x60), display time +0x74) and uses the record's +0x24 /
// +0x28 / +0x2c as floats and +0x08 / +0x10 as a texture reference (declared otherwise in
// unk/render.h).  The rank and countdown go through the menu text code of TUs 381..383.
#include <stddef.h>
#include <stdint.h>

#include <stdio.h>          // sprintf
#include <math.h>           // fmodf

#include "unk/game-net.h"   // g_15d5d40, g_15dee08, g_158d680, Unk_NetIsNetGame, GetMeNetPlayerTracker, g_16e6300
#include "unk/render.h"     // Unk_Hud14c7d10, Unk_HudPrioRec, sub_0af6720, sub_0af6c00, sub_0af5c70, g_15ffd00
#include "unk/script.h"     // LookupPointer
#include "unk/game-hud.h"   // sub_063f510
#include "unk/game-menu.h"  // Unk_MenuColorXform, sub_031aac0, sub_031c850, sub_031e190, Unk_031cd10Params
#include "unk/ndlib-io.h"   // g_1520720
#include "unk/corelib-math.h"   // sub_0c6ee00
#include "unk/startup.h"    // g_1524a70
#include "unk/text.h"       // sub_0be50f0, sub_0be5380, g_1a89460
#include "unk/sfx-process.h"    // sub_07033f0
#include "unk/process.h"    // sub_0a80bb0

// Same TU, defined below: draws one record (offset is {0, 0} at the only call).  The two
// material references travel by value (rcx:r8 and the stack) [V 0x61d524..0x61d571].
void sub_061d580(Unk_HudPrioRec* pRec, void* pBatch, const void* pLayout, Unk_HudTexRef texA,
                 const Unk_HudVec2* pOffset, Unk_HudTexRef texB, bool last);

// @func 0x0061ceb0
// m_08 is first written with the common base value (-1) and then with 0x100000.  [V]
Unk_Hud14c7d10::Unk_Hud14c7d10(const void* pDef)
{
    m_08 = 0xffffffffu;
    m_0c = 1;
    m_10 = 0;
    m_14 = 0;
    m_1c = 0;
    m_30.m[0] = 1.0f;
    m_30.m[1] = 1.0f;
    m_30.m[2] = 1.0f;
    m_30.m[3] = 1.0f;
    m_40.m_words[0] = 0;
    m_40.m_words[1] = 0;
    m_40.m_index = 0xffffffffu;
    m_4c.m_words[0] = 0;
    m_4c.m_words[1] = 0;
    m_4c.m_index = 0xffffffffu;
    m_08 = 0x100000u;
    m_40 = sub_0af6720(*(const char* const*)((const uint8_t*)pDef + 0x18), 0);
    m_4c = sub_0af6720(*(const char* const*)((const uint8_t*)pDef + 0x40), 0);
    for (int i = 0; i < 8; ++i)
        m_queue[i] = NULL;
}

// @func 0x0061d130
// Copies the first 0x24 bytes of *pRec into the first free record and inserts it before the first
// queued record (after the head) whose priority is not above it, or at the first empty position.
// The head is never displaced; with all eight queued and the last one not lower it is not queued.
// A record that becomes the head is reset.  Nothing happens when no record is free.  [V]
// Original behaviour kept: inserting at the last position overwrites queue[7] without shifting, so
// the record it pointed to stays occupied (key != 0) but is no longer queued.
void sub_061d130(Unk_Hud14c7d10* p, const Unk_HudPrioRec* pRec)
{
    uint32_t r = 0;
    while (p->m_recs[r].m_key != 0)
    {
        if (++r == 8)
            return;
    }
    Unk_HudPrioRec* pNew = &p->m_recs[r];
    pNew->m_key = pRec->m_key;
    pNew->m_04 = pRec->m_04;
    for (int i = 0; i < 8; ++i)
        pNew->m_08[i] = pRec->m_08[i];
    pNew->m_10 = pRec->m_10;
    pNew->m_14 = pRec->m_14;
    pNew->m_18 = pRec->m_18;
    pNew->m_1c = pRec->m_1c;
    pNew->m_prio = pRec->m_prio;
    pNew->m_21 = pRec->m_21;
    pNew->pad_22[0] = pRec->pad_22[0];
    pNew->pad_22[1] = pRec->pad_22[1];
    pNew->m_24 = 0;
    pNew->m_28 = 0;
    pNew->m_30 = -1;
    uint32_t k = 0;
    if (p->m_queue[0] != NULL)
    {
        for (k = 1; k < 8; ++k)
        {
            if (p->m_queue[k] == NULL || pRec->m_prio > p->m_queue[k]->m_prio)
                break;
        }
        if (k == 8)
            return;
    }
    for (uint32_t j = 7; j > k; --j)
        p->m_queue[j] = p->m_queue[j - 1];
    p->m_queue[k] = pNew;
    if (k == 0)
    {
        pNew->m_2c = 0;
        pNew->m_24 = 0;
        pNew->m_28 = 0;
        pNew->m_30 = -1;
    }
}

// @func 0x0061d3b0
void Unk_HudPrioRec::sub_061d3b0()
{
    m_2c = 0;
    m_24 = 0;
    m_28 = 0;
    m_30 = -1;
}

// @func 0x0061d3d0
// Slot +0x38: clears every record (key 0, but also m_10 = 0 and m_1c = 0.0, unlike the
// constructor) and the queue, as one 0x1e0-byte clear.  [V]
void Unk_Hud14c7d10::vf_38()
{
    uint8_t* q = (uint8_t*)m_recs;
    for (uint32_t i = 0; i < 0x1e0; ++i)
        q[i] = 0;
}

// @func 0x0061d450
// Slot +0x10: the element stays marked while the head record has a key; a head with key 0 is
// dropped (not freed) and the next record becomes the head.  [V]
void Unk_Hud14c7d10::vf_10()
{
    m_0c = 0;
    Unk_HudPrioRec* pHead = m_queue[0];
    if (pHead == NULL)
        return;
    if (pHead->m_key != 0)
    {
        m_0c = 1;
        return;
    }
    for (int i = 0; i < 7; ++i)
        m_queue[i] = m_queue[i + 1];
    m_queue[7] = NULL;
    Unk_HudPrioRec* pNext = m_queue[0];
    if (pNext != NULL)
        pNext->sub_061d3b0();
}

// @func 0x0061d4e0
// Slot +0x18: draws the head record; the last flag is set when nothing follows it.
void Unk_Hud14c7d10::Draw(void* pBatch)
{
    if (!Unk_NetIsNetGame())
        return;
    if (*(const uint32_t*)(g_15d5d40 + 0x57a8) != 3)
        return;
    const uint8_t* pLayout = (const uint8_t*)LookupPointer(0x9353ed16);
    Unk_HudPrioRec* pHead = m_queue[0];
    if (pHead == NULL)
        return;
    Unk_HudVec2 offset = {0.0f, 0.0f};
    sub_061d580(pHead, pBatch, *(const void* const*)(pLayout + 0x80), m_40, &offset, m_4c,
                m_queue[1] == NULL);
}

// Fields of a record that unk/render.h declares as int32_t / padding but that this draw uses as
// floats (+0x24 / +0x28 / +0x2c timers) or as a texture reference (+0x08 words, +0x10 index).
// INFERRED accessors; offsets [V 0x61d5cf, 0x61d684, 0x61d6cc, 0x61dc4c].
static inline float& Tu615_F(Unk_HudPrioRec* p, uint32_t off) { return *(float*)((uint8_t*)p + off); }

// @func 0x0061d580
// Draws one queued message (only call: the head, offset {0, 0}).  Record roles from this draw:
// +0x00 text id (0 = free), +0x04 second text id (with +0x14 as its argument), +0x08 / +0x10 an
// icon reference (index -1 = none), +0x1c display time (layout +0x74 when not above 0), +0x21 rank
// (signed; > 0 also needs the 'ranks/%i' icon, rank + 1, from the icon manager g_16e6300: while it
// is missing the record is dropped once +0x2c passes 1 s), +0x22 / +0x23 flags, +0x24 time shown,
// +0x28 display timer (half speed when `last` and both flags are clear), +0x2c age, +0x30 last
// countdown number.  Past the display time the record is freed (key 0).  The panel slides in over
// 0.15 s (from +x 200 in a single-player game, by a 1 + 3u^2 scale in a network game), is halved
// in x when sub_063f510(screen) holds, fades in over 0.1 s and out over the last 0.5 s
// (sub_0c6ee00), and is drawn with the HUD alpha scale forced to 1 while g_1520720 slot +0x38 is
// set: the frame (texA, layout +0x08 / +0x10 / colour +0x20), then with flag +0x23 and more than
// one second left a pulsing countdown number 1..5 (sound 0x66c2e047 when it changes) through the
// menu text drawer, else the icon (layout +0x48 colour), else the rank through sub_031cd10; then
// text +0x00 (text box *(layout +0x58), raised by 70 with neither icon nor rank) and text +0x04
// (box *(layout +0x60)).  Sound 0x64315cc3 starts with a ranked record.  texB (the element's
// +0x4c) is passed but never read [V: no read of rbp+0x10].  Roles INFERRED.
void sub_061d580(Unk_HudPrioRec* pRec, void* pBatch, const void* pLayout, Unk_HudTexRef texA,
                 const Unk_HudVec2* pOffset, Unk_HudTexRef texB, bool last)
{
    const uint8_t* L = (const uint8_t*)pLayout;
    if (pRec->m_key == 0)
        return;
    const float dt = (float)*(const int32_t*)((const uint8_t*)g_1524a70.field_18 + 0xac) / 300.0f;
    Tu615_F(pRec, 0x2c) = dt + Tu615_F(pRec, 0x2c);
    const int32_t rank = (int8_t)pRec->m_21;
    if (rank > 0)
    {
        char name[0x80];   // INFERRED size (the slot is shared with later buffers of 0x80 bytes)
        sprintf(name, "ranks/%i", rank + 1);
        if (g_16e6300.sub_0994640(name) == NULL)
        {
            if (Tu615_F(pRec, 0x2c) > 1.0f)
                pRec->m_key = 0;
            return;
        }
        if (Tu615_F(pRec, 0x24) == 0.0f)
        {
            alignas(16) uint8_t info[0x220];   // sound-process spawn info (sfx-process.cpp)
            sub_07033f0(info, 0x64315cc3, 0);
            sub_0a80bb0((Unk_ProcessSpawnInfo*)info, NULL);
        }
    }
    const float limit = 0.0f < pRec->m_1c ? pRec->m_1c : *(const float*)(L + 0x74);
    const float shown = dt + Tu615_F(pRec, 0x24);
    Tu615_F(pRec, 0x24) = shown;
    float step;
    if (last && pRec->pad_22[0] == 0 && pRec->pad_22[1] == 0)
        step = dt * 0.5f;
    else
        // The frame time is read again here (not the value above) [V 0x61d6b4].
        step = (float)*(const int32_t*)((const uint8_t*)g_1524a70.field_18 + 0xac) / 300.0f;
    const float time = step + Tu615_F(pRec, 0x28);
    Tu615_F(pRec, 0x28) = time;
    if (time > limit)
    {
        pRec->m_key = 0;
        return;
    }

    g_15ffd00->SetDisplayWindowAspect((Unk_WindowContext*)pBatch, true, 1, 0, 400.0f);
    const float baseX = ((const Unk_HudVec2*)L)->x + pOffset->x;
    const float baseY = ((const Unk_HudVec2*)L)->y + pOffset->y;
    float dx = 0.0f;
    if (g_15dee08[0x32] == 0)
    {
        const float s = shown / 0.15f;
        if (1.0f > s)
        {
            const float u = 1.0f - s;
            dx = u * u * 200.0f;
        }
    }
    const float kx = sub_063f510((int32_t)g_15ffd00->m_508) ? 0.5f : 1.0f;
    const float x0 = dx + baseX;
    float scale = 1.0f;
    if (g_15dee08[0x32] != 0)
    {
        const float s = shown / 0.15f;
        if (1.0f > s)
        {
            const float u = 1.0f - s;
            scale = u * (u * 3.0f) + 1.0f;
        }
    }
    float* pScale = &g_1526220;   // indexed by screen (per-screen HUD alpha scales) [I]
    Unk_HudVec2 pos;
    pos.x = x0 * kx;
    pos.y = 0.0f + baseY;
    const float savedScale = pScale[g_15ffd00->m_508];
    if (g_1520720->vtbl->slot_38(g_1520720))
        pScale[g_15ffd00->m_508] = 1.0f;

    // Rank / countdown / icon box: layout +0x30 position and +0x38 size, scaled.
    const Unk_HudVec2 boxPos = {scale * *(const float*)(L + 0x30) + pos.x, scale * *(const float*)(L + 0x34) + pos.y};
    const Unk_HudVec2 boxSize = {scale * *(const float*)(L + 0x38), scale * *(const float*)(L + 0x3c)};
    const float fadeIn = sub_0c6ee00(Tu615_F(pRec, 0x28), 0.0f, 0.1f);
    GetMeNetPlayerTracker(g_15d5d40, g_15ffd00->m_508);   // result not used [V 0x61d92f]
    const float alpha = fadeIn - sub_0c6ee00(Tu615_F(pRec, 0x28), limit + -0.5f, limit);
    {
        Unk_Vec4f color = {{*(const float*)(L + 0x20), *(const float*)(L + 0x24), *(const float*)(L + 0x28),
                            alpha * *(const float*)(L + 0x2c)}};
        const Unk_HudVec2 p = {scale * *(const float*)(L + 0x08) + pos.x, scale * *(const float*)(L + 0x0c) + pos.y};
        const Unk_HudVec2 size = {scale * (kx * *(const float*)(L + 0x10)), scale * *(const float*)(L + 0x14)};
        const Unk_HudVec2 dir = {0.0f, 1.0f};
        const Unk_HudVec2 uv0 = {1.0f, 0.0f};
        const Unk_HudVec2 uv1 = {0.0f, 1.0f};
        sub_0af6c00(NULL, texA, &color, false, true, p, size, dir, uv0, uv1);
    }

    const float left = pRec->m_1c - Tu615_F(pRec, 0x24) + 0.999f;
    if (pRec->pad_22[1] != 0 && left > 1.0f)
    {
        // Countdown: the number pulses up to 5x during the last quarter of each second.
        const float frac = fmodf(left, 1.0f);
        const int32_t n = (int32_t)left;
        float w = (frac + -0.75f) * 4.0f;
        w = w > 0.0f ? w : 0.0f;
        w = w < 1.0f ? w : 1.0f;
        float grow = (1.0f - w) + w * 5.0f;
        grow = grow > 1.0f ? grow : 1.0f;
        grow = grow < 5.0f ? grow : 5.0f;
        const float z = scale * grow;
        const float wx = kx * boxSize.x;
        const float ex = wx * (z + -1.0f);
        const float ey = boxSize.y * (z + -1.0f);
        float rect[4];
        rect[0] = boxPos.x - ex;
        rect[1] = (boxPos.y + 40.0f) - ey;
        rect[2] = wx + (ex + ex);
        rect[3] = boxSize.y + (ey + ey);
        if ((uint32_t)(n - 1) <= 4)
        {
            if (n != pRec->m_30)
            {
                alignas(16) uint8_t info[0x220];   // sound-process spawn info (sfx-process.cpp)
                sub_07033f0(info, 0x66c2e047, 0);
                sub_0a80bb0((Unk_ProcessSpawnInfo*)info, NULL);
            }
            Unk_MenuColorXform xform;
            xform.m[0] = z + z;
            Unk_Vec4 c(_mm_loadu_ps((const float*)(L + 0x48)));
            const Unk_MenuColorXform* pXform = sub_031aac0(&xform, &c);
            const char* text = sub_031e190("%d", n);
            float box[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            sub_031c850(g_158d680 + 0x10, pBatch, pXform, text, rect, 1, 1, 0, box, false, false, false);
        }
        pRec->m_30 = n;
    }
    else if (pRec->m_10 != -1)
    {
        Unk_HudTexRef icon;
        icon.m_words[0] = *(const uint32_t*)&pRec->m_08[0];
        icon.m_words[1] = *(const uint32_t*)&pRec->m_08[4];
        icon.m_index = (uint32_t)pRec->m_10;
        Unk_Vec4f color = {{*(const float*)(L + 0x48), *(const float*)(L + 0x4c), *(const float*)(L + 0x50),
                            *(const float*)(L + 0x54) * alpha}};
        const Unk_HudVec2 dir = {0.0f, 1.0f};
        const Unk_HudVec2 uv0 = {0.0f, 0.0f};
        const Unk_HudVec2 uv1 = {1.0f, 1.0f};
        sub_0af6c00(NULL, icon, &color, false, true, boxPos, boxSize, dir, uv0, uv1);
    }
    else if ((int8_t)pRec->m_21 >= 0)
    {
        float rect[4] = {boxPos.x, boxPos.y, boxSize.x, boxSize.y};
        Unk_MenuColorXform xform;
        xform.m[0] = scale;
        Unk_Vec4 c(_mm_setr_ps(1.0f, 1.0f, 1.0f, alpha));
        const Unk_MenuColorXform* pXform = sub_031aac0(&xform, &c);
        Unk_031cd10Params params;
        params.m_00 = 0x2c;
        params.m_08[0] = 0;
        params.m_08[1] = 0;
        params.m_08[2] = (int8_t)pRec->m_21;
        params.m_08[3] = 0;
        params.m_18 = 0;
        params.m_1c = -1;
        params.m_20 = 0;
        params.m_24 = -1;
        params.m_28 = 1.0f;
        sub_031cd10(g_158d680 + 0x10, pBatch, pXform, &params, rect, 1, 1);
    }

    Unk_NdHudTextBox boxA = **(const Unk_NdHudTextBox* const*)(L + 0x58);
    Unk_NdHudTextBox boxB = **(const Unk_NdHudTextBox* const*)(L + 0x60);
    boxA.m_scale = scale * boxA.m_scale;
    boxB.m_scale = scale * boxB.m_scale;
    boxA.m_x = kx * boxA.m_x;
    boxA.m_w = kx * boxA.m_w;
    boxB.m_x = kx * boxB.m_x;
    boxB.m_w = kx * boxB.m_w;
    float dy = 0.0f;
    if (pRec->m_10 == -1 && (int8_t)pRec->m_21 < 0)
        dy = -70.0f;
    Unk_HudVec2 textPos;
    textPos.x = 0.0f + pos.x;
    textPos.y = dy + pos.y;
    Unk_HudVec2 posA = textPos;
    sub_0af5c70(&boxA, &posA, alpha, "%s", sub_0be50f0(&g_1a89460, (uint32_t)pRec->m_key));
    if (pRec->m_04 != 0)
    {
        char buf[0x80];
        sub_0be5380(&g_1a89460, buf, 0x80, (uint32_t)pRec->m_04, pRec->m_14, 0);
        Unk_HudVec2 posB = textPos;
        sub_0af5c70(&boxB, &posB, alpha, "%s", buf);
    }
    g_15ffd00->SetDisplayWindowAspect((Unk_WindowContext*)pBatch, false, 1, 0, 400.0f);
    pScale[g_15ffd00->m_508] = savedScale;
}

// @func 0x0061e000 sym=_ZN14Unk_Hud14c7d10D0Ev
// @func 0x0061dff0 sym=_ZN14Unk_Hud14c7d10D2Ev
Unk_Hud14c7d10::~Unk_Hud14c7d10()
{
}
