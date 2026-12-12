// Reconstruction of TU 1469 (0xc62080..0xc62a16, 5 functions) by render-102: 5 of 5.
//
// Path UNRESOLVED: no source-path string (only the two per-TU helper copies have strings).  The TU
// follows ndlib/render/particle/ngen/particle-make-quad.cpp (TU 1468) and is particle code of the
// same family [V]: its entry point sub_0c62260 is called by the block cull of particle-cull.cpp
// (TU 1454, 0xc4a687) for definitions with flag 0x100, next to the trail, ribbon, instance and quad
// builders, and every function takes the CullJob.
//
// Instead of vertices or instances it writes one 0x70-byte block record (CullJob::sub_0c4d3f0) per
// visible particle: position and rotation in a chosen space, colour and size.  What the renderer
// draws from these records is UNRESOLVED (their reader is not identified).
#include <stddef.h>
#include <stdint.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/simd-vec.h"      // Unk_Vec4, Unk_Mat44, UnkV_*, sub_0cd1060
#include "unk/bound-frame.h"   // BoundFrame, Locator, UnkQ_*
#include "unk/particle-ngen.h" // CullJob, particle, definition, emitter and view records

// @func 0x00c62080 sym=_ZL11sub_0c62080PcmPKcz
// @func 0x00c62140 sym=_ZL11sub_0c62140PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c62080, sub_0c62140)

// File-local view of Unk_PartBlockRec with the fields this TU writes in its pad_10.  [V] offsets
// (0xc629b7..0xc629ff), INFERRED roles.
struct Unk_T1469Rec
{
    uint8_t  pad_00[0x10];   // +0x00 filled by CullJob::sub_0c4d3f0
    float    m_pos[4];       // +0x10
    uint8_t  pad_20[0x10];
    float    m_rot[4];       // +0x30 quaternion
    float    m_color[4];     // +0x40
    float    m_scale[3];     // +0x50 x halved
    uint32_t field_5c;       // +0x5c Unk_PartView +0xf0
    float    field_60;       // +0x60 screen-size scale * definition +0x110 / view depth
    uint8_t  pad_64[0xc];
};
static_assert(sizeof(Unk_T1469Rec) == sizeof(Unk_PartBlockRec), "block record size");
static_assert(offsetof(Unk_T1469Rec, field_60) == 0x60, "block record layout");

// Fields inside padding of the shared declarations (same offsets as in particle-cull.cpp).  [V]
template <class T>
static inline T& Tu1469_Ofs(const void* p, size_t offset)
{
    return *(T*)((char*)p + offset);
}

static inline Locator Tu1469_LoadLoc(const void* p, size_t offset)
{
    return Locator(_mm_loadu_ps(&Tu1469_Ofs<float>(p, offset)), _mm_loadu_ps(&Tu1469_Ofs<float>(p, offset + 0x10)));
}

// Three floats into lanes 0..2, lane 3 repeats lane 1 (vinsertps 0x30 at 0xc62839).
static inline __m128 Tu1469_Load3(const float* p)
{
    return _mm_setr_ps(p[0], p[1], p[2], p[1]);
}

// Linear ramp of d over [r[0], r[1]], clamped to [0, 1]; the trailing (1 - t) * 0 is in the image
// (as in particle-make-instance.cpp).
static inline float Tu1469_Ramp(float d, const float* r)
{
    float t = (d - r[0]) / (r[1] - r[0]);
    t = t > 0.0f ? t : 0.0f;
    t = t < 1.0f ? t : 1.0f;
    return t + (1.0f - t) * 0.0f;
}

void sub_0c62630(CullJob* pJob, Unk_Particle* pPart, Unk_PartQuadTemp* pTemp, Unk_T1469Rec* pRec);

// @func 0x00c62480
// Distance cull of one particle, then its block record.  Returns false when the particle is culled
// or no record is left.  No caller in the image: sub_0c62260 holds the same body inline.
bool sub_0c62480(CullJob* pJob, Unk_Particle* pPart)
{
    const __m128 p = _mm_loadu_ps(pPart->m_data);
    __m128 w = _mm_add_ps(_mm_mul_ps(UnkV_Splat2(p), pJob->m_xform[2]),
                          _mm_add_ps(_mm_mul_ps(UnkV_Splat0(p), pJob->m_xform[0]),
                                     _mm_mul_ps(UnkV_Splat1(p), pJob->m_xform[1])));
    w = _mm_add_ps(w, pJob->m_xform[3]);
    const Unk_PartDef* pDef = pJob->m_pDef;
    if (pDef->m_flags & 0x10000) {
        const __m128 d = _mm_sub_ps(_mm_loadu_ps(pJob->View()->m_pos), w);
        const float dist = _mm_cvtss_f32(UnkV_SafeSqrt(UnkV_Dot3(d, d)));
        if (pDef->m_fadeIn[0] >= dist)
            return false;
        if (dist >= pDef->m_fadeOut[1])
            return false;
    }

    Unk_T1469Rec* pRec = (Unk_T1469Rec*)pJob->sub_0c4d3f0();
    if (pRec == NULL)
        return false;

    Unk_PartQuadTemp temp;
    pJob->sub_0c4c810(&temp, pPart);
    const Unk_PartView* pView = pJob->View();
    temp.m_depth = pView->m_mat[3][3] +
                   (w[2] * pView->m_mat[2][3] + (w[0] * pView->m_mat[0][3] + w[1] * pView->m_mat[1][3]));
    sub_0c62630(pJob, pPart, &temp, pRec);
    return true;
}

// @func 0x00c62260
// Builds the records of every live particle of the block and returns their number.
uint32_t sub_0c62260(CullJob* pJob, Unk_PartBlock* pBlock)
{
    pJob->sub_0c4c4d0();
    const uint32_t numSlots = pBlock->field_0e;
    Unk_Particle* pParts = (Unk_Particle*)((char*)pBlock + 0x30);
    uint32_t built = 0;
    for (uint32_t i = 0; i < numSlots;) {
        Unk_Particle* pPart = UnkP_At(pParts, i);
        i += pJob->m_stride;
        if (!(pPart->m_flags05 & 0x40))
            continue;
        built += sub_0c62480(pJob, pPart);
    }
    pJob->WriteOutput();
    return built;
}

// @func 0x00c62630
// Fills the record of one particle.  The orientation matrix (sub_0c4d490) gives position and
// rotation; definition byte +0x4c selects the space they are stored in: 1 the parent space of the
// emitter's frame, 2 the frame itself, anything else unchanged.  Emitter flag 0x800 takes the two
// locators from the emitter (+0x110, +0x130) instead of its BoundFrame (+0x90).  Colour and size
// get the emitter's factors (flag 8; only the x factor is used for the size) and the colour the
// distance fade.
// The second argument (rsi) is not read and neither caller sets it; that it is the particle, as in
// the quad functions of TU 1468, is INFERRED.
void sub_0c62630(CullJob* pJob, Unk_Particle* pPart, Unk_PartQuadTemp* pTemp, Unk_T1469Rec* pRec)
{
    (void)pPart;
    Unk_PartEmitter* pEmitter = pJob->m_pEmitter;
    const uint16_t tint = pEmitter->m_flags & 8;
    const uint64_t fade = pJob->m_pDef->m_flags & 0x10000;
    __m128 color = _mm_loadu_ps(pTemp->m_color);
    __m128 scale = Tu1469_Load3(pTemp->m_scale);

    Unk_Mat44 m;
    sub_0c4d490(&m, pJob, pTemp);
    const __m128 zero = _mm_setzero_ps();
    Unk_Mat44 r;
    r.row[0] = _mm_blend_ps(zero, m.row[0].m, 7);
    r.row[1] = _mm_blend_ps(zero, m.row[1].m, 7);
    r.row[2] = _mm_blend_ps(zero, m.row[2].m, 7);
    r.row[3] = _mm_blend_ps(m.row[3].m, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8);
    Unk_Vec4 q;
    sub_0cd1060(&q, r);

    const uint8_t space = Tu1469_Ofs<uint8_t>(pJob->m_pDef, 0x4c);
    BoundFrame* pFrame = &Tu1469_Ofs<BoundFrame>(pEmitter, 0x90);
    Locator loc(zero, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    if (pEmitter->m_flags & 0x800) {
        if (space == 1)
            loc = Tu1469_LoadLoc(pEmitter, 0x110);
        else if (space == 2)
            loc = Tu1469_LoadLoc(pEmitter, 0x130);
    } else {
        if (space == 1)
            loc = *pFrame->GetParentSpace();
        else if (space == 2)
            loc = pFrame->GetLocatorWs();
    }

    const __m128 pos = UnkQ_InvRotate(loc.m_rot.m, _mm_sub_ps(r.row[3].m, loc.m_pos.m));
    const __m128 rot = UnkQ_Mul(UnkQ_Conj(loc.m_rot.m), q.m);
    if (tint) {
        const float* pColor = (const float*)&pEmitter->m_color;
        scale = _mm_mul_ps(scale, _mm_broadcast_ss(&pEmitter->m_scale[0]));
        color = _mm_mul_ps(color, _mm_setr_ps(pColor[0], pColor[1], pColor[2], 1.0f));
    }
    const Unk_PartDef* pDef = pJob->m_pDef;
    if (fade) {
        const float d = pTemp->m_dist;
        color = _mm_mul_ps(color, _mm_sub_ps(_mm_set1_ps(Tu1469_Ramp(d, pDef->m_fadeIn)),
                                             _mm_set1_ps(Tu1469_Ramp(d, pDef->m_fadeOut))));
    }

    _mm_storeu_ps(pRec->m_pos, pos);
    _mm_storeu_ps(pRec->m_rot, rot);
    _mm_storeu_ps(pRec->m_color, color);
    pRec->m_scale[0] = scale[0] * 0.5f;
    pRec->m_scale[1] = scale[1];
    pRec->m_scale[2] = scale[2];
    const Unk_PartView* pView = pJob->View();
    pRec->field_5c = pView->pad_f0;
    pRec->field_60 = pView->field_f4 * Tu1469_Ofs<float>(pDef, 0x110) / pTemp->m_depth;
}
