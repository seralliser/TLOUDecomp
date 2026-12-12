// Reconstruction of TU 858 (0x849950..0x849edb, 6 functions, all reconstructed).
//
// Path UNRESOLVED: no source-path string; db/curated/tu_modules.csv gives gamelib (neighbour
// interpolation, low).  No ndlib helper pair.
//
// What it is [I]: the sun flare object g_1520728 (type Unk_14e4460, unk/render.h).  Every frame
// (sub_0849c30, from PostRenderCameraFinalized) it looks for a background with login flag 0x40,
// picks a texture id and queues a flare through slot +0x08 of *g_173f590 at a position computed
// from settings block g_1a85e50 (+0x20 direction or +0x62c / +0x630 angles, +0x638 distance).
// 'Sunflare Sample Type' / 'Sunflare Location' come from lensflare.cpp's debug menu.
// g_1520728 itself is constant-initialised .data that unk/ndlib-fx.h declares as bytes; it is not
// defined here.  No names with image evidence in this TU.
//
// Reconstructed by render-93.
#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <x86intrin.h>

#include "unk/startup.h"          // sub_0c6acc0
#include "unk/script.h"           // LookupPointer
#include "unk/corelib-memory.h"
#include "unk/ndlib-io.h"         // g_1520720
#include "unk/render.h"           // Unk_14e4460, sub_0849a00, Unk_BackgroundMgr, sub_0aa82a0
#include "unk/ndlib-fx.h"         // g_179fe00, g_1a85e50

static inline float SettingF(const uint8_t* pSettings, uint32_t offset)
{
    return *(const float*)(pSettings + offset);
}
static inline int32_t SettingI(const uint8_t* pSettings, uint32_t offset)
{
    return *(const int32_t*)(pSettings + offset);
}

// The flag word the current frame reads: render copy inside render jobs, the game copy otherwise
// (background.h inline, as in background.cpp).  Takes the address only; pBg may be NULL here
// [V 0x849d17..0x849d35].
static inline const uint8_t* FlagsOf(const Unk_Background* pBg)
{
    Unk_c6acc0_out info;
    const bool render = sub_0c6acc0(&info) && info.field_38 < 0;
    const uint8_t* p = (const uint8_t*)pBg;
    return render ? p + 0x120 : p + 0x11c;
}

// Reader side of the background manager's word +0x190 (bit 63: writer).  INFERRED helpers.
static inline void ReadLock(volatile int64_t* p)
{
    for (;;) {
        const int64_t v = *p & 0x7fffffffffffffffLL;
        if (__sync_val_compare_and_swap(p, v, v + 1) == v)
            break;
    }
    __builtin_ia32_lfence();
}
static inline void ReadUnlock(volatile int64_t* p)
{
    __builtin_ia32_sfence();
    __sync_fetch_and_sub(p, 1);
}

// Unsigned integers to floats, four lanes (the SSE sequence for uitofp) [V 0x849dbc..0x849dda].
static inline __m128 UintToFloat4(uint32_t value)
{
    const __m128i v = _mm_set1_epi32((int32_t)value);
    const __m128i lo = _mm_blend_epi16(v, _mm_set1_epi32(0x4b000000), 0xaa);
    const __m128i hi = _mm_blend_epi16(_mm_srli_epi32(v, 16), _mm_set1_epi32(0x53000000), 0xaa);
    const __m128 h = _mm_add_ps(_mm_castsi128_ps(hi), _mm_castsi128_ps(_mm_set1_epi32((int32_t)0xd3000080)));
    return _mm_add_ps(_mm_castsi128_ps(lo), h);
}

// @func 0x00849950
Unk_14e4460::Unk_14e4460()
{
    m_08 = 1000.0f;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    m_20 = 0;
}

// @func 0x00849980 sym=_ZN11Unk_14e4460D1Ev
// @func 0x00849990 sym=_ZN11Unk_14e4460D0Ev
Unk_14e4460::~Unk_14e4460()
{
}

// @func 0x008499a0
// No direct callers [V]; inlined in sub_0849c30.
void sub_08499a0(Unk_14e4460* self, const Unk_Background* pBg)
{
    if (pBg != NULL && (*FlagsOf(pBg) & 0x40))
        self->m_08 = 1000.0f;
}

// @func 0x00849a00
// World position of the flare.  Location 1 (p +0x14 when slot +0x48 of *g_173f590 says so, else
// settings +0x654 == 0): direction from the two angles, with the distance p +0x08 turned into a
// height offset; otherwise away from the camera against the direction at settings +0x20.
// Prototype as declared by render-83 (tu_1337.cpp); p is the Unk_14e4460 object.
Unk_Vec4 sub_0849a00(const uint8_t* p, const Unk_RenderCamera* pCam, const uint8_t* pSettings)
{
    const Unk_14e4460* self = (const Unk_14e4460*)p;
    const int32_t setting654 = SettingI(pSettings, 0x654);
    const int32_t location = ((Unk_173f590Tu858*)g_173f590)->vf_48() ? self->m_14 : (int32_t)(setting654 == 0);

    if (location == 1) {
        const float a = 0.01745329238474369f * SettingF(pSettings, 0x62c);
        const float b = 0.01745329238474369f * SettingF(pSettings, 0x630);
        // Sine and cosine of the four lanes (a, b, 0, 0); the last two are not used [V].
        const __m128 sinA = _mm_set1_ps(sinf(a));
        const __m128 sinB = _mm_set1_ps(sinf(b));
        sinf(0.0f);
        sinf(0.0f);
        const __m128 cosA = _mm_set1_ps(cosf(a));
        const __m128 cosB = _mm_set1_ps(cosf(b));
        cosf(0.0f);
        cosf(0.0f);
        const __m128 dist = _mm_set1_ps(SettingF(pSettings, 0x638));
        __m128 v = _mm_unpackhi_ps(_mm_mul_ps(cosA, cosB), _mm_mul_ps(sinA, cosB));
        v = _mm_unpackhi_ps(v, sinB);   // (cosA cosB, sinB, sinA cosB, sinB)
        v = _mm_mul_ps(v, dist);
        const __m128 invFar = UnkV_RecipNR(_mm_set1_ps(self->m_08));
        const __m128 height = _mm_mul_ps(_mm_set1_ps(SettingF(pSettings, 0x618)), _mm_mul_ps(dist, invFar));
        v = _mm_blend_ps(v, _mm_add_ps(UnkV_Splat1(v), height), 2);
        return Unk_Vec4(_mm_add_ps(v, UnkR_Load(pCam->m_230)));
    }
    const __m128 dir = UnkR_Normalize(UnkR_Load3((const float*)(pSettings + 0x20)));
    const __m128 offset = _mm_mul_ps(_mm_set1_ps(SettingF(pSettings, 0x638)), dir);
    return Unk_Vec4(_mm_sub_ps(UnkR_Load(pCam->m_230), offset));
}

// Result of LookupPointer(0x93e1298c) as read here: a count and an id array [V 0x849dde, 0x849e3d].
// File-local view; the DC type is UNRESOLVED.
struct Unk_93e1298c
{
    uint32_t        m_count;
    uint32_t        pad_04;
    const uint32_t* m_ids;
};

// @func 0x00849c30
// Caller PostRenderCameraFinalized (0x3c38).
void sub_0849c30(Unk_14e4460* self)
{
    if (g_1520720->vtbl->slot_38(g_1520720))
        return;

    Unk_BackgroundMgr* pMgr = (Unk_BackgroundMgr*)g_179fe00;
    ReadLock(&pMgr->m_190);
    const int32_t numBackgrounds = (int32_t)pMgr->m_numBackgrounds;
    ReadUnlock(&pMgr->m_190);
    for (int32_t i = 0; i != numBackgrounds; ++i) {
        ReadLock(&pMgr->m_190);
        const Unk_Background* pBg = pMgr->m_bgs[i];
        ReadUnlock(&pMgr->m_190);
        const uint8_t* pFlags = FlagsOf(pBg);
        if (pBg != NULL && (*(const uint16_t*)pFlags & 0x40))
            sub_08499a0(self, pBg);
    }

    const Unk_93e1298c* pIds = (const Unk_93e1298c*)LookupPointer(0x93e1298c);
    if (pIds == NULL)
        return;

    // Index clamped to [0, count], not count - 1 (original behaviour).
    const int32_t setting654 = SettingI(g_1a85e50, 0x654);
    __m128 f = _mm_min_ps(UintToFloat4((uint32_t)SettingI(g_1a85e50, 0x650)), UintToFloat4(pIds->m_count));
    f = _mm_max_ps(f, _mm_setzero_ps());
    const uint32_t index = (uint32_t)_mm_cvttss_si64(f);
    if (SettingF(g_1a85e50, 0x634) == 0.0f)
        return;
    if ((*(const uint32_t*)(g_1526120 + 0x98) | *(const uint32_t*)(g_1526120 + 0x54)) != 0)
        return;

    const uint32_t id = pIds->m_ids[index];
    const uint32_t sampleType = ((Unk_173f590Tu858*)g_173f590)->vf_48() ? (uint32_t)self->m_10
                                                                         : (setting654 == 0 ? 3u : 0u);
    Unk_173f590Tu858* pFlares = (Unk_173f590Tu858*)g_173f590;
    const Unk_Vec4 pos = sub_0849a00((const uint8_t*)self, (const Unk_RenderCamera*)sub_0aa82a0(0), g_1a85e50);
    const Unk_Vec4 color(_mm_set1_ps(1.0f));
    pFlares->vf_08(&pos, &color, id, sampleType, 1, 32.0f);
}
