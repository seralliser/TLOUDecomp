// Reconstruction of TU 1465 (0xc59530..0xc5b49d, 13 functions): the particle force fields of
// the update job (four particles at a time, SoA vectors).
// Reconstruction by render-60: 12 of 13 functions; render-85: sub_0c59710 (13 of 13).
//
// Path UNRESOLVED.  The TU has no path string (no strings at all outside the helper pair).  It
// sits between ndlib/render/particle/particle-node-state.cpp (TU 1464) and
// ndlib/render/particle/ngen/particle-make-instance.cpp (TU 1466);
// db/curated/tu_modules.csv gives ndlib/render/particle (neighbour interpolation).  The file name
// stays tu_1465.cpp (src/unsorted/AGENTS.md).
//
// What the code does [V]: sub_0c59710 (only caller UpdateJob::sub_0c4e950) gathers four
// particles of a block into SoA position / velocity vectors and, for every field state, calls
// g_14f4310[state->m_type] (types 2..9).  Each of the eight field functions weighs its force
// with sub_0c5b0e0: the shape test (box, sphere or y cylinder in the state's unit space, the
// radius, the invert bit) times an optional distance falloff powf((5 - d) / 5 clamped to
// [0, 1], m_falloff).  Roles of the types (drag, uniform force, steering, attractor, vortex,
// combined, noise, kill) are INFERRED from the arithmetic.  The state is the view
// Unk_PartFieldStateF of unk/particle-ngen.h.
//
// FLOAT CAVEAT: the length and normalisation steps use vrsqrtps with one Newton step
// (unk/simd-vec.h); results are bit-exact only on the original micro-architecture.
//
// sub_0c59710 (render-85, at the end of the file because it reads g_14f4310): the per-block
// driver; pre-pass over the global records, then the fields on four particles at a time.
//
// The first two functions are the per-TU ndlib helper pair (src/include/unk/nd-tu-statics.h).
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/simd-vec.h"
#include "unk/particle-ngen.h"   // UpdateJob, Unk_Particle, Unk_PartFieldStateF, sub_0c3fca0

// @func 0x00c59530 sym=_ZL11sub_0c59530PcmPKcz
// @func 0x00c595f0 sym=_ZL11sub_0c595f0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c59530, sub_0c595f0)

// Field function of g_14f4310: positions, velocities (updated in place), the kill mask (type
// 9), the state, a strength factor (1.0, or a definition float for the global records) and the
// per-lane time step (frames / 300) [V 0xc59c1c..0xc59c75, 0xc59f84, 0xc5a04e].
typedef void (*Unk_PartFieldFn)(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                                const Unk_PartFieldStateF* pState, float strength, __m128 dt);

static inline __m128 T1465_Load(const float* p)
{
    return _mm_loadu_ps(p);
}

// @func 0x00c5a500
// No callers and no table slot found.  The same test as UpdateJob::sub_0c504b0
// (particle-update.cpp) without its age condition: when the particle has the scale / alpha
// field and the definition a non-zero field_140 (flag bit 3) or field_54, and flag bit 6 is
// clear, sets flag bit 1 and the field to 1; otherwise clears flag bit 0.
void sub_0c5a500(UpdateJob* pJob, Unk_Particle* pPart)
{
    const Unk_PartDef* pDef = pJob->m_pDef;
    float* pField = UnkP_Field(pPart, pDef->m_pLayout->m_scale);
    bool set = false;
    if (pField != NULL) {
        if ((pDef->m_flags & 8) && pDef->field_140 != 0.0f)
            set = true;
        else
            set = pDef->field_54 != 0.0f;
    }
    const uint16_t flags = pPart->m_flags;
    if (set && !(flags & 0x40)) {
        pPart->m_flags = flags | 2;
        *pField = 1.0f;
        return;
    }
    pPart->m_flags = flags & 0xfffe;
}

__m128 sub_0c5b0e0(const Unk_PartFieldStateF* pState, bool invertWeight, __m128 x, __m128 y, __m128 z);

// @func 0x00c5a590
// Type 2: removes the velocity component along m_dir (scaled by |m_dir|), or the whole
// velocity when m_dir is zero.  The four products m_dir * d[i] are transposed back to SoA.
void sub_0c5a590(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 dir = T1465_Load(pState->m_dir);
    const __m128 w   = sub_0c5b0e0(pState, false, pPos->m_x, pPos->m_y, pPos->m_z);
    const __m128 vx = pVel->m_x, vy = pVel->m_y, vz = pVel->m_z;
    const __m128 s  = _mm_mul_ps(_mm_set1_ps(strength * pState->m_strength), dt);
    const __m128 n   = UnkV_Dot3(dir, dir);
    const __m128 r   = UnkV_RsqrtNR(n);
    const __m128 len = _mm_and_ps(_mm_mul_ps(n, r), _mm_cmple_ps(_mm_set1_ps(1.17549435e-38f), n));
    __m128 fx, fy, fz;
    if (_mm_cvtss_f32(len) != 0.0f) {
        const __m128 nd = _mm_sub_ps(_mm_setzero_ps(), _mm_mul_ps(dir, r));
        const __m128 d  = _mm_add_ps(_mm_mul_ps(UnkV_Splat2(nd), vz),
                                     _mm_add_ps(_mm_mul_ps(UnkV_Splat0(nd), vx),
                                                _mm_mul_ps(UnkV_Splat1(nd), vy)));
        __m128 r0 = _mm_mul_ps(dir, UnkV_Splat0(d));
        __m128 r1 = _mm_mul_ps(dir, UnkV_Splat1(d));
        __m128 r2 = _mm_mul_ps(dir, UnkV_Splat2(d));
        __m128 r3 = _mm_mul_ps(dir, UnkV_Splat3(d));
        _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
        fx = r0;
        fy = r1;
        fz = r2;
    } else {
        const __m128 sign = _mm_set1_ps(-0.0f);
        fx = _mm_xor_ps(vx, sign);
        fy = _mm_xor_ps(vy, sign);
        fz = _mm_xor_ps(vz, sign);
    }
    const __m128 k = _mm_mul_ps(w, s);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(k, fx), vx);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(k, fy), vy);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(k, fz), vz);
}

// @func 0x00c5a750
// Type 3: uniform acceleration along m_dir.
void sub_0c5a750(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 dir = T1465_Load(pState->m_dir);
    const __m128 w   = sub_0c5b0e0(pState, false, pPos->m_x, pPos->m_y, pPos->m_z);
    const __m128 k   = _mm_mul_ps(w, _mm_mul_ps(_mm_set1_ps(pState->m_strength), dt));
    const __m128 s   = _mm_set1_ps(strength);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(UnkV_Splat0(dir), k)), pVel->m_x);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(UnkV_Splat1(dir), k)), pVel->m_y);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(s, _mm_mul_ps(UnkV_Splat2(dir), k)), pVel->m_z);
}

// @func 0x00c5a800
// Type 4: blends the velocity towards m_strength * direction by the weight.  With field_70 !=
// -1 the direction is the unit vector from m_centre (not masked for zero length) and only
// lanes where dot(m_dir, it) > field_70 are affected; otherwise the direction is m_dir.
void sub_0c5a800(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 px = pPos->m_x, py = pPos->m_y, pz = pPos->m_z;
    const __m128 dir = T1465_Load(pState->m_dir);
    const __m128 w   = sub_0c5b0e0(pState, false, px, py, pz);
    const float  cosLimit = pState->field_70;
    const __m128 str = _mm_set1_ps(pState->m_strength);
    __m128 k = _mm_mul_ps(w, _mm_mul_ps(_mm_set1_ps(strength * pState->field_6c), dt));
    __m128 fx, fy, fz;
    if (cosLimit != -1.0f) {
        const __m128 c  = T1465_Load(pState->m_centre);
        const __m128 dx = _mm_sub_ps(px, UnkV_Splat0(c));
        const __m128 dy = _mm_sub_ps(py, UnkV_Splat1(c));
        const __m128 dz = _mm_sub_ps(pz, UnkV_Splat2(c));
        const __m128 r  = UnkV_RsqrtNR(_mm_add_ps(_mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy)),
                                                  _mm_mul_ps(dz, dz)));
        fx = _mm_mul_ps(dx, r);
        fy = _mm_mul_ps(dy, r);
        fz = _mm_mul_ps(dz, r);
        const __m128 d = _mm_add_ps(_mm_mul_ps(UnkV_Splat2(dir), fz),
                                    _mm_add_ps(_mm_mul_ps(UnkV_Splat1(dir), fy),
                                               _mm_mul_ps(UnkV_Splat0(dir), fx)));
        k = _mm_and_ps(_mm_cmplt_ps(_mm_set1_ps(cosLimit), d), k);
    } else {
        fx = UnkV_Splat0(dir);
        fy = UnkV_Splat1(dir);
        fz = UnkV_Splat2(dir);
    }
    const __m128 keep = _mm_sub_ps(_mm_set1_ps(1.0f), k);
    const __m128 a    = _mm_mul_ps(str, k);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(fx, a), _mm_mul_ps(keep, pVel->m_x));
    pVel->m_y = _mm_add_ps(_mm_mul_ps(fy, a), _mm_mul_ps(keep, pVel->m_y));
    pVel->m_z = _mm_add_ps(_mm_mul_ps(fz, a), _mm_mul_ps(keep, pVel->m_z));
}

// @func 0x00c5a9b0
// Type 5: acceleration away from m_centre (unit direction, not masked for zero length); the
// weight is remapped to field_74 + w * (1 - field_74) where w > 0, and 0 elsewhere.
void sub_0c5a9b0(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 px = pPos->m_x, py = pPos->m_y, pz = pPos->m_z;
    const __m128 w  = sub_0c5b0e0(pState, false, px, py, pz);
    const __m128 c  = T1465_Load(pState->m_centre);
    const __m128 s  = _mm_mul_ps(_mm_set1_ps(strength * pState->m_strength), dt);
    const __m128 dx = _mm_sub_ps(px, UnkV_Splat0(c));
    const __m128 dy = _mm_sub_ps(py, UnkV_Splat1(c));
    const __m128 dz = _mm_sub_ps(pz, UnkV_Splat2(c));
    const __m128 r  = UnkV_RsqrtNR(_mm_add_ps(_mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy)),
                                              _mm_mul_ps(dz, dz)));
    const float  floorW = pState->field_74;
    const __m128 ww = _mm_and_ps(_mm_add_ps(_mm_set1_ps(floorW),
                                            _mm_mul_ps(w, _mm_set1_ps(1.0f - floorW))),
                                 _mm_cmplt_ps(_mm_setzero_ps(), w));
    const __m128 k = _mm_mul_ps(s, ww);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(dx, r), k), pVel->m_x);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(dy, r), k), pVel->m_y);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(_mm_mul_ps(dz, r), k), pVel->m_z);
}

// @func 0x00c5aaf0
// Type 6: acceleration along normalize(m_axis x (p - m_centre)); (0, 0, 1) where the cross
// product is zero.
void sub_0c5aaf0(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 px = pPos->m_x, py = pPos->m_y, pz = pPos->m_z;
    const __m128 axis = T1465_Load(pState->m_axis);
    const __m128 w    = sub_0c5b0e0(pState, false, px, py, pz);
    const __m128 c    = T1465_Load(pState->m_centre);
    const __m128 s    = _mm_mul_ps(_mm_set1_ps(strength * pState->m_strength), dt);
    const __m128 dx = _mm_sub_ps(px, UnkV_Splat0(c));
    const __m128 dy = _mm_sub_ps(py, UnkV_Splat1(c));
    const __m128 dz = _mm_sub_ps(pz, UnkV_Splat2(c));
    const __m128 k  = _mm_mul_ps(w, s);
    const __m128 ax = UnkV_Splat0(axis), ay = UnkV_Splat1(axis), az = UnkV_Splat2(axis);
    const __m128 cx = _mm_sub_ps(_mm_mul_ps(ay, dz), _mm_mul_ps(az, dy));
    const __m128 cy = _mm_sub_ps(_mm_mul_ps(az, dx), _mm_mul_ps(ax, dz));
    const __m128 cz = _mm_sub_ps(_mm_mul_ps(ax, dy), _mm_mul_ps(ay, dx));
    const __m128 n  = _mm_add_ps(_mm_mul_ps(cz, cz), _mm_add_ps(_mm_mul_ps(cx, cx), _mm_mul_ps(cy, cy)));
    const __m128 r  = UnkV_RsqrtNR(n);
    const __m128 ok = _mm_cmplt_ps(_mm_setzero_ps(), n);
    const __m128 fx = _mm_and_ps(_mm_mul_ps(cx, r), ok);
    const __m128 fy = _mm_and_ps(_mm_mul_ps(cy, r), ok);
    const __m128 fz = _mm_or_ps(_mm_and_ps(_mm_mul_ps(cz, r), ok), _mm_andnot_ps(ok, _mm_set1_ps(1.0f)));
    pVel->m_x = _mm_add_ps(_mm_mul_ps(k, fx), pVel->m_x);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(k, fy), pVel->m_y);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(k, fz), pVel->m_z);
}

// @func 0x00c5ac70
// Type 7: acceleration by a weighted sum of five terms: field_78 * m_dir, field_7c * the unit
// direction from m_centre (n), field_80 * n's xz part normalised (the y lane is 0 * the
// reciprocal length, kept as in the image), field_84 * m_axis and field_88 * normalize(m_axis x
// n) ((0, 0, 1) where zero).  field_98 != 0 inverts the falloff weight.  The lengths of n and of
// its xz part are not masked for zero.
void sub_0c5ac70(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 px = pPos->m_x, py = pPos->m_y, pz = pPos->m_z;
    const __m128 dir  = T1465_Load(pState->m_dir);
    const __m128 axis = T1465_Load(pState->m_axis);
    const __m128 w    = sub_0c5b0e0(pState, pState->field_98 != 0, px, py, pz);
    const __m128 s    = _mm_mul_ps(_mm_set1_ps(strength * pState->m_strength), dt);
    const __m128 zero = _mm_setzero_ps();
    const __m128 c    = T1465_Load(pState->m_centre);
    const __m128 dx = _mm_sub_ps(px, UnkV_Splat0(c));
    const __m128 dy = _mm_sub_ps(py, UnkV_Splat1(c));
    const __m128 dz = _mm_sub_ps(pz, UnkV_Splat2(c));
    const __m128 r  = UnkV_RsqrtNR(_mm_add_ps(_mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy)),
                                              _mm_mul_ps(dz, dz)));
    const __m128 ny = _mm_mul_ps(dy, r);
    const __m128 nz = _mm_mul_ps(dz, r);
    const __m128 nx = _mm_mul_ps(dx, r);
    const __m128 d78 = _mm_mul_ps(_mm_set1_ps(pState->field_78), dir);

    // xz part of n: x * x + 0 * 0 + z * z (the constant product folds; the + 0 stays).
    const __m128 rXZ = UnkV_RsqrtNR(_mm_add_ps(_mm_mul_ps(nz, nz),
                                               _mm_add_ps(_mm_mul_ps(nx, nx), _mm_mul_ps(zero, zero))));

    const __m128 ax = UnkV_Splat0(axis), ay = UnkV_Splat1(axis), az = UnkV_Splat2(axis);
    const __m128 cx = _mm_sub_ps(_mm_mul_ps(ay, nz), _mm_mul_ps(az, ny));
    const __m128 cy = _mm_sub_ps(_mm_mul_ps(az, nx), _mm_mul_ps(ax, nz));
    const __m128 cz = _mm_sub_ps(_mm_mul_ps(ax, ny), _mm_mul_ps(ay, nx));
    const __m128 n2 = _mm_add_ps(_mm_mul_ps(cz, cz), _mm_add_ps(_mm_mul_ps(cx, cx), _mm_mul_ps(cy, cy)));
    const __m128 r2 = UnkV_RsqrtNR(n2);
    const __m128 ok = _mm_cmplt_ps(zero, n2);
    const __m128 tx = _mm_and_ps(_mm_mul_ps(cx, r2), ok);
    const __m128 ty = _mm_and_ps(_mm_mul_ps(cy, r2), ok);
    const __m128 tz = _mm_or_ps(_mm_and_ps(_mm_mul_ps(cz, r2), ok), _mm_andnot_ps(ok, _mm_set1_ps(1.0f)));

    const __m128 f7c = _mm_set1_ps(pState->field_7c);
    __m128 fx = _mm_add_ps(UnkV_Splat0(d78), _mm_mul_ps(f7c, nx));
    __m128 fy = _mm_add_ps(UnkV_Splat1(d78), _mm_mul_ps(f7c, ny));
    __m128 fz = _mm_add_ps(UnkV_Splat2(d78), _mm_mul_ps(f7c, nz));
    const __m128 f80 = _mm_set1_ps(pState->field_80);
    fx = _mm_add_ps(fx, _mm_mul_ps(f80, _mm_mul_ps(nx, rXZ)));
    fz = _mm_add_ps(fz, _mm_mul_ps(f80, _mm_mul_ps(nz, rXZ)));
    fy = _mm_add_ps(fy, _mm_mul_ps(f80, _mm_mul_ps(rXZ, zero)));
    const __m128 a84 = _mm_mul_ps(axis, _mm_set1_ps(pState->field_84));
    const __m128 f88 = _mm_set1_ps(pState->field_88);
    fx = _mm_add_ps(_mm_add_ps(UnkV_Splat0(a84), fx), _mm_mul_ps(f88, tx));
    fz = _mm_add_ps(_mm_add_ps(UnkV_Splat2(a84), fz), _mm_mul_ps(f88, tz));
    fy = _mm_add_ps(_mm_add_ps(UnkV_Splat1(a84), fy), _mm_mul_ps(f88, ty));

    const __m128 k = _mm_mul_ps(s, w);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(k, fx), pVel->m_x);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(k, fy), pVel->m_y);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(k, fz), pVel->m_z);
}

// @func 0x00c5af60
// Type 8: acceleration by one octave of vector noise (sub_0c3fca0, TU 1448) sampled at
// (p - m_centre) * field_8c + m_offset.
void sub_0c5af60(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pKill;
    const __m128 px = pPos->m_x, py = pPos->m_y, pz = pPos->m_z;
    const __m128 w   = sub_0c5b0e0(pState, false, px, py, pz);
    const __m128 off = T1465_Load(pState->m_offset);
    const __m128 s   = _mm_mul_ps(_mm_set1_ps(strength * pState->m_strength), dt);
    const __m128 c   = T1465_Load(pState->m_centre);
    const __m128 f   = _mm_set1_ps(pState->field_8c);
    const Unk_T1448Vec3x4 nv = sub_0c3fca0(1,
        _mm_add_ps(UnkV_Splat0(off), _mm_mul_ps(_mm_sub_ps(px, UnkV_Splat0(c)), f)),
        _mm_add_ps(UnkV_Splat1(off), _mm_mul_ps(_mm_sub_ps(py, UnkV_Splat1(c)), f)),
        _mm_add_ps(UnkV_Splat2(off), _mm_mul_ps(_mm_sub_ps(pz, UnkV_Splat2(c)), f)));
    const __m128 k = _mm_mul_ps(s, w);
    pVel->m_x = _mm_add_ps(_mm_mul_ps(k, nv.m_x), pVel->m_x);
    pVel->m_y = _mm_add_ps(_mm_mul_ps(k, nv.m_y), pVel->m_y);
    pVel->m_z = _mm_add_ps(_mm_mul_ps(k, nv.m_z), pVel->m_z);
}

// @func 0x00c5b0a0
// Type 9: marks the lanes with a positive weight in the kill mask.
void sub_0c5b0a0(const Unk_PartSoa3* pPos, Unk_PartSoa3* pVel, __m128* pKill,
                 const Unk_PartFieldStateF* pState, float strength, __m128 dt)
{
    (void)pVel;
    (void)strength;
    (void)dt;
    const __m128 w = sub_0c5b0e0(pState, false, pPos->m_x, pPos->m_y, pPos->m_z);
    *pKill = _mm_or_ps(_mm_cmplt_ps(_mm_setzero_ps(), w), *pKill);
}

// @func 0x00c5b0e0
// Weight of the field for four points: the points are moved into the shape's unit space by
// m_xform (rows 0..2 with w cleared, row 3 the translation); m_shape 1 tests |x|, |y|, |z| < 1,
// 2 the length < 1, 3 |y| < 1 and the xz length < 1, any other value passes.  m_invert bit 0
// inverts that test; lanes must also lie within m_radius of the unit-space origin (or m_radius
// == -1).  The falloff (m_falloff != 0) uses the world distance d to m_centre:
// powf(clamp((5 - d) * 0.2, 0, 1), m_falloff), else 1; invertWeight gives 1 - that.
// INFERRED: the 5 and 0.2 are literal (rodata 0x11959f0 / 0x1195a00), not state fields.
__m128 sub_0c5b0e0(const Unk_PartFieldStateF* pState, bool invertWeight, __m128 x, __m128 y, __m128 z)
{
    const __m128 zero = _mm_setzero_ps();
    const __m128 row0 = _mm_blend_ps(zero, T1465_Load(pState->m_xform[0]), 7);
    const __m128 row1 = _mm_blend_ps(zero, T1465_Load(pState->m_xform[1]), 7);
    const __m128 row2 = _mm_blend_ps(zero, T1465_Load(pState->m_xform[2]), 7);
    const __m128 row3 = T1465_Load(pState->m_xform[3]);
    const __m128i inv = _mm_set1_epi32((int32_t)(pState->m_invert & 1));

    const __m128 lx = _mm_add_ps(UnkV_Splat0(row3),
                                 _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat0(row0), x),
                                                       _mm_mul_ps(UnkV_Splat0(row1), y)),
                                            _mm_mul_ps(UnkV_Splat0(row2), z)));
    const __m128 ly = _mm_add_ps(UnkV_Splat1(row3),
                                 _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat1(row0), x),
                                                       _mm_mul_ps(UnkV_Splat1(row1), y)),
                                            _mm_mul_ps(UnkV_Splat1(row2), z)));
    const __m128 lz = _mm_add_ps(UnkV_Splat2(row3),
                                 _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat2(row0), x),
                                                       _mm_mul_ps(UnkV_Splat2(row1), y)),
                                            _mm_mul_ps(UnkV_Splat2(row2), z)));
    const __m128 absY = UnkV_Abs(ly);
    const __m128 absX = UnkV_Abs(lx);
    const __m128 absZ = UnkV_Abs(lz);
    const __m128 xx = _mm_mul_ps(lx, lx);
    const __m128 yy = _mm_mul_ps(ly, ly);
    const __m128 zz = _mm_mul_ps(lz, lz);
    const __m128 len   = UnkV_SafeSqrt(_mm_add_ps(zz, _mm_add_ps(xx, yy)));
    // x * x + 0 * 0 + z * z (the constant product folds; the + 0 stays).
    const __m128 lenXZ = UnkV_SafeSqrt(_mm_add_ps(zz, _mm_add_ps(xx, _mm_mul_ps(zero, zero))));

    const __m128 one    = _mm_set1_ps(1.0f);
    const __m128 radius = _mm_set1_ps(pState->m_radius);
    const __m128 inRange = _mm_or_ps(_mm_cmplt_ps(len, radius), _mm_cmpeq_ps(radius, _mm_set1_ps(-1.0f)));
    const __m128 yIn   = _mm_cmplt_ps(absY, one);
    const __m128 inBox = _mm_and_ps(_mm_and_ps(yIn, _mm_cmplt_ps(absX, one)), _mm_cmplt_ps(absZ, one));
    const __m128i ones  = _mm_set1_epi32(1);
    const __m128i invW  = _mm_cmpeq_epi32(_mm_set1_epi32(invertWeight), ones);
    const __m128i shape = _mm_set1_epi32((int32_t)pState->m_shape);

    const __m128 isBox = _mm_castsi128_ps(_mm_cmpeq_epi32(shape, ones));
    __m128 in = _mm_or_ps(inBox, _mm_xor_ps(isBox, _mm_castsi128_ps(_mm_set1_epi32(-1))));
    const __m128 isSphere = _mm_castsi128_ps(_mm_cmpeq_epi32(shape, _mm_set1_epi32(2)));
    in = _mm_or_ps(_mm_andnot_ps(isSphere, in), _mm_and_ps(_mm_cmplt_ps(len, one), isSphere));
    const __m128 isCyl = _mm_castsi128_ps(_mm_cmpeq_epi32(shape, _mm_set1_epi32(3)));
    in = _mm_or_ps(_mm_andnot_ps(isCyl, in), _mm_and_ps(_mm_and_ps(yIn, isCyl), _mm_cmplt_ps(lenXZ, one)));
    in = _mm_xor_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(inv, ones)), in);
    const __m128 mask = _mm_and_ps(in, inRange);

    __m128 weight = one;
    const float e = pState->m_falloff;
    if (e != 0.0f) {
        const __m128 c  = T1465_Load(pState->m_centre);
        const __m128 dx = _mm_sub_ps(x, UnkV_Splat0(c));
        const __m128 dy = _mm_sub_ps(y, UnkV_Splat1(c));
        const __m128 dz = _mm_sub_ps(z, UnkV_Splat2(c));
        const __m128 d  = UnkV_SafeSqrt(_mm_add_ps(_mm_mul_ps(dz, dz),
                                                   _mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy))));
        __m128 f = _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(5.0f), d), _mm_set1_ps(0.2f));
        const __m128 over = _mm_cmplt_ps(one, f);
        f = _mm_or_ps(_mm_andnot_ps(over, f), _mm_and_ps(over, one));
        f = _mm_andnot_ps(_mm_cmplt_ps(f, zero), f);
        weight = _mm_setr_ps(powf(f[0], e), powf(f[1], e), powf(f[2], e), powf(f[3], e));
    }
    const __m128 invMask = _mm_castsi128_ps(invW);
    const __m128 r = _mm_or_ps(_mm_and_ps(_mm_sub_ps(one, weight), invMask),
                               _mm_andnot_ps(invMask, weight));
    return _mm_and_ps(mask, r);
}

// Field functions by Unk_PartFieldStateF::m_type (.data.rel.ro 0x14f4310; types 0 and 1 are
// NULL).  Read by sub_0c59710 [V 0xc59fa5, 0xc5a05e].
const Unk_PartFieldFn g_14f4310[10] = {
    NULL,        NULL,        sub_0c5a590, sub_0c5a750, sub_0c5a800,
    sub_0c5a9b0, sub_0c5aaf0, sub_0c5ac70, sub_0c5af60, sub_0c5b0a0,
};

// ---- sub_0c59710 (render-85) ----
// Definition and parameter fields outside the declared members (inside Unk_PartDef's pads or
// past its end; GlobalParams is declared only to +0x90).  [V]
static inline float T1465_DefFloat(const Unk_PartDef* p, uint32_t i)   // +0x1cc [V 0xc59934, 0xc5a04e]
{
    return *(const float*)((const uint8_t*)p + 0x1cc + (uint64_t)i * 4);
}
static inline uint8_t T1465_DefNumStates(const Unk_PartDef* p)          // +0x9f [V 0xc59f62]
{
    return ((const Unk_PartSystemDef*)p)->m_numNodes;
}
static inline uint32_t T1465_NumGlobalRecs(const GlobalParams* p)       // +0x308 [V 0xc59819]
{
    return *(const uint32_t*)((const uint8_t*)p + 0x308);
}

// Rotation rows of quaternion q (w lanes 0): the sequence of particle-update.cpp's
// UnkP_QuatRows (file-local there), inlined here at 0xc5982b..0xc598ec.
static inline void T1465_QuatRows(__m128 q, __m128* pRows)
{
    const __m128 zero = _mm_setzero_ps();
    __m128 q2 = _mm_add_ps(q, q);
    __m128 yzx = _mm_permute_ps(q, 9);
    __m128 zxy = _mm_permute_ps(q, 0x12);
    __m128 sq = _mm_mul_ps(q, q2);
    __m128 w2 = UnkV_Splat3(q2);
    __m128 wyzx = _mm_mul_ps(yzx, w2);
    __m128 a = _mm_mul_ps(yzx, q2);
    __m128 b = _mm_mul_ps(zxy, q2);
    __m128 diag = _mm_sub_ps(_mm_sub_ps(_mm_set1_ps(1.0f), _mm_permute_ps(sq, 9)), _mm_permute_ps(sq, 0x12));
    __m128 plus = _mm_add_ps(b, wyzx);
    __m128 minus = _mm_sub_ps(a, _mm_mul_ps(zxy, w2));
    plus = _mm_blend_ps(plus, zero, 8);
    diag = _mm_blend_ps(diag, zero, 8);
    minus = _mm_blend_ps(minus, zero, 8);
    pRows[0] = _mm_blend_ps(_mm_blend_ps(plus, diag, 1), minus, 4);
    pRows[1] = _mm_blend_ps(_mm_blend_ps(diag, minus, 1), plus, 4);
    pRows[2] = _mm_blend_ps(_mm_blend_ps(minus, plus, 1), diag, 4);
}

// Row of a 4x4 block of UpdateJob with the w lane cleared (vpblendw 0x3f with zero).
static inline __m128 T1465_Row3(const float* p)
{
    return _mm_blend_ps(_mm_setzero_ps(), T1465_Load(p), 7);
}

// SoA x, y, z of four vectors (the shuffles at 0xc59d0b..0xc59d9d).
static inline void T1465_ToSoa(__m128 a, __m128 b, __m128 c, __m128 d, Unk_PartSoa3* pOut)
{
    _MM_TRANSPOSE4_PS(a, b, c, d);
    pOut->m_x = a;
    pOut->m_y = b;
    pOut->m_z = c;
}

// @func 0x00c59710
// Applies the force fields to the velocities of a block (only caller UpdateJob::sub_0c4e950,
// after the field states are evaluated).
// Pre-pass: the global records (UpdateJob::field_50, GlobalParams +0x308 of them) are kept
// when the definition's strength float (+0x1cc + 4 * record +0x9e) is non-zero and either the
// definition's offset w (+0x8c) is -1, the record's shape is 0, or the world position of the
// offset (definition +0x80 through the instance's world locator) lies closer to the record's
// centre than offset w + record +0xf0.
// Main loop: four particles at a time with the slot stride of sub_0c4e950 and the same
// next-index idiom; position (+0x10) and velocity (+0x20) go to SoA and through the locator
// rows (field_1060); every job state (definition +0x9f of them, strength 1.0) and every kept
// record runs through g_14f4310 with dt = frames / 300 (age when flag 0x40, else field_34).
// The velocity is kept only on lanes that are valid and have flags & 0x2800 == 0x2000, goes
// back through field_10a0 and is stored with w = y (the w lane was undefined in the original
// and the image stores the y component there).  The positions are not written back.  Lanes in
// the kill mask get sub_0c5a500 (inlined in the image).
void sub_0c59710(UpdateJob* pJob, Unk_PartBlock* pBlock)
{
    const Unk_PartDef* pDef = pJob->m_pDef;
    const uint64_t defFlags = pDef->m_flags;
    uint64_t bytes = ((defFlags >> 14) & 0x40) + (uint64_t)(pDef->field_198 == 5) * 0x40;
    const uint64_t extra = (defFlags & 8) ? (((uint32_t)*((const uint8_t*)pDef + 0x131) << 4) + 0x3f) & 0x1ff0 : 0;
    bytes |= (uint16_t)(pDef->field_198 - 3) < 2 ? 0x10 : 0;
    const __m128 offset = T1465_Load(pDef->field_80);
    const uint32_t count = pBlock->field_0e;

    Unk_ParticleInst* pInst = (Unk_ParticleInst*)pJob->field_28;
    __m128 pos, rot;
    if (!(pInst->m_flags & 0x800)) {
        Locator loc = pInst->m_frame.GetLocatorWs();
        pos = loc.m_pos.m;
        rot = loc.m_rot.m;
    } else {
        pos = pInst->m_loc.m_pos.m;
        rot = pInst->m_loc.m_rot.m;
    }

    // Pre-pass over the global records.
    // INFERRED: 64 entries (the 0x100 bytes of stack from rbp-0x130, shared with the
    // locator copy); the image does not bound the count.
    uint32_t kept[64];
    uint32_t numKept = 0;
    const uint32_t numRecs = T1465_NumGlobalRecs(pJob->m_gparams);
    if (numRecs != 0) {
        __m128 rows[3];
        T1465_QuatRows(rot, rows);
        const __m128 row3 = _mm_blend_ps(pos, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8);
        const __m128 xy = _mm_add_ps(_mm_mul_ps(UnkV_Splat0(offset), rows[0]),
                                     _mm_mul_ps(UnkV_Splat1(offset), rows[1]));
        const __m128 wp = _mm_add_ps(row3, _mm_add_ps(_mm_mul_ps(UnkV_Splat2(offset), rows[2]), xy));
        const Unk_PartFieldStateF* pRecs = (const Unk_PartFieldStateF*)pJob->field_50;
        for (uint64_t i = 0; i < numRecs; i++) {
            const Unk_PartFieldStateF* pRec = &pRecs[i];
            if (T1465_DefFloat(pDef, pRec->field_9e) == 0.0f)
                continue;
            if (pDef->field_80[3] != -1.0f && pRec->m_shape != 0) {
                const __m128 d   = _mm_sub_ps(wp, T1465_Load(pRec->m_centre));
                const __m128 len = UnkV_SafeSqrt(UnkV_Dot3(d, d));
                const __m128 lim = _mm_add_ps(UnkV_Splat3(T1465_Load(pDef->field_80)),
                                              _mm_set1_ps(pRec->field_f0));
                if (!UnkV_AllTrue(_mm_cmplt_ps(len, lim)))
                    continue;
            }
            kept[numKept++] = (uint32_t)i;
        }
    }

    if (count == 0)
        return;
    const uint32_t units = (uint32_t)(((bytes + extra) >> 4) + pDef->field_48);
    char* pSlots = (char*)pBlock + 0x30;
    const __m128i countV = _mm_set1_epi32((int)count);
    const __m128i unitsV = _mm_set1_epi32((int)units);
    const uint32_t frame = pJob->field_30;
    uint32_t i = 0;
    uint32_t next;
    do {
        const uint32_t idx[4] = { i, i + units, i + units * 2, i + units * 3 };
        Unk_Particle* p[4];
        uint32_t flags[4];
        uint32_t age[4];
        for (int k = 0; k < 4; k++) {
            p[k] = (Unk_Particle*)(pSlots + ((uint64_t)idx[k] << 4));
            flags[k] = p[k]->m_flags;
            age[k] = (flags[k] & 0x40) ? frame - p[k]->m_birth : pJob->field_34;
        }
        const __m128 dt = _mm_setr_ps((float)age[0] / 300.0f, (float)age[1] / 300.0f,
                                      (float)age[2] / 300.0f, (float)age[3] / 300.0f);
        union { __m128 v; uint32_t u[4]; } kill;
        kill.v = _mm_setzero_ps();

        const __m128i idxV  = _mm_setr_epi32((int)idx[0], (int)idx[1], (int)idx[2], (int)idx[3]);
        const __m128i valid = _mm_cmpgt_epi32(countV, idxV);
        const uint32_t edge = (uint32_t)_mm_movemask_ps(_mm_castsi128_ps(_mm_xor_si128(valid, _mm_srli_si128(valid, 4))));
        union { __m128i v; uint32_t u[4]; } nextV;
        nextV.v = _mm_add_epi32(idxV, unitsV);
        next = nextV.u[31 - __builtin_clz(edge)];

        // Local position / velocity to world space (field_1060 rows, row 3 the translation).
        Unk_PartSoa3 lp, lv;
        T1465_ToSoa(T1465_Load(p[0]->m_data), T1465_Load(p[1]->m_data),
                    T1465_Load(p[2]->m_data), T1465_Load(p[3]->m_data), &lp);
        T1465_ToSoa(T1465_Load(p[0]->m_data + 4), T1465_Load(p[1]->m_data + 4),
                    T1465_Load(p[2]->m_data + 4), T1465_Load(p[3]->m_data + 4), &lv);
        const __m128 r0 = T1465_Row3(pJob->field_1060[0]);
        const __m128 r1 = T1465_Row3(pJob->field_1060[1]);
        const __m128 r2 = T1465_Row3(pJob->field_1060[2]);
        const __m128 r3 = T1465_Load(pJob->field_1060[3]);
        Unk_PartSoa3 posW, vel;
        posW.m_x = _mm_add_ps(UnkV_Splat0(r3), _mm_add_ps(_mm_mul_ps(lp.m_z, UnkV_Splat0(r2)),
                              _mm_add_ps(_mm_mul_ps(UnkV_Splat0(r0), lp.m_x), _mm_mul_ps(UnkV_Splat0(r1), lp.m_y))));
        posW.m_y = _mm_add_ps(UnkV_Splat1(r3), _mm_add_ps(_mm_mul_ps(lp.m_z, UnkV_Splat1(r2)),
                              _mm_add_ps(_mm_mul_ps(UnkV_Splat1(r0), lp.m_x), _mm_mul_ps(UnkV_Splat1(r1), lp.m_y))));
        posW.m_z = _mm_add_ps(UnkV_Splat2(r3), _mm_add_ps(_mm_mul_ps(lp.m_z, UnkV_Splat2(r2)),
                              _mm_add_ps(_mm_mul_ps(UnkV_Splat2(r0), lp.m_x), _mm_mul_ps(UnkV_Splat2(r1), lp.m_y))));
        vel.m_x = _mm_add_ps(_mm_add_ps(_mm_mul_ps(lv.m_x, UnkV_Splat0(r0)), _mm_mul_ps(lv.m_y, UnkV_Splat0(r1))),
                             _mm_mul_ps(lv.m_z, UnkV_Splat0(r2)));
        vel.m_y = _mm_add_ps(_mm_add_ps(_mm_mul_ps(lv.m_x, UnkV_Splat1(r0)), _mm_mul_ps(lv.m_y, UnkV_Splat1(r1))),
                             _mm_mul_ps(lv.m_z, UnkV_Splat1(r2)));
        vel.m_z = _mm_add_ps(_mm_add_ps(_mm_mul_ps(lv.m_x, UnkV_Splat2(r0)), _mm_mul_ps(lv.m_y, UnkV_Splat2(r1))),
                             _mm_mul_ps(lv.m_z, UnkV_Splat2(r2)));
        const Unk_PartSoa3 velIn = vel;

        const __m128i flagsV = _mm_setr_epi32((int)flags[0], (int)flags[1], (int)flags[2], (int)flags[3]);
        const __m128i alive  = _mm_cmpeq_epi32(_mm_and_si128(flagsV, _mm_set1_epi32(0x2800)), _mm_set1_epi32(0x2000));

        // The job's own states (UpdateJob::field_0060), strength 1.
        for (uint64_t s = 0; s < T1465_DefNumStates(pJob->m_pDef); s++) {
            const Unk_PartFieldStateF* pState = (const Unk_PartFieldStateF*)(pJob->field_0060 + s * 0x100);
            g_14f4310[pState->m_type](&posW, &vel, &kill.v, pState, 1.0f, dt);
        }
        const __m128 mask = _mm_castsi128_ps(_mm_and_si128(alive, valid));
        // The kept global records, strength from the definition read at entry.
        for (uint32_t j = 0; j < numKept; j++) {
            const Unk_PartFieldStateF* pRec = (const Unk_PartFieldStateF*)pJob->field_50 + kept[j];
            g_14f4310[pRec->m_type](&posW, &vel, &kill.v, pRec, T1465_DefFloat(pDef, pRec->field_9e), dt);
        }

        // Back to local space (field_10a0 rows) on the masked lanes.
        const __m128 vx = UnkV_Select(mask, vel.m_x, velIn.m_x);
        const __m128 vy = UnkV_Select(mask, vel.m_y, velIn.m_y);
        const __m128 vz = UnkV_Select(mask, vel.m_z, velIn.m_z);
        const __m128 i0 = T1465_Row3(pJob->field_10a0[0]);
        const __m128 i1 = T1465_Row3(pJob->field_10a0[1]);
        const __m128 i2 = T1465_Row3(pJob->field_10a0[2]);
        const __m128 ox = _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat0(i0), vx), _mm_mul_ps(UnkV_Splat0(i1), vy)),
                                     _mm_mul_ps(vz, UnkV_Splat0(i2)));
        const __m128 oy = _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat1(i0), vx), _mm_mul_ps(UnkV_Splat1(i1), vy)),
                                     _mm_mul_ps(vz, UnkV_Splat1(i2)));
        const __m128 oz = _mm_add_ps(_mm_add_ps(_mm_mul_ps(UnkV_Splat2(i0), vx), _mm_mul_ps(UnkV_Splat2(i1), vy)),
                                     _mm_mul_ps(vz, UnkV_Splat2(i2)));
        for (int k = 0; k < 4; k++) {
            if (idx[k] < next)
                _mm_storeu_ps(p[k]->m_data + 4, _mm_setr_ps(ox[k], oy[k], oz[k], oy[k]));
        }
        for (int k = 0; k < 4; k++) {
            if (idx[k] < next && kill.u[k] != 0)
                sub_0c5a500(pJob, p[k]);
        }
        i = next;
    } while (next < count);
}
