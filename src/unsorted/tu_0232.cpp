// Reconstruction of TU 232 (0x1d4a60..0x1d4bf1, 4 functions) by o55-weap-1.
// No source-path string; the TU follows ai/component/buddy-look-aim.cpp (TU 231).  Module: game/ai
// (tu_modules.csv, neighbour interpolation, low).
//
// A frame-rate divider held by the NPC (initialised by Npc::Npc, ticked by sub_00ae930): a rate
// in 0..1 becomes a 32-bit pattern with one bit every 1/rate frames (step 32/(int)(rate*32), so
// the stored rate is rounded to 1/step); each tick tests the next bit (the byte counter wraps
// and the bit index is taken modulo 32).  The pattern is rebuilt only when the rate moves by
// more than 1/32.  sub_01d4b40 (no references) is the rebuild alone; sub_01d4bf0 is empty.
// Names are placeholders.
#include <stdint.h>
#include <math.h>

// File-local overlay (12 bytes).  [V 0x1d4a60..0x1d4b38]
struct Unk_FrameDivider
{
    float    m_rate;    // +0x00 [V]
    uint32_t m_mask;    // +0x04 [V] one bit per frame of a 32-frame cycle
    uint8_t  m_index;   // +0x08 [V] frame counter
};

// @func 0x001d4a60
void sub_01d4a60(Unk_FrameDivider* p)
{
    p->m_rate = 0.0f;
    p->m_mask = 0;
    p->m_index = 1;
}

// @func 0x001d4a80
// Update the rate if it changed, then return the bit for this frame and advance.
bool sub_01d4a80(Unk_FrameDivider* p, float rate)
{
    uint32_t mask;
    if (fabsf(rate - p->m_rate) > 1.0f / 32.0f)
    {
        if (rate == 0.0f)
        {
            p->m_rate = rate;
            p->m_mask = 0;
            mask = 0;
        }
        else
        {
            uint32_t n = (uint32_t)(int64_t)(rate * 32.0f);
            float step = 1.0f;
            if (n != 0)
                step = 32.0f / (float)n;
            p->m_rate = 1.0f / step;
            p->m_mask = 0;
            mask = 0;
            float f = 0.0f;
            do
            {
                mask |= 1u << (int64_t)f;
                f = step + f;
            } while (32.0f > f);
            p->m_mask = mask;
        }
    }
    else
    {
        mask = p->m_mask;
    }
    return (mask >> (p->m_index++ & 31)) & 1;
}

// @func 0x001d4b40
// The rebuild of sub_01d4a80 alone.
void sub_01d4b40(Unk_FrameDivider* p, float rate)
{
    if (!(fabsf(rate - p->m_rate) > 1.0f / 32.0f))
        return;
    if (rate == 0.0f)
    {
        p->m_rate = rate;
        p->m_mask = 0;
        return;
    }
    uint32_t n = (uint32_t)(int64_t)(rate * 32.0f);
    float step = 1.0f;
    if (n != 0)
        step = 32.0f / (float)n;
    p->m_rate = 1.0f / step;
    p->m_mask = 0;
    uint32_t mask = 0;
    float f = 0.0f;
    do
    {
        mask |= 1u << (int64_t)f;
        f = step + f;
    } while (32.0f > f);
    p->m_mask = mask;
}

// @func 0x001d4bf0
void sub_01d4bf0()
{
}
