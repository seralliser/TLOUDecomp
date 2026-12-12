// Search graph (t1ps4/src/game/ai/search/search-graph.h; search-graph.cpp is TU 266, not
// reconstructed): the inline accessors that other TUs inline, with the assert texts and line
// numbers of '.\\game/ai/search/search-graph.h' that every copy carries.
// NOT an original header.  Owner: o55-gai-9 (search-path-criterion.cpp, TU 249).  Others may
// append; do not reorder existing declarations.
// Evidence tags: [V] read/written as described (address given), [N] name from image text,
// [I] inferred.
//
// Each including TU has its own copy of the file string; the accessors take it as a macro so
// that the call sites stay readable.
#ifndef UNK_SEARCH_GRAPH_H
#define UNK_SEARCH_GRAPH_H

#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/process.h"   // U8, I32, U32

#define SEARCH_GRAPH_H_FILE ".\\game/ai/search/search-graph.h"

// A search-graph node: 0x30 bytes (index * 0x30 at 0x212d10). [V TU 249]
struct Unk_SearchNode
{
    enum { kMaxNumLinkedNode = 8 };   // [N] (asserted <= kMaxNumLinkedNode: `cmp 9; jb`, 0x213684)

    U8  pad_00[0x11];
    U8  m_linkedNodes[kMaxNumLinkedNode];   // +0x11 [V 0x2137e9] linked node indices [I]
    U8  m_linkDist[kMaxNumLinkedNode];      // +0x19 [V 0x213854] read by GetLinkDist [N]; x 1/16 by the callers
    int8_t m_numLinkedNodes;                  // +0x21 [V][N]
    U8  pad_22[2];
    I32 m_lastVisitTime;                    // +0x24 [V] clock frame, read by GetLastVisitTime [N]
    U8  pad_28[8];

    // GetNumLinkNodes [N] (line 0xc3).
    I32 GetNumLinkNodes() const
    {
        RECON_ASSERT(m_numLinkedNodes >= 0 && m_numLinkedNodes <= kMaxNumLinkedNode,
                     "m_numLinkedNodes >= 0 && m_numLinkedNodes <= kMaxNumLinkedNode",
                     SEARCH_GRAPH_H_FILE, "GetNumLinkNodes", 0xc3);
        return m_numLinkedNodes;
    }
    // GetLinkDist [N] (line 0xad).
    U8 GetLinkDist(I32 index) const
    {
        RECON_ASSERT(index >= 0 && index < m_numLinkedNodes, "index >= 0 && index < m_numLinkedNodes",
                     SEARCH_GRAPH_H_FILE, "GetLinkDist", 0xad);
        return m_linkDist[index];
    }
    // Index of `node` among the linked nodes, -1 when it is not linked.  Name [I]; inlined
    // without an assert (0x2137e7, 0x213b1d).
    I32 FindLink(U8 node) const
    {
        for (U32 i = 0; i < (U32)m_numLinkedNodes; i++)
            if (m_linkedNodes[i] == node)
                return (I32)i;
        return -1;
    }
};

// The graph: a node array with a count and a capacity, and the graph id at +0x20 (compared with
// g_151a1c8, the invalid id).  Embedded in the search coordinator group (+0x51c8) and in the
// search path planner (+0x1240). [V 0x213571, 0x213919]
struct Unk_SearchGraph
{
    Unk_SearchNode* m_pNodes;              // +0x00 [V]
    I32             m_numSearchNodes;      // +0x08 [V][N]
    I32             m_maxNumSearchNodes;   // +0x0c [V][N]
    U8              pad_10[0x10];
    U32             m_graphId;             // +0x20 [V]

    // GetSearchNode [N] (line 0x136).
    const Unk_SearchNode& GetSearchNode(I32 index) const
    {
        RECON_ASSERT(index >= 0 && index < m_numSearchNodes && m_numSearchNodes <= m_maxNumSearchNodes,
                     "index >= 0 && index < m_numSearchNodes && m_numSearchNodes <= m_maxNumSearchNodes",
                     SEARCH_GRAPH_H_FILE, "GetSearchNode", 0x136);
        return m_pNodes[index];
    }
    // GetNumSearchNodes [N] (line 0x139).
    I32 GetNumSearchNodes() const
    {
        RECON_ASSERT(m_numSearchNodes <= m_maxNumSearchNodes, "m_numSearchNodes <= m_maxNumSearchNodes",
                     SEARCH_GRAPH_H_FILE, "GetNumSearchNodes", 0x139);
        return m_numSearchNodes;
    }
    // GetLastVisitTime [N] (line 0x142).
    I32 GetLastVisitTime(I32 index) const
    {
        RECON_ASSERT(index >= 0 && index < m_numSearchNodes && m_numSearchNodes <= m_maxNumSearchNodes,
                     "index >= 0 && index < m_numSearchNodes && m_numSearchNodes <= m_maxNumSearchNodes",
                     SEARCH_GRAPH_H_FILE, "GetLastVisitTime", 0x142);
        return m_pNodes[index].m_lastVisitTime;
    }
};

// A search region of the coordinator group (Unk_SearchRegion, unk/ai-coordinator.h, from
// sub_01f5320): its sub-graph maps sub-graph node indices (+0x14, one byte each, count +0x74)
// to graph node indices; graph id +0x78; a zone at +0x80 (sub_0860500). [V 0x213517, 0x214500]
struct Unk_SearchRegion;
struct Unk_Zone;   // unk/region.h
static inline U32 Unk_SearchRegionGraphId(const Unk_SearchRegion* p)
{
    return *(const U32*)((const U8*)p + 0x78);
}
static inline Unk_Zone* Unk_SearchRegionZone(Unk_SearchRegion* p)
{
    return (Unk_Zone*)((U8*)p + 0x80);
}
// GetNodeIndex [N] (line 0x18e): 'index >= 0 && index < m_numSubGraphNodes'.
static inline U8 Unk_SearchRegionGetNodeIndex(const Unk_SearchRegion* p, I32 index)
{
    RECON_ASSERT(index >= 0 && index < *(const I32*)((const U8*)p + 0x74), "index >= 0 && index < m_numSubGraphNodes",
                 SEARCH_GRAPH_H_FILE, "GetNodeIndex", 0x18e);
    return ((const U8*)p + 0x14)[index];
}

// The coordinator group's graph (Unk_SearchCoordGroup +0x51c8; its id +0x51e8 is the one
// unk/ai-coordinator.h mentions). [V 0x2134c7, 0x2135c9]
struct Unk_SearchCoordGroup;
static inline const Unk_SearchGraph* Unk_SearchCoordGroupGraph(const Unk_SearchCoordGroup* p)
{
    return (const Unk_SearchGraph*)((const U8*)p + 0x51c8);
}

// search-graph.cpp (TU 266), not reconstructed.  Appended by o55-gai-10 for
// search-path-planner.cpp. [V abi]  Roles [I].
void sub_023e9f0(Unk_SearchGraph* pGraph, ptrdiff_t delta, const void* lo, const void* hi);   // 0x23e9f0 relocate
void sub_023e780(void* p);   // 0x23e780 release (search path planner +0x1268); type UNRESOLVED

#endif // UNK_SEARCH_GRAPH_H
