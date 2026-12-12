// Reconstruction of TU 747 (0x754e60..0x754ef1, 3 functions) by o55-weap-1.
// No source-path string; the TU sits just before gamelib/cutscene/cutscene-util.cpp (TU 748),
// whose sub_0755370 and type-0xfd8964a1 tree walk it pairs with.  Module: gamelib
// (tu_modules.csv, neighbour interpolation, low).
//
// sub_0754e60 spawns a process of type 0xfd8964a1 for the script-table entry `id`
// (sub_0755370) and returns a 32-bit value the spawn writes back.  sub_0754ee0 (no references)
// and sub_0754ef0 (called by GameInitInternal) are empty.  All names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/process.h"    // Unk_SpawnInfo_14ed1f0, sub_0a80bb0
#include "unk/cutscene.h"   // sub_0755370

// Spawn argument handed to the new process (a28 of the spawn info).  [V 0x754e73..0x754e8e]
struct Unk_0754e60_Arg
{
    void*    m_pEntry;   // +0x00 [V] sub_0755370(id)
    uint32_t m_08;       // +0x08 [V] second argument
    bool     m_0c;       // +0x0c [V] true
};

// @func 0x00754e60
uint32_t sub_0754e60(uint32_t id, uint32_t value)
{
    uint32_t result;   // written through the second argument of the spawn [V 0x754ebd]
    Unk_0754e60_Arg arg;
    arg.m_pEntry = sub_0755370(id);
    arg.m_08 = value;
    arg.m_0c = true;
    result = 0;
    Unk_SpawnInfo_14ed1f0 info(0xfd8964a1, NULL, NULL, &arg);
    sub_0a80bb0(&info, &result);
    return result;
}

// @func 0x00754ee0
void sub_0754ee0()
{
}

// @func 0x00754ef0
void sub_0754ef0()
{
}
