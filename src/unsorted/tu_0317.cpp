// Reconstruction of TU 317 (0x27ca70..0x27cae1, 3 functions) by o55-weap-1.
// No source-path string.  Module: game/anim (tu_modules.csv, string content, low).
//
// A two-slot handler object (vtable 0x149b5b8: slot 0 sub_027cae0, empty; slot 1 sub_027ca70).
// Slot 1 receives a record whose first member is a mesh ambient-occluder info and, when it is
// set, walks the process manager's root tree (g_1769bb0.field_a0), passing it to the draw
// control of every game object (sub_0ad23f0).  The empty sub_027cae0 is also slot 0 of
// 0x14eb3a8.  The handler class and the record have no registration string: placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/process.h"       // g_1769bb0, sub_0a7a750, Process
#include "unk/game-object.h"   // sub_07dbfd0, sub_07e0050
#include "unk/render.h"        // Unk_MeshAoInfo, IDrawControl, sub_0ad23f0

// Record passed to slot 1 (only +0x00 is read).  [V 0x27ca70]
struct Unk_027ca70_Arg
{
    Unk_MeshAoInfo* m_pInfo;   // +0x00 [V]
};

// File-local overlay of the handler object (vtable 0x149b5b8, 2 slots).  Its data is never read.
class Unk_149b5b8
{
public:
    virtual void vf_00();                                 // sub_027cae0
    virtual void vf_08(const Unk_027ca70_Arg* pArg);      // sub_027ca70
};

// @func 0x0027caa0
// Walk callback: give the info to the draw control of a game object; always continue.
static bool sub_027caa0(Process* pProcess, void* pData)
{
    NdGameObject* pObj = sub_07dbfd0(pProcess);
    if (pObj && sub_07e0050((Process*)pObj))
        sub_0ad23f0((IDrawControl*)sub_07e0050((Process*)pObj), (Unk_MeshAoInfo*)pData);
    return true;
}

// @func 0x0027ca70 sym=_ZN11Unk_149b5b85vf_08EPK15Unk_027ca70_Arg
void Unk_149b5b8::vf_08(const Unk_027ca70_Arg* pArg)
{
    if (pArg->m_pInfo)
        sub_0a7a750(&g_1769bb0, g_1769bb0.field_a0, sub_027caa0, pArg->m_pInfo);
}

// @func 0x0027cae0 sym=_ZN11Unk_149b5b85vf_00Ev
void Unk_149b5b8::vf_00()
{
}
