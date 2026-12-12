// Reconstruction of TU 602 (0x608f50..0x608f6b, 1 function) by o55-weap-1.
// No source-path string.  Module: game (tu_modules.csv, neighbour interpolation, low).
// sub_0608f50 (no callers found) appends GPU profile categories from the .rodata address
// 0x10fb538 with a count of 0, so it adds nothing (the game's GPU category table is empty in
// this build, UNRESOLVED).  Names are placeholders.
#include <stdint.h>

#include "unk/profiling.h"   // Unk_ProfileCategory, sub_0a81b60, sub_0a81ec0

extern const Unk_ProfileCategory g_10fb538[1];   // .rodata, owned by this TU (count 0)

// @func 0x00608f50
void sub_0608f50()
{
    sub_0a81ec0(sub_0a81b60(), g_10fb538, 0);
}
