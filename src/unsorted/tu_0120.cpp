// Reconstruction of TU 120 (0x108d00..0x108d30, 1 function) by o55-weap-1.
// No source-path string; the TU follows ai/base/ai-game-util.cpp (TU 119).  Module: game/ai
// (tu_modules.csv, neighbour interpolation, low).  sub_0108d00 (no callers, no table references)
// creates the empty 'AI Debug Anim Analyzer' [N] dev menu.  Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/level.h"   // Unk_DMenu, sub_0a2d900

// @func 0x00108d00
Unk_DMenu* sub_0108d00()
{
    Unk_DMenu* pMenu = (Unk_DMenu*)operator new(0xb0);
    sub_0a2d900(pMenu, "AI Debug Anim Analyzer", 0, 0);
    return pMenu;
}
