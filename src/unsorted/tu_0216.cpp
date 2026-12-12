// Reconstruction of TU 216 (0x1b0db0..0x1b0f01, 4 functions) by o55-weap-1.
// No source-path string.  Module: game/ai/component (tu_modules.csv, neighbour interpolation,
// medium).
//
// Script-pointer helpers (Unk_ScriptPointer, unk/state-script.h): a pointer to symbol
// 0x5bfca00e built by value, the out-of-line accessor, and two lookups that resolve a string id
// in the module named by a script record (field +0x08 of a given record, or +0x0c of the record
// behind the global pointer g_151a138).  Roles of the records UNRESOLVED; names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/state-script.h"   // Unk_ScriptPointer, sub_002e8f0, Unk_ScriptPointerGet
#include "unk/ndlib-io.h"       // sub_00fad40
#include "unk/script.h"         // sub_0bc4d50

extern Unk_ScriptPointer g_151a138;   // .data, owned by this TU [V 0x1b0e17]

// @func 0x001b0db0
// Return a pointer to symbol 0x5bfca00e, already looked up.
Unk_ScriptPointer sub_01b0db0()
{
    Unk_ScriptPointer sp;
    sp.m_ptr = NULL;
    sp.m_loadCount = -1;
    sp.m_id = 0x5bfca00e;
    sp.m_pInfo = NULL;
    sub_002e8f0(&sp);
    return sp;
}

// @func 0x001b0e10
// Refresh g_151a138 (value unused), then look `id` up in the module of p's record (+0x08).
const void* sub_01b0e10(Unk_ScriptPointer* p, uint32_t id)
{
    Unk_ScriptPointerGet(&g_151a138);
    const U8* pRec = (const U8*)sub_00fad40(p);
    return sub_0bc4d50(id, *(const uint32_t*)(pRec + 8), NULL);
}

// @func 0x001b0e70
void* sub_01b0e70(Unk_ScriptPointer* p)
{
    return Unk_ScriptPointerGet(p);
}

// @func 0x001b0eb0
// Look `id` up in the module named at +0x0c of g_151a138's record.  The first argument is not read.
const void* sub_01b0eb0(void* a0, uint32_t id)
{
    (void)a0;
    const U8* pRec = (const U8*)Unk_ScriptPointerGet(&g_151a138);
    return sub_0bc4d50(id, *(const uint32_t*)(pRec + 0xc), NULL);
}
