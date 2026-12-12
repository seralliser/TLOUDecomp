// shared/src/ndlib/anim/ik/jacobian-ik.cpp (TU 1129, 0xa0d720..0xa110f1, 33 functions).
// Reconstruction by o55-ndanim-14.  Path from the assert file string at 0x115c0af.
//
// Jacobian IK: goals (position, rotation and two further kinds) set per end effector, a solver
// object (vtable 0x14eb638, one relocate slot) holding the joint -> limit map of joint-limits.cpp,
// its end effectors and joints, and a work state with per-joint arrays.  The solve itself (a
// damped least-squares step over a jacobian matrix, JacobianDampedLeastSquares and
// CreateJacobianMatrix [N]) is not reconstructed.  Layouts: unk/anim-layer.h (jacobian-ik section).
//
// Names with image evidence (assert function names): SetGoalPosition, SetGoalRotation, Init,
// SetEndEffectorEnabled.  Other names are placeholders; roles INFERRED.
//
// Not reconstructed (large numeric code whose matrix layouts are not known yet):
// 0xa0dc00 (1604 bytes), 0xa0e740 (3419), JacobianDampedLeastSquares 0xa0f4a0 (2523),
// CreateJacobianMatrix 0xa0fe80 (2130), 0xa10830 (1644, solver setup from a joint chain) and
// 0xa11010 (debug print whose three register arguments are never read, so its signature is
// UNRESOLVED).
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/anim-layer.h"


static const char s_file[] = "c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/anim/ik/jacobian-ik.cpp";

static_assert(sizeof(Unk_JacobianIkGoal) == 0x40, "Unk_JacobianIkGoal size");
static_assert(offsetof(Unk_JacobianIkRequest, m_goals) == 0x20, "m_goals");
static_assert(offsetof(Unk_JacobianIkRequest, m_438) == 0x438, "m_438");
static_assert(sizeof(Unk_JacobianIkEffector) == 0x40, "Unk_JacobianIkEffector size");
static_assert(sizeof(Unk_JacobianIkJoint) == 0x30, "Unk_JacobianIkJoint size");
static_assert(offsetof(Unk_JacobianIk, m_50) == 0x50, "m_50");
static_assert(offsetof(Unk_JacobianIkState, m_38) == 0x38, "m_38");

// @func 0x00a0d720 sym=_ZL11sub_0a0d720PcmPKcz
// @func 0x00a0d7e0 sym=_ZL11sub_0a0d7e0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a0d720, sub_0a0d7e0)

// @func 0x00a0d900
// Axis name (switch lowered to the relro table 0x14eb650).
const char* sub_0a0d900(int32_t axis)
{
    switch (axis) {
    case 0: return "x";
    case 1: return "y";
    case 2: return "z";
    default: return "???";
    }
}

// @func 0x00a0d920
// Degree-of-freedom name.
const char* sub_0a0d920(int32_t dof)
{
    switch (dof) {
    case 0: return "rot";
    case 1: return "trans";
    default: return "???";
    }
}

// @func 0x00a0d950
// Position goal (w forced to 1); with check set the goal must be unset or a position goal.
void Unk_JacobianIkGoal::SetGoalPosition(const Unk_Vec4& pos, bool check)
{
    if (check)
        RECON_ASSERT(m_type == kPosition || m_type == kGoalNone, "m_type == kPosition || m_type == kGoalNone",
                     s_file, "SetGoalPosition", 0x3d);
    m_type = kPosition;
    m_10 = Unk_Vec4(_mm_blend_ps(pos.m, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8));
}

// @func 0x00a0d9c0
// Rotation goal; with check set the goal must be unset or a rotation goal.
void Unk_JacobianIkGoal::SetGoalRotation(const Unk_Vec4& rot, bool check)
{
    if (check)
        RECON_ASSERT(m_type == kRotation || m_type == kGoalNone, "m_type == kRotation || m_type == kGoalNone",
                     s_file, "SetGoalRotation", 0x45);
    m_type = kRotation;
    m_10 = rot;
}

// @func 0x00a0da30
// Goal kind 3: a point (w = 1), an integer and a direction (w = 0).
void Unk_JacobianIkGoal::sub_0a0da30(const Unk_Vec4& pos, int32_t a, const Unk_Vec4& dir)
{
    m_type = 3;
    m_10 = Unk_Vec4(_mm_blend_ps(pos.m, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8));
    m_30 = a;
    m_20 = Unk_Vec4(_mm_blend_ps(dir.m, _mm_setzero_ps(), 8));
}

// @func 0x00a0da60
// Goal kind 4: two directions, each normalised (fallback (0, 0, 1)) with w = 0.
void Unk_JacobianIkGoal::sub_0a0da60(const Unk_Vec4& a, const Unk_Vec4& b)
{
    m_type = 4;
    const __m128 fallback = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    __m128 na = UnkV_NormalizeOr(a.m, UnkV_Dot3(a.m, a.m), fallback);
    m_10 = Unk_Vec4(_mm_blend_ps(na, _mm_setzero_ps(), 8));
    __m128 nb = UnkV_NormalizeOr(b.m, UnkV_Dot3(b.m, b.m), fallback);
    m_20 = Unk_Vec4(_mm_blend_ps(nb, _mm_setzero_ps(), 8));
}

// @func 0x00a0db50
Unk_Vec4 Unk_JacobianIkGoal::sub_0a0db50() const
{
    return m_10;
}

// @func 0x00a0db60
// Same body as 0xa0db50 (a second accessor).
Unk_Vec4 Unk_JacobianIkGoal::sub_0a0db60() const
{
    return m_10;
}

// @func 0x00a0db70
// Kind 3 goal data.
void Unk_JacobianIkGoal::sub_0a0db70(Unk_Vec4* pA, int32_t* pB, Unk_Vec4* pC) const
{
    *pA = m_10;
    *pB = m_30;
    *pC = m_20;
}

// @func 0x00a0db90
// Jacobian column of one joint degree of freedom for this goal: rotation-type goals (kinds 2..4)
// take weight * axis for a rotational dof; a position goal takes the axis for a translational
// dof and axis x (effector - joint) for a rotational one; anything else is zero.  pUnused (rdx)
// is never read.
Unk_Vec4 Unk_JacobianIkGoal::sub_0a0db90(void* pUnused, float weight, const Unk_Vec4& axis, uint8_t dof,
                                         const Unk_Vec4& jointPos, const Unk_Vec4& effectorPos) const
{
    (void)pUnused;
    Unk_Vec4 r(_mm_setzero_ps());
    if (m_type - 2 < 3) {
        if (dof == 0)
            r = Unk_Vec4(_mm_mul_ps(_mm_set1_ps(weight), axis.m));
    } else if (m_type == kPosition) {
        if (dof == 1) {
            r = axis;
        } else {
            __m128 v = axis.m;
            __m128 d = _mm_sub_ps(effectorPos.m, jointPos.m);
            __m128 c = _mm_sub_ps(_mm_mul_ps(v, _mm_permute_ps(d, 9)), _mm_mul_ps(d, _mm_permute_ps(v, 9)));
            r = Unk_Vec4(_mm_permute_ps(c, 9));
        }
    }
    return r;
}

// @func 0x00a0e250
// Reset: no goal, +0x34 = 1.
void Unk_JacobianIkGoal::sub_0a0e250()
{
    m_type = kGoalNone;
    m_34 = 1.0f;
}

// @func 0x00a0e260
// Initialises a request: header cleared, all sixteen goals reset, then the trailing fields.
void Unk_JacobianIkRequest::sub_0a0e260()
{
    m_00 = 0;
    m_08 = 0;
    m_10 = 0;
    for (int i = 0; i < 16; i++)
        m_goals[i].sub_0a0e250();
    m_420 = 0;
    m_424[0] = 0.0f;
    m_424[1] = 1.0f;
    m_424[2] = 1.0f;
    m_424[3] = -1.0f;
    m_434 = false;
    m_435 = false;
    m_438 = NULL;
}

// @func 0x00a0e3e0
// Builds the work state for a solver: three per-joint arrays of 32-byte entries, the joints'
// +0x04 values and an array of the solver's m_28 entries.
void Unk_JacobianIkState::Init(const Unk_JacobianIk* pJacobian)
{
    RECON_ASSERT(pJacobian, "pJacobian", s_file, "Init", 0x115);
    m_00 = pJacobian->m_48;
    m_18 = new Unk_JacobianIkCol[m_00];
    m_20 = new Unk_JacobianIkCol[m_00];
    m_28 = new Unk_JacobianIkCol[m_00];
    m_30 = new int32_t[m_00];
    for (uint32_t i = 0; i < (uint32_t)m_00; i++)
        m_30[i] = pJacobian->m_40[i].m_04;
    m_04 = pJacobian->m_28;
    m_38 = new float[m_04];
}

// @func 0x00a0e670
void Unk_JacobianIkState::sub_0a0e670()
{
    memset(m_18, 0, m_00 * sizeof(Unk_JacobianIkCol));
    memset(m_20, 0, m_00 * sizeof(Unk_JacobianIkCol));
    memset(m_28, 0, m_00 * sizeof(Unk_JacobianIkCol));
    memset(m_38, 0, m_04 * sizeof(float));
}

// @func 0x00a0e6d0
void Unk_JacobianIkState::sub_0a0e6d0(const Unk_JacobianIkState* pOther)
{
    memcpy(m_18, pOther->m_18, m_00 * sizeof(Unk_JacobianIkCol));
    memcpy(m_20, pOther->m_20, m_00 * sizeof(Unk_JacobianIkCol));
    memcpy(m_28, pOther->m_28, m_00 * sizeof(Unk_JacobianIkCol));
    memcpy(m_38, pOther->m_38, m_04 * sizeof(float));
    m_08 = pOther->m_08;
}

// @func 0x00a106e0
Unk_JacobianIk::Unk_JacobianIk()
{
    sub_0a12250((Unk_JointLimitMap*)m_08);
    m_20 = NULL;
    m_30 = NULL;
    m_28 = 0;
    m_38 = 0;
    m_40 = NULL;
    m_48 = 0;
    m_4c = 0.1f;
    m_50 = false;
}

// @func 0x00a10740
Unk_JacobianIk::~Unk_JacobianIk()
{
    sub_0a107c0();
}

// @func 0x00a107c0
// Frees the three arrays and the limit map; counts back to zero.
void Unk_JacobianIk::sub_0a107c0()
{
    if (m_20) {
        delete[] m_20;
        m_20 = NULL;
    }
    if (m_30) {
        delete[] m_30;
        m_30 = NULL;
    }
    if (m_40) {
        delete[] m_40;
        m_40 = NULL;
    }
    sub_0a122a0((Unk_JointLimitMap*)m_08);
    m_38 = 0;
    m_28 = 0;
    m_48 = 0;
}

// @func 0x00a10ea0
// Clears every joint's translation and resets its rotation to identity (tail-called by
// PostAnimBlending_SoftIkTest).
void Unk_JacobianIk::sub_0a10ea0()
{
    if (m_40) {
        for (int32_t i = 0; i < m_48; i++) {
            m_40[i].m_10 = Unk_Vec4(_mm_setzero_ps());
            m_40[i].m_20 = Unk_Vec4(_mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
        }
    }
}

// @func 0x00a10ef0
// Relocates the three arrays inside [lo, hi) by delta, then the limit map.
void Unk_JacobianIk::sub_0a10ef0(intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    char* q = (char*)m_20;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_20 = (uint8_t*)(q + delta);
    q = (char*)m_30;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_30 = (Unk_JacobianIkEffector*)(q + delta);
    q = (char*)m_40;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_40 = (Unk_JacobianIkJoint*)(q + delta);
    sub_0a122e0((Unk_JointLimitMap*)m_08, delta, lo, hi);
}

// @func 0x00a10f50
// Enables or disables the end effector with both keys; asserts when there is none.
void Unk_JacobianIk::SetEndEffectorEnabled(int32_t key, int32_t index, bool enabled)
{
    for (uint32_t i = 0; i < m_38; i++) {
        if (m_30[i].m_00 == key && m_30[i].m_08 == index) {
            m_30[i].m_enabled = enabled;
            return;
        }
    }
    RECON_ASSERTF(false, "false", s_file, "SetEndEffectorEnabled", 0x482,
                  "Try to enable/disable end-effector not existed :[%s],[%d]!", "", index);
}

// @func 0x00a11000
// Empty; no direct callers.  Arguments UNRESOLVED.
void sub_0a11000()
{
}

// @func 0x00a110d0
// Empty; no direct callers.  Arguments UNRESOLVED.
void sub_0a110d0()
{
}

// @func 0x00a110e0
// Empty; no direct callers.  Arguments UNRESOLVED.
void sub_0a110e0()
{
}

// @func 0x00a110f0
// Empty; no direct callers.  Arguments UNRESOLVED.
void sub_0a110f0()
{
}
