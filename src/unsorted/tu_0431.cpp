// Reconstruction of TU 431 (0x4057e0..0x4058bc, 1 function) by o55-weap-1.
// No source-path string; the TU follows net/net-booster-manager.cpp (TU 430).  Module: game/net
// (tu_modules.csv, neighbour interpolation, medium).
//
// sub_04057e0 (5 callers in game/net code) picks an entry of the script table 0x75e3b9a9:
// among the entries whose name is a prefix of the product configuration's leading string, the
// first one, or a later one whose id equals g_156a488->field_2ed0; the first entry when none
// matches.  The table's meaning is UNRESOLVED; names are placeholders.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "unk/script.h"    // LookupPointer
#include "unk/startup.h"   // g_156a488, Unk_ProductConfig
#include "unk/save.h"      // sub_09b0ed0

class Unk_GameIface;

// Table entry (0x20 bytes) and table header.  [V 0x405816..0x405873]
struct Unk_04057e0_Entry
{
    const char* m_name;   // +0x00 [V]
    int32_t     m_id;     // +0x08 [V]
    uint8_t     pad_0c[0x14];
};
struct Unk_04057e0_Table
{
    int32_t            m_count;     // +0x00 [V]
    uint8_t            pad_04[4];
    Unk_04057e0_Entry* m_entries;   // +0x08 [V]
};

// @func 0x004057e0
Unk_04057e0_Entry* sub_04057e0()
{
    const Unk_04057e0_Table* pTable = (const Unk_04057e0_Table*)LookupPointer(0x75e3b9a9);
    const int32_t id = g_156a488->field_2ed0;
    // The product configuration starts with a string [I].  The object is passed as in the
    // original (g_156a488's target in rdi).
    const char* product = (const char*)sub_09b0ed0((Unk_GameIface*)g_156a488);
    Unk_04057e0_Entry* pEntries = pTable->m_entries;
    const int32_t count = pTable->m_count;
    int32_t best = -1;
    for (int32_t i = 0; i < count; ++i)
    {
        const char* name = pEntries[i].m_name;
        if (strncmp(name, product, (int32_t)strlen(name)) == 0)
        {
            int32_t pick = id == pEntries[i].m_id ? i : best;
            if (best == -1)
                pick = i;
            best = pick;
        }
    }
    return &pEntries[best != -1 ? best : 0];
}
