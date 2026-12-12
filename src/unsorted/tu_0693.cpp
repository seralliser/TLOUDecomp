// Reconstruction of TU 693 (0x6d27d0..0x6d27d9, 1 function) by o55-weap-1.
// No source-path string.  Module: ailib (tu_modules.csv, neighbour interpolation, low).
// Clears 16 bytes at the argument (one vmovups); no references found.  The record type is
// UNRESOLVED; a 16-byte overlay is used.
#include <stdint.h>

struct Unk_06d27d0 { uint64_t m_00, m_08; };   // file-local overlay, 16 bytes [V]

// @func 0x006d27d0
void sub_06d27d0(Unk_06d27d0* p)
{
    p->m_00 = 0;
    p->m_08 = 0;
}
