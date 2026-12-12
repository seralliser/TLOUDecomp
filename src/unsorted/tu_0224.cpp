// Reconstruction of TU 224 (0x1c85c0..0x1c8775, 8 functions) by o55-weap-1.
// No source-path string; the TU sits between ai/component/scripted-animation.cpp (TU 223) and
// ai/component/patrol.cpp (TU 225).  Module: game/ai/component (tu_modules.csv, neighbour
// interpolation, medium).
//
// A reference held by the NPC at +0x1020 (Npc::Npc clears it, sub_009a0c0 sets it, sub_00b8ad0
// re-resolves it): a blend factor, a DC record id and a pointer to a 0xb4-byte settings record
// looked up in the AI DC module (sub_01b0eb0).  Two getters blend pairs of record floats by the
// factor; two copy the whole record out and in.  sub_01c8710 fills a built-in default record
// (bss 0x157df08, id 0x7da10789) and returns a reference to it by value.  Roles UNRESOLVED;
// names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/game-ai.h"   // g_151a138, sub_01b0eb0

// 0xb4-byte settings record (size from the copies [V 0x1c8670]); fields at touched offsets.
struct Unk_AiBlendSettings
{
    uint32_t pad_00[2];
    float    field_08;     // +0x08 [V] blend pair A (factor 0)
    float    field_0c;     // +0x0c [V] blend pair A (factor 1)
    float    field_10;     // +0x10 [V] blend pair B (factor 0)
    float    field_14;     // +0x14 [V] blend pair B (factor 1)
    float    field_18;     // +0x18 [V] default 0
    float    field_1c;     // +0x1c [V] default 10000
    float    field_20;     // +0x20 [V] default 1
    uint32_t pad_24[2];
    float    field_2c;     // +0x2c [V] default 8
    float    field_30;     // +0x30 [V] default 2
    float    field_34;     // +0x34 [V] default 4
    uint32_t pad_38[2];
    float    field_40;     // +0x40 [V] default 8
    uint32_t pad_44[0x1c];
};

struct Unk_AiBlendRef
{
    float                      m_factor;      // +0x00 [V]
    uint32_t                   m_id;          // +0x04 [V]
    const Unk_AiBlendSettings* m_pSettings;   // +0x08 [V]

    Unk_AiBlendRef(uint32_t id, const Unk_AiBlendSettings* p);
};

static Unk_AiBlendSettings g_157df08;   // .bss default record, internal (rip-relative stores) [V 0x1c8722]

// @func 0x001c85c0
void sub_01c85c0(Unk_AiBlendRef* p)
{
    __builtin_memset(p, 0, sizeof(*p));
}

// @func 0x001c85d0 sym=_ZN14Unk_AiBlendRefC2EjPK19Unk_AiBlendSettings
Unk_AiBlendRef::Unk_AiBlendRef(uint32_t id, const Unk_AiBlendSettings* p) : m_factor(0.0f), m_id(id), m_pSettings(p)
{
}

// @func 0x001c85e0
float sub_01c85e0(const Unk_AiBlendRef* p)
{
    const float t = p->m_factor;
    return (1.0f - t) * p->m_pSettings->field_08 + t * p->m_pSettings->field_0c;
}

// @func 0x001c8610
float sub_01c8610(const Unk_AiBlendRef* p)
{
    const float t = p->m_factor;
    return (1.0f - t) * p->m_pSettings->field_10 + t * p->m_pSettings->field_14;
}

// @func 0x001c8640
void sub_01c8640(Unk_AiBlendRef* p)
{
    if (p->m_pSettings)
        p->m_pSettings = (const Unk_AiBlendSettings*)sub_01b0eb0(&g_151a138, p->m_id);
}

// @func 0x001c8670
void sub_01c8670(const Unk_AiBlendRef* p, Unk_AiBlendSettings* pOut)
{
    *pOut = *p->m_pSettings;
}

// @func 0x001c86c0
// Writes through the (const) record pointer.
void sub_01c86c0(const Unk_AiBlendRef* p, const Unk_AiBlendSettings* pIn)
{
    *(Unk_AiBlendSettings*)p->m_pSettings = *pIn;
}

// @func 0x001c8710
Unk_AiBlendRef sub_01c8710()
{
    g_157df08.field_08 = 8.0f;
    g_157df08.field_0c = 8.0f;
    g_157df08.field_10 = 10.0f;
    g_157df08.field_14 = 10.0f;
    g_157df08.field_18 = 0.0f;
    g_157df08.field_1c = 10000.0f;
    g_157df08.field_20 = 1.0f;
    g_157df08.field_2c = 8.0f;
    g_157df08.field_30 = 2.0f;
    g_157df08.field_34 = 4.0f;
    g_157df08.field_40 = 8.0f;
    return Unk_AiBlendRef(0x7da10789, &g_157df08);
}
