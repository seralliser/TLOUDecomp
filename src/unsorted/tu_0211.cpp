// Reconstruction of TU 211 (0x1ac0d0..0x1ac1fe, 7 functions) by o55-weap-1.
// No source-path string; the TU precedes ai/component/dismemberment.cpp (TU 212).  Module:
// game/ai/component (tu_modules.csv, neighbour interpolation, medium).
//
// A pair of owned buddy components held by the NPC (callers in npc.cpp): the combat logic
// (buddy-combat-logic.cpp, 0x120 bytes) and the look/aim helper (buddy-look-aim.cpp, 0xa0 bytes).
// Clear, create, two identical frees (operator delete without destructors), an empty
// function, relocate and the per-frame update of the combat logic.  Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/game-ai.h"   // Unk_BuddyCombatLogic, Unk_BuddyLookAim, sub_01b3cb0

void* operator new(size_t size);
void  operator delete(void* p) noexcept;

// File-local overlay (16 bytes).  [V 0x1ac0d0..0x1ac1de]
struct Unk_BuddyParts
{
    Unk_BuddyCombatLogic* m_pCombat;   // +0x00 [V]
    Unk_BuddyLookAim*     m_pLookAim;  // +0x08 [V]
};

// @func 0x001ac0d0
void sub_01ac0d0(Unk_BuddyParts* p)
{
    p->m_pCombat = NULL;
    p->m_pLookAim = NULL;
}

// @func 0x001ac0e0
void sub_01ac0e0(Unk_BuddyParts* p)
{
    if (p->m_pCombat)
    {
        operator delete(p->m_pCombat);
        p->m_pCombat = NULL;
    }
    if (p->m_pLookAim)
    {
        operator delete(p->m_pLookAim);
        p->m_pLookAim = NULL;
    }
}

// @func 0x001ac120
// Same body as sub_01ac0e0 (no references found).
void sub_01ac120(Unk_BuddyParts* p)
{
    if (p->m_pCombat)
    {
        operator delete(p->m_pCombat);
        p->m_pCombat = NULL;
    }
    if (p->m_pLookAim)
    {
        operator delete(p->m_pLookAim);
        p->m_pLookAim = NULL;
    }
}

// @func 0x001ac160
void sub_01ac160(Unk_BuddyParts* p)
{
    p->m_pCombat = new Unk_BuddyCombatLogic;
    p->m_pLookAim = new Unk_BuddyLookAim;
}

// @func 0x001ac1a0
// Empty (caller sub_00a86c0).
void sub_01ac1a0()
{
}

// @func 0x001ac1b0
void sub_01ac1b0(Unk_BuddyParts* p, intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    char* q = (char*)p->m_pCombat;
    if (q < (char*)hi && q >= (char*)lo && q)
        p->m_pCombat = (Unk_BuddyCombatLogic*)(q + delta);
    q = (char*)p->m_pLookAim;
    if (q < (char*)hi && q >= (char*)lo && q)
        p->m_pLookAim = (Unk_BuddyLookAim*)(q + delta);
}

// @func 0x001ac1f0
void sub_01ac1f0(Unk_BuddyParts* p, Character* pNpc)
{
    if (p->m_pCombat)
        sub_01b3cb0(p->m_pCombat, pNpc);
}
