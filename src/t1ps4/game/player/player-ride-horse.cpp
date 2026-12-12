// t1ps4/src/game/player/player-ride-horse.cpp (TU 493, 0x4c98f0..0x4ccb30, 46 functions; 39 here).
// Reconstruction by o55-gply-18.  Path from the unique source path string of the TU (also the
// __FILE__ of the assert in 0x4cbdc0).
//
// The player riding a horse: a move action controller (placeholder Unk_14bb070, named after its
// vtable; 0x1c0 bytes, factory 0x4c98f0, stored at player +0x1180 by player.cpp 0x49daa5)
// derived from MoveActionController (gamelib moveactioncontroller.cpp, TU 829;
// unk/gamelib-player.h), and the Player state "RideHorse" (record g_15ea998 registered as
// 'Player' / 'RideHorse', priority 5; state object Unk_PlayerRideHorse, 0x18 bytes, vtable
// 0x14bb180) on the Player state base of unk/game-player.h.  The controller keeps a process
// handle to the horse (+0x128) and hands the rider to horse.cpp (TU 648: 0x669710 mount with a
// mode, 0x667200 saddle joint locator).
//
// Player +0x1180 is the object game-player.h declares as Unk_Player1180 (player.cpp,
// player-collision.cpp call its slots +0x80 / +0x88 / +0x98): it is this controller (same
// vtable 0x14bb070 [V 0x49daa5]).  The layout stays file-local here (no other TU reads a field).
//
// Controller vtable 0x14bb070 (32 slots): D1 0x4c99e0, D0 0x4c9a40, 0x7f4b10 (base), relocate
// 0x4c9b80, 0x7f4b30 (base), 0x439ac0 (empty, other TU), then 0x4c9b90 .. 0x4cb550 (+0x30..+0xf8).
// State vtable 0x14bb180 (19 slots): D1 0x4cbd90, D0 0x4cbda0, OnEvent 0x4cbdc0, Enter 0x4cbf10,
// Exit 0x4cbf60, Update 0x4cbff0, Relocate 0xa7d4d0, +0x38 0x4cc370, +0x40 0x439c30 (TU 456),
// +0x48 0x444480 (TU 458), +0x50 0x4cc390, then the Player state base slots.
//
// Not reconstructed (claims released, UNRESOLVED):
//   0x4ca0d0 (3036 bytes, controller slot +0x58), 0x4cb5e0 (1251 bytes; starts the ride move
//            actions with a mode, called by slots +0x38..+0x50), 0x4cbad0 (704), 0x4cc510 (663),
//            0x4cc7b0 (810) (one caller each, outside the vtables; ValidatePointers users) and
//            0x4cbff0 (891 bytes, the state's Update): too large for this batch.
//   0x4cbf60 (state Exit): needs the aim settings g_15ea780 / Unk_AimSettings, file-local to
//            in-game-player-aim-settings.cpp (same proposal as player-prone.cpp: move them to a
//            header).
//
// Names with evidence: Player / RideHorse (state registration strings; the DB names of
// 0x4c99a0, 0x4cbd90 and 0x4cbda0 come from them), 'EventHandler' and 'IsFinite(posWs)' (assert
// text in 0x4cbdc0).  Other names are placeholders; roles [I].
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/process.h"          // Process, Unk_Event, Unk_ProcessFromHandle, sub_0a80bb0
#include "unk/process-handle.h"   // Unk_ProcessHandle
#include "unk/game-object.h"      // Character, NdGameObject, Unk_StateRecord, sub_001b9a0, sub_07dcc00
#include "unk/bound-frame.h"      // BoundFrame, Locator, RigidBodyHandle, UnkQ_Rotate
#include "unk/anim-layer.h"       // Unk_AnimData, sub_09fad80, sub_09fade0, sub_09fbd30, sub_09df4d0
#include "unk/script.h"           // StringToStringId, sub_0be8610, sub_0bbf120
#include "unk/startup.h"          // Unk_AllocContext
#include "unk/corelib-memory.h"   // sub_0c81190
#include "unk/ndlib-util.h"       // BoxedValue, sub_0becb40, sub_0bee120, sub_0bee140
#include "unk/game-ai.h"          // sub_049e590
#include "unk/game-vehicle.h"     // sub_0667200, sub_0669710 (horse.cpp)
#include "unk/game-player.h"      // Unk_PlayerStateBase, g_15f5110
#include "unk/gamelib-player.h"   // MoveActionController (moveactioncontroller.cpp, TU 829)

void* operator new(size_t size);

#define RIDE_HORSE_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/player/player-ride-horse.cpp"

#define UNK_VCALL(R, obj, off, ...) \
    ((R(*)(void*, ##__VA_ARGS__))((*(void***)(obj))[(off) / 8]))
#define UNK_AT(T, p, off) (*(T*)((U8*)(p) + (off)))

// The handle of a process (NULL handle for NULL).  INFERRED inline helper [V 0x4cb3f0].
static inline void Unk_SetHandle(Unk_ProcessHandle& h, Process* p)
{
    Unk_ProcessHandleRec* pRec = NULL;
    U32 id = 0;
    if (p != NULL) {
        pRec = p->m_pHandle;
        id = p->field_8c;
    }
    h.m_pRec = pRec;
    h.m_id = id;
}

// The current anim state instance of an object's base layer, NULL along the way.  INFERRED
// inline helper (the same chain is inlined in 0x4cae20, 0x4cb100, 0x4cb420, 0x4cc390).
static inline const Unk_AnimStateInstance* Unk_CurrentInstance(NdGameObject* pObj)
{
    if (pObj == NULL)
        return NULL;
    void* pAnim = sub_07dcc00(pObj);
    if (pAnim == NULL)
        return NULL;
    void* pLayer = sub_09fade0(pAnim);
    if (pLayer == NULL)
        return NULL;
    return sub_09fbd30((const Unk_AnimStateLayer*)pLayer);
}

// x, y and z are finite (exponent not all ones) [V 0x4cbe15].
static inline bool Unk_IsFinite(const Unk_Vec4& v)
{
    const __m128 inf = _mm_castsi128_ps(_mm_set1_epi32(0x7f800000));
    const __m128 xyz = _mm_permute_ps(v.m, 0xa4);
    return _mm_movemask_ps(_mm_cmpeq_ps(_mm_and_ps(xyz, inf), inf)) == 0;
}

// ---------------------------------------------------------------------------
// The ride-horse move action controller.  Fields by offset; roles [I].
// ---------------------------------------------------------------------------
class Unk_14bb070 : public MoveActionController
{
public:
    Unk_14bb070()
    {
        m_hHorse.m_pRec = NULL;
        m_hHorse.m_id = 0;
        m_138 = 0;
        m_140 = false;
        m_150 = Unk_Vec4(_mm_setzero_ps());
        m_160 = false;
        m_161 = false;
        m_178 = true;
        m_1a0 = false;
        m_1b0 = -2.0f;
        m_168[0] = 0xb2e838a0;
        m_168[1] = 0x1f0da65c;
        m_164 = 0;
    }
    virtual ~Unk_14bb070();
    virtual void     vf_18(intptr_t delta, uintptr_t lo, uintptr_t hi);
    virtual void     vf_30();                                 // +0x30
    virtual bool     vf_38();                                 // +0x38 mount (spawning the horse if needed)
    virtual bool     vf_40();                                 // +0x40
    virtual bool     vf_48(Process* pHorse, I32 mode);        // +0x48
    virtual bool     vf_50(Process* pHorse, I32 mode);        // +0x50
    virtual void     vf_58();                                 // +0x58 0x4ca0d0 (not reconstructed; signature UNRESOLVED)
    virtual void     vf_60();                                 // +0x60
    virtual bool     vf_68();                                 // +0x68
    virtual void     vf_70();                                 // +0x70
    virtual void     vf_78();                                 // +0x78
    virtual bool     vf_80();                                 // +0x80
    virtual Process* vf_88();                                 // +0x88 the horse
    virtual bool     vf_90();                                 // +0x90
    virtual bool     vf_98();                                 // +0x98
    virtual bool     vf_a0();                                 // +0xa0
    virtual bool     vf_a8();                                 // +0xa8
    virtual I32      vf_b0();                                 // +0xb0
    virtual void     vf_b8(bool keepRot);                     // +0xb8
    virtual void     vf_c0();                                 // +0xc0
    virtual void     vf_c8(StringId32 id, bool suffix);       // +0xc8
    virtual bool     vf_d0();                                 // +0xd0
    virtual bool     vf_d8();                                 // +0xd8 (32-bit 0; type UNRESOLVED)
    virtual const Unk_Vec4* vf_e0();                          // +0xe0
    virtual void     vf_e8(Process* pHorse);                  // +0xe8
    virtual U32      vf_f0();                                 // +0xf0
    virtual Unk_Vec4 vf_f8();                                 // +0xf8

    bool sub_04cb5e0(I32 mode);   // 0x4cb5e0 (not reconstructed)

    Unk_ProcessHandle m_hHorse;   // +0x128 [V ctor, 0x4cb3f0] the horse
    U32        m_138;             // +0x138 [V] ride phase (0..5) [I]
    StringId32 m_13c;             // +0x13c [V 0x4cb38a]
    bool       m_140;             // +0x140 [V ctor, 0x4cb0d0]
    U8         pad_141[3];
    I32        m_144;             // +0x144 [V 0x4ca025] mode handed to the horse
    U8         pad_148[8];
    Unk_Vec4   m_150;             // +0x150 [V ctor, 0x4cae01] rider joint offset from the saddle
    bool       m_160;             // +0x160 [V ctor, 0x4caf36]
    bool       m_161;             // +0x161 [V ctor: one 16-bit store with +0x160]
    U8         pad_162[2];
    U8         m_164;             // +0x164 [V ctor; 2 from event 0x755eca68] selects m_170 over m_168
    StringId32 m_168[2];          // +0x168 [V ctor] ids returned by vf_f0
    StringId32 m_170[2];          // +0x170 [V 0x4cbed2] ids from event 0x755eca68
    bool       m_178;             // +0x178 [V ctor] true
    U8         pad_179[7];
    Unk_Vec4   m_180;             // +0x180 [V 0x4cb288] blend-from position
    Unk_Vec4   m_190;             // +0x190 [V 0x4cb2d3] blend-from rotation
    bool       m_1a0;             // +0x1a0 [V ctor, 0x4cb318] blending from m_180 / m_190
    U8         pad_1a1[0xf];
    float      m_1b0;             // +0x1b0 [V ctor] 0xc0000000 (-2.0; type [I])
    U8         pad_1b4[0xc];
};
static_assert(offsetof(Unk_14bb070, m_hHorse) == 0x128, "Unk_14bb070 layout");
static_assert(offsetof(Unk_14bb070, m_1b0) == 0x1b0, "Unk_14bb070 layout");
static_assert(sizeof(Unk_14bb070) == 0x1c0, "Unk_14bb070 size");

static inline Unk_14bb070* Unk_RideHorseCtrl(Process* pPlayer)   // player +0x1180 [V 0x4cbdf0]
{
    return UNK_AT(Unk_14bb070*, pPlayer, 0x1180);
}

// ---------------------------------------------------------------------------
// The Player state "RideHorse" (0x18 bytes [V 0x4c99a9]: no members of its own).
// ---------------------------------------------------------------------------
class Unk_PlayerRideHorse : public Unk_PlayerStateBase
{
public:
    virtual ~Unk_PlayerRideHorse();
    virtual void     OnEvent(Unk_Event* pEvent);   // +0x10
    virtual void     Enter();                      // +0x18
    virtual void     Exit();                       // +0x20 0x4cbf60 (not reconstructed)
    virtual void     Update();                     // +0x28 0x4cbff0 (not reconstructed)
    virtual void     vf_38();                      // +0x38
    virtual Unk_Vec4 vf_50();                      // +0x50 rider position [I]

    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);
};

// Unused static of this TU (written 0 by the static initialiser before the registration
// [V 0x4ccaf2]; no other reference).  Type UNRESOLVED: INFERRED a 32-bit member set by a
// constructor, which keeps the store in the initialiser.
static struct Unk_15ea990
{
    U32 m_00;
    Unk_15ea990() : m_00(0) {}
} g_15ea990;

Unk_StateRecord g_15ea998;   // state record 'Player' / 'RideHorse' [N registration 0x4ccb12]

// @func 0x004c98f0
// Factory of the controller (called by player.cpp 0x49d6b0, which stores it at player +0x1180).
Unk_14bb070* sub_04c98f0()
{
    return new Unk_14bb070;
}

// @func 0x004c99a0 sym=_ZN19Unk_PlayerRideHorse12StateFactoryEPK15Unk_StateRecordPv
Unk_ProcessStateObj* Unk_PlayerRideHorse::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Unk_PlayerRideHorse* s = new Unk_PlayerRideHorse;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x004c99d0
// Request the RideHorse state on p (no callers or references found).
bool sub_04c99d0(Process* p)
{
    return sub_0a802a0(p, &g_15ea998);
}

Process* sub_04cb560(const Unk_ProcessHandle* pHandle);

// @func 0x004c99e0 sym=_ZN11Unk_14bb070D1Ev
// Kills the horse process when it is still alive.
Unk_14bb070::~Unk_14bb070()
{
    if (sub_04cb560(&m_hHorse) != NULL)
        sub_0a7f5b0(sub_04cb560(&m_hHorse));
}

// @func 0x004c9a40 sym=_ZN11Unk_14bb070D0Ev

// @func 0x004c9b80
void Unk_14bb070::vf_18(intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    MoveActionController::vf_18(delta, lo, hi);
}

// @func 0x004c9b90
// Loads the script module of symbol 0x71eea63a (context 0x12, waiting), touches its look record,
// then mounts (slot +0x38).
void Unk_14bb070::vf_30()
{
    Unk_AllocContext ctx;
    ctx.field_00 = 0x12;
    sub_0bbf120(0x71eea63a, &ctx);
    if (sub_0bee120(0x71eea63a) != NULL)
        sub_0bee140();   // UNRESOLVED: the original passes the look record (see unk/ndlib-util.h)
    vf_38();
}

// @func 0x004c9be0
// Spawns the horse (type 0x728ba795, look 0x71eea63a, under the process manager's default tree)
// when the handle is dead, then mounts the player with mode 0 at the player's locator.
bool Unk_14bb070::vf_38()
{
    Process* pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
    if (pHorse == NULL) {
        Unk_SpawnInfo_14ed1f0 info(0x728ba795);
        info.field_58 = NULL;
        info.field_60 = 0x71eea63a;
        info.field_10 = g_1769bb0.field_c0;
        info.field_28 = NULL;
        pHorse = sub_0a80bb0(&info, NULL);
        if (pHorse == NULL)
            return false;
        m_hHorse.m_pRec = pHorse->m_pHandle;
        m_hHorse.m_id = pHorse->field_8c;
    }
    m_144 = 0;
    sub_0669710(pHorse, m_pOwner, 0);
    static_cast<NdLocatableObject*>(pHorse)->sub_07cdd90(m_pOwner->m_boundFrame.GetLocatorWs());
    return sub_04cb5e0(0);
}

// @func 0x004c9d50
// Mounts the live horse from its side: mode 2 when the player-to-horse direction points along
// the horse's X axis, else 1.
bool Unk_14bb070::vf_40()
{
    Process* pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
    if (pHorse == NULL)
        return false;
    NdLocatableObject* pHorseObj = static_cast<NdLocatableObject*>(pHorse);
    const __m128 horsePos = pHorseObj->m_boundFrame.GetLocatorWs().m_pos.m;
    const __m128 d = _mm_sub_ps(horsePos, m_pOwner->m_boundFrame.GetLocatorWs().m_pos.m);
    const __m128 dir = UnkV_NormalizeOr(d, UnkV_Dot3(d, d), _mm_set_ss(1.0f));
    pHorseObj->m_boundFrame.GetLocatorWs();   // result unused [V 0x4c9e92]
    const __m128 q = pHorseObj->m_boundFrame.GetLocatorWs().m_rot.m;
    // X axis of q: (1 - 2(yy + zz), 2(xy + wz), 2(xz - wy)).
    const __m128 x = UnkV_Splat0(q), y = UnkV_Splat1(q), z = UnkV_Splat2(q), w = UnkV_Splat3(q);
    const __m128 sq = _mm_mul_ps(q, q);
    const __m128 a = _mm_sub_ps(_mm_setzero_ps(), _mm_add_ps(UnkV_Splat1(sq), UnkV_Splat2(sq)));
    const __m128 b = _mm_add_ps(_mm_mul_ps(x, y), _mm_mul_ps(w, z));
    const __m128 c = _mm_sub_ps(_mm_mul_ps(x, z), _mm_mul_ps(w, y));
    __m128 axis = _mm_unpackhi_ps(_mm_unpackhi_ps(a, c), b);
    axis = _mm_add_ps(_mm_add_ps(axis, axis), _mm_set_ss(1.0f));
    const float dot = _mm_cvtss_f32(UnkV_HSum3(_mm_mul_ps(axis, dir)));
    const I32 mode = (dot <= 0.0f) ? 1 : 2;
    m_hHorse.m_pRec = pHorse->m_pHandle;
    m_hHorse.m_id = pHorse->field_8c;
    m_144 = 0;
    sub_0669710(pHorse, m_pOwner, 0);
    return sub_04cb5e0(mode);
}

// @func 0x004c9f90
// Remounts with a mode (2 becomes 0) on pHorse, or on the live horse of the handle when NULL.
bool Unk_14bb070::vf_48(Process* pHorse, I32 mode)
{
    const I32 m = mode != 2 ? mode : 0;
    if (pHorse == NULL) {
        pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
        if (pHorse == NULL)
            return false;
    }
    m_144 = m;
    sub_0669710(pHorse, m_pOwner, m);
    return sub_04cb5e0(0);
}

// @func 0x004ca070
// Takes pHorse as the horse and mounts with a mode (2 becomes 0).
bool Unk_14bb070::vf_50(Process* pHorse, I32 mode)
{
    if (mode == 2)
        mode = 0;
    if (pHorse == NULL)
        return false;
    m_hHorse.m_pRec = pHorse->m_pHandle;
    m_hHorse.m_id = pHorse->field_8c;
    m_144 = mode;
    sub_0669710(pHorse, m_pOwner, mode);
    return sub_04cb5e0(0);
}

// @func 0x004cacb0
// m_150 = position of the player's joint (0xb42df599 when sub_049e590, else 0x81dc7b7e) moved by
// a fixed offset in the joint's frame, relative to the horse's saddle joint.
void Unk_14bb070::vf_60()
{
    Process* pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
    if (pHorse == NULL)
        return;
    Unk_AnimData* pData = UNK_AT(Unk_AnimData*, sub_07dcc00(m_pOwner), 0x18);
    const StringId32 joint = sub_049e590(m_pOwner) ? 0xb42df599 : 0x81dc7b7e;
    const Unk_Vec4* pJoint = sub_09f6a80(&pData->m_28, pData->FindJointIndex(joint));
    // Offset (-0.031, -0.025, 0.017), w lane -0.025 as in the constant pool [V 0x10e20d0].
    const __m128 off = _mm_setr_ps(-0.031f, -0.025f, 0.017f, -0.025f);
    const __m128 pos = _mm_add_ps(UnkQ_Rotate(pJoint[1].m, off), pJoint[0].m);
    const Locator saddle = sub_0667200(pHorse, 0);
    m_150.m = _mm_sub_ps(pos, saddle.m_pos.m);
}

// @func 0x004cae20
// In phase 3: true once the anim state 0x8f5a0c5 / 0xb378770 is past phase 0.8.  Also true in
// phase 5.
bool Unk_14bb070::vf_68()
{
    if (vf_a8()) {
        const Unk_AnimStateInstance* pInst = Unk_CurrentInstance(m_pOwner);
        if (pInst != NULL) {
            const U32 id = pInst->sub_09e2b40();
            if ((id == 0x8f5a0c5 || id == 0xb378770) && pInst->sub_09e2e50() > 0.8f)
                return true;
        }
    }
    return m_138 == 5;
}

// @func 0x004caeb0
// Applies the rider locator (slot +0xb8) in phase 2, and in phase 3 unless the base layer has
// exactly one instance.
void Unk_14bb070::vf_70()
{
    const U32 phase = m_138;
    if (phase != 2) {
        if (phase != 3)
            return;
        if (m_pOwner != NULL) {
            void* pAnim = sub_07dcc00(m_pOwner);
            if (pAnim != NULL) {
                void* pLayer = sub_09fade0(pAnim);
                if (pLayer != NULL && sub_09fbc70((const Unk_AnimStateLayer*)pLayer) == 1)
                    return;
            }
        }
    }
    vf_b8(false);
}

// @func 0x004caf20
void Unk_14bb070::vf_78()
{
    if (vf_90())
        m_160 = true;
}

// @func 0x004caf50
bool Unk_14bb070::vf_80()
{
    return m_138 != 0 && vf_88() != NULL;
}

// @func 0x004caf80
Process* Unk_14bb070::vf_88()
{
    return Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
}

// @func 0x004cb010
// Not after vf_78 latched m_160; with a live horse: phase 2, or the player in state 0xbc9990a7.
bool Unk_14bb070::vf_90()
{
    if (m_160)
        return false;
    if (Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id) == NULL)
        return false;
    if (m_138 == 2)
        return true;
    return sub_0a7f180(m_pOwner, 0xbc9990a7);
}

// @func 0x004cb0d0
bool Unk_14bb070::vf_98()
{
    return m_140;
}

// @func 0x004cb0e0
bool Unk_14bb070::vf_a0()
{
    return m_138 == 1;
}

// @func 0x004cb0f0
bool Unk_14bb070::vf_a8()
{
    return m_138 == 3;
}

// @func 0x004cb100
// Side of the player's current anim state: -1 for 0xe0396cbc / 0x8f5a0c5, 1 for 0xb378770 /
// 0x245a35b1, else 0.
I32 Unk_14bb070::vf_b0()
{
    const Unk_AnimStateInstance* pInst = Unk_CurrentInstance(m_pOwner);
    if (pInst == NULL)
        return 0;
    switch (pInst->sub_09e2b40()) {
    case 0xe0396cbc:
    case 0x8f5a0c5:
        return -1;
    case 0xb378770:
    case 0x245a35b1:
        return 1;
    }
    return 0;
}

// @func 0x004cb180
// Puts the player at the horse's saddle locator (keeping the player's rotation when keepRot),
// blended from m_180 / m_190 by the base layer's blend while m_1a0 is set (cleared below 0.01).
void Unk_14bb070::vf_b8(bool keepRot)
{
    Process* pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
    if (pHorse == NULL)
        return;
    Locator loc = sub_0667200(pHorse, m_144);
    if (keepRot)
        loc.m_rot = m_pOwner->m_boundFrame.GetLocatorWs().m_rot;
    if (m_1a0) {
        const float blend = sub_09df4d0(sub_09fad80(sub_07dcc00(m_pOwner)), 8, 0);
        const __m128 t = _mm_set1_ps(blend);
        Locator out;
        out.m_pos.m = _mm_add_ps(loc.m_pos.m, _mm_mul_ps(t, _mm_sub_ps(m_180.m, loc.m_pos.m)));
        out.m_rot = sub_0cd19b0(loc.m_rot, m_190, Unk_Vec4(t));
        m_pOwner->sub_07cdd90(out);
        if (0.01f > blend)
            m_1a0 = false;
    } else {
        m_pOwner->sub_07cdd90(loc);
    }
}

// @func 0x004cb350
void Unk_14bb070::vf_c0()
{
    m_140 = false;
}

// @func 0x004cb360
// m_13c = id (0x4fc20560 when 0), continued with "-b" when suffix.
void Unk_14bb070::vf_c8(StringId32 id, bool suffix)
{
    StringId32 v = id != 0 ? id : 0x4fc20560;
    if (suffix)
        v = sub_0be8610(v, "-b", true);
    m_13c = v;
}

// @func 0x004cb3a0
bool Unk_14bb070::vf_d0()
{
    if (g_15f5110[0x1f8] != 0)
        return vf_80();
    return false;
}

// @func 0x004cb3d0
bool Unk_14bb070::vf_d8()
{
    return false;
}

// @func 0x004cb3e0
const Unk_Vec4* Unk_14bb070::vf_e0()
{
    return &m_150;
}

// @func 0x004cb3f0
void Unk_14bb070::vf_e8(Process* pHorse)
{
    Unk_SetHandle(m_hHorse, pHorse);
}

// @func 0x004cb420
// With a live horse: one of the ids m_168 (m_170 after event 0x755eca68), the second when the
// horse's +0x3e8 is above 3; 0 while the anim state 0x8f5a0c5 / 0xb378770 is at phase 0.75 or
// later, or (without such a state) in phase 5.
U32 Unk_14bb070::vf_f0()
{
    Process* pHorse = Unk_ProcessFromHandle(m_hHorse.m_pRec, m_hHorse.m_id);
    if (pHorse == NULL)
        return 0;
    const Unk_AnimStateInstance* pInst = Unk_CurrentInstance(m_pOwner);
    U32 id = 0;
    if (pInst != NULL)
        id = pInst->sub_09e2b40();
    if (pInst != NULL && (id == 0x8f5a0c5 || id == 0xb378770)) {
        if (!(0.75f > pInst->sub_09e2e50()))
            return 0;
    } else if (m_138 == 5) {
        return 0;
    }
    const StringId32* pIds = m_164 != 0 ? m_170 : m_168;
    if (UNK_AT(I32, pHorse, 0x3e8) > 3)
        pIds++;
    return *pIds;
}

// @func 0x004cb550
// Rider offset (0, 0.5, 0, 0.5) [V 0x10e20e0].
Unk_Vec4 Unk_14bb070::vf_f8()
{
    return Unk_Vec4(_mm_setr_ps(0.0f, 0.5f, 0.0f, 0.5f));
}

// @func 0x004cb560
// The process of a handle (access-checked), NULL when dead.
Process* sub_04cb560(const Unk_ProcessHandle* pHandle)
{
    return Unk_ProcessFromHandle(pHandle->m_pRec, pHandle->m_id);
}

// @func 0x004cbd90 sym=_ZN19Unk_PlayerRideHorseD1Ev
Unk_PlayerRideHorse::~Unk_PlayerRideHorse()
{
}

// @func 0x004cbda0 sym=_ZN19Unk_PlayerRideHorseD0Ev

// @func 0x004cbdc0
// Event 0x755eca68 with one parameter: a pair of ids replacing the controller's m_168 (m_164 =
// 2).  Event 0x9e2c1d8f: when the controller has an id (slot +0xf0), the response is a boxed
// vector (type 0xa) holding the rider position (slot +0x50).  Others go to the Player state base.
void Unk_PlayerRideHorse::OnEvent(Unk_Event* pEvent)
{
    Process* pPlayer = m_pOwner;
    switch (pEvent->m_message) {
    case 0x755eca68:
        if (pEvent->m_numParams == 1) {
            const U32* pIds = (const U32*)Unk_AsBoxed(&pEvent->m_params[0])->GetPointer();
            if (pIds != NULL) {
                Unk_14bb070* pCtrl = Unk_RideHorseCtrl(pPlayer);
                if (pCtrl != NULL) {
                    pCtrl->m_170[0] = pIds[0];
                    pCtrl->m_170[1] = pIds[1];
                    pCtrl->m_164 = 2;
                }
            }
        }
        return;
    case 0x9e2c1d8f:
        if (Unk_RideHorseCtrl(pPlayer)->vf_f0() != 0) {
            Unk_Vec4 posWs = vf_50();
            RECON_ASSERT(Unk_IsFinite(posWs), "IsFinite(posWs)", RIDE_HORSE_FILE, "EventHandler", 0x436);
            Unk_AllocContext ctx;
            ctx.field_00 = 0xb;
            Unk_Vec4* pPos = (Unk_Vec4*)sub_0c81190(0x10, &ctx);
            *pPos = posWs;
            Unk_BoxedValue v;
            v.m_type = 0xa;
            sub_0becb40((void**)&v.m_value, pPos);
            pEvent->m_response = v;
        }
        return;
    }
    Unk_PlayerStateBase::OnEvent(pEvent);
}

// @func 0x004cbf10
// Clears the rigid body handle at +0x50 of the object returned by slot +0x178 (argument 0) of
// the player's +0x10c8 object.  Roles UNRESOLVED.
void Unk_PlayerRideHorse::Enter()
{
    void* p10c8 = UNK_AT(void*, m_pOwner, 0x10c8);
    void* pObj = UNK_VCALL(void*, p10c8, 0x178, U32)(p10c8, 0);
    RigidBodyHandle h;
    sub_0a6dec0(&h, NULL);
    // Only the body and the id are copied (+0x5c is left alone) [V 0x4cbf40].
    RigidBodyHandle& dst = UNK_AT(RigidBodyHandle, pObj, 0x50);
    dst.m_id = h.m_id;
    dst.m_pBody = h.m_pBody;
}

// @func 0x004cc370
// Controller slot +0x70.
void Unk_PlayerRideHorse::vf_38()
{
    Unk_RideHorseCtrl(m_pOwner)->vf_70();
}

// @func 0x004cc390
// The player's position plus the controller's rider offset; while the anim state 0x245a35b1 /
// 0xe0396cbc runs, blended from the player's point 0xb7483642 (player slot +0x258) by its phase.
Unk_Vec4 Unk_PlayerRideHorse::vf_50()
{
    NdGameObject* pPlayer = (NdGameObject*)m_pOwner;
    Unk_14bb070* pCtrl = Unk_RideHorseCtrl(pPlayer);
    if (pCtrl == NULL)
        return pPlayer->m_boundFrame.GetLocatorWs().m_pos;
    const Unk_AnimStateInstance* pInst = Unk_CurrentInstance(pCtrl->m_pOwner);
    if (pInst != NULL) {
        const U32 id = pInst->sub_09e2b40();
        if (id == 0x245a35b1 || id == 0xe0396cbc) {
            const float phase = pInst->sub_09e2e50();
            if (phase >= 0.0f) {
                const Unk_Vec4 from = ((Unk_Vec4(*)(void*, U32))((*(void***)pPlayer)[0x258 / 8]))(pPlayer, 0xb7483642);
                const __m128 pos = pPlayer->m_boundFrame.GetLocatorWs().m_pos.m;
                const __m128 to = _mm_add_ps(pos, pCtrl->vf_f8().m);
                return Unk_Vec4(_mm_add_ps(from.m, _mm_mul_ps(_mm_set1_ps(phase), _mm_sub_ps(to, from.m))));
            }
        }
    }
    const __m128 pos = pPlayer->m_boundFrame.GetLocatorWs().m_pos.m;
    return Unk_Vec4(_mm_add_ps(pos, pCtrl->vf_f8().m));
}

// @func 0x004ccae0 sym=_GLOBAL__sub_I_player_ride_horse.cpp
static void RegisterStates()
{
    sub_001b9a0(&g_15ea998, "Player", "RideHorse", Unk_PlayerRideHorse::StateFactory,
                StringToStringId("RideHorse", true), 5);
}
static struct Unk_Init493 { Unk_Init493() { RegisterStates(); } } s_init493;
