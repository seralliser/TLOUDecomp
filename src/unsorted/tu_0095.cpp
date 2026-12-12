// Reconstruction of TU 95 (0x8c140..0x8c335, 8 functions) by o55-weap-1.
// No source-path string of its own (the only file string is the inlined potential-targets.h
// Get assert).  Class name from the type record "TargetablePoint" (parent "NdGameObject")
// registered by 0x8c2c0 and the curated names of the factory and destructors.  Module: game/ai.
//
// TargetablePoint (vtable 0x147d5c0, 0x3c0 bytes, no members of its own touched here): a game
// object that, on init, takes the threat faction (sub_0062a40) through slot +0x3b8 and
// registers with the AI potential targets; on kill it unregisters.  Slot +0x80 returns 0.
// 0x8c2b0 is NdGameObject::vf_260 (returns 0), a header-inline virtual emitted in this TU and
// shared by fifteen vtables.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/process.h"       // StringToStringId, sub_0beb8e0, sub_0bebaa0, __cxa_atexit
#include "unk/ndlib-util.h"    // Unk_TypeRecord
#include "unk/game-object.h"   // NdGameObject
#include "unk/game-faction.h"  // sub_0062a40
#include "unk/ailib.h"         // g_161f5c0, Unk_PotentialTargets

#define POTENTIAL_TARGETS_H "../../shared/src\\ailib/util/potential-targets.h"

void* operator new(size_t size);
void  operator delete(void* p) noexcept;
inline void* operator new(size_t, void* p) noexcept { return p; }

class TargetablePoint : public NdGameObject
{
public:
    TargetablePoint() {}
    virtual ~TargetablePoint();
    virtual I32 vf_60(Unk_ProcessSpawnInfo* pInfo);
    virtual U32 vf_80();
    virtual void vf_158();

    static void* TypeFactory(void* pParams, void* pMem);
};   // 0x3c0 [V 0x8c14e]

// potential-targets.h Get (assert line 0x17), inlined.
static inline Unk_PotentialTargets* Unk_PotentialTargetsGet()
{
    RECON_ASSERT(g_161f5c0, "s_pAiPotentialTargets", POTENTIAL_TARGETS_H, "Get", 0x17);
    return g_161f5c0;
}

// @func 0x0008c140 sym=_ZN15TargetablePoint11TypeFactoryEPvS0_
void* TargetablePoint::TypeFactory(void*, void* pMem)
{
    if (pMem == NULL)
        pMem = operator new(0x3c0);
    new (pMem) TargetablePoint();
    return pMem;
}

// @func 0x0008c180 sym=_ZN15TargetablePointD2Ev
TargetablePoint::~TargetablePoint()
{
}

// @func 0x0008c190 sym=_ZN15TargetablePointD0Ev
// (deleting destructor)

// @func 0x0008c1b0 sym=_ZN15TargetablePoint5vf_60EP20Unk_ProcessSpawnInfo
// Init: the base init; on success (<= 0) set the threat faction and register as a target.
I32 TargetablePoint::vf_60(Unk_ProcessSpawnInfo* pInfo)
{
    I32 result = NdGameObject::vf_60(pInfo);
    if (result > 0)
        return result;
    vf_3b8(sub_0062a40());
    Unk_PotentialTargetsGet()->sub_06e0a90(this);
    return 0;
}

// @func 0x0008c230 sym=_ZN15TargetablePoint5vf_80Ev
U32 TargetablePoint::vf_80()
{
    return 0;
}

// @func 0x0008c240 sym=_ZN15TargetablePoint6vf_158Ev
// OnKillProcess: unregister, then the NdGameObject handler.
void TargetablePoint::vf_158()
{
    Unk_PotentialTargetsGet()->sub_06e0c20(this);
    NdGameObject::vf_158();
}

// @func 0x0008c2b0 sym=_ZN12NdGameObject6vf_260Ev
U32 NdGameObject::vf_260()
{
    return 0;
}

extern Unk_TypeRecord g_156f688;   // TargetablePoint type record

static void RegisterTypes()
{
    StringId32 id = StringToStringId("TargetablePoint", true);
    sub_0beb8e0(&g_156f688, (void*)"TargetablePoint", id, (Unk_TypeCreateFn)TargetablePoint::TypeFactory, 0x10000,
                StringToStringId("NdGameObject", true));
    __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_156f688, g_1520448);
}

// @func 0x0008c2c0 sym=_GLOBAL__sub_I_tu_0095.cpp
// Static initialiser: the TargetablePoint type record (field60 0x10000 as passed by the image).
static struct Unk_Init95 { Unk_Init95() { RegisterTypes(); } } s_init95;
