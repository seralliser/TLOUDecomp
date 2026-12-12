// t1ps4/src/game/ai/knowledge/search-path-planner.cpp (TU 254, 0x220340..0x228314, 53 functions;
// the small ones here).  Reconstruction by o55-gai-10.  Path from the asserts of GetBestSearchPost
// ('c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/knowledge/search-path-planner.cpp');
// the header 'search-path-planner.h' is named by the inlined Validate (0x220a30).
//
// The search path planner of an NPC (knowledge +0x120, Unk_SearchPathPlanner in unk/game-ai.h;
// only its offsets are known).  Members used here [V]:
//   +0x0000 / +0x17bc  check words 'm_checkSumStart' / 'm_checkSumEnd' (0x12345678) [N]
//   +0x08e0  count of best search posts (> 0 with byte +0x1741: 'HasBestSearchPost()' [N])
//   +0x08f0  best search post, +0x0960 its waypoint path, +0x0d70 the translated graph path
//   +0x1240  the planner's search graph (unk/search-graph.h), +0x1248 / +0x1260 reset by 0x226a90
//   +0x1268  an object released with sub_023e780 (search-graph.cpp)
//   +0x1748 / +0x1750 two allocations freed by 0x2209e0
//   +0x17b8  a time accumulated from GetProcessDeltaTime
// A planner token (g_1586a90, a process handle) lets one NPC at a time plan.
//
// Names with image evidence: GetBestSearchPost, GetBestSearchPostWaypointPath,
// GetBestTranslatedSearchGraphPath (assert function names), Validate (header assert, inlined).
//
// Not reconstructed (left unclaimed): everything above 170 bytes, and 0x220340 / 0x2212b0 /
// 0x2236e0 / 0x225b50 / 0x225b80 (calls into unreconstructed functions whose parameters are not
// resolved: sub_0220c10, sub_0221910, sub_0897cd0, sub_00b8630).
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/process.h"           // Process, Unk_ProcessHandle, Unk_ProcessFromHandle, GetProcessDeltaTime
#include "unk/corelib-memory.h"    // sub_0c81070
#include "unk/game-object.h"       // Character
#include "unk/game-ai.h"           // Unk_SearchPathPlanner, Unk_SearchPost, Unk_SearchPointsRequest
#include "unk/search-graph.h"      // Unk_SearchGraph, sub_023e780, sub_023e9f0

#define SEARCH_PATH_PLANNER_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/knowledge/search-path-planner.cpp"
#define SEARCH_PATH_PLANNER_H_FILE ".\\game/ai/knowledge/search-path-planner.h"

// Members of the planner by offset (see the file header).
#define SP_AT(T, p, off)  (*(T*)((U8*)(p) + (off)))
#define SP_CAT(T, p, off) (*(const T*)((const U8*)(p) + (off)))

// The planner token g_1586a90 (unk/game-ai.h) is this TU's .bss object; it is declared extern
// because the code reaches it through its address (lea, then loads). [V 0x225bb6]

// 'HasBestSearchPost()' [N], inlined in the three getters below.
static inline bool Unk_PlannerHasBestSearchPost(const Unk_SearchPathPlanner* p)
{
    return SP_CAT(I32, p, 0x8e0) > 0 && SP_CAT(bool, p, 0x1741);
}

// @func 0x00220480
Unk_SearchPointsRequest::Unk_SearchPointsRequest()
{
    field_00_0 = 0;
    field_04 = 0;
    field_30 = 0;
}

// @func 0x002209e0
void sub_02209e0(Unk_SearchPathPlanner* p)
{
    if (SP_AT(void*, p, 0x1748))
        sub_0c81070(SP_AT(void*, p, 0x1748));
    if (SP_AT(void*, p, 0x1750))
        sub_0c81070(SP_AT(void*, p, 0x1750));
    sub_023e780(&SP_AT(U8, p, 0x1268));
}

// @func 0x00220a20
// Relocation (caller knowledge.cpp 0x21a520): only the graph at +0x1240 holds pointers.
void sub_0220a20(Unk_SearchPathPlanner* p, ptrdiff_t delta, const void* lo, const void* hi)
{
    sub_023e9f0(&SP_AT(Unk_SearchGraph, p, 0x1240), delta, lo, hi);
}

// @func 0x00220a30
// Validate [N, header assert] inlined, then +0x17b8 accumulates the frame time (caller
// knowledge.cpp 0x21b830).
void sub_0220a30(Unk_SearchPathPlanner* p)
{
    RECON_ASSERT(SP_CAT(U32, p, 0x0) == 0x12345678, "m_checkSumStart == 0x12345678",
                 SEARCH_PATH_PLANNER_H_FILE, "Validate", 0x1e6);
    RECON_ASSERT(SP_CAT(U32, p, 0x17bc) == 0x12345678, "m_checkSumEnd == 0x12345678",
                 SEARCH_PATH_PLANNER_H_FILE, "Validate", 0x1e6);
    SP_AT(float, p, 0x17b8) += GetProcessDeltaTime();
}

// @func 0x00220ad0
bool sub_0220ad0(const Unk_SearchPathPlanner* p)
{
    return Unk_PlannerHasBestSearchPost(p);
}

// @func 0x00220af0
Unk_SearchPost* GetBestSearchPost(Unk_SearchPathPlanner* p)
{
    RECON_ASSERT(Unk_PlannerHasBestSearchPost(p), "HasBestSearchPost()", SEARCH_PATH_PLANNER_FILE,
                 "GetBestSearchPost", 0xa8);
    return &SP_AT(Unk_SearchPost, p, 0x8f0);
}

// @func 0x00220b50
Unk_PathWaypoints* GetBestSearchPostWaypointPath(Unk_SearchPathPlanner* p)
{
    RECON_ASSERT(Unk_PlannerHasBestSearchPost(p), "HasBestSearchPost()", SEARCH_PATH_PLANNER_FILE,
                 "GetBestSearchPostWaypointPath", 0xaf);
    return &SP_AT(Unk_PathWaypoints, p, 0x960);
}

// @func 0x00220bb0
void* GetBestTranslatedSearchGraphPath(Unk_SearchPathPlanner* p)
{
    RECON_ASSERT(Unk_PlannerHasBestSearchPost(p), "HasBestSearchPost()", SEARCH_PATH_PLANNER_FILE,
                 "GetBestTranslatedSearchGraphPath", 0xb6);
    return &SP_AT(U8, p, 0xd70);
}

// @func 0x002236a0
// qsort comparator (passed by 0x221910 and PostAnalyzeSearchPostBatch): records with bit 1 of byte
// +0x6c first, then by the float +0x34 descending.  The record type is UNRESOLVED.
int sub_02236a0(const void* pA, const void* pB)
{
    const U8* a = (const U8*)pA;
    const U8* b = (const U8*)pB;
    bool bFlag = (b[0x6c] & 2) != 0;
    if (!(a[0x6c] & 2)) {
        if (bFlag)
            return 1;
    } else if (!bFlag) {
        return -1;
    }
    float fa = *(const float*)(a + 0x34);
    float fb = *(const float*)(b + 0x34);
    if (fb > fa)
        return -1;
    return fa > fb;
}

// @func 0x00225bb0
// True when no live process holds the planner token.
bool sub_0225bb0()
{
    return Unk_ProcessFromHandle(g_1586a90.m_pRec, g_1586a90.m_id) == NULL;
}

// @func 0x00225d10
void sub_0225d10(Unk_ProcessHandle hNpc)
{
    if (g_1586a90.m_pRec == hNpc.m_pRec && g_1586a90.m_id == hNpc.m_id) {
        g_1586a90.m_pRec = NULL;
        g_1586a90.m_id = 0;
    }
}

// @func 0x00226a90
// Caller 0x1d7e40.  Resets +0x1248 and the graph id +0x1260 (g_151a1c8, the invalid id).
void sub_0226a90(Unk_SearchPathPlanner* p)
{
    SP_AT(I32, p, 0x1248) = 0;
    SP_AT(U32, p, 0x1260) = g_151a1c8;
}

// @func 0x002277b0
// UNRESOLVED: four empty functions at the end of the TU (no callers found).
void sub_02277b0()
{
}

// @func 0x002277c0
void sub_02277c0()
{
}

// @func 0x002277d0
void sub_02277d0()
{
}

// @func 0x002277e0
void sub_02277e0()
{
}
