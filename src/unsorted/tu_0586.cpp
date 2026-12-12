// Reconstruction of TU 586 (0x5d2090..0x5d2102, 4 functions) by o55-weap-1.
// No source-path string; the TU follows player/melee/melee-behavior-eval-job.cpp (TU 585).
// Module: game/player/melee (tu_modules.csv, neighbour interpolation, medium).
//
// A small tick stamp: clear, stamp with the current tick count (g_156a480->field_38), elapsed
// test and elapsed value.  The 7/8 tick offsets are the constants in the code; their meaning is
// UNRESOLVED.  All names are placeholders.
#include <stdint.h>

#include "unk/startup.h"       // g_156a480
#include "unk/game-object.h"   // types game-player.h relies on (it is not self-contained)
#include "unk/game-player.h"   // Unk_TickStamp, g_1520301

// @func 0x005d2090
void sub_05d2090(Unk_TickStamp* p)
{
    p->m_tick = 0;
}

// @func 0x005d20a0
// True when g_1520301 is clear, or more than 7 ticks have passed since the stamp.
bool sub_05d20a0(const Unk_TickStamp* p)
{
    if (!g_1520301)
        return true;
    return (uint64_t)(g_156a480->field_38 - p->m_tick) > 7;   // unsigned compare (seta) [V 0x5d20c3]
}

// @func 0x005d20d0
int64_t sub_05d20d0(const Unk_TickStamp* p)
{
    return g_156a480->field_38 - 8 - p->m_tick;
}

// @func 0x005d20f0
void sub_05d20f0(Unk_TickStamp* p)
{
    p->m_tick = g_156a480->field_38;
}
