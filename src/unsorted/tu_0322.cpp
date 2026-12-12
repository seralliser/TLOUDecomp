// Reconstruction of TU 322 (0x27d940..0x27da25, 4 functions) by o55-weap-1.
// No source-path string.  Module: game/anim (tu_modules.csv, neighbour interpolation, medium).
//
// Two package login/logout handler objects (vtables 0x149b670: slots 0x27d940, 0x27d9c0;
// 0x149b690: slot 0x27d9d0):
//   * on a skeleton logout, kill every game object still using that skeleton ('Killing
//     Process(%s) due to the skeleton being logged out!' [N]), then drop its havok data;
//   * on an actor package login, rebuild the retarget entries of every item of type
//     0xbe7079a4 in it.
// The handler classes have no registration string; slot names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/process.h"            // g_1769bb0, sub_0a7a750, sub_0a7f5b0, Process
#include "unk/game-object.h"        // sub_07dbfd0
#include "unk/gamelib-script.h"     // sub_07dea90
#include "unk/ndphys.h"             // Unk_AnimSkelInfo, sub_08f91c0
#include "unk/ndlib-io.h"           // Unk_Package, Unk_ResItem
#include "unk/anim-layer.h"         // BuildRetargetEntries, sub_09cecc0

class Unk_149b670
{
public:
    virtual void vf_00(Unk_AnimSkelInfo* pSkel);
    virtual void vf_08(Unk_AnimSkelInfo* pSkel, void* a2);
};

class Unk_149b690
{
public:
    virtual void vf_00(Unk_Package* pPackage);
};

// @func 0x0027d960
// Walk callback: kill a game object whose skeleton data (+0x18) is the logged-out skeleton.
static bool sub_027d960(Process* pProcess, void* pData)
{
    NdGameObject* pObj = sub_07dbfd0(pProcess);
    if (pObj)
    {
        void* pAnim = sub_07dea90((Process*)pObj);
        if (pAnim && *(void**)((U8*)pAnim + 0x18) == pData)
        {
            sub_09cecc0("Killing Process(%s) due to the skeleton being logged out!\n", pProcess->vf_30());
            sub_0a7f5b0(pProcess);
        }
    }
    return true;
}

// @func 0x0027d940 sym=_ZN11Unk_149b6705vf_00EP16Unk_AnimSkelInfo
void Unk_149b670::vf_00(Unk_AnimSkelInfo* pSkel)
{
    sub_0a7a750(&g_1769bb0, g_1769bb0.field_a0, sub_027d960, pSkel);
}

// @func 0x0027d9c0 sym=_ZN11Unk_149b6705vf_08EP16Unk_AnimSkelInfoPv
// The original also moves a2 into rsi for the call; sub_08f91c0 reads only rdi, so its project
// prototype has one parameter.  UNRESOLVED: what a2 is.
void Unk_149b670::vf_08(Unk_AnimSkelInfo* pSkel, void* a2)
{
    (void)a2;
    sub_08f91c0(pSkel);
}

// @func 0x0027d9d0 sym=_ZN11Unk_149b6905vf_00EP11Unk_Package
void Unk_149b690::vf_00(Unk_Package* pPackage)
{
    if (!pPackage || !(pPackage->field_024 & 4))
        return;
    for (Unk_ResItem* pItem = pPackage->sub_0a5c430(0xbe7079a4, NULL); pItem;
         pItem = pPackage->sub_0a5c430(0xbe7079a4, pItem))
        BuildRetargetEntries(*(uint32_t*)((U8*)pItem + 0x50));
}
