// blood-mask-util.cpp
//
// TU 50 (0x43480..0x43db1, 5 functions).  Reconstruction by o55-weap-1.
// Original path (assert file string of SpawnSingleBloodMaskEffect and the particle spawns,
// unique-cpp-path-string):
//   c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/blood-mask-util.cpp
//
// Helpers that read blood-effect script data (sub_0bc4d50 lookups of type 0x4307d69e) for a game
// object and spawn particle effects from it:
//   sub_0043480                value for a key in the map the object names (vf_4e8).
//   SpawnSingleBloodMaskEffect spawns one effect and ties it to the object's blood-mask slot in the
//                              fx manager g_172e520 (allocated on first use, stored through vf_4d8).
//   sub_0043600                spawns every effect of the group sub_0043820 picks, each rotated
//                              about z by its angle and bound to the object's frame.
//   sub_0043820                first group with a record whose mesh the object's draw control has,
//                              else the first group with a record for mesh 0xf19e22dc.
//   sub_0043940                copies up to `max` decal records for a key (same mesh test, the same
//                              0xf19e22dc fallback when nothing matched).
// The script layouts are declared in unk/game-effect.h.  Names other than
// SpawnSingleBloodMaskEffect (assert function name) are placeholders; roles [I].
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

#include "unk/assert.h"
#include "unk/process.h"
#include "unk/startup.h"         // g_156a488 (field_33e0), g_1524a70 (field_10)
#include "unk/simd-vec.h"        // UnkV_Dot4, UnkV_RsqrtNR
#include "unk/bound-frame.h"     // BoundFrame
#include "unk/game-object.h"     // NdGameObject, sub_07e0050, sub_08cffe0, g_16970f0
#include "unk/script.h"          // sub_0bc4d50
#include "unk/render.h"          // sub_0acf660
#include "unk/ndlib-fx.h"        // g_172e520, sub_0a35f40, sub_0a361a0
#include "unk/particle-ngen.h"   // sub_08ced70
#include "unk/game-effect.h"

#define BLOOD_MASK_UTIL_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/blood-mask-util.cpp"

// Type id of the script lookups [V].  UNRESOLVED: the SID's text.
#define BLOOD_MASK_SYM_TYPE 0x4307d69eu
// Mesh id of the fallback records [V 0x43910, 0x43c5c].  UNRESOLVED: the SID's text.
#define BLOOD_MASK_ANY_MESH 0xf19e22dcu

// @func 0x00043480
// Value for `key` in the map named by the object's vf_4e8; 0 when absent.  The lookup result is
// not checked for NULL [V].
U32 sub_0043480(NdGameObject* pObj, U32 key)
{
    const Unk_BloodMaskMap* pMap =
        (const Unk_BloodMaskMap*)sub_0bc4d50(pObj->vf_4e8(), BLOOD_MASK_SYM_TYPE, NULL);
    for (U32 i = 0; i < pMap->m_count; i++) {
        if (pMap->m_pItems[i].m_key == key)
            return pMap->m_pItems[i].m_value;
    }
    return 0;
}

// @func 0x000434d0
// Spawns `effect` at pFrame and sets its blood-mask index (sub_08ced70 with the fx slot - 0x65).
// The result of vf_4e0 is unused [V].
void SpawnSingleBloodMaskEffect(NdGameObject* pObj, StringId32 effect, const BoundFrame* pFrame)
{
    if (g_156a488->field_33e0 == 0)
        return;
    pObj->vf_4e0();
    RECON_ASSERT(effect != 0, "singleBloodMaskEffectNameId != INVALID_STRING_ID", BLOOD_MASK_UTIL_FILE,
                 "SpawnSingleBloodMaskEffect", 0x34);

    I32 id = (I32)pObj->vf_4d0();
    if (id == -1) {
        id = sub_0a35f40(g_172e520, -1);
        pObj->vf_4d8((U32)id);
    }
    const I32 slot = sub_0a361a0(g_172e520, id);
    if (slot == -1)
        return;

    Unk_ParticleRef ref = sub_08cffe0(g_16970f0, pFrame, effect, NULL, 0, BLOOD_MASK_UTIL_FILE, 0x40);
    if (ref.m_p && ref.m_gen && *(U32**)ref.m_p && **(U32**)ref.m_p == ref.m_gen)
        sub_08ced70(g_16970f0, &ref, (uint8_t)(slot - 0x65));
}

// @func 0x00043600
// Spawns the effects of the group sub_0043820 selects for `setId`.
// UNRESOLVED: the original zeroes esi as a third argument of both _FSin calls; compat/math.h
// declares _FSin with two parameters.
void sub_0043600(NdGameObject* pObj, StringId32 setId)
{
    if (g_156a488->field_33e0 == 0)
        return;
    const Unk_BloodMaskEffectGroup* pGroup = sub_0043820(pObj, setId);
    if (pGroup == NULL || pGroup->m_count == 0)
        return;

    for (U32 i = 0; i < pGroup->m_count; i++) {
        const Unk_BloodMaskEffect* pRec = &pGroup->m_pItems[i];
        if (pRec->m_gated && !g_1524a70.field_10[0x32])
            continue;

        const float angle = 0.017453292f * pRec->m_angle;   // degrees to radians
        Unk_Vec4 rot;
        rot.m = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
        if (angle != 0.0f) {
            const float half = angle * 0.5f;
            const __m128 axis = _mm_mul_ps(_mm_set1_ps(_FSin(half, 0)), _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f));
            const __m128 q = _mm_blend_ps(_mm_set1_ps(_FSin(half, 1)), axis, 7);
            rot.m = _mm_mul_ps(q, UnkV_RsqrtNR(UnkV_Dot4(q, q)));
        }

        Unk_Vec4 pos = *pRec->m_pPos;
        BoundFrame frame(pos, rot, pObj->m_boundFrame);
        if (pRec->m_mask)
            SpawnSingleBloodMaskEffect(pObj, pRec->m_effect, &frame);
        else
            sub_08cffe0(g_16970f0, &frame, pRec->m_effect, NULL, 0, BLOOD_MASK_UTIL_FILE, 0x67);
    }
}

// @func 0x00043820
// First group of the set `setId` with a record whose mesh the object's draw control has; else the
// first group with a BLOOD_MASK_ANY_MESH record; else NULL (also without a draw control).
const Unk_BloodMaskEffectGroup* sub_0043820(NdGameObject* pObj, StringId32 setId)
{
    void* pDrawControl = sub_07e0050(pObj);
    if (pDrawControl == NULL)
        return NULL;
    const Unk_BloodMaskEffectSym* pSym =
        (const Unk_BloodMaskEffectSym*)sub_0bc4d50(setId, BLOOD_MASK_SYM_TYPE, NULL);
    if (pSym == NULL)
        return NULL;
    const Unk_BloodMaskEffectSet* pSet = pSym->m_pSet;
    if (pSet == NULL || pSet->m_count == 0)
        return NULL;

    for (U32 i = 0; i < pSym->m_pSet->m_count; i++) {
        const Unk_BloodMaskEffectGroup* pGroup = &pSym->m_pSet->m_pGroups[i];
        for (U32 j = 0; j < pGroup->m_count; j++) {
            if (sub_0acf660(pDrawControl, pGroup->m_pItems[j].m_meshId) != NULL)
                return pGroup;
        }
    }

    pSet = pSym->m_pSet;
    for (U32 i = 0; i < pSet->m_count; i++) {
        const Unk_BloodMaskEffectGroup* pGroup = &pSet->m_pGroups[i];
        for (U32 j = 0; j < pGroup->m_count; j++) {
            if (pGroup->m_pItems[j].m_meshId == BLOOD_MASK_ANY_MESH)
                return pGroup;
        }
    }
    return NULL;
}

static inline void Unk_CopyDecal(Unk_BloodMaskDecalOut* pOut, const Unk_BloodMaskDecal* pRec)
{
    pOut->field_00 = pRec->field_04;
    pOut->m_vec = *pRec->m_pVec;
    pOut->field_20 = pRec->field_18;
    pOut->field_24 = pRec->field_1c;
    pOut->field_25 = pRec->field_1d;
    pOut->field_26 = pRec->field_1e;
}

// @func 0x00043940
// Clears pOut[0..max) and copies up to `max` decal records of the set mapped from `key`: records
// whose mesh the draw control has (records with field_1e only when `all`), or, when none matched,
// the BLOOD_MASK_ANY_MESH records (same field_1e rule).  Returns the number copied; 0 without a
// key, draw control, map entry or set.  `unused` is never read [V abi].
I32 sub_0043940(NdGameObject* pObj, U32 key, U32 unused, bool all, Unk_BloodMaskDecalOut* pOut, I32 max)
{
    (void)unused;
    void* pDrawControl = sub_07e0050(pObj);
    I32 count = 0;
    if (key == 0 || pDrawControl == NULL)
        return 0;

    const Unk_BloodMaskMap* pMap =
        (const Unk_BloodMaskMap*)sub_0bc4d50(pObj->vf_4e8(), BLOOD_MASK_SYM_TYPE, NULL);
    U32 i;
    for (i = 0; i < pMap->m_count; i++) {
        if (pMap->m_pItems[i].m_key == key)
            break;
    }
    if (i == pMap->m_count)
        return 0;
    const U32 setId = pMap->m_pItems[i].m_value;
    if (setId == 0)
        return 0;

    memset(pOut, 0, (size_t)max * sizeof(Unk_BloodMaskDecalOut));
    const Unk_BloodMaskDecalSet* pSet =
        (const Unk_BloodMaskDecalSet*)sub_0bc4d50(setId, BLOOD_MASK_SYM_TYPE, NULL);
    if (pSet == NULL)
        return 0;

    for (U32 g = 0; g < pSet->m_count; g++) {
        const Unk_BloodMaskDecalGroup* pGroup = &pSet->m_pGroups[g];
        for (U32 j = 0; j < pGroup->m_count; j++) {
            const Unk_BloodMaskDecal* pRec = &pGroup->m_pItems[j];
            const bool skip = !all && pRec->field_1e;
            if (sub_0acf660(pDrawControl, pRec->m_meshId) != NULL && !skip) {
                Unk_CopyDecal(&pOut[count++], pRec);
                if (count >= max)
                    break;
            }
        }
        if (count >= max)
            break;
    }

    if (count > 0 || count >= max)
        return count;
    for (U32 g = 0; g < pSet->m_count; g++) {
        const Unk_BloodMaskDecalGroup* pGroup = &pSet->m_pGroups[g];
        for (U32 j = 0; j < pGroup->m_count; j++) {
            const Unk_BloodMaskDecal* pRec = &pGroup->m_pItems[j];
            if (pRec->m_meshId == BLOOD_MASK_ANY_MESH && (all || !pRec->field_1e)) {
                Unk_CopyDecal(&pOut[count++], pRec);
                if (count >= max)
                    break;
            }
        }
        if (count >= max)
            break;
    }
    return count;
}
