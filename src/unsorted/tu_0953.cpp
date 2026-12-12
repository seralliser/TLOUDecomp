// Reconstruction of TU 953 (0x930570..0x9305a5, 2 functions) by o55-weap-1.
// No source-path string; the TU sits between gamelib/ndphys/cloth-body-simulate.cpp (TU 952)
// and gamelib/ndphys/phys-fx.cpp (TU 954).  Module: gamelib/ndphys (tu_modules.csv, neighbour
// interpolation, medium).
//
// The physics factory base class (vtable 0x14e83e8, 2 slots).  Its constructor (0x930570) is
// called by the derived factory of tu_0347.cpp (vtable 0x149de18, constructor 0x2b8840) and by
// 0x2b88d0.  Slot 0 creates the 0x290-byte ragdoll.cpp object; slot 1 points at 0x2b88c0, the
// empty body in TU 347 that the linker folded with the base's identical empty slot.
// tu_0347.cpp declares this base locally with pure slots; this file-local overlay gives the
// bodies the vtable shows.  Proposal: move one shared declaration to unk/ndphys.h.
// Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/ndphys.h"   // Unk_Ragdoll_14e87b8

void* operator new(size_t size);

class Unk_PhysFactoryBase
{
public:
    Unk_PhysFactoryBase();
    virtual void* Create();
    virtual void  vf_08();   // body: 0x2b88c0 (folded, tu_0347.cpp)
};

// @func 0x00930570 sym=_ZN19Unk_PhysFactoryBaseC2Ev
Unk_PhysFactoryBase::Unk_PhysFactoryBase()
{
}

// @func 0x00930580 sym=_ZN19Unk_PhysFactoryBase6CreateEv
void* Unk_PhysFactoryBase::Create()
{
    return new Unk_Ragdoll_14e87b8;
}
