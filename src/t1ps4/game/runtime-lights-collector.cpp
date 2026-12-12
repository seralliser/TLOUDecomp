// runtime-lights-collector.cpp
//
// TU 24, 2 functions, 0x00031d50 .. 0x000325c4, all reconstructed.
// Original path (assert file string of the TU, used by AddGameRuntimeLights):
//   c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/runtime-lights-collector.cpp
//
// What it is: the game's callback for the runtime light list (passed to sub_0a96dc0 by
// RenderFrameJob): the 13 flashlight slots of the frame (cone lights, or a flickering point light
// for torches), an optional light at the render camera and an optional debug light.
//
// Names with image evidence: AddGameRuntimeLights, flashlightInfo (assert text 0x31ed3).
// Everything else is sub_/m_/INFERRED.
//
// Reconstructed by render-93.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <x86intrin.h>

#include "unk/assert.h"
#include "unk/startup.h"        // g_1524a70
#include "unk/process.h"        // Unk_1524a70_18 (clock ticks)
#include "unk/level.h"          // Unk_GetGameIface, g_181a770
#include "unk/script.h"         // LookupPointer
#include "unk/ndlib-util.h"     // sub_09b1f00
#include "unk/render.h"         // Unk_RenderViewCtx, sub_0abb180, sub_0c0ee40
#include "unk/ndlib-fx.h"       // light descriptions, sub_0a638b0, sub_0a63ff0, g_1a75f30
#include "unk/particle-ngen.h"  // sub_08cfc70
#include "unk/game-player.h"    // Unk_FlashlightSlotLight

#define RUNTIME_LIGHTS_COLLECTOR_FILE \
    "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/runtime-lights-collector.cpp"

Unk_Vec4f g_1568880;
Unk_Vec4f g_1568890;
static Unk_Vec4f g_15688b0;   // light colour; internal linkage (rip-relative stores) [V 0x325bb]

// Record found by LookupPointer(0x9b97fccd) ('flashlightInfo' [N]).  File-local view, roles [I].
struct Unk_FlashlightInfo
{
    float        m_00;      // +0x00 radius
    uint8_t      pad_04[0xc];
    const float* m_10;      // +0x10 colour (xyz used)
    float        m_18;      // +0x18 position flicker amplitude
    float        m_1c;      // +0x1c position flicker rate
    float        m_20;      // +0x20 intensity flicker amplitude
    float        m_24;      // +0x24 intensity flicker rate
    float        m_28;      // +0x28 intensity offset
    float        m_2c;      // +0x2c intensity limit
};

static inline float SettingF(const uint8_t* pSettings, uint32_t offset)
{
    return *(const float*)(pSettings + offset);
}

// (x, y, z, 0) and (x, y, z, 1) of four floats.
static inline __m128 LoadXyz0(const float* p)
{
    return _mm_blend_ps(_mm_loadu_ps(p), _mm_setzero_ps(), 8);
}
static inline __m128 LoadXyz1(const float* p)
{
    return _mm_blend_ps(_mm_loadu_ps(p), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8);
}

// The members the inline constructor of the cone light description sets [V 0x32090..0x320f2,
// 0x322dc..0x32350, 0x32427..0x324ed].  Original behaviour: the top four bits of the flag word keep
// what was on the stack.
static inline void InitConeLight(Unk_ConeLightDesc* d)
{
    d->m_48 = 0.0f;
    d->m_54 = (d->m_54 & 0xf0000000u) | 1u;
    d->m_58 = 0xffffffffu;
    d->m_5c = 0.0f;
    d->m_60 = 0.0f;
    memset(&d->m_6c, 0, sizeof(d->m_6c));
    d->m_90 = 0;
    d->m_98 = 0;
    d->m_a0 = 0.0f;
    d->m_a4 = 0.0f;
    d->m_a8 = 0.0f;
    d->m_ac[0] = 0;
    d->m_ac[1] = 0;
    d->m_ac[2] = 0;
    d->m_b8 = 0.0f;
    d->m_bc = 0.0f;
}

// As above for the point light description [V 0x31f93..0x31fcd]; the top eight bits are kept.
static inline void InitPointLight(Unk_PointLightDesc* d)
{
    d->m_38 = 0.0f;
    d->m_3c = (d->m_3c & 0xff000000u) | 1u;
    d->m_40 = 0xffffffffu;
    memset(&d->m_54, 0, sizeof(d->m_54));
    d->m_78 = 0;
    d->m_80 = 0;
    d->m_84 = 0;
    d->m_88 = 0;
    d->m_8c = 0.0f;
    d->m_90 = 0.0f;
    d->m_94 = 0;
    d->m_98[0] = 0;
    d->m_98[1] = 0;
}

// @func 0x00031d50
// The light colour is a local that starts as g_15688b0 (scaled by the view settings' +0x374 when
// flag is set) and takes each lit slot's own colour while the game interface byte +0x2e7d is clear;
// it carries over to the following slots and to the camera light.
void AddGameRuntimeLights(Unk_RuntimeLightList* pList, uint8_t flag, Unk_RenderViewCtx* pView)
{
    __m128 color = UnkR_Load(g_15688b0);
    const Unk_FlashlightSlotLight* pSlots =
        *(const Unk_FlashlightSlotLight* const*)(sub_09b1f00() + 0x1b0);
    const uint8_t* pSettings = (const uint8_t*)pView->m_10;
    if (flag) {
        const __m128 scaled = _mm_mul_ps(color, _mm_set1_ps(SettingF(pSettings, 0x374)));
        color = _mm_blend_ps(scaled, color, 8);
    }

    for (int32_t i = 0; i < 13; ++i) {
        const Unk_FlashlightSlotLight& slot = pSlots[i];
        if (!slot.m_52)
            continue;
        const float f58 = slot.m_58;
        const float f5c = slot.m_5c;
        const float f60 = slot.m_60;
        if (((const uint8_t*)Unk_GetGameIface())[0x2e7d] == 0)
            color = _mm_loadu_ps(slot.m_20);

        if (slot.m_53) {
            const float seconds = (float)g_1524a70.field_18->field_90.m_frame / 300.0f;
            const __m128 slotPos = LoadXyz1(slot.m_00);
            const Unk_FlashlightInfo* flashlightInfo = (const Unk_FlashlightInfo*)LookupPointer(0x9b97fccd);
            RECON_ASSERT(flashlightInfo, "flashlightInfo", RUNTIME_LIGHTS_COLLECTOR_FILE,
                         "AddGameRuntimeLights", 0x67);

            const __m128 posScale = _mm_set1_ps(flashlightInfo->m_18);
            const Unk_Vec4 posCurve = sub_0c0ee40(seconds * flashlightInfo->m_1c);
            const __m128 intensityScale = _mm_set1_ps(flashlightInfo->m_20);
            const __m128 intensityOffset = _mm_set1_ps(flashlightInfo->m_28);
            const float radius = flashlightInfo->m_00;
            const Unk_Vec4 c = sub_0c0ee40(seconds * flashlightInfo->m_24);
            __m128 v = _mm_mul_ps(UnkV_Splat0(c.m), intensityScale);
            v = _mm_mul_ps(UnkV_Splat1(c.m), v);
            v = _mm_mul_ps(UnkV_Splat2(c.m), v);
            v = _mm_max_ps(_mm_add_ps(v, intensityOffset), _mm_setzero_ps());
            const float intensity = _mm_cvtss_f32(_mm_min_ss(v, _mm_load_ss(&flashlightInfo->m_2c)));

            Unk_PointLightDesc desc;
            InitPointLight(&desc);
            __m128 pos = _mm_add_ps(_mm_mul_ps(posScale, posCurve.m), slotPos);
            pos = _mm_add_ps(pos, _mm_setr_ps(0.0f, 0.4f, 0.0f, 0.0f));
            UnkR_Store(desc.m_00, pos);
            UnkR_Store(desc.m_10, LoadXyz0(flashlightInfo->m_10));
            UnkR_Store(desc.m_20, _mm_set_ss(0.5f));
            desc.m_30 = radius;
            desc.m_34 = intensity;
            desc.m_3c = (desc.m_3c & 0xff000000u) | 0x201u;
            desc.m_44 = 0.05f;
            desc.m_48 = 7.0f;
            desc.m_4c = SettingF(pSettings, 0x14c);
            desc.m_50 = SettingF(pSettings, 0x150);
            desc.m_8c = f58;   // the slot's +0x5c is not used for torches [V]
            desc.m_90 = f60;
            sub_0a638b0(pList, pView, &desc, flag);
        } else {
            Unk_ConeLightDesc desc;
            InitConeLight(&desc);
            const __m128 slotPos = LoadXyz1(slot.m_00);
            const __m128 dir = LoadXyz0(slot.m_10);
            UnkR_Store(desc.m_00, slotPos);
            UnkR_Store(desc.m_10, color);
            UnkR_Store(desc.m_20, dir);
            UnkR_Store(desc.m_30, _mm_setzero_ps());
            desc.m_40 = slot.m_3c;
            desc.m_44 = slot.m_64 * SettingF(pSettings, 0x154);
            desc.m_4c = 0.01745329238474369f * slot.m_34;
            desc.m_50 = 0.01745329238474369f * slot.m_38;
            // Kind from the settings, bits 8, 21 and 23, bit 22 for slot 0.
            desc.m_54 = (desc.m_54 & 0xf0000000u) + pSettings[0x1d8] + 0xa00100u + ((i == 0 ? 1u : 0u) << 22);
            desc.m_5c = slot.m_30;
            desc.m_64 = SettingF(pSettings, 0x14c);
            desc.m_68 = SettingF(pSettings, 0x150);
            desc.m_a0 = f58;
            desc.m_a4 = f5c;
            desc.m_a8 = f60;
            if (i == 0) {
                // The player's light starts behind the slot position and reaches as far.
                const float back = *(const float*)(g_181a770 + 0x724);
                desc.m_90 = *(const uint64_t*)(g_1a75f30 + 0x7e8);
                UnkR_Store(desc.m_00, _mm_sub_ps(slotPos, _mm_mul_ps(dir, _mm_set1_ps(back))));
                desc.m_40 = back + slot.m_3c;
            }
            sub_0a63ff0(pList, pView, &desc, flag);
            if (slot.m_50) {
                const float scale = SettingF(pSettings, 0x154) * SettingF(pSettings, 0x20c);
                UnkR_Store(desc.m_10, _mm_mul_ps(_mm_set1_ps(scale), UnkR_Load(desc.m_10)));
                sub_08cfc70(g_16970f0, (const int32_t*)pView, (const Unk_RtSpotLight*)&desc);
            }
        }
    }

    if (g_181a770[0x16b]) {
        const Unk_RenderCamera* pCam = sub_0abb180(pView);
        Unk_ConeLightDesc desc;
        InitConeLight(&desc);
        const __m128 up = LoadXyz0(pCam->m_210.m);
        UnkR_Store(desc.m_00, _mm_add_ps(LoadXyz1(pCam->m_230.m), _mm_mul_ps(up, _mm_set1_ps(0.3f))));
        UnkR_Store(desc.m_10, color);
        UnkR_Store(desc.m_20, LoadXyz0(pCam->m_220.m));
        UnkR_Store(desc.m_30, _mm_setzero_ps());
        desc.m_40 = 25.0f;
        desc.m_44 = 1.0f;
        desc.m_4c = 1.04719758f;    // 0x3f860a92: 60 degrees
        desc.m_50 = 0.558505356f;   // 0x3f0efa35: 32 degrees
        desc.m_54 = (desc.m_54 & 0xf0000000u) | 0x200101u;
        desc.m_64 = SettingF(pSettings, 0x14c);
        desc.m_68 = SettingF(pSettings, 0x150);
        desc.m_a0 = 0.5f;
        desc.m_a4 = 0.5f;
        desc.m_a8 = 0.5f;
        sub_0a63ff0(pList, pView, &desc, flag);
    }

    if (g_181a770[0x6dc]) {
        Unk_ConeLightDesc desc;
        InitConeLight(&desc);
        const __m128 dir = UnkR_Load(g_1568890);
        // Original behaviour: w of the position is 10 and the colour is negative [V 0x32501, 0x324d8].
        UnkR_Store(desc.m_00, _mm_blend_ps(UnkR_Load(g_1568880), _mm_setr_ps(0.0f, 0.0f, 0.0f, 10.0f), 8));
        UnkR_Store(desc.m_10, _mm_setr_ps(-1.0f, -1.0f, -1.0f, 1.0f));
        UnkR_Store(desc.m_20, UnkV_NormalizeOr(dir, UnkV_Dot3(dir, dir), _mm_setr_ps(0.0f, -1.0f, 0.0f, 0.0f)));
        UnkR_Store(desc.m_30, _mm_setzero_ps());
        desc.m_40 = 25.0f;
        desc.m_44 = 1.0f;
        desc.m_4c = 1.04719758f;    // 0x3f860a92: 60 degrees
        desc.m_50 = 0.523598790f;   // 0x3f060a92: 30 degrees
        desc.m_54 = (desc.m_54 & 0xf0000000u) | 0x1000101u;
        desc.m_64 = SettingF(pSettings, 0x14c);
        desc.m_68 = SettingF(pSettings, 0x150);
        sub_0a63ff0(pList, pView, &desc, flag);
    }
}

// @func 0x000325a0
// Static initialiser (init-table slot 0x1554478).  g_1568880 is not initialised [V].
void sub_00325a0()
{
    UnkR_Store(g_1568890, _mm_setr_ps(0.0f, -1.0f, 0.0f, 0.0f));
    UnkR_Store(g_15688b0, _mm_setr_ps(1.2f, 1.2f, 1.2f, 1.0f));
}
