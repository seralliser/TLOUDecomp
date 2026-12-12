// Reconstruction of TU 632 (0x6573b0..0x6573ec, 1 function) by o55-weap-1.
// No source-path string; the TU follows tasks/task-manager.cpp (TU 631).  Module: game/vehicle
// (tu_modules.csv, string content, low).  sub_06573b0 (tail-called by sub_00648c0) appends the
// bool item 'Horse Debugging Aids' [N] over g_1600e80 to a dev menu.  Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/level.h"          // Unk_DMenu, Unk_DMenuItem, sub_0a29830, sub_0a2dcc0
#include "unk/game-vehicle.h"   // g_1600e80, sub_06573b0

// @func 0x006573b0
void sub_06573b0(Unk_DMenu* pMenu)
{
    Unk_DMenuItem* pItem = (Unk_DMenuItem*)operator new(0xa0);
    sub_0a29830(pItem, "Horse Debugging Aids", &g_1600e80);
    sub_0a2dcc0(pMenu, pItem);
}
