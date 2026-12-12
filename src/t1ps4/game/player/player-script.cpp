// t1ps4/src/game/player/player-script.cpp (TU 478, 0x4926b0..0x494ed6, 50 functions).
// Reconstruction by o55-gply-17.  Path: assert file string
// 'c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/player/player-script.cpp'
// (GetController, GetPlayerScriptInfo, GetLookatScriptInfo, GetPlayerJointLocator, Update).
//
// The player's script animation (unk/game-player.h; class names are placeholders):
//   Unk_14b8960  gesture-layer script animate (SsAnimate subclass, vtable 0x14b8960, 0x170 bytes);
//   Unk_14b89f8  full-body ("base") script animate, also a MoveActionController at +0x170
//                (vtables 0x14b89f8 / 0x14b8aa0, 0x2a0 bytes); the player keeps the five animates
//                at +0x1110 (base first);
//   Unk_14b8ae0  the Unk_SsAnimateController over that array (built on the stack by
//                player-event-handler.cpp);
//   Unk_PlayerScript  the Player state "Script" (record g_15e1938 registered as 'Player' /
//                'Script', priority 2; 0x20 bytes, vtable 0x14b8b60).
//
// Not reconstructed (claims released, UNRESOLVED):
//   0x492d20 Unk_14b89f8::vf_60 (2976 bytes; HookExitScriptState by its log text): exit of the
//            script state choosing the player's next state from many player vtable slots, joint
//            locators and quaternion maths;
//   0x4938d0 Unk_14b89f8::HookFadeToState (1592 bytes): builds move actions of five classes of
//            other TUs (vtables 0x14b9008, 0x14b9048, 0x14b9088, 0x14b92d0, 0x14b8b20; 0x14b9260
//            node) and a 0xd0-byte fade parameter block (sub_06fa6c0 / sub_06fa920);
//   0x493f10 Unk_14b89f8::vf_70: the body is a bare `ret`, but SsAnimate declares the slot bool;
//   0x494120 / 0x494130 Unk_14b8ae0 destructor pair (see unk/game-player.h);
//   0x4942b0, 0x4942c0, 0x4943a0: the move action with vtable 0x14b8b20 (slots 0x4942b0,
//            0x4582a0, 0x4582b0, 0x4942c0, 0x4582d0, 0x47acd0) whose base class lives in other TUs,
//            and its turn helper (acosf / _FSin spring).
//
// Names with evidence: GetController, GetPlayerScriptInfo, GetLookatScriptInfo,
// GetPlayerJointLocator, Update, m_pPlayer (assert strings); Player / Script (state registration).
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/process.h"          // Process, Unk_BoxedValue, sub_0a71ca0, sub_0a7f180, sub_0a7f280
#include "unk/game-object.h"      // Character, Unk_ProcessStateObj, Unk_StateRecord, sub_001b9a0, sub_07dcc00
#include "unk/bound-frame.h"      // BoundFrame, Locator
#include "unk/state-script.h"     // SsAnimate, sub_075d1d0
#include "unk/ndlib-util.h"       // StringToStringId
#include "unk/ndlib-io.h"         // sub_0bcb980, sub_0bca420
#include "unk/startup.h"          // g_1524d10
#include "unk/script.h"           // sub_0be8610
#include "unk/gamelib-script.h"   // sub_07dcc00(Process*)
#include "unk/anim-layer.h"       // sub_09fa7b0, sub_09f88d0, sub_09f6a80, sub_09fad80, sub_09fbd50, Unk_AnimData
#include "unk/camera.h"           // sub_028c780, g_158ad80
#include "unk/game-net.h"         // g_15dee08
#include "unk/gamelib-player.h"   // MoveActionController, sub_07be490, sub_07be4e0
#include "unk/game-player.h"      // Unk_14b8960, Unk_14b89f8, Unk_14b8ae0, Unk_PlayerStateBase

void* operator new(size_t size);

#define PLAYER_SCRIPT_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/player/player-script.cpp"

#define UNK_VCALL(R, obj, off, ...) \
    ((R(*)(void*, ##__VA_ARGS__))((*(void***)(obj))[(off) / 8]))
#define UNK_AT(T, p, off) (*(T*)((U8*)(p) + (off)))

// Camera interface global of unknown owner (bss), passed like g_158ad80.  [V 0x494bc2]
extern uint8_t g_158a9b0[];

// State "Script" (0x20 bytes [V new 0x4940e9]).  File-local view.
class Unk_PlayerScript : public Unk_PlayerStateBase
{
public:
    virtual ~Unk_PlayerScript();
    virtual void     Enter();    // +0x18 0x4947e0
    virtual void     Exit();     // +0x20 0x494940
    virtual void     Update();   // +0x28 0x4949d0
    virtual void     vf_38();    // +0x38 0x494d70
    virtual void     vf_40();    // +0x40 0x494d80
    virtual Unk_Vec4 vf_50();    // +0x50 0x494dc0
    virtual bool     vf_90();    // +0x90 0x494e40
    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);

    U32  m_mode;   // +0x18 [V] last mode handed to the player's +0x10b0 object [I]
    bool m_1c;     // +0x1c [V] the mode came from player +0x2dec
};

Unk_StateRecord g_15e1938;

static inline Unk_14b89f8* Unk_PlayerBaseAnimate(Process* pPlayer)
{
    return UNK_AT(Unk_14b89f8*, pPlayer, 0x1110);
}

// @func 0x004926b0
Process* Unk_14b8ae0::GetOwner()
{
    return m_pPlayer;
}

// @func 0x004926c0
// Layer index ranges: full body 0, layer 2 [0, 5), layer 1 [1, 5).
void Unk_14b8ae0::GetIndices(Unk_SsAnimateIndices* pOut)
{
    pOut->m_fullBody = 0;
    pOut->m_layer2First = 0;
    pOut->m_layer2Last = 5;
    pOut->m_layer1First = 1;
    pOut->m_layer1Last = 5;
}

// @func 0x004926e0
// GetController: the player's animate of the index.
SsAnimate* Unk_14b8ae0::GetAnimate(I32 index)
{
    RECON_ASSERT(m_pPlayer, "m_pPlayer", PLAYER_SCRIPT_FILE, "GetController", 0x3a);
    return ((SsAnimate**)((U8*)m_pPlayer + 0x1110))[index];
}

// @func 0x00492740
Unk_14b8960::Unk_14b8960(Process* pOwner, StringId32 layer)
    : SsAnimate(pOwner, layer)
{
}

// @func 0x00492770
Process* Unk_14b8960::sub_0492770()
{
    return GetOwner();
}

// @func 0x00492780
// The playback record of this layer in the anim control's script info block.
Unk_SsAnimatePlayback* Unk_14b8960::GetPlayerScriptInfo()
{
    void* pAnimControl = sub_07dcc00(GetOwner());
    RECON_ASSERT(pAnimControl, "pAnimControl", PLAYER_SCRIPT_FILE, "GetPlayerScriptInfo", 0x96);
    switch (sub_075d7d0()) {
    case 0x090b11af:
        return (Unk_SsAnimatePlayback*)((U8*)sub_09fa7b0(pAnimControl) + 0x1e8);
    case 0x0dca0c18:
        return (Unk_SsAnimatePlayback*)((U8*)sub_09fa7b0(pAnimControl) + 0x21c);
    case 0x00892ac1:
        return (Unk_SsAnimatePlayback*)((U8*)sub_09fa7b0(pAnimControl) + 0x250);
    case 0x04483776:
        return (Unk_SsAnimatePlayback*)((U8*)sub_09fa7b0(pAnimControl) + 0x284);
    default:
        RECON_ASSERT(false, "false", PLAYER_SCRIPT_FILE, "GetPlayerScriptInfo", 0xa5);
        // fall through: the full-body record
    case 0x7339d08c:
        return (Unk_SsAnimatePlayback*)((U8*)sub_09fa7b0(pAnimControl) + 0x14c);
    }
}

// @func 0x00492890
Unk_SsAnimatePlayback* Unk_14b8960::vf_38()
{
    return GetPlayerScriptInfo();
}

// @func 0x004928a0
// GetLookatScriptInfo: one of two look-at blocks of the script info.
const void* Unk_14b8960::vf_40(bool b)
{
    void* pAnimControl = sub_07dcc00(GetOwner());
    RECON_ASSERT(pAnimControl, "pAnimControl", PLAYER_SCRIPT_FILE, "GetLookatScriptInfo", 0xb3);
    U8* pInfo = (U8*)sub_09fa7b0(pAnimControl);
    return b ? pInfo + 0x180 : pInfo + 0x1b4;
}

// @func 0x00492920
// True while the owner is in state 0x25d76468 with no state change pending.
bool Unk_14b8960::vf_80()
{
    Process* pOwner = GetOwner();
    if (sub_0a7f180(pOwner, 0x25d76468))
        return !sub_0a7de90(pOwner);
    return false;
}

// @func 0x00492960
Unk_14b89f8::Unk_14b89f8(Process* pOwner)
    : Unk_14b8960(pOwner, 0x7339d08c), m_298(false)
{
}

// @func 0x004929c0
// Pluggable state: a script-lambda request (flag 0x400000) keeps its id; otherwise one of eight
// states by +0x4c == 1, looping and whether the request has an apReference (resolved, or flag
// bit 5); "-gesture" appended when field_58 is set.
StringId32 Unk_14b89f8::HookGetPluggableStateId(const Unk_SsAnimateRequest& req, bool looping)
{
    BoundFrame apRef;
    bool hasApRef = sub_075d1d0(&req, &apRef, GetOwner(), NULL);
    if (req.m_flags & 0x400000)
        return req.m_animId;
    hasApRef |= (bool)((req.m_flags & 0x20) >> 5);
    StringId32 id;
    if (UNK_AT(I32, &req, 0x4c) == 1) {
        if (looping)
            id = hasApRef ? 0x73e21498 : 0xdc61a33c;
        else
            id = hasApRef ? 0x38dfedea : 0x21da9c65;
    } else {
        if (looping)
            id = hasApRef ? 0x4fc83b90 : 0xefbd0734;
        else
            id = hasApRef ? 0xc16536ee : 0x75354064;
    }
    if (req.field_58 != 0)
        id = sub_0be8610(id, "-gesture", true);
    return id;
}

// @func 0x00492a90
// Entering the script state: slot +0x98 (0.0) of the player's +0x10b0 object when present,
// sub_04b0550, then the player's slot +0xa70.
void Unk_14b89f8::vf_58()
{
    Process* pOwner = GetOwner();
    void* p10b0 = UNK_AT(void*, pOwner, 0x10b0);
    if (p10b0)
        UNK_VCALL(void, p10b0, 0x98, float)(p10b0, 0.0f);
    sub_04b0550((Character*)pOwner);
    UNK_VCALL(void, pOwner, 0xa70)(pOwner);
}

// @func 0x00492ae0
// GetPlayerJointLocator: locator of the joint in the anim control's joint cache.
Locator GetPlayerJointLocator(NdGameObject* pObj, StringId32 jointId)
{
    void* pAnimCtrl = sub_07dcc00(pObj);
    RECON_ASSERT(pAnimCtrl, "pAnimCtrl", PLAYER_SCRIPT_FILE, "GetPlayerJointLocator", 0x100);
    void* pJointCache = sub_09f88d0(pAnimCtrl);
    RECON_ASSERT(pJointCache, "pJointCache", PLAYER_SCRIPT_FILE, "GetPlayerJointLocator", 0x102);
    int16_t index = UNK_AT(Unk_AnimData*, pAnimCtrl, 0x18)->FindJointIndex(jointId);
    return *sub_09f6a80(pJointCache, (I32)index);   // the gamelib-script.h overload (Locator)
}

// @func 0x00492bb0
// True for the sixteen pluggable script states (ids of HookGetPluggableStateId and others).
bool sub_0492bb0(uint32_t id)
{
    switch (id) {
    case 0x92103e57: case 0x9a9a9e95: case 0x21da9c65: case 0x38dfedea:
    case 0xd696befe: case 0xd92dc725: case 0x4fc83b90: case 0x6c949ac2:
    case 0xc028b6aa: case 0xc16536ee: case 0x3d9389f3: case 0x4af2e680:
    case 0xdc61a33c: case 0xefbd0734: case 0x73e21498: case 0x75354064:
        return true;
    }
    return false;
}

// @func 0x00492c90
// The pending flag of (a copy of) the current request.  No callers.
bool Unk_14b89f8::sub_0492c90()
{
    Unk_SsAnimateRequest req = m_request;
    return req.m_pending;
}

// @func 0x004938c0
Unk_SsAnimateRequest* Unk_14b89f8::sub_04938c0()
{
    return &m_request;
}

// @func 0x00493f20
// Busy while the base says so or a request is pending.
bool Unk_14b89f8::vf_10()
{
    return sub_075daa0() || m_request.m_pending;
}

// @func 0x00493f50
void Unk_14b89f8::vf_50(bool b)
{
    sub_04a0d50((Character*)GetOwner(), b);
}

// @func 0x00493f70
void Unk_14b89f8::Update()
{
    RECON_ASSERT(false, "false", PLAYER_SCRIPT_FILE, "Update", 0x2e0);
}

// @func 0x00493fb0
// While joypad axis 0 is pushed and the requested animation plays: once its phase reaches
// field_40 frames (at 30 per second, over the duration) send event 0xd9cb0c6d (int 0,
// float field_44) to the player.
void Unk_14b89f8::sub_0493fb0()
{
    float axis = sub_07be490((Unk_PlayerJoypad*)((U8*)m_pOwner + 0x1cb0), 0);
    if (axis > 0.0f && sub_075daa0() && sub_075d900() == m_request.m_animId) {
        I32 frame = m_request.field_40;
        if (frame >= 0) {
            float phase = (float)frame / 30.0f / m_request.m_duration;
            if (sub_075d8a0() >= phase) {
                Character* pPlayer = m_pOwner;
                Unk_ProcessHandleRec* rec = NULL;
                U32 pid = 0;
                if (pPlayer) {
                    rec = pPlayer->m_pHandle;
                    pid = pPlayer->field_8c;
                }
                Unk_BoxedValue r, p0, p1, p2, p3;
                *(I32*)&p0.m_value = 0;
                p0.m_type = 2;
                *(float*)&p1.m_value = m_request.field_44;
                p1.m_type = 6;
                p2.m_value = 0;
                p2.m_type = 0;
                p3.m_value = 0;
                p3.m_type = 0;
                sub_0a71ca0(&r, NULL, 0, 0xd9cb0c6d, rec, pid, &p0, &p1, &p2, &p3);
            }
        }
    }
}

// @func 0x004940e0 sym=_ZN16Unk_PlayerScript12StateFactoryEPK15Unk_StateRecordPv
Unk_ProcessStateObj* Unk_PlayerScript::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Unk_PlayerScript* s = new Unk_PlayerScript;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x00494110
// Request the Player::Script state (table 0x14ba030).
bool sub_0494110(Process* p)
{
    return sub_0a802a0(p, &g_15e1938);
}

// @func 0x00494140
Unk_SsAnimateSimple* Unk_14b8ae0::GetSimple(I32 index)
{
    (void)index;
    return NULL;
}

// Empty destructor.  INFERRED: written out of line so that stock clang keeps a separate
// complete-object destructor (a jump to SsAnimate's) instead of an alias.
// @func 0x00494150 sym=_ZN11Unk_14b8960D2Ev
// @func 0x00494160 sym=_ZN11Unk_14b8960D0Ev
Unk_14b8960::~Unk_14b8960()
{
}

// @func 0x00494180 sym=_ZN11Unk_14b89f8D2Ev
// @func 0x004941c0 sym=_ZN11Unk_14b89f8D0Ev
// (inline in unk/game-player.h)

// @func 0x00494200
U32 Unk_14b89f8::vf_78()
{
    return 2;
}

// @func 0x00494210
// @func 0x004942a0 sym=_ZThn368_N11Unk_14b89f85vf_18Elmm
void Unk_14b89f8::vf_18(intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    MoveActionController::vf_18(delta, lo, hi);
}

// @func 0x00494220 sym=_ZThn368_N11Unk_14b89f8D1Ev
// @func 0x00494260 sym=_ZThn368_N11Unk_14b89f8D0Ev
// (this-adjusting thunks of the inline destructor)

// @func 0x004947b0 sym=_ZN16Unk_PlayerScriptD1Ev
Unk_PlayerScript::~Unk_PlayerScript()
{
}

// @func 0x004947c0 sym=_ZN16Unk_PlayerScriptD0Ev

// @func 0x004947e0
// Unless the player is already in state 0x25d76468: enter the base animate's script state and
// hand the request's mode (field_38; player +0x2dec overrides it with the time +0x2df0) to the
// player's +0x10b0 object, with the fade-in capped at 0.2.
void Unk_PlayerScript::Enter()
{
    m_1c = false;
    Process* pPlayer = m_pOwner;
    if (sub_0a7f280(pPlayer) == 0x25d76468)
        return;
    Unk_PlayerBaseAnimate(m_pOwner)->sub_075fcd0();
    Unk_SsAnimateRequest req = Unk_PlayerBaseAnimate(pPlayer)->m_request;
    float time = req.m_fadeIn > 0.2f ? 0.2f : req.m_fadeIn;
    U32 mode = req.field_38;
    m_mode = mode;
    U32 override = UNK_AT(U32, pPlayer, 0x2dec);
    if (override != 0) {
        m_mode = override;
        mode = override;
        time = UNK_AT(float, pPlayer, 0x2df0);
        m_1c = true;
    }
    switch (mode) {
    case 1: {
        void* p = UNK_AT(void*, m_pOwner, 0x10b0);
        UNK_VCALL(void, p, 0x68, float)(p, time);
        break;
    }
    case 3: {
        void* p = UNK_AT(void*, m_pOwner, 0x10b0);
        UNK_VCALL(void, p, 0x78, float)(p, time);
        break;
    }
    case 2: {
        void* p = UNK_AT(void*, m_pOwner, 0x10b0);
        UNK_VCALL(void, p, 0x70, float)(p, time);
        break;
    }
    default: {
        void* p = UNK_AT(void*, m_pOwner, 0x10b0);
        UNK_VCALL(void, p, 0x98, float)(p, time);
        break;
    }
    }
}

// @func 0x00494940
// Unless the next state is 0x25d76468: release the rope process of the player (sub_04a7500),
// reset the +0x10b0 object (slot +0x98, with the +0x2df0 time if the mode came from +0x2dec,
// else 0.2) and leave the base animate's script state.
void Unk_PlayerScript::Exit()
{
    Process* pPlayer = m_pOwner;
    if (sub_0a7f2c0(pPlayer) == 0x25d76468)
        return;
    Process* pRope = sub_04a7500((Character*)m_pOwner);
    if (pRope)
        sub_07ccbe0((ProcessPhysRope*)pRope);   // INFERRED type: sub_07ccbe0 is a ProcessPhysRope method
    float time;
    if (m_1c) {
        m_1c = false;
        time = UNK_AT(float, pPlayer, 0x2df0);
    } else {
        time = 0.2f;
    }
    void* p = UNK_AT(void*, m_pOwner, 0x10b0);
    UNK_VCALL(void, p, 0x98, float)(p, time);
    Unk_PlayerBaseAnimate(pPlayer)->sub_075fea0();
}

// @func 0x004949d0
// Per frame: a timed setting (byte g_1524d10 +0x85) while the base layer plays 0xbd520d76
// between phases 0.3 and 0.4; the nearby-object search when the debug byte g_15f5110 +0x2e2 is
// set; the camera by the request's field_50; the +0x10b0 object's mode as in Enter when it
// changed; then (unless request flag 0x80000 and the player's +0x1170 slot +0xf0 say no) the
// player's height at +0x1070 and the base animate's event check; finally the common update.
void Unk_PlayerScript::Update()
{
    Character* pPlayer = static_cast<Character*>(m_pOwner);
    Unk_14b89f8* pAnimate = Unk_PlayerBaseAnimate(pPlayer);
    void* pAnimControl = sub_07dcc00(pPlayer);
    if (pAnimControl) {
        Unk_AnimStateLayer* pLayer = sub_09fad80(pAnimControl);
        if (pLayer) {
            Unk_AnimStateInstance* pInst = sub_09fbd50(pLayer);
            if (pInst && sub_09b6a20(pInst) == 0xbd520d76) {
                float phase = pInst->sub_09e2e50();
                if (phase > 0.3f && 0.4f > phase) {
                    uint8_t* pSetting = &g_1524d10[0x85];
                    uint8_t def = 0;
                    sub_0bcb980(pSetting, &def);
                    uint8_t value = 1;
                    int32_t duration = 0x3c;
                    sub_0bca420(0x4dbf36c1, pSetting, &value, 100, &duration, 1.0f);
                }
            }
        }
    }
    if (g_15f5110[0x2e2]) {
        Unk_NearbySearchRequest req;
        req.m_00 = UNK_AT(U32, pPlayer, 0x27d4);
        Unk_PlayerJoypad* pPad = (Unk_PlayerJoypad*)((U8*)pPlayer + 0x1cb0);
        Locator loc = pPlayer->m_boundFrame.GetLocatorWs();
        req.m_08 = &loc;
        req.m_18 = 0;
        req.m_20 = 0;
        req.m_14 = false;
        req.m_10 = req.m_11 = req.m_12 = req.m_13 = false;
        req.m_28 = 1.0f;
        req.m_30 = 0;
        req.m_2c = 0;
        req.m_10 = sub_07be4e0(pPad, 0x42f684d3, false);
        req.m_12 = sub_07be4e0(pPad, 0xcace5954, false);
        req.m_11 = sub_07be4e0(pPad, 0xf942d520, false);
        req.m_13 = sub_07be4e0(pPad, 0x4c92a407, false);
        req.m_14 = true;
        sub_04e8b80(&req);
    }
    U32 camMode = pAnimate->m_request.field_50;
    if (camMode == 1) {
        if (sub_04a56a0((Character*)m_pOwner)) {
            void* pCamera = g_158a9b0;
            uint64_t params = 0;
            sub_028c780(UNK_AT(U32, m_pOwner, 0x27d4), &pCamera, 0, &params, NULL);
        } else {
            void* pCamera = g_158ad80;
            uint64_t params = 0;
            sub_028c780(UNK_AT(U32, m_pOwner, 0x27d4), &pCamera, 0, &params, NULL);
        }
    } else if (camMode == 0) {
        void* pCamera = g_158ad80;
        uint64_t params = 0;
        sub_028c780(UNK_AT(U32, m_pOwner, 0x27d4), &pCamera, 0, &params, NULL);
    }
    U32 override = UNK_AT(U32, pPlayer, 0x2dec);
    U32 mode = override != 0 ? override : pAnimate->m_request.field_38;
    if (m_mode != mode) {
        float time;
        if (override != 0) {
            m_mode = mode;
            m_1c = true;
            time = UNK_AT(float, pPlayer, 0x2df0);
        } else {
            time = pAnimate->m_request.m_fadeIn > 0.2f ? 0.2f : pAnimate->m_request.m_fadeIn;
            m_mode = mode;
        }
        switch (mode) {
        case 1: {
            void* p = UNK_AT(void*, m_pOwner, 0x10b0);
            UNK_VCALL(void, p, 0x68, float)(p, time);
            break;
        }
        case 3: {
            void* p = UNK_AT(void*, m_pOwner, 0x10b0);
            UNK_VCALL(void, p, 0x78, float)(p, time);
            break;
        }
        case 2: {
            void* p = UNK_AT(void*, m_pOwner, 0x10b0);
            UNK_VCALL(void, p, 0x70, float)(p, time);
            break;
        }
        default: {
            // The fade-out (not the time above), capped at 0.2, unless the mode came from +0x2dec.
            void* p = UNK_AT(void*, m_pOwner, 0x10b0);
            float t = m_1c ? UNK_AT(float, pPlayer, 0x2df0)
                           : (pAnimate->m_request.m_fadeOut > 0.2f ? 0.2f : pAnimate->m_request.m_fadeOut);
            UNK_VCALL(void, p, 0x98, float)(p, t);
            break;
        }
        }
        if (UNK_AT(U32, pPlayer, 0x2dec) == 0)
            m_1c = false;
    }
    if (!(pAnimate->m_request.m_flags & 0x80000) ||
        !UNK_VCALL(bool, UNK_AT(void*, pPlayer, 0x1170), 0xf0)(UNK_AT(void*, pPlayer, 0x1170))) {
        Locator loc = static_cast<Character*>(m_pOwner)->m_boundFrame.GetLocatorWs();
        UNK_AT(float, m_pOwner, 0x1070) = _mm_cvtss_f32(UnkV_Splat1(loc.m_pos.m));
        Unk_PlayerBaseAnimate(pPlayer)->sub_0493fb0();
    }
    sub_054ca70(this);
}

// @func 0x00494d70
void Unk_PlayerScript::vf_38()
{
}

// @func 0x00494d80
// For request modes (field_34) 4 and 18..21: slot +0x110 of the player's move action controller
// (+0x1190) with the mode.
void Unk_PlayerScript::vf_40()
{
    Process* pPlayer = m_pOwner;
    U32 kind = Unk_PlayerBaseAnimate(pPlayer)->m_request.field_34;
    switch (kind) {
    case 4: case 18: case 19: case 20: case 21: {
        void* pCtrl = UNK_AT(void*, pPlayer, 0x1190);
        UNK_VCALL(void, pCtrl, 0x110, U32)(pCtrl, kind);
        break;
    }
    }
}

// @func 0x00494dc0
// For request modes 10 and 11: the player's position plus the +0x1180 object's slot +0xf8;
// otherwise the base state's vf_50.
Unk_Vec4 Unk_PlayerScript::vf_50()
{
    Character* pPlayer = static_cast<Character*>(m_pOwner);
    if ((Unk_PlayerBaseAnimate(pPlayer)->m_request.field_34 & ~1u) == 10) {
        Locator loc = pPlayer->m_boundFrame.GetLocatorWs();
        void* p1180 = UNK_AT(void*, pPlayer, 0x1180);
        Unk_Vec4 offset = UNK_VCALL(Unk_Vec4, p1180, 0xf8)(p1180);
        return _mm_add_ps(loc.m_pos.m, offset.m);
    }
    return Unk_PlayerStateBase::vf_50();
}

// @func 0x00494e40
// False when the player's slot +0x6c0 or +0x6c8 says so; otherwise whether this is a network game.
bool Unk_PlayerScript::vf_90()
{
    if (UNK_VCALL(bool, m_pOwner, 0x6c0)(m_pOwner))
        return false;
    if (UNK_VCALL(bool, m_pOwner, 0x6c8)(m_pOwner))
        return false;
    return g_15dee08[0x32] != 0;
}

// @func 0x00494e90 sym=_GLOBAL__sub_I_player_script.cpp
static void RegisterStates()
{
    sub_001b9a0(&g_15e1938, "Player", "Script", Unk_PlayerScript::StateFactory,
                StringToStringId("Script", true), 2);
}
static struct Unk_Init478 { Unk_Init478() { RegisterStates(); } } s_init478;
