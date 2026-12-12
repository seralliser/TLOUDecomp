// Reconstruction of TU 82 (0x75080..0x7508f, 1 function) by o55-weap-1.
// No source-path string.  Module: game (tu_modules.csv, neighbour interpolation, medium).
// sub_0075080 (no callers, no table references) initialises a small record.  Field roles are
// UNRESOLVED; all names are placeholders.
#include <stdint.h>

// File-local overlay: only the written offsets are known.  [V 0x75080..0x7508a]
struct Unk_0075080
{
    uint32_t m_00;   // +0x00 [V] 0
    bool     m_04;   // +0x04 [V] false
    uint8_t  pad_05[7];
    bool     m_0c;   // +0x0c [V] true
};

// @func 0x00075080
void sub_0075080(Unk_0075080* p)
{
    p->m_04 = false;
    p->m_00 = 0;
    p->m_0c = true;
}
