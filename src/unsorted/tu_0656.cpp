// Reconstruction of TU 656 (0x6721c0..0x672241, 3 functions) by o55-weap-1.
// No source-path string.  Module: game (tu_modules.csv, neighbour interpolation, low).
//
// sub_06721c0 (no callers, no table references) runs three empty nested loops (outer 0..n, inner
// 1..n, both inclusive; the byte match fixes the inner start at 1) over the
// ranges of its 4th, 5th and 6th arguments; the bodies were compiled out (probably checks
// that are disabled in this build: UNRESOLVED).  The first three arguments are not read, so
// their types are UNRESOLVED.  sub_0672230 and sub_0672240 are empty.  All names are placeholders.
#include <stdint.h>

// @func 0x006721c0
void sub_06721c0(void* a0, void* a1, void* a2, uint32_t n0, uint32_t n1, uint32_t n2)
{
    (void)a0; (void)a1; (void)a2;
    for (uint32_t i = 0; i <= n1; ++i)
        for (uint32_t j = 1; j <= n2; ++j)
        {
        }
    for (uint32_t i = 0; i <= n0; ++i)
        for (uint32_t j = 1; j <= n1; ++j)
        {
        }
    for (uint32_t i = 0; i <= n0; ++i)
        for (uint32_t j = 1; j <= n2; ++j)
        {
        }
}

// @func 0x00672230
void sub_0672230()
{
}

// @func 0x00672240
void sub_0672240()
{
}
