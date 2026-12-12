// profile-mgr.cpp
//
// TU 1223 (0xa81870..0xa849ce, 52 functions; 39 here).  Reconstruction by o55-ndanim-16.
// Original path (assert file string):
//   c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/profiling/profile-mgr.cpp
//
// The profile manager (one static instance, .bss 0x1771810, Unk_ProfileMgr in unk/profiling.h):
// CPU / GPU / third category tables filled from built-in descriptor tables on first access
// (sub_0a81b60), per-thread marker rings (sub_0a82150), and small lookups.  The name -> id map at
// 0x1773a30 is a corelib hash table guarded by a spin lock (sub_0a84640).  Many members are empty in
// this build.  Class and member names are placeholders except where the assert text names them.
//
// Not reconstructed (left for a later pass):
//   0xa82330, 0xa823f0, StepBackThroughJobTrace 0xa824e0, 0xa827c0 (job-trace sampling; the trace
//     entry type lives in the corelib job-system.h, not in unk/),
//   0xa82970 / 0xa82a30 (JobSample constructors, same reason), 0xa828a0 (empty-bodied counting loop
//     under a ScopedTempAllocator: the loop skeleton cannot be expressed faithfully),
//   0xa82aa0, 0xa82df0, 0xa83440, ForAllTimingSamples 0xa83c10 (large), and the static initialiser
//     0xa84740 (constructs several objects whose layouts are not described).
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/assert.h"     // RECON_ASSERT
#include "unk/memory.h"     // Unk_SpinLockAcquire / Unk_SpinLockRelease
#include "unk/profiling.h"

static const char s_file[] =
    "c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/profiling/profile-mgr.cpp";

// The instance.  Accessed with rip-relative loads [V 0xa81b6c], so internal to this TU; its
// destructor is registered by the static initialiser.
static Unk_ProfileMgr g_1771810;

// @func 0x00a81870 sym=_ZL11sub_0a81870PcmPKcz
// @func 0x00a81930 sym=_ZL11sub_0a81930PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a81870, sub_0a81930)

inline Unk_ProfileLockedBlock::~Unk_ProfileLockedBlock()
{
    Unk_SpinLockAcquire(&m_lock);
    m_28 = 0;
    m_20 = 0;
    m_24 = 0;
    Unk_SpinLockRelease(&m_lock);
}

// @func 0x00a81a50 sym=_ZN14Unk_ProfileMgrD2Ev
// Destructor: only the two lock-guarded members (+0x110, then +0xd0) do work.
Unk_ProfileMgr::~Unk_ProfileMgr()
{
}

// 12-byte object at .bss 0x17717f8, constructed by the static initialiser [V 0xa84762].
// INFERRED file-local type: no other TU touches it.
struct Unk_Profile0c
{
    Unk_Profile0c();
    uint32_t m_00;
    uint16_t m_04;
    uint8_t  m_06;
    uint8_t  pad_07;
    float    m_08;
};

// @func 0x00a81b40 sym=_ZN13Unk_Profile0cC2Ev
// No caller (the static initialiser inlines it).
Unk_Profile0c::Unk_Profile0c()
{
    m_06 = 0;
    m_04 = 0;
    m_00 = 0;
    m_08 = 40.0f;
}

// @func 0x00a81b60
// The profiler: filled on first use (CPU category count still 0).
void* sub_0a81b60(void)
{
    if (g_1771810.m_a08 == 0)
        sub_0a81c30(&g_1771810);
    return &g_1771810;
}

// @func 0x00a81c20
uint32_t sub_0a81c20(void* pProfiler)
{
    return ((Unk_ProfileMgr*)pProfiler)->m_a08;
}

// @func 0x00a81c30
// Fills the CPU categories from the 41 built-in descriptors, then the GPU ones from TU 1228.
void sub_0a81c30(void* pProfiler)
{
    sub_0a81d60(pProfiler, g_14ee090, 41);
    sub_0a81ec0(pProfiler, sub_0a85af0(), sub_0a85ae0());
}

// @func 0x00a81cd0
// Empty in this build; no caller in the image, so its arguments are UNRESOLVED.
void sub_0a81cd0() {}

// @func 0x00a81ce0
// Empty; no caller, arguments UNRESOLVED.
void sub_0a81ce0() {}

// @func 0x00a81cf0
// Empty; no caller, arguments UNRESOLVED.
void sub_0a81cf0() {}

// @func 0x00a81d00
// Empty; no caller, arguments UNRESOLVED.
void sub_0a81d00() {}

// @func 0x00a81d10
// Empty; no caller, arguments UNRESOLVED.
void sub_0a81d10() {}

// @func 0x00a81d20
// CPU counterpart of AppendGpuCategory without its asserts.
void sub_0a81d20(void* pProfiler, const Unk_ProfileCategory* category)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    pMgr->m_408[category->m_category] = *category;
    uint32_t count = category->m_category + 1;
    if (pMgr->m_a08 < count)
        pMgr->m_a08 = count;
}

// @func 0x00a81d60
void sub_0a81d60(void* pProfiler, const Unk_ProfileCategory* categories, uint32_t count)
{
    for (; count != 0; count--, categories++)
        sub_0a81d20(pProfiler, categories);
}

// @func 0x00a81dc0
void AppendGpuCategory(void* pProfiler, const Unk_ProfileCategory* category)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    RECON_ASSERT(pMgr->m_gpuCategories < 0x80, "m_gpuCategories < kProfileGpuCategoryMaximum", s_file,
                 "AppendGpuCategory", 0x175);
    RECON_ASSERT(category->m_category < 0x80, "category->m_category < kProfileGpuCategoryMaximum", s_file,
                 "AppendGpuCategory", 0x176);
    RECON_ASSERT(category->m_pName != NULL, "category->m_pName", s_file, "AppendGpuCategory", 0x178);
    pMgr->m_a10[category->m_category] = *category;
    uint32_t count = category->m_category + 1;
    if (pMgr->m_gpuCategories < count)
        pMgr->m_gpuCategories = count;
}

// @func 0x00a81ec0
void sub_0a81ec0(void* pProfiler, const Unk_ProfileCategory* categories, uint32_t count)
{
    for (; count != 0; count--, categories++)
        AppendGpuCategory(pProfiler, categories);
}

// @func 0x00a82130
// Empty in this build (caller render-mgr.cpp passes the profiler).
void sub_0a82130(void* pProfiler)
{
    (void)pProfiler;
}

// @func 0x00a82140
// Empty; no caller, arguments UNRESOLVED.
void sub_0a82140() {}

// @func 0x00a82150
// Next marker of the thread's ring, reset; NULL when the thread has no ring, profiling is off or
// the ring has no storage.  The final NULL test is in the image [V 0xa821bc].
Unk_ProfileMarker* sub_0a82150(void* pProfiler, uint8_t thread)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    if (thread >= pMgr->m_150)
        return NULL;
    Unk_ProfileMarkerRing* pRing = pMgr->m_158[thread];
    if (pRing == NULL)
        return NULL;
    if (!pMgr->m_3ec)
        return NULL;
    if (pRing->m_00 == NULL)
        return NULL;
    uint64_t index = pRing->m_18;
    pRing->m_18 = (index + 1) % pRing->m_08;
    Unk_ProfileMarker* pMarker = &pRing->m_00[index];
    if (pRing->m_10 < pRing->m_08)
        pRing->m_10++;
    if (pMarker == NULL)
        return NULL;
    pMarker->m_pName = NULL;
    pMarker->m_end = ~0ull;
    pMarker->m_start = ~0ull;
    pMarker->m_jobId = 0;
    pMarker->field_18 = 0;
    pMarker->field_28 = 0;
    return pMarker;
}

// @func 0x00a82200
// Next 0x48-byte record of the range; when full, the last one is returned again.
Unk_ProfileItem48* sub_0a82200(void* pProfiler)
{
    Unk_ProfileItemRange* pRange = ((Unk_ProfileMgr*)pProfiler)->m_2f0;
    if (pRange == NULL)
        return NULL;
    Unk_ProfileItem48* p = pRange->m_08;
    if (p < pRange->m_10)
    {
        pRange->m_08 = p + 1;
        return p;
    }
    return pRange->m_10 - 1;
}

// @func 0x00a82230
// Takes the next record of the m_3a8 ring under the m_3c0 lock and clears it.
Unk_ProfileEvent78* sub_0a82230(void* pProfiler)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    if (pMgr->m_3a8 == NULL)
        return NULL;
    if (!pMgr->m_3ec)
        return NULL;
    Unk_SpinLockAcquire(&pMgr->m_3c0);
    Unk_ProfileEvent78* p = sub_0a85630(pMgr->m_3a8);
    if (p != NULL)
    {
        p->m_24 = 0;
        p->m_28 = 0;
        p->m_2c = 0;
        p->m_10[0] = 0;
        p->m_10[1] = 0;
        p->m_20 = 0;
        p->m_50[0] = 0;
        p->m_50[1] = 0;
        p->m_60 = 0;
    }
    Unk_SpinLockRelease(&pMgr->m_3c0);
    return p;
}

// @func 0x00a82300
// Returns 0 in this build (caller profile-cpu.cpp 0xa866d0 ignores the value; return type
// UNRESOLVED beyond "32-bit zero").
int32_t sub_0a82300(void* pProfiler, const char* text)
{
    (void)pProfiler;
    (void)text;
    return 0;
}

// @func 0x00a82310
// Empty; no caller, arguments UNRESOLVED.
void sub_0a82310() {}

// @func 0x00a82320
// Empty; no caller, arguments UNRESOLVED.
void sub_0a82320() {}

// @func 0x00a827e0
// Empty; no caller, arguments UNRESOLVED.
void sub_0a827e0() {}

// @func 0x00a827f0
uint32_t sub_0a827f0(void* pProfiler)
{
    return ((Unk_ProfileMgr*)pProfiler)->m_gpuCategories;
}

// @func 0x00a82800
uint32_t sub_0a82800(void* pProfiler)
{
    return ((Unk_ProfileMgr*)pProfiler)->m_2218;
}

// @func 0x00a82810
// CPU category `id`, or the fallback entry (id is signed: `js` [V 0xa82819]).
const Unk_ProfileCategory* sub_0a82810(void* pProfiler, int32_t id)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    if (id >= 0 && (uint32_t)id < pMgr->m_a08)
        return &pMgr->m_408[id];
    return &g_1525da8;
}

// @func 0x00a82840
const Unk_ProfileCategory* sub_0a82840(void* pProfiler, int32_t id)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    if (id >= 0 && (uint32_t)id < pMgr->m_gpuCategories)
        return &pMgr->m_a10[id];
    return &g_1525dc0;
}

// @func 0x00a82870
const Unk_ProfileCategory* sub_0a82870(void* pProfiler, int32_t id)
{
    Unk_ProfileMgr* pMgr = (Unk_ProfileMgr*)pProfiler;
    if (id >= 0 && (uint32_t)id < pMgr->m_2218)
        return &pMgr->m_1618[id];
    return &g_1525dd8;
}

// @func 0x00a82930
// Empty in this build (profile-cpu.cpp 0xa867b0 tail-calls it with its scope object).
void sub_0a82930(void* p)
{
    (void)p;
}

// @func 0x00a82940
// Empty; no caller, arguments UNRESOLVED.
void sub_0a82940() {}

// @func 0x00a82950
// Returns 0; no caller, arguments and return type UNRESOLVED.
int32_t sub_0a82950() { return 0; }

// @func 0x00a82960
// Returns 0; no caller, arguments and return type UNRESOLVED.
int32_t sub_0a82960() { return 0; }

// @func 0x00a83bf0
const char* sub_0a83bf0(int32_t code)
{
    if (code >= 0 && code < 3)
        return g_14ee470[code];
    return "Unknown error";
}

// @func 0x00a84610
// Empty; no caller, arguments UNRESOLVED.
void sub_0a84610() {}

// @func 0x00a84620
uint32_t sub_0a84620(uint64_t key)
{
    return sub_0a84640(&g_1773a30, key);
}

// @func 0x00a84640
// Id stored for `key`, or 0; the table is read under the map's lock while the map is in use.
uint32_t sub_0a84640(Unk_ProfileNameMap* pMap, uint64_t key)
{
    uint32_t value = 0;
    if (pMap->m_70)
    {
        Unk_SpinLockAcquire(&pMap->m_lock);
        Unk_HashTable<uint64_t, uint32_t>::Node* pEnd = pMap->m_table.EndNode();
        Unk_HashTable<uint64_t, uint32_t>::Iter it = pMap->m_table.Find(key);
        value = 0;
        if (it.node != pEnd)
            value = it.node->value;
        Unk_SpinLockRelease(&pMap->m_lock);
    }
    return value;
}

// @func 0x00a84730
// Empty; no caller, arguments UNRESOLVED.
void sub_0a84730() {}
