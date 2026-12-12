// Reconstruction of TU 957 (0x935750..0x935783, 1 function) by o55-weap-1.
// No source-path string.  Module: gamelib/ndphys (tu_modules.csv, neighbour interpolation,
// medium).  sub_0935750 (caller InternalUpdate 0x79a6f0) returns entry `id` of the script table
// 0x44ca753c, or NULL when the table is not loaded; the same shape as sub_0755370
// (cutscene-util.cpp) with another table.  Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/script.h"   // LookupPointerOrDefault, sub_0bc4820, Unk_DcMap

// @func 0x00935750
void* sub_0935750(uint32_t id)
{
    void* pResult = NULL;
    const Unk_DcMap* pTable = (const Unk_DcMap*)LookupPointerOrDefault(0x44ca753c, NULL);
    if (pTable)
        pResult = (void*)sub_0bc4820(pTable, id);
    return pResult;
}
