// t1ps4/src/game/player/player-throw-object.cpp (TU 487, 0x4ba6b0..0x4c0349, 40 functions; 29 here).
// Reconstruction by o55-gply-19.  Path from the unique source path string of the TU (also the
// __FILE__ of the assert in SpawnThrowObject 0x4bd4d0).
//
// The player throwing an object (brick, bottle, grenade [I]): a move action controller
// (placeholder Unk_14ba6f0, named after its vtable; 0x750 bytes, factory 0x4ba6b0, one caller in
// player.cpp 0x49d6b0) derived from MoveActionController (gamelib moveactioncontroller.cpp, TU 829;
// unk/gamelib-player.h), and the Player state "ThrowObject" (record g_15ea8c0 registered as
// 'Player' / 'ThrowObject', priority 6; state object Unk_PlayerThrowObject, 0x20 bytes, vtable
// 0x14ba7c0) on the Player state base of unk/game-player.h.  The controller embeds a throw arc
// (throw-arc.cpp, Unk_ThrowArc) at +0x130 and the TU 469 object Unk_476f30 at +0x3a0, keeps the
// thrown process in a handle at +0x550 and two cast jobs at +0x580 / +0x650.
//
// The controller layout is file-local (only this TU touches its fields).
//
// Controller vtable 0x14ba6f0 (24 slots): D1 0x4ba7b0, D0 0x4ba810, +0x10 0x4ba870, +0x18 0x4ba8a0
// (relocate), +0x20 0x7f4b30 (base), +0x28 0x439ac0 (empty, other TU), then 0x4ba8b0 .. 0x4bc370
// (+0x30 .. +0xb8).
// State vtable 0x14ba7c0 (19 slots): D1 0x4c0030, D0 0x4c0040, OnEvent 0x54e610 (base), Enter
// 0x4c0060, Exit 0x4c0110, Update 0x4c0170, Relocate 0xa7d4d0, +0x38 0x439c20, +0x40 0x439c30,
// +0x48 0x4c0240, +0x50..+0x88 the Player state base slots, +0x90 0x4c0260.
//
// Not reconstructed (claims released, UNRESOLVED):
//   0x4baa20 (2353 bytes, slot +0x40), 0x4bb360 (2271, slot +0x48), 0x4bbcc0 (619, slot +0x58),
//   0x4bc130 (411, slot +0xa0; sends event 0x271af020 through sub_0a71ca0), 0x4bc3c0 (4368),
//   SpawnThrowObject 0x4bd4d0 (1063), 0x4bd900 (2813), 0x4be400 (340), 0x4be560 (3982),
//   0x4bf4f0 (2383), 0x4bfe40 (487): too large for this batch, or they need the event-send
//   interface (sub_0a71ca0) and the static handle list g_15ea830 / g_15ea840 declared first.
//
// Names with evidence: Player / ThrowObject (state registration strings; the DB names of
// 0x4ba770, 0x4c0030 and 0x4c0040 come from them).  Other names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/process.h"          // Process, Unk_ProcessFromHandle, sub_0a7f240, sub_0a7f280, sub_0a7f5c0
#include "unk/game-object.h"      // Unk_ProcessStateObj, Unk_StateRecord, sub_001b9a0, sub_07dcc00, g_16970f0
#include "unk/bound-frame.h"      // BoundFrame
#include "unk/anim-layer.h"       // sub_09fad80, sub_09fbd50, sub_09cd890, Unk_AnimTrack
#include "unk/camera.h"           // sub_028c7d0, g_158a780, CameraControl
#include "unk/ndlib-util.h"       // StringToStringId
#include "unk/game-ai.h"          // sub_06c0f30, sub_06c1220
#include "unk/game-player.h"      // Unk_PlayerStateBase, Unk_ThrowArc, Unk_476f30, g_15ea8c0, sub_0534fe0
#include "unk/gamelib-player.h"   // MoveActionController, sub_07be4e0
#include "unk/ndphys.h"           // sub_0936f00

void* operator new(size_t size);

#define UNK_VCALL(R, obj, off, ...) \
    ((R(*)(void*, ##__VA_ARGS__))((*(void***)(obj))[(off) / 8]))
#define UNK_AT(T, p, off) (*(T*)((U8*)(p) + (off)))

// Cast-job members: constructed by the controller's implicit constructor, destroyed by its
// destructor body (sub_0927c10) [V 0x4ba728, 0x4ba734, 0x4ba7ce, 0x4ba7da].  File-local.
struct Unk_SphereCastJobMember
{
    Unk_SphereCastJobMember() { sub_0936f00((Unk_CastJob*)m_job); }
    U8 m_job[0xd0];
};
struct Unk_RayCastJobMember
{
    Unk_RayCastJobMember() { sub_0935bc0((Unk_CastJob*)m_job); }
    U8 m_job[0xd0];
};

// ---------------------------------------------------------------------------
// The throw-object move action controller (0x750 bytes [V 0x4ba6b6]).  No user constructor: the
// factory value-initialises it (memset, then the implicit constructor) [V 0x4ba6cd].
// ---------------------------------------------------------------------------
class Unk_14ba6f0 : public MoveActionController
{
public:
    virtual ~Unk_14ba6f0();
    virtual void     vf_10(Character* pOwner, PlayerMoveSequencer* pSequencer);   // +0x10
    virtual void     vf_18(intptr_t delta, uintptr_t lo, uintptr_t hi);          // +0x18
    virtual bool     vf_30();      // +0x30
    virtual bool     vf_38();      // +0x38
    virtual void     vf_40();      // +0x40 0x4baa20 (not reconstructed; signature UNRESOLVED)
    virtual void     vf_48();      // +0x48 0x4bb360 (not reconstructed; signature UNRESOLVED)
    virtual void     vf_50();      // +0x50
    virtual void     vf_58();      // +0x58 0x4bbcc0 (not reconstructed)
    virtual Unk_Vec4 vf_60();      // +0x60
    virtual bool     vf_68();      // +0x68
    virtual bool     vf_70();      // +0x70
    virtual bool     vf_78();      // +0x78
    virtual bool     vf_80();      // +0x80
    virtual bool     vf_88();      // +0x88
    virtual void     vf_90();      // +0x90
    virtual void     vf_98();      // +0x98
    virtual void     vf_a0();      // +0xa0 0x4bc130 (not reconstructed)
    virtual void     vf_a8();      // +0xa8
    virtual void     vf_b0();      // +0xb0
    virtual void     vf_b8();      // +0xb8

    U64                     pad_128;
    Unk_ThrowArc            m_arc;       // +0x130 [V 0x4ba6ef]
    Unk_476f30              m_3a0;       // +0x3a0 [V 0x4ba6fb]
    bool                    m_4c0;       // +0x4c0 [V 0x4bbf90]
    bool                    m_4c1;       // +0x4c1 [V] set by slot +0xa8, cleared by +0x10 / +0xb0
    bool                    m_4c2;       // +0x4c2 [V 0x4bbcda] (slot +0x58, not reconstructed)
    bool                    m_4c3;       // +0x4c3 [V] cleared by +0x10 / +0x90 / +0x98
    bool                    m_4c4;       // +0x4c4 [V 0x4bbd4d] (slot +0x58, not reconstructed)
    bool                    m_4c5;       // +0x4c5 [V] cleared by +0x10 / +0xb0
    U8                      pad_4c6[0x2a];
    BoundFrame              m_4f0;       // +0x4f0 [V 0x4ba707]
    Unk_ProcessHandleRec*   m_550 = NULL;   // +0x550 [V 0x4ba713] handle of the thrown process [I]
    U32                     m_558 = 0;      // +0x558 [V 0x4ba71e]
    U32                     pad_55c;
    U8                      m_560[0x20]; // +0x560 [V 0x4bbf09] locator (slot +0x58)
    Unk_SphereCastJobMember m_580;       // +0x580 [V 0x4ba728]
    Unk_RayCastJobMember    m_650;       // +0x650 [V 0x4ba734]
    Unk_AnimTrack           m_720;       // +0x720 [V 0x4ba740..0x4ba755]
    U64                     m_740 = 0;   // +0x740 [V 0x4ba75a]
    U64                     pad_748;
};
static_assert(offsetof(Unk_14ba6f0, m_arc) == 0x130, "Unk_14ba6f0 layout");
static_assert(offsetof(Unk_14ba6f0, m_4c0) == 0x4c0, "Unk_14ba6f0 layout");
static_assert(offsetof(Unk_14ba6f0, m_550) == 0x550, "Unk_14ba6f0 layout");
static_assert(offsetof(Unk_14ba6f0, m_720) == 0x720, "Unk_14ba6f0 layout");
static_assert(sizeof(Unk_14ba6f0) == 0x750, "Unk_14ba6f0 size");

// ---------------------------------------------------------------------------
// The Player state "ThrowObject" (0x20 bytes [V 0x4ba779]).
// ---------------------------------------------------------------------------
class Unk_PlayerThrowObject : public Unk_PlayerStateBase
{
public:
    virtual ~Unk_PlayerThrowObject();
    virtual void Enter();    // +0x18
    virtual void Exit();     // +0x20
    virtual void Update();   // +0x28
    virtual void vf_48();    // +0x48
    virtual bool vf_90();    // +0x90

    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);

    U32 m_18;   // +0x18 [V 0x4c0079] sub_0a7f280 of the player on Enter
    U32 pad_1c;
};

// Statics of this TU written by the static initialiser before the registration [V 0x4c0289..
// 0x4c0311].  g_15ea820 has no other reference; g_15ea828 is passed by 0x4bc3c0 (not
// reconstructed) [V 0x4bd01d].  INFERRED: objects with constructors (the stores are dynamic
// initialisation, `mov [rip]` stores: internal); their types are UNRESOLVED.  g_15ea840 is a list of 8 process handles whose
// count is g_15ea830 (filled by 0x4bd900 and scanned by 0x4be400, not reconstructed).
static struct Unk_15ea820
{
    U32 m_00;
    Unk_15ea820() : m_00(0) {}
} g_15ea820;
static struct Unk_15ea828
{
    U64 m_00;
    Unk_15ea828() : m_00(0x4000000) {}
} g_15ea828;
Unk_ProcessHandle g_15ea840[8];

Unk_StateRecord g_15ea8c0;   // state record 'Player' / 'ThrowObject' [N registration 0x4c0344]

// @func 0x004ba6b0
// Factory of the controller (called by player.cpp 0x49d6b0).
Unk_14ba6f0* sub_04ba6b0()
{
    return new Unk_14ba6f0();
}

// @func 0x004ba770 sym=_ZN21Unk_PlayerThrowObject12StateFactoryEPK15Unk_StateRecordPv
Unk_ProcessStateObj* Unk_PlayerThrowObject::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Unk_PlayerThrowObject* s = new Unk_PlayerThrowObject;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x004ba7a0
// Request the ThrowObject state on p (no callers or references found).
bool sub_04ba7a0(Process* p)
{
    return sub_0a802a0(p, &g_15ea8c0);
}

// @func 0x004ba7b0 sym=_ZN11Unk_14ba6f0D1Ev
// The cast jobs and the arc are released here in member order (the members have no destructors
// of their own in this reconstruction; sub_050d630 is the arc's release).
Unk_14ba6f0::~Unk_14ba6f0()
{
    sub_0927c10((Unk_CastJob*)m_650.m_job);
    sub_0927c10((Unk_CastJob*)m_580.m_job);
    m_arc.sub_050d630();
}

// @func 0x004ba810 sym=_ZN11Unk_14ba6f0D0Ev

// @func 0x004ba870
void Unk_14ba6f0::vf_10(Character* pOwner, PlayerMoveSequencer* pSequencer)
{
    MoveActionController::vf_10(pOwner, pSequencer);
    m_4c1 = false;
    m_4c3 = false;
    m_4c5 = false;
}

// @func 0x004ba8a0
void Unk_14ba6f0::vf_18(intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    MoveActionController::vf_18(delta, lo, hi);
}

// @func 0x004ba8b0
// True when a move action is running while m_4c1 / m_4c5 is set; else by the current state of
// the base anim layer: always for four states, below phase 0.5 for two others.  Roles [I].
bool Unk_14ba6f0::vf_30()
{
    if (m_4c1 || m_4c5) {
        if (sub_07f4f20(0, false) != NULL)
            return true;
    }
    const float phase = sub_09fbd50(sub_09fad80(sub_07dcc00(m_pOwner)))->sub_09e2e50();
    switch ((I32)sub_09cd890(sub_09fad80(sub_07dcc00(m_pOwner)))) {
    case (I32)0x80db408f:
    case (I32)0xcf32c9c7:
    case 0x086192f1:
    case 0x7794ca53:
        return true;
    case 0x26208d56:
    case 0x439f09b0:
        return 0.5f > phase;
    default:
        return false;
    }
}

// @func 0x004ba990
// Joypad command 0xe83a8507 held, with a current weapon whose sub_06c1220 kind is 3 and for which
// the player's +0x11c0 object (slot +0xa8, weapon id) answers non-zero.  Roles [I].
bool Unk_14ba6f0::vf_38()
{
    if (!sub_07be4e0((Unk_PlayerJoypad*)((U8*)m_pOwner + 0x1cb0), 0xe83a8507, false))
        return false;
    void* pWeapon = UNK_VCALL(void*, m_pOwner, 0x718)(m_pOwner);
    if (pWeapon != NULL && sub_06c1220(pWeapon) == 3) {
        void* p11c0 = UNK_AT(void*, m_pOwner, 0x11c0);
        if (UNK_VCALL(I32, p11c0, 0xa8, U32)(p11c0, sub_06c0f30(pWeapon)) != 0)
            return true;
    }
    return false;
}

// @func 0x004bbc40
// While a move action runs and neither m_4c1 nor m_4c5 is set: fade the base anim layer to state
// 0xe83a8507 (slot +0x38 true) or 0x41c84248.
void Unk_14ba6f0::vf_50()
{
    if (sub_07f4f20(0, false) == NULL || m_4c1 || m_4c5)
        return;
    const bool b = vf_38();
    Unk_AnimStateLayer* pLayer = sub_09fad80(sub_07dcc00(m_pOwner));
    if (b)
        sub_09cd8e0(pLayer, 0xe83a8507, NULL, -1.0f);
    else
        sub_09cd8e0(pLayer, 0x41c84248, NULL, -1.0f);
}

// @func 0x004bbf30
// Position of the +0x3a0 object's frame after its update sub_0477110.
Unk_Vec4 Unk_14ba6f0::vf_60()
{
    m_3a0.sub_0477110();
    return m_3a0.m_000.GetLocatorWs().m_pos;
}

// @func 0x004bbf80
bool Unk_14ba6f0::vf_68()
{
    return m_3a0.m_110;
}

// @func 0x004bbf90
bool Unk_14ba6f0::vf_70()
{
    return m_4c0;
}

// @func 0x004bbfa0
bool Unk_14ba6f0::vf_78()
{
    return m_4c3 || vf_30();
}

// @func 0x004bbfc0
// The process of the +0x3a0 object's handle is alive (access-checked).
bool Unk_14ba6f0::vf_80()
{
    return Unk_ProcessFromHandle(m_3a0.m_100.m_pRec, m_3a0.m_100.m_id) != NULL;
}

// @func 0x004bc050
// The player's +0x1088 object agrees (slot +0x2d0) and the player is in state 0x48c615d8, or in
// 0xf60bc7de / 0x12d842c0 with anim state 0xeb7a491a or the state phase at 1.  Roles [I].
bool Unk_14ba6f0::vf_88()
{
    void* p1088 = UNK_AT(void*, m_pOwner, 0x1088);
    if (!UNK_VCALL(bool, p1088, 0x2d0)(p1088))
        return false;
    const U32 state = sub_0a7f240(m_pOwner);
    if (state == 0xf60bc7de || state == 0x12d842c0) {
        bool b = sub_09cd010(sub_09fad80(sub_07dcc00(m_pOwner)), 0xeb7a491a);
        return b | (sub_0534fe0(m_pOwner) == 1.0f);
    }
    return state == 0x48c615d8;
}

// @func 0x004bc0f0
void Unk_14ba6f0::vf_90()
{
    m_4c3 = false;
}

// @func 0x004bc100
void Unk_14ba6f0::vf_98()
{
    m_arc.sub_050d6f0();
    m_4c3 = false;
}

// @func 0x004bc2d0
void Unk_14ba6f0::vf_a8()
{
    m_4c1 = true;
}

// @func 0x004bc2e0
// With m_4c5 the handle is dropped; else a live thrown process is killed (and the handle
// dropped) - otherwise slot +0xa0 runs.  Then m_4c1 / m_4c5 are cleared.
void Unk_14ba6f0::vf_b0()
{
    Unk_ProcessHandleRec* pRec;
    if (m_4c5) {
        m_550 = NULL;
        m_558 = 0;
        vf_a0();
    } else if ((pRec = m_550) != NULL && m_558 != 0 && pRec->m_pProcess != NULL &&
               pRec->m_pProcess->field_8c == m_558) {
        sub_0a7f5c0(pRec, m_558);
        m_550 = NULL;
        m_558 = 0;
    } else {
        vf_a0();
    }
    m_4c1 = false;
    m_4c5 = false;
}

// @func 0x004bc370
// Kills the arc's particle when it is still alive (same sequence as bow-aim-control.cpp 0x51d420).
void Unk_14ba6f0::vf_b8()
{
    Unk_ParticleRef ref;
    ref.m_p   = m_arc.m_000;
    ref.m_gen = m_arc.m_008;
    if (ref.m_p && ref.m_gen) {
        const U32* pSlot = *(const U32**)ref.m_p;
        if (pSlot && *pSlot == ref.m_gen)
            sub_08ce0a0(g_16970f0, &ref, false);
    }
}

// @func 0x004c0030 sym=_ZN21Unk_PlayerThrowObjectD1Ev
Unk_PlayerThrowObject::~Unk_PlayerThrowObject()
{
}

// @func 0x004c0040 sym=_ZN21Unk_PlayerThrowObjectD0Ev

// @func 0x004c0060
// Remembers sub_0a7f280 of the player, calls slot +0xa8 of its +0x11b0 object, sets the float
// +0x208 of the camera of configuration g_158a780 (when its +0x30 is 0x32b86952) to 20 or 10000
// by slot +0x30 of the +0x11b0 object, and passes 0.2 to slot +0x58 of the +0x1100 object.
void Unk_PlayerThrowObject::Enter()
{
    Process* pPlayer = m_pOwner;
    m_18 = sub_0a7f280(pPlayer);
    void* p11b0 = UNK_AT(void*, pPlayer, 0x11b0);
    UNK_VCALL(void, p11b0, 0xa8)(p11b0);

    Process* pOwner = m_pOwner;
    const Unk_CameraConfig* pConfig = &g_158a780;
    CameraControl* pCamera = sub_028c7d0(UNK_AT(I32, pOwner, 0x27d4), &pConfig);
    if (pCamera != NULL && pCamera->field_30 == 0x32b86952) {
        void* p = UNK_AT(void*, pOwner, 0x11b0);
        UNK_AT(float, pCamera, 0x208) = UNK_VCALL(bool, p, 0x30)(p) ? 20.0f : 10000.0f;
    }
    void* p1100 = UNK_AT(void*, pPlayer, 0x1100);
    UNK_VCALL(void, p1100, 0x58, float)(p1100, 0.2f);
}

// @func 0x004c0110
// Slot +0xb0 of the player's +0x11b0 object; the camera float +0x208 back to 10000.
void Unk_PlayerThrowObject::Exit()
{
    Process* pPlayer = m_pOwner;
    void* p11b0 = UNK_AT(void*, pPlayer, 0x11b0);
    UNK_VCALL(void, p11b0, 0xb0)(p11b0);
    const Unk_CameraConfig* pConfig = &g_158a780;
    CameraControl* pCamera = sub_028c7d0(UNK_AT(I32, pPlayer, 0x27d4), &pConfig);
    if (pCamera != NULL && pCamera->field_30 == 0x32b86952)
        UNK_AT(float, pCamera, 0x208) = 10000.0f;
}

// @func 0x004c0170
// Slot +0x50 of the player's +0x11b0 object, the camera float as in Enter; unless slot +0x30 of
// that object holds, player slot +0xa18 (its slot +0x38 true) or +0xac0; then sub_054ca70.
void Unk_PlayerThrowObject::Update()
{
    Process* pPlayer = m_pOwner;
    void* p11b0 = UNK_AT(void*, pPlayer, 0x11b0);
    UNK_VCALL(void, p11b0, 0x50)(p11b0);

    Process* pOwner = m_pOwner;
    const Unk_CameraConfig* pConfig = &g_158a780;
    CameraControl* pCamera = sub_028c7d0(UNK_AT(I32, pOwner, 0x27d4), &pConfig);
    if (pCamera != NULL && pCamera->field_30 == 0x32b86952) {
        void* p = UNK_AT(void*, pOwner, 0x11b0);
        UNK_AT(float, pCamera, 0x208) = UNK_VCALL(bool, p, 0x30)(p) ? 20.0f : 10000.0f;
    }

    p11b0 = UNK_AT(void*, pPlayer, 0x11b0);
    if (!UNK_VCALL(bool, p11b0, 0x30)(p11b0)) {
        p11b0 = UNK_AT(void*, pPlayer, 0x11b0);
        if (UNK_VCALL(bool, p11b0, 0x38)(p11b0))
            UNK_VCALL(void, pPlayer, 0xa18)(pPlayer);
        else
            UNK_VCALL(void, pPlayer, 0xac0)(pPlayer);
    }
    sub_054ca70(this);
}

// @func 0x004c0240
// Slot +0x58 of the player's +0x11b0 object (tail call).
void Unk_PlayerThrowObject::vf_48()
{
    void* p11b0 = UNK_AT(void*, m_pOwner, 0x11b0);
    UNK_VCALL(void, p11b0, 0x58)(p11b0);
}

// @func 0x004c0260
bool Unk_PlayerThrowObject::vf_90()
{
    return true;
}

// @func 0x004c0270 sym=_GLOBAL__sub_I_player_throw_object.cpp
// The two statics above are constructed first (their constructors are inlined here); INFERRED:
// the handle list's clears written out; then the registration.
static void RegisterStates()
{
    for (int i = 0; i < 8; i++) {
        g_15ea840[i].m_pRec = NULL;
        g_15ea840[i].m_id   = 0;
    }
    sub_001b9a0(&g_15ea8c0, "Player", "ThrowObject", Unk_PlayerThrowObject::StateFactory,
                StringToStringId("ThrowObject", true), 6);
}
static struct Unk_Init487 { Unk_Init487() { RegisterStates(); } } s_init487;
