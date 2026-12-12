// tu_1419.cpp
//
// Reconstruction of TU 1419 (0xc169a0..0xc17322, 15 functions, all reconstructed).  Reconstruction
// by render-96.  Module label ndlib/water (db/curated/tu_modules.csv, neighbour interpolation).
//
// Path UNRESOLVED: no path string besides the per-TU helper pair; the TU sits between TU 1418 (rain
// units, no path) and TU 1420 (ndlib/water/water-mgr.cpp).
//
// Content: the water unit (Unk_WaterUnit, unk/ndlib-fx.h, 0x350 bytes), a node of the water manager's
// lists; "Water Units" is the text of the manager's debug print (tu_1461.cpp) [N].  Initialisation,
// world plane and box, and two lists of region references: up to 8 portals and 2 exclusion boxes,
// edited by the script functions add- / remove-water-portal and add- / remove-water-exclusion-box
// [N registration strings of the callers].  Other roles are INFERRED from the arithmetic.
//
// The first two functions are the per-TU ndlib helper pair (src/include/unk/nd-tu-statics.h).
#include <stddef.h>
#include <stdint.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/simd-vec.h"
#include "unk/startup.h"     // g_1524a70
#include "unk/level.h"       // Level, sub_07a0120
#include "unk/region.h"      // Unk_Region
#include "unk/ndlib-fx.h"    // Unk_WaterUnit

// @func 0x00c169a0 sym=_ZL11sub_0c169a0PcmPKcz
// @func 0x00c16a60 sym=_ZL11sub_0c16a60PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c169a0, sub_0c16a60)

static_assert(offsetof(Unk_WaterUnit, m_pLevel) == 0x40, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_e8) == 0xe8, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_180) == 0x180, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_1a4) == 0x1a4, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_208) == 0x208, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_238) == 0x238, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_300) == 0x300, "unit layout");
static_assert(offsetof(Unk_WaterUnit, m_330) == 0x330, "unit layout");
static_assert(sizeof(Unk_WaterUnit) == 0x350, "unit size");

// The four list operations are the same code for both lists in the image (a template or macro [I]).

static inline bool IsRegion(const Unk_WaterUnitRegion& ref, const Unk_Region* pRegion)
{
    return ref.m_pRegion == pRegion && ref.m_pLevel == pRegion->m_pLevel
        && ref.m_levelId == ref.m_pLevel->m_uniqueId;
}

// Adds the region of that name; false when the list is full, the region is unknown or already there.
template <uint32_t N>
static inline bool AddRegion(Unk_WaterUnitRegion (&refs)[N], int32_t& count, StringId32 id)
{
    if ((uint32_t)count >= N)
        return false;
    Unk_Region* pRegion = (Unk_Region*)sub_07a0120(g_1524a70.field_48, id);
    if (pRegion == NULL)
        return false;
    for (uint32_t i = 0; i < (uint32_t)count; ++i) {
        if (IsRegion(refs[i], pRegion))
            return false;
    }
    Unk_WaterUnitRegion* pRef = &refs[count++];
    pRef->m_pRegion = pRegion;
    pRef->m_pLevel = pRegion->m_pLevel;
    pRef->m_levelId = pRegion->m_pLevel->m_uniqueId;
    return true;
}

// Removes every entry of that region; the last entry takes the place of a removed one.
template <uint32_t N>
static inline void RemoveRegion(Unk_WaterUnitRegion (&refs)[N], int32_t& count, StringId32 id)
{
    const Unk_Region* pRegion = (const Unk_Region*)sub_07a0120(g_1524a70.field_48, id);
    if (pRegion == NULL)
        return;
    for (uint32_t i = 0; i < (uint32_t)count;) {
        if (IsRegion(refs[i], pRegion)) {
            refs[i] = refs[count - 1];
            --count;
        } else {
            ++i;
        }
    }
}

// Removes the entries whose level changed its id or has a state of 9 or more.
template <uint32_t N>
static inline void DropStaleRegions(Unk_WaterUnitRegion (&refs)[N], int32_t& count)
{
    for (uint32_t i = 0; i < (uint32_t)count;) {
        const Level* pLevel = refs[i].m_pLevel;
        if (pLevel->m_uniqueId != refs[i].m_levelId || pLevel->m_state >= 9) {
            refs[i] = refs[count - 1];
            --count;
        } else {
            ++i;
        }
    }
}

static inline void ClearFloats(float (&values)[6])
{
    for (int i = 0; i < 6; ++i)
        values[i] = 0.0f;
}

// @func 0x00c16b80
// Initialises a new unit: list links, then the same members as 0xc16c20 (inlined in the image).
void sub_0c16b80(Unk_WaterUnit* pUnit)
{
    pUnit->m_pNext = NULL;
    pUnit->m_pPrev = NULL;
    sub_0c16c20(pUnit);
}

// @func 0x00c16c20
// Resets a unit that is taken from the free list; its list links stay.
void sub_0c16c20(Unk_WaterUnit* pUnit)
{
    pUnit->m_2c = false;
    pUnit->m_2d = false;
    pUnit->m_2e = false;
    pUnit->m_pLevel = NULL;
    pUnit->m_198 = 0;
    pUnit->m_200 = false;
    pUnit->m_208 = 0;
    pUnit->m_10.x = 0.0f;
    pUnit->m_10.y = 0.0f;
    pUnit->m_10.z = 0.0f;
    pUnit->m_1c0 = 0;
    pUnit->m_38 = false;
    pUnit->m_191 = false;
    pUnit->m_1bc = 5;
    pUnit->m_1a0 = 0;
    pUnit->m_22c = false;
    pUnit->m_230 = 0;
    pUnit->m_2f8 = false;
    pUnit->m_2fc = 0;
    ClearFloats(pUnit->m_330);
}

// @func 0x00c16cd0
// World data of the unit at position m_f0 + m_10: the plane m_180 moved there (w = -(n . pos) - w)
// and two points, position + the two vectors of m_50, or m_1a4 / m_1b0 as they are without m_50.
// The points are stored before m_50 is read.  Returns m_38.  The caller (0xc18fc0, water-mgr.cpp)
// uses the points as the corners of a box [I].
bool sub_0c16cd0(const Unk_WaterUnit* pUnit, Unk_Vec4* pPlane, Unk_Vec4* pOutA, Unk_Vec4* pOutB)
{
    const float x = pUnit->m_f0.x + pUnit->m_10.x;
    const float y = pUnit->m_f0.y + pUnit->m_10.y;
    const float z = pUnit->m_f0.z + pUnit->m_10.z;
    const __m128 plane = pUnit->m_180.m;
    const float dot = plane[0] * x + plane[1] * y + plane[2] * z;
    pPlane->m = _mm_blend_ps(plane, _mm_set1_ps(-dot - plane[3]), 8);
    pOutA->m = _mm_setr_ps(pUnit->m_1a4.x, pUnit->m_1a4.y, pUnit->m_1a4.z, 0.0f);
    pOutB->m = _mm_setr_ps(pUnit->m_1b0.x, pUnit->m_1b0.y, pUnit->m_1b0.z, 0.0f);
    const Unk_WaterUnitBox* pBox = pUnit->m_50;
    if (pBox != NULL) {
        const __m128 pos = _mm_setr_ps(x, y, z, 0.0f);
        pOutA->m = _mm_add_ps(pos, _mm_setr_ps(pBox->m_30.x, pBox->m_30.y, pBox->m_30.z, 0.0f));
        pOutB->m = _mm_add_ps(pos, _mm_setr_ps(pBox->m_3c.x, pBox->m_3c.y, pBox->m_3c.z, 0.0f));
    }
    return pUnit->m_38;
}

// @func 0x00c16e00
// Clears the position offset m_f0 and the two float groups and reloads m_e8.
void sub_0c16e00(Unk_WaterUnit* pUnit)
{
    pUnit->m_f0.x = 0.0f;
    pUnit->m_f0.y = 0.0f;
    pUnit->m_f0.z = 0.0f;
    ClearFloats(pUnit->m_118);
    ClearFloats(pUnit->m_330);
    pUnit->m_e8 = pUnit->m_30;
}

// @func 0x00c16e50
// True for an active and visible unit with m_2e set, of kind 1, 2 or 4, when a1 is 0 or 1.  No
// direct callers [V]; the meaning of a1 is UNRESOLVED (the image tests it against 0..2, with 2
// giving false).
bool sub_0c16e50(const Unk_WaterUnit* pUnit, uint32_t a1)
{
    if (!pUnit->m_2e || !pUnit->m_2c || !pUnit->m_2d)
        return false;
    switch (pUnit->m_24) {
    case 1:
    case 2:
    case 4:
        switch (a1) {
        case 0:
        case 1:
            return true;
        case 2:
        default:
            return false;
        }
    default:
        return false;
    }
}

// @func 0x00c16e90
// Adds a portal region ($script::add-water-portal).
bool sub_0c16e90(void* pUnit, StringId32 id)
{
    Unk_WaterUnit* p = (Unk_WaterUnit*)pUnit;
    return AddRegion(p->m_238, p->m_230, id);
}

// @func 0x00c16f50
// Removes a portal region ($script::remove-water-portal).
void sub_0c16f50(void* pUnit, StringId32 id)
{
    Unk_WaterUnit* p = (Unk_WaterUnit*)pUnit;
    RemoveRegion(p->m_238, p->m_230, id);
}

// @func 0x00c17020
// Adds an exclusion box region ($script::add-water-exclusion-box).
bool sub_0c17020(void* pUnit, StringId32 id)
{
    Unk_WaterUnit* p = (Unk_WaterUnit*)pUnit;
    return AddRegion(p->m_300, p->m_2fc, id);
}

// @func 0x00c170e0
// Removes an exclusion box region ($script::remove-water-exclusion-box).
void sub_0c170e0(void* pUnit, StringId32 id)
{
    Unk_WaterUnit* p = (Unk_WaterUnit*)pUnit;
    RemoveRegion(p->m_300, p->m_2fc, id);
}

// @func 0x00c171b0
// Drops stale portal regions.  No direct callers [V].
void sub_0c171b0(Unk_WaterUnit* pUnit)
{
    DropStaleRegions(pUnit->m_238, pUnit->m_230);
}

// @func 0x00c17250
// Portal culling off, no portals.
void sub_0c17250(Unk_WaterUnit* pUnit)
{
    pUnit->m_22c = false;
    pUnit->m_230 = 0;
}

// @func 0x00c17270
// Drops stale exclusion box regions.  No direct callers [V].
void sub_0c17270(Unk_WaterUnit* pUnit)
{
    DropStaleRegions(pUnit->m_300, pUnit->m_2fc);
}

// @func 0x00c17310
// Exclusion boxes off, none in the list.
void sub_0c17310(Unk_WaterUnit* pUnit)
{
    pUnit->m_2f8 = false;
    pUnit->m_2fc = 0;
}
