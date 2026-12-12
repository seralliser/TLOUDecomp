// process-character-sync-new.cpp
//
// TU 484 (0x4b9600..0x4ba076, 24 functions).  Reconstruction by o55-weap-1.
// Original path (assert file string of AddCharacter / RemoveCharacter, unique-cpp-path-string):
//   c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/player/process-character-sync-new.cpp
//
// ProcessCharacterSyncNew: a plain Process (vtable 0x14ba300, 54 slots: Process's 48 + 6 new;
// sizeof 0x100 [V factory]) holding handles of up to kMaxSyncChar (3) characters.  Unlike
// ProcessCharacterSync (process-character-sync.cpp, an NdGameObject) it does not take over the
// characters' anim data: it registers itself in the anim manager g_172ad80's per-bucket lists
// (sub_04b9670, columns chosen by the bits of m_buckets) at Init and on every update, and kills
// itself as soon as one of its characters is gone.  Its Process slot +0xa8 forwards buckets 1..4
// of event kind 4 to the new slots +0x180..+0x198 (all empty here).
//
// Names with image evidence: ProcessCharacterSyncNew, ProcessCharacterSyncNew::Active
// (registrations in the static initialiser 0x4b9fd0), AddCharacter / RemoveCharacter (assert
// function names), kMaxSyncChar / m_numChars (assert text 'm_numChars < kMaxSyncChar').  Other
// names [I].
//
// Class layout: file-local overlay (the type is created by name through the type factory; no
// other TU reaches its members).
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/process.h"
#include "unk/ndlib-util.h"     // Unk_TypeRecord, StringToStringId
#include "unk/memory.h"         // Unk_SpinLockAcquire / Release
#include "unk/game-object.h"    // Unk_StateRecord, Unk_ProcessStateObj, sub_0a802a0
#include "unk/anim-layer.h"     // Unk_AnimMgr, g_172ad80
#include "unk/game-player.h"    // sub_04b9670

void* operator new(size_t size);
void  operator delete(void* p) noexcept;
inline void* operator new(size_t, void* p) noexcept { return p; }

#define PCS_NEW_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/player/process-character-sync-new.cpp"

// File-local overlay (see the header comment).
class ProcessCharacterSyncNew : public Process
{
public:
    ProcessCharacterSyncNew()   // inlined into the factory: clears only the handles [V 0x4b9e41]
    {
        m_hChars[0].m_pRec = NULL;
        m_hChars[0].m_id = 0;
        m_hChars[1].m_pRec = NULL;
        m_hChars[1].m_id = 0;
        m_hChars[2].m_pRec = NULL;
        m_hChars[2].m_id = 0;
    }
    virtual ~ProcessCharacterSyncNew();                // +0x000 D1 0x4b9f40, +0x008 D0 0x4b9f50
    virtual void vf_58();                              // +0x058 0x4b9f30 request "Active"
    virtual I32  vf_60(Unk_ProcessSpawnInfo* pInfo);   // +0x060 0x4b9600 Init
    virtual I32  vf_68(Unk_ProcessSpawnInfo* pInfo);   // +0x068 0x4b9630
    virtual void vf_158();                             // +0x158 0x4b9c80 OnKillProcess
    // --- slots introduced by ProcessCharacterSyncNew (empty here) ---
    virtual void vf_180();                             // +0x180 0x4b9f70 bucket 1
    virtual void vf_188();                             // +0x188 0x4b9de0 bucket 2
    virtual void vf_190();                             // +0x190 0x4b9df0 bucket 3
    virtual void vf_198();                             // +0x198 0x4b9e00 bucket 4
    virtual void vf_1a0(Process* pChar);               // +0x1a0 0x4b9f80 after RemoveCharacter(notify)
    virtual void vf_1a8(Process* pChar);               // +0x1a8 0x4b9f90 after AddCharacter

    void AddCharacter(Process* pChar);                 // 0x4b9940 [N]
    void RemoveCharacter(Process* pProcess, bool notify);   // 0x4b9ab0 [N]

    class Active;

    enum { kMaxSyncChar = 3 };                         // [N assert text; value V cmp 3]
    Unk_ProcessHandle m_hChars[kMaxSyncChar];          // +0xc8 [V]
    U32               m_numChars;                      // +0xf8 [N assert text]
    U32               m_buckets;                       // +0xfc [V] anim-manager columns (bits 0..4); 0 after Init
};

// State "Active" (vtable 0x14ba4c0, 7 slots); only Update is overridden.
class ProcessCharacterSyncNew::Active : public Unk_ProcessStateObj
{
public:
    virtual ~Active();                                 // 0x4b9fa0 / 0x4b9fb0
    virtual void Update();                             // +0x28 0x4b9e90
    static Unk_ProcessStateObj* StateFactory(const Unk_StateRecord* pRecord, void* pMem);   // 0x4b9f00
};

Unk_TypeRecord  g_15ea6b0;   // "ProcessCharacterSyncNew"
Unk_StateRecord g_15ea740;   // ProcessCharacterSyncNew "Active", priority 4

// INFERRED helper: the handle names a live process (no access hooks).  [V 0x4b9990..0x4b9a58]
static inline bool HandleValid(const Unk_ProcessHandle& h)
{
    if (h.m_pRec == NULL || h.m_id == 0)
        return false;
    Process* p = h.m_pRec->m_pProcess;
    return p != NULL && p->field_8c == h.m_id;
}

// @func 0x004b9600
// Init.
I32 ProcessCharacterSyncNew::vf_60(Unk_ProcessSpawnInfo* pInfo)
{
    m_numChars = 0;
    I32 r = Process::vf_60(pInfo);
    m_buckets = 0;
    return r;
}

// @func 0x004b9630
// Second init step: register in the anim manager's lists, then the base step.
I32 ProcessCharacterSyncNew::vf_68(Unk_ProcessSpawnInfo* pInfo)
{
    sub_04b9670(g_172ad80, this, m_buckets);
    return Process::vf_68(pInfo);
}

// @func 0x004b9670
// Under the anim manager's lock, append the handle of pProcess ({NULL, 0} for NULL) to each column
// k (0..4) whose bit is set in `flags`.  No bounds check on the 32 rows [V].
void sub_04b9670(void* pMgr, Process* pProcess, U32 flags)
{
    Unk_AnimMgr* pAnimMgr = (Unk_AnimMgr*)pMgr;
    Unk_SpinLockAcquire(&pAnimMgr->m_lock.m_word);
    if (pProcess) {
        for (U32 k = 0; k < 5; k++) {
            if (flags & (1u << k)) {
                const U32 n = pAnimMgr->m_2a08[k]++;
                pAnimMgr->m_2008[n][k].m_00 = (uint64_t)pProcess->m_pHandle;
                pAnimMgr->m_2008[n][k].m_08 = pProcess->field_8c;
            }
        }
    } else {
        for (U32 k = 0; k < 5; k++) {
            if (flags & (1u << k)) {
                const U32 n = pAnimMgr->m_2a08[k]++;
                pAnimMgr->m_2008[n][k].m_00 = 0;
                pAnimMgr->m_2008[n][k].m_08 = 0;
            }
        }
    }
    Unk_SpinLockRelease(&pAnimMgr->m_lock.m_word);
}

// @func 0x004b9940
// AddCharacter [N]: remove pChar first (no notification), assert room, then store its handle in
// the first slot whose handle is dead; with all three slots live it returns without adding [V].
void ProcessCharacterSyncNew::AddCharacter(Process* pChar)
{
    RemoveCharacter(pChar, false);
    RECON_ASSERT(m_numChars < kMaxSyncChar, "m_numChars < kMaxSyncChar", PCS_NEW_FILE, "AddCharacter", 0x37);

    U32 i;
    for (i = 0; i < kMaxSyncChar; i++) {
        if (!HandleValid(m_hChars[i]))
            break;
    }
    if (i == kMaxSyncChar)
        return;

    Unk_ProcessHandle& h = m_hChars[i];
    h.m_pRec = pChar ? pChar->m_pHandle : NULL;
    h.m_id = pChar ? pChar->field_8c : 0;
    m_numChars++;
    vf_1a8(pChar);
}

// @func 0x004b9aa0
// UNRESOLVED: empty function without callers or table references; parameters unknown.
void sub_04b9aa0()
{
}

// @func 0x004b9ab0
// RemoveCharacter [N]: find pProcess among the first m_numChars handles (resolved with the access
// hooks), clear its slot, move the later slots down one place and decrement the count; then
// vf_1a0(pProcess) when `notify`.  The last slot is not cleared after the move (original).
void ProcessCharacterSyncNew::RemoveCharacter(Process* pProcess, bool notify)
{
    RECON_ASSERT(pProcess, "pProcess", PCS_NEW_FILE, "RemoveCharacter", 0x4e);
    for (U32 i = 0; i < m_numChars; i++) {
        if (Unk_ProcessFromHandle(m_hChars[i].m_pRec, m_hChars[i].m_id) != pProcess)
            continue;
        m_hChars[i].m_pRec = NULL;
        m_hChars[i].m_id = 0;
        for (U32 j = i + 1; j < kMaxSyncChar; j++) {
            m_hChars[j - 1].m_id = m_hChars[j].m_id;
            m_hChars[j - 1].m_pRec = m_hChars[j].m_pRec;
        }
        m_numChars--;
        if (notify)
            vf_1a0(pProcess);
        return;
    }
}

// @func 0x004b9c70
// RemoveCharacter(pProcess, true).
void sub_04b9c70(ProcessCharacterSyncNew* self, Process* pProcess)
{
    self->RemoveCharacter(pProcess, true);
}

// @func 0x004b9c80
// OnKillProcess: clear the handles that still name a live process (resolved with the access
// hooks), zero the count, then the base.
void ProcessCharacterSyncNew::vf_158()
{
    for (U32 i = 0; i < m_numChars; i++) {
        if (Unk_ProcessFromHandle(m_hChars[i].m_pRec, m_hChars[i].m_id)) {
            m_hChars[i].m_pRec = NULL;
            m_hChars[i].m_id = 0;
        }
    }
    m_numChars = 0;
    Process::vf_158();
}

// @func 0x004b9d90
// Process slot +0xa8: for kind 4, buckets 1..4 go to vf_180 / vf_188 / vf_190 / vf_198 (jump
// table 0x10e1158).  Process::vf_a8 is declared without parameters (unk/process.h), so the body
// is a free function, as process-character-sync.cpp does for its sub_057de20.
void sub_04b9d90(ProcessCharacterSyncNew* self, U32 kind, U32 bucket)
{
    if (kind != 4)
        return;
    switch (bucket) {
    case 1: self->vf_180(); break;
    case 2: self->vf_188(); break;
    case 3: self->vf_190(); break;
    case 4: self->vf_198(); break;
    }
}

// @func 0x004b9de0
void ProcessCharacterSyncNew::vf_188()
{
}

// @func 0x004b9df0
void ProcessCharacterSyncNew::vf_190()
{
}

// @func 0x004b9e00
void ProcessCharacterSyncNew::vf_198()
{
}

// @func 0x004b9e10 sym=_ZL31ProcessCharacterSyncNew_FactoryPvS_
// Name: DB 'ProcessCharacterSyncNew::$TypeFactory' [string-evidence: type record].
static void* ProcessCharacterSyncNew_Factory(void* a, void* b)
{
    (void)a;
    if (b == NULL)
        b = operator new(sizeof(ProcessCharacterSyncNew));
    return new (b) ProcessCharacterSyncNew();
}

// @func 0x004b9e90
// Update: kill the process when one of its characters is gone, else register again in the anim
// manager's lists.
void ProcessCharacterSyncNew::Active::Update()
{
    ProcessCharacterSyncNew* pSelf = (ProcessCharacterSyncNew*)m_pOwner;
    for (U32 i = 0; i < pSelf->m_numChars; i++) {
        if (!HandleValid(pSelf->m_hChars[i])) {
            sub_0a7f5a0(pSelf);
            return;
        }
    }
    sub_04b9670(g_172ad80, pSelf, pSelf->m_buckets);
}

// @func 0x004b9f00
// Name: DB 'ProcessCharacterSyncNew::Active::$StateFactory' [string-evidence: state record].
Unk_ProcessStateObj* ProcessCharacterSyncNew::Active::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Active* s = new Active;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x004b9f30
// Go to state Active.
void ProcessCharacterSyncNew::vf_58()
{
    sub_0a802a0(this, &g_15ea740);
}

// @func 0x004b9f40
// @func 0x004b9f50 sym=_ZN23ProcessCharacterSyncNewD0Ev
ProcessCharacterSyncNew::~ProcessCharacterSyncNew()
{
}

// @func 0x004b9f70
void ProcessCharacterSyncNew::vf_180()
{
}

// @func 0x004b9f80
void ProcessCharacterSyncNew::vf_1a0(Process* pChar)
{
    (void)pChar;
}

// @func 0x004b9f90
void ProcessCharacterSyncNew::vf_1a8(Process* pChar)
{
    (void)pChar;
}

// @func 0x004b9fa0
// @func 0x004b9fb0 sym=_ZN23ProcessCharacterSyncNew6ActiveD0Ev
ProcessCharacterSyncNew::Active::~Active()
{
}

// @func 0x004b9fd0 sym=_GLOBAL__sub_I_process_character_sync_new.cpp
// Static initialiser: type "ProcessCharacterSyncNew" (parent "Process", 0x10000) and state
// "Active" (priority 4).
static void RegisterTypes()
{
    static const char kName[] = "ProcessCharacterSyncNew";
    const StringId32 id = StringToStringId(kName, true);
    sub_0beb8e0(&g_15ea6b0, (void*)kName, id, ProcessCharacterSyncNew_Factory, 0x10000,
                StringToStringId("Process", true));
    __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_15ea6b0, g_1520448);
    sub_001b9a0(&g_15ea740, kName, "Active", ProcessCharacterSyncNew::Active::StateFactory,
                StringToStringId("Active", true), 4);
}
static struct Unk_Init484 { Unk_Init484() { RegisterTypes(); } } s_init484;

static_assert(offsetof(ProcessCharacterSyncNew, m_hChars) == 0xc8, "layout");
static_assert(sizeof(ProcessCharacterSyncNew) == 0x100, "size");
