// Provisional declarations for shared/src/ndlib/water/ (rain-mgr.cpp TU 1417 and the
// neighbouring rain TUs 1412, 1418, 1424, 1425 that it calls).
// NOT an original header.  Owner: o55-ndanim-13.
// Evidence tags: [V] offset/role read from the machine code (address given), [N] name from image
// text, [I] inferred.
#ifndef UNK_NDLIB_WATER_H
#define UNK_NDLIB_WATER_H

#include <stddef.h>
#include <stdint.h>

struct Unk_JobHandle;          // unk/startup.h (job counter)
struct Unk_NgenMaterial;       // unk/render.h
struct Unk_MaterialTable;      // unk/ndlib-util.h
struct Unk_RenderViewCtx;      // unk/render.h
struct Unk_GfxContext;         // unk/render.h
struct Unk_GfxDevice;          // unk/render.h
struct Unk_DrawItemTable;      // unk/render.h

// ---- rain-mgr.cpp (TU 1417) -------------------------------------------------------------------

// Tunables in .data next to the TU's other data [V 0xc151a7: 3000 and 100]; the static initialiser
// derives g_1a94444 = g_153d4d0 * 64 and g_1a94440 = g_153d4d4 * 6 from them [V 0xc15186].
extern uint32_t g_153d4d0;     // 3000 [V] (sub_0c1aed0 argument, structured-buffer element count)
extern uint32_t g_153d4d4;     // 100 [V]
extern uint32_t g_1a94440;     // g_153d4d4 * 6 [V 0xc151a5]
extern uint32_t g_1a94444;     // g_153d4d0 * 64 [V 0xc151ba] byte size of a unit's buffer

// Rain material name list reached through LookupPointer(m_2510) [V 0xc13b7f].
struct Unk_RainMaterialName
{
    const char* m_name;        // +0x00 [V 0xc138eb] prefix-compared with material names
    uint32_t    m_sid;         // +0x08 [V 0xc13c27] material-table id
    uint8_t     pad_0c[4];
};
struct Unk_RainMaterialNames
{
    int32_t               m_count;     // +0x00 [V 0xc138c4 signed, 0xc13bff unsigned]
    uint8_t               pad_04[4];
    Unk_RainMaterialName* m_entries;   // +0x08 [V]
};

// Argument of Init / sub_0c13810 [V 0xc13778].
struct Unk_RainMgrArgs
{
    uint32_t                     m_sid;     // +0x00 -> m_2510
    uint8_t                      pad_04[4];
    const Unk_RainMaterialNames* m_names;   // +0x08 -> m_2518
};

// The level-like owner of the rain materials (m_2540 / m_2548).  INFERRED: a Level (it has the
// material table at +0x178 that unk/ndlib-util.h describes); only the touched members.
struct Unk_RainLevelSub
{
    uint8_t            pad_00[0xd0];
    Unk_MaterialTable* m_d0;           // +0xd0 [V 0xc1386e] material list searched by name
};
struct Unk_RainLevel
{
    uint8_t            pad_000[0x178];
    Unk_MaterialTable* m_178;          // +0x178 [V 0xc13c57] material table (sub_0afe0f0)
    uint8_t            pad_180[0x30];
    Unk_RainLevelSub*  m_1b0;          // +0x1b0 [V 0xc1385e]
};

// Per-frame rain state hanging off the frame parameters at +0x188, created on first use
// (0x30 bytes, context 0x45, alignment 16) [V 0xc140b0].
struct Unk_RainState
{
    float   m_00;                      // +0x00 [V] 50.0
    uint8_t pad_04[0xc];
    float   m_10[4];                   // +0x10 [V] {0, -1, 0, 0}
    bool    m_20[2];                   // +0x20 [V 0xc14588] per unit enable (set-rain-state)
    uint8_t pad_22[0xe];
};
Unk_RainState* sub_0c140b0(void);      // 0xc140b0

// TU 1425: 0x48-byte member with an out-of-line constructor and destructor [V 0xc1b1d0, 0xc1b1a0].
struct Unk_RainBuf
{
    Unk_RainBuf();                     // 0xc1b1d0
    ~Unk_RainBuf();                    // 0xc1b1a0
    // Fields and the other members below: TU 1425 (src/unsorted/tu_1425.cpp, o55-ndanim-15).
    void sub_0c1b150(void* pBuf, uint32_t size, uint32_t align);   // 0xc1b150 [V 0xc1aefc]
    void sub_0c1b1b0(uint32_t a);                // 0xc1b1b0 empty [V 0xc1af66 esi = 1]
    void sub_0c1b1c0(uint32_t index, uint32_t value, uint32_t a3);  // 0xc1b1c0 [V 0xc1af45]
    void sub_0c1b1f0();                          // 0xc1b1f0 (no caller in the image)

    bool     m_00;                     // +0x00 [V 0xc1b15c] 1 after sub_0c1b150, 0 in ctor/dtor
    uint8_t  pad_01[7];
    void*    m_08;                     // +0x08 [V 0xc1b182] buffer (given or allocated)
    uint64_t m_10;                     // +0x10 [V 0xc1b186] [I type]
    uint32_t m_18[4];                  // +0x18 [V 0xc1b1c2 indexed] [I count: ctor clear ends at +0x28]
    uint32_t m_28;                     // +0x28 [V 0xc1b1fe]
    uint32_t m_2c;                     // +0x2c [V 0xc1b1f6]
    uint32_t m_30;                     // +0x30 [V 0xc1b15f]
    uint32_t m_34;                     // +0x34 [V 0xc1b166] byte size
    uint8_t  pad_38[0xc];
    uint16_t m_44;                     // +0x44 [V 0xc1b18e] [I type: one 16-bit store]
    uint8_t  pad_46[2];
};

// Slot zeroed by the constructor (12 per unit) [V 0xc13258..0xc13388].
struct Unk_RainSlot
{
    Unk_RainSlot() : m_00(false), m_04(0), m_08(0) {}
    bool     m_00;
    uint8_t  pad_01[3];
    uint32_t m_04;
    uint32_t m_08;
};

// Buffer description copied from the unit (+0x11f0) to the simulation (+0x2a0) [V 0xc1432d].
struct Unk_RainBufDesc
{
    void*    m_00;                     // +0x00 [V 0xc131fa] new U8[m_10] (context 5)
    uint64_t m_08;
    uint32_t m_10;                     // +0x10 [V] byte size (g_1a94444)
    uint32_t m_14;                     // +0x14 [V] 0
};

// Draw object of a unit, 0x48 bytes, vtable 0x14f2c00 with one slot (0xc14e40) [V 0xc135fb].
class Unk_RainDrawable
{
public:
    Unk_RainDrawable() : m_20(NULL), m_28(NULL), m_30(NULL), m_38(NULL), m_40(NULL) {}
    virtual void sub_0c14e40(Unk_GfxContext* pCtx, int32_t pass, int32_t a3, void* a4, void* a5);   // +0x00
    void sub_0c14e30(Unk_NgenMaterial* pMaterial);   // 0xc14e30

    uint32_t          m_08;            // +0x08 [V 0xc14dd3]
    uint32_t          m_0c;            // +0x0c [V 0xc14de7]
    uint32_t          m_10;            // +0x10 [V 0xc14ddd]
    uint8_t           pad_14[4];
    Unk_NgenMaterial* m_18;            // +0x18 [V 0xc14632]
    void*             m_20;            // +0x20 [V 0xc13648] constant buffer, 0x8d0 bytes
    void*             m_28;            // +0x28 [V 0xc13683] structured buffer, 0x40 x g_153d4d0
    void*             m_30;            // +0x30 [V 0xc147f9]
    void*             m_38;            // +0x38 [V 0xc14d37]
    void*             m_40;            // +0x40 [V 0xc13726] index buffer (1200 u16)
};

// Simulation object at unit +0x80 (TU 1424; sub_0c1aed0 / sub_0c1af10).  Its end is UNRESOLVED:
// it holds the two Unk_RainBuf members (sub_0c1aed0 reaches +0xb88) and, INFERRED, the slots.
struct Unk_RainSim
{
    uint8_t         pad_000[0x18];
    uint32_t        m_018;             // +0x018 [V 0xc1ba20] count written by sub_0c1b3f0 (TU 1426, o55-ndanim-16)
    uint8_t         pad_01c[0x80 - 0x1c];
    uint32_t        m_080;             // +0x080 (unit +0x100) [V 0xc14316] unit type
    uint32_t        m_084;             // +0x084 (unit +0x104) [V 0xc1431e]
    uint8_t         pad_088[0x220 - 0x88];
    Unk_RainBufDesc m_220;             // +0x220 (unit +0x2a0) [V 0xc1433b]
    uint8_t         pad_238[0xb30 - 0x238];
    uint32_t        m_b30;             // +0xb30 [V 0xc1aed2] (o55-ndanim-15, TU 1424)
    uint32_t        m_b34;             // +0xb34 [V 0xc1aee6] byte size of m_b88's buffer
    uint32_t        m_b38;             // +0xb38 [V 0xc1aed8]
    uint32_t        m_b3c;             // +0xb3c [V 0xc1aeec]
    Unk_RainBuf     m_b40;             // +0xb40 (unit +0xbc0) [V 0xc13240]
    Unk_RainBuf     m_b88;             // +0xb88 (unit +0xc08) [V 0xc1324c, 0xc1aef3]
    uint8_t         pad_bd0[0x10];
    Unk_RainSlot    m_be0[12];         // +0xbe0 (unit +0xc60) [V 0xc13258]
    uint8_t         pad_c70[0xc94 - 0xc70];
    uint32_t        m_c94[7];          // +0xc94 [V 0xc1af25] cleared together [I type/count]
};  // size >= 0xcb0 [V]; end still UNRESOLVED (o55-ndanim-15)
// TU 1426 (not reconstructed), called by sub_0c1af10 [V 0xc1af4d, 0xc1af55].  Roles UNRESOLVED.
void sub_0c1b3f0(Unk_RainSim* pSim);   // 0xc1b3f0
void sub_0c1ba60(Unk_RainSim* pSim);   // 0xc1ba60 empty
void sub_0c1ba40(Unk_RainSim* pSim, uint32_t value);   // 0xc1ba40 (TU 1426) stores m_018; no caller [I this type]
void sub_0c1ba50();                    // 0xc1ba50 (TU 1426) empty; no caller, arguments UNRESOLVED
void sub_0c1aed0(Unk_RainSim* pSim, uint32_t a1, uint32_t a2, uint32_t size, void* pBuf, uint32_t a5,
                 uint64_t a6);         // 0xc1aed0 (TU 1424) [V 0xc13205]
void sub_0c1af10(Unk_RainSim* pSim);   // 0xc1af10 (TU 1424) the rain job body [V 0xc144d0]

// One rain unit, 0x1280 bytes; two of them at the start of the manager [V stride 0xc13a6c].
struct Unk_RainUnit
{
    void sub_0c13190();                              // 0xc13190 reset
    void sub_0c135d0(Unk_GfxDevice* pDevice);        // 0xc135d0 creates the draw object
    void sub_0c147d0(Unk_GfxContext* pCtx);          // 0xc147d0 (not reconstructed)

    uint32_t           m_id;           // +0x00 [N 'm_counters[rainUnit.m_id]'] index in the manager
    uint32_t           m_04;           // +0x04 [V 0xc13b14] string id given to AddUnit
    uint8_t            pad_08[4];
    bool               m_0c;           // +0x0c [V]
    bool               m_0d;           // +0x0d [V] set up this frame
    bool               m_0e;           // +0x0e [V]
    bool               m_0f;           // +0x0f [V 0xc14361] needs a draw-list entry
    uint32_t           m_10;           // +0x10 [V] index in the rain material names
    bool               m_14;           // +0x14 [V]
    uint8_t            pad_15[3];
    uint32_t           m_18;           // +0x18 [V 0xc13d02]
    uint8_t            pad_1c[4];
    bool               m_20;           // +0x20 [V]
    uint8_t            pad_21[7];
    Unk_RainLevel*     m_28;           // +0x28 [V 0xc13b29]
    Unk_NgenMaterial*  m_30;           // +0x30 [V 0xc15414]
    const void*        m_38;           // +0x38 [V 0xc13c89] material-table entry
    void*              m_40;           // +0x40 [V 0xc13ce9]
    void*              m_48;           // +0x48 [V 0xc13cf6]
    uint8_t            pad_50[0x30];
    Unk_RainSim        m_sim;          // +0x80
    uint8_t            pad_d30[0xe88 - 0xd30];
    bool               m_e88;          // +0xe88 [V 0xc1407b]
    uint8_t            pad_e89[0x11f0 - 0xe89];
    Unk_RainBufDesc    m_11f0;         // +0x11f0 [V 0xc131fa]
    bool               m_1208;         // +0x1208 [V 0xc1372b] draw object created
    uint8_t            pad_1209[7];
    Unk_RainDrawable*  m_1210;         // +0x1210 [V 0xc1363a]
    uint8_t            pad_1218[0x1280 - 0x1218];
};

// Per-screen view block, 0x1660 bytes, two at manager +0x2690 [V 0xc13faa].
struct Unk_RainView
{
    Unk_RainView() : m_170(false), m_15d0(false), m_15d1(false), m_15d2(false), m_1628(false), m_1650(0)
    {
        m_1630[0] = m_1630[1] = m_1630[2] = m_1630[3] = 0;
    }
    uint8_t                  pad_000[0x100];
    float                    m_100[3];   // +0x100 [V 0xc13ff8] camera row 3 (position)
    float                    m_10c[3];   // +0x10c [V] -camera row 2
    float                    m_118[3];   // +0x118 [V] -camera row 0
    uint8_t                  pad_124[0x170 - 0x124];
    bool                     m_170;      // +0x170 [V 0xc145a0]
    uint8_t                  pad_171[0x1560 - 0x171];
    const Unk_RenderViewCtx* m_1560;     // +0x1560 [V 0xc13fc8]
    uint8_t                  pad_1568[0x15d0 - 0x1568];
    bool                     m_15d0;     // +0x15d0 [V ctor]
    bool                     m_15d1;     // +0x15d1 [V ctor]
    bool                     m_15d2;     // +0x15d2 [V ctor]
    uint8_t                  pad_15d3[0x1628 - 0x15d3];
    bool                     m_1628;     // +0x1628 [V ctor]
    uint8_t                  pad_1629[7];
    uint64_t                 m_1630[4];  // +0x1630 [V ctor]
    uint32_t                 m_1650;     // +0x1650 [V ctor]
    uint8_t                  pad_1654[0xc];
};

// The rain manager, one instance (.bss 0x1a94480; other TUs declare it as uint8_t g_1a94480[]).
// Size at least 0x54a4 [V]; INFERRED 0x54a8.
class Unk_RainMgr
{
public:
    Unk_RainMgr();                                       // 0xc13230
    void Init(const Unk_RainMgrArgs* pArgs);             // 0xc13750 [N assert function 'Init']
    void sub_0c13810(const Unk_RainMgrArgs* pArgs);      // 0xc13810
    bool sub_0c13830();                                  // 0xc13830
    void sub_0c13a40(uint32_t sid);                      // 0xc13a40
    void sub_0c13b70();                                  // 0xc13b70
    void sub_0c13ba0(Unk_RainLevel* pLevel, bool second);// 0xc13ba0
    void sub_0c13bc0(uint32_t index);                    // 0xc13bc0
    void sub_0c13d20();                                  // 0xc13d20
    bool sub_0c13d70(Unk_RainUnit* pUnit);               // 0xc13d70
    void sub_0c13db0();                                  // 0xc13db0
    void sub_0c13e00(Unk_RainLevel* pLevel);             // 0xc13e00
    void sub_0c13e10();                                  // 0xc13e10
    void sub_0c13e20();                                  // 0xc13e20
    void sub_0c14120();                                  // 0xc14120
    void SetupRain(Unk_RainUnit* pUnit);                 // 0xc14220 [N assert function]
    void sub_0c14440();                                  // 0xc14440
    void sub_0c14450();                                  // 0xc14450
    void sub_0c144e0();                                  // 0xc144e0
    void sub_0c14520(bool on, int32_t index);            // 0xc14520
    void sub_0c145a0();                                  // 0xc145a0
    void sub_0c145b0();                                  // 0xc145b0
    void sub_0c145c0(Unk_GfxContext* pCtx, void* a2, Unk_DrawItemTable* pList, void* a4, void* a5,
                     void* a6, void* a7, void* a8, uint32_t a9, int32_t pass, void* a11,
                     void* a12);                         // 0xc145c0

    Unk_RainUnit           m_units[2];       // +0x0000 [V]
    uint32_t               m_numUnits;       // +0x2500 [V 0xc13b55]
    bool                   m_2504;           // +0x2504 [V ctor 1] enabled
    uint8_t                pad_2505[3];
    uint32_t               m_2508;           // +0x2508 [V]
    uint8_t                pad_250c[4];
    uint32_t               m_2510;           // +0x2510 [V] string id of the material names
    uint8_t                pad_2514[4];
    const Unk_RainMaterialNames* m_2518;     // +0x2518 [V 0xc13b84]
    bool                   m_2520;           // +0x2520 [V 0xc13db0]
    uint8_t                pad_2521[0x1f];
    Unk_RainLevel*         m_2540;           // +0x2540 [V 0xc13e00]
    Unk_RainLevel*         m_2548;           // +0x2548 [V 0xc13ba4]
    bool                   m_2550;           // +0x2550 [V ctor 1] run the units as jobs
    uint8_t                pad_2551[0x2690 - 0x2551];
    Unk_RainView           m_views[2];       // +0x2690 [V]
    uint32_t               m_5350;           // +0x5350 [V 0xc139ea] materials found
    uint8_t                pad_5354[4];
    Unk_NgenMaterial*      m_5358[20];       // +0x5358 [V 0xc13948] by material-name index [I count]
    Unk_MaterialTable*     m_53f8;           // +0x53f8 [V 0xc13877]
    uint32_t               m_5400;           // +0x5400 [V]
    uint8_t                pad_5404[4];
    void*                  m_5408[2];        // +0x5408 [V 0xc13d7b]
    void*                  m_5418[2];        // +0x5418 [V]
    uint32_t               m_5428[2];        // +0x5428 [V]
    bool                   m_5430;           // +0x5430 [V 0xc14375]
    uint8_t                pad_5431[7];
    Unk_JobHandle*         m_counters[2];    // +0x5438 [N 'm_counters[rainUnit.m_id] == NULL']
    bool                   m_5448;           // +0x5448 [V]
    uint8_t                pad_5449[0x5484 - 0x5449];
    float                  m_5484;           // +0x5484 [V 0x840b19] intensity override
    float                  m_5488;           // +0x5488 [V] previous frame's m_5484
    bool                   m_548c;           // +0x548c [V] override set
    bool                   m_548d;           // +0x548d [V] previous frame's m_548c
    uint8_t                pad_548e[2];
    volatile int64_t       m_5490;           // +0x5490 [V ctor xchg]
    uint8_t                pad_5498[8];
    uint32_t               m_54a0;           // +0x54a0 [V ctor]
    uint8_t                pad_54a4[4];
};

void RainJob(uint64_t arg);                  // 0xc144d0 [N job-name record 'RainJob']

// Callees in the other rain TUs (not reconstructed).  Roles [I].
void sub_0c0ef80(Unk_RainMgr* pMgr, const Unk_RenderViewCtx* pView, Unk_RainView* pRainView);   // TU 1412
void sub_0c153e0(Unk_RainMgr* pMgr, Unk_RainUnit* pUnit, uint32_t index);                          // TU 1418
void sub_0c15430(Unk_RainMgr* pMgr, void* pSim80, const void* pSettings, void* pFrameD8,
                 const Unk_RenderViewCtx* pView, Unk_RainView* pViews);                              // TU 1418 type 0
void sub_0c15fe0(Unk_RainMgr* pMgr, void* pSim80, const void* pSettings, void* pFrameD8,
                 const Unk_RenderViewCtx* pView, Unk_RainView* pViews);                              // TU 1418 type 1

// ---- water-mgr.cpp (TU 1420), appended by o55-ndanim-14 -------------------------------------
#include <x86intrin.h>          // __m128
#include "unk/mat33.h"          // Unk_Vec3 (12-byte vector), unk/simd-vec.h Unk_Vec4 (TU 1422, o55-ndanim-16)
struct Unk_FloatBlock15;        // unk/render.h (TU 1458)
// The water manager, one instance (.bss 0x1a999a0, constructor 0xc17510 run by the static
// initialiser 0xc19680).  Other TUs declare the symbol as `uint8_t g_1a999a0[]` (unk/ndphys.h)
// and read it by raw offsets; g_waterMgr is the same symbol with this layout.  Only the offsets
// that water-mgr.cpp touches are declared.  Size at least 0x3d30 + the script observer (0x30) [V].

// 16 bytes copied as one unit between a mesh record and a body [V 0xc1866e].  INFERRED float x4.
struct Unk_WaterF4
{
    float m_v[4];
};

// Mesh record of a water .pack (0x110 bytes, array at Unk_WaterPack::m_meshes) [V 0xc18577].
struct Unk_WaterMeshDesc
{
    uint8_t  pad_000[0xc];
    uint32_t m_0c;             // +0x0c [V 0xc18651] -> body +0x30
    uint32_t m_10;             // +0x10 [V] -> body +0x1c
    uint32_t m_type;           // +0x14 [N "Water type is 'None'" when 0] -> body +0x24
    uint8_t  m_18;             // +0x18 [V] -> body +0x190
    uint8_t  pad_019[3];
    uint32_t m_1c;             // +0x1c [V] != 0 -> body +0x38
    Unk_WaterF4 m_20;          // +0x20 [V 0xc1866e] 16 bytes -> body +0x180
    float    m_30[3];          // +0x30 [V 0xc1a0aa: [0], [2]] x/z lower bound of the point test [I array]
    float    m_3c[3];          // +0x3c [V 0xc1a0b8: [0], [2]] x/z upper bound [I array]
    uint8_t  pad_048[0xe8 - 0x48];
    uint32_t m_e8;             // +0xe8 [V 0xc183fe] element count of the body's two buffers
    uint8_t  pad_0ec[0x110 - 0xec];
};

// Header of a water .pack ('Water level version %d') [V 0xc18507].
struct Unk_WaterPack
{
    uint32_t           m_version;  // +0x00 [N 'Wrong version of water .pack'] 5 when checked
    uint32_t           m_count;    // +0x04 [V] number of meshes
    Unk_WaterMeshDesc* m_meshes;   // +0x08 [V]
};

// The level argument of sub_0c184d0 (caller LoginResItem); only its name is read.  INFERRED type.
struct Unk_WaterLevelRes
{
    uint8_t pad_00[0x34];
    char    m_name[1];             // +0x34 [V 0xc18551] printed with %s
};

// Header written at the start of each of a body's two buffers [V 0xc183a0].
struct Unk_WaterBodyBuf
{
    uint32_t m_00;
    uint32_t m_04;                 // +0x04 [V] 0x80
    uint8_t  pad_08[0xc];
    uint32_t m_14;                 // +0x14 [V] Unk_WaterMeshDesc::m_e8
};

// Intrusive list links at the start of a water body, also the manager's two sentinels [V 0xc177ff].
struct Unk_WaterListLink
{
    Unk_WaterListLink* m_next;     // +0x00
    Unk_WaterListLink* m_prev;     // +0x08
};

// One water body (0x350 bytes, TU 1419, no path): constructor sub_0c16b80 [V 0xc185f6].
struct Unk_WaterBody : Unk_WaterListLink
{
    Unk_WaterBody();               // 0xc16b80 (TU 1419)
    void sub_0c16c20();            // 0xc16c20 (TU 1419) called after a body is taken [I init]
    void sub_0c183e0();            // 0xc183e0 (TU 1420) allocates the two buffers
    void sub_0c18480();            // 0xc18480 (TU 1420) frees the two buffers

    uint8_t                  pad_010[0xc];
    uint32_t                 m_1c;     // +0x1c [V] mesh +0x10
    uint32_t                 m_20;     // +0x20 [V 0xc19da0] second id searched by TU 1422
    uint32_t                 m_type;   // +0x24 [V] mesh type; 4 has buffers [V 0xc18329]
    uint32_t                 m_28;     // +0x28 [V] 2: holds the level memory [V 0xc18181]
    bool                     m_2c;     // +0x2c [V]
    uint8_t                  pad_02d;
    bool                     m_2e;     // +0x2e [V]
    uint8_t                  pad_02f;
    uint32_t                 m_30;     // +0x30 [V] mesh +0x0c
    uint32_t                 m_34;     // +0x34 [V]
    bool                     m_38;     // +0x38 [V]
    uint8_t                  pad_039[7];
    const Unk_WaterLevelRes* m_40;     // +0x40 [V 0xc17790] level that added the body
    const Unk_WaterPack*     m_48;     // +0x48 [V 0xc17ac0] pack that added the body
    Unk_WaterMeshDesc*       m_50;     // +0x50 [V] (AllocateLevelMemory clears its m_e8)
    uint8_t                  pad_058[0xf0 - 0x58];
    Unk_Vec3                 m_f0;     // +0xf0 [V 0xc1a108] offset (TU 1422; get/set-water-offset)
    uint8_t                  pad_0fc[0x130 - 0xfc];
    bool                     m_130[5]; // +0x130 [V 0xc1a49d indexed by mode] [I count: modes 1..4 seen]
    uint8_t                  pad_135[3];
    uint32_t                 m_138;    // +0x138 [V 0xc19f42]
    uint8_t                  pad_13c[0x158 - 0x13c];
    uint32_t                 m_158;    // +0x158 [V 0xc19f3c] mode 1 id
    uint32_t                 m_15c;    // +0x15c [V 0xc1a42c] mode 2 id
    uint32_t                 m_160;    // +0x160 [V 0xc1a4c5] mode 3 id
    uint32_t                 m_164;    // +0x164 [V 0xc1a4bd] mode 4 id
    uint8_t                  pad_168[0x180 - 0x168];
    Unk_WaterF4              m_180;    // +0x180 [V] mesh +0x20
    uint8_t                  m_190;    // +0x190 [V] mesh +0x18
    uint8_t                  pad_191[0x1c0 - 0x191];
    uint64_t                 m_1c0[2]; // +0x1c0 [V 0xc186a6]
    uint64_t                 m_1d0;    // +0x1d0 [V]
    uint8_t                  pad_1d8[0x1fc - 0x1d8];
    uint32_t                 m_1fc;    // +0x1fc [V] 0x80
    uint8_t                  pad_200[0x10];
    Unk_WaterBodyBuf*        m_210;    // +0x210 [V] buffer 0
    Unk_WaterBodyBuf*        m_218;    // +0x218 [V] buffer 1
    Unk_WaterBodyBuf*        m_220;    // +0x220 [V] current buffer (by Unk_WaterMgr::m_bufferIndex)
    uint8_t                  pad_228[0x350 - 0x228];
};

// Two arrays of 40 of these (0x30 bytes) at manager +0x3ba8 / +0x3bb0 [V 0xc177b0, 0xc17f10].
struct Unk_WaterBodySlot
{
    Unk_WaterBody* m_body;         // +0x00 [V] cleared when the body goes away
    uint8_t        m_08_0 : 1;     // +0x08 bit 0 [V 0xc177c7] cleared with m_body
    uint8_t        m_08_1 : 7;
    uint8_t        pad_09[0x27];
};

// Elements of the level-memory arrays [V 0xc18280, 0xc18300].
struct Unk_WaterCell32 { __m128 m_00; uint8_t pad_10[0x10]; };   // 0x1000 per array
struct Unk_WaterCell16 { __m128 m_00; };                         // 0x400 per array

// Seven entries of 0x40 bytes at +0x36f0 cleared together [V 0xc19244].
struct Unk_WaterMgrEntry40
{
    bool    m_00;                  // +0x00 [V]
    uint8_t pad_01[0xf];
    __m128  m_10;                  // +0x10 [V 0xc1a6a6] (TU 1422, set-water-waves-velocity)
    uint64_t m_20[4];              // +0x20 [V] zeroed with one 32-byte store
};

// 32-byte entry of the four at manager +0x3630 (TU 1422) [V 0xc1a720, 0xc1a72d].
struct Unk_WaterMgrPair
{
    __m128 m_00;                   // +0x00 [V]
    __m128 m_10;                   // +0x10 [V]
};

// Per-screen block, 0x1740 bytes, two of them [V stride: 0xc19220, 0xc18d16].  Its start is
// UNRESOLVED: between +0x640 and +0x698 (the second block ends at or before m_3518); INFERRED +0x698.
struct Unk_WaterMgrView
{
    uint8_t pad_0000[0x1f8];
    bool    m_1f8;                 // +0x1f8 (manager +0x890 / +0x1fd0) [V 0xc19220]
    uint8_t pad_01f9[0x16b0 - 0x1f9];
    bool    m_16b0;                // +0x16b0 (manager +0x1d48 / +0x3488) [V 0xc18d10] cleared per screen
    uint8_t pad_16b1[0x1740 - 0x16b1];
};

// Argument of sub_0c17ff0 / sub_0c17ba0 [V 0xc17ff0].
struct Unk_WaterMgrArgs
{
    uint32_t    m_sid;             // +0x00 -> m_628 (string id looked up by sub_0c18790)
    uint8_t     pad_04[4];
    const void* m_block;           // +0x08 -> m_630, a 0x1da8-byte block copied to g_1aa07a8
};

class Unk_WaterMgr
{
public:
    ~Unk_WaterMgr();                                                    // 0xc17720
    void sub_0c17750(const Unk_WaterLevelRes* pLevel);                  // 0xc17750 remove the level's bodies
    void sub_0c17860(Unk_WaterBody* pBody, bool force);                 // 0xc17860 release level memory
    void sub_0c17a80(const Unk_WaterPack* pPack);                       // 0xc17a80 remove the pack's bodies
    void sub_0c17ba0(const Unk_WaterMgrArgs* pArgs);                    // 0xc17ba0 init
    void sub_0c17ff0(const Unk_WaterMgrArgs* pArgs);                    // 0xc17ff0
    void sub_0c18020(uint32_t index);                                   // 0xc18020 select buffer set
    void sub_0c180c0();                                                 // 0xc180c0 shutdown
    void AllocateLevelMemory(Unk_WaterBody* pBody);                     // 0xc18170 [N assert function]
    void sub_0c184d0(const Unk_WaterPack* pPack, const Unk_WaterLevelRes* pLevel);   // 0xc184d0 add a pack
    void sub_0c18770(void* p, bool second);                             // 0xc18770
    void sub_0c18cf0();                                                 // 0xc18cf0
    void sub_0c18d70();                                                 // 0xc18d70 empty
    void sub_0c18d80();                                                 // 0xc18d80 empty
    void sub_0c18d90();                                                 // 0xc18d90 empty
    void sub_0c18da0();                                                 // 0xc18da0 per-frame update
    void sub_0c19220();                                                 // 0xc19220
    void sub_0c19230(float t);                                          // 0xc19230 set relative time
    void sub_0c192b0();                                                 // 0xc192b0 empty
    void sub_0c192c0();                                                 // 0xc192c0 flip buffer set
    void sub_0c19670(bool on);                                          // 0xc19670

    bool                 m_000;          // +0x000 [V 0xc18d4b] (set by sub_0c1a4e0)
    uint8_t              pad_001[0xf];
    __m128               m_010;          // +0x010 [V 0xc1a53b] (TU 1422 sub_0c1a4e0)
    __m128               m_020;          // +0x020 [V] (cos, 0, -sin, 0) of the angle
    __m128               m_030;          // +0x030 [V] (sin, 0, cos, 0)
    __m128               m_040;          // +0x040 [V 0xc1a565]
    uint8_t              pad_050[0x101 - 0x50];
    bool                 m_101;          // +0x101 [V 0xc17f40] initialised
    uint8_t              pad_102[6];
    Unk_WaterListLink    m_used;         // +0x108 [V] bodies in use
    Unk_WaterBody*       m_storage;      // +0x118 [V] 20 preallocated bodies
    uint32_t             m_capacity;     // +0x120 [V] 20
    uint8_t              pad_124[4];
    Unk_WaterListLink    m_free;         // +0x128 [V] free bodies
    uint32_t             m_count;        // +0x138 [V] bodies in use
    uint8_t              pad_13c[6];
    bool                 m_142;          // +0x142 [V]
    uint8_t              pad_143;
    uint32_t             m_144;          // +0x144 [V] sub_0c1a3e0 argument
    uint32_t             m_148;          // +0x148 [V] sub_0c1a3e0 argument
    uint8_t              pad_14c[0x249 - 0x14c];
    bool                 m_249;          // +0x249 [V 0xc187c4]
    uint8_t              pad_24a[0x278 - 0x24a];
    bool                 m_278;          // +0x278 [V 0xc1850e] check the .pack version
    uint8_t              pad_279[0x28c - 0x279];
    uint32_t             m_28c;          // +0x28c [V 0xc17db7]
    uint32_t             m_290;          // +0x290 [V]
    uint32_t             m_294;          // +0x294 [V]
    uint32_t             m_298;          // +0x298 [V]
    uint32_t             m_29c;          // +0x29c [V]
    uint32_t             m_2a0;          // +0x2a0 [V]
    uint32_t             m_2a4;          // +0x2a4 [V]
    uint8_t              pad_2a8[0x5e8 - 0x2a8];
    float                m_5e8;          // +0x5e8 [V] water time (seconds; fmodf by 30000 in sub_0c19650)
    float                m_5ec;          // +0x5ec [V] 1/30 or 1/60
    float                m_5f0;          // +0x5f0 [V] relative time offset
    float                m_5f4;          // +0x5f4 [V]
    uint8_t              pad_5f8[8];
    void*                m_600;          // +0x600 [V 0xc1877c]
    void*                m_608;          // +0x608 [V]
    uint8_t              pad_610[0x10];
    uint32_t             m_levelMemoryCount; // +0x620 [N assert 'm_levelMemoryCount == 0']
    uint8_t              pad_624[4];
    uint32_t             m_628;          // +0x628 [V]
    uint8_t              pad_62c[4];
    const void*          m_630;          // +0x630 [V] block copied to g_1aa07a8
    uint32_t             m_bufferIndex;  // +0x638 [V] 0/1 selects m_3ba8/m_3bb0 and body m_210/m_218 [I name]
    uint32_t             m_63c;          // +0x63c [V 0xc18dbc] read through g_waterMgr
    uint8_t              pad_640[0x698 - 0x640];
    Unk_WaterMgrView     m_views[2];     // +0x698 [V stride] INFERRED start
    uint8_t              m_3518[0x30];   // +0x3518 [V 0xc17eb8] sub_0c126f0 object
    uint8_t              m_3548[0x30];   // +0x3548 [V] sub_0c126f0 object [I size]
    uint8_t              pad_3578[0x3590 - 0x3578];
    float                m_3590[6];      // +0x3590 [V 0xc1a5c0] wave amplitudes by mode 1..5 (+0x35a4 only by 99/100) [I array]
    uint8_t              pad_35a8[0x35d0 - 0x35a8];
    bool                 m_35d0;         // +0x35d0 [V]
    bool                 m_35d1;         // +0x35d1 [V]
    uint8_t              pad_35d2[6];
    uint8_t*             m_35d8;         // +0x35d8 [V] 0x3200 bytes of level memory
    uint8_t              pad_35e0[8];
    Unk_WaterCell32*     m_35e8;         // +0x35e8 [V] level memory
    Unk_WaterCell32*     m_35f0;         // +0x35f0 [V] level memory
    uint8_t              pad_35f8[8];
    bool                 m_3600;         // +0x3600 [V] level memory allocated
    bool                 m_3601;         // +0x3601 [V 0xc19670]
    uint8_t              pad_3602[2];
    uint32_t             m_3604;         // +0x3604 [V] 0x20
    uint32_t             m_3608;         // +0x3608 [V] 0x4000
    uint8_t              pad_360c[4];
    __m128               m_3610;         // +0x3610 [V]
    __m128               m_3620;         // +0x3620 [V]
    Unk_WaterMgrPair     m_3630[4];      // +0x3630 [V 0xc1a6ff, 0xc1a720] [I count: up to +0x36b0]
    Unk_WaterCell16*     m_36b0;         // +0x36b0 [V] level memory
    uint8_t              pad_36b8[0x36e0 - 0x36b8];
    Unk_WaterCell16*     m_36e0;         // +0x36e0 [V] level memory
    int32_t              m_36e8;         // +0x36e8 [V 0xc1a736 signed max] entries of m_3630 in use
    uint8_t              pad_36ec[4];
    Unk_WaterMgrEntry40  m_36f0[7];      // +0x36f0 [V 0xc19244]
    uint8_t              pad_38b0[0x38c0 - 0x38b0];
    const Unk_WaterLevelRes* m_38c0;     // +0x38c0 [V] level being added (sub_0c184d0)
    uint8_t              pad_38c8[4];
    bool                 m_38cc;         // +0x38cc [V 0xc1a930] flow direction set (TU 1422)
    uint8_t              pad_38cd[3];
    Unk_Vec3             m_38d0;         // +0x38d0 [V 0xc1a937] flow direction
    uint8_t              pad_38dc[4];
    // +0x38e0: 16-bit flag word, one bit per clipmap parameter (TU 1422 sub_0c1a790 / sub_0c1a910).
    uint16_t             m_38e0_0  : 1;  // [V 0xc1a7b5] -> m_38e4
    uint16_t             m_38e0_1  : 1;  // [V 0xc1a7d7] -> m_38e8
    uint16_t             m_38e0_2  : 1;  // [V 0xc1a7fa] -> m_38ec
    uint16_t             m_38e0_3  : 1;  // [V 0xc1a81b] -> m_38ed
    uint16_t             m_38e0_4  : 1;  // [V 0xc1a864] -> m_390c
    uint16_t             m_38e0_5  : 1;  // [V 0xc1a889] -> m_3910
    uint16_t             m_38e0_6  : 1;  // not touched [I]
    uint16_t             m_38e0_7  : 1;  // [V 0xc1a83f] -> m_38f0
    uint16_t             m_38e0_8  : 1;  // [V 0xc1a8e3] -> m_3900
    uint16_t             m_38e0_9  : 1;  // [V 0xc1a8ae] -> m_38f4
    uint16_t             m_38e0_10 : 1;  // not touched [I]
    uint16_t             m_38e0_11 : 1;  // [V 0xc1a910] -> m_3914
    uint16_t             m_38e0_12 : 4;  // not touched [I]
    uint8_t              pad_38e2[2];
    float                m_38e4;         // +0x38e4 [V]
    float                m_38e8;         // +0x38e8 [V]
    bool                 m_38ec;         // +0x38ec [V]
    bool                 m_38ed;         // +0x38ed [V]
    uint8_t              pad_38ee[2];
    float                m_38f0;         // +0x38f0 [V]
    float                m_38f4[3];      // +0x38f4 [V]
    float                m_3900[3];      // +0x3900 [V]
    float                m_390c;         // +0x390c [V]
    float                m_3910;         // +0x3910 [V]
    float                m_3914[3];      // +0x3914 [V] clipmap direction distances
    uint8_t              pad_3920[0x3939 - 0x3920];
    bool                 m_3939;         // +0x3939 [V 0xc17dca]
    uint8_t              pad_393a[0x3b90 - 0x393a];
    float                m_3b90[6];      // +0x3b90 [V 0xc1a580] [I array]
    Unk_WaterBodySlot*   m_3ba8;         // +0x3ba8 [V] 40 slots, buffer set 0
    Unk_WaterBodySlot*   m_3bb0;         // +0x3bb0 [V] 40 slots, buffer set 1
    Unk_WaterBodySlot*   m_3bb8;         // +0x3bb8 [V] current set
    uint8_t              pad_3bc0;
    bool                 m_3bc1;         // +0x3bc1 [V 0xc18de5]
    uint8_t              pad_3bc2[6];
    bool                 m_3bc8;         // +0x3bc8 [V] cleared with +0x3bc9..+0x3bcb (one dword store)
    bool                 m_3bc9;         // +0x3bc9 [V]
    bool                 m_3bca;         // +0x3bca [I]
    bool                 m_3bcb;         // +0x3bcb [I]
    uint8_t              pad_3bcc[0x3bd8 - 0x3bcc];
    bool                 m_3bd8;         // +0x3bd8 [V 0xc18dee]
    uint8_t              pad_3bd9[0x3d30 - 0x3bd9];
    uint8_t              m_3d30[0x30];   // +0x3d30 [V 0xc176ab] the material observer (tu_1461.cpp) [I size]
};
extern Unk_WaterMgr g_waterMgr __asm__("g_1a999a0");

void sub_0c19370(Unk_FloatBlock15* p);   // 0xc19370 (TU 1420): default water-surface sample [I]

// Callees in the neighbouring water TUs (not reconstructed).  The query-system TU 1416 functions
// take the manager as void*, like the declarations in unk/ndphys.h.  Roles [I].
void sub_0c126f0(void* p);                         // TU 1416, on manager +0x3518 / +0x3548
void sub_0c12710(void* pWaterMgr);                 // TU 1416, AllocateLevelMemory
void sub_0c12840(void* pWaterMgr);                 // TU 1416, level memory released
void sub_0c12e40(void* pWaterMgr, uint32_t index); // TU 1416, with m_bufferIndex
void sub_0c12e60(void* pWaterMgr, uint32_t a);     // TU 1416, with m_63c
void sub_0c10af0(void* pWaterMgr, bool a);         // TU 1414 [V 0xc18df7 esi = 0]
void sub_0c1a3e0(void* pMgr, uint32_t unit, uint32_t material);   // TU 1422 (same prototype as nd-script-funcs.cpp)

// ---- TU 1414 / TU 1416 (src/unsorted/tu_1414.cpp, tu_1416.cpp), appended by o55-ndanim-15 ------
// TU 1414: empty or constant functions; 0xc10ac0 forwards to Unk_WaterMgr::sub_0c192c0 (caller
// RenderFrameJob passes &g_1a999a0 [V 0xe9d8]).
void    sub_0c10ac0(void* pWaterMgr);   // 0xc10ac0

// TU 1416: the surface query buffers of the water manager.  Every caller passes &g_1a999a0, so
// these are manager members defined in a second file; the TU 1416 view of the manager is the overlay
// Unk_WaterQueryMgr (only the offsets TU 1416 touches).  The query entry points that other TUs
// call are declared in unk/ndphys.h (sub_0c129d0, sub_0c12d30, sub_0c12e00).  Roles [I].
struct Unk_Float3;              // unk/game-object.h (12-byte point)

// Result record of a point query, 0x24 bytes (1800 per buffer: 0xfd20 bytes) [V 0xc12a90].
struct Unk_WaterQueryResA
{
    float    m_00;              // +0x00 [V 0xc12b00] point x
    float    m_04;              // +0x04 [V 0xc12b05] point z
    uint8_t  pad_08[4];
    uint16_t m_0c;              // +0x0c [V 0xc12b0b] the mask argument
    uint16_t m_0e;              // +0x0e [V]
    float    m_10;              // +0x10 [V 0xc12b18] 0.0
    float    m_14;              // +0x14 [V] 1.0
    uint32_t m_18;              // +0x18 [V 0xc12b1d] [I type]
    uint32_t m_1c;              // +0x1c [V 0xc12b32] [I type]
    uint32_t m_20;              // +0x20 [V] [I type]
};
// Result record of the second query kind, 0x20 bytes (800 per buffer: 0x6400 bytes) [V 0xc12c48].
struct Unk_WaterQueryResB
{
    float    m_00;              // +0x00 [V 0xc12cb0] point x
    float    m_04;              // +0x04 [V] point y
    float    m_08;              // +0x08 [V] point z
    uint32_t m_0c;              // +0x0c [V 0xc12ce1] the sixth argument
    uint32_t m_10[3];           // +0x10 [V 0xc12cd0] copied as integers [I type]
    uint8_t  pad_1c[4];
};
// One buffer set, 0x30 bytes, two at manager +0x3518 [V 0xc12e40].
struct Unk_WaterQuerySet
{
    bool                m_00;   // +0x00 [V 0xc12a4c] restart: the next query begins at 0
    uint8_t             pad_01[3];
    int32_t             m_04;   // +0x04 [V 0xc12a62 signed] used ResA records
    uint32_t            m_08;   // +0x08 [V 0xc12d45] frame of the results, compared with handle[1]
    uint8_t             pad_0c[4];
    int32_t             m_10;   // +0x10 [V 0xc12c0f signed] used ResB records
    uint8_t             pad_14[4];
    Unk_WaterQueryResA* m_18;   // +0x18 [V 0xc12746]
    Unk_WaterQueryResB* m_20;   // +0x20 [V 0xc127ba]
    bool                m_28;   // +0x28 [V 0xc129f8] blocks new queries
    uint8_t             pad_29[7];
};
// TU 1416 view of Unk_WaterMgr (g_1a999a0): file-shared overlay, offsets as in the image.
struct Unk_WaterQueryMgr
{
    uint8_t            pad_0000[0x171];
    bool               m_171;          // +0x171 [V 0xc12d39]
    uint8_t            pad_0172[0x34e0 - 0x172];
    bool               m_34e0;         // +0x34e0 [V 0xc12823] buffers allocated
    uint8_t            pad_34e1[3];
    uint32_t           m_34e4;         // +0x34e4 [V 0xc12b48] frame stored in a new handle
    bool               m_34e8;         // +0x34e8 [V 0xc129e8]
    uint8_t            pad_34e9[0x3518 - 0x34e9];
    Unk_WaterQuerySet  m_sets[2];      // +0x3518 [V] (Unk_WaterMgr::m_3518 / m_3548)
    Unk_WaterQuerySet* m_3578;         // +0x3578 [V 0xc12e54] current set
};
bool    sub_0c129b0(void* pWaterMgr);   // 0xc129b0 (no caller in the image)
bool    sub_0c12b80(void* pWaterMgr, int32_t count, const Unk_Float3* pPositions, const uint32_t* pValues,
                    int32_t* pHandle, uint32_t a5);   // 0xc12b80 (no caller in the image)
bool    sub_0c12d90(void* pWaterMgr, const int32_t* pHandle, void** ppResults);   // 0xc12d90 (no caller)
void    sub_0c12df0(void* a0, void* a1, bool* pA, bool* pB, bool* pC);           // 0xc12df0 (no caller)
bool    sub_0c12ec0(void* pWaterMgr);   // 0xc12ec0 (no caller in the image)
bool    sub_0c12f00(void* pWaterMgr);   // 0xc12f00 (no caller in the image)

// ---- TU 1422 (src/unsorted/tu_1422.cpp), appended by o55-ndanim-16 -----------------------------
// Water-manager members reached from the water script natives (gamelib nd-script-funcs.cpp) and
// render code; every caller passes &g_1a999a0, so the manager is taken as void* like TU 1416.
// Roles [I]; sub_0c1a3e0 is declared above (water-mgr.cpp section).
Unk_WaterBody* sub_0c19d40(void* pWaterMgr, int32_t id);      // first body with m_1c == id
Unk_WaterBody* sub_0c19d80(void* pWaterMgr, int32_t id);      // first body with m_20 == id (no caller)
bool     sub_0c19dc0(void* pWaterMgr, uint32_t idA, uint32_t idB, Unk_WaterBody** ppA,
                     Unk_WaterBody** ppB);                     // (no caller)
bool     sub_0c19e10(void* pWaterMgr, uint32_t id30, uint32_t* pId);   // (no caller)
void     sub_0c19e40(void* pWaterMgr, const Unk_WaterLevelRes* pLevel, bool on);   // (no caller)
void     sub_0c19eb0(void* pWaterMgr, uint32_t id, bool on);           // set-water-state
void     sub_0c19f10(void* pWaterMgr, uint32_t unit, uint32_t paramId); // (no caller)
void     sub_0c19fa0(void* pWaterMgr, uint32_t unit, uint32_t paramId); // set-parameter-id-for-water-unit
bool     sub_0c1a030(void* pWaterMgr, int32_t id);                      // get-water-state
Unk_WaterBody* sub_0c1a080(void* pWaterMgr, const float* pPos);         // (no caller)
void     sub_0c1a0e0(void* pWaterMgr, int32_t id, const Unk_Vec3* pOffset);
void     sub_0c1a120(void* pWaterMgr, Unk_WaterBody* pBody, const Unk_Vec3* pOffset);   // (no caller)
Unk_Vec3 sub_0c1a140(void* pWaterMgr, int32_t id);                      // get-water-offset
Unk_Vec3 sub_0c1a190(void* pWaterMgr, const Unk_WaterBody* pBody);      // (no caller)
void     sub_0c1a1b0(void* pWaterMgr, int32_t id20, const Unk_Vec3* pOffset);   // (no caller)
Unk_Vec3 sub_0c1a1f0(void* pWaterMgr, int32_t id20);                    // (no caller)
bool     sub_0c1a3d0(void* pWaterMgr, float y);                         // always false
void     sub_0c1a450(void* pWaterMgr, uint32_t a, uint32_t b, uint32_t mode);   // override-settings-for-water-unit
void     sub_0c1a4d0(void* pWaterMgr);                                  // empty (no caller)
void     sub_0c1a4e0(void* pWaterMgr, uint32_t index, float angle, const Unk_Vec4& a, const Unk_Vec4& b);
void     sub_0c1a580(void* pWaterMgr, float f0, float f1, float f2, float f3, float f4, float f5);   // (no caller)
void     sub_0c1a5c0(void* pWaterMgr, int32_t mode, float f);           // set-water-waves-amplitude
float    sub_0c1a640(void* pWaterMgr, int32_t mode);                    // (no caller)
void     sub_0c1a690(void* pWaterMgr, uint32_t mode, bool on, const Unk_Vec4* pVel);   // set-water-waves-velocity
Unk_Vec4 sub_0c1a6b0(void* pWaterMgr, uint32_t mode);
void     sub_0c1a6d0(void* pWaterMgr, int32_t pair, int32_t cell, Unk_WaterCell16** ppCell,
                     Unk_WaterMgrPair** ppPair, void* a5);
void     sub_0c1a710(void* pWaterMgr, int32_t pair, Unk_Vec4 a, Unk_Vec4 b);
void     sub_0c1a750(void* pWaterMgr);                                  // reset-water-animated-grid
void     sub_0c1a790(void* pWaterMgr, int32_t mode, bool on, float f0, float f1, float f2);   // set-water-clipmap-parameters
void     sub_0c1a910(void* pWaterMgr, float f0, float f1, float f2);    // set-water-clipmap-direction-distances
void     sub_0c1a930(void* pWaterMgr, Unk_Vec3 dir);                    // set-water-flow-direction

#endif // UNK_NDLIB_WATER_H
