// Reconstruction of TU 309 (0x277220..0x27726a, 2 functions) by o55-weap-1.
// No source-path string.  The TU registers the job "VisionSphereCheck" [N job-name string at
// 0x277265]: its entry point clears the result buffer and runs VisionSphereCheck
// (ai/component/vision-shared.cpp, TU 221) with flag false.  Module: game (tu_modules.csv,
// neighbour interpolation, low).
//
// Names: the job name is image text; the entry point keeps its placeholder (the DB lists it as
// 'VisionSphereCheck [variant]').
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "unk/job.h"         // Unk_JobNameRecord, sub_0002570
#include "unk/ai-vision.h"   // VisionSphereCheck, Unk_VisionUnits, Unk_VisionResult

// Job parameter block (the job's uint64_t argument points to it).  [V 0x277227..0x27722a]
struct Unk_VisionJobParams
{
    const Unk_VisionUnits* m_pUnits;   // +0x00 [V]
    U64                    pad_08;
    Unk_VisionResult*      m_pOut;     // +0x10 [V]
};

// Job-name record of "VisionSphereCheck" (.bss 0x15885a0).
static Unk_JobNameRecord g_15885a0;

// @func 0x00277220
// Job entry: clear m_resultSize bytes of the output, then VisionSphereCheck(units, out, false).
void sub_0277220(uint64_t arg)
{
    const Unk_VisionJobParams* pParams = (const Unk_VisionJobParams*)arg;
    const Unk_VisionUnits* pUnits = pParams->m_pUnits;
    Unk_VisionResult* pOut = pParams->m_pOut;
    memset(pOut, 0, pUnits->m_resultSize);
    VisionSphereCheck(pUnits, pOut, false);
}

// @func 0x00277250 sym=_GLOBAL__sub_I_tu_0309.cpp
// Static initialiser: register the job entry point by name.
static void RegisterJob()
{
    sub_0002570(&g_15885a0, "VisionSphereCheck", sub_0277220);
}
static struct Unk_Init309 { Unk_Init309() { RegisterJob(); } } s_init309;
