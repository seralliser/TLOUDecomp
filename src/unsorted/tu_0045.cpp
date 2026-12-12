// Reconstruction of TU 45 (0x41280..0x4133a, 2 functions) by o55-weap-1.
// No source-path string.  Module: game (tu_modules.csv, neighbour interpolation, medium).
// Two identical functions: for an NPC (type record g_156feb0) the pointer at +0xf28, for the
// player (type record g_15e19e0) the pointer at +0xfe0, otherwise NULL.  sub_0041280 is called
// by the script native is-wearing-backpack? (0x83010), so the member is probably the backpack
// object [I]; the role stays UNRESOLVED and the names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/process.h"   // Process, Unk_TypeRecordIsA
#include "unk/game-ai.h"   // g_156feb0
#include "unk/game-net.h"  // g_15e19e0

// @func 0x00041280
void* sub_0041280(Process* p)
{
    if (Unk_TypeRecordIsA(p->field_38, g_156feb0))
        return *(void**)((U8*)p + 0xf28);
    if (Unk_TypeRecordIsA(p->field_38, g_15e19e0))
        return *(void**)((U8*)p + 0xfe0);
    return NULL;
}

// @func 0x000412e0
// Same body as sub_0041280 (no callers or table references found).
void* sub_00412e0(Process* p)
{
    if (Unk_TypeRecordIsA(p->field_38, g_156feb0))
        return *(void**)((U8*)p + 0xf28);
    if (Unk_TypeRecordIsA(p->field_38, g_15e19e0))
        return *(void**)((U8*)p + 0xfe0);
    return NULL;
}
