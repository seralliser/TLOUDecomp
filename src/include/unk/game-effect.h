// Shared provisional declarations for the game's effect helpers (t1ps4/src/game/effect-control.cpp,
// TU 63).  NOT an original header.  Owner: o55-weap-1 (created for weapon/shell-casing.cpp).
// Others may append; do not reorder.
//
// Evidence tags: [V] read/written as described (address given), [N] name from image text, [I] inferred.
#ifndef UNK_GAME_EFFECT_H
#define UNK_GAME_EFFECT_H

#include <stdint.h>

#include "unk/process.h"   // StringId32, U8

// effect-control.cpp (TU 63).  [N 'GetSoundForImpact', own assert function name]
// SID of "sfx-<prefix>-<surface name>" (snprintf into 0x40 bytes); the surface name comes from the
// 0x49-entry table g_1519620 indexed by the low byte of `surface`, 'invalid-data' above 0x48.
// Asserts 'prefix' (non-NULL).  [V 0x580e0]
StringId32 GetSoundForImpact(const char* prefix, U8 surface);   // 0x580e0

#endif // UNK_GAME_EFFECT_H
