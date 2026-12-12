// Reconstruction of TU 715 (0x6ed540..0x6ed563, 1 function) by o55-weap-1.
// No source-path string.  Module: gamelib (tu_modules.csv, neighbour interpolation, low).
// Called by sub_0061d60: runs five empty gamelib hooks and then sub_07555e0
// (cutscene-util.cpp).  What the sequence is for (an update or shutdown step) is UNRESOLVED.
#include "unk/game-object.h"   // sub_07bccc0, sub_07ed000, sub_077a710, sub_08c1220, sub_07ce1d0
#include "unk/cutscene.h"      // sub_07555e0

// @func 0x006ed540
void sub_06ed540()
{
    sub_07bccc0();
    sub_07ed000();
    sub_077a710();
    sub_08c1220();
    sub_07ce1d0();
    sub_07555e0();
}
