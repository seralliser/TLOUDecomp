// t1ps4/src/game/interactable/door.cpp (TU 366, 0x2e95d0..0x2ec197, 62 functions).
// Reconstruction by o55-gply-24 (partial: 48 of 62).  Path from the assert strings
// ('newState >= kLockStateUnlocked && newState < kLockStateMax' in ChangeLockState, 'pSelf' in the
// interact-control functions).
//
// Door (type record g_158bc70, vtable 0x14a4140, 0x440 bytes, parent OpenableObject; declarations
// in unk/game-interactable.h): an openable object with a lock state (1..5, see the header), kept
// per spawner in the serial save data together with the open flag; states Closed / Opening /
// Open derive from OpenableObject's.  Events 0x73135843 / 0x410ec875 and 0x9ec2a616 call
// vf_698(false / true); 0x3289e945 and 0x8e88fd69 set lock state 3 / 1.  The door's anim plays on
// the simple layer 0x7339d08c while the process is in state 0x9141528d.
//
// Not reconstructed (claims released): Init 0x2e9830, 0x2e9c90, vf_350 0x2e9e80, vf_698
// 0x2ea2c0, vf_600 0x2ea690, 0x2ea7e0, GetEntryLocation 0x2ea950, 0x2eab90, 0x2eb040, vf_6c0
// 0x2eb310, EndInteraction 0x2eb510, DetermineAvailability 0x2eb660, RequestInteract 0x2eb980,
// DrawInteractHudIcon 0x2ebae0 (large; many undeclared callees and DC layouts).
//
// Names with image evidence: Door, Closed, Opening, Open (type / state records), ChangeLockState
// (assert function name), kLockStateUnlocked / kLockStateMax (assert text).
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "unk/assert.h"
#include "unk/process.h"
#include "unk/game-object.h"
#include "unk/nd-interactable.h"
#include "unk/game-interactable.h"  // OpenableObject, Door
#include "unk/game-ai.h"            // sub_049c950
#include "unk/anim-layer.h"         // simple layer / instance
#include "unk/nav.h"                // sub_08991d0
#include "unk/state-script.h"       // g_1642b90, sub_0777390
#include "unk/save.h"               // g_16107e8, sub_06d0ec0, sub_06d1020
#include "unk/gamelib-script.h"     // sub_07e00e0

void* operator new(size_t size);
void  operator delete(void* p) noexcept;
inline void* operator new(size_t, void* p) noexcept { return p; }

#define DOOR_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/interactable/door.cpp"

Unk_TypeRecord  g_158bc70;   // type record "Door"
Unk_StateRecord g_158bd00;   // Door "Closed", priority 6
Unk_StateRecord g_158bd20;   // Door "Opening", priority 6
Unk_StateRecord g_158bd40;   // Door "Open", priority 6

// The player's +0x11c0 object (inventory [I]): slots +0xa8 / +0xc0 take an item id [V 0x2e9810,
// 0x2eb8be, 0x2eb8d6].  The player class is not declared here.
typedef I32 (*Unk_DoorItemQueryFn)(void* pThis, StringId32 itemId);
static inline I32 Unk_PlayerItemQuery(Process* pPlayer, U32 slot, StringId32 itemId)
{
    void* pInv = *(void**)((U8*)pPlayer + 0x11c0);
    return (*(Unk_DoorItemQueryFn*)(*(U8**)pInv + slot))(pInv, itemId);
}

// Lock states 2..5 (a switch in the original: the result is a branch, not a setcc) [V 0x2ea1b1].
// INFERRED helper.
static inline bool Unk_IsLockedState(I32 state)
{
    switch (state) {
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}

static inline bool Unk_IsDoor(const Process* p)
{
    return Unk_TypeRecordIsA(p->field_38, &g_158bc70);
}

// @func 0x002e95d0 sym=_ZL12Door_FactoryPvS_
// Name: DB 'Door::$TypeFactory' [string-evidence: type record].
static void* Door_Factory(void* a, void* b)
{
    (void)a;
    if (b == NULL)
        b = operator new(sizeof(Door));
    return new (b) Door;
}

// @func 0x002e9650
Door* sub_02e9650(Process* p)
{
    if (p && Unk_IsDoor(p))
        return (Door*)p;
    return NULL;
}

// @func 0x002e9690
const Door* sub_02e9690(const Process* p)
{
    if (p && Unk_IsDoor(p))
        return (const Door*)p;
    return NULL;
}

// @func 0x002e96d0
Door::Door()
{
    field_420 = 0.0f;
    field_41c = 0.0f;
    m_lockState = 0;
    field_42f = 0;
}

// @func 0x002e9760 sym=_ZN4DoorD0Ev

// @func 0x002e9740 sym=_ZN4DoorD1Ev
// The original stores OpenableObject's vtable (0x14a0930) and tail-calls NdDrawableObject's
// destructor: every destructor between them is inline and empty [V].
Door::~Door()
{
}

// @func 0x002e9790
// No callers (the same selection is inlined into 0x2eab90 and 0x2eb310).
const char* sub_02e9790(Process* pPlayer, I32 state, U8 kind, bool b)
{
    if (kind == 1 && !b)
        return "locked";
    switch (state) {
    case 1:
        return "unlocked";
    case 2:
        return "locked";
    case 3:
        return "obstructed";
    case 4:
        return "booted";
    case 5: {
        Process* p = sub_049c950(pPlayer);
        if (!p)
            return "locked";
        return Unk_PlayerItemQuery(p, 0xa8, 0xf46242eb) > 0 ? "unlocked" : "locked";
    }
    default:
        return "unknown";
    }
}

// @func 0x002e9e40
I32 Door::vf_68(Unk_ProcessSpawnInfo* pInfo)
{
    const I32 result = OpenableObject::vf_68(pInfo);
    vf_698((field_418 & 2) != 0);
    return result;
}

// @func 0x002ea050
// UNRESOLVED role: no callers or table references.  vf_608 with the composite body.
void Door::sub_02ea050()
{
    if (field_210)
        vf_608((U64)field_210);
}

// @func 0x002ea070
void Door::vf_78(Unk_Event* pEvent)
{
    switch (pEvent->m_message) {
    case 0x410ec875:
    case 0x73135843:
        vf_698(false);
        return;
    case 0x9ec2a616:
        vf_698(true);
        return;
    case 0x3289e945:
        ChangeLockState(3);
        return;
    case 0x8e88fd69:
        ChangeLockState(1);
        return;
    default:
        OpenableObject::vf_78(pEvent);
        return;
    }
}

// @func 0x002ea120
// The flag passed to OpenableObject::vf_6a0 is computed from the OLD state (2..5) [V 0x2ea1a7].
void Door::ChangeLockState(I32 newState)
{
    RECON_ASSERTF(newState >= kLockStateUnlocked && newState < kLockStateMax,
                  "newState >= kLockStateUnlocked && newState < kLockStateMax", DOOR_FILE,
                  "ChangeLockState", 0x161, "Attempted to set invalid door lock state '%d'", newState);
    const I32 oldState = m_lockState;
    if (oldState == newState)
        return;
    m_lockState = newState;
    OpenableObject::vf_6a0(Unk_IsLockedState(oldState));
}

// @func 0x002ea1e0
void Door::vf_10(I64 delta, uintptr_t lo, uintptr_t hi)
{
    OpenableObject::vf_10(delta, lo, hi);
}

// @func 0x002ea1f0
// Restore the 6-byte record (m_lockState, field_438, field_439) saved for the spawner;
// field_439 becomes the flags.
void Door::vf_1f8()
{
    EntitySpawner* pSpawner = (EntitySpawner*)vf_138();
    if (!pSpawner)
        return;
    uint32_t size = 0;
    const uint8_t* pData = sub_06d0ec0(&g_16107e8, pSpawner, &size);
    if (pData && size == 6) {
        __builtin_memcpy(&m_lockState, pData, 6);
        field_418 = field_439;
    }
}

// @func 0x002ea260
void Door::vf_200()
{
    if (!field_418)
        return;
    EntitySpawner* pSpawner = (EntitySpawner*)vf_138();
    if (!pSpawner)
        return;
    field_439 = field_418;
    sub_06d1020(&g_16107e8, pSpawner, (const uint8_t*)&m_lockState, 6);
}

// @func 0x002ea5f0
void Door::vf_6a0(bool b)
{
    if (b && vf_6a8())
        return;
    ChangeLockState(b + 1);
    OpenableObject::vf_6a0(b);
}

// @func 0x002ea670
// States 2..5 are locked, 1 is not; otherwise flag 0x1.
bool Door::vf_6a8()
{
    switch (m_lockState) {
    case 1:
        return false;
    case 2:
    case 3:
    case 4:
    case 5:
        return true;
    default:
        return field_418 & 1;
    }
}

// @func 0x002eada0
bool Door::sub_02eada0()
{
    return sub_0a7f180(this, 0x23c53e6);
}

// @func 0x002eadb0
// In state 0x9141528d: move the instance of simple layer 0x7339d08c to frame (as a phase of its
// clip) and set its bit 2.
void Door::sub_02eadb0(float frame)
{
    if (!sub_0a7f180(this, 0x9141528d))
        return;
    Unk_AnimSimpleLayer* pLayer = sub_09f9d20(sub_07dcc00(this), 0x7339d08c);
    if (!pLayer)
        return;
    Unk_AnimSimpleInstance* pInst = sub_09b5ef0(pLayer);
    if (!pInst)
        return;
    const float phase = sub_09dc530(sub_09e0300(pInst), frame);
    pInst->m_f2 = 1;
    sub_09e01f0(pInst, phase, false);
}

// @func 0x002eae30
void Door::sub_02eae30()
{
    if (!sub_0a7f180(this, 0x9141528d))
        return;
    Unk_AnimSimpleLayer* pLayer = sub_09f9d20(sub_07dcc00(this), 0x7339d08c);
    if (!pLayer)
        return;
    Unk_AnimSimpleInstance* pInst = sub_09b5ef0(pLayer);
    if (!pInst)
        return;
    pInst->m_f2 = 0;
}

// @func 0x002eae80
// In state 0x9141528d: play anim 0x41c84248 on simple layer 0x7339d08c (default parameters),
// then vf_248 and go to Closed.
void Door::sub_02eae80()
{
    if (!sub_0a7f180(this, 0x9141528d))
        return;
    Unk_AnimSimpleLayer* pLayer = sub_09f9d20(sub_07dcc00(this), 0x7339d08c);
    if (pLayer) {
        Unk_AnimSimplePlayParams params;
        sub_09e1050(pLayer, 0x41c84248, &params);
    }
    vf_248();
    vf_680();
}

// @func 0x002eaf50
// 0 without joint 0x34ab49e7; else 1 when the joint lies on the +x side of the door's locator
// (x of the offset rotated into the locator's space > 0), 2 otherwise.
I32 Door::sub_02eaf50()
{
    const I32 index = sub_07e00e0(this, 0x34ab49e7);
    I32 result = 0;
    if (index >= 0) {
        void* pJoints = sub_07dcab0(this);
        if (pJoints) {
            const Unk_Vec4* pJointPos =
                sub_09f6a80((const Unk_AnimDataSub28*)((U8*)pJoints + 0x28), (uint32_t)index);
            const Locator loc = m_boundFrame.GetLocatorWs();
            const __m128 local = UnkQ_InvRotate(loc.m_rot.m, _mm_sub_ps(pJointPos->m, loc.m_pos.m));
            result = _mm_cvtss_f32(local) > 0.0f ? 1 : 2;
        }
    }
    return result;
}

// @func 0x002eb030
bool Door::sub_02eb030()
{
    return field_42d;   // returned as a byte [V mov al]
}

// @func 0x002eb890
I32 sub_02eb890(const void* pUnused, Door* pDoor, Process* pPlayer)
{
    (void)pUnused;
    if (!pDoor->field_42e)
        return 1;
    if (!pPlayer)
        return 0;
    const I32 a = Unk_PlayerItemQuery(pPlayer, 0xa8, 0x2ce414c0);
    return a >= Unk_PlayerItemQuery(pPlayer, 0xc0, 0x2ce414c0);
}

// @func 0x002eb8f0
void Door::vf_6c8()
{
    const bool locked = vf_6a8();
    vf_248();
    if (locked)
        vf_680();
    else
        vf_690();
}

// @func 0x002eb940
Unk_ProcessStateObj* Door::Closed::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Closed* s = new Closed;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x002eb970
void Door::vf_680()
{
    sub_0a802a0(this, &g_158bd00);
}

// @func 0x002ebc10
Unk_ProcessStateObj* Door::Opening::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Opening* s = new Opening;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x002ebc40
void Door::vf_688()
{
    sub_0a802a0(this, &g_158bd20);
}

// @func 0x002ebc50
Unk_ProcessStateObj* Door::Open::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Open* s = new Open;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x002ebc80
void Door::vf_690()
{
    sub_0a802a0(this, &g_158bd40);
}

// @func 0x002ebca0 sym=_ZN23Unk_DoorInteractControlD0Ev

// @func 0x002ebc90 sym=_ZN23Unk_DoorInteractControlD1Ev
Unk_DoorInteractControl::~Unk_DoorInteractControl()
{
}

// Inline virtuals emitted here [V]:
// @func 0x002ebcc0 sym=_ZN4Door6vf_540Ev
// @func 0x002ebcd0 sym=_ZN4Door6vf_588Ev
// @func 0x002ebce0 sym=_ZN4Door6vf_668Ev
// @func 0x002ebcf0 sym=_ZN4Door6vf_6d0Ev

// @func 0x002ebd40 sym=_ZN4Door6ClosedD0Ev

// @func 0x002ebd30 sym=_ZN4Door6ClosedD1Ev
Door::Closed::~Closed()
{
}

// @func 0x002ebd60
void Door::Closed::Enter()
{
    Door* pSelf = (Door*)m_pOwner;
    if (sub_07e64f0(pSelf))
        sub_07dc5c0(pSelf, true);
    pSelf->sub_02bdf00(true);
    pSelf->field_41c = 0.0f;
    *(U8*)&pSelf->field_400 = 0;
    OpenableObject::Closed::Enter();
}

// @func 0x002ebdc0
// Block the nav poly under the door when it has none yet; mark +0x400 once it has one.
void Door::Closed::Update()
{
    OpenableObject::Closed::Update();
    Door* pSelf = (Door*)m_pOwner;
    const NavPolyHandle* pPoly = (const NavPolyHandle*)&pSelf->field_270;
    if (!sub_08991d0(pPoly))
        sub_07dc5c0(pSelf, true);
    if (sub_08991d0(pPoly))
        *(U8*)&pSelf->field_400 = 1;
}

// @func 0x002ebe20 sym=_ZN4Door7OpeningD0Ev

// @func 0x002ebe10 sym=_ZN4Door7OpeningD1Ev
Door::Opening::~Opening()
{
}

// @func 0x002ebe40
void Door::Opening::Enter()
{
    Door* pSelf = (Door*)m_pOwner;
    if (!pSelf->vf_6a8())
        sub_07dc5c0(pSelf, false);
    OpenableObject::Opening::Enter();
}

// Broadcast 0x55c77d0d {user id} to the state scripts [V 0x2ebf0e, 0x2ebfdb].  INFERRED helper.
static inline void Unk_DoorBroadcast(Door* pSelf)
{
    Unk_BoxedValue p0, p1, p2, p3;
    *(U32*)&p0.m_value = pSelf->field_a8;   // only the low dword is written [V]
    p0.m_type = 3;
    p1.m_value = 0; p1.m_type = 0;
    p2.m_value = 0; p2.m_type = 0;
    p3.m_value = 0; p3.m_type = 0;
    sub_0777390(&g_1642b90, 0x55c77d0d, &p0, &p1, &p2, &p3);
}

// @func 0x002ebe80
// While field_433 is set: once the door anim's frame reaches field_428 (field_42c set) or
// field_424 (clear), clear it and broadcast.
void Door::Opening::Update()
{
    Door* pSelf = (Door*)m_pOwner;
    if (pSelf->field_433) {
        void* pAnim = sub_07dcc00(pSelf);
        if (pAnim) {
            Unk_AnimSimpleLayer* pLayer = sub_09f9d20(pAnim, 0x7339d08c);
            if (pLayer) {
                Unk_AnimSimpleInstance* pInst = sub_09b5ef0(pLayer);
                if (pInst) {
                    const I32 frame = (I32)sub_09d0690(pInst);
                    if ((pSelf->field_42c && frame >= pSelf->field_428) ||
                        (!pSelf->field_42c && frame >= pSelf->field_424)) {
                        pSelf->field_433 = 0;
                        Unk_DoorBroadcast(pSelf);
                    }
                }
            }
        }
    }
    OpenableObject::Opening::Update();
}

// @func 0x002ebfa0 sym=_ZN4Door4OpenD0Ev

// @func 0x002ebf90 sym=_ZN4Door4OpenD1Ev
Door::Open::~Open()
{
}

// @func 0x002ebfc0
void Door::Open::Enter()
{
    Door* pSelf = (Door*)m_pOwner;
    if (pSelf->field_433) {
        pSelf->field_433 = 0;
        Unk_DoorBroadcast(pSelf);
    }
    if (pSelf->field_260)
        *(U32*)((U8*)pSelf->field_260 + 0x18) = 0;   // UNRESOLVED: type of field_260 (+0x18 dword)
    sub_07dc5c0(pSelf, false);
    *(U8*)&pSelf->field_400 = 1;
    OpenableObject::Open::Enter();
}

// @func 0x002ec080 sym=_GLOBAL__sub_I_door.cpp
// Static initialiser: type "Door" (parent OpenableObject, 0x10000), states Closed / Opening /
// Open (priority 6).
static void RegisterTypes()
{
    static const char kName[] = "Door";
    StringId32 id = StringToStringId(kName, true);
    sub_0beb8e0(&g_158bc70, (void*)kName, id, Door_Factory, 0x10000,
                StringToStringId("OpenableObject", true));
    __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_158bc70, g_1520448);
    sub_001b9a0(&g_158bd00, kName, "Closed", Door::Closed::StateFactory,
                StringToStringId("Closed", true), 6);
    sub_001b9a0(&g_158bd20, kName, "Opening", Door::Opening::StateFactory,
                StringToStringId("Opening", true), 6);
    sub_001b9a0(&g_158bd40, kName, "Open", Door::Open::StateFactory,
                StringToStringId("Open", true), 6);
}
static struct Unk_Init366 { Unk_Init366() { RegisterTypes(); } } s_init366;
