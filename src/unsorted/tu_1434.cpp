// Reconstruction of TU 1434 (0xc1ee00..0xc213a6, 5 functions, all reconstructed).
//
// Path UNRESOLVED: no source-path string.  It sits between TU 1433 and TU 1435, neither with a
// known path.
//
// What it is [I]: the static (background) lights of a view.  sub_0c1f080, called when a view
// collects its lights (sub_0abb470), walks the 64 slots of the background light set (Unk_LightSet,
// TU 1190) and registers every enabled record with the functions of lights/runtime-lights.cpp
// (TU 1193).  Renderer code.  No names with image evidence.
//
// Reconstructed by render-101.
#include <stddef.h>
#include <stdint.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/startup.h"          // sub_0c6acc0
#include "unk/bound-frame.h"      // UnkQ_Rotate
#include "unk/joint-modifiers.h"  // sub_0a74fc0 (clock)
#include "unk/ndlib-io.h"         // g_1820740
#include "unk/render.h"           // view, background, FindTextureById, sub_0b43c70, g_181a770
#include "unk/ndlib-fx.h"         // light descriptions, light set, background light records

// @func 0x00c1ee00 sym=_ZL11sub_0c1ee00PcmPKcz
// @func 0x00c1eec0 sym=_ZL11sub_0c1eec0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1ee00, sub_0c1eec0)

// @func 0x00c1efe0
// Phase in [0, 1) of *pTick for two rates: a period is 300 / rate ticks (truncated); a rate of 0
// gives 0.  Original bug kept: a rate above 300 makes the period 0 and divides by it.
// Caller: sub_0a63240; inlined twice in sub_0c1f220.
void sub_0c1efe0(const I32* pTick, float* pOut0, float* pOut1, float rate0, float rate1)
{
    I32 period0 = 1;
    I32 period1 = 1;
    if (rate0 != 0.0f)
        period0 = (I32)(300.0f / rate0);
    if (rate1 != 0.0f)
        period1 = (I32)(300.0f / rate1);
    const I32 tick = *pTick;
    const I32 rest0 = tick % period0;
    const I32 rest1 = tick % period1;
    *pOut0 = rate0 != 0.0f ? (float)rest0 / (float)period0 : 0.0f;
    *pOut1 = rate1 != 0.0f ? (float)rest1 / (float)period1 : 0.0f;
}

// @func 0x00c1f080
// Registers the lights of all slots of the set p (Unk_LightSet).  With the render option +0x1f4 a
// white point light of radius 15 and intensity option +0x1f8 is added 10 m in front of the camera
// and 1 m above.  Caller: sub_0abb470.
void sub_0c1f080(uint8_t* pListBytes, Unk_RenderViewCtx* pView, uint8_t* p, uint8_t flag)
{
    Unk_RuntimeLightList* pList = (Unk_RuntimeLightList*)pListBytes;
    const Unk_LightSet* pSet = (const Unk_LightSet*)p;
    if (g_181a770[0x1f4]) {
        const Unk_RenderCamera* pCam = sub_0abb180(pView);
        const __m128 zero = _mm_setzero_ps();
        const __m128 pos = _mm_blend_ps(zero, UnkR_Load(pCam->m_230), 7);
        const __m128 dir = _mm_blend_ps(zero, UnkR_Load(pCam->m_220), 7);
        Unk_PointLightDesc desc = Unk_PointLightDesc();
        UnkR_Store(desc.m_00, _mm_add_ps(_mm_add_ps(pos, _mm_mul_ps(dir, _mm_set1_ps(10.0f))),
                                         _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f)));
        UnkR_Store(desc.m_10, _mm_set1_ps(1.0f));
        desc.m_30 = 15.0f;
        desc.m_34 = *(const float*)(g_181a770 + 0x1f8);
        desc.m_3c = 1;
        desc.m_40 = 0xffffffff;
        desc.m_4c = 1.0f;
        desc.m_50 = 1.0f;
        sub_0a638b0(pList, pView, &desc, flag);
    }
    for (U32 i = 0; i < 32; ++i)
        sub_0c1f220(pList, pView, &pSet->m_slots[0][i], flag);
    for (U32 i = 0; i < 32; ++i)
        sub_0c1f220(pList, pView, &pSet->m_slots[1][i], flag);
}

// Reads the extra record at *ppCursor (zeros without one) and moves the cursor to the next.  True
// when there is a record.  INFERRED helper: the code is repeated in the four loops.
static inline bool Unk_ReadLightExtra(Unk_BgLightExtra* pOut, const U8** ppCursor, U32 format, U32 stride)
{
    *pOut = Unk_BgLightExtra();
    const Unk_BgLightExtra* p = (const Unk_BgLightExtra*)*ppCursor;
    if (p == NULL)
        return false;
    if (format <= 3) {
        pOut->m_00 = p->m_00;
        pOut->m_04 = p->m_04;
        pOut->m_08 = p->m_08;
        _mm_storeu_ps(pOut->m_0c, _mm_loadu_ps(p->m_0c));
        if (format >= 1) {
            pOut->m_1c = p->m_1c;
            pOut->m_20 = p->m_20;
            pOut->m_24 = p->m_24;
        }
        if (format >= 2) {
            pOut->m_28 = p->m_28;
            pOut->m_2c = p->m_2c;
        }
        if (format == 3)
            _mm_storeu_ps(pOut->m_30, _mm_loadu_ps(p->m_30));
    }
    *ppCursor += stride;
    return true;
}

// Fade ranges of a description from an extra record.  INFERRED helper.
static inline void Unk_SetLightFade(Unk_LightFade* pFade, const Unk_BgLightExtra& extra)
{
    _mm_storeu_ps(&pFade->m_r[0].m_start, _mm_loadu_ps(extra.m_0c));
    _mm_storeu_ps(&pFade->m_r[2].m_start, _mm_loadu_ps(extra.m_30));
}

// (p[0], p[1], p[2], w).  INFERRED helpers.
static inline __m128 Unk_Vec3W(const float* p, float w)
{
    return _mm_setr_ps(p[0], p[1], p[2], w);
}
static inline __m128 Unk_LightPoint(__m128 rot, __m128 trans, const float* p)
{
    const __m128 v = _mm_add_ps(UnkQ_Rotate(rot, Unk_Vec3W(p, 1.0f)), trans);
    return _mm_blend_ps(v, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8);
}
static inline __m128 Unk_LightVector(__m128 rot, __m128 v)
{
    return _mm_blend_ps(UnkQ_Rotate(rot, v), v, 8);
}
// World z when the direction is nearly vertical, else world y (both before the rotation).
static inline __m128 Unk_LightDefaultUp(const float* pDir)
{
    return __builtin_fabsf(pDir[1]) > 0.99f ? _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f)
                                            : _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
}
// Colour tint and intensity scale of the view, or 1 for records with flag 0x200.
static inline __m128 Unk_LightTint(const U8* pBlock, U32 flags, float* pScale)
{
    if (flags & 0x200) {
        *pScale = 1.0f;
        return _mm_set1_ps(1.0f);
    }
    const float* pTint = (const float*)(pBlock + 0x10b0);
    *pScale = pTint[0];
    return Unk_Vec3W(pTint + 1, 1.0f);
}
// Shadow mode of cone and textured lights: record flag 0x8, unless the view block's +0x420 is set.
static inline U32 Unk_LightShadowMode(const U8* pBlock, U32 flags)
{
    return (flags & 8) != 0 && *(const U32*)(pBlock + 0x420) == 0 ? 1 : 0;
}

// @func 0x00c1f220
// Registers the enabled records (flag 0x10) of one slot: the point lights (table +0x30), the cone
// lights (+0x40), the textured lights (+0x50, as cone lights or as lights of type 1) and the box
// lights (+0x38).  The +0x48 records are only skipped in the extra data.  Positions and directions
// go through the locator of the background: the game one, or the render one inside a job with the
// sign bit of its data +0x38 set.  Callers: sub_0c1f080.
//
// In all descriptions the flag bits above the ones set here (point 24-31, cone 28-31, type 1 20-31,
// box 19-31) keep uninitialised stack contents in the image; they are 0 here.
void sub_0c1f220(Unk_RuntimeLightList* pList, const Unk_RenderViewCtx* pView, const Unk_LightSetSlot* pSlot, U8 flag)
{
    const Unk_LightTableFull* pTable = pSlot->m_table;
    if (pTable == NULL)
        return;
    const Unk_Background* pBg = pSlot->m_bg;
    if (pBg != NULL && !sub_0a9b870(pBg, pView->m_00))
        return;

    const U32 numPoint = pTable->m_10;
    const U32 firstCone = numPoint + pTable->m_14;       // indices into the extra records
    const U32 firstDir = firstCone + pTable->m_18;
    const U32 firstTex = firstDir + pTable->m_1c;

    const U8* pExtra = NULL;
    U32 format = 0;
    U32 stride = 0;
    const U8* pExtraBlock = *(const U8* const*)((const U8*)pTable + 0x58);
    if (pExtraBlock != NULL) {
        format = *(const U32*)pExtraBlock;
        switch (format) {
        case 0: stride = 0x20; pExtra = pExtraBlock + 0x20; break;
        case 1: stride = 0x30; pExtra = pExtraBlock + 0x20; break;
        case 2: stride = 0x30; pExtra = pExtraBlock + 0x20; break;
        case 3: stride = 0x40; pExtra = pExtraBlock + 0x20; break;
        }
    }

    __m128 trans = _mm_setzero_ps();
    __m128 rot = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    if (pBg != NULL) {
        Unk_c6acc0_out info;
        const bool ok = sub_0c6acc0(&info);
        const bool render = ok && info.field_38 < 0;
        trans = UnkR_Load(render ? pBg->m_0b0 : pBg->m_090);
        rot = UnkR_Load(render ? pBg->m_0c0 : pBg->m_0a0);
    }

    const U8* pCursor = pExtra;
    Unk_BgLightExtra extra;

    // Point lights.
    for (U32 i = 0; i < pTable->m_10; ++i) {
        const bool hasExtra = Unk_ReadLightExtra(&extra, &pCursor, format, stride);
        const Unk_BgLightRec* pRec = (const Unk_BgLightRec*)pTable->m_30 + i;
        const U32 flags = pRec->m_30;
        if ((flags & 0x10) == 0)
            continue;
        float scale;
        const __m128 tint = Unk_LightTint((const U8*)pView->m_10, flags, &scale);
        Unk_PointLightDesc desc = Unk_PointLightDesc();
        UnkR_Store(desc.m_00, Unk_LightPoint(rot, trans, pRec->m_0c));
        UnkR_Store(desc.m_10, _mm_mul_ps(tint, Unk_Vec3W(pRec->m_00, 1.0f)));
        desc.m_30 = pRec->m_34;
        desc.m_34 = scale * pRec->m_38;
        desc.m_3c = (flags & 7) | ((flags & 8) << 6) | ((flags & 0x200) << 11) | ((flags & 0x80) << 14) |
                    ((flags & 0x3800) << 5) | ((extra.m_2c & 3) << 22);
        desc.m_40 = extra.m_28;
        desc.m_44 = extra.m_04;
        desc.m_48 = extra.m_08;
        desc.m_4c = pSlot->m_10[0][i];
        desc.m_50 = 1.0f;
        Unk_SetLightFade(&desc.m_54, extra);
        desc.m_8c = hasExtra ? 1.0f : 0.0f;
        desc.m_90 = hasExtra ? extra.m_00 : 0.0f;
        desc.m_94 = extra.m_1c;
        desc.m_98[0] = extra.m_20;
        desc.m_98[1] = extra.m_24;
        sub_0a638b0(pList, pView, &desc, flag);
    }

    // Cone lights.
    if (pExtra != NULL)
        pCursor = pExtra + firstCone * stride;
    for (U32 i = 0; i < pTable->m_18; ++i) {
        const bool hasExtra = Unk_ReadLightExtra(&extra, &pCursor, format, stride);
        const Unk_BgConeLightRec* pRec = (const Unk_BgConeLightRec*)pTable->m_40 + i;
        const U32 flags = pRec->m_30;
        if ((flags & 0x10) == 0)
            continue;
        const U8* pBlock = (const U8*)pView->m_10;
        float scale;
        const __m128 tint = Unk_LightTint(pBlock, flags, &scale);
        Unk_ConeLightDesc desc = Unk_ConeLightDesc();
        UnkR_Store(desc.m_00, Unk_LightPoint(rot, trans, pRec->m_0c));
        UnkR_Store(desc.m_10, _mm_mul_ps(tint, Unk_Vec3W(pRec->m_00, 1.0f)));
        UnkR_Store(desc.m_20, Unk_LightVector(rot, Unk_Vec3W(pRec->m_18, 0.0f)));
        UnkR_Store(desc.m_30, Unk_LightVector(rot, Unk_LightDefaultUp(pRec->m_18)));
        desc.m_40 = pRec->m_34;
        desc.m_44 = scale * pRec->m_38;
        desc.m_4c = pRec->m_3c;
        desc.m_50 = pRec->m_40;
        desc.m_54 = (flags & 7) | (Unk_LightShadowMode(pBlock, flags) << 8) | ((flags & 0x200) << 11) |
                    ((flags & 0x80) << 18) | ((flags & 0x3800) << 5) | ((extra.m_2c & 3) << 26);
        desc.m_58 = extra.m_28;
        desc.m_5c = extra.m_04;
        desc.m_60 = extra.m_08;
        desc.m_64 = pSlot->m_10[2][i];
        desc.m_68 = 1.0f;
        Unk_SetLightFade(&desc.m_6c, extra);
        desc.m_a0 = hasExtra ? 1.0f : 0.0f;
        desc.m_a4 = hasExtra ? 1.0f : 0.0f;
        desc.m_a8 = hasExtra ? extra.m_00 : 0.0f;
        desc.m_ac[0] = extra.m_1c;
        desc.m_ac[1] = extra.m_20;
        desc.m_ac[2] = extra.m_24;
        sub_0a63ff0(pList, pView, &desc, flag);
    }

    // Textured lights.  The texture is looked up once and its pointer replaces the id in the record.
    if (pExtra != NULL)
        pCursor = pExtra + firstTex * stride;
    for (U32 i = 0; i < pTable->m_20; ++i) {
        const bool hasExtra = Unk_ReadLightExtra(&extra, &pCursor, format, stride);
        Unk_BgTexLightRec* pRec = (Unk_BgTexLightRec*)pTable->m_50 + i;
        if ((pRec->m_30 & 0x10) == 0)
            continue;
        const U8* pBlock = (const U8*)pView->m_10;
        const float* pTint = (const float*)(pBlock + 0x10b0);   // flag 0x200 does not matter here [V]
        const __m128 tint = Unk_Vec3W(pTint + 1, 1.0f);
        if (!pRec->m_loaded) {
            pRec->m_pTex = FindTextureById(g_1820740, pRec->m_texId, false);
            pRec->m_loaded = 1;
        }
        const U32 flags = pRec->m_30;

        Unk_ConeLightDesc desc = Unk_ConeLightDesc();
        UnkR_Store(desc.m_00, Unk_LightPoint(rot, trans, pRec->m_0c));
        UnkR_Store(desc.m_10, _mm_mul_ps(tint, Unk_Vec3W(pRec->m_00, 1.0f)));
        UnkR_Store(desc.m_20, Unk_LightVector(rot, Unk_Vec3W(pRec->m_18, 0.0f)));
        desc.m_44 = pRec->m_38 * pTint[0];
        desc.m_5c = extra.m_04 > 0.0f ? extra.m_04 : pRec->m_a0;
        desc.m_60 = extra.m_08 > 0.0f ? extra.m_08 : pRec->m_a4;
        desc.m_64 = pSlot->m_10[4][i];
        desc.m_68 = 1.0f;
        Unk_SetLightFade(&desc.m_6c, extra);
        desc.m_ac[0] = extra.m_1c;
        desc.m_ac[1] = extra.m_20;
        desc.m_ac[2] = extra.m_24;

        const U32* pBlock424 = (const U32*)(pBlock + 0x424);
        if ((hasExtra && extra.m_00 != 0.0f) || *pBlock424 != 0) {
            // As a cone light; without its texture when the view block's +0x424 is set.
            UnkR_Store(desc.m_30, Unk_LightVector(rot, Unk_LightDefaultUp(pRec->m_18)));
            desc.m_40 = pRec->m_34;
            desc.m_4c = __builtin_atanf(0.5f * pRec->m_98);
            desc.m_50 = 0.0f;
            if (*pBlock424 != 0) {
                desc.m_90 = 0;
            } else {
                Unk_LoadedTexture* pTex = pRec->m_pTex;
                desc.m_90 = (U64)pTex;
                if (pTex != NULL && pTex->m_view != NULL)
                    sub_0b43c70(&pTex->m_view);
            }
            desc.m_54 = (flags & 7) | (Unk_LightShadowMode(pBlock, flags) << 8) | ((flags & 0x200) << 11) |
                        ((flags & 0x3800) << 5) | ((extra.m_2c & 3) << 26);
            desc.m_58 = extra.m_28;
            desc.m_a0 = hasExtra ? 1.0f : 0.0f;
            desc.m_a4 = hasExtra ? 1.0f : 0.0f;
            desc.m_a8 = 0.1f;
            const I32 tick = sub_0a74fc0()->m_frame;
            sub_0c1efe0(&tick, &desc.m_b8, &desc.m_bc, pRec->m_50[0], pRec->m_50[1]);
            sub_0a63ff0(pList, pView, &desc, flag);
        } else {
            UnkR_Store(desc.m_30, Unk_LightVector(rot, Unk_Vec3W(pRec->m_8c, 0.0f)));
            desc.m_40 = pRec->m_34 != 0.0f ? pRec->m_34 : pRec->m_a4;
            desc.m_4c = pRec->m_98;
            desc.m_50 = pRec->m_9c;
            Unk_LoadedTexture* pTex = pRec->m_pTex;
            desc.m_90 = (U64)pTex;
            if (pTex != NULL && pTex->m_view != NULL)
                sub_0b43c70(&pTex->m_view);
            const bool mode1 = pRec->m_mode == 1;
            desc.m_54 = (flags & 7) | (Unk_LightShadowMode(pBlock, flags) << 8) | ((U32)mode1 << 16) |
                        ((flags & 0x80) << 10) | ((extra.m_2c & 3) << 18);
            desc.m_58 = 0xffffffff;   // the extra record's m_28 is not used here [V]
            desc.m_a0 = __builtin_fabsf(pRec->m_48) * 57.295780181884766f;
            desc.m_a4 = mode1 ? (hasExtra ? 1.0f : 0.0f) : pRec->m_4c;
            desc.m_a8 = hasExtra ? extra.m_00 : 0.0f;
            const I32 tick = sub_0a74fc0()->m_frame;
            sub_0c1efe0(&tick, &desc.m_b8, &desc.m_bc, pRec->m_50[0], pRec->m_50[1]);
            sub_0a64e10(pList, pView, &desc, flag);
        }
    }

    // Box lights.  Records of a table with a non-zero high byte in the count word are 0x54 bytes
    // long and bring their own up vector (not rotated [V]) and radius.
    if (pExtra != NULL)
        pCursor = pExtra + numPoint * stride;
    for (U32 i = 0; i < pTable->m_14; ++i) {
        Unk_ReadLightExtra(&extra, &pCursor, format, stride);
        const bool extended = pTable->m_14hi != 0;
        const Unk_BgBoxLightRec* pRec = (const Unk_BgBoxLightRec*)(pTable->m_38 + (U64)i * (extended ? 0x54 : 0x44));
        const U32 flags = pRec->m_30;
        if ((flags & 0x10) == 0)
            continue;
        float scale;
        const __m128 tint = Unk_LightTint((const U8*)pView->m_10, flags, &scale);
        // Original bug: m_20, which sub_0a65f10 copies to the light's +0x230, is never set; in the
        // image it holds what the stack held (for example the direction of an earlier light).  It
        // is 0 here, as the unused flag bits are.
        Unk_BoxLightDesc desc = Unk_BoxLightDesc();
        UnkR_Store(desc.m_00, Unk_LightPoint(rot, trans, pRec->m_0c));
        UnkR_Store(desc.m_10, _mm_mul_ps(tint, Unk_Vec3W(pRec->m_00, 1.0f)));
        const __m128 dir = Unk_LightVector(rot, Unk_Vec3W(pRec->m_18, 0.0f));
        UnkR_Store(desc.m_30, dir);
        if (extended) {
            UnkR_Store(desc.m_40, Unk_Vec3W(pRec->m_44, 0.0f));
            desc.m_50 = pRec->m_50;
        } else {
            // A unit vector perpendicular to the direction: (-z, 0, x) or (0, z, -y).
            const __m128 zero = _mm_setzero_ps();
            const __m128 x = UnkV_Splat0(dir), y = UnkV_Splat1(dir), z = UnkV_Splat2(dir);
            __m128 up;
            if (UnkV_AllTrue(_mm_cmplt_ps(UnkV_Abs(y), UnkV_Abs(x))))
                up = _mm_unpackhi_ps(_mm_unpackhi_ps(_mm_sub_ps(zero, z), x), zero);
            else
                up = _mm_unpackhi_ps(_mm_blend_ps(zero, _mm_sub_ps(zero, y), 8), _mm_blend_ps(zero, z, 4));
            up = _mm_mul_ps(up, UnkV_RsqrtNR(UnkV_Dot3(up, up)));
            UnkR_Store(desc.m_40, _mm_blend_ps(up, zero, 8));
            desc.m_50 = pRec->m_34;
        }
        desc.m_54 = scale * pRec->m_38;
        desc.m_5c = pRec->m_3c;
        desc.m_60 = pRec->m_40;
        desc.m_64 = extra.m_04;
        desc.m_68 = extra.m_08;
        desc.m_6c = 1 | ((flags & 0x200) << 7) | ((extra.m_2c & 3) << 17);
        desc.m_70 = extra.m_28;
        desc.m_74 = pSlot->m_10[1][i];
        desc.m_78 = 1.0f;
        desc.m_7c = extra.m_1c;
        desc.m_80[0] = extra.m_20;
        desc.m_80[1] = extra.m_24;
        Unk_SetLightFade(&desc.m_94, extra);
        sub_0a65f10(pList, pView, &desc, flag);
    }
}
