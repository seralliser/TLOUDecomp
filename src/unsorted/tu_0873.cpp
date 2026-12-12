// Reconstruction of TU 873 (0x866e80..0x866f1c, 6 functions) by o55-weap-1.
// No source-path string; the TU sits between gamelib/gameplay/ai/point-curve.cpp (TU 872) and the
// NavCharacter TU (874).  Module: gamelib/gameplay/ai/agent (tu_modules.csv, neighbour
// interpolation + call graph, low).
//
// Small enum helpers: index-to-name lookups in three string tables and one value table, and two
// identical range clamps.  Callers include the script natives npc-get-motion-type and
// npc-using-motion-type? (0x14dcf0, 0x143070), so at least one enum is a motion type [I].
// The tables are image data (relro / rodata) and are declared, not reproduced.  All names are
// placeholders.
#include <stddef.h>
#include <stdint.h>

// Tables read by this TU (not reconstructed).  Sizes from the range checks [V].
extern const char* const g_14e4550[4];   // sub_0866e80, indexed by value + 1
extern const char* const g_14e4570[3];   // sub_0866ea0
extern const char* const g_14e4590[3];   // sub_0866f00
extern const uint32_t    g_1130100[4];   // sub_0866ee0

// @func 0x00866e80
// Name of a value in -1..2 (table entry value + 1), "<invalid>" otherwise.
const char* sub_0866e80(int32_t value)
{
    const int32_t i = value + 1;
    if (i >= 0 && i < 4)
        return g_14e4550[i];
    return "<invalid>";
}

// @func 0x00866ea0
// Name of a value in 0..2, "<invalid>" otherwise.
const char* sub_0866ea0(int32_t value)
{
    if (value >= 0 && value < 3)
        return g_14e4570[value];
    return "<invalid>";
}

// @func 0x00866ec0
// value when below 3, else 1.
uint32_t sub_0866ec0(uint32_t value)
{
    return value < 3 ? value : 1;
}

// @func 0x00866ed0
// Same body as sub_0866ec0 (a separate function in the image).
uint32_t sub_0866ed0(uint32_t value)
{
    return value < 3 ? value : 1;
}

// @func 0x00866ee0
// Table value for 0..3, 0 otherwise.
uint32_t sub_0866ee0(int32_t value)
{
    if (value >= 0 && value < 4)
        return g_1130100[value];
    return 0;
}

// @func 0x00866f00
// Name of a value in 0..2, "unknown" otherwise.
const char* sub_0866f00(int32_t value)
{
    if (value >= 0 && value < 3)
        return g_14e4590[value];
    return "unknown";
}
