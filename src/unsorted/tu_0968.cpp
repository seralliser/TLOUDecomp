// Reconstruction of TU 968 (0x94f380..0x94f4c9, 6 functions) by o55-weap-1.
// No source-path string; the TU follows gamelib/ndphys/rope/rope2.cpp (TU 967).  Module:
// gamelib/ndphys/rope (tu_modules.csv, neighbour interpolation, medium).
//
// The active-rope list: up to 64 rope pointers ('kMaxActiveRopes' [N] in the overflow message),
// with init, add, swap-remove, relocate and update-all.  The members before the list are only
// cleared here (roles UNRESOLVED).  Names are placeholders.
#include <stddef.h>
#include <stdint.h>

#include "unk/startup.h"   // sub_0c84a70
#include "unk/render.h"    // MsgSetThreadChannel
#include "unk/ndphys.h"    // Unk_Rope2, sub_094e870

// File-local overlay (no other reconstructed TU touches it).  [V 0x94f380..0x94f4b2]
struct Unk_RopeList
{
    enum { kMaxActiveRopes = 64 };
    bool       m_00;          // +0x00 [V] cleared
    bool       m_01;          // +0x01 [V] cleared
    uint8_t    pad_02;
    uint8_t    m_03[10];      // +0x03..+0x0c [V] cleared (two merged stores)
    uint8_t    pad_0d[3];
    uint32_t   m_10;          // +0x10 [V] cleared
    bool       m_14;          // +0x14 [V] cleared
    uint8_t    pad_15[3];
    uint64_t   m_18;          // +0x18 [V] cleared
    uint32_t   m_count;       // +0x20 [V]
    uint8_t    pad_24[4];
    Unk_Rope2* m_ropes[kMaxActiveRopes];   // +0x28 [V]
};

// @func 0x0094f380
void sub_094f380(Unk_RopeList* p)
{
    p->m_00 = false;
    p->m_01 = false;
    p->m_10 = 0;
    p->m_14 = false;
    p->m_18 = 0;
    p->m_count = 0;
    for (int i = 0; i < 10; ++i)
        p->m_03[i] = 0;
}

// @func 0x0094f3b0
void sub_094f3b0(Unk_RopeList* p, Unk_Rope2* pRope)
{
    uint32_t n = p->m_count;
    if (pRope && n < Unk_RopeList::kMaxActiveRopes)
    {
        p->m_ropes[n] = pRope;
        p->m_count = n + 1;
        return;
    }
    MsgSetThreadChannel(6);
    sub_0c84a70("Unable to activate rope - please increase kMaxActiveRopes\n");
}

// @func 0x0094f3f0
// Remove pRope: the last entry takes its place.
void sub_094f3f0(Unk_RopeList* p, Unk_Rope2* pRope)
{
    uint32_t n = p->m_count;
    if (n == 0 || !pRope)
        return;
    for (uint32_t i = 0; i < n; ++i)
    {
        if (p->m_ropes[i] == pRope)
        {
            p->m_count = --n;
            p->m_ropes[i] = p->m_ropes[n];
            return;
        }
    }
}

// @func 0x0094f430
// Relocate the entry equal to pRope when it lies in [lo, hi).
void sub_094f430(Unk_RopeList* p, Unk_Rope2* pRope, intptr_t delta, uintptr_t lo, uintptr_t hi)
{
    uint32_t n = p->m_count;
    if (n == 0 || !pRope)
        return;
    for (uint32_t i = 0; i < n; ++i)
    {
        char* q = (char*)p->m_ropes[i];
        if (q == (char*)pRope)
        {
            if (q < (char*)hi && q >= (char*)lo && q)
                p->m_ropes[i] = (Unk_Rope2*)(q + delta);
            return;
        }
    }
}

// @func 0x0094f480
void sub_094f480()
{
}

// @func 0x0094f490
void sub_094f490(Unk_RopeList* p)
{
    for (uint32_t i = 0; i < p->m_count; ++i)
        sub_094e870(p->m_ropes[i]);
}
