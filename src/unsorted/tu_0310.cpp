// Reconstruction of TU 310 (0x277270..0x277279, 1 function) by o55-weap-1.
// No source-path string.  Module: game (tu_modules.csv, neighbour interpolation, low).
// Clears 16 bytes at the argument (one vmovups); no references found.  The record type is
// UNRESOLVED; a 16-byte overlay is used.
#include <stdint.h>

struct Unk_0277270 { uint64_t m_00, m_08; };   // file-local overlay, 16 bytes [V]

// @func 0x00277270
void sub_0277270(Unk_0277270* p)
{
    p->m_00 = 0;
    p->m_08 = 0;
}
