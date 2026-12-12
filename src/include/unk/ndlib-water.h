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
    uint8_t m_data[0x48];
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
    uint8_t         pad_000[0x80];
    uint32_t        m_080;             // +0x080 (unit +0x100) [V 0xc14316] unit type
    uint32_t        m_084;             // +0x084 (unit +0x104) [V 0xc1431e]
    uint8_t         pad_088[0x220 - 0x88];
    Unk_RainBufDesc m_220;             // +0x220 (unit +0x2a0) [V 0xc1433b]
    uint8_t         pad_238[0xb40 - 0x238];
    Unk_RainBuf     m_b40;             // +0xb40 (unit +0xbc0) [V 0xc13240]
    Unk_RainBuf     m_b88;             // +0xb88 (unit +0xc08) [V 0xc1324c, 0xc1aef3]
    uint8_t         pad_bd0[0x10];
    Unk_RainSlot    m_be0[12];         // +0xbe0 (unit +0xc60) [V 0xc13258]
};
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
    uint8_t            pad_cf0[0xe88 - 0xcf0];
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

#endif // UNK_NDLIB_WATER_H
