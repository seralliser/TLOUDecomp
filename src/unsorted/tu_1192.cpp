// Reconstruction of TU 1192 (0xa61da0..0xa627fe, 18 functions, all reconstructed).
//
// Path UNRESOLVED: no source-path string.  It sits between ndlib/lights/god-ray-emitter.cpp
// (TU 1191) and ndlib/lights/runtime-lights.cpp (TU 1193); db/curated/tu_modules.csv gives
// ndlib/lights (neighbour interpolation, medium).
//
// What it is: the light function manager (g_1757da0).  ProcessDynLight (sub_0a5e9a0) asks for a
// request per frame, with the light's base values and twelve records {function, flags, eight
// half-float parameters}; a job started after the camera is final evaluates them (constant, sine,
// cosine, noise, pulse) and writes the animated values to the light.
//
// Name with image evidence: LightFuncManagerEvaluateLightFuncs (job name record 0x1757dc0).
// Everything else is sub_/m_/INFERRED.
//
// Reconstructed by render-93.
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#include "unk/nd-tu-statics.h"
#include "unk/startup.h"          // g_1524a70, sub_0c6b090, sub_0c6ad30, sub_0c812c0
#include "unk/job.h"              // Unk_JobNameRecord, sub_0002570
#include "unk/process.h"          // Unk_1524a70_18
#include "unk/ndlib-fx.h"         // Unk_LightFuncMgr, the light function records

// @func 0x00a61da0 sym=_ZL11sub_0a61da0PcmPKcz
// @func 0x00a61e60 sym=_ZL11sub_0a61e60PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a61da0, sub_0a61e60)

alignas(16) U8 g_1757da0[sizeof(Unk_LightFuncMgr)];   // a Unk_LightFuncMgr (declared as bytes in the header)
Unk_JobNameRecord g_1757dc0;

enum { kUnkMaxLightFuncRequests = 0x100 };   // INFERRED name: 0x18000 / 0x180, limit 0xff in 0xa62037

// Waits for the job of the last frame, when there is one.  INFERRED inline helper (the body of
// sub_0a61f90, repeated in three functions).
static inline void Unk_WaitLightFuncs(Unk_LightFuncMgr* pMgr)
{
    if (pMgr->m_handle != NULL) {
        sub_0c6b090(pMgr->m_handle, 0, 0);
        pMgr->m_handle = NULL;
    }
}

// Constructor-like initialisation, also inlined in the static initialiser sub_0a627d0.
static inline void Unk_InitLightFuncMgr(Unk_LightFuncMgr* pMgr)
{
    __atomic_exchange_n(&pMgr->m_count, 0, __ATOMIC_SEQ_CST);
    pMgr->m_requests = NULL;
    pMgr->m_handle = NULL;
}

// @func 0x00a61f80
// No direct callers [V].
void sub_0a61f80(Unk_LightFuncMgr* pMgr)
{
    Unk_InitLightFuncMgr(pMgr);
}

// @func 0x00a61f90
// No direct callers [V].
void sub_0a61f90(Unk_LightFuncMgr* pMgr)
{
    Unk_WaitLightFuncs(pMgr);
}

// @func 0x00a61fc0
// Caller PreProcessUpdate (0x27e4).
void sub_0a61fc0(Unk_LightFuncMgr* pMgr)
{
    Unk_WaitLightFuncs(pMgr);
    Unk_AllocContext ctx;
    ctx.field_00 = 0xb;
    pMgr->m_requests = (Unk_LightFuncRequest*)sub_0c812c0(
        kUnkMaxLightFuncRequests * sizeof(Unk_LightFuncRequest), &ctx, 0x80);
    __atomic_exchange_n(&pMgr->m_count, 0, __ATOMIC_SEQ_CST);
}

// @func 0x00a62010
// Caller sub_0a5e9a0 (process-light.cpp).  Original behaviour: the limit is tested before the atomic
// increment, so concurrent callers could pass it together.
Unk_LightFuncRequest* sub_0a62010(Unk_LightFuncMgr* pMgr)
{
    Unk_WaitLightFuncs(pMgr);
    if ((U32)pMgr->m_count >= kUnkMaxLightFuncRequests)
        return NULL;
    const I32 index = __sync_fetch_and_add(&pMgr->m_count, 1);
    Unk_LightFuncRequest* pReq = &pMgr->m_requests[index];
    memset((void*)pReq, 0, sizeof(*pReq));
    return pReq;
}

// ---------------------------------------------------------------------------
// The functions of g_1525c10.  pParams: eight floats; flags bit 0 adds the base value.
// ---------------------------------------------------------------------------

// @func 0x00a620d0
// Type 0: the base value.
float sub_0a620d0(const float* pParams, U32 flags, float t, float base)
{
    (void)pParams;
    (void)flags;
    (void)t;
    return base;
}

// @func 0x00a620e0
// Type 1: a constant.
float sub_0a620e0(const float* pParams, U32 flags, float t, float base)
{
    (void)t;
    float v = pParams[0];
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a620f0
// Type 2: sine minus noise.
float sub_0a620f0(const float* pParams, U32 flags, float t, float base)
{
    const float amplitude = pParams[1];
    const float offset = pParams[2];
    const float y = pParams[3];
    const float persistence = pParams[4];
    const U32 octaves = (U32)(I64)pParams[5];
    const float wave = sinf(t * pParams[0]) * amplitude + offset;
    float v = wave - sub_0c72a80(&g_1aa4950, t, y, persistence, octaves);
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a62190
// Type 3: noise; flags bit 1 takes the base value as the offset instead of pParams[3].
float sub_0a62190(const float* pParams, U32 flags, float t, float base)
{
    const float scale = pParams[4];
    const float offset = (flags & 2) ? base : pParams[3];
    float v = (sub_0c72a80(&g_1aa4950, t, pParams[0], pParams[1], (U32)(I64)pParams[2]) + offset) * scale;
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a62200
// Type 4: sine.
float sub_0a62200(const float* pParams, U32 flags, float t, float base)
{
    float v = sinf(t * pParams[0]) * pParams[1] + pParams[2];
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a62250
// Type 5: cosine.
float sub_0a62250(const float* pParams, U32 flags, float t, float base)
{
    float v = cosf(t * pParams[0]) * pParams[1] + pParams[2];
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a622a0
// Type 6: one octave of noise clamped to [0, 1], scaled and offset.
float sub_0a622a0(const float* pParams, U32 flags, float t, float base)
{
    const float offset = pParams[1];
    float n = sub_0c72a80(&g_1aa4950, t * pParams[0], 0.0f, 1.0f, 1);
    n = n > 0.0f ? n : 0.0f;
    n = n < 1.0f ? n : 1.0f;
    float v = n * pParams[2] + offset;
    if (flags & 1)
        v += base;
    return v;
}

// @func 0x00a62310
// Type 7: pulse: pParams[2] for the first pParams[0] seconds of every pParams[0] + pParams[1].
float sub_0a62310(const float* pParams, U32 flags, float t, float base)
{
    const float on = pParams[0];
    float v = (fmodf(t, on + pParams[1]) <= on ? 1.0f : 0.0f) * pParams[2];
    if (flags & 1)
        v += base;
    return v;
}

Unk_LightFunc g_1525c10[8] = {
    sub_0a620d0, sub_0a620e0, sub_0a620f0, sub_0a62190, sub_0a62200, sub_0a62250, sub_0a622a0, sub_0a62310,
};

// One lane of a vector; the whole vector is stored back (vblendps, vmovups) [V 0xa623f5].
template <int Mask>
static inline void Unk_SetLane(Unk_Vec4& v, float f)
{
    v.m = _mm_blend_ps(v.m, _mm_set1_ps(f), Mask);
}

// @func 0x00a62370
// Job entry: every value of every request.  The result pointer is read once per request; the array
// and the count are re-read for each request.  Function 11 is evaluated before 10 [V].
void LightFuncManagerEvaluateLightFuncs(uint64_t arg)
{
    const Unk_LightFuncMgr* pMgr = (const Unk_LightFuncMgr*)arg;
    const float t = (float)g_1524a70.field_18->field_58 / 300.0f;
    for (I64 i = 0; i < pMgr->m_count; ++i) {
        const Unk_LightFuncRequest* pReq = &pMgr->m_requests[i];
        const float* pPos = (const float*)&pReq->m_pos;
        const float* pColor = (const float*)&pReq->m_color;
        Unk_LightFuncResult* pOut = pReq->m_pResult;
        Unk_SetLane<1>(pOut->m_pos, sub_0a62670(&pReq->m_funcs[0], pReq, t, pPos[0]));
        Unk_SetLane<2>(pOut->m_pos, sub_0a62670(&pReq->m_funcs[1], pReq, t, pPos[1]));
        Unk_SetLane<4>(pOut->m_pos, sub_0a62670(&pReq->m_funcs[2], pReq, t, pPos[2]));
        pOut->m_10 = sub_0a62670(&pReq->m_funcs[3], pReq, t, pReq->m_10);
        pOut->m_14 = sub_0a62670(&pReq->m_funcs[4], pReq, t, pReq->m_14);
        Unk_SetLane<1>(pOut->m_color, sub_0a62670(&pReq->m_funcs[5], pReq, t, pColor[0]));
        Unk_SetLane<2>(pOut->m_color, sub_0a62670(&pReq->m_funcs[6], pReq, t, pColor[1]));
        Unk_SetLane<4>(pOut->m_color, sub_0a62670(&pReq->m_funcs[7], pReq, t, pColor[2]));
        Unk_SetLane<8>(pOut->m_color, sub_0a62670(&pReq->m_funcs[8], pReq, t, pColor[3]));
        pOut->m_30 = sub_0a62670(&pReq->m_funcs[9], pReq, t, pReq->m_30);
        pOut->m_38 = sub_0a62670(&pReq->m_funcs[11], pReq, t, pReq->m_38);
        pOut->m_34 = sub_0a62670(&pReq->m_funcs[10], pReq, t, pReq->m_34);
    }
}

// @func 0x00a625e0
// Caller PostRenderCameraFinalized (0x3bee).
void sub_0a625e0(Unk_LightFuncMgr* pMgr)
{
    Unk_WaitLightFuncs(pMgr);
    if (pMgr->m_count != 0) {
        Unk_JobDesc desc = {};
        desc.field_00 = LightFuncManagerEvaluateLightFuncs;
        desc.field_08 = (uint64_t)pMgr;
        sub_0c6ad30(&desc, 1, &pMgr->m_handle, "", 0, "", 3, 0x3f);
    }
}

// IEEE half -> float bits (vectorised over the eight parameters in the image).  Original
// behaviour: half denormals are treated as normal numbers and NaN keeps its mantissa.
static inline U32 Unk_HalfToFloatBits(I16 half)
{
    const I32 h = half;
    const U32 e = (U32)h & 0x7fff;
    U32 bits = e != 0 ? (e << 13) + 0x38000000u : 0u;
    if (e > 0x7bff)
        bits |= 0x7f800000u;
    return bits | (((U32)h << 16) & 0x80000000u);
}

// @func 0x00a62670
// Unpacks the parameters, applies the request's overrides and calls the function.
float sub_0a62670(const Unk_LightFuncRec* pFunc, const Unk_LightFuncRequest* pReq, float t, float base)
{
    const Unk_LightFunc pfn = g_1525c10[pFunc->m_type];
    const I16* pHalves = (const I16*)pFunc->m_data;   // eight half floats, declared as float[4]
    union { U32 u[8]; float f[8]; } params;
    for (I32 i = 0; i < 8; ++i)
        params.u[i] = Unk_HalfToFloatBits(pHalves[i]);

    const U32 flags = pFunc->m_04;
    if (flags & 0xf0000) {
        if (flags & 0x10000)
            params.f[(flags >> 20) & 7] = pReq->m_params[0];
        // UNRESOLVED: the other three overrides take their index from the flags (bits 20-22, 26-28,
        // 29-31); this one always goes to parameter 0 and bits 23-25 are never read [V 0xa62778].
        if (flags & 0x20000)
            params.f[0] = pReq->m_params[1];
        if (flags & 0x40000)
            params.f[(flags >> 26) & 7] = pReq->m_params[2];
        if (flags & 0x80000)
            params.f[flags >> 29] = pReq->m_params[3];
    }
    if (flags & 8)
        t = pReq->m_1c;
    if (flags & 4)
        t += pReq->m_18;
    return pfn(params.f, flags, t, base);
}

// @func 0x00a627d0
// Static initialiser (init-table slot 0x1555310): the manager and the job name record.
void sub_0a627d0()
{
    Unk_InitLightFuncMgr((Unk_LightFuncMgr*)g_1757da0);
    sub_0002570(&g_1757dc0, "LightFuncManagerEvaluateLightFuncs", LightFuncManagerEvaluateLightFuncs);
}
