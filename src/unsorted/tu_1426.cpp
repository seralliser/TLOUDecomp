// TU 1426 (0xc1b210..0xc1ba61, 6 functions; all here).  No source-path string: the TU holds the
// per-TU helper pair and members of the rain simulation object (Unk_RainSim, unk/ndlib-water.h),
// whose only caller is the rain job body sub_0c1af10 (TU 1424).  It follows the rain TUs 1424 and
// 1425, so it is an ndlib water-area TU of unknown name.  Reconstruction by o55-ndanim-16.
//
// sub_0c1b3f0 by render-105: it lists the rain cells around the camera that are visible.  The cells
// form a cube of (2n+1)^3 around the cell that holds the camera, n = 'Num cells', one cell every
// 'Spacing' units (names in quotes: [N] debug labels of Unk_RainParams, simulation object +0x80).
#include <stddef.h>
#include <stdint.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/render.h"      // Unk_Vec4f, UnkR_Store, sub_0c53cb0
#include "unk/ndlib-fx.h"    // Unk_RainParams, Unk_RainBuffer, Unk_RainJob
#include "unk/ndlib-water.h"

// @func 0x00c1b210 sym=_ZL11sub_0c1b210PcmPKcz
// @func 0x00c1b2d0 sym=_ZL11sub_0c1b2d0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1b210, sub_0c1b2d0)

// Record written for each visible cell [V 0xc1b98f..0xc1b9f5]; +0x38 is not written.
struct Unk_T1426RainCell
{
    Unk_Vec4f m_00;      // +0x00 cell indices -n..n as floats, w 0
    Unk_Vec4f m_10;      // +0x10 position, w 1
    Unk_Vec4f m_20;      // +0x20 position one time step earlier, w 1
    uint32_t  m_30;      // +0x30 hash of the cell, 0..765230
    uint32_t  m_34;      // +0x34 second hash, plus the number of vertical wraps
    uint8_t   pad_38[8];
};
static_assert(sizeof(Unk_T1426RainCell) == 0x40, "Unk_T1426RainCell");

static inline __m128 T1426_Splat(float f) { return _mm_set1_ps(f); }

// 1 / f: estimate and one Newton step, r + r * -(f * r - 1).
static inline float T1426_Recip(float f)
{
    const __m128 v = T1426_Splat(f);
    const __m128 r = _mm_rcp_ps(v);
    const __m128 e = _mm_sub_ps(_mm_setzero_ps(), _mm_add_ps(_mm_mul_ps(v, r), T1426_Splat(-1.0f)));
    return _mm_cvtss_f32(_mm_add_ps(r, _mm_mul_ps(r, e)));
}

// Square root from the reciprocal estimate and one Newton step; 0 below FLT_MIN.
static inline float T1426_Sqrt(float f)
{
    const __m128 v = T1426_Splat(f);
    const __m128 r = _mm_rsqrt_ps(v);
    const __m128 h = _mm_mul_ps(r, T1426_Splat(0.5f));
    const __m128 e = _mm_sub_ps(_mm_setzero_ps(),
                                _mm_add_ps(_mm_mul_ps(_mm_mul_ps(r, r), v), T1426_Splat(-1.0f)));
    const __m128 s = _mm_mul_ps(v, _mm_add_ps(r, _mm_mul_ps(h, e)));
    return _mm_cvtss_f32(_mm_and_ps(s, _mm_cmple_ps(T1426_Splat(1.17549435e-38f), v)));
}

static inline float T1426_Dot3(__m128 a, __m128 b)
{
    const __m128 m = _mm_mul_ps(a, b);
    return m[2] + (m[0] + m[1]);
}

static inline float T1426_Dot4(__m128 a, __m128 b)
{
    const __m128 m = _mm_mul_ps(a, b);
    return (m[0] + m[1]) + (m[2] + m[3]);
}

// minps order: b when the operands are unordered.
static inline float T1426_Min(float a, float b) { return a < b ? a : b; }

// @func 0x00c1b3f0
// Fills the current half of the job's buffer with the visible cells and stores their number.
//  * The drift direction * time wraps in the cube: position = wrapped offset + the corner of the
//    camera's cell.
//  * A cell is kept when it is at least 'Min dist' from the camera and inside the six planes
//    Unk_RainParams::m_1f0[0..5], enlarged by spacing * 'Cell size'.
// Original behaviour kept: the count is compared with the capacity after a record is written, so a
// capacity of 0 still writes one; with no visible cell the old count stays.
void sub_0c1b3f0(Unk_RainSim* pSim)
{
    const Unk_RainJob* p = (const Unk_RainJob*)pSim;   // the same object, TU 1424 fields
    const Unk_RainParams* pParams = (const Unk_RainParams*)((const uint8_t*)p + 0x80);
    const int32_t n = (int32_t)pParams->m_024;
    // UNRESOLVED: three floats at params +0x7c (Unk_RainParams::pad_078), an offset subtracted from
    // the camera position; TU 1418, which fills the parameters, does not write them.
    const float* pOffset = (const float*)&pParams->pad_078[4];
    const __m128 camera = _mm_setr_ps(pParams->m_430[0], pParams->m_430[1], pParams->m_430[2], 1.0f);
    const __m128 offset = _mm_setr_ps(pOffset[0], pOffset[1], pOffset[2], 0.0f);
    const float  deltaTime = pParams->m_014;
    const float  spacing = pParams->m_030;
    const float  radius = spacing * pParams->m_034;

    // Neither result is used (as in the image).
    float scale, bias;
    sub_0c53cb0(&scale, &bias, pParams->m_068, pParams->m_068 * 0.75f);

    const int32_t size = n + n + 1;
    const int32_t size2 = size * size;
    const int32_t total = size2 * size;
    if (total <= 0)
        return;

    const Unk_RainBuffer* pBuffer = &p->m_b88;
    const int32_t capacity = (int32_t)(pBuffer->m_18[0] / sizeof(Unk_T1426RainCell));
    Unk_T1426RainCell* pOut = (Unk_T1426RainCell*)(pBuffer->m_30 ? pBuffer->m_10 : pBuffer->m_08);

    const __m128 center = _mm_sub_ps(camera, offset);
    const float  inv = T1426_Recip(spacing);
    const float  baseX = spacing * __builtin_floorf(center[0] * inv);
    const float  baseY = spacing * __builtin_floorf(center[1] * inv);
    const float  baseZ = spacing * __builtin_floorf(center[2] * inv);
    const __m128 base = _mm_setr_ps(baseX, baseY, baseZ, 1.0f);

    const float  fn = (float)n;
    const float  width = spacing * (fn + fn + 1.0f);
    const float  half = spacing * fn;
    const float  time = pParams->m_00c;
    const float  driftX = pParams->m_03c[0] * time;
    const float  driftY = pParams->m_03c[1] * time;
    const float  driftZ = pParams->m_03c[2] * time;
    // Original behaviour: the step back in time is also multiplied by the spacing, unlike the drift.
    const __m128 step = _mm_mul_ps(T1426_Splat(deltaTime * spacing),
                                   _mm_setr_ps(pParams->m_03c[0], pParams->m_03c[1], pParams->m_03c[2], 0.0f));
    const float  minDist = pParams->m_028;

    int32_t count = 0;
    for (int32_t i = 0; i < total; ++i) {
        const int32_t ix = i % size - n;
        const int32_t iy = i / size % size - n;
        const int32_t iz = i / size2 % size - n;
        const float   fx = (float)ix, fy = (float)iy, fz = (float)iz;

        float x = spacing * (fn + fx) + driftX;
        float y = spacing * (fn + fy) + driftY;
        float z = spacing * (fn + fz) + driftZ;
        const float wrapsY = y / width;
        x = x - width * __builtin_floorf(x / width) - half;
        y = y - width * __builtin_floorf(wrapsY) - half;
        z = z - width * __builtin_floorf(z / width) - half;
        const __m128 local = _mm_setr_ps(x, y, z, 0.0f);
        const __m128 pos = _mm_add_ps(local, base);

        const __m128 d = _mm_sub_ps(pos, center);
        const float  dist = T1426_Sqrt(T1426_Dot3(d, d));

        // The hash uses the cell's place in the world without the drift.
        const float    sum = __builtin_fabsf(spacing * fx + baseX) * 173.0f
                           + __builtin_fabsf(spacing * fy + baseY) * 827.0f
                           + __builtin_fabsf(spacing * fz + baseZ) * 351.0f;
        const uint32_t hash = (uint32_t)(int64_t)sum * 74129u % 765231u;

        if (!(dist >= minDist))
            continue;

        const __m128 world = _mm_add_ps(pos, offset);
        float        dp[6];
        for (int k = 0; k < 6; ++k)
            dp[k] = radius + T1426_Dot4(world, UnkR_Load(pParams->m_1f0[k]));
        const float nearest = T1426_Min(T1426_Min(T1426_Min(dp[0], dp[1]), T1426_Min(dp[2], dp[3])),
                                        T1426_Min(dp[4], dp[5]));
        if (__builtin_signbitf(nearest))   // sign bit, not < 0 [V vmovmskps 0xc1b95b]
            continue;

        ++count;
        UnkR_Store(pOut->m_10, pos);
        UnkR_Store(pOut->m_20, _mm_add_ps(_mm_sub_ps(local, step), base));
        UnkR_Store(pOut->m_00, _mm_setr_ps(fx, fy, fz, 0.0f));
        pOut->m_30 = hash;
        pOut->m_34 = hash * 23241u % 765231u + (uint32_t)(int64_t)__builtin_fabsf(wrapsY);
        if (count >= capacity)
            break;
        ++pOut;
    }
    if (count > 0)
        pSim->m_018 = (uint32_t)count;
}

// @func 0x00c1ba40
// No caller in the image.  INFERRED: a member of Unk_RainSim (the TU's other code writes the same
// offset of that object [V 0xc1ba20]).
void sub_0c1ba40(Unk_RainSim* pSim, uint32_t value)
{
    pSim->m_018 = value;
}

// @func 0x00c1ba50
// Empty in this build; no caller in the image, so its arguments are UNRESOLVED.
void sub_0c1ba50()
{
}

// @func 0x00c1ba60
// Empty in this build; called by sub_0c1af10 with the simulation object [V 0xc1af55].
void sub_0c1ba60(Unk_RainSim* pSim)
{
    (void)pSim;
}
