// Reconstruction of TU 601 (0x608f30..0x608f4e, 1 function) by o55-weap-1.
// No source-path string; the TU follows player/cover/cover-environment.cpp (TU 600).  Module:
// game (tu_modules.csv, neighbour interpolation, low).  sub_0608f30 (no callers found) appends
// the 7 game CPU profile categories of the relro table 0x14c7830 to the profiler.
// The table holds game strings and is not reproduced.  Names are placeholders.
#include <stdint.h>

#include "unk/profiling.h"   // Unk_ProfileCategory, sub_0a81b60, sub_0a81d60

extern const Unk_ProfileCategory g_14c7830[7];   // .data.rel.ro, owned by this TU

// @func 0x00608f30
void sub_0608f30()
{
    sub_0a81d60(sub_0a81b60(), g_14c7830, 7);
}
