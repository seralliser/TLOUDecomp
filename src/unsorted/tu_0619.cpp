// tu_0619.cpp
//
// TU 619 (0x6261b0..0x626d05, 9 functions; all reconstructed here).  Reconstruction by render-50;
// the record draw 0x626820 by render-74 (records are trophy messages: key = trophy table index).
// No source-path string; db/curated/tu_modules.csv places it in game/render/gui by neighbour
// interpolation (between TU 618 and hud-inventory.cpp, TU 620).
//
// One HUD element, Unk_Hud14c7fe8 (unk/render.h), kept by hud.cpp at Unk_GameHud +0x570: eight
// message records and a queue of up to eight of them; the first one in the queue is drawn and
// dropped once hud 0's HudGameState +0x1180 falls back to zero.  Names are placeholders; roles
// INFERRED.
//
// 0x626820 reads the layout record *(LookupPointer(0x9353ed16) +0x68) through byte offsets and
// accumulates the record's +0x10 / +0x14 / +0x18 as floats (declared int32_t in unk/render.h).
#include <stddef.h>
#include <stdint.h>

#include "unk/game-hud.h"   // HudGameState
#include "unk/game-net.h"   // g_15ff120, Unk_NetIsNetGame
#include "unk/render.h"     // Unk_Hud14c7fe8, Unk_HudQueueRec, Unk_GameHud, sub_0af54e0
#include "unk/script.h"     // LookupPointer
#include "unk/game-trophy.h"   // g_15686f0, Unk_TrophyDef
#include "unk/game-ai.h"    // g_15dee08
#include "unk/ndlib-io.h"   // g_1520720
#include "unk/corelib-math.h"   // sub_0c6ee00
#include "unk/startup.h"    // g_1524a70
#include "unk/text.h"       // sub_0be50f0, g_1a89460
#include <stdio.h>          // snprintf

// Same TU, defined below: draws one record (offset is {0, 0} at the only call) [V abi 0x626820].
void sub_0626820(Unk_HudQueueRec* pRec, void* pBatch, const void* pLayout, const Unk_HudTexRef* pTex,
                 const Unk_HudVec2* pOffset, bool last);

// @func 0x006261b0
// m_08 is first written with the common base value (-1) and then with 0x2000000.  [V]
Unk_Hud14c7fe8::Unk_Hud14c7fe8(const void* pDef)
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
    m_08 = 0x2000000u;
    m_40 = sub_0af54e0(*(const uint32_t*)((const uint8_t*)pDef + 0x18), 0);
    for (int i = 0; i < 8; ++i)
        m_queue[i] = NULL;
    m_170 = false;
}

// @func 0x00626390
// Copies the first 16 bytes of *pRec into the first free record and inserts it at the first empty
// queue position (the entries after it move up one place; with all eight taken it is not queued).
// A record that becomes the head is cleared.  Nothing happens when no record is free.  [V]
void sub_0626390(Unk_Hud14c7fe8* p, const Unk_HudQueueRec* pRec)
{
    uint32_t r = 0;
    while (p->m_recs[r].m_key >= 0)
    {
        if (++r == 8)
            return;
    }
    Unk_HudQueueRec* pNew = &p->m_recs[r];
    pNew->m_key = pRec->m_key;
    pNew->m_04 = pRec->m_04;
    pNew->m_08 = pRec->m_08;
    pNew->m_0c = pRec->m_0c;
    pNew->m_10 = 0;
    pNew->m_14 = 0;
    uint32_t k = 0;
    while (p->m_queue[k] != NULL)
    {
        if (++k == 8)
            return;
    }
    for (uint32_t j = 7; j > k; --j)
        p->m_queue[j] = p->m_queue[j - 1];
    p->m_queue[k] = pNew;
    if (k == 0)
    {
        pNew->m_18 = 0;
        pNew->m_10 = 0;
        pNew->m_14 = 0;
    }
}

// @func 0x00626570
void Unk_HudQueueRec::sub_0626570()
{
    m_18 = 0;
    m_10 = 0;
    m_14 = 0;
}

// @func 0x00626580
// Slot +0x38: empties the queue and frees every record.  [V]
void Unk_Hud14c7fe8::vf_38()
{
    for (int i = 0; i < 8; ++i)
        m_queue[i] = NULL;
    for (int i = 0; i < 8; ++i)
    {
        m_recs[i].m_18 = 0;
        m_recs[i].m_14 = 0;
        m_recs[i].m_10 = 0;
        m_recs[i].m_key = -1;
    }
}

// The record's +0x10 / +0x14 / +0x18 words are accumulated as floats here [V 0x6268a6..0x6268d7]
// (Unk_HudQueueRec declares them int32_t; only zero is ever stored through that view).  INFERRED.
static inline float& Tu619_F(Unk_HudQueueRec* p, uint32_t off) { return *(float*)((uint8_t*)p + off); }

// @func 0x00626820
// Draws one trophy message (record key = trophy table index): nothing while the screen's HUD alpha
// scale is 0.  The record's three timers advance by the frame time (the display timer +0x14 at half
// speed when `last`); past layout +0x64 the record is freed.  The panel slides in over 0.15 s (from
// +x 200 in a single-player game, by a 1 + 3u^2 scale in a network game), fades in over 0.1 s
// (sub_0c6ee00), and is drawn with the HUD alpha scale forced to 1 while g_1520720 slot +0x38 is
// set: the frame sprite (*pTex, layout +0x08 / +0x10 / colour +0x1c), the trophy icon (record +0x04
// reference unless its index is -1; layout +0x2c / +0x34 / colour +0x3c), the trophy name (text box
// *(layout +0x50), raised by 70 without icon) and "$<points>" (text box *(layout +0x58)).  [V]
void sub_0626820(Unk_HudQueueRec* pRec, void* pBatch, const void* pLayout, const Unk_HudTexRef* pTex,
                 const Unk_HudVec2* pOffset, bool last)
{
    const uint8_t* L = (const uint8_t*)pLayout;
    float* pScale = &g_1526220;   // indexed by screen (per-screen HUD alpha scales) [I]
    if (pScale[g_15ffd00->m_508] == 0.0f)
        return;
    const Unk_TrophyDef* pTrophy = g_15686f0.sub_00313e0(pRec->m_key);
    float dt = (float)*(const int32_t*)((const uint8_t*)g_1524a70.field_18 + 0xac) / 300.0f;
    Tu619_F(pRec, 0x18) = dt + Tu619_F(pRec, 0x18);
    const float shown = dt + Tu619_F(pRec, 0x10);
    Tu619_F(pRec, 0x10) = shown;
    if (last)
        dt *= 0.5f;
    const float time = dt + Tu619_F(pRec, 0x14);
    Tu619_F(pRec, 0x14) = time;
    if (time > *(const float*)(L + 0x64))
    {
        pRec->m_key = -1;
        return;
    }
    Unk_HudVec2 pos;
    pos.x = ((const Unk_HudVec2*)L)->x + pOffset->x;
    pos.y = ((const Unk_HudVec2*)L)->y + pOffset->y;
    float scale = 1.0f;
    if (g_15dee08[0x32] != 0)
    {
        const float s = shown / 0.15f;
        pos.x = pos.x + 0.0f;
        pos.y = pos.y + 0.0f;
        if (1.0f > s)
        {
            const float u = 1.0f - s;
            scale = u * (u * 3.0f) + 1.0f;
        }
    }
    else
    {
        const float s = shown / 0.15f;
        float dx = 0.0f;
        if (1.0f > s)
        {
            const float u = 1.0f - s;
            dx = u * u * 200.0f;
        }
        pos.x = pos.x + dx;
        pos.y = pos.y + 0.0f;
    }
    const float savedScale = pScale[g_15ffd00->m_508];
    if (g_1520720->vtbl->slot_38(g_1520720))
        pScale[g_15ffd00->m_508] = 1.0f;
    const float alpha = sub_0c6ee00(Tu619_F(pRec, 0x14), 0.0f, 0.1f);
    {
        Unk_Vec4f color = {{*(const float*)(L + 0x1c), *(const float*)(L + 0x20), *(const float*)(L + 0x24),
                            alpha * *(const float*)(L + 0x28)}};
        const Unk_HudVec2 p = {scale * *(const float*)(L + 0x08) + pos.x, scale * *(const float*)(L + 0x0c) + pos.y};
        const Unk_HudVec2 size = {scale * *(const float*)(L + 0x10), scale * *(const float*)(L + 0x14)};
        const Unk_HudVec2 dir = {0.0f, 1.0f};
        const Unk_HudVec2 uv0 = {1.0f, 0.0f};
        const Unk_HudVec2 uv1 = {0.0f, 1.0f};
        sub_0af6c00(pBatch, *pTex, &color, false, true, p, size, dir, uv0, uv1);
    }
    float textDy;
    if (pRec->m_0c != -1)
    {
        Unk_HudTexRef icon;
        icon.m_words[0] = (uint32_t)pRec->m_04;
        icon.m_words[1] = (uint32_t)pRec->m_08;
        icon.m_index = (uint32_t)pRec->m_0c;
        Unk_Vec4f color = {{*(const float*)(L + 0x3c), *(const float*)(L + 0x40), *(const float*)(L + 0x44),
                            alpha * *(const float*)(L + 0x48)}};
        const Unk_HudVec2 p = {scale * *(const float*)(L + 0x2c) + pos.x, scale * *(const float*)(L + 0x30) + pos.y};
        const Unk_HudVec2 size = {scale * *(const float*)(L + 0x34), scale * *(const float*)(L + 0x38)};
        const Unk_HudVec2 dir = {0.0f, 1.0f};
        const Unk_HudVec2 uv0 = {0.0f, 0.0f};
        const Unk_HudVec2 uv1 = {1.0f, 1.0f};
        sub_0af6c00(pBatch, icon, &color, false, true, p, size, dir, uv0, uv1);
        textDy = 0.0f;
    }
    else
    {
        textDy = -70.0f;
    }
    const char* name = sub_0be50f0(&g_1a89460, pTrophy->field_00);
    Unk_NdHudTextBox boxName = **(const Unk_NdHudTextBox* const*)(L + 0x50);
    Unk_NdHudTextBox boxPoints = **(const Unk_NdHudTextBox* const*)(L + 0x58);
    boxName.m_scale = scale * boxName.m_scale;
    boxPoints.m_scale = scale * boxPoints.m_scale;
    pos.x = pos.x + 0.0f;
    pos.y = pos.y + textDy;
    Unk_HudVec2 textPos = pos;
    const Unk_Vec4f tint = {{1.0f, 0.70980394f, 0.17647059f, alpha}};
    sub_0af6470(&boxName, &textPos, &tint, 1.0f, name);
    char buf[16];
    snprintf(buf, 0x10, "$%d", pTrophy->m_points);
    Unk_HudVec2 pointsPos = pos;
    sub_0af5c70(&boxPoints, &pointsPos, alpha, buf);
    pScale[g_15ffd00->m_508] = savedScale;
}

// @func 0x006266c0
// Slot +0x10.  Reads hud 0 (g_15ff120) directly, not the current hud.  While the head record is
// valid and the value is zero the element is marked for update; otherwise, unless the value was
// non-zero at the previous update, the head is freed and the queue moves down.  [V]
void Unk_Hud14c7fe8::vf_10()
{
    m_0c = 0;
    const float value = ((Unk_GameHud*)g_15ff120)->m_gameState->m_1180;
    const bool wasActive = m_170;
    m_170 = value != 0.0f;
    if (wasActive)
        return;
    Unk_HudQueueRec* pHead = m_queue[0];
    if (pHead == NULL)
        return;
    if (pHead->m_key >= 0 && value == 0.0f)
    {
        m_0c = 1;
        return;
    }
    pHead->m_18 = 0;
    pHead->m_14 = 0;
    pHead->m_10 = 0;
    pHead->m_key = -1;
    for (int i = 0; i < 7; ++i)
        m_queue[i] = m_queue[i + 1];
    m_queue[7] = NULL;
    Unk_HudQueueRec* pNext = m_queue[0];
    if (pNext != NULL)
        pNext->sub_0626570();
}

// @func 0x006267b0
// Slot +0x18: draws the head record; the last flag is set in network games when nothing follows.
void Unk_Hud14c7fe8::Draw(void* pBatch)
{
    const uint8_t* pLayout = (const uint8_t*)LookupPointer(0x9353ed16);
    Unk_HudQueueRec* pHead = m_queue[0];
    if (pHead == NULL)
        return;
    const void* pRecLayout = *(const void* const*)(pLayout + 0x68);
    bool last = Unk_NetIsNetGame() ? m_queue[1] == NULL : false;
    Unk_HudVec2 offset = {0.0f, 0.0f};
    sub_0626820(pHead, pBatch, pRecLayout, &m_40, &offset, last);
}

// @func 0x00626d00 sym=_ZN14Unk_Hud14c7fe8D0Ev
// @func 0x00626cf0 sym=_ZN14Unk_Hud14c7fe8D2Ev
Unk_Hud14c7fe8::~Unk_Hud14c7fe8()
{
}
