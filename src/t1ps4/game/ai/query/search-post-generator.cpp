// t1ps4/src/game/ai/query/search-post-generator.cpp (TU 259, 0x22e610..0x22fb21, 19 functions;
// 10 reconstructed here).  Reconstruction by o55-gai-14.  Path from the assert strings
// ('c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/query/search-post-generator.cpp'); the
// header '.\game/ai/query/search-post-generator.h' is named by the inline HasPosts (0x22fab0).
//
// The search post generator: a PostGenerator (ailib, unk/ailib.h) that turns the locked search
// points of an NPC's search path planner (knowledge +0x120, unk/game-ai.h) into posts.  vtable
// 0x1496620 (19 slots: the 18 PostGenerator slots plus GetMaxDesiredPathfinds at +0x90).  At most
// 20 posts (kMaxNumProbes / SearchPathPlanner::kMaxNumSearchPosts, assert text), one raycast per
// post while ray testing is enabled (PostGenerator +0x08 bit 0: 'm_rayTestingEnabled' [N] assert
// in GatherRaycastBatch; the base header still calls it m_bit0) and one path find per post.
// Constructed by 0x12e200 and 0x133010 (other TUs).
//
// Names with image evidence (assert function names): PrepareForKick, CollectPosts,
// NumRaycastsPerPost, NumPathfindsPerPost, GetMaxDesiredRaycasts, GetMaxDesiredPathfinds,
// ProcessResults, HasPosts (search-post-generator.h).  The class name Unk_SearchPostGenerator is a
// placeholder (file name only).  The overrides keep the base's placeholder slot names.
//
// Not reconstructed (claims released):
//   0x22e9b0 vf_38 KickRaycastBatch (843 bytes), 0x22ed00 vf_48 KickPathfindBatch (1076),
//   0x22f350 vf_50 GatherPathfindBatch (1231): large, cast-job / nav / search-graph callees
//   not declared yet.
//   0x22f140 vf_40 GatherRaycastBatch (526) calls slot +0x60 with the NPC (rsi), and
//   0x22f910 vf_68 / 0x22f9e0 vf_60 are bool (Process*) (debug-selection tests of the NPC);
//   unk/ailib.h declares vf_60 / vf_68 as void () (same proposal as cover-post-generator.cpp).
//   0x22fb00 / 0x22fb10 / 0x22fb20: PostGenerator's inline slots +0x78 / +0x80 / +0x88 (defined in
//   unk/ailib.h; the base vtable 0x14d73c0 points at them too), emitted in this TU.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/process.h"
#include "unk/ailib.h"        // PostGenerator, Unk_AiProcessHandle
#include "unk/game-ai.h"      // Unk_SearchPathPlanner and its member helpers, sub_00c0c80

#define SEARCH_POST_GENERATOR_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/query/search-post-generator.cpp"
#define SEARCH_POST_GENERATOR_H_FILE ".\\game/ai/query/search-post-generator.h"

class Unk_SearchPostGenerator : public PostGenerator
{
public:
    enum
    {
        kNumBasicRays = 1,   // [N] assert 'iPost * kNumBasicRays + startIndex < kMaxNumProbes'; value [V] (no multiply)
        kMaxNumProbes = 20,  // [N] same assert; value [V] (cmp 0x14 at 0x22f285)
    };

    explicit Unk_SearchPostGenerator(Process* pOwner);

    virtual bool vf_00();                       // PrepareForKick
    virtual void vf_08();                       // CollectPosts
    virtual U32  vf_10();                       // GetMaxDesiredRaycasts
    virtual U32  NumRaycastsPerPost();
    virtual U32  NumPathfindsPerPost();
    virtual bool vf_28();                       // HasPosts (inline in search-post-generator.h)
    virtual U32  vf_38(U32 first, U32 count);   // KickRaycastBatch (not reconstructed)
    virtual void vf_40(U32 first, U32 count);   // GatherRaycastBatch (not reconstructed, see header)
    virtual bool vf_48(U32 index);              // KickPathfindBatch (not reconstructed)
    virtual void vf_50(U32 pathfindIndex);      // GatherPathfindBatch (not reconstructed)
    virtual void vf_58();                       // ProcessResults
    virtual void vf_70();
    virtual U32  GetMaxDesiredPathfinds();      // +0x90, new in this class

    U8                  pad_1a01[0x1a10 - 0x1a01];
    Unk_AiProcessHandle m_hOwner;               // +0x1a10 [V] the NPC
};

// @func 0x0022e610
Unk_SearchPostGenerator::Unk_SearchPostGenerator(Process* pOwner)
    : PostGenerator(3), m_hOwner(pOwner)
{
}

// @func 0x0022e670
// PrepareForKick [N assert function name].  Ready once the NPC's planner waits for its path finds
// (step 2) with at least one locked search point.
bool Unk_SearchPostGenerator::vf_00()
{
    // The resolved owner is not tested: a dead handle reads +0x494 of NULL (original).
    Character* pNpc = (Character*)Unk_ProcessFromHandleNoMark(m_hOwner.m_pRec, m_hOwner.m_id);
    if (*((const U8*)pNpc + 0x494) & 2)   // UNRESOLVED: Character flag byte +0x494 bit 1
        return false;
    if (!sub_00c0c80(pNpc))
        return false;
    Unk_SearchPathPlanner* pPathPlanner = Unk_NpcSearchPathPlanner(pNpc);
    if (pPathPlanner == NULL)
        return false;
    if (Unk_PlannerProcessStep(pPathPlanner) != 2)   // eProcessStepRequestPathfind [N]
        return false;
    const I32 numLockedSearchPoints = Unk_PlannerNumSearchPosts(pPathPlanner);
    RECON_ASSERT(numLockedSearchPoints >= 0 && numLockedSearchPoints <= kMaxNumProbes,
                 "numLockedSearchPoints >= 0 && numLockedSearchPoints <= SearchPathPlanner::kMaxNumSearchPosts",
                 SEARCH_POST_GENERATOR_FILE, "PrepareForKick", 0x32);
    if (numLockedSearchPoints <= 0)
        return false;
    m_bPreparedForKick = true;
    return true;
}

// @func 0x0022e790
// CollectPosts [N assert function name]: one post per search post of the planner.
void Unk_SearchPostGenerator::vf_08()
{
    // The owner is read straight from the handle record (no validity test, no fences).
    Process* pNpc = m_hOwner.m_pRec->m_pProcess;
    if (g_177157b | g_177157c)
        CheckProcessAccessConflict(pNpc);
    if (g_177157d)
        RecordProcessAccess(pNpc, "", 0, "");
    Unk_SearchPathPlanner* pathPlanner = Unk_NpcSearchPathPlanner((Character*)pNpc);
    RECON_ASSERT(pathPlanner, "pathPlanner", SEARCH_POST_GENERATOR_FILE, "CollectPosts", 0x42);
    sub_06d3f30(Unk_PlannerNumSearchPosts(pathPlanner));
}

// @func 0x0022e840
U32 Unk_SearchPostGenerator::NumRaycastsPerPost()
{
    RECON_ASSERT(m_bPreparedForKick, "m_bPreparedForKick", SEARCH_POST_GENERATOR_FILE, "NumRaycastsPerPost", 0x4c);
    return m_bit0 ? kNumBasicRays : 0;   // m_rayTestingEnabled [N]
}

// @func 0x0022e8a0
U32 Unk_SearchPostGenerator::NumPathfindsPerPost()
{
    RECON_ASSERT(m_bPreparedForKick, "m_bPreparedForKick", SEARCH_POST_GENERATOR_FILE, "NumPathfindsPerPost", 0x52);
    return 1;
}

// @func 0x0022e8f0
// GetMaxDesiredRaycasts [N assert function name].
U32 Unk_SearchPostGenerator::vf_10()
{
    RECON_ASSERT(m_bPreparedForKick, "m_bPreparedForKick", SEARCH_POST_GENERATOR_FILE, "GetMaxDesiredRaycasts", 0x58);
    return NumRaycastsPerPost() * kMaxNumProbes;   // INFERRED: which constant named 20
}

// @func 0x0022e950
U32 Unk_SearchPostGenerator::GetMaxDesiredPathfinds()
{
    RECON_ASSERT(m_bPreparedForKick, "m_bPreparedForKick", SEARCH_POST_GENERATOR_FILE, "GetMaxDesiredPathfinds", 0x5e);
    return NumPathfindsPerPost() * kMaxNumProbes;   // INFERRED: which constant named 20
}

// @func 0x0022f820
// ProcessResults [N assert function name]: hands the planner on from step 2
// (eProcessStepRequestPathfind [N]) to step 3.
void Unk_SearchPostGenerator::vf_58()
{
    Character* pNpc = (Character*)Unk_ProcessFromHandleNoMark(m_hOwner.m_pRec, m_hOwner.m_id);
    if (pNpc == NULL)
        return;
    Unk_SearchPathPlanner* pathPlanner = Unk_NpcSearchPathPlanner(pNpc);
    if (pathPlanner == NULL)
        return;
    if (!Unk_PlannerFlag1740(pathPlanner))
        return;
    RECON_ASSERT(Unk_PlannerProcessStep(pathPlanner) == 2,
                 "pathPlanner->GetProcessStep() == SearchPathPlanner::eProcessStepRequestPathfind",
                 SEARCH_POST_GENERATOR_FILE, "ProcessResults", 0x170);
    Unk_PlannerProcessStep(pathPlanner) = 3;
}

// @func 0x0022fab0
// HasPosts [N assert function name, search-post-generator.h]: always asserts and answers false.
bool Unk_SearchPostGenerator::vf_28()
{
    RECON_ASSERT(0, "0", SEARCH_POST_GENERATOR_H_FILE, "HasPosts", 0x1b);
    return false;
}

// @func 0x0022faf0
// Empty override of PostGenerator slot +0x70 (the base clears +0x1a00).
void Unk_SearchPostGenerator::vf_70()
{
}
