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
// By render-99, on the layout Unk_FxWaterMgr of unk/ndlib-fx.h: the constructor 0xc17510 and the static
// initialiser 0xc19680 as plain functions, the reset 0xc187e0, the per-frame hand-over 0xc18af0, the plane
// transforms 0xc18eb0 / 0xc18fc0 and the surface query 0xc193e0.
#include "unk/nd-tu-statics.h"
#include "unk/assert.h"          // RECON_ASSERT
#include "unk/startup.h"         // Unk_AllocContext, PushAllocator, PopAllocator, sub_0c84a70, g_1524a70, g_177f750
#include "unk/corelib-memory.h"  // operator new[] overloads
#include "unk/process.h"         // Unk_1524a70_18 (Clock field_90)
#include "unk/render.h"          // Unk_177f750, g_1aa2560, g_1aa07a8, Unk_FloatBlock15, MsgSetThreadChannel, ...
#include "unk/script.h"          // LookupPointer, sub_0bba720
#include "unk/bound-frame.h"     // Locator
#include "unk/ndphys.h"          // g_1a999a0
#include "unk/ndlib-util.h"
#include "unk/ndlib-fx.h"        // Unk_FxWaterMgr, Unk_WaterUnit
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

// ---- Functions by render-99: the same manager through the fields of unk/ndlib-fx.h ----
#define WATER_MGR_AT(member, offset) static_assert(offsetof(Unk_FxWaterMgr, member) == offset, "Unk_FxWaterMgr::" #member)
WATER_MGR_AT(m_used, 0x108);
WATER_MGR_AT(m_013c, 0x13c);
WATER_MGR_AT(m_0278, 0x278);
WATER_MGR_AT(m_028c, 0x28c);
WATER_MGR_AT(m_02c0, 0x2c0);
WATER_MGR_AT(m_0300, 0x300);
WATER_MGR_AT(m_0310, 0x310);
WATER_MGR_AT(m_05e8, 0x5e8);
WATER_MGR_AT(m_0600, 0x600);
WATER_MGR_AT(m_061c, 0x61c);
WATER_MGR_AT(m_0628, 0x628);
WATER_MGR_AT(m_0640, 0x640);
WATER_MGR_AT(m_34c4, 0x34c4);
WATER_MGR_AT(m_34e4, 0x34e4);
WATER_MGR_AT(m_3518, 0x3518);
WATER_MGR_AT(m_3580, 0x3580);
WATER_MGR_AT(m_35d0, 0x35d0);
WATER_MGR_AT(m_35e8, 0x35e8);
WATER_MGR_AT(m_3610, 0x3610);
WATER_MGR_AT(m_36b0, 0x36b0);
WATER_MGR_AT(m_36c0, 0x36c0);
WATER_MGR_AT(m_36f0, 0x36f0);
WATER_MGR_AT(m_38b0, 0x38b0);
WATER_MGR_AT(m_38cc, 0x38cc);
WATER_MGR_AT(m_38ec, 0x38ec);
WATER_MGR_AT(m_3939, 0x3939);
WATER_MGR_AT(m_3ba8, 0x3ba8);
WATER_MGR_AT(m_3bc1, 0x3bc1);
WATER_MGR_AT(m_3bd8, 0x3bd8);
WATER_MGR_AT(m_3d30, 0x3d30);

// The ring anchors have the first two members of a unit.
static inline Unk_WaterUnit* RingEnd(Unk_WaterUnitRing* pRing) { return (Unk_WaterUnit*)pRing; }

static inline Unk_WaterMesh* UnitMesh(const Unk_WaterUnit* p) { return (Unk_WaterMesh*)p->m_50; }

static inline void Store4(float* p, float x, float y, float z, float w) { _mm_storeu_ps(p, _mm_setr_ps(x, y, z, w)); }
static inline void Copy4(float* pDst, const float* pSrc) { _mm_storeu_ps(pDst, _mm_loadu_ps(pSrc)); }

// @func 0x00c17510
// Constructor of the manager (called by the static initialiser 0xc19680).  m_0278 is not written.
void sub_0c17510(Unk_FxWaterMgr* pMgr)
{
    pMgr->m_0100 = true;
    pMgr->m_0101 = false;
    pMgr->m_used.m_pNext = RingEnd(&pMgr->m_used);
    pMgr->m_used.m_pPrev = RingEnd(&pMgr->m_used);
    pMgr->m_units = NULL;
    pMgr->m_unitCapacity = 0;
    pMgr->m_free.m_pNext = NULL;
    pMgr->m_free.m_pPrev = NULL;
    pMgr->m_usedCount = 0;
    pMgr->m_027c = false;
    pMgr->m_0280 = 0;
    pMgr->m_05e8 = 0.0f;
    pMgr->m_05f0 = 0.0f;
    pMgr->m_05f4 = 0.0f;
    pMgr->m_05f8 = 0;
    pMgr->m_05fc = false;
    pMgr->m_061c = false;
    pMgr->m_0638 = 0;
    pMgr->m_063c = 0;
    for (int i = 0; i < 2; ++i) {
        Unk_FxWaterMgrView* pView = &pMgr->m_0640[i];
        pView->m_0250 = false;
        pView->m_1708 = false;
        pView->m_16b0 = false;
        pView->m_16b1 = false;
        pView->m_16b2 = false;
        for (int k = 0; k < 4; ++k)
            pView->m_1710[k] = 0;
        pView->m_1730 = 0;
    }
    pMgr->m_34c4[0] = -1;
    pMgr->m_34c4[1] = 0;
    pMgr->m_34c4[2] = -1;
    pMgr->m_34c4[3] = 0;
    pMgr->m_34e4 = 1;
    pMgr->m_3580[0] = -1;
    pMgr->m_3580[1] = 0;
    pMgr->m_3580[2] = -1;
    pMgr->m_3580[3] = 0;
    pMgr->m_35d0 = false;
    pMgr->m_35d1 = false;
    pMgr->m_35d8 = NULL;
    pMgr->m_35e8[0] = NULL;
    pMgr->m_35e8[1] = NULL;
    pMgr->m_3600 = false;
    pMgr->m_3601 = false;
    pMgr->m_36b0 = NULL;
    pMgr->m_38b0 = 0;
    pMgr->m_38cc = false;
    pMgr->m_38dc = true;
    pMgr->m_3bd8 = false;
    sub_0c536d0(pMgr->m_3d30);
    sub_0c198a0(&pMgr->m_013c);
    pMgr->m_0300 = 0;
    sub_0c53980((Unk_Obj53980*)pMgr->m_0310[0], 0, pMgr->m_05e8);
    sub_0c53980((Unk_Obj53980*)pMgr->m_0310[1], (uint32_t)pMgr->m_0300, pMgr->m_05e8);
    sub_0c53980((Unk_Obj53980*)pMgr->m_0310[2], (uint32_t)pMgr->m_0300, pMgr->m_05e8);
    for (int i = 0; i < 4; ++i)
        pMgr->m_3bc8[i] = false;
}

static inline void ClearWaves(Unk_FxWaterMgr* pMgr)
{
    for (int i = 0; i < 7; ++i) {
        pMgr->m_36f0[i].m_00 = false;
        memset(pMgr->m_36f0[i].pad_20, 0, 0x20);   // +0x20 grid position
    }
}

// Type of the function-local static below.  The image constructs it at run time, so its constructor
// was not a constant expression.
struct Unk_1a9d700
{
    float x, y, z;
    Unk_1a9d700(float ax, float ay, float az)
    {
        x = ax;
        y = ay;
        z = az;
    }
};

// @func 0x00c187e0
// Resets the state that gameplay and scripts change.
void sub_0c187e0(Unk_FxWaterMgr* pMgr)
{
    static Unk_1a9d700 s_1a9d700(0.0f, 0.0f, 0.0f);   // guard 0x1a9d710
    const Locator loc(UnkR_Load3(&s_1a9d700.x), _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f));
    pMgr->m_02d0.m_pos.m = _mm_setzero_ps();
    pMgr->m_02d0.m_rot.m = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    for (Unk_WaterUnit* pUnit = pMgr->m_used.m_pNext; pUnit != RingEnd(&pMgr->m_used); pUnit = pUnit->m_pNext) {
        sub_0c17250(pUnit);
        sub_0c17310(pUnit);
        sub_0c16e00(pUnit);
        pUnit->m_f0.x = s_1a9d700.x;
        pUnit->m_f0.y = s_1a9d700.y;
        pUnit->m_f0.z = s_1a9d700.z;
        sub_0c1a240(pMgr, pUnit->m_1c, &loc);
    }
    ClearWaves(pMgr);
    Store4(pMgr->m_3610, 1e5f, 1e5f, 1e5f, 1e5f);
    Store4(pMgr->m_3620, -1e5f, -1e5f, -1e5f, -1e5f);
    pMgr->m_36e8 = 0;
    pMgr->m_3601 = false;
    pMgr->m_38cc = false;
    pMgr->m_38d0[0] = 1.0f;
    pMgr->m_38d0[1] = 0.0f;
    pMgr->m_38d0[2] = 0.0f;
    pMgr->m_35d0 = false;
    pMgr->m_35d1 = false;
    float* pGrid0 = pMgr->m_35e8[0];
    float* pGrid1 = pMgr->m_35e8[1];
    if (pGrid0 && pGrid1) {
        for (int i = 0; i < 0x1000; ++i) {
            Store4(pGrid0 + i * 8, 0.0f, 0.0f, 0.0f, 0.0f);
            Store4(pGrid1 + i * 8, 0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
    pMgr->m_38e0 &= 0xf440;   // clears bits 0..5, 7, 8, 9, 11
    pMgr->m_38e4 = 1.0f;
    pMgr->m_38e8 = 1.0f;
    pMgr->m_38ec = false;
    sub_0c18af0(pMgr);
    ((Unk_WaterMgr*)pMgr)->sub_0c18cf0();
    pMgr->m_05e8 = 0.0f;
    pMgr->m_05ec = 1.0f / 30.0f;
    pMgr->m_05f0 = 0.0f;
    pMgr->m_05f8 = 0;
    pMgr->m_013c.m_064 = true;
}

// Assignment of one Unk_Obj53980 block; the padding at +0x34, +0x98 and +0xe5 is not copied [V].
static inline void CopyBlock310(uint8_t* pDst, const uint8_t* pSrc)
{
    memcpy(pDst, pSrc, 0x34);
    memcpy(pDst + 0x40, pSrc + 0x40, 0x58);
    memcpy(pDst + 0xa0, pSrc + 0xa0, 0x45);
}

// @func 0x00c18af0
// While time runs: hands the current state to the "previous" copies and resets the accumulators.
// Otherwise drops the requests m_3bc1 and m_3bc8.
void sub_0c18af0(Unk_FxWaterMgr* pMgr)
{
    if (WaterTimeRuns()) {
        CopyBlock310(pMgr->m_0310[1], pMgr->m_0310[0]);
        for (int i = 0; i < 6; ++i)
            pMgr->m_3590[i] = 1.0f;
        for (Unk_WaterUnit* pUnit = pMgr->m_used.m_pNext; pUnit != RingEnd(&pMgr->m_used); pUnit = pUnit->m_pNext) {
            pUnit->m_22c = false;
            pUnit->m_2f8 = false;
        }
        Copy4(pMgr->m_02f0, pMgr->m_02c0);
        pMgr->m_36b8 = pMgr->m_3601;
        Copy4(pMgr->m_36c0, pMgr->m_3610);
        Copy4(pMgr->m_36d0, pMgr->m_3620);
        Store4(pMgr->m_3610, 1e5f, 1e5f, 1e5f, 1e5f);
        Store4(pMgr->m_3620, -1e5f, -1e5f, -1e5f, -1e5f);
        pMgr->m_36e8 = 0;
        pMgr->m_3601 = false;
        Store4(pMgr->m_02c0, 0.0f, 0.0f, 0.0f, 0.0f);
        pMgr->m_02d0.m_pos.m = _mm_setzero_ps();
        pMgr->m_02d0.m_rot.m = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    } else if (pMgr->m_3bc1) {
        pMgr->m_3bc1 = false;
        for (int i = 0; i < 4; ++i)
            pMgr->m_3bc8[i] = false;
    }
}

static inline __m128 Yzx(__m128 v) { return _mm_permute_ps(v, 9); }

// v rotated by the quaternion q: v + 2 * (w * (q x v) + q x (q x v)).  Lane 3 is not meaningful.
static inline __m128 RotateVec(__m128 q, __m128 v)
{
    const __m128 c = Yzx(_mm_sub_ps(_mm_mul_ps(q, Yzx(v)), _mm_mul_ps(Yzx(q), v)));
    const __m128 cc = Yzx(_mm_sub_ps(_mm_mul_ps(q, Yzx(c)), _mm_mul_ps(Yzx(q), c)));
    const __m128 t = _mm_add_ps(_mm_mul_ps(UnkV_Splat3(q), c), cc);
    return _mm_add_ps(v, _mm_add_ps(t, t));
}

// Plane (normal, d) moved by a locator: the point normal * -d and the normal are transformed and d
// is recomputed (inlined in 0xc18eb0 and 0xc18fc0).
static inline __m128 TransformPlane(const Locator& loc, __m128 plane)
{
    const __m128 zero = _mm_setzero_ps();
    const __m128 point = _mm_mul_ps(_mm_sub_ps(zero, UnkV_Splat3(plane)),
                                    _mm_blend_ps(plane, _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f), 8));
    const __m128 newPoint = _mm_add_ps(RotateVec(loc.m_rot.m, point), loc.m_pos.m);
    const __m128 newNormal = RotateVec(loc.m_rot.m, _mm_blend_ps(plane, zero, 8));
    return _mm_blend_ps(newNormal, _mm_sub_ps(zero, UnkV_Dot3(newNormal, newPoint)), 8);
}

// @func 0x00c18eb0
// Moves a plane by the manager's frame m_02d0.  No caller.
void sub_0c18eb0(const Unk_FxWaterMgr* pMgr, Unk_Vec4* pPlane)
{
    pPlane->m = TransformPlane(pMgr->m_02d0, pPlane->m);
}

// @func 0x00c18fc0
// Opens one record of the reflection plane manager per active unit with m_38 set.  No caller.
void sub_0c18fc0(Unk_FxWaterMgr* pMgr)
{
    uint32_t value = 1;
    for (Unk_WaterUnit* pUnit = pMgr->m_used.m_pNext; pUnit != RingEnd(&pMgr->m_used); pUnit = pUnit->m_pNext) {
        Unk_Vec4 plane;
        Unk_Vec4 boxMin;
        Unk_Vec4 boxMax;
        if (!sub_0c16cd0(pUnit, &plane, &boxMin, &boxMax) || !pUnit->m_2c || !pUnit->m_38)
            continue;
        plane.m = TransformPlane(pMgr->m_02d0, plane.m);
        const uint32_t idx = sub_0aa6500(g_179ca70);
        sub_0aa66c0(g_179ca70, idx, &plane);
        sub_0aa6880(g_179ca70, idx, value++);
        const uint32_t id = (uint32_t)pUnit->m_1c;
        sub_0aa68e0(g_179ca70, idx, 1, &id);
        sub_0aa6a90(g_179ca70, idx, &boxMin, &boxMax);
        const Unk_Vec4 center(_mm_mul_ps(_mm_add_ps(boxMax.m, boxMin.m), UnkV_RecipNR(_mm_set1_ps(2.0f))));
        sub_0aa6a70(g_179ca70, idx, &center);
        sub_0aa68c0(g_179ca70, idx);
    }
}

static inline uint32_t FloatBits(float f)
{
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}
static inline float VertexX(const Unk_PackedWaterVertex* p) { return ((const float*)p->m_00)[0]; }
static inline float VertexZ(const Unk_PackedWaterVertex* p) { return ((const float*)p->m_00)[2]; }

// @func 0x00c193e0
// Surface parameters under a position: the first active unit whose box holds it, then the first of
// its triangles around (x, z).  Returns false with the defaults when no unit holds the point, and
// false with *pOut untouched when that unit has no triangle there.  No caller.
//
// Kept as compiled: the triangle test ANDs the bits of the three edge products and takes any common
// bit as a hit, not only the sign; the blend weights are 0.5 each, so they add up to 1.5; sub_0c50d10
// does not write the position of *pOut.
bool sub_0c193e0(Unk_FxWaterMgr* pMgr, const Unk_Float3* pPos, Unk_FloatBlock15* pOut)
{
    const float x = pPos->x;
    const float y = pPos->y;
    const float z = pPos->z;
    const Unk_WaterUnit* pUnit = pMgr->m_used.m_pNext;
    for (; pUnit != RingEnd(&pMgr->m_used); pUnit = pUnit->m_pNext) {
        if (pUnit->m_2c && x >= pUnit->m_1a4.x && pUnit->m_1b0.x >= x && y >= pUnit->m_1a4.y &&
            pUnit->m_1b0.y >= y && z >= pUnit->m_1a4.z && pUnit->m_1b0.z >= z)
            break;
    }
    if (pUnit == RingEnd(&pMgr->m_used)) {
        sub_0c19370(pOut);
        float* pOutPos = (float*)pOut;
        pOutPos[0] = x;
        pOutPos[1] = y;
        pOutPos[2] = z;
        return false;
    }
    const Unk_WaterMesh* pMesh = UnitMesh(pUnit);
    const uint32_t count = pMesh->m_4c;
    const uint16_t* pIndex = pMesh->m_60;
    const Unk_PackedWaterVertex* pVertices = pMesh->m_50;
    for (uint32_t i = 0; i < count; ++i, pIndex += 3) {
        const Unk_PackedWaterVertex* pV0 = &pVertices[pIndex[0]];
        const Unk_PackedWaterVertex* pV1 = &pVertices[pIndex[1]];
        const Unk_PackedWaterVertex* pV2 = &pVertices[pIndex[2]];
        const float ax = VertexX(pV0) - x;
        const float az = VertexZ(pV0) - z;
        const float bx = VertexX(pV1) - x;
        const float bz = VertexZ(pV1) - z;
        const float cx = VertexX(pV2) - x;
        const float cz = VertexZ(pV2) - z;
        const float ab = ax * bz - az * bx;
        const float bc = bx * cz - bz * cx;
        const float ca = az * cx - ax * cz;
        if ((FloatBits(bc) & FloatBits(ab) & FloatBits(ca)) != 0) {
            Unk_FloatBlock15 v0;
            Unk_FloatBlock15 v1;
            Unk_FloatBlock15 v2;
            sub_0c1abb0(&v0, pV0);
            sub_0c1abb0(&v1, pV1);
            sub_0c1abb0(&v2, pV2);
            sub_0c50d10(pOut, &v0, &v1, &v2, 0.5f, 0.5f, 0.5f);
            return true;
        }
    }
    return false;
}

// INFERRED: the image passes the destructor 0xc17720 itself; C++ cannot take its address.
static void WaterMgrDestroy(void* p) { ((Unk_WaterMgr*)p)->~Unk_WaterMgr(); }

// @func 0x00c19680
// Static initialiser: constructs g_1a999a0 and registers its destructor.
void sub_0c19680()
{
    sub_0c17510((Unk_FxWaterMgr*)g_1a999a0);
    __cxa_atexit(WaterMgrDestroy, g_1a999a0, g_1520448);
}
