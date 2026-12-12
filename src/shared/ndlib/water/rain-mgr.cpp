// rain-mgr.cpp
//
// TU 1417 (0xc12f60..0xc151f7, 36 functions).  Reconstruction by o55-ndanim-13.
// Original path (assert file string at 0x118f663):
//   c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/water/rain-mgr.cpp
//
// The rain manager: one instance (.bss 0x1a94480, here g_rainMgr) holding two rain units
// (0x1280 bytes each: a simulation object of TU 1424 at +0x80, a buffer of g_1a94444 bytes and a
// draw object), two per-screen view blocks and the rain materials found by name in the level's
// material list ('Cannot find materials for rain, talk to Carlos').  Each frame the render job
// (sub_0c13e20) sets up the enabled units (SetupRain [N]) and runs their simulation, as a job
// (RainJob [N]) when m_2550 is set; the scene renderer adds the draw objects to its list
// (sub_0c145c0, pass 0x1a).  Layouts: unk/ndlib-water.h.
//
// The manager object is named g_rainMgr in C++ with the symbol g_1a94480: other TUs declare
// that symbol as `uint8_t g_1a94480[]` (unk/movie.h, unk/render.h), which this TU includes.
// For the same reason 0xc135a0 and 0xc144b0 keep the free-function prototypes of unk/render.h.
//
// Not reconstructed: 0xc147d0 (1620 bytes: copies about 130 simulation fields and the camera /
// light state into the 0x8d0-byte constant buffer) and 0xc14e40 (the draw object's render slot,
// 21 render callees); both need simulation and render layouts that are not known yet.
#include "unk/nd-tu-statics.h"
#include "unk/assert.h"          // RECON_ASSERT, RECON_ASSERTF
#include "unk/startup.h"         // Unk_AllocContext, Unk_JobDesc, sub_0c6ad30, sub_0c6b090, sub_0c84610, sub_0c84a70, sub_0c812c0
#include "unk/corelib-memory.h"  // operator new overloads
#include "unk/job.h"             // Unk_JobNameRecord, sub_0002570
#include "unk/ndlib-util.h"      // sub_09b1f00, Unk_MaterialTable
#include "unk/render.h"          // Unk_177f750, Unk_FrameParams, Unk_NgenMaterial, Unk_DrawItemTable, ...
#include "unk/script.h"          // LookupPointer
#include "unk/ndphys.h"          // g_1a999a0
#include "unk/ndlib-water.h"

#include <stdio.h>


static const char s_file[] = "c:/perforce/discbot02/t1ps4final-1.11/shared/src/ndlib/water/rain-mgr.cpp";

// Gnm pixel-shader binary as 0xc13830 patches it.  File-local view (only this TU touches it in
// this form); INFERRED: input-semantic table after a word table whose length is the top byte of
// +0x00, entries of two bytes whose low byte is the semantic index.
struct Unk_RainPsInput
{
    uint16_t m_index : 8;      // [V 0xc139c0: u16 load, +0xff, byte store]
    uint16_t m_rest  : 8;
};
struct Unk_RainPsShader
{
    uint32_t m_00;             // +0x00 [V 0xc1399d] top byte: words before the input table
    uint8_t  pad_04[0x34];
    uint8_t  m_numInputs;      // +0x38 [V 0xc139a2]
};

// @func 0x00c12f60 sym=_ZL11sub_0c12f60PcmPKcz
// @func 0x00c13020 sym=_ZL11sub_0c13020PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c12f60, sub_0c13020)

// Frame parameters as this TU reads them [V 0xc13e67, 0xc14267, 0xc140c5].
static inline Unk_FrameParams* RainFrameParams()
{
    return (Unk_FrameParams*)sub_09b1f00();
}

// @func 0x00c13190
// Reset of a unit: clears the flags and allocates its buffer (context 5), then initialises the
// simulation over it.
void Unk_RainUnit::sub_0c13190()
{
    m_id   = 0;
    m_04   = 0;
    m_0c   = false;
    m_0d   = false;
    m_0e   = false;
    m_10   = 0;
    m_14   = false;
    m_1208 = false;
    m_11f0.m_10 = g_1a94444;
    m_11f0.m_14 = 0;
    Unk_AllocContext ctx;
    ctx.field_00 = 5;
    m_11f0.m_00 = new (&ctx) uint8_t[m_11f0.m_10];
    sub_0c1aed0(&m_sim, g_153d4d0, 0, g_1a94444, m_11f0.m_00, 0, 0);
}

// @func 0x00c13230
// Constructor (the units' members and the view blocks are constructed inline).
Unk_RainMgr::Unk_RainMgr() : m_2504(true), m_2508(0), m_2550(true), m_5448(false), m_54a0(0)
{
    __atomic_exchange_n(&m_5490, 0, __ATOMIC_SEQ_CST);
    m_counters[0] = NULL;
    m_counters[1] = NULL;
}

// @func 0x00c135a0
// Creates the draw objects of both units (caller render-mgr.cpp, p = g_1a94480).
void sub_0c135a0(uint8_t* p, Unk_GfxDevice* pDevice)
{
    Unk_RainMgr* pMgr = (Unk_RainMgr*)p;
    pMgr->m_units[0].sub_0c135d0(pDevice);
    pMgr->m_units[1].sub_0c135d0(pDevice);
}

// @func 0x00c135d0
// The draw object: a 0x8d0-byte constant buffer, a structured buffer of g_153d4d0 0x40-byte
// elements and an index buffer of 200 quads (two triangles 0,2,1 / 0,3,2 each).
void Unk_RainUnit::sub_0c135d0(Unk_GfxDevice* pDevice)
{
    Unk_AllocContext ctx;
    ctx.field_00 = 5;
    m_1210 = new (&ctx, 0x10) Unk_RainDrawable;

    uint32_t memType = 0x10;
    sub_0b49500(&m_1210->m_20, pDevice, &memType, 0x8d0, 7, NULL);

    Unk_AllocContext ctx2;
    ctx2.field_00 = 0x10;
    sub_0b495f0(&m_1210->m_28, pDevice, &ctx2, 0x40, g_153d4d0, 7, NULL);

    // INFERRED: buffer description {0x960 bytes, 8} and {type 2, stride 2 << 16} (the layout
    // sub_0b495f0 builds for its own buffers).
    uint64_t desc[2];
    desc[0] = 0x800000960ull;
    desc[1] = 0x20002ull;
    uint16_t indices[1200];
    uint32_t v = 0;
    for (int64_t i = 0; i < 1200; i += 6) {
        indices[i + 0] = v;
        indices[i + 1] = v | 2;
        indices[i + 2] = v | 1;
        indices[i + 3] = v;
        indices[i + 4] = v | 3;
        indices[i + 5] = v | 2;
        v += 4;
    }
    Unk_AllocContext ctx3;
    ctx3.field_00 = 0x10;
    sub_0b43500(&m_1210->m_40, pDevice, &ctx3, desc, indices, 0x39, 1);
    m_1208 = true;
}

// @func 0x00c13750
// [N assert function 'Init']: no units, no override; looks the material names up and adds the
// two units.
void Unk_RainMgr::Init(const Unk_RainMgrArgs* pArgs)
{
    m_numUnits = 0;
    m_548c = false;
    m_548d = false;
    m_5484 = 0.0f;
    m_5488 = 0.0f;
    sub_0c13810(pArgs);
    bool result = sub_0c13830();
    RECON_ASSERTF(result, "result", s_file, "Init", 0x74, "Cannot find materials for rain, talk to Carlos");
    sub_0c13a40(0x6f5b20d2);
    sub_0c13a40(0x6218060b);
}

// @func 0x00c13810
void Unk_RainMgr::sub_0c13810(const Unk_RainMgrArgs* pArgs)
{
    m_2510 = pArgs->m_sid;
    m_2518 = pArgs->m_names;
}

// Case-insensitive prefix compare (inlined; ASCII 'A'..'Z' only) [V 0xc138ef..0xc13946].
static inline uint8_t RainToLower(uint8_t c)
{
    return (uint8_t)(c + ((uint8_t)(c - 'A') < 26 ? 0x20 : 0));
}
static inline bool RainNameMatches(const char* pPattern, const char* pName)
{
    for (char c = *pPattern; c != 0; c = *pPattern) {
        char n = *pName;
        if (n == 0)
            return false;
        if (RainToLower((uint8_t)c) != RainToLower((uint8_t)n))
            return false;
        pName++;
        pPattern++;
    }
    return true;
}

// @func 0x00c13830
// Finds the rain materials: every material of the level's list whose name starts with one of the
// rain material names is recorded under that name's index; for each of its parameters whose
// pixel shader's first input semantic index is 16, all input semantic indices are decremented.
// Stops when every name has been found.  False only when there is no level list.
bool Unk_RainMgr::sub_0c13830()
{
    m_5400 = 0;
    if (m_2540 == NULL || m_2540->m_1b0 == NULL)
        return false;
    Unk_MaterialTable* pList = m_2540->m_1b0->m_d0;
    m_53f8 = pList;
    const Unk_RainMaterialNames* pNames = m_2518;
    if (pNames == NULL || pList->count == 0)
        return true;
    for (uint64_t i = 0; i < pList->count; i++) {
        Unk_NgenMaterial* pMat = *(Unk_NgenMaterial**)((uint8_t*)pList->entries + i * 0x28);
        const char* pMatName = (const char*)sub_0b6bdd0(pMat);
        for (int64_t j = 0; j < pNames->m_count; j++) {
            if (!RainNameMatches(pNames->m_entries[j].m_name, pMatName))
                continue;
            m_5358[j] = pMat;
            for (uint64_t k = 0; k < pMat->m_00; k++) {
                Unk_NgenMatParam** ppParams = m_5358[j]->m_08;
                if (ppParams == NULL || ppParams[k] == NULL || ppParams[k]->m_10 == NULL)
                    continue;
                Unk_RainPsShader* pShader = *(Unk_RainPsShader**)*ppParams[k]->m_10->m_30;
                uint32_t skip = pShader->m_00 >> 24;
                if (pShader->m_numInputs == 0)
                    continue;
                Unk_RainPsInput* pInputs = (Unk_RainPsInput*)((uint8_t*)pShader + skip * 4 + 0x3c);
                if (*(uint8_t*)pInputs != 0x10)
                    continue;
                for (int64_t n = 0; n < pShader->m_numInputs; n++)
                    pInputs[n].m_index--;
            }
            m_5350++;
        }
        if (m_5350 == (uint32_t)pNames->m_count)
            break;
    }
    return true;
}

// @func 0x00c13a40
// Adds a unit (at most two; the count is compared unsigned): reset, string id `sid`, level, and
// its material.
void Unk_RainMgr::sub_0c13a40(uint32_t sid)
{
    if (m_numUnits > 1)
        return;
    Unk_RainUnit& u = m_units[m_numUnits];
    u.sub_0c13190();
    u.m_0c = false;
    u.m_0d = false;
    u.m_04 = sid;
    u.m_20 = false;
    u.m_28 = m_2540;
    u.m_38 = NULL;
    u.m_48 = NULL;
    u.m_id = m_numUnits;
    sub_0c13bc0(m_numUnits);
    m_numUnits++;
}

// @func 0x00c13b70
void Unk_RainMgr::sub_0c13b70()
{
    m_2518 = (const Unk_RainMaterialNames*)LookupPointer(m_2510);
}

// @func 0x00c13ba0
void Unk_RainMgr::sub_0c13ba0(Unk_RainLevel* pLevel, bool second)
{
    if (second)
        m_2548 = pLevel;
    else
        m_2540 = pLevel;
}

// Material-table entry of `id`, NULL when absent (sub_0afe0f0 returns -1) [V 0xc13c6c].
static inline const void* RainFindMaterial(Unk_MaterialTable* pTable, uint32_t id)
{
    uint32_t index = sub_0afe0f0(pTable, id);
    if (index == 0xffffffffu)
        return NULL;
    return (const uint8_t*)pTable->entries + (uint64_t)index * 0x28;
}

// @func 0x00c13bc0
// Loads the material of unit `index`: looked up by id in the second level's table first, then in
// the first level's.  Returns before the cached data is copied only when neither level has a
// table.
void Unk_RainMgr::sub_0c13bc0(uint32_t index)
{
    Unk_RainLevel* pFirst = m_2540;
    if (pFirst == NULL)
        return;
    const Unk_RainMaterialNames* pNames = m_2518;
    if (pNames == NULL)
        return;
    Unk_RainUnit& u = m_units[index];
    if (u.m_10 >= (uint32_t)pNames->m_count)
        return;
    Unk_RainLevel* pSecond = m_2548;
    uint32_t id = pNames->m_entries[u.m_10].m_sid;
    printf("Trying to load rain material '%s' !!!!!!!!!!!\n", "");
    sub_0c84610(6);
    sub_0c84a70("Trying to load rain material '%s' !!!!!!!!!!!\n", "");

    bool secondHasTable = false;
    const void* pEntry = NULL;
    if (pSecond != NULL && pSecond->m_178 != NULL) {
        secondHasTable = true;
        pEntry = RainFindMaterial(pSecond->m_178, id);
    }
    if (pEntry != NULL) {
        u.m_38 = pEntry;
    } else if (Unk_MaterialTable* pTable = pFirst->m_178) {
        u.m_38 = RainFindMaterial(pTable, id);
    } else {
        u.m_38 = NULL;
        if (!secondHasTable)
            return;
    }
    if (sub_0c13d70(&u))
        u.m_0d = true;
}

// @func 0x00c13d20
// Reloads the materials of both units.
void Unk_RainMgr::sub_0c13d20()
{
    for (uint32_t i = 0; i < 2; i++) {
        m_units[i].m_38 = NULL;
        m_units[i].m_0d = false;
        sub_0c13bc0(i);
    }
}

// @func 0x00c13d70
// Copies the cached per-unit data when there is some (m_5400).
bool Unk_RainMgr::sub_0c13d70(Unk_RainUnit* pUnit)
{
    if (m_5400 == 0)
        return false;
    uint32_t id = pUnit->m_id;
    pUnit->m_40 = m_5408[id];
    pUnit->m_48 = m_5418[id];
    pUnit->m_18 = m_5428[id];
    return true;
}

// @func 0x00c13db0
// Pre-process update (caller PreProcessUpdate).
void Unk_RainMgr::sub_0c13db0()
{
    m_2520 = false;
    sub_0c144e0();
    m_2508 = 0;
}

// @func 0x00c13e00
void Unk_RainMgr::sub_0c13e00(Unk_RainLevel* pLevel)
{
    m_2540 = pLevel;
}

// @func 0x00c13e10
void Unk_RainMgr::sub_0c13e10()
{
}

// @func 0x00c13e20
// Render-frame update (caller RenderFrameJob): when the water system is active (g_1a999a0 +0x100)
// and rain is enabled or forced (m_5448), sets up every unit whose settings block is enabled and
// whose state flag (or m_5448) is set; the view blocks are refreshed once, before the first unit.
void Unk_RainMgr::sub_0c13e20()
{
    if (!g_1a999a0[0x100])
        return;
    if (!m_2504 && !m_5448)
        return;
    // Settings blocks at +0xe60 (unit 0) and +0xf20 (unit 1); first U32: enabled [V 0xc13f04].
    uint8_t* pSettings = (uint8_t*)RainFrameParams()->m_0d8[1];
    if (pSettings == NULL)
        return;
    Unk_RainState* pState = sub_0c140b0();
    bool viewsDone = false;
    for (uint64_t i = 0; i < 2; i++) {
        Unk_RainUnit& u = m_units[i];
        u.m_0d = false;
        u.m_0e = false;
        uint32_t enabled = i == 0 ? *(uint32_t*)(pSettings + 0xe60) : *(uint32_t*)(pSettings + 0xf20);
        if (enabled == 0)
            continue;
        if (!pState->m_20[i] && !m_5448)
            continue;
        if (!viewsDone) {
            sub_0c14120();
            viewsDone = true;
        }
        u.m_e88 = true;
        SetupRain(&u);
    }
}

// @func 0x00c140b0
// The rain state of the current frame parameters, created on first use (NULL without frame
// parameters).
Unk_RainState* sub_0c140b0(void)
{
    Unk_FrameParams* pFrame = RainFrameParams();
    if (pFrame == NULL)
        return NULL;
    if (pFrame->m_188 == 0) {
        Unk_AllocContext ctx;
        ctx.field_00 = 0x45;
        Unk_RainState* pState = (Unk_RainState*)operator new(0x30, &ctx, 0x10);
        pFrame->m_188 = (uint64_t)pState;
        pState->m_00 = 50.0f;
        pState->m_10[0] = 0.0f;
        pState->m_10[1] = -1.0f;
        pState->m_10[2] = 0.0f;
        pState->m_10[3] = 0.0f;
        pState->m_20[0] = false;
        pState->m_20[1] = false;
    }
    return (Unk_RainState*)pFrame->m_188;
}

// Vector helpers (inlined): xyz negation with the sign mask {-0, -0, -0, +0}, xyz store.
static inline __m128 RainNegate3(__m128 v)
{
    return _mm_xor_ps(v, _mm_setr_ps(-0.0f, -0.0f, -0.0f, 0.0f));
}
static inline void RainStore3(float* p, __m128 v)
{
    p[0] = v[0];
    p[1] = v[1];
    p[2] = v[2];
}

// @func 0x00c14120
// Refreshes the view blocks: one per screen, with the render camera 0 position and the negated
// axes of rows 2 and 0.
void Unk_RainMgr::sub_0c14120()
{
    for (uint32_t i = 0; i < g_177f750.m_88; i++) {
        const Unk_RenderViewCtx* pView = (const Unk_RenderViewCtx*)(g_177f750.m_18 + (uint64_t)i * 0x38);
        Unk_RainView& view = m_views[i];
        sub_0c0ef80(this, pView, &view);
        view.m_1560 = pView;
        const uint8_t* pCam = (const uint8_t*)sub_0aa82a0(0);
        __m128 row2 = *(const __m128*)(pCam + 0x220);
        __m128 row3 = *(const __m128*)(pCam + 0x230);
        __m128 row0 = *(const __m128*)(pCam + 0x200);
        RainStore3(view.m_100, row3);
        RainStore3(view.m_10c, RainNegate3(row2));
        RainStore3(view.m_118, RainNegate3(row0));
    }
}

// @func 0x00c14220
// [N assert function 'SetupRain'] Sets up one unit for the frame (type 0 and type 1 have their
// own settings block and set-up function in TU 1418), hands the buffer to the simulation and runs
// it: as a job ('RainJob', counter m_counters[m_id]) when m_2550 is set, else directly.
void Unk_RainMgr::SetupRain(Unk_RainUnit* pUnit)
{
    Unk_FrameParams* pFrame = RainFrameParams();
    if (pFrame->m_0d8[1] == 0)
        return;
    const Unk_RenderViewCtx* pView = (const Unk_RenderViewCtx*)g_177f750.m_18;
    sub_0abb190(pView);
    void* pD8 = (void*)pFrame->m_0d8[0];
    uint8_t* pSettings = (uint8_t*)pFrame->m_0d8[1];
    uint32_t type = pUnit->m_id;
    if (type == 1) {
        sub_0c153e0(this, pUnit, *(uint32_t*)(pSettings + 0xf30));
        sub_0c15fe0(this, &pUnit->m_sim.m_080, pSettings + 0xf20, pD8, pView, m_views);
    } else if (type == 0) {
        sub_0c153e0(this, pUnit, *(uint32_t*)(pSettings + 0xe74));
        sub_0c15430(this, &pUnit->m_sim.m_080, pSettings + 0xe60, pD8, pView, m_views);
    }
    pUnit->m_0d = true;
    pUnit->m_sim.m_080 = type;
    pUnit->m_sim.m_084 = 0;
    pUnit->m_sim.m_220 = pUnit->m_11f0;
    pUnit->m_0f = true;
    if (m_2550) {
        m_5430 = true;
        RECON_ASSERT(m_counters[pUnit->m_id] == NULL, "m_counters[rainUnit.m_id] == NULL", s_file, "SetupRain",
                     0x28c);
        Unk_JobDesc desc;
        desc.field_00 = RainJob;
        desc.field_08 = (uint64_t)&pUnit->m_sim;
        desc.field_10[0] = 0;
        desc.field_10[1] = 0;
        desc.field_10[2] = 0;
        desc.field_10[3] = 0;
        desc.field_10[4] = 0;
        desc.field_38 = 0;
        sub_0c6ad30(&desc, 1, &m_counters[pUnit->m_id], "", 0, "", 5, 0x3f);
    } else {
        sub_0c1af10(&pUnit->m_sim);
    }
}

// @func 0x00c14440
void Unk_RainMgr::sub_0c14440()
{
}

// @func 0x00c14450
// Waits for the unit jobs (counters reach 0) and forgets their counters.
void Unk_RainMgr::sub_0c14450()
{
    if (!m_2550)
        return;
    for (int i = 0; i < 2; i++) {
        if (m_counters[i]) {
            sub_0c6b090(m_counters[i], 0, 0);
            m_counters[i] = NULL;
        }
    }
}

// @func 0x00c144b0
// True when either unit was set up this frame (caller render-mgr.cpp, p = g_1a94480).
bool sub_0c144b0(const uint8_t* p)
{
    const Unk_RainMgr* pMgr = (const Unk_RainMgr*)p;
    return pMgr->m_units[0].m_e88 || pMgr->m_units[1].m_e88;
}

// @func 0x00c144d0
// [N job-name record 'RainJob'] Runs the simulation of one unit.
void RainJob(uint64_t arg)
{
    sub_0c1af10((Unk_RainSim*)arg);
}

// @func 0x00c144e0
// Moves the intensity override to the previous-frame fields and clears the per-frame flags.
void Unk_RainMgr::sub_0c144e0()
{
    m_548d = m_548c;
    m_5488 = m_5484;
    m_548c = false;
    m_5484 = 0.0f;
    m_units[0].m_0c = false;
    m_units[1].m_0c = false;
}

// @func 0x00c14520
// set-rain-state: enables or disables unit `index` in the frame's rain state.
void Unk_RainMgr::sub_0c14520(bool on, int32_t index)
{
    Unk_RainState* pState = sub_0c140b0();
    pState->m_20[index] = on;
}

// @func 0x00c145a0
// Caller RunCameras.
void Unk_RainMgr::sub_0c145a0()
{
    m_views[0].m_170 = false;
    m_views[1].m_170 = false;
}

// @func 0x00c145b0
void Unk_RainMgr::sub_0c145b0()
{
}

// @func 0x00c145c0
// Adds the draw objects of the units that were set up to the draw list (pass 0x1a only), key
// 0x9000000000, after filling their constant buffer (sub_0c147d0) and material.
void Unk_RainMgr::sub_0c145c0(Unk_GfxContext* pCtx, void* a2, Unk_DrawItemTable* pList, void* a4, void* a5,
                              void* a6, void* a7, void* a8, uint32_t a9, int32_t pass, void* a11, void* a12)
{
    if (pass != 0x1a || !m_2504)
        return;
    for (int i = 0; i < 2; i++) {
        Unk_RainUnit& u = m_units[i];
        if (!u.m_0f)
            continue;
        u.m_0f = false;
        if (u.m_1210 == NULL)
            continue;
        u.sub_0c147d0(pCtx);
        u.m_1210->sub_0c14e30(m_5358[u.m_10]);

        // corelib/containers/page-table.h Allocate (inlined).
        uint64_t currPage = pList->m_count >> 10;
        RECON_ASSERT(currPage < 16, "currPage < kNumPages", ".\\corelib/containers/page-table.h", "Allocate",
                     0x2d);
        if (pList->m_pages[currPage] == NULL) {
            Unk_AllocContext ctx;
            ctx.field_00 = pList->m_allocCtx;
            pList->m_pages[currPage] = (Unk_DrawItem*)sub_0c812c0(0x4000, &ctx, 0x10);
            pList->m_pageCount[currPage] = 0;
        }
        pList->m_count++;
        Unk_DrawItem* pItem = &pList->m_pages[currPage][pList->m_pageCount[currPage]++];
        pItem->m_key = 0x9000000000ull;
        pItem->m_pDrawable = u.m_1210;
    }
}

// @func 0x00c14e30
void Unk_RainDrawable::sub_0c14e30(Unk_NgenMaterial* pMaterial)
{
    m_18 = pMaterial;
}

// @func 0x00c15180 sym=_GLOBAL__sub_I_rain_mgr.cpp
// Static initialiser: the derived sizes, the manager (destructor 0xc13140 through __cxa_atexit),
// then the 'RainJob' job-name record (bss 0x1a99980).
uint32_t g_153d4d0 = 3000;
uint32_t g_153d4d4 = 100;
uint32_t g_1a94440 = g_153d4d4 * 6;
uint32_t g_1a94444 = g_153d4d0 << 6;
Unk_RainMgr g_rainMgr __asm__("g_1a94480");
static Unk_JobNameRecord g_1a99980;
struct Unk_RainJobRegistrar   // INFERRED: registration object of the job-name macro
{
    Unk_RainJobRegistrar() { sub_0002570(&g_1a99980, "RainJob", RainJob); }
};
static Unk_RainJobRegistrar s_rainJobRegistrar;

// @func 0x00c13140 sym=_ZN11Unk_RainMgrD2Ev
// Destructor (implicit): the units' Unk_RainBuf members, last first.
