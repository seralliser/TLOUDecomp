// Reconstruction of TU 1224 (0xa849d0..0xa84c21, 6 functions) by o55-weap-1.
// No source-path string; the TU sits between ndlib/profiling/profile-mgr.cpp (TU 1223) and
// replay-mgr.cpp (TU 1225).  The ndlib per-TU helper pair, three empty functions, and the
// creator of the "Accumulating Samples" dev menu, which it also files in the first free slot of
// a two-entry menu list (bss 0x1773ac0).  Only sub_0a84c20 has a caller (tu_1222.cpp); the other
// empty functions' parameters are UNRESOLVED.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/level.h"       // Unk_DMenu, sub_0a2d900
#include "unk/profiling.h"   // sub_0a84c20

void* operator new(size_t size);

// Two-entry menu list (file-local overlay).  [V 0xa84be6]
struct Unk_MenuPair
{
    Unk_DMenu* m_first;    // +0x00
    Unk_DMenu* m_second;   // +0x08
};
extern Unk_MenuPair g_1773ac0;

// @func 0x00a849d0 sym=_ZL11sub_0a849d0PcmPKcz
// @func 0x00a84a90 sym=_ZL11sub_0a84a90PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a849d0, sub_0a84a90)

// @func 0x00a84bb0
void sub_0a84bb0()
{
}

// @func 0x00a84bc0
// No recorded callers.
Unk_DMenu* sub_0a84bc0()
{
    Unk_DMenu* pMenu = (Unk_DMenu*)operator new(0xb0);
    sub_0a2d900(pMenu, "Accumulating Samples", 0, 0);
    if (g_1773ac0.m_first == NULL)
        g_1773ac0.m_first = pMenu;
    else if (g_1773ac0.m_second == NULL)
        g_1773ac0.m_second = pMenu;
    return pMenu;
}

// @func 0x00a84c10
void sub_0a84c10()
{
}

// @func 0x00a84c20
void sub_0a84c20(void*)
{
}
