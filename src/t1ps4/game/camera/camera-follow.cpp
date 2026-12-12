// t1ps4/src/game/camera/camera-follow.cpp (TU 342, 0x2a82c0..0x2b564d, 70 functions; some
// reconstructed here, see below).  Reconstruction by o55-gply-22.  Path: the TU's path string
// (assert file of CameraStartInternal 0x2a90b7, MaintainTargetPoint 0x2abeb3).
//
// CameraControlFollow: the player-following third-person camera (type record g_158ac90
// "CameraControlFollow", parent "CameraControl", registered by the static initialiser 0x2b5510
// with the configuration "kCameraFollow" g_158ad80).  0x8740 bytes; vtable 0x149ce88 (105
// slots).  Declarations: unk/camera.h.  Roles in comments are INFERRED unless marked [V].
//
// Names with image evidence: CameraControlFollow, its factory and destructors (type record and
// DB names); CameraStartInternal / MaintainTargetPoint (assert function names, slots +0x2a8 /
// +0x268); ReadSettingsFromDcAndSpawner (assert function name of 0x2ad1c0, inlined from
// gamelib/camera/camera-control.h).  No new names are recorded for this TU.
//
// Left out (claims released):
//  * large vector-maths functions: 0x2a87c0 CameraStartInternal (4597 bytes), 0x2a9a40, 0x2aa000,
//    0x2aa450, 0x2aa8f0, 0x2ab180, 0x2aba00, 0x2abbc0 MaintainTargetPoint, 0x2ad2e0, 0x2ad600,
//    0x2ae2f0, 0x2ae860 DoCameraSmoothing, 0x2aeba0..0x2aee90, 0x2aef90, 0x2af550, 0x2afc70,
//    0x2aff80, 0x2b0750, 0x2b0860, 0x2b0980, 0x2b0e80, 0x2b1340, 0x2b1780, 0x2b1850, 0x2b2210,
//    0x2b2760, 0x2b29b0, 0x2b37e0;
//  * 0x2acf80 / 0x2ad060: settings copies whose direction depends on a flag at +0x190 of the
//    settings record, not resolved;
//  * 0x2a82f0 (`return 0`), 0x2aa8e0 / 0x2abbb0 (empty), 0x2b5470 (`return true`): no callers and
//    no references, signature UNRESOLVED;
//  * 0x2aeb80 / 0x2aff20: no callers or references (this unused), parameter types UNRESOLVED;
//  * 0x2b5510 static initialiser: "kCameraFollow" g_158ad80 is declared U8[] by
//    player-move-scripted.cpp, and its start info g_158ad20 is not declared yet.
#include <stddef.h>
#include <stdint.h>
#include <math.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/bound-frame.h"      // Locator
#include "unk/process.h"          // Process, Unk_Event, Unk_ProcessFromHandle, g_17697c0
#include "unk/camera.h"           // CameraControlFollow
#include "unk/ndphys.h"           // Unk_SimpleProbe, Unk_ProbeFilter28, sphere cast job
#include "unk/game-object.h"      // sub_0927c10
#include "unk/game-ai.h"          // GetPlayer, sub_0649970, sub_049c950
#include "unk/ai-coordinator.h"   // Unk_ProcessFromHandleNoCheck
#include "unk/game-player.h"      // sub_0472f90, sub_0510f10, sub_04ab1d0, sub_04a0870
#include "unk/level.h"            // sub_07a0730
#include "unk/script.h"           // LookupPointer
#include "unk/startup.h"          // g_156a480, g_1524a70

void* operator new(size_t size);
void  operator delete(void* p) noexcept;
inline void* operator new(size_t, void* p) noexcept { return p; }

#define UNK_AT(T, p, off) (*(T*)((U8*)(p) + (off)))

static const char kCameraControlHeader[] = "../../shared/src\\gamelib/camera/camera-control.h";

static_assert(offsetof(CameraControlFollow, field_1d0) == 0x1d0, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, m_job300) == 0x300, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_3d0) == 0x3d0, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_450) == 0x450, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8150) == 0x8150, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8320) == 0x8320, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, m_job8360) == 0x8360, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8440) == 0x8440, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8564) == 0x8564, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_85e8) == 0x85e8, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8628) == 0x8628, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_86f0) == 0x86f0, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8705) == 0x8705, "CameraControlFollow layout");
static_assert(offsetof(CameraControlFollow, field_8725) == 0x8725, "CameraControlFollow layout");
static_assert(sizeof(CameraControlFollow) == 0x8740, "CameraControlFollow size");
static_assert(sizeof(Unk_SimpleProbe) == 0xa0, "probe size");

// Sphere cast job member (unk/camera.h), as in melee-probes.cpp.
inline Unk_CameraCastJob::Unk_CameraCastJob() { sub_0936f00((Unk_CastJob*)m_job); }
inline Unk_CameraCastJob::~Unk_CameraCastJob() { sub_0927c10((Unk_CastJob*)m_job); }

// Element constructor of the probe array: clears the result part, hit fraction -1.  The ndphys
// declaration of Unk_SimpleProbe has no constructor, so this TU-local subclass carries the one the
// loop at 0x2a8390 shows (+0x30 normal, +0x50 surface, +0x58 = -1, +0x60..+0x7c, +0x80).
// File-local overlay: no other TU constructs these probes.
struct Unk_FollowProbe : public Unk_SimpleProbe
{
    Unk_FollowProbe()
    {
        m_result.m_normal = _mm_setzero_ps();
        m_result.m_surface = 0;
        m_result.m_t = -1.0f;
        m_result.m_hRec = NULL;
        m_result.m_hPid = 0;
        *(uint32_t*)pad_80 = 0;   // +0x80 [V 0x2a83b0] role UNRESOLVED
    }
};

inline Unk_CameraFollowProbes::Unk_CameraFollowProbes()
{
    for (int i = 0; i < 200; i++)
        new (&m_data[i * 0xa0]) Unk_FollowProbe;
}

// Tension mode (tension.cpp sub_0649970) other than 0 and 1; the call is made twice [V 0x2aa32d].
static inline bool TensionModeAbove1()
{
    return sub_0649970() != 1 && sub_0649970() != 0;
}

// Virtual slots of game objects not declared with these prototypes in the shared headers.
typedef Unk_Vec4 (*Unk_JointPosFn)(Process* pObj, StringId32 id);
static inline Unk_Vec4 ObjectPoint(Process* pObj, StringId32 id)   // slot +0x258, sret [V 0x2ab873]
{
    return (*(Unk_JointPosFn* const*)pObj)[0x258 / 8](pObj, id);
}
typedef bool (*Unk_BoolSlotFn)(void* p);
static inline bool CallBoolSlot(void* p, size_t offset)
{
    return (*(Unk_BoolSlotFn* const*)p)[offset / 8](p);
}
typedef float (*Unk_FloatSlotFn)(void* p);
static inline float CallFloatSlot(void* p, size_t offset)
{
    return (*(Unk_FloatSlotFn* const*)p)[offset / 8](p);
}

// @func 0x002a82c0 sym=_ZL31CameraControlFollow_TypeFactoryPvS_
// Name: DB 'CameraControlFollow::$TypeFactory' [string-evidence].
__attribute__((used)) static void* CameraControlFollow_TypeFactory(void* a, void* pMem)
{
    (void)a;
    if (pMem == NULL)
        pMem = operator new(0x8740);
    return new (pMem) CameraControlFollow;
}

// @func 0x002a8300
CameraControlFollow::CameraControlFollow()
    : field_1d0(_mm_setzero_ps()), field_1e0(_mm_setzero_ps()), field_1f0(_mm_setzero_ps()),
      field_200(_mm_setzero_ps()), field_210(_mm_setzero_ps()), field_220(_mm_setzero_ps()),
      field_230(_mm_setzero_ps()), field_260(_mm_setzero_ps()), field_270(_mm_setzero_ps()),
      field_290(_mm_setzero_ps()), field_2a0(_mm_setzero_ps()), field_2b0(_mm_setzero_ps()),
      field_2c0(_mm_setzero_ps()), field_2d0(0.0f), field_2d4(0.0f), field_2d8(0.0f), field_2dc(0.0f),
      field_424(), field_8330(_mm_setzero_ps()), field_8350(0), field_8358(0.0f), field_8584(0),
      field_8588(0), field_85e8(0), field_85ec(0), field_85f0(0), field_85f4(0), field_85f8(0),
      field_8624(0), field_8634(0), field_8688(0), field_86b1(false), field_86fc(0), field_8700(0),
      field_8708(0), field_8710(0), field_8718(0), field_8720(0), field_8724(false), field_8725(true)
{
}

// @func 0x002a84c0
// May this camera serve the request: the base test, then the DC settings id (the request's, or
// the default of vf_2b0) and the spawner id must be the running ones.
bool CameraControlFollow::vf_190(const Unk_CameraStartInfo& info)
{
    if (!CameraControl::vf_190(info))
        return false;
    StringId32 dcId = info.m_dcSettingsId;
    if (dcId != 0)
    {
        if (field_e4 != dcId)
            return false;
    }
    else if (vf_2b0() != field_e4)
        return false;
    return info.m_spawnerId == field_c8;
}

// @func 0x002a8520
// Start: with no player, a 300-tick blend.  Otherwise start at the stored or current screen
// locator ("kCameraNone" running: no blend), then CameraStartInternal; from the contextual-look
// and two other configurations, aim at the player's aim point and blend for the DC value
// 0xcf42cf2b seconds.
Unk_CameraBlend CameraControlFollow::vf_188(const Unk_CameraStartInfo& baseInfo)
{
    Unk_CameraFollowStartInfo info = (const Unk_CameraFollowStartInfo&)baseInfo;
    U32 screen = m_screenIndex;
    Unk_CameraConfigRef config = sub_074dce0(sub_0748060(screen), false);
    sub_0748420(sub_0748060(screen), false);   // result unused [V 0x2a85a8]
    Character* pPlayer = GetPlayer(screen);
    if (pPlayer == NULL)
    {
        Unk_CameraBlend blend;
        blend.m_time.m_value = 300;
        blend.m_curve = 2;
        return blend;
    }

    I32 ticks;
    if (config.m_p == &g_16378d0)
    {
        const Locator* pLoc = sub_028c9f0(screen);
        info.field_50 = true;
        ticks = 0;
        info.m_loc = *pLoc;
    }
    else
    {
        Locator loc;
        if (sub_028c980(screen, &loc))
        {
            info.field_50 = true;
            info.m_loc = loc;
        }
        ticks = 300;
    }
    sub_0742b10(info);   // result unused [V 0x2a8653]

    Process* pTarget = Unk_ProcessFromHandle(info.m_hTarget.m_pRec, info.m_hTarget.m_id);
    CameraStartInternal(pTarget, info.m_spawnerId, info.field_50 ? &info.m_loc : NULL, true, false,
                        info.field_54);

    if (!field_8724)
    {
        if (config.m_p == &g_158a270 || config.m_p == (const Unk_CameraConfig*)g_158a9b0
            || config.m_p == &g_158a1c0)
        {
            MaintainTargetPoint(sub_0510f10(UNK_AT(void*, pPlayer, 0x1090)));
            field_86f0 = true;
            ticks = (I32)(*(const float*)LookupPointer(0xcf42cf2b) * 300.0f);
        }
    }
    Unk_CameraBlend blend;
    blend.m_time.m_value = ticks;
    blend.m_curve = 2;
    return blend;
}

// @func 0x002a87b0
// Up axis.
Unk_Vec4 CameraControlFollow::vf_290()
{
    return Unk_Vec4(_mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
}

// @func 0x002a99c0
// 1.7 in tension mode 3, else 2.0, plus the non-negative value of slot +0xe0 of the player's
// +0x10b0 object.
float CameraControlFollow::sub_02a99c0()
{
    float base = sub_0649970() == 3 ? 1.7f : 2.0f;
    if (GetPlayer(m_screenIndex) == NULL)
        return base;
    float extra = CallFloatSlot(UNK_AT(void*, GetPlayer(m_screenIndex), 0x10b0), 0xe0);
    if (extra < 0.0f)
        extra = 0.0f;
    return base + extra;
}

// @func 0x002a9e80
// Selects the nine settings values by the tension mode (<= 1: +0x148 set, else +0x124 set).
// Elements 2/3 of the +0x124 set and 6/7 of the +0x148 set are swapped [V].
void CameraControlFollow::sub_02a9e80()
{
    const Unk_CameraFollowSettings& s = field_8150;
    if ((U32)sub_0649970() <= 1)
    {
        field_82e0[2] = s.field_148[2];
        field_82e0[3] = s.field_148[3];
        field_82e0[0] = s.field_148[0];
        field_82e0[1] = s.field_148[1];
        field_82e0[4] = s.field_148[4];
        field_82e0[5] = s.field_148[5];
        field_82e0[6] = s.field_148[7];
        field_82e0[7] = s.field_148[6];
        field_82e0[8] = s.field_148[8];
    }
    else
    {
        field_82e0[2] = s.field_124[3];
        field_82e0[3] = s.field_124[2];
        field_82e0[0] = s.field_124[0];
        field_82e0[1] = s.field_124[1];
        field_82e0[4] = s.field_124[4];
        field_82e0[5] = s.field_124[5];
        field_82e0[6] = s.field_124[6];
        field_82e0[7] = s.field_124[7];
        field_82e0[8] = s.field_124[8];
    }
}

// @func 0x002a9f70
// base + up * c.y + dir * (scale * c.x), c the +0x8440 curve value at t.
Unk_Vec4 CameraControlFollow::sub_02a9f70(const Unk_Vec4& base, const Unk_Vec4& dir, float t, float scale)
{
    Unk_Vec4 c = field_8440.sub_0754a00(t);
    Unk_Vec4 up = vf_290();
    __m128 side = _mm_mul_ps(_mm_mul_ps(_mm_set1_ps(scale), UnkV_Splat0(c.m)), dir.m);
    __m128 vert = _mm_add_ps(_mm_mul_ps(UnkV_Splat1(c.m), up.m), base.m);
    return Unk_Vec4(_mm_add_ps(vert, side));
}

// @func 0x002aa2b0
// Restart at a locator: CameraStartInternal with no spawner, field_8725 and field_8564.
void CameraControlFollow::sub_02aa2b0(Process* pTarget, const Locator* pLoc)
{
    CameraStartInternal(pTarget, 0, pLoc, field_8725, false, field_8564);
}

// @func 0x002aa2e0
void CameraControlFollow::vf_10(I64 delta, uintptr_t lo, uintptr_t hi)
{
    field_8440.sub_0753ef0(delta, lo, hi);
    CameraControl::vf_10(delta, lo, hi);
}

// @func 0x002aa320
// Critically damped spring (omega 2) of field_835c towards settings field_17c, or field_180
// when the player's move mode is 4 or the tension mode is above 1 and the player is not in
// state 0xa7eb9162; field_8358 is the velocity.  Constants [V 0x10c11f4..0x10c11fc].
void CameraControlFollow::sub_02aa320()
{
    bool tension = TensionModeAbove1();
    bool moveMode = sub_0472f90(&UNK_AT(U8, GetPlayer(m_screenIndex), 0x2528));
    bool inState = sub_0a7f180(GetPlayer(m_screenIndex), 0xa7eb9162);
    float target = ((moveMode || tension) && !inState) ? field_8150.field_180 : field_8150.field_17c;

    float dt = UNK_AT(float, g_156a480, 0x1c8);
    float x = 2.0f * dt;
    float decay = 1.0f / (1.0f + x + 0.48f * x * x + 0.235f * x * x * x);
    float change = field_835c - target;
    float temp = (field_8358 + 2.0f * change) * dt;
    field_8358 = (field_8358 - 2.0f * temp) * decay;
    field_835c = target + (change + temp) * decay;
}

// @func 0x002aa440
float CameraControlFollow::vf_2c0()
{
    return field_835c;
}

// @func 0x002ab7c0
Unk_Vec4 CameraControlFollow::vf_300()
{
    Unk_Vec4 v = vf_2f0();
    return Unk_Vec4(_mm_add_ps(v.m, field_8320.m));
}

// @func 0x002ab800
// Point 0x3a83fc57 of the target (handle dereferenced without checks) less the +0x8320 offset;
// kept in field_86e0.
Unk_Vec4 CameraControlFollow::vf_2f0()
{
    Process* pTarget = Unk_ProcessFromHandleNoCheck(field_d0.m_pRec);
    Unk_Vec4 p = ObjectPoint(pTarget, 0x3a83fc57);
    field_86e0 = Unk_Vec4(_mm_sub_ps(p.m, field_8320.m));
    return field_86e0;
}

// @func 0x002ab8b0
// Point 0x3a83fc57 of the target, kept in field_86d0.
Unk_Vec4 CameraControlFollow::vf_2f8()
{
    Process* pTarget = Unk_ProcessFromHandleNoCheck(field_d0.m_pRec);
    Unk_Vec4 p = ObjectPoint(pTarget, 0x3a83fc57);
    field_86d0 = p;
    return field_86d0;
}

// @func 0x002ab950
// Aim point of the target's player (sub_049c950), else zero.
Unk_Vec4 CameraControlFollow::vf_270()
{
    Process* pTarget = Unk_ProcessFromHandle(field_d0.m_pRec, field_d0.m_id);
    Process* pPlayer = sub_049c950(pTarget);
    if (pPlayer != NULL)
        return sub_0510f10(UNK_AT(void*, pPlayer, 0x1090));
    return Unk_Vec4(_mm_setzero_ps());
}

// @func 0x002ace60
float CameraControlFollow::vf_2e8()
{
    return 0.22f;
}

// @func 0x002ace70
// Default DC settings id: the screen's default-follow setting when set, else chosen from the
// player's state; with no player the setting (0) is returned.
StringId32 CameraControlFollow::vf_2b0()
{
    StringId32 id = sub_028c6d0(m_screenIndex);
    Character* pPlayer = GetPlayer(m_screenIndex);
    if (pPlayer == NULL)
        return id;
    bool tension = TensionModeAbove1();
    if (id != 0)
        return id;
    bool flag = field_8628;
    if (CallBoolSlot(pPlayer, 0x950))
        return 0x92676ecc;
    if (sub_04ab1d0(m_screenIndex))
        return 0x2ef69e33;
    if (sub_04a0870(GetPlayer(m_screenIndex)))
        return 0x25d7a833;
    if (field_8628 && !CallBoolSlot(GetPlayer(m_screenIndex), 0x3d0))
        return 0x5f3be7b9;
    return (flag || tension) ? 0x666d61d5 : 0x4fb5ecb8;
}

// @func 0x002ad1c0
// Name: assert function 'ReadSettingsFromDcAndSpawner' [string-evidence] (camera-control.h code).
EntitySpawner* CameraControlFollow::sub_02ad1c0(Unk_CameraFollowSettings* pOut, StringId32 dcId,
                                                StringId32 spawnerId)
{
    RECON_ASSERT(dcId != 0,
                 "dcSettingsId != INVALID_STRING_ID && \"A camera must always have some kind of valid DC "
                 "settings id! Make a default if you don't have one.\"",
                 kCameraControlHeader, "ReadSettingsFromDcAndSpawner", 0x89);
    const Unk_CameraFollowSettings* pSettings = (const Unk_CameraFollowSettings*)LookupPointer(dcId);
    RECON_ASSERT(pSettings, "pSettings", kCameraControlHeader, "ReadSettingsFromDcAndSpawner", 0x8b);
    *pOut = *pSettings;
    EntitySpawner* pSpawner = sub_07a0730(g_1524a70.field_48, spawnerId);
    vf_260(pOut, pSpawner);
    return pSpawner;
}

// @func 0x002ad5e0
void CameraControlFollow::vf_2a0(const Unk_Vec4& v)
{
    field_85d0 = v;
    field_85c0 = true;
}

// @func 0x002ae840
void CameraControlFollow::vf_1d0()
{
    field_85ec = UNK_AT(U32, g_156a480, 0x1c0);
}

// @func 0x002af500
// Clears the two flags and returns field_2d4.  The two up-axis calls have unused results [V].
float CameraControlFollow::vf_330()
{
    field_8705 = false;
    field_8706 = false;
    Unk_Vec4 a = vf_290();
    Unk_Vec4 b = vf_290();
    (void)a;
    (void)b;
    return field_2d4;
}

// @func 0x002b21b0
// With a player: true when its move mode is 4; otherwise false when sub_02b1340, else tension
// mode 3.  The state id read from the player is not used [V 0x2b21f9].
bool CameraControlFollow::vf_2d0()
{
    Character* pPlayer = GetPlayer(m_screenIndex);
    if (pPlayer == NULL)
        return false;
    if (sub_0472f90(&UNK_AT(U8, pPlayer, 0x2528)))
        return true;
    if (sub_02b1340())
        return false;
    sub_0a7f240(pPlayer);
    return sub_0649970() == 3;
}

// @func 0x002b2730
Unk_ProbeFilter28 CameraControlFollow::vf_288()
{
    Unk_ProbeFilter28 filter;
    filter.m_layers = 0x10609e;
    filter.field_08 = 0x2000;
    filter.field_10 = NULL;
    filter.field_18 = 0;
    filter.field_20 = 0;
    return filter;
}

// @func 0x002b28d0
// The target handle is live (no access hooks) and the +0x300 cast job is valid.
bool CameraControlFollow::vf_310()
{
    Unk_ProcessHandleRec* pRec = field_d0.m_pRec;
    if (pRec == NULL)
        return false;
    if (field_d0.m_id == 0)
        return false;
    Process* p = pRec->m_pProcess;
    if (p == NULL)
        return false;
    if (p->field_8c != field_d0.m_id)
        return false;
    return sub_0937210((Unk_CastJob*)m_job300.m_job);
}

// @func 0x002b2920
// 1 - clamp((|field_200 . up| - 0.5) / 0.4, 0, 1), written as a lerp from 1 to 0.
float CameraControlFollow::vf_278()
{
    Unk_Vec4 up = vf_290();
    float d = fabsf(_mm_cvtss_f32(UnkV_HSum3(_mm_mul_ps(field_200.m, up.m))));
    float t = (d - 0.5f) / 0.4f;
    t = t > 0.0f ? t : 0.0f;
    t = t < 1.0f ? t : 1.0f;
    float inv = 1.0f - t;
    return t * 0.0f + inv;
}

// @func 0x002b5410
// Event 0xb01c1f31: maintain the point given by the first parameter (or the empty value).
void CameraControlFollow::vf_78(Unk_Event* pEvent)
{
    if (pEvent->m_message == 0xb01c1f31)
    {
        const Unk_BoxedValue& param = pEvent->m_numParams > 0 ? pEvent->m_params[0] : g_17697c0;
        Unk_Vec4 point = *(const Unk_Vec4*)param.m_value;
        MaintainTargetPoint(point);
    }
    CameraControl::vf_78(pEvent);
}

// @func 0x002b5480
// @func 0x002b54c0 sym=_ZN19CameraControlFollowD0Ev
CameraControlFollow::~CameraControlFollow()
{
}
