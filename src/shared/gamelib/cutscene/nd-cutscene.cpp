// shared/src/gamelib/cutscene/nd-cutscene.cpp (TU 975)
// Address range 0x9566c0..0x959d21, 55 functions (44 reconstructed here).
// Path evidence: the assert file string 'c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/
// cutscene/nd-cutscene.cpp' in SetupAttachSystem (unique-cpp-path-string).
// Reconstructed by o55-glib-3.
//
// NdCutscene (type record g_16e29e8, parent Process, vtable 0x14e89a8, 0x160 bytes [N: the
// registration strings in the static initialiser 0x959c40]) plays one cutscene of a sequence for
// its parent NdCutsceneController ['No NdCutsceneController parent process!'].  It is spawned with an
// NdCutsceneSpawnInfo ['No NdCutsceneSpawnInfo user data pointer!'] naming the cutscene, looks the
// cutscene up (sub_075cfb0), allocates per-actor / per-track / attach arrays, a playback clock
// (Unk_CutsceneClock) and a camera block, and has two states [N: state records]:
//   Active (g_16e2b80, vtable 0x14e8b40, priority 5): Update advances the clock (sub_09577a0) and,
//          when it reports the end, stops and notifies the controller (event 0xcaa880ee);
//          OnEvent handles stop / pause / loop / speed / frame / restart events.
//   Idle   (g_16e2ba0, vtable 0x14e8b88, priority 6): no behaviour.
// Event ids and the meaning of the NdCutscene fields are [I] unless noted; the message hashes are
// kept as numbers.
//
// Left out (not reconstructed, no stubs): 0x956d20 (BoundFrame by value: the fallback passes
// an extra 0 in esi to sub_0a7b8e0, whose declared prototype has one argument), 0x956d60
// (BeginPlaying body, 951 bytes), 0x9572f0 (actor animation request through a 0x60-byte
// structure of unknown layout), 0x957650 and 0x957e50 (camera manager calls with unknown
// argument structures), 0x9577a0 (clock update and debug print, 1614 bytes), 0x958470
// (camera locator interpolation, inlined quaternion code), 0x958770 (1463 bytes), 0x958dc0
// (updateLight: needs the light-table layout at +0x30/+0x40/+0x48, not declared in
// unk/render.h), 0x958f80 (851 bytes), 0x9593d0 (polymorphic calls on an object of unknown
// class).  They are declared as members where reconstructed code calls them.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/process.h"         // Process, Unk_ProcessSpawnInfo, Unk_Event, sub_0a71ca0, sub_0beb8e0
#include "unk/ndlib-util.h"      // BoxedValue accessors sub_0becf70 / sub_0bed080, sub_0be8750
#include "unk/game-object.h"     // Unk_ProcessStateObj, Unk_StateRecord, Unk_ParticleRef, g_16970f0
#include "unk/anim-layer.h"      // Unk_AttachSystem, Unk_AttachPointSpec
#include "unk/gamelib-script.h"  // sub_07e05f0
#include "unk/startup.h"         // g_1524a70, PushAllocator, PopAllocator
#include "unk/level.h"           // Unk_GameIface
#include "unk/sfx-process.h"     // g_1622210, sub_0718fb0
#include "unk/render.h"          // g_1512e98, sub_0a60830, sub_0a60c20
#include "unk/profiling.h"       // g_1773ad0
#include "unk/cutscene.h"
#include "../../corelib/memory/allocator-heap.h"   // AllocatorHeap

#define ND_CUTSCENE_FILE "c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/cutscene/nd-cutscene.cpp"

void* operator new(size_t size);
void* operator new[](size_t size);
inline void* operator new(size_t, void* p) noexcept { return p; }

// Spawn info user data (Unk_ProcessSpawnInfo::field_28) ['No NdCutsceneSpawnInfo user data
// pointer!' N].  Offsets [V 0x95683e..0x956893].
struct NdCutsceneSpawnInfo
{
    Process*  m_pController;  // +0x00 [V] parent NdCutsceneController
    U32       m_cutsceneId;   // +0x08 [V] sub_075cfb0
    bool      m_0c;           // +0x0c [V] -> NdCutscene +0xc8
    bool      m_0d;           // +0x0d [V] -> NdCutscene +0x13d
    U8        pad_0e[2];
    U32       m_10;           // +0x10 [V] -> NdCutscene +0xe0
    U32       pad_14;
    EntitySpawner* m_pSpawner;  // +0x18 [V] -> NdCutscene +0xf8 (sub_0796fb0)
    void*     m_20;           // +0x20 [V] -> NdCutscene +0xf0
};

// {handle record, id} with a zeroing constructor [V new[] loop 0x9568f0].  INFERRED type.
struct Unk_CsProcessRef
{
    Unk_ProcessHandleRec* m_pRec;   // +0x00
    U32                   m_id;     // +0x08
    Unk_CsProcessRef() : m_pRec(NULL), m_id(0) {}
};

struct Unk_CsAttachSlot { U8 m_data[0x20]; };   // +0x120 elements [V stride 0x959312]; content UNRESOLVED
struct Unk_CsCamera     { U8 m_data[0x50]; };   // +0x140 [V operator new(0x50)]; written by 0x958470

class NdCutscene : public Process
{
public:
    NdCutscene();
    virtual ~NdCutscene();
    virtual void vf_10(I64 delta, uintptr_t lo, uintptr_t hi);   // +0x010 0x956bb0
    virtual void vf_58();                                       // +0x058 0x9597b0 go to Active
    virtual I32  vf_60(Unk_ProcessSpawnInfo* pInfo);            // +0x060 0x956810
    virtual void vf_70();                                       // +0x070 0x956cf0
    virtual void vf_158();                                      // +0x158 0x956a90
    virtual void vf_180();                                      // +0x180 0x9597f0 go to Idle

    class Active;
    class Idle;

    bool  sub_0956ac0() const;
    void  sub_0956ad0();
    static void sub_0957120();
    void  SetupAttachSystem();                                  // 0x957140 [N assert function name]
    void  sub_09572f0(Process* pActor, U32 animId, const Unk_CsActorAnimInfo* pInfo, bool flag,
                      float frame);                              // not reconstructed
    void  sub_09575a0();
    bool  sub_09577a0();                                        // not reconstructed
    void  sub_0957df0();
    void  sub_0957e20();
    void  sub_0957e50(float t);                                 // not reconstructed
    void  sub_0957f90(Process* pActor, float t);
    void  sub_0958040(Process* pActor, const Unk_CsActorEntry* pEntry);
    void  sub_09581d0();
    void* sub_0958d30();
    Unk_CsAttachSlot* sub_09592e0(U32 id);
    U32*  sub_0959330(U32 key);
    U32*  sub_0959380(U32 key);
    void  sub_0959630();
    void  sub_09596a0();
    void  sub_09596b0();
    void  sub_0959730(bool paused);

    bool                  m_c8;            // +0xc8 [V] spawn info +0x0c
    Unk_ProcessHandleRec* m_ctrlRec;       // +0xd0 [V] controller handle
    U32                   m_ctrlId;        // +0xd8 [V]
    U32                   pad_dc;
    U32                   m_e0;            // +0xe0 [V] spawn info +0x10; compared with controller +0x3d0 - 1
    Unk_Cutscene*         m_pCutscene;     // +0xe8 [V]
    void*                 m_f0;            // +0xf0 [V] spawn info +0x20
    EntitySpawner*        m_pSpawner;      // +0xf8 [V] spawn info +0x18
    U32                   m_100;           // +0x100 [V] sound handle passed to sub_0718fb0 [I]
    float                 m_104;           // +0x104 [V] -1 after sub_0957df0
    Unk_CsProcessRef*     m_actors;        // +0x108 [V] m_numActors handles
    bool*                 m_actorDone;     // +0x110 [V] m_numActors flags
    U32*                  m_118;           // +0x118 [V] m_numTracks values
    Unk_CsAttachSlot*     m_120;           // +0x120 [V] m_numAttach slots
    Unk_CutsceneClock*    m_pClock;        // +0x128 [V]
    bool                  m_130;           // +0x130 [V] sound paused [I]
    float                 m_134;           // +0x134 [V] 1.0; playback speed [I]
    U32                   m_138;           // +0x138 [V]
    bool                  m_13c;           // +0x13c [V]
    bool                  m_13d;           // +0x13d [V] spawn info +0x0d; 'CAPTURING' when set
    Unk_CsCamera*         m_140;           // +0x140 [V]
    Unk_Tu1126Array*      m_148;           // +0x148 [V]
    Unk_ParticleRef*      m_particles;     // +0x150 [V] 0x100 entries
    U32                   m_numParticles;  // +0x158 [V] at most 0x100
};

class NdCutscene::Active : public Unk_ProcessStateObj
{
public:
    virtual ~Active();
    virtual void OnEvent(Unk_Event* pEvent);
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);
};

class NdCutscene::Idle : public Unk_ProcessStateObj
{
public:
    virtual ~Idle();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);
};

Unk_TypeRecord  g_16e29e8;   // type record "NdCutscene"
Unk_StateRecord g_16e2b80;   // "Active"
Unk_StateRecord g_16e2ba0;   // "Idle"
U8              g_16e2a80[0x100];   // heap memory of the light setup allocator [V 0x9575c2]

// NdCutsceneController members read here (nd-cutscene-controller.cpp, TU 749, not reconstructed).
// INFERRED file-local accessors; offsets [V].
static inline U32 Unk_CtrlSequenceCount(const Process* p)   // +0x3d0 [V 0x958250]
{
    return *(const U32*)((const U8*)p + 0x3d0);
}
static inline float Unk_CtrlStopTime(const Process* p)      // +0x3f4 [V 0x956b80]
{
    return *(const float*)((const U8*)p + 0x3f4);
}

// Record->process dereference without the validity checks, with the access hooks and fences
// (inlined at 0x9581e7 and 0x9593e7).  Same body as Unk_ProcessFromHandleNoCheck in
// unk/ai-coordinator.h, which this TU does not include.  [I helper]
static inline Process* Unk_CsLiveProcess(Unk_ProcessHandleRec* pRec)
{
    Process* p = pRec->m_pProcess;
    if (g_177157b | g_177157c)
        CheckProcessAccessConflict(p);
    if (g_177157d)
        RecordProcessAccess(p, "", 0, "");
    __builtin_ia32_lfence();
    p->field_46 = 1;
    __builtin_ia32_sfence();
    return p;
}

static_assert(offsetof(Unk_Cutscene, m_pLights) == 0x88, "Unk_Cutscene layout");
static_assert(offsetof(Unk_CutsceneClock, m_lastClipScale) == 0x8c, "Unk_CutsceneClock layout");
static_assert(sizeof(NdCutscene) == 0x160, "NdCutscene size");

static inline NdCutscene* Unk_Cs(Unk_ProcessStateObj* s)
{
    return (NdCutscene*)s->m_pOwner;
}

// @func 0x009566c0 sym=_ZL18NdCutscene_FactoryPvS_
static void* NdCutscene_Factory(void* a, void* b)
{
    (void)a;
    if (b == NULL)
        b = operator new(sizeof(NdCutscene));
    return new (b) NdCutscene();
}

// @func 0x00956770 sym=_ZN10NdCutsceneC2Ev
NdCutscene::NdCutscene()
    : m_c8(false), m_ctrlRec(NULL), m_ctrlId(0), m_e0(0), m_pCutscene(NULL), m_f0(NULL),
      m_pSpawner(NULL), m_100(0), m_104(0.0f), m_actors(NULL), m_actorDone(NULL), m_118(NULL),
      m_120(NULL), m_pClock(NULL), m_130(false), m_134(1.0f), m_138(0), m_13c(false),
      m_13d(false), m_140(NULL), m_148(NULL), m_particles(NULL), m_numParticles(0)
{
}

// @func 0x00956810
// Init: copies the spawn info, looks the cutscene up and allocates the per-cutscene arrays, the
// clock, the camera block, the TU 1126 array (0x100) and 0x100 particle references.
I32 NdCutscene::vf_60(Unk_ProcessSpawnInfo* pInfo)
{
    I32 err = Process::vf_60(pInfo);
    if (err > 0)
        return err;

    const NdCutsceneSpawnInfo* pSpawn = (const NdCutsceneSpawnInfo*)pInfo->field_28;
    if (pSpawn == NULL) {
        sub_0a7f2f0(this, "No NdCutsceneSpawnInfo user data pointer!");
        return 0xcf10002;
    }
    Process* pController = pSpawn->m_pController;
    if (pController == NULL) {
        sub_0a7f2f0(this, "No NdCutsceneController parent process!");
        return 0xcf10002;
    }
    m_c8 = pSpawn->m_0c;
    m_13d = pSpawn->m_0d;
    m_ctrlRec = pController->m_pHandle;
    m_ctrlId = pController->field_8c;
    m_e0 = pSpawn->m_10;
    m_f0 = pSpawn->m_20;
    m_pSpawner = pSpawn->m_pSpawner;

    Unk_Cutscene* pCutscene = sub_075cfb0(pSpawn->m_cutsceneId);
    m_pCutscene = pCutscene;
    if (pCutscene == NULL) {
        // The name argument is the empty string in this build [V 0x956a6c] (the id-to-string
        // lookup is compiled out).
        sub_0a7f2f0(this, "LookupCutscene failed for %s!", "");
        return 0xcf10005;
    }

    m_actors = new Unk_CsProcessRef[pCutscene->m_numActors];
    m_actorDone = new bool[pCutscene->m_numActors];
    m_118 = new U32[pCutscene->m_numTracks];
    m_120 = new Unk_CsAttachSlot[pCutscene->m_numAttach];
    m_140 = new Unk_CsCamera;
    m_pClock = new Unk_CutsceneClock;
    sub_0754f40(m_pClock, (const uint8_t*)pCutscene);

    Unk_Tu1126Array* pArr = (Unk_Tu1126Array*)operator new(sizeof(Unk_Tu1126Array));
    sub_0a0cbe0(pArr);
    m_148 = pArr;
    sub_0a0cbf0(pArr, 0x100);

    m_particles = new Unk_ParticleRef[0x100];

    U32 flags = m_flags;
    if (m_c8) {
        flags |= 0x40000;
        m_flags = flags;
    }
    m_flags = (flags & 0xfdfdffff) | 0x2000000;
    return 0;
}

// @func 0x00956a90
// OnKillProcess: stops the cutscene when it is still Active.
void NdCutscene::vf_158()
{
    if (sub_0956ac0())
        sub_0956ad0();
    Process::vf_158();
}

// @func 0x00956ac0
// Current state is SID 0xc82fa912 (the Active state [I]).
bool NdCutscene::sub_0956ac0() const
{
    return sub_0a7f180(this, 0xc82fa912);
}

// @func 0x00956ad0
// Stop [I]: removes the cutscene lights, hands the controller's time (+0x3f4) to sub_0957e50
// (0 when +0xc8 is set or the controller is gone) and notifies the replay manager.
void NdCutscene::sub_0956ad0()
{
    sub_0957e20();
    float t;
    if (m_c8) {
        t = 0.0f;
    } else {
        Process* pController = Unk_ProcessFromHandle(m_ctrlRec, m_ctrlId);
        t = pController ? Unk_CtrlStopTime(pController) : 0.0f;
    }
    sub_0957e50(t);
    g_1773ad0.sub_0a84e70(0);
}

// @func 0x00956bb0
void NdCutscene::vf_10(I64 delta, uintptr_t lo, uintptr_t hi)
{
    Process::vf_10(delta, lo, hi);
    char* q = (char*)m_actors;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_actors = (Unk_CsProcessRef*)(q + delta);
    q = (char*)m_actorDone;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_actorDone = (bool*)(q + delta);
    q = (char*)m_118;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_118 = (U32*)(q + delta);
    q = (char*)m_120;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_120 = (Unk_CsAttachSlot*)(q + delta);
    q = (char*)m_140;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_140 = (Unk_CsCamera*)(q + delta);
    q = (char*)m_pClock;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_pClock = (Unk_CutsceneClock*)(q + delta);
    if (m_148) {
        sub_0a0cc40(m_148, delta, lo, hi);
        q = (char*)m_148;
        if (q < (char*)hi && q >= (char*)lo && q)
            m_148 = (Unk_Tu1126Array*)(q + delta);
    }
    q = (char*)m_particles;
    if (q < (char*)hi && q >= (char*)lo && q)
        m_particles = (Unk_ParticleRef*)(q + delta);
}

// @func 0x00956cf0
void NdCutscene::vf_70()
{
    vf_180();
}

// @func 0x00956d00
U32 sub_0956d00(const Process* p)
{
    return ((const NdCutscene*)p)->m_pCutscene->m_id;
}

// @func 0x00956d10
const char* sub_0956d10(const Process* p)
{
    return ((const NdCutscene*)p)->m_pCutscene->m_name;
}

// @func 0x00957120
void NdCutscene::sub_0957120()
{
    g_1524a70.field_00->vf_118();
}

// @func 0x00957140
// SetupAttachSystem [N assert function name]: fills the controller's attach system with the
// cutscene's attach points, then with m_numGenAttach points named sub_0be8750(0xf9918b05, i).
void NdCutscene::SetupAttachSystem()
{
    Process* pController = Unk_ProcessFromHandle(m_ctrlRec, m_ctrlId);
    Unk_AttachSystem* pAttachSystem = (Unk_AttachSystem*)sub_07e05f0(pController);
    U32 numPointsRequired = m_pCutscene->m_numAttach + m_pCutscene->m_numGenAttach;
    RECON_ASSERTF(pAttachSystem->m_allocCount >= numPointsRequired,
                  "pAttachSystem->GetAllocCount() >= numPointsRequired", ND_CUTSCENE_FILE,
                  "SetupAttachSystem", 0x2e7,
                  "AttachSystem has too few points! Need %d, have %d!", numPointsRequired,
                  pAttachSystem->m_allocCount);
    sub_0a051d0(pAttachSystem);
    for (U32 i = 0; i < (U32)m_pCutscene->m_numAttach; i++) {
        const Unk_CsAttachEntry& e = m_pCutscene->m_attach[i];
        Unk_AttachPointSpec spec(e.m_id, *e.m_pLoc);
        sub_0a05200(pAttachSystem, &spec);
    }
    for (U32 i = 0; i < (U32)m_pCutscene->m_numGenAttach; i++) {
        Unk_AttachPointSpec spec(sub_0be8750(0xf9918b05, i, true));
        sub_0a05200(pAttachSystem, &spec);
    }
}

// @func 0x009575a0
// Adds the cutscene lights (sub_0a60830 kind 1) under a heap allocator bound to g_16e2a80.
void NdCutscene::sub_09575a0()
{
    AllocatorHeap heap;
    heap.sub_0c7ec20(g_16e2a80, 0x100);
    PushAllocator((Unk_Allocator*)&heap, "", 0, "");
    if (m_pCutscene->m_pLights) {
        uint32_t out = 0;
        sub_0a60830(g_1512e98 + 0x650, NULL, m_pCutscene->m_pLights, 1, NULL, &out);
    }
    PopAllocator();
}

// @func 0x00957df0
void NdCutscene::sub_0957df0()
{
    m_100 = 0;
    m_104 = -1.0f;
    m_pClock->Seek((float)m_pClock->m_numFrames + -0.1f);
}

// @func 0x00957e20
// Removes the cutscene lights.
void NdCutscene::sub_0957e20()
{
    if (m_pCutscene->m_pLights)
        sub_0a60c20(g_1512e98 + 0x650, m_pCutscene->m_pLights);
}

// @func 0x00957f90
// Sends 0xd9cb0c6d (0, t) to an actor (no sender) and clears bit 2 of its draw control's +0x28.
void NdCutscene::sub_0957f90(Process* pActor, float t)
{
    Unk_ProcessHandleRec* targetRec = NULL;
    U32 targetPid = 0;
    if (pActor) {
        targetRec = pActor->m_pHandle;
        targetPid = pActor->field_8c;
    }
    Unk_BoxedValue p0, p1, p2, p3, r;
    *(I32*)&p0.m_value = 0;
    p0.m_type = 2;
    *(float*)&p1.m_value = t;
    p1.m_type = 6;
    p2.m_value = 0;
    p2.m_type = 0;
    p3.m_value = 0;
    p3.m_type = 0;
    sub_0a71ca0(&r, NULL, 0, 0xd9cb0c6d, targetRec, targetPid, &p0, &p1, &p2, &p3);
    ((U8*)sub_07e0050(pActor))[0x28] &= ~4;
}

// @func 0x00958040
// On a clip change the actor gets its clip animation (sub_09572f0); otherwise event 0x8c87ce3f
// with the clip fraction.
void NdCutscene::sub_0958040(Process* pActor, const Unk_CsActorEntry* pEntry)
{
    if (m_pClock->m_clipChanged) {
        Process* pController = Unk_ProcessFromHandle(m_ctrlRec, m_ctrlId);
        const Unk_CsActorAnimInfo* pInfo = sub_0756f10(pController, pEntry->m_id);
        sub_09572f0(pActor, pEntry->m_clipAnims[m_pClock->m_clip], pInfo, false, m_pClock->m_clipFrac);
        return;
    }
    Unk_ProcessHandleRec* targetRec = NULL;
    U32 targetPid = 0;
    if (pActor) {
        targetRec = pActor->m_pHandle;
        targetPid = pActor->field_8c;
    }
    Unk_BoxedValue p0, p1, p2, p3, r;
    *(float*)&p0.m_value = m_pClock->m_clipFrac;
    p0.m_type = 6;
    *(I32*)&p1.m_value = 0;
    p1.m_type = 2;
    p2.m_value = 0;
    p2.m_type = 0;
    p3.m_value = 0;
    p3.m_type = 0;
    sub_0a71ca0(&r, NULL, 0, 0x8c87ce3f, targetRec, targetPid, &p0, &p1, &p2, &p3);
}

// @func 0x009581d0
// Per frame: updates every live actor not yet released (sub_0958040).  In the last cutscene of
// the controller's sequence (+0xe0 >= controller +0x3d0 - 1) an actor whose start offset has
// been reached at the end frame (m_20) is released once (m_actorDone, sub_0957f90).  The other
// loop still calls sub_0756f10 and ignores the result [V 0x9582c2].
void NdCutscene::sub_09581d0()
{
    Process* pController = Unk_CsLiveProcess(m_ctrlRec);
    if (m_pCutscene->m_numActors == 0)
        return;
    if (m_e0 < Unk_CtrlSequenceCount(pController) - 1) {
        for (U32 i = 0; i < (U32)m_pCutscene->m_numActors; i++) {
            const Unk_CsActorEntry* pEntry = &m_pCutscene->m_actors[i];
            Process* pActor = sub_0756e40(pController, pEntry->m_id);
            if (pActor == NULL || m_actorDone[i])
                continue;
            sub_0958040(pActor, pEntry);
            if (!m_c8)
                sub_0756f10(pController, pEntry->m_id);
        }
        return;
    }
    float rate = m_pClock->m_frameRate;
    float frame = rate * m_pClock->m_delta + m_pClock->m_frame;
    for (U32 i = 0; i < (U32)m_pCutscene->m_numActors; i++) {
        const Unk_CsActorEntry* pEntry = &m_pCutscene->m_actors[i];
        Process* pActor = sub_0756e40(pController, pEntry->m_id);
        if (pActor == NULL || m_actorDone[i])
            continue;
        sub_0958040(pActor, pEntry);
        if (m_c8)
            continue;
        const Unk_CsActorAnimInfo* pInfo = sub_0756f10(pController, pEntry->m_id);
        float t = pInfo ? pInfo->m_18 : 0.0f;
        if (t * rate + frame >= (float)m_pCutscene->m_20) {
            m_actorDone[i] = true;
            sub_0957f90(pActor, t);
        }
    }
}

// @func 0x00958d30
// Attach system of the controller (sub_07e05f0).
void* NdCutscene::sub_0958d30()
{
    return sub_07e05f0(Unk_ProcessFromHandle(m_ctrlRec, m_ctrlId));
}

// @func 0x009592e0
Unk_CsAttachSlot* NdCutscene::sub_09592e0(U32 id)
{
    for (U32 i = 0; i < (U32)m_pCutscene->m_numAttach; i++) {
        if (m_pCutscene->m_attach[i].m_id == id)
            return &m_120[i];
    }
    return NULL;
}

// @func 0x00959330
U32* NdCutscene::sub_0959330(U32 key)
{
    for (U32 i = 0; i < (U32)m_pCutscene->m_numTracks; i++) {
        if (m_pCutscene->m_tracks[i].m_00 == key)
            return &m_118[i];
    }
    return NULL;
}

// @func 0x00959380
U32* NdCutscene::sub_0959380(U32 key)
{
    for (U32 i = 0; i < (U32)m_pCutscene->m_numTracks; i++) {
        if (m_pCutscene->m_tracks[i].m_04 == key)
            return &m_118[i];
    }
    return NULL;
}

// @func 0x00959630
// Kills the spawned particles.
void NdCutscene::sub_0959630()
{
    for (U32 i = 0; i < m_numParticles; i++)
        sub_08ce0a0(g_16970f0, &m_particles[i], false);
    m_numParticles = 0;
    sub_08cd610(g_16970f0, false);
}

// @func 0x009596a0
// Empty.  UNRESOLVED: arguments (no callers found).
void NdCutscene::sub_09596a0()
{
}

// @func 0x009596b0
// Restart [I]: kills the particles and re-initialises the clock.
void NdCutscene::sub_09596b0()
{
    sub_0959630();
    sub_0754f40(m_pClock, (const uint8_t*)m_pCutscene);
}

// @func 0x00959730
// Pauses / resumes the sound (sub_0718fb0 mode 3 / 2) when the state changes.
// bool argument: the store of +0x130 is not normalised [V 0x95976f] and the inlined copy in
// OnEvent relies on 0/1 values of +0x130 [V 0x959907].
void NdCutscene::sub_0959730(bool paused)
{
    if (m_130 == paused)
        return;
    sub_0718fb0(&g_1622210, m_100, !paused | 2, 0, 0);
    m_130 = paused;
}

// @func 0x00959780
Unk_ProcessStateObj* NdCutscene::Active::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Active* s = new Active;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x009597b0
void NdCutscene::vf_58()
{
    sub_0a802a0(this, &g_16e2b80);
}

// @func 0x009597c0
Unk_ProcessStateObj* NdCutscene::Idle::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Idle* s = new Idle;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x009597f0
void NdCutscene::vf_180()
{
    sub_0a802a0(this, &g_16e2ba0);
}

// @func 0x00959810 sym=_ZN10NdCutsceneD0Ev

// @func 0x00959800 sym=_ZN10NdCutsceneD2Ev
NdCutscene::~NdCutscene()
{
}

// @func 0x00959840 sym=_ZN10NdCutscene6ActiveD0Ev

// @func 0x00959830 sym=_ZN10NdCutscene6ActiveD2Ev
NdCutscene::Active::~Active()
{
}

// @func 0x00959860
// Event handler of the Active state.
void NdCutscene::Active::OnEvent(Unk_Event* pEvent)
{
    NdCutscene* pCs = Unk_Cs(this);
    switch (pEvent->m_message) {
    case 0xc799f880:   // stop
        pCs->sub_0956ad0();
        pCs->vf_180();
        return;
    case 0xa2414c64:   // toggle sound pause
        pCs->sub_0959730(!pCs->m_130);
        break;
    case 0xc60a4049:   // toggle looping (g_1520560 +2: 'LOOPING' in the debug print)
        g_1520560[2] ^= 1;
        break;
    case 0x73534589: {   // speed = param 0 (default 1.0)
        const Unk_BoxedValue* p = pEvent->m_numParams > 0 ? &pEvent->m_params[0] : &g_17697c0;
        pCs->m_134 = sub_0bed080(Unk_AsBoxed(p), 1.0f);
        break;
    }
    case 0xc4d202: {     // +0x138 = param 0 (default 0), sound paused
        const Unk_BoxedValue* p = pEvent->m_numParams > 0 ? &pEvent->m_params[0] : &g_17697c0;
        pCs->m_138 = sub_0becf70(Unk_AsBoxed(p), 0);
        pCs->sub_0959730(true);
        break;
    }
    case 0x685eb459:   // restart
        pCs->sub_09596b0();
        break;
    }
}

// @func 0x00959a30
void NdCutscene::Active::Enter()
{
}

// @func 0x00959a40
void NdCutscene::Active::Exit()
{
}

// @func 0x00959a50
// Advances the cutscene; at the end stops it, goes Idle and sends 0xcaa880ee (+0xe0, clock
// overflow, speed) to the controller.
void NdCutscene::Active::Update()
{
    NdCutscene* pCs = Unk_Cs(this);
    if (pCs->sub_09577a0())
        return;
    pCs->sub_0956ad0();
    float overflow = pCs->m_pClock->m_overflow;
    pCs->vf_180();
    Unk_ProcessHandleRec* senderRec = NULL;
    U32 senderPid = 0;
    if (pCs) {
        senderRec = pCs->m_pHandle;
        senderPid = pCs->field_8c;
    }
    Unk_ProcessHandleRec* targetRec = NULL;
    U32 targetPid = 0;
    if (Process* pController = Unk_ProcessFromHandle(pCs->m_ctrlRec, pCs->m_ctrlId)) {
        targetRec = pController->m_pHandle;
        targetPid = pController->field_8c;
    }
    Unk_BoxedValue p0, p1, p2, p3, r;
    *(U32*)&p0.m_value = pCs->m_e0;
    p0.m_type = 3;
    *(float*)&p1.m_value = overflow;
    p1.m_type = 6;
    *(float*)&p2.m_value = pCs->m_134;
    p2.m_type = 6;
    p3.m_value = 0;
    p3.m_type = 0;
    sub_0a71ca0(&r, senderRec, senderPid, 0xcaa880ee, targetRec, targetPid, &p0, &p1, &p2, &p3);
}

// @func 0x00959bf0 sym=_ZN10NdCutscene4IdleD0Ev

// @func 0x00959be0 sym=_ZN10NdCutscene4IdleD2Ev
NdCutscene::Idle::~Idle()
{
}

// @func 0x00959c10
void NdCutscene::Idle::Enter()
{
}

// @func 0x00959c20
void NdCutscene::Idle::Exit()
{
}

// @func 0x00959c30
void NdCutscene::Idle::Update()
{
}

// @func 0x00959c40 sym=_GLOBAL__sub_I_nd_cutscene.cpp
struct Unk_Init975
{
    Unk_Init975()
    {
        sub_0beb8e0(&g_16e29e8, (void*)"NdCutscene", StringToStringId("NdCutscene", true),
                    NdCutscene_Factory, 0x10000, StringToStringId("Process", true));
        __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_16e29e8, g_1520448);
        sub_001b9a0(&g_16e2b80, "NdCutscene", "Active", NdCutscene::Active::StateFactory,
                    StringToStringId("Active", true), 5);
        sub_001b9a0(&g_16e2ba0, "NdCutscene", "Idle", NdCutscene::Idle::StateFactory,
                    StringToStringId("Idle", true), 6);
    }
};
static Unk_Init975 s_init975;
