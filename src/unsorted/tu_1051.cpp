// Reconstruction of TU 1051 (0x9ad640..0x9ad855, 6 functions) by o55-weap-1.
// No source-path string; module ndlib/net (tu_modules.csv, neighbour interpolation + call graph,
// low).  The ndlib per-TU helper pair, then four forwarders into the third-party crypto library
// (unk/crypto.h): hash init / update / final on a context (callers 0x9913a0, 0x991620, 0x991960,
// context at +0x54f0 of the caller's object) and the one-shot keyed digest of NetCryptAndSign.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/crypto.h"

// @func 0x009ad640 sym=_ZL11sub_09ad640PcmPKcz
// @func 0x009ad700 sym=_ZL11sub_09ad700PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09ad640, sub_09ad700)

// @func 0x009ad820
void sub_09ad820(void* pCtx, const void* data, uint32_t len)
{
    sub_0cddd70(pCtx, data, len);
}

// @func 0x009ad830
void sub_09ad830(void* pCtx, const void* data, uint32_t len)
{
    sub_0cddd80(pCtx, data, len);
}

// @func 0x009ad840
void sub_09ad840(void* pCtx, void* pOut)
{
    sub_0cddd90(pCtx, pOut);
}

// @func 0x009ad850
void sub_09ad850(const void* key, uint32_t keyLen, const void* data, uint32_t dataLen, void* pOut)
{
    sub_0cddd60(key, keyLen, data, dataLen, pOut);
}
