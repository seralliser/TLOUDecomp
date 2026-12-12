// TU 1418 (0xc15200..0xc1699d, 6 functions; all here).  No source-path string: the TU holds the
// per-TU helper pair and rain-manager helpers called from ndlib/water/rain-mgr.cpp (TU 1417,
// Unk_RainMgr::SetupRain and sub_0c13bc0), which it directly follows; an ndlib water-area TU of
// unknown name.  Reconstruction by o55-ndanim-16.
//
// sub_0c15430 / sub_0c15fe0 (parameters of rain units 0 and 1, from the render settings, the camera
// and the per-view rain state) and sub_0c16590 (no caller: uploads a finished unit into the vertex
// streams of a mesh and draws it) by render-98.  Labels marked [N] come from the debug print in
// sub_0c15430.
#include <stddef.h>
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <x86intrin.h>

#include "unk/nd-tu-statics.h"
#include "unk/render.h"
#include "unk/ndlib-fx.h"   // rain types
#include "unk/ndphys.h"     // g_1a999a0
#include "unk/msg.h"        // sub_0c84640
#include "unk/script.h"     // LookupPointer
#include "unk/ndlib-water.h"

// @func 0x00c15200 sym=_ZL11sub_0c15200PcmPKcz
// @func 0x00c152c0 sym=_ZL11sub_0c152c0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c15200, sub_0c152c0)

// Block at +0x48 of the object sub_0abb190 returns: a count and that many vectors.  Role UNRESOLVED.
struct Unk_T1418VecList
{
    uint32_t  m_00;
    uint8_t   pad_04[0xc];
    Unk_Vec4f m_10[1];
};

// Value of the symbol 0x8d757763: an array of 0x630-byte records.  Role UNRESOLVED.
struct Unk_T1418Record
{
    float m_v[99][4];
};
struct Unk_T1418RecordTable
{
    uint32_t               m_00;   // record count
    uint8_t                pad_04[4];
    const Unk_T1418Record* m_08;
};

// The fields of Unk_NgenSubMesh (file-local to mesh.cpp, same offsets) used here.
struct Unk_T1418SubMesh
{
    int32_t           m_00;        // +0x000 index count
    int32_t           m_04;        // +0x004
    uint32_t          m_08;        // +0x008 vertex stream count (unsigned compares [V 0xc166c5])
    uint8_t           pad_0c[4];
    Unk_Buffer        m_10;        // +0x010 index buffer
    Unk_VertexStream* m_20;        // +0x020 vertex streams
    uint8_t           pad_28[0x2d8];
    Unk_Vec4f         m_300;       // +0x300 bounding box min
    Unk_Vec4f         m_310;       // +0x310 bounding box max
    uint8_t           pad_320[0x70];
};
static_assert(sizeof(Unk_T1418SubMesh) == 0x390, "Unk_T1418SubMesh");
static_assert(offsetof(Unk_T1418SubMesh, m_300) == 0x300, "Unk_T1418SubMesh");

static inline void T1418_Copy3(float* d, const float* s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static inline void T1418_CopyRows(Unk_Vec4f* d, const Unk_Vec4* s)
{
    for (uint32_t i = 0; i < 4; ++i)
        UnkR_Store(d[i], s[i].m);
}

// The steps 0xc15430 and 0xc15fe0 have in common.  INFERRED: the image holds them inlined in both.
static inline void T1418_SetVecList(Unk_RainParams* pParams, const Unk_RenderViewCtx* pView)
{
    const Unk_T1418VecList* pList = *(const Unk_T1418VecList* const*)(sub_0abb190(pView) + 0x48);
    const uint32_t count = pList->m_00;
    pParams->m_1e0 = count;
    for (uint32_t i = 0; i < count; ++i)   // no check against the space up to +0x430
        pParams->m_1f0[i] = pList->m_10[i];
}

static inline void T1418_SaveMatrix(Unk_RainViewState* pState, const Unk_RenderCamera* pCam)
{
    T1418_CopyRows(pState->m_0190, pCam->m_040.row);
}

static inline void T1418_SetMatrices(Unk_RainParams* pParams, const Unk_RenderCamera* pCam,
                                     Unk_RainViewState* pState)
{
    if (!pState->m_0170) {   // first set-up of this view: the previous frame is this one
        T1418_Copy3(pState->m_0174, pCam->m_230.m);
        pState->m_0180 = sub_0c19650(g_1a999a0);
        T1418_SaveMatrix(pState, pCam);
        pState->m_0170 = true;
    }
    T1418_Copy3(pParams->m_43c, pState->m_0174);
    pParams->m_010 = pState->m_0180;
    for (uint32_t i = 0; i < 4; ++i)
        pParams->m_120[i] = pState->m_0190[i];
    T1418_CopyRows(pParams->m_160, pCam->m_040.row);
    T1418_CopyRows(pParams->m_0a0, pCam->m_000.row);
    __m128 r0 = pCam->m_0c0.row[0].m;
    __m128 r1 = pCam->m_0c0.row[1].m;
    __m128 r2 = pCam->m_0c0.row[2].m;
    __m128 r3 = pCam->m_0c0.row[3].m;
    _MM_TRANSPOSE4_PS(r0, r1, r2, r3);
    UnkR_Store(pParams->m_0e0[0], r0);
    UnkR_Store(pParams->m_0e0[1], r1);
    UnkR_Store(pParams->m_0e0[2], r2);
    UnkR_Store(pParams->m_0e0[3], r3);
}

// Record `index` of the symbol 0x8d757763, clamped to the table (an empty table gives index -1).
static inline void T1418_SetRecord(Unk_RainParams* pParams, int32_t index)
{
    const Unk_T1418RecordTable* pTable = (const Unk_T1418RecordTable*)LookupPointer(0x8d757763);
    if (index < 0)
        index = 0;
    const int32_t i = (uint32_t)index < pTable->m_00 ? index : (int32_t)(pTable->m_00 - 1);
    const Unk_T1418Record* pRec = &pTable->m_08[i];
    for (uint32_t k = 0; k < 99; ++k) {
        const float* v = pRec->m_v[k];
        UnkR_Store(pParams->m_470[k], _mm_setr_ps(v[0], v[1], v[2], v[3]));
    }
}

// @func 0x00c153e0
// Selects material `index` for the unit, clamped to the material-name count (unsigned compare
// [V 0xc153f7]); without a name list the unit keeps its current index.  The material pointer is
// read again for the draw object's call (tail call).
void sub_0c153e0(Unk_RainMgr* pMgr, Unk_RainUnit* pUnit, uint32_t index)
{
    uint32_t cur = pUnit->m_10;
    if (cur == index)
        return;
    if (pMgr->m_2518 != NULL)
    {
        uint32_t count = (uint32_t)pMgr->m_2518->m_count;
        if (index < count)
        {
            cur = index;
            pUnit->m_10 = index;
        }
        else
        {
            cur = count - 1;
            pUnit->m_10 = count - 1;
        }
    }
    if (pMgr->m_5358[cur] != NULL)
    {
        pUnit->m_30 = pMgr->m_5358[cur];
        pUnit->m_1210->sub_0c14e30(pMgr->m_5358[cur]);
    }
}

// Four components of a matrix row for the debug print.
#define T1418_ROW(v) (double)(v).m[0], (double)(v).m[1], (double)(v).m[2], (double)(v).m[3]
#define T1418_PRINT(...)            \
    do {                            \
        MsgSetThreadChannel(2);     \
        sub_0c84640(__VA_ARGS__);   \
    } while (0)

// @func 0x00c15430
// Parameters of rain unit 0.  Caller SetupRain: pSettings = settings block +0xe60, pCam =
// *(frame +0xd8), pView = g_177f750 +0x18, pState = manager +0x2690 (the first view only).
// Printed on channel 2 while manager +0x255b is set.
// Original quirks (kept): the time step is 1/30 whenever the clock's step (+0x5ec) is positive; the
// clock override (+0x1e8) does not reach the saved previous time; 'numTextureSlots' and
// 'motionBlurActive' pass integers to a %5.3f format.
void sub_0c15430(Unk_RainMgr* pMgr, void* pSim80, const void* pvSettings, void* pFrameD8,
                 const Unk_RenderViewCtx* pView, Unk_RainView* pViews)
{
    Unk_RainParams* pParams = (Unk_RainParams*)pSim80;
    const Unk_RainSettings0* pSettings = (const Unk_RainSettings0*)pvSettings;
    const Unk_RenderCamera* pCam = (const Unk_RenderCamera*)pFrameD8;
    Unk_RainViewState* pState = (Unk_RainViewState*)pViews;
    T1418_SetVecList(pParams, pView);
    T1418_Copy3(pParams->m_430, pState->m_0100);
    T1418_Copy3(pParams->m_448, pState->m_010c);
    T1418_Copy3(pParams->m_454, pState->m_0118);

    pParams->m_01c = pSettings->m_44;
    pParams->m_020 = pSettings->m_48;
    pParams->m_024 = pSettings->m_28;
    if (pParams->m_024 == 0)
        pParams->m_024 = 1;
    pParams->m_46c = pSettings->m_34 ? pSettings->m_34 : 1;
    pParams->m_028 = pSettings->m_40;

    pParams->m_00c = sub_0c19650(g_1a999a0);
    const float step = *(const float*)(g_1a999a0 + 0x5ec);
    pParams->m_014 = 0.0f < step ? 0.033333335f : step;
    const float timeOverride = *(const float*)(g_1a999a0 + 0x1e8);
    if (timeOverride != 0.0f)
        pParams->m_00c = timeOverride;

    pParams->m_054 = pSettings->m_60;
    T1418_Copy3(pParams->m_03c, pState->m_15e0.m);
    T1418_Copy3(pParams->m_048, pState->m_15f0.m);
    pParams->m_008 = pSettings->m_10;
    pParams->m_018 = pSettings->m_70;
    pParams->m_030 = pSettings->m_50;
    pParams->m_034 = pSettings->m_4c;
    pParams->m_038 = pSettings->m_74;
    pParams->m_02c = (float)pSettings->m_78;
    pParams->m_058 = pSettings->m_64;
    pParams->m_05c = pSettings->m_68;
    pParams->m_088 = pSettings->m_6c;
    const float turbulence = pSettings->m_70 + 1e-06f;
    pParams->m_08c = pParams->m_00c * turbulence;
    pParams->m_090 = (pParams->m_00c - pParams->m_014) * turbulence;
    pParams->m_094 = pSettings->m_50 * pSettings->m_4c;
    pParams->m_060 = pSettings->m_80;
    pParams->m_064 = pSettings->m_90;
    pParams->m_068 = pSettings->m_8c;
    pParams->m_06c = pSettings->m_94;
    pParams->m_1c8 = pSettings->m_98;
    pParams->m_1cc = pSettings->m_9c;
    pParams->m_070 = pSettings->m_a0;
    pParams->m_074 = pSettings->m_ac;
    pParams->m_1d0 = pSettings->m_7c;

    T1418_SetMatrices(pParams, pCam, pState);

    if (((const uint8_t*)pMgr)[0x255b]) {
        T1418_PRINT("Time:             %5.3f\n", (double)pParams->m_00c);
        T1418_PRINT("Time prev:        %5.3f\n", (double)pParams->m_010);
        T1418_PRINT("Delta time:       %5.3f\n", (double)pParams->m_014);
        T1418_PRINT(" Pos: %5.3f %5.3f %5.3f\n", (double)pParams->m_430[0], (double)pParams->m_430[1],
                    (double)pParams->m_430[2]);
        T1418_PRINT("PPos: %5.3f %5.3f %5.3f\n", (double)pParams->m_43c[0], (double)pParams->m_43c[1],
                    (double)pParams->m_43c[2]);
        T1418_PRINT(" Dir: %5.3f %5.3f %5.3f\n", (double)pParams->m_448[0], (double)pParams->m_448[1],
                    (double)pParams->m_448[2]);
        T1418_PRINT("mtx wv: %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_160[0]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_160[1]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_160[2]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_160[3]));
        T1418_PRINT("mtx vw: %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_0a0[0]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_0a0[1]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_0a0[2]));
        T1418_PRINT("        %-4.3f %-4.3f %-4.3f %-4.3f \n", T1418_ROW(pParams->m_0a0[3]));
        T1418_PRINT("Width:            %5.3f\n", (double)pSettings->m_44);
        T1418_PRINT("Height:           %5.3f\n", (double)pSettings->m_48);
        T1418_PRINT("Num cells:        %d\n", pSettings->m_28);
        T1418_PRINT("Num quads:        %d\n", pSettings->m_34);
        T1418_PRINT("Min dist:         %5.3f\n", (double)pSettings->m_40);
        T1418_PRINT("Speed:            %5.3f\n", (double)pSettings->m_60);
        T1418_PRINT("Dir               %5.3f %5.3f %5.3f\n", (double)pState->m_15e0.m[0],
                    (double)pState->m_15e0.m[1], (double)pState->m_15e0.m[2]);
        T1418_PRINT("Type:             %d\n", pSettings->m_10);
        T1418_PRINT("Turbulence:       %5.3f\n", (double)pSettings->m_70);
        T1418_PRINT("Spacing:          %5.3f\n", (double)pSettings->m_50);
        T1418_PRINT("Cell size:        %5.3f\n", (double)pSettings->m_4c);
        T1418_PRINT("Scale             %5.3f\n", (double)pSettings->m_74);
        T1418_PRINT("numTextureSlots   %5.3f\n", pSettings->m_78);   // ORIGINAL BUG: integer for %f
        T1418_PRINT("directionPeriod   %5.3f\n", (double)pSettings->m_64);
        T1418_PRINT("directionScale    %5.3f\n", (double)pSettings->m_68);
        T1418_PRINT("inCurveScale      %5.3f\n", (double)pSettings->m_6c);
        T1418_PRINT("motionBlurActive  %5.3f\n", pSettings->m_80);   // ORIGINAL BUG: integer for %f
        T1418_PRINT("motionBlurCell    %5.3f\n", (double)pSettings->m_90);
        T1418_PRINT("motionBlurDistance%5.3f\n", (double)pSettings->m_8c);
        T1418_PRINT("motionBlurCurve   %5.3f\n", (double)pSettings->m_94);
        T1418_PRINT("motionBlurIn      %5.3f\n", (double)pSettings->m_98);
        T1418_PRINT("motionBlurOut     %5.3f\n", (double)pSettings->m_9c);
    }

    T1418_Copy3(pState->m_0174, pState->m_0100);
    pState->m_0180 = sub_0c19650(g_1a999a0);
    T1418_SaveMatrix(pState, pCam);
    T1418_SetRecord(pParams, pSettings->m_18);
}

// @func 0x00c15fe0
// Parameters of rain unit 1 (caller SetupRain: pSettings = settings block +0xf20, the other
// arguments as for 0xc15430).  Differences from unit 0: the velocity is the settings' own normalised
// direction times the speed (its change is 0), there is no clock override and no debug print, the
// previous position comes from the camera, and the cell count is limited to 20.
// pMgr is never read.
void sub_0c15fe0(Unk_RainMgr* pMgr, void* pSim80, const void* pvSettings, void* pFrameD8,
                 const Unk_RenderViewCtx* pView, Unk_RainView* pViews)
{
    Unk_RainParams* pParams = (Unk_RainParams*)pSim80;
    const Unk_RainSettings1* pSettings = (const Unk_RainSettings1*)pvSettings;
    const Unk_RenderCamera* pCam = (const Unk_RenderCamera*)pFrameD8;
    Unk_RainViewState* pState = (Unk_RainViewState*)pViews;
    (void)pMgr;
    T1418_SetVecList(pParams, pView);
    T1418_Copy3(pParams->m_430, pState->m_0100);
    T1418_Copy3(pParams->m_448, pState->m_010c);
    T1418_Copy3(pParams->m_454, pState->m_0118);

    pParams->m_01c = pSettings->m_24;
    pParams->m_020 = pSettings->m_28;
    pParams->m_024 = pSettings->m_18;
    if (pParams->m_024 == 0)
        pParams->m_024 = 1;
    pParams->m_46c = pSettings->m_1c ? pSettings->m_1c : 1;
    pParams->m_028 = pSettings->m_20;

    pParams->m_00c = sub_0c19650(g_1a999a0);
    const float step = *(const float*)(g_1a999a0 + 0x5ec);
    pParams->m_014 = 0.0f < step ? 0.033333335f : step;

    const float speed = pSettings->m_40;
    pParams->m_054 = speed;
    const float* d = pSettings->m_34;
    const float len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    const float inv = 1.0842021724855044e-19f >= len ? 1.0f : 1.0f / len;
    pParams->m_03c[0] = speed * (d[0] * inv);
    pParams->m_03c[1] = speed * (d[1] * inv);
    pParams->m_03c[2] = speed * (d[2] * inv);
    pParams->m_048[0] = 0.0f;
    pParams->m_048[1] = 0.0f;
    pParams->m_048[2] = 0.0f;
    pParams->m_008 = pSettings->m_0c;
    pParams->m_018 = pSettings->m_50;
    pParams->m_030 = pSettings->m_30;
    pParams->m_034 = pSettings->m_2c;
    pParams->m_038 = pSettings->m_54;
    pParams->m_02c = (float)pSettings->m_58;
    pParams->m_058 = pSettings->m_44;
    pParams->m_05c = pSettings->m_48;
    pParams->m_088 = pSettings->m_4c;
    const float turbulence = pSettings->m_50 + 0.001f;
    pParams->m_08c = pParams->m_00c * turbulence;
    pParams->m_090 = (pParams->m_00c - pParams->m_014) * turbulence;
    pParams->m_094 = pSettings->m_30 * pSettings->m_2c;
    pParams->m_060 = pSettings->m_60;
    pParams->m_064 = pSettings->m_68;
    pParams->m_068 = pSettings->m_64;
    pParams->m_06c = pSettings->m_6c;
    pParams->m_1c8 = pSettings->m_70;
    pParams->m_1cc = pSettings->m_74;
    pParams->m_070 = pSettings->m_78;
    pParams->m_074 = pSettings->m_7c;
    pParams->m_1d0 = pSettings->m_5c;

    T1418_SetMatrices(pParams, pCam, pState);

    T1418_Copy3(pState->m_0174, pCam->m_230.m);
    pState->m_0180 = sub_0c19650(g_1a999a0);
    T1418_SaveMatrix(pState, pCam);
    if (pParams->m_024 > 20)
        pParams->m_024 = 20;
    T1418_SetRecord(pParams, pSettings->m_14);
}

// @func 0x00c16590
// Draws the finished rain units as sub-meshes of a mesh in pass 3, while manager +0x2504 is set.
// Same parameter list as sub_0c145c0 (TU 1417), the pass-0x1a draw of the same units.
// UNRESOLVED: no caller and no pointer to it found; the parameter types past pCtx come from the
// sub_0b79a20 call they are forwarded to.  pCtx2 and a8 are never read.
//   The first mesh seen has all its sub-mesh counts cleared and is the only one drawn, also when
// the second unit names another mesh (kept).  Per unit: the counts are clamped to g_153d4d4 quads,
// the bounding box is set to +-100000, the quad index buffer is filled once, and the 8-byte vertices
// go to stream 0, their bytes 6 and 7 again to stream 1.
void sub_0c16590(uint8_t* pRainMgr, Unk_GfxContext* pCtx, Unk_GfxContext* pCtx2, Unk_DrawItemTable* pItems,
                 Unk_MeshInstJobTable* pJobs, void* a5, void* a6, void* a7, void* a8, uint32_t view,
                 uint32_t pass, void* a11, Unk_NgenDrawState* pState)
{
    (void)pCtx2;
    (void)a8;
    if (pass != 3 || !pRainMgr[0x2504])
        return;

    Unk_NgenMesh* pDrawMesh = NULL;
    bool          filled    = false;
    for (int64_t u = 0; u < 2; ++u) {
        Unk_FxRainUnit* pUnit = (Unk_FxRainUnit*)pRainMgr + u;
        if (!pUnit->m_000f)
            continue;
        Unk_NgenMesh* pMesh = pUnit->m_0040;
        if (!pMesh)
            continue;
        if (!pDrawMesh) {
            pDrawMesh = pMesh;
            Unk_T1418SubMesh* pSubs = (Unk_T1418SubMesh*)pMesh->m_158;
            for (int32_t i = 0; i < pMesh->m_150; ++i) {
                pSubs[i].m_00 = 0;
                pSubs[i].m_04 = 0;
            }
        }
        Unk_T1418SubMesh* pSub = (Unk_T1418SubMesh*)pMesh->m_158 + pUnit->m_0018;
        if (!pSub)
            continue;

        const int64_t maxQuads = g_153d4d4;
        if (pUnit->m_0d28 > (uint32_t)maxQuads * 4)
            pUnit->m_0d28 = (uint32_t)maxQuads * 4;
        if (pUnit->m_0d20 > (uint32_t)g_153d4d4)
            pUnit->m_0d20 = (uint32_t)g_153d4d4;
        pSub->m_00 = (int32_t)(pUnit->m_0d20 * 6);
        pSub->m_04 = (int32_t)pUnit->m_0d28;

        if (pSub->m_08 >= 3 && pSub->m_20) {   // the image tests >= 2 and >= 3 (one per stream)
            Unk_VertexStream* pStreams = pSub->m_20;
            Unk_Vec4f box[2] = {{{-100000.0f, -100000.0f, -100000.0f, -100000.0f}},
                                {{100000.0f, 100000.0f, 100000.0f, 100000.0f}}};
            pSub->m_300 = box[0];
            pSub->m_310 = box[1];
            sub_0b779f0(pMesh, box);

            if (!pUnit->m_0020) {
                Unk_Buffer     indexBuffer = pSub->m_10;
                const uint32_t size        = (uint32_t)(maxQuads * 12);
                uint16_t*      pIdx        = (uint16_t*)sub_0b436b0((void**)&indexBuffer, size, NULL);
                const int32_t  quads       = g_153d4d4;
                for (int32_t q = 0; q < quads; ++q) {
                    const uint32_t v = (uint32_t)q * 4;
                    pIdx[q * 6 + 0] = (uint16_t)v;
                    pIdx[q * 6 + 1] = (uint16_t)(v | 1);
                    pIdx[q * 6 + 2] = (uint16_t)(v | 2);
                    pIdx[q * 6 + 3] = (uint16_t)v;
                    pIdx[q * 6 + 4] = (uint16_t)(v | 2);
                    pIdx[q * 6 + 5] = (uint16_t)(v | 3);
                }
                sub_0b437d0((void**)&indexBuffer, pCtx, pIdx, size);
                pUnit->m_0020 = true;
            }

            sub_0aa82a0(0);   // result unused

            void** ppStream0 = (void**)&pStreams[0].m_vtxBuf;
            void** ppStream1 = (void**)&pStreams[1].m_vtxBuf;
            const uint8_t* pSrc  = pUnit->m_0bf0 ? pUnit->m_0bd0 : pUnit->m_0bc8;
            const uint32_t size0 = pUnit->m_0d28 * 8;
            void*          pDst0 = sub_0b436b0(ppStream0, size0, NULL);
            memcpy(pDst0, pSrc, (uint64_t)pUnit->m_0d28 * 8);
            sub_0b437d0(ppStream0, pCtx, pDst0, size0);

            pSrc = pUnit->m_0bf0 ? pUnit->m_0bd0 : pUnit->m_0bc8;
            const uint32_t size1 = (pUnit->m_0d20 * 8 + 15) & ~15u;
            uint8_t*       pDst1 = (uint8_t*)sub_0b436b0(ppStream1, size1, NULL);
            for (uint32_t v = 0; v < pUnit->m_0d28; ++v) {
                pDst1[v * 2 + 0] = pSrc[(uint64_t)v * 8 + 6];
                pDst1[v * 2 + 1] = pSrc[(uint64_t)v * 8 + 7];
            }
            sub_0b437d0(ppStream1, pCtx, pDst1, size1);
            filled = true;
        }
        pUnit->m_000f = false;
    }

    if (pDrawMesh && filled) {
        sub_0b79a20(pDrawMesh, pItems, pJobs, a5, a6, a7, (int32_t)view, 3, a11, pState);
        sub_0b781e0(pDrawMesh);
    }
}
