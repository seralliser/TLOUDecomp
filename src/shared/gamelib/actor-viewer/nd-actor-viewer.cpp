// nd-actor-viewer.cpp
//
// TU 718, 47 functions, 0x6f66e0 .. 0x6fa582.  Reconstruction by o55-glib-2 (module gamelib/actor-viewer).
// Original path (assert file string in FormatNameForGroupedMenuItem):
//   c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/actor-viewer/nd-actor-viewer.cpp
//
// NdActorViewer: a debug Process (type record g_16206e0, parent "Process", 0x1a0 bytes) that spawns
// up to eight NdActorViewerObject actors (TU 716) from looks and drives them from the 'Actor Viewer'
// debug menu and ten console commands.  States: Active and WaitToSpawn (which waits 601 frames, then
// spawns the looks listed in the game interface data and switches to Active).  Events [V vf_78]:
// 0xc9caf00f spawn (look name, name id, name), 0xd55e5522 rebuild the menu, 0x2fed8ba5 deselect all.
//
// Names with image evidence: NdActorViewer and its states (type / state registration strings), the
// console command names (registration strings, kept in the DB as '$cmd::<name>'), and
// FormatNameForGroupedMenuItem (assert function string).  Everything else is a placeholder.
//
// Game interface data: the object at g_1524a70.field_00 is read at byte offsets (as movie.h does):
//   +0x2e98 U8 (forced on by sub_06fa060), +0x2f80 U32 script module id, +0x3220 U32 type id of the
//   spawned actors, +0x3224 I32 number of looks spawned at start, +0x3228 const char*[] their names.
//
// Not reconstructed (left out): 0x6f6880 (1137, builds a grouped submenu with a variable-length
// array and float sizing), 0x6f6d80 (2924, fills the 'Spawn Actor' menu), and the console commands
// spawnActor 0x6f8c00, spawnActorLikeSelected 0x6f8e80, actorAnimation 0x6f9400, attachProp
// 0x6f96b0, detachProp 0x6f9c60, getFrameNumber 0x6f9e50 (call into unreconstructed animation /
// character code whose interfaces are not declared yet).
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <immintrin.h>

#include "unk/assert.h"
#include "unk/process.h"
#include "unk/startup.h"       // g_1524a70, PushAllocator, PopAllocator, Unk_AllocContext, sub_0c84a70
#include "unk/script.h"        // StringToStringId, sub_0bbdec0
#include "unk/ndlib-util.h"    // Unk_TypeRecord, sub_0becb40, sub_0bee120
#include "unk/ndlib-io.h"      // sub_09ada40, sub_0bca420, sub_0bca690
#include "unk/simd-vec.h"      // Unk_Vec4, Unk_Mat44, sub_0cd1060, sub_0c6e230
#include "unk/bound-frame.h"   // Locator
#include "unk/game-object.h"   // Unk_StateRecord, Unk_ProcessStateObj, sub_001b9a0, sub_0a802a0
#include "unk/level.h"         // Unk_DMenu*, Unk_GameIface, WantLoadInfo, AddActorWantLoad, spawner selection
#include "unk/dmenu.h"         // Unk_DMenuNode, sub_0a28da0, g_172e1a0
#include "unk/text.h"          // StringIdSelection
#include "unk/camera.h"        // sub_0748060, sub_074a110
#include "unk/render.h"        // Unk_RenderCamera, sub_0aa82a0, MsgSetThreadChannel
#include "unk/actor-viewer.h"

void* operator new(size_t size);
inline void* operator new(size_t, void* p) noexcept { return p; }

static const char s_file[] =
    "c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/actor-viewer/nd-actor-viewer.cpp";

Unk_ProcessHandle g_16206a8;           // running viewer
static volatile I32 s_actorCounter;    // bss 0x16206c0 (mem-addressed): "actor%d" numbering
Unk_TypeRecord    g_16206e0;           // type record "NdActorViewer"
Unk_StateRecord   g_1620770;           // state record NdActorViewer "Active"
Unk_StateRecord   g_1620790;           // state record NdActorViewer "WaitToSpawn"
static U8 s_cmdRec[10];                // bss 0x16206d0..0x16206d9: one registrar byte per command

// Game interface data at a byte offset (see the file header).
static inline U8* GameData() { return (U8*)Unk_GetGameIface(); }

// Handle test without the access hooks (inlined in the image, e.g. 0x6f7e20..0x6f7e3e).  INFERRED helper.
static inline bool HandleValid(const Unk_ProcessHandle& h)
{
    return h.m_pRec && h.m_id && h.m_pRec->m_pProcess && h.m_pRec->m_pProcess->field_8c == h.m_id;
}
static inline Process* ActorOf(const Unk_ActorViewerSlot& s)
{
    return Unk_ProcessFromHandle(s.m_hActor.m_pRec, s.m_hActor.m_id);
}

// @func 0x006f66e0 sym=_ZL21NdActorViewer_FactoryPvS_
// Name: DB 'NdActorViewer::$TypeFactory' [string-evidence: type record].
static void* NdActorViewer_Factory(void* a, void* b)
{
    (void)a;
    if (b == NULL)
        b = operator new(sizeof(NdActorViewer));
    return new (b) NdActorViewer();
}

// @func 0x006f67d0
// Copies inputName into buf (size characters plus the terminator); with `pad`, fills the rest with
// spaces up to size.
char* FormatNameForGroupedMenuItem(char* buf, U32 size, const char* inputName, bool pad)
{
    RECON_ASSERT(inputName, "inputName", s_file, "FormatNameForGroupedMenuItem", 0x32);
    strncpy(buf, inputName, size);
    buf[size] = 0;
    if (pad) {
        const U32 len = (U32)strlen(buf);
        if (len < size)
            memset(buf + len, ' ', (U64)(size - 1 - len) + 1);
    }
    return buf;
}

// @func 0x006f6d00
// 'Spawn Actor...' item with its submenu 'Spawn Actor', filled once here and again on activation.
Unk_DMenuItem* sub_06f6d00()
{
    Unk_DMenu* pMenu = (Unk_DMenu*)operator new(0xb0);
    sub_0a2d900(pMenu, "Spawn Actor", 0, 0);
    Unk_DMenuItem* pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a2cdc0(pItem, "Spawn Actor...", pMenu, sub_06f6d60, 0);
    sub_06f6d80(pMenu);
    return pItem;
}

// @func 0x006f6d60
bool sub_06f6d60(Unk_DMenuItem* pItem, I32 msg)
{
    if (msg == 4 && pItem->m_pSubMenu)
        sub_06f6d80(pItem->m_pSubMenu);
    return true;
}

// @func 0x006f78f0
// Init: Process::Init, flag 0x40000, the menu, empty slots; the viewer becomes the running one.
I32 NdActorViewer::vf_60(Unk_ProcessSpawnInfo* pInfo)
{
    const I32 rc = Process::vf_60(pInfo);
    if (rc > 0)
        return rc;
    m_flags |= 0x40000;
    sub_06f7a50();
    for (int i = 0; i < 8; ++i) {
        m_actors[i].m_hActor.m_pRec = NULL;
        m_actors[i].m_hActor.m_id = 0;
        m_actors[i].m_lookId = 0;
    }
    field_188 = pInfo->field_28 != NULL;
    g_16206a8.m_pRec = m_pHandle;
    g_16206a8.m_id = field_8c;
    g_16e18f0[0xe] = 1;
    field_198 = false;
    return 0;
}

// @func 0x006f7a50
// Fills the 'Actor Viewer' menu (vf_190 and a separator) under allocator context 10, then calls
// sub_06ef4c0 for every live actor.
void NdActorViewer::sub_06f7a50()
{
    Unk_AllocContext ctx;
    ctx.field_00 = 10;
    PushAllocator(&ctx, "", 0, "");
    Unk_DMenu* pMenu = (Unk_DMenu*)sub_0a28da0(g_172e1a0, "Actor Viewer");
    vf_190(pMenu);
    Unk_DMenuItem* pSep = (Unk_DMenuItem*)operator new(0x90);
    sub_0a29510(pSep);
    sub_0a2dcc0(pMenu, pSep);
    for (int i = 0; i < 8; ++i) {
        if (Process* p = ActorOf(m_actors[i]))
            sub_06ef4c0((NdActorViewerObject*)p);
    }
    PopAllocator();
}

// @func 0x006f7b90
void NdActorViewer::vf_158()
{
    Process::vf_158();
    g_16e18f0[0xe] = 0;
}

// @func 0x006f7bb0
void NdActorViewer::vf_70()
{
    if (field_188)
        vf_58();
    else
        vf_180();
}

// @func 0x006f7bd0
void NdActorViewer::vf_190(Unk_DMenu* pMenu)
{
    sub_0a2dcc0(pMenu, sub_06f6d00());
    Unk_DMenuItem* pItem = (Unk_DMenuItem*)operator new(0x98);
    sub_0a29670(pItem, "(Select the ApRef spawner via the Actor menu)", 0xffffc0c0, NULL);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Spawn Objects Upright", &g_1620584.field_0f);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Don't Spawn Props from Look", &g_1620584.field_12);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Display Input Legend", &g_1620584.field_0c);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Display Locators", &g_1620584.field_0e);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Display Align Speed", &g_1620584.field_11);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Enable L2 R2 Anim Switching", &g_1620584.field_0d);
    sub_0a2dcc0(pMenu, pItem);
    pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Force Only Skinning Matricies", &g_1620584.field_10);
    sub_0a2dcc0(pMenu, pItem);
}

// @func 0x006f7db0
// Spawns an actor of look `lookId` into `slot` (0..7), or into the first free slot at or after the
// number of start looks when slot < 0.  The look's want-loads are added and loaded synchronously
// first.  The actor gets the name id / name given, else a generated "actor<n>".  Returns whether
// the slot holds a live actor afterwards.
bool NdActorViewer::sub_06f7db0(StringId32 lookId, StringId32 nameId, const char* name,
                                const Locator* pLoc, I32 slot)
{
    bool fixedSlot;
    if (slot < 0) {
        I64 i = *(I32*)(GameData() + 0x3224);
        for (; i < 8; ++i) {
            if (!HandleValid(m_actors[i].m_hActor))
                break;
        }
        if (i >= 8)
            return false;
        slot = (I32)i;
        fixedSlot = false;
    } else {
        if (slot > 7)
            return false;
        fixedSlot = true;
    }

    Unk_SpawnInfo_14ed1f0 info(*(StringId32*)(GameData() + 0x3220), NULL, (void*)pLoc,
                               (void*)(I64)slot);
    info.field_58 = NULL;
    Unk_ActorViewerSlot& s = m_actors[slot];
    s.m_hActor.m_pRec = NULL;
    s.m_hActor.m_id = 0;
    s.m_lookId = lookId;
    info.field_60 = lookId;
    if (U8* pLook = (U8*)sub_0bee120(lookId)) {
        const U32* pCount = *(const U32**)(pLook + 0x20);   // [V 0x6f7f0e] count at the pointed-to word
        if (pCount && *pCount) {
            for (U32 i = 0; i < **(const U32**)(pLook + 0x20); ++i) {
                // UNRESOLVED: the name passed is the empty string (0x110dae7) on every iteration, not
                // an entry of the look's list.
                Unk_LoadRegistry* pReg = g_1524a70.field_40;
                WantLoadInfo want("");
                want.m_flags |= 2;
                AddActorWantLoad(pReg, &want);
            }
        }
        sub_07a0610(g_1524a70.field_48, false);
    }
    if (fixedSlot)
        info.field_48 |= 1;

    Process* p = sub_0a80bb0(&info, NULL);
    if (p == NULL)
        return false;
    s.m_hActor.m_pRec = p->m_pHandle;
    s.m_hActor.m_id = p->field_8c;
    Unk_ActorViewerObjectFields* pFields = Unk_AvObjFields(p);
    if (nameId != 0 || (name && *name)) {
        if (name)
            strncpy(pFields->m_name, name, 0x20);
        pFields->m_nameId = nameId;
    } else {
        sprintf(pFields->m_name, "actor%d", __atomic_fetch_add(&s_actorCounter, 1, __ATOMIC_SEQ_CST));
        pFields->m_nameId = StringToStringId(pFields->m_name, true);
    }
    sub_06ef4c0((NdActorViewerObject*)p);
    return HandleValid(s.m_hActor);
}

// @func 0x006f80b0
Process* NdActorViewer::sub_06f80b0(StringId32 nameId)
{
    for (I64 i = 0; i < 8; ++i) {
        Process* p = ActorOf(m_actors[i]);
        if (p && Unk_AvObjFields(p)->m_nameId == nameId)
            return p;
    }
    return NULL;
}

// @func 0x006f8180
// Rebuilds the menu, spawns the start looks at the origin (slots 0..n-1), selects actor 0 and puts
// screen 0's camera at (0, 1, 4) looking down -z, then sets three render settings (name 0x7991a5ec,
// priority 0x19) to 0.1.
void NdActorViewer::sub_06f8180()
{
    sub_06f8420();
    Locator origin(_mm_setzero_ps(), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    Unk_AllocContext ctx;
    ctx.field_00 = 8;
    PushAllocator(&ctx, "", 0, "");
    I64 i = 0;
    for (; i < *(I32*)(GameData() + 0x3224); ++i) {
        const char* lookName = ((const char**)(GameData() + 0x3228))[i];
        sub_06f7db0(StringToStringId(lookName, true), 0, "", &origin, (I32)i);
    }
    if (*(I32*)(GameData() + 0x3224) != 0) {
        if (Process* p = ActorOf(m_actors[0])) {
            sub_06eef40((NdActorViewerObject*)p, true);
            const Unk_Vec4 dir(_mm_setr_ps(0.0f, 0.0f, -4.0f, 0.0f));
            const Unk_Vec4 up(_mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
            const Unk_Vec4 rot = sub_0c6e230(dir, up, true);
            const Locator cam(_mm_setr_ps(0.0f, 1.0f, 4.0f, 1.0f), rot.m);
            sub_074a110(sub_0748060(0), &cam, true);
        }
    }
    float* pSettings = (float*)(g_1a85e50 + 0x108c);
    {
        const float v = 0.1f;
        const int32_t dur = 0x18b8200;
        sub_0bca690(0x7991a5ec, &pSettings[0], &v, 0x19, &dur, 1.0f);
    }
    {
        const float v = 0.1f;
        const int32_t dur = 0x18b8200;
        sub_0bca690(0x7991a5ec, &pSettings[1], &v, 0x19, &dur, 1.0f);
    }
    {
        const float v = 0.1f;
        const int32_t dur = 0x18b8200;
        sub_0bca690(0x7991a5ec, &pSettings[2], &v, 0x19, &dur, 1.0f);
    }
    PopAllocator();
}

// @func 0x006f8420
// Clears the spawner selection, then refills the 'Actor Viewer' menu when it exists.
void NdActorViewer::sub_06f8420()
{
    g_1524a70.field_48->m_selectedSpawners.sub_0beadc0();
    Unk_DMenu* pMenu = (Unk_DMenu*)sub_0a28da0(g_172e1a0, "Actor Viewer");
    if (pMenu == NULL)
        return;
    Unk_AllocContext ctx;
    ctx.field_00 = 10;
    PushAllocator(&ctx, "", 0, "");
    sub_0a2da80(pMenu);
    vf_190(pMenu);
    Unk_DMenuItem* pSep = (Unk_DMenuItem*)operator new(0x90);
    sub_0a29510(pSep);
    sub_0a2dcc0(pMenu, pSep);
    PopAllocator();
}

// @func 0x006f84d0
void NdActorViewer::sub_06f84d0()
{
    for (int i = 0; i < 8; ++i) {
        if (Process* p = ActorOf(m_actors[i]))
            Unk_AvObjFields(p)->m_selected = false;
    }
}

// @func 0x006f85a0
Process* NdActorViewer::sub_06f85a0()
{
    for (I64 i = 0; i < 8; ++i) {
        Process* p = ActorOf(m_actors[i]);
        if (p && Unk_AvObjFields(p)->m_selected)
            return p;
    }
    return NULL;
}

// @func 0x006f8670
// Per frame: requests the game's script module once (allocator context 8), then resolves the
// selected spawner and computes its locator.  The locator is not used [V: result discarded].
void NdActorViewer::vf_188()
{
    if (!field_198) {
        Unk_AllocContext ctx;
        ctx.field_00 = 8;
        sub_0bbdec0(*(U32*)(GameData() + 0x2f80), &ctx);
        field_198 = true;
    }
    EntitySpawner* pSpawner =
        sub_07a6ad0((Unk_SpawnerRef*)&g_1524a70.field_48->m_selectedSpawners);
    if (pSpawner)
        (void)sub_0795d20(pSpawner);
}

// @func 0x006f86e0
// Events: 0xc9caf00f spawn the look named by parameter 0 in front of render camera 0 (name id =
// parameter 1, name = parameter 2; rotation reduced to yaw when 'Spawn Objects Upright' is set);
// 0xd55e5522 rebuild the menu; 0x2fed8ba5 deselect all.  Others are ignored.
void NdActorViewer::vf_78(Unk_Event* pEvent)
{
    const StringId32 msg = pEvent->m_message;
    if (msg == 0xc9caf00f) {
        if (pEvent->m_numParams < 2)
            return;
        const char* lookName = (const char*)pEvent->m_params[0].m_value;
        const Unk_BoxedValue* pName = pEvent->m_numParams > 2 ? &pEvent->m_params[2] : g_1512a38;
        if (lookName == NULL || *lookName == 0)
            return;
        const char* name = (const char*)pName->m_value;
        const StringId32 nameId = (U32)pEvent->m_params[1].m_value;
        const Unk_RenderCamera* pCam = (const Unk_RenderCamera*)sub_0aa82a0(0);
        const __m128 zero = _mm_setzero_ps();
        const __m128 dir = UnkR_Load(pCam->m_220);
        Unk_Mat44 m;
        m.row[0] = _mm_blend_ps(UnkR_Load(pCam->m_200), zero, 8);
        m.row[1] = _mm_blend_ps(UnkR_Load(pCam->m_210), zero, 8);
        m.row[2] = _mm_blend_ps(dir, zero, 8);
        m.row[3] = _mm_blend_ps(_mm_add_ps(dir, UnkR_Load(pCam->m_230)),
                                _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8);
        Unk_Vec4 q;
        sub_0cd1060(&q, m);
        Locator loc(m.row[3].m, q.m);
        if (g_1620584.field_0f) {
            const __m128 yaw = _mm_blend_ps(zero, q.m, 0xa);
            loc.m_rot = UnkV_NormalizeOr(yaw, UnkV_Dot4(yaw, yaw), q.m);
        }
        sub_06f7db0(StringToStringId(lookName, true), nameId, name, &loc, -1);
        return;
    }
    if (msg == 0xd55e5522) {
        sub_06f8420();
        return;
    }
    if (msg == 0x2fed8ba5)
        sub_06f84d0();
}

// @func 0x006f8960
// Name: DB 'NdActorViewer::Active::$StateFactory' [string-evidence].
Unk_ProcessStateObj* NdActorViewer::Active::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    Active* s = new Active;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x006f8990
void NdActorViewer::vf_58()
{
    sub_0a802a0(this, &g_1620770);
}

// @func 0x006f89a0
// Name: DB 'NdActorViewer::WaitToSpawn::$StateFactory' [string-evidence].
Unk_ProcessStateObj* NdActorViewer::WaitToSpawn::StateFactory(const Unk_StateRecord* pRecord, void* pMem)
{
    (void)pMem;
    WaitToSpawn* s = new WaitToSpawn;
    s->m_pRecord = pRecord;
    return s;
}

// @func 0x006f89d0
void NdActorViewer::vf_180()
{
    sub_0a802a0(this, &g_1620790);
}

// @func 0x006f89e0
// Menu callback: on activation (4) calls sub_06f38a0 for every live actor of the running viewer.
bool sub_06f89e0(Unk_DMenuItem* pItem, I32 msg)
{
    (void)pItem;
    if (msg != 4)
        return false;
    if (NdActorViewer* pViewer = (NdActorViewer*)Unk_ProcessFromHandle(g_16206a8.m_pRec, g_16206a8.m_id)) {
        for (int i = 0; i < 8; ++i) {
            if (Process* p = ActorOf(pViewer->m_actors[i]))
                sub_06f38a0((NdActorViewerObject*)p);
        }
    }
    return true;
}

// @func 0x006f8b40
void sub_06f8b40()
{
}

// @func 0x006f8b50 sym=_ZL23cmd_getActorViewerStatev
// Name: DB '$cmd::getActorViewerState' [string-evidence: command registration].  Empty.
static void cmd_getActorViewerState()
{
}

// @func 0x006f8b60 sym=_ZL20cmd_startActorViewerv
// Name: DB '$cmd::startActorViewer' [string-evidence].  Asks the game interface (slot +0xb0, 1) to
// start the viewer unless one runs.
static void cmd_startActorViewer()
{
    if (Unk_ProcessFromHandle(g_16206a8.m_pRec, g_16206a8.m_id))
        return;
    Unk_GetGameIface()->vf_b0(1);
}

// Commands left out (see the file header); registered by the static initialiser.
void cmd_spawnActor(I32 argc, const char* const* argv);
void cmd_spawnActorLikeSelected(I32 argc, const char* const* argv);
void cmd_actorAnimation(I32 argc, const char* const* argv);
void cmd_attachProp(I32 argc, const char* const* argv);
void cmd_detachProp(I32 argc, const char* const* argv);
void cmd_getFrameNumber(I32 argc, const char* const* argv);

// @func 0x006f91e0 sym=_ZL15cmd_resetActorsv
// Name: DB '$cmd::resetActors' [string-evidence].
static void cmd_resetActors()
{
    if (HandleValid(g_16206a8))
        Unk_GetGameIface()->vf_c8();
}

// @func 0x006f9220 sym=_ZL16cmd_unspawnActoriPKPKc
// Name: DB '$cmd::unspawnActor' [string-evidence].  unspawnActor uniqueName: kills the actor with
// that name id.  Starts the viewer first when none runs; the viewer pointer is then used without a
// NULL test [V 0x6f9323] (original behaviour kept).
static void cmd_unspawnActor(I32 argc, const char* const* argv)
{
    if (argc <= 1) {
        MsgSetThreadChannel(6);
        sub_0c84a70("TOO FEW ARGUMENTS: unspawnActor uniqueName\n");
        return;
    }
    if (!HandleValid(g_16206a8))
        Unk_GetGameIface()->vf_b0(1);
    NdActorViewer* pViewer = (NdActorViewer*)Unk_ProcessFromHandle(g_16206a8.m_pRec, g_16206a8.m_id);
    Process* p = pViewer->sub_06f80b0(StringToStringId(argv[1], true));
    if (p)
        sub_0a7f5c0(p->m_pHandle, p->field_8c);
}

// @func 0x006fa030 sym=_ZN13NdActorViewerD2Ev
// @func 0x006fa040 sym=_ZN13NdActorViewerD0Ev
NdActorViewer::~NdActorViewer()
{
}

// @func 0x006fa060
// Look item callback: forces game data byte +0x2e98 on (timed setting 0x2df7754c, priority 100,
// 1500), and on activation (4) sends event 0xc9caf00f to the viewer with the item's name as the look
// name (parameter 0, type 7) and string id 0 (parameter 1, type 3).
bool sub_06fa060(Unk_DMenuItem* pItem, I32 msg)
{
    U8* pFlag = GameData() + 0x2e98;
    *pFlag = 1;
    const U8 on = 1;
    const int32_t dur = 0x5dc;
    sub_0bca420(0x2df7754c, pFlag, &on, 100, &dur, 1.0f);
    if (msg != 4)
        return false;
    const char* lookName = ((Unk_DMenuNode*)pItem)->m_name;
    if (lookName == NULL)
        return false;
    Unk_ProcessHandleRec* pRec = g_16206a8.m_pRec;
    const U32 id = g_16206a8.m_id;
    Unk_BoxedValue ret, p0, p1, p2, p3;
    p0.m_type = 7;
    sub_0becb40((void**)&p0.m_value, (void*)lookName);
    p1.m_type = 3;
    p2.m_type = 0;
    p3.m_type = 0;
    *(U32*)&p1.m_value = 0;   // 32-bit store [V 0x6fa11b]
    p2.m_value = 0;
    p3.m_value = 0;
    sub_0a71ca0(&ret, NULL, 0, 0xc9caf00f, pRec, id, &p0, &p1, &p2, &p3);
    return true;
}

// @func 0x006fa160 sym=_ZN13NdActorViewer6ActiveD2Ev
// @func 0x006fa170 sym=_ZN13NdActorViewer6ActiveD0Ev
NdActorViewer::Active::~Active()
{
}

// @func 0x006fa190
void NdActorViewer::Active::OnEvent(Unk_Event* pEvent)
{
    m_pOwner->vf_78(pEvent);
}

// @func 0x006fa1a0
void NdActorViewer::Active::Update()
{
    ((NdActorViewer*)m_pOwner)->vf_188();
}

// @func 0x006fa1b0 sym=_ZN13NdActorViewer11WaitToSpawnD2Ev
// @func 0x006fa1c0 sym=_ZN13NdActorViewer11WaitToSpawnD0Ev
NdActorViewer::WaitToSpawn::~WaitToSpawn()
{
}

// @func 0x006fa1e0
void NdActorViewer::WaitToSpawn::OnEvent(Unk_Event* pEvent)
{
    NdActorViewer* pViewer = (NdActorViewer*)m_pOwner;
    const StringId32 msg = pEvent->m_message;
    if (msg == 0xd55e5522) {
        pViewer->sub_06f8420();
        return;
    }
    if (msg == 0x2fed8ba5)
        pViewer->sub_06f84d0();
}

// @func 0x006fa2e0
// After 601 frames in the state: spawn the start looks and go to Active.
void NdActorViewer::WaitToSpawn::Update()
{
    NdActorViewer* pViewer = (NdActorViewer*)m_pOwner;
    pViewer->vf_188();
    if (pViewer->vf_b0().m_value >= 0x259) {
        pViewer->sub_06f8180();
        pViewer->vf_58();
    }
}

// @func 0x006fa330 sym=_GLOBAL__sub_I_nd_actor_viewer.cpp
// Static initialiser: viewer handle, actor counter, type "NdActorViewer" (parent Process, 0x10000),
// states Active / WaitToSpawn (priority 6), ten console commands (flag true).
static void RegisterTypes()
{
    g_16206a8.m_pRec = NULL;
    g_16206a8.m_id = 0;
    __atomic_store_n(&s_actorCounter, 0, __ATOMIC_SEQ_CST);
    static const char kName[] = "NdActorViewer";
    const StringId32 id = StringToStringId(kName, true);
    sub_0beb8e0(&g_16206e0, (void*)kName, id, NdActorViewer_Factory, 0x10000,
                StringToStringId("Process", true));
    __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_16206e0, g_1520448);
    sub_001b9a0(&g_1620770, kName, "Active", NdActorViewer::Active::StateFactory,
                StringToStringId("Active", true), 6);
    sub_001b9a0(&g_1620790, kName, "WaitToSpawn", NdActorViewer::WaitToSpawn::StateFactory,
                StringToStringId("WaitToSpawn", true), 6);
    sub_09ada40(&s_cmdRec[0], "startActorViewer", cmd_startActorViewer, NULL, true);
    sub_09ada40(&s_cmdRec[1], "spawnActor", (Unk_CmdHandler)cmd_spawnActor, NULL, true);
    sub_09ada40(&s_cmdRec[2], "spawnActorLikeSelected", (Unk_CmdHandler)cmd_spawnActorLikeSelected,
                NULL, true);
    sub_09ada40(&s_cmdRec[3], "resetActors", cmd_resetActors, NULL, true);
    sub_09ada40(&s_cmdRec[4], "unspawnActor", (Unk_CmdHandler)cmd_unspawnActor, NULL, true);
    sub_09ada40(&s_cmdRec[5], "actorAnimation", (Unk_CmdHandler)cmd_actorAnimation, NULL, true);
    sub_09ada40(&s_cmdRec[6], "attachProp", (Unk_CmdHandler)cmd_attachProp, NULL, true);
    sub_09ada40(&s_cmdRec[7], "detachProp", (Unk_CmdHandler)cmd_detachProp, NULL, true);
    sub_09ada40(&s_cmdRec[8], "getFrameNumber", (Unk_CmdHandler)cmd_getFrameNumber, NULL, true);
    sub_09ada40(&s_cmdRec[9], "getActorViewerState", cmd_getActorViewerState, NULL, true);
}
static struct Unk_Init718 { Unk_Init718() { RegisterTypes(); } } s_init718;
