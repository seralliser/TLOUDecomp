// Third-party crypto library (TU 1589, thirdparty/crypto by library signature): interface only,
// not reconstructed (root AGENTS.md: third-party code).  NOT an original header.
// Owner o55-weap-1 (tu_1051.cpp).  Evidence tags: [V] register dataflow, [I] inferred.
//
// The four entry points each load the same algorithm descriptor (relro 0x14f5c10) into the next
// free argument register and tail-call the generic routine.  Roles from the callers [I]: a hash
// context initialised with (data, length), updated, finalised into an output buffer, and a
// one-shot keyed digest used by NetCryptAndSign.  Results are never read by the callers.
#pragma once

#include <stdint.h>

void sub_0cddd60(const void* key, uint32_t keyLen, const void* data, uint32_t dataLen, void* pOut);   // 0xcddd60 [V 0x997af5]
void sub_0cddd70(void* pCtx, const void* data, uint32_t len);   // 0xcddd70 [V 0x991531]
void sub_0cddd80(void* pCtx, const void* data, uint32_t len);   // 0xcddd80 [V 0x991786]
void sub_0cddd90(void* pCtx, void* pOut);                       // 0xcddd90 [V 0x9919ac]
