// water-mgr.cpp
//
// TU 1420 (0xc17330..0xc196b1, 35 functions).  Reconstruction by o55-ndanim-14.
// Original path (assert file string at 0x118fcb9, used by AllocateLevelMemory):
//   c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/water/water-mgr.cpp
//
// The water manager: one instance (.bss 0x1a999a0, here g_waterMgr) holding a pool of 20
// preallocated water bodies (0x350 bytes, class of TU 1419) on two intrusive lists (in use at
// +0x108, free at +0x128), the level memory shared by all bodies (allocated when the first body
// of kind 2 arrives, AllocateLevelMemory [N]), two arrays of 40 body slots double-buffered with
// the bodies' own buffers (m_bufferIndex selects the set), the water time and a script observer
// that reloads the material block (tu_1461.cpp).  Bodies are added per level from the water
// .pack ('Water level version %d') and removed per level or per pack.  Layouts:
// unk/ndlib-water.h.
//
// The manager is named g_waterMgr in C++ with the symbol g_1a999a0 (other TUs declare that symbol
// as `uint8_t g_1a999a0[]`).  For the same reason 0xc18790 and 0xc19650 keep the free-function
// prototypes of unk/render.h.
//
// Not reconstructed (the layouts they need are not known well enough):
//   0xc17510 the constructor (about 60 member stores, member constructors of TUs 1421 / 1461 /
//            1462) and 0xc19680, the static initialiser that runs it;
//   0xc187e0 level reset (function-static point with a guarded initialiser, TU 1419 / 1422 calls);
//   0xc18af0 per-frame copy of the 0xf0-byte block at +0x310 to +0x400 (memberwise copy with
//            padding holes that unk/render.h's Unk_Obj53980 does not describe);
//   0xc18eb0, 0xc18fc0 (quaternion transforms of a plane, debug draw through 0xaa6500..), and
//   0xc193e0 (point-in-body query with a triangle walk and sub_0c50d10).
#include "unk/nd-tu-statics.h"
#include "unk/assert.h"          // RECON_ASSERT
#include "unk/startup.h"         // Unk_AllocContext, PushAllocator, PopAllocator, sub_0c84a70, g_1524a70, g_177f750
#include "unk/corelib-memory.h"  // operator new[] overloads
#include "unk/process.h"         // Unk_1524a70_18 (Clock field_90)
#include "unk/render.h"          // Unk_177f750, g_1aa2560, g_1aa07a8, Unk_FloatBlock15, MsgSetThreadChannel, ...
#include "unk/script.h"          // LookupPointer, sub_0bba720
#include "unk/ndlib-water.h"

#include <math.h>
#include <stdio.h>
#include <string.h>


static_assert(sizeof(Unk_WaterBody) == 0x350, "Unk_WaterBody size");
static_assert(sizeof(Unk_WaterMeshDesc) == 0x110, "Unk_WaterMeshDesc size");
static_assert(sizeof(Unk_WaterBodySlot) == 0x30, "Unk_WaterBodySlot size");
static_assert(offsetof(Unk_WaterMgr, m_levelMemoryCount) == 0x620, "m_levelMemoryCount");
static_assert(offsetof(Unk_WaterMgr, m_views) + 0x1f8 == 0x890, "m_views");
static_assert(offsetof(Unk_WaterMgr, m_3518) == 0x3518, "m_3518");
static_assert(offsetof(Unk_WaterMgr, m_36f0) == 0x36f0, "m_36f0");
static_assert(offsetof(Unk_WaterMgr, m_38c0) == 0x38c0, "m_38c0");
static_assert(offsetof(Unk_WaterMgr, m_3bd8) == 0x3bd8, "m_3bd8");
static_assert(offsetof(Unk_WaterMgr, m_3d30) == 0x3d30, "m_3d30");
static_assert(offsetof(Unk_WaterBody, m_220) == 0x220, "m_220");

// @func 0x00c17330 sym=_ZL11sub_0c17330PcmPKcz
// @func 0x00c173f0 sym=_ZL11sub_0c173f0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c17330, sub_0c173f0)

// Frame-timing block fields this TU reads by offset [V 0xc17e1e, 0xc18d2d, 0xc18d45].
static inline uint32_t WaterFrameWord30()
{
    return *(const uint32_t*)((const uint8_t*)g_1524a70.field_18 + 0x30);
}
static inline bool WaterTimeRuns()
{
    return g_1524a70.field_18->field_90.m_deltaTime != 0.0f ||
           ((const uint8_t*)g_1524a70.field_20)[0x1a] != 0;
}

// Moves a body from the in-use list to the end of the free list (inlined list code) [V 0xc177ff].
static inline void WaterReleaseBody(Unk_WaterMgr* pMgr, Unk_WaterBody* pBody)
{
    Unk_WaterListLink* pNext = pBody->m_next;
    pNext->m_prev = pBody->m_prev;
    pBody->m_prev->m_next = pNext;
    pBody->m_next = NULL;
    pBody->m_prev = NULL;
    pBody->m_prev = pMgr->m_free.m_prev;
    pBody->m_next = &pMgr->m_free;
    pMgr->m_free.m_prev = pBody;
    pBody->m_prev->m_next = pBody;
    pMgr->m_count--;
}

// Clears the body from both slot sets (40 slots each) [V 0xc177b0].
static inline void WaterClearSlots(Unk_WaterMgr* pMgr, const Unk_WaterBody* pBody)
{
    for (int i = 0; i < 40; i++) {
        if (pMgr->m_3ba8[i].m_body == pBody) {
            pMgr->m_3ba8[i].m_body = NULL;
            pMgr->m_3ba8[i].m_08_0 = 0;
        }
        if (pMgr->m_3bb0[i].m_body == pBody) {
            pMgr->m_3bb0[i].m_body = NULL;
            pMgr->m_3bb0[i].m_08_0 = 0;
        }
    }
}

// Clears the seven 0x40-byte entries at +0x36f0 (inlined in 0xc187e0 and 0xc19230) [V 0xc19244].
static inline void WaterClearEntries(Unk_WaterMgr* pMgr)
{
    for (int i = 0; i < 7; i++) {
        pMgr->m_36f0[i].m_00 = false;
        for (int j = 0; j < 4; j++)
            pMgr->m_36f0[i].m_20[j] = 0;
    }
}

// @func 0x00c17720
// Destructor (registered with __cxa_atexit by 0xc19680): frees the body pool.
Unk_WaterMgr::~Unk_WaterMgr()
{
    if (m_storage) {
        delete[] m_storage;
        m_storage = NULL;
    }
}

// @func 0x00c17750
// Removes every body that pLevel added (caller 0x79bb80): clears its slots, releases its level
// memory and returns it to the free list, restarting from the list head each time.
void Unk_WaterMgr::sub_0c17750(const Unk_WaterLevelRes* pLevel)
{
    Unk_WaterListLink* p = m_used.m_next;
    while (p != &m_used) {
        Unk_WaterBody* pBody = (Unk_WaterBody*)p;
        if (pBody->m_40 != pLevel) {
            p = p->m_next;
            continue;
        }
        WaterClearSlots(this, pBody);
        sub_0c17860(pBody, false);
        WaterReleaseBody(this, pBody);
        p = m_used.m_next;
    }
}

// @func 0x00c17860
// Releases a body's buffers and, for the last body of kind 2, the level memory (filled with
// marker values before it is freed).  Without force nothing happens while no level memory is held.
void Unk_WaterMgr::sub_0c17860(Unk_WaterBody* pBody, bool force)
{
    if (pBody)
        pBody->sub_0c18480();
    if ((force || m_levelMemoryCount != 0) && pBody) {
        if (pBody->m_28 == 2 && --m_levelMemoryCount == 0) {
            sub_0c12840(this);
            sub_0c52e80(&g_1aa2560);
            if (m_35d8) {
                memset(m_35d8, 0xac, 0x3200);
                delete[] m_35d8;
                m_35d8 = NULL;
            }
            if (m_35e8) {
                for (int i = 0; i < 0x1000; i++)
                    m_35e8[i].m_00 = _mm_setr_ps(10.0f, 11.0f, 12.0f, 13.0f);
                delete[] m_35e8;
                m_35e8 = NULL;
            }
            if (m_35f0) {
                for (int i = 0; i < 0x1000; i++)
                    m_35f0[i].m_00 = _mm_setr_ps(20.0f, 21.0f, 22.0f, 23.0f);
                delete[] m_35f0;
                m_35f0 = NULL;
            }
            if (m_36b0) {
                for (int i = 0; i < 0x400; i++)
                    m_36b0[i].m_00 = _mm_setr_ps(1000.0f, 1100.0f, 1200.0f, 1300.0f);
                delete[] m_36b0;
                delete[] m_36e0;
                m_36b0 = NULL;
                m_36e0 = NULL;
            }
            m_35d0 = false;
            m_35d1 = false;
            m_3600 = false;
        }
        if (pBody->m_type == 4)
            m_35d0 = false;
    }
}

// @func 0x00c17a80
// Removes every body that pPack added (callers LogoutResItem, 0x7a5b90); only bodies of type 4
// release level memory first.
void Unk_WaterMgr::sub_0c17a80(const Unk_WaterPack* pPack)
{
    Unk_WaterListLink* p = m_used.m_next;
    while (p != &m_used) {
        Unk_WaterBody* pBody = (Unk_WaterBody*)p;
        if (pBody->m_48 != pPack) {
            p = p->m_next;
            continue;
        }
        WaterClearSlots(this, pBody);
        if (pBody->m_type == 4)
            sub_0c17860(pBody, false);
        WaterReleaseBody(this, pBody);
        p = m_used.m_next;
    }
}

// @func 0x00c17ba0
// Initialisation (caller 0x40450) under allocator context 0x28: material block, the 20-body pool,
// observer registration, budgets, both slot sets (0x80-aligned) and the buffer set by frame parity.
void Unk_WaterMgr::sub_0c17ba0(const Unk_WaterMgrArgs* pArgs)
{
    Unk_AllocContext ctx;
    ctx.field_00 = 0x28;
    PushAllocator(&ctx, "", 0, "");
    sub_0c17ff0(pArgs);

    m_capacity = 20;
    m_storage = new Unk_WaterBody[20];
    for (uint32_t i = 0; i < m_capacity; i++) {
        m_storage[i].m_next = &m_storage[i + 1];
        m_storage[i].m_prev = &m_storage[i - 1];
    }
    m_storage[0].m_prev = &m_free;
    m_storage[m_capacity - 1].m_next = &m_free;
    m_free.m_prev = &m_storage[m_capacity - 1];
    m_free.m_next = &m_storage[0];
    m_used.m_next = &m_used;
    m_used.m_prev = &m_used;

    sub_0bba720((Unk_ScriptObserver*)m_3d30);
    sub_0c52e40(&g_1aa2560);

    m_28c = 0x2400;
    m_290 = 0xea60;
    if (((const uint8_t*)g_1524a70.field_00)[0x2e7d] != 0)
        m_3939 = true;
    if (m_3939) {
        m_28c = 0x6c00;
        m_298 = 0xd8000;
    } else {
        m_298 = 0x48000;
    }
    m_29c = 0x1d4c0;
    m_294 = 0x640;
    m_2a0 = 0x41;
    m_2a4 = 0x1081;

    sub_0c18020(WaterFrameWord30() & 1);
    sub_0c126f0(m_3518);
    sub_0c126f0(m_3548);
    sub_0c12e40(this, m_bufferIndex);

    m_3ba8 = new (0x80) Unk_WaterBodySlot[40];
    m_3bb0 = new (0x80) Unk_WaterBodySlot[40];
    for (int i = 0; i < 40; i++) {   // INFERRED: whole-slot clears (one 0x30-byte zeroing each)
        memset(&m_3ba8[i], 0, sizeof(Unk_WaterBodySlot));
        memset(&m_3bb0[i], 0, sizeof(Unk_WaterBodySlot));
    }
    m_101 = true;
    sub_0c18020(WaterFrameWord30() & 1);
    PopAllocator();
}

// @func 0x00c17ff0
// Stores the material string id and block; a block is copied to g_1aa07a8 (0x1da8 bytes).
void Unk_WaterMgr::sub_0c17ff0(const Unk_WaterMgrArgs* pArgs)
{
    m_628 = pArgs->m_sid;
    const void* pBlock = pArgs->m_block;
    m_630 = pBlock;
    if (pBlock)
        memcpy(g_1aa07a8, pBlock, 0x1da8);
}

// @func 0x00c18020
// Selects buffer set index (0/1): the slot array and, for every body with buffers, its buffer.
void Unk_WaterMgr::sub_0c18020(uint32_t index)
{
    m_bufferIndex = index;
    if (index)
        m_3bb8 = m_3bb0;
    else
        m_3bb8 = m_3ba8;
    for (Unk_WaterListLink* p = m_used.m_next; p != &m_used; p = p->m_next) {
        Unk_WaterBody* pBody = (Unk_WaterBody*)p;
        if (pBody->m_50 && pBody->m_50->m_e8 != 0) {
            if (index)
                pBody->m_220 = pBody->m_218;
            else
                pBody->m_220 = pBody->m_210;
        }
    }
}

// @func 0x00c180c0
// Shutdown (caller GameCloseInternal): releases every body's memory, frees the pool and, under
// allocator context 0x28, both slot sets.
void Unk_WaterMgr::sub_0c180c0()
{
    sub_0c52e90(&g_1aa2560);
    for (Unk_WaterListLink* p = m_used.m_next; p != &m_used; p = p->m_next)
        sub_0c17860((Unk_WaterBody*)p, false);
    if (m_storage) {
        delete[] m_storage;
        m_storage = NULL;
    }
    Unk_AllocContext ctx;
    ctx.field_00 = 0x28;
    PushAllocator(&ctx, "", 0, "");
    delete[] m_3ba8;
    delete[] m_3bb0;
    PopAllocator();
}

// @func 0x00c18170
// For a body of kind 2 allocates the level memory once (context 6, 0x80-aligned), then gives a
// type-4 body its two buffers; other bodies get their buffer count cleared.
void Unk_WaterMgr::AllocateLevelMemory(Unk_WaterBody* pBody)
{
    if (pBody->m_28 == 2) {
        RECON_ASSERT(m_levelMemoryCount == 0, "m_levelMemoryCount == 0",
                     "c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/water/water-mgr.cpp",
                     "AllocateLevelMemory", 0x18b);
        if (m_levelMemoryCount == 0) {
            sub_0c12710(this);
            m_35d0 = false;
            m_35d1 = false;
            Unk_AllocContext ctx0;
            ctx0.field_00 = 6;
            m_35d8 = new (&ctx0, 0x80) uint8_t[0x3200];
            memset(m_35d8, 0xca, 0x3200);
            Unk_AllocContext ctx1;
            ctx1.field_00 = 6;
            m_35e8 = new (&ctx1, 0x80) Unk_WaterCell32[0x1000];
            Unk_AllocContext ctx2;
            ctx2.field_00 = 6;
            m_35f0 = new (&ctx2, 0x80) Unk_WaterCell32[0x1000];
            for (int i = 0; i < 0x1000; i++) {
                m_35e8[i].m_00 = _mm_setr_ps(0.01f, 0.01f, 0.01f, 0.0f);
                m_35f0[i].m_00 = _mm_setr_ps(0.01f, 0.01f, 0.01f, 0.0f);
            }
            m_3600 = true;
            Unk_AllocContext ctx3;
            ctx3.field_00 = 6;
            m_36b0 = new (&ctx3, 0x80) Unk_WaterCell16[0x400];
            Unk_AllocContext ctx4;
            ctx4.field_00 = 6;
            m_36e0 = new (&ctx4, 0x80) Unk_WaterCell16[0x400];
            m_3604 = 0x20;
            m_3608 = 0x4000;
            for (int i = 0; i < 0x400; i++) {
                m_36b0[i].m_00 = _mm_setzero_ps();
                m_36e0[i].m_00 = _mm_setzero_ps();
            }
            m_3610 = _mm_setzero_ps();
            m_3620 = _mm_setzero_ps();
            m_levelMemoryCount++;
        }
    }
    if (pBody->m_type == 4) {
        pBody->sub_0c183e0();
    } else if (pBody->m_50) {
        pBody->m_50->m_e8 = 0;
    }
}

// @func 0x00c183e0
// Allocates the body's two buffers ((count + 0x8f) & ~0xf bytes, 0x80-aligned) and writes their
// headers; the current buffer is the first.
void Unk_WaterBody::sub_0c183e0()
{
    m_220 = NULL;
    if (m_50 && m_50->m_e8 != 0) {
        uint32_t size = (m_50->m_e8 + 0x8f) & 0xfffffff0;
        m_210 = (Unk_WaterBodyBuf*)new (0x80) uint8_t[size];
        m_218 = (Unk_WaterBodyBuf*)new (0x80) uint8_t[size];
        m_220 = m_210;
        m_1fc = 0x80;
        m_210->m_04 = 0x80;
        m_218->m_04 = 0x80;
        m_210->m_14 = m_50->m_e8;
        m_218->m_14 = m_50->m_e8;
    }
}

// @func 0x00c18480
// Frees the body's two buffers and clears +0x210..+0x227.
void Unk_WaterBody::sub_0c18480()
{
    delete[] (uint8_t*)m_210;
    delete[] (uint8_t*)m_218;
    m_210 = NULL;
    m_218 = NULL;
    m_220 = NULL;
}

// @func 0x00c184d0
// Adds a body for every mesh of a water .pack (caller LoginResItem): takes one from the free
// list (or allocates one), links it at the front of the in-use list, copies the mesh fields and
// allocates its memory.  Meshes of type 0 are skipped with an error.
void Unk_WaterMgr::sub_0c184d0(const Unk_WaterPack* pPack, const Unk_WaterLevelRes* pLevel)
{
    if (!pPack)
        return;
    m_38c0 = pLevel;
    printf("Water level version %d\n", pPack->m_version);
    if (m_278 && pPack->m_version != 5) {
        MsgSetThreadChannel(6);
        sub_0c84a70("ERROR: Wrong version of water .pack. Please rebuild water files!\n");
        return;
    }
    for (uint32_t i = 0; i < pPack->m_count; i++) {
        Unk_WaterMeshDesc* pMesh = &pPack->m_meshes[i];
        if (!pMesh) {
            MsgSetThreadChannel(6);
            sub_0c84a70("mesh empty!\n");
            continue;
        }
        uint32_t type = pMesh->m_type;
        if (type == 0) {
            MsgSetThreadChannel(6);
            sub_0c84a70("ERROR: Water type is 'None', ignoring mesh in level %s\n", pLevel->m_name);
            continue;
        }

        // UNRESOLVED: walk to the end of the in-use list whose result is unused (an inlined list
        // helper); kept as compiled.
        for (Unk_WaterListLink* p = m_used.m_next; p != &m_used; p = p->m_next) {
        }

        Unk_WaterBody* pBody = NULL;
        if (m_free.m_next != &m_free) {
            pBody = (Unk_WaterBody*)m_free.m_next;
            Unk_WaterListLink* pNext = pBody->m_next;
            pNext->m_prev = pBody->m_prev;
            pBody->m_prev->m_next = pNext;
            pBody->m_next = NULL;
            pBody->m_prev = NULL;
        }
        if (!pBody)
            pBody = new Unk_WaterBody;
        Unk_WaterListLink* pFirst = m_used.m_next;
        pBody->m_prev = pFirst->m_prev;
        pBody->m_next = pFirst;
        pFirst->m_prev = pBody;
        pBody->m_prev->m_next = pBody;
        m_count++;

        pBody->sub_0c16c20();
        pBody->m_2c = true;
        pBody->m_2e = false;
        pBody->m_40 = m_38c0;
        pBody->m_type = type;
        pBody->m_30 = pMesh->m_0c;
        pBody->m_1c = pMesh->m_10;
        pBody->m_38 = pMesh->m_1c != 0;
        pBody->m_180 = pMesh->m_20;
        pBody->m_50 = pMesh;
        pBody->m_48 = pPack;
        pBody->m_190 = pMesh->m_18;
        pBody->m_34 = 0;
        pBody->m_1c0[0] = 0;
        pBody->m_1c0[1] = 0;
        pBody->m_1d0 = 0;
        AllocateLevelMemory(pBody);
    }
    m_38c0 = NULL;
}

// @func 0x00c18770
// Stores p in +0x608 (second) or +0x600 (caller 0x11090).
void Unk_WaterMgr::sub_0c18770(void* p, bool second)
{
    if (second)
        m_608 = p;
    else
        m_600 = p;
}

// @func 0x00c18790
// Looks the material block up again by its string id (material observer, tu_1461.cpp) and copies
// it to g_1aa07a8; with +0x249 set it also clears +0x35d0 / +0x35d1.
void sub_0c18790(void* pWaterMgr)
{
    Unk_WaterMgr* pMgr = (Unk_WaterMgr*)pWaterMgr;
    const void* pBlock = LookupPointer(pMgr->m_628);
    pMgr->m_630 = pBlock;
    if (pBlock) {
        memcpy(g_1aa07a8, pBlock, 0x1da8);
        if (pMgr->m_249) {
            pMgr->m_35d0 = false;
            pMgr->m_35d1 = false;
        }
    }
}

// @func 0x00c18cf0
// Clears the per-screen flag of every screen; when time runs, clears +0x000 and reapplies the
// unit/material pair (sub_0c1a3e0) if one is set (caller PreProcessUpdate).
void Unk_WaterMgr::sub_0c18cf0()
{
    for (uint32_t i = 0; i < g_177f750.m_88; i++)
        m_views[i].m_16b0 = false;
    if (WaterTimeRuns()) {
        m_000 = false;
        if (m_142)
            sub_0c1a3e0(this, m_144, m_148);
    }
}

// @func 0x00c18d70
// Empty (caller 0x6490e0, after sub_0c187e0).  Arguments UNRESOLVED.
void Unk_WaterMgr::sub_0c18d70()
{
}

// @func 0x00c18d80
// Empty; no direct callers.  Arguments UNRESOLVED.
void Unk_WaterMgr::sub_0c18d80()
{
}

// @func 0x00c18d90
// Empty; no direct callers.  Arguments UNRESOLVED.
void Unk_WaterMgr::sub_0c18d90()
{
}

// @func 0x00c18da0
// Per-frame update (caller PreProcessUpdate): pending requests, then the water time from the
// game clock (ticks / 300) and the step (1/60 below a 0.02 s frame, else 1/30).
void Unk_WaterMgr::sub_0c18da0()
{
    if (m_3bc9) {
        sub_0c12e60(this, g_waterMgr.m_63c);
        m_3bc9 = false;
    }
    if (m_3bc8) {
        m_3bc8 = false;
        m_35d1 = true;
    }
    if (m_3bc1) {
        if (!m_3bd8)
            sub_0c10af0(this, false);
        if (m_3bc1)
            m_3bc1 = false;
    }
    m_3bc8 = false;
    m_3bc9 = false;
    m_3bca = false;
    m_3bcb = false;
    if (WaterTimeRuns()) {
        const Clock& clock = g_1524a70.field_18->field_90;
        m_5f4 = m_5e8 + m_5f0;
        m_5e8 = (float)clock.m_frame / 300.0f;
        m_5ec = (clock.m_deltaTime < 0.02) ? (1.0f / 60.0f) : (1.0f / 30.0f);
    }
}

// @func 0x00c19220
// Clears the first flag of both screen blocks (caller RunCameras).
void Unk_WaterMgr::sub_0c19220()
{
    m_views[0].m_1f8 = false;
    m_views[1].m_1f8 = false;
}

// @func 0x00c19230
// Sets the relative water time ($script::set-water-relative-time): offset = t - time; clears the
// seven entries at +0x36f0.
void Unk_WaterMgr::sub_0c19230(float t)
{
    m_5f0 = t - m_5e8;
    WaterClearEntries(this);
}

// @func 0x00c192b0
// Empty (caller RenderFrameJob).  Arguments UNRESOLVED.
void Unk_WaterMgr::sub_0c192b0()
{
}

// @func 0x00c192c0
// Flips the buffer set (tail call from 0xc10ac0).
void Unk_WaterMgr::sub_0c192c0()
{
    sub_0c18020(m_bufferIndex == 0);
}

// @func 0x00c19370
// Default water-surface sample (also inlined at the end of 0xc193e0); the first 0xc bytes are
// not written.
void sub_0c19370(Unk_FloatBlock15* p)
{
    p->m_0c[1]  = 1.0f;
    p->m_0c[3]  = 0.0f;
    p->m_0c[2]  = 1.0f;
    p->m_0c[4]  = 0.0f;
    p->m_0c[5]  = 0.0f;
    p->m_0c[6]  = 0.1f;
    p->m_0c[7]  = 0.1f;
    p->m_0c[0]  = 1.0f;
    p->m_0c[8]  = 0.0f;
    p->m_0c[9]  = 0.0f;
    p->m_0c[13] = 0.0f;
    p->m_0c[14] = 0.0f;
    p->m_0c[10] = 0.0f;
    p->m_0c[11] = 1.0f;
    p->m_0c[12] = 0.0f;
}

// @func 0x00c19650
// Water time wrapped to 30000 s (callers TU 1412 / 1418).
float sub_0c19650(const uint8_t* p)
{
    return fmodf(((const Unk_WaterMgr*)p)->m_5e8, 30000.0f);
}

// @func 0x00c19670
// $script::set-water-joint-grid-active-state: +0x3601.
void Unk_WaterMgr::sub_0c19670(bool on)
{
    m_3601 = on;
}
