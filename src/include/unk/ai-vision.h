// Shared provisional declarations for the NPC vision checks (t1ps4/src/game/ai/component/
// vision-shared.cpp, TU 221).  NOT an original header.  Owner: o55-weap-1.  Others may append;
// do not reorder.
//
// Evidence tags: [V] read/written as described (address given), [N] name from image text, [I] inferred.
#ifndef UNK_AI_VISION_H
#define UNK_AI_VISION_H

#include <stdint.h>

#include "unk/process.h"    // U8, U32
#include "unk/simd-vec.h"   // Unk_Vec4

// Capsule segment of a vision unit (0x20 bytes).  [V 0x1bed50, 0x1bf023..0x1bf09a]
struct Unk_VisionSeg
{
    Unk_Vec4 m_start;        // +0x00 [V] segment start
    float    m_radius;       // +0x10 [V] added to the sphere radius
    float    m_length;       // +0x14 [V] segment length along the unit's m_dir
    U8       pad_18[8];
};

// Cone parameters read by sub_01be920 (0x18 bytes: six floats).  [V 0x1be9eb..0x1bea67]
struct Unk_VisionCone
{
    float field_00;          // +0x00 [V]
    float field_04;          // +0x04 [V]
    float field_08;          // +0x08 [V]
    float field_0c;          // +0x0c [V]
    float field_10;          // +0x10 [V] divisor of the rotated offset's z
    float field_14;          // +0x14 [V] squared and compared with the squared distance
};

// Vision unit (0xf0 bytes), validated by 'unitHeader.Valid()' [N assert text]: magic 0xbeefbeef
// at +0xe4 and fewer than 5 spheres.  [V 0x1beea0..0x1bf1c2]
struct Unk_VisionUnit
{
    Unk_Vec4       field_00;      // +0x00 [V] eye position (sub_01be920 subtracts it) [I role]
    Unk_Vec4       field_10;      // +0x10 [V] rotation quaternion (sub_01be920 rotates by it) [I role]
    Unk_Vec4       m_dir;         // +0x20 [V] capsule axis
    float          field_30;      // +0x30 [V] cone scale for spheres with flag 1
    float          field_34;      // +0x34 [V] extra factor for spheres with flag 2
    U8             pad_38[8];
    Unk_Vec4       m_spheres[4];  // +0x40 [V] centre xyz, radius w
    U32            m_flags[4];    // +0x80 [V] per sphere: 1 use field_30, 2 multiply by field_34
    Unk_VisionSeg  m_seg;         // +0x90 [V]
    Unk_VisionCone m_coneA;       // +0xb0 [V] a hit sets the sphere's bit in both result words
    Unk_VisionCone m_coneB;       // +0xc8 [V] a hit sets it in m_bitsB only
    U8             m_count;       // +0xe0 [V] spheres in use (asserted < 5; at most 4 are tested)
    U8             pad_e1[3];
    U32            m_magic;       // +0xe4 [V] 0xbeefbeef
    U8             pad_e8[8];
};

// Input of VisionSphereCheck: count, then the units from +0x10.  [V 0x1bee54, 0x1bee6e]
struct Unk_VisionUnits
{
    U32            m_count;       // +0x00 [V]
    U32            m_resultSize;  // +0x04 [V] bytes of the result buffer, cleared by the job 0x277220 (tu_0309.cpp)
    U8             pad_08[8];
    Unk_VisionUnit m_units[1];    // +0x10 [V] m_count entries
};

// Output of VisionSphereCheck: one pair of sphere bit masks per unit from +0x04.  [V 0x1bef2a]
struct Unk_VisionResultEntry
{
    U32 m_bitsA;                  // +0x00 [V] capsule or cone A
    U32 m_bitsB;                  // +0x04 [V] capsule, cone A or cone B
};
struct Unk_VisionResult
{
    U32                   field_00;     // +0x00 not written by VisionSphereCheck
    Unk_VisionResultEntry m_units[1];   // +0x04 [V]
};

// vision-shared.cpp (TU 221).
// 0x1be920 (1058 bytes, not reconstructed): the sphere against a cone of the unit (rotated offset,
// sin/cos of the cone angles; `flag` adds a pair of _FSin calls whose results are unused).
bool sub_01be920(const Unk_VisionUnit* pUnit, const Unk_Vec4* pSphere, const Unk_VisionCone* pCone,
                 bool flag, float scale);
bool sub_01bed50(const Unk_VisionSeg* pSeg, const Unk_Vec4* pDir, const Unk_Vec4* pSphere);   // capsule test
void VisionSphereCheck(const Unk_VisionUnits* pUnits, Unk_VisionResult* pOut, bool flag);      // [N assert function name]

#endif // UNK_AI_VISION_H
