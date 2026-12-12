// TU 1425 (0xc1af70..0xc1b206, 8 functions; all 8 here).  No source-path string: the TU holds only
// the per-TU helper pair and small members of a 0x48-byte buffer object; it sits after the rain
// TUs 1417 (ndlib/water/rain-mgr.cpp) and 1424, which are its only callers, so it is an ndlib
// water-area TU of unknown name.  Reconstruction by o55-ndanim-15.
//
// Unk_RainBuf (unk/ndlib-water.h) is the member pair at Unk_RainSim +0xb40 / +0xb88: the
// constructor and destructor run from Unk_RainMgr's constructor and destructor, sub_0c1b150 binds
// it to a buffer (allocating one when none is given), sub_0c1b1c0 stores into a 4-entry table.
// Roles [I]; evidence [V] from the image.
//
// Not reconstructed: none.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/corelib-memory.h"   // sub_0c813a0, Unk_AllocContext (unk/startup.h)
#include "unk/ndlib-water.h"

// @func 0x00c1af70 sym=_ZL11sub_0c1af70PcmPKcz
// @func 0x00c1b030 sym=_ZL11sub_0c1b030PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0c1af70, sub_0c1b030)

// @func 0x00c1b150
// Binds the buffer: pBuf, or `size` bytes from allocation context 0x28 with alignment `align`
// (sub_0c1aed0 passes 0x80).
void Unk_RainBuf::sub_0c1b150(void* pBuf, uint32_t size, uint32_t align)
{
    m_00 = true;
    m_30 = 0;
    m_34 = size;
    if (pBuf == NULL)
    {
        Unk_AllocContext context;
        context.field_00 = 0x28;
        pBuf = sub_0c813a0(size, &context, align);
    }
    m_08 = pBuf;
    m_10 = 0;
    m_44 = 0;
}

// @func 0x00c1b1a0
Unk_RainBuf::~Unk_RainBuf()
{
    m_00 = false;
}

// @func 0x00c1b1b0
// Empty in this build (sub_0c1af10 calls it with 1).
void Unk_RainBuf::sub_0c1b1b0(uint32_t a)
{
    (void)a;
}

// @func 0x00c1b1c0
// The third argument (sub_0c1af10 passes 0x10) is not read.
void Unk_RainBuf::sub_0c1b1c0(uint32_t index, uint32_t value, uint32_t a3)
{
    (void)a3;
    m_18[index] = value;
}

// @func 0x00c1b1d0
Unk_RainBuf::Unk_RainBuf()
{
    m_00 = false;
    m_30 = 0;
    m_08 = NULL;
    m_10 = 0;
    m_18[0] = 0;
    m_18[1] = 0;
    m_18[2] = 0;
    m_18[3] = 0;
}

// @func 0x00c1b1f0
void Unk_RainBuf::sub_0c1b1f0()
{
    if (m_30 != 0)
        m_2c = 0;
    else
        m_28 = 0;
}
