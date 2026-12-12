// vision-shared.cpp
//
// TU 221 (0x1be920..0x1bf1fa, 3 functions; 2 reconstructed).  Reconstruction by o55-weap-1.
// Original path (assert file string of VisionSphereCheck, unique-cpp-path-string):
//   c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/component/vision-shared.cpp
//
// Sphere tests shared by the NPC vision code: VisionSphereCheck [N assert function name] tests up
// to four spheres of each vision unit against the unit's capsule (sub_01bed50, inlined there) and
// its two cones (sub_01be920) and writes a pair of bit masks per unit.  Layouts in unk/ai-vision.h.
//
// Not reconstructed (claim released, UNRESOLVED): 0x1be920 (1058 bytes), the cone test.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"   // UnkV_HSum3, UnkV_Dot3, UnkV_SafeSqrt, UnkV_AllTrue
#include "unk/ai-vision.h"

#define VISION_SHARED_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/component/vision-shared.cpp"

// @func 0x001bed50
// Capsule test: the sphere's centre projects onto [0, m_length] along pDir from m_start, and its
// distance to the closest point of the segment is below the sphere radius plus m_radius.
bool sub_01bed50(const Unk_VisionSeg* pSeg, const Unk_Vec4* pDir, const Unk_Vec4* pSphere)
{
    const __m128 c = pSphere->m;
    const __m128 s = pSeg->m_start.m;
    const __m128 d = pDir->m;
    const __m128 t = UnkV_HSum3(_mm_mul_ps(_mm_sub_ps(c, s), d));
    if (0.0f > _mm_cvtss_f32(t))
        return false;
    const __m128 len = _mm_set1_ps(pSeg->m_length);
    const __m128 tv = UnkV_Splat0(t);
    if (UnkV_AllTrue(_mm_cmplt_ps(len, tv)))
        return false;
    const __m128 k = _mm_max_ps(_mm_min_ps(tv, len), _mm_setzero_ps());
    const __m128 p = _mm_sub_ps(_mm_add_ps(s, _mm_mul_ps(k, d)), c);
    const __m128 dist = UnkV_SafeSqrt(UnkV_Dot3(p, p));
    const __m128 r = _mm_add_ps(UnkV_Splat3(c), _mm_set1_ps(pSeg->m_radius));
    return UnkV_AllTrue(_mm_cmplt_ps(dist, r));
}

// @func 0x001bee40
// VisionSphereCheck [N]: for each unit (asserted valid), clear its result pair and test its first
// min(m_count, 4) spheres: capsule or cone A sets the sphere's bit in both masks, else cone B sets
// it in m_bitsB.  The cone scale is 1, field_30 with flag 1, times field_34 with flag 2.
void VisionSphereCheck(const Unk_VisionUnits* pUnits, Unk_VisionResult* pOut, bool flag)
{
    const U32 n = pUnits->m_count;
    for (U32 k = 0; k < n; k++) {
        const Unk_VisionUnit* pUnit = &pUnits->m_units[k];
        if (!(pUnit->m_magic == 0xbeefbeef && pUnit->m_count < 5))
            RECON_ASSERT_FAIL("unitHeader.Valid()", VISION_SHARED_FILE, "VisionSphereCheck", "", 0xa4);
        U32 count = pUnit->m_count;
        if (count >= 4)
            count = 4;
        pOut->m_units[k].m_bitsA = 0;
        pOut->m_units[k].m_bitsB = 0;
        for (U64 i = 0; i < count; i++) {
            Unk_Vec4 sphere = pUnit->m_spheres[i];
            float scale = 1.0f;
            const U32 flags = pUnit->m_flags[i];
            if (flags & 1)
                scale = pUnit->field_30;
            if (flags & 2)
                scale *= pUnit->field_34;
            if (sub_01bed50(&pUnit->m_seg, &pUnit->m_dir, &sphere)
                || sub_01be920(pUnit, &sphere, &pUnit->m_coneA, flag, scale)) {
                pOut->m_units[k].m_bitsA |= (U32)(1ull << i);
                pOut->m_units[k].m_bitsB |= (U32)(1ull << i);
            } else if (sub_01be920(pUnit, &sphere, &pUnit->m_coneB, flag, scale)) {
                pOut->m_units[k].m_bitsB |= (U32)(1ull << i);
            }
        }
    }
}
