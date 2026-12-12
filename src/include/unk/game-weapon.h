// Shared provisional declarations for the game weapon processes (t1ps4/src/game/weapon/:
// process-weapon-base.cpp TU 684, processweapon.cpp TU 662).  NOT an original header.
// Owner: o55-ghud-2 (created for the callers in src/unsorted/tu_0377.cpp).  Others may append; do
// not reorder.
//
// Evidence tags: [V] read/written as described (address given), [N] name from image text, [I] inferred.
#ifndef UNK_GAME_WEAPON_H
#define UNK_GAME_WEAPON_H

#include <stdint.h>

#include "unk/process.h"   // Process, U8..U64
#include "unk/render.h"    // Unk_Vec4f

// Spawn data handed to sub_06be8f0, which stores its address as the spawn info's user data
// (+0x28 of the Unk_ProcessSpawnInfo it builds) and reads +0x50 and +0x78 itself [V 0x6be913,
// 0x6be9ae].  Field offsets are the ones tu_0377.cpp writes (0x30379b..0x30384e); the field
// widths inside 0x50..0x8c are [I] (the image writes them with merged, partly overlapping
// stores).  Roles UNRESOLVED.  Size >= 0xb5.
struct Unk_WeaponSpawnData
{
    Unk_Vec4f m_00;     // +0x00 [V] 0
    Unk_Vec4f m_10;     // +0x10 [V] {0,0,0,1}
    Unk_Vec4f m_20;     // +0x20 [V] 0
    Unk_Vec4f m_30;     // +0x30 [V] {0,0,0,1}
    U64       m_40;     // +0x40 [V] 0
    U32       m_48;     // +0x48 [V] 0
    U32       pad_4c;
    U64       m_50;     // +0x50 [V] 0 (read by sub_06be8f0 as a dword)
    U32       m_58;     // +0x58 [V] 0
    U32       m_5c;     // +0x5c [V] string id [I]
    U32       m_60;     // +0x60 [V] 0
    U8        m_64;     // +0x64 [V] 0
    U8        m_65;     // +0x65 [V] attach slot, g_115ae20 (0xff) [I]
    U8        pad_66[2];
    U64       m_68;     // +0x68 [V] 0
    U32       m_70;     // +0x70 [V] 0
    U8        m_74;     // +0x74 [V] 0
    U8        pad_75[3];
    U32       m_78;     // +0x78 [V] weapon id [I] (read by sub_06be8f0, looked up by sub_0bbdbf0)
    I32       m_7c;     // +0x7c [V] -1
    U64       m_80;     // +0x80 [V] 0
    U32       m_88;     // +0x88 [V] 0
    U8        m_8c;     // +0x8c [V] 0
    U8        pad_8d[3];
    Unk_Vec4f m_90;     // +0x90 [V] 0
    U16       m_a0;     // +0xa0 [V] 0
    U8        m_a2;     // +0xa2 [V] 0xff
    U8        pad_a3;
    U32       m_a4[4];  // +0xa4 [V] {0xffffffff, 0xffffffff, 0, 0}
    U8        m_b4;     // +0xb4 [V] 0
};

// process-weapon-base.cpp (TU 684)
Process* sub_06be8f0(Unk_WeaponSpawnData* pData);   // 0x6be8f0 spawn a weapon process (SpawnProcess result) [V]
void     sub_06c2310(Process* pWeapon, U8 v);         // 0x6c2310 byte +0x712 = v unless v == 0xff [V]

// processweapon.cpp (TU 662)
void     sub_067d220(Process* pWeapon);               // 0x67d220 UNRESOLVED (reads +0x712, LookupPointerOrDefault)

// process-mine.cpp (TU 675) and melee-weapon.cpp (TU 686), not reconstructed; appended by
// o55-gmisc-3 for serial-save-data.cpp (TU 688).  Class names [N type records: ProcessMine
// vt 0x14d0560 size 0xf60, MeleeWeapon vt 0x14d5db8 size 0x880]; free-function form until the
// classes are declared.  Prototypes from the TU 688 call sites [V 0x6d07bf..0x6d07f4,
// 0x6d0b0a..0x6d0b2d]; roles [I].
class ProcessMine;
class MeleeWeapon;
ProcessMine* sub_06a1fb0(Process* p);                         // checked downcast (type record g_160fad0)
bool         sub_06a2550(ProcessMine* p, bool b);              // write the serial-save record (TU 688 passes false)
void         sub_06a29d0(StringId32 levelId, const U8* pData);   // restore from a record (asserts pData)
MeleeWeapon* sub_06c93e0(Process* p);                         // checked downcast (type record g_16106d0)
bool         sub_06ca1c0(MeleeWeapon* p, bool b);              // write the serial-save record
void         sub_06cb7a0(StringId32 levelId, const U8* pData);   // restore from a record (asserts pData)

// ---------------------------------------------------------------------------
// dropped-weapon-limiter.cpp (TU 664).  Appended by o55-weap-1.
// Keeps at most kMaxDroppedWeapons (32) handles of dropped weapon processes; adding the 33rd
// kills the oldest.  Member names from the asserts ('m_numWeapons', 'kMaxDroppedWeapons')
// [N]; class name UNRESOLVED (no type record; the file name suggests DroppedWeaponLimiter).
// One instance, g_160e7d0 (constructed by the static initialiser 0x6882e0).  [V]
// ---------------------------------------------------------------------------
struct Unk_687ab0
{
    enum { kMaxDroppedWeapons = 32 };                    // [N assert text] [V 0x687e8b]
    Unk_ProcessHandle m_weapons[kMaxDroppedWeapons];     // +0x000 [V] oldest first
    U32               m_numWeapons;                      // +0x200 [N 'm_numWeapons']

    Unk_687ab0();                                        // 0x687ab0
    void RemoveWeapon(U32 index);                        // 0x687d30 [N assert function name]
    I32  sub_0687ed0(Unk_ProcessHandle h) const;         // 0x687ed0 index of h, -1 when absent
    void sub_0687f10();                                  // 0x687f10 drop dead handles
    void sub_0687f80(Unk_ProcessHandle h);               // 0x687f80 drop dead handles, then remove h
    void AddWeapon(Unk_ProcessHandle h);                 // 0x688050 [N assert function name]
};
extern Unk_687ab0 g_160e7d0;

// ---- render-74: process-weapon-base.cpp (TU 684) 0x6bf0a0, not reconstructed: looks id up through
// sub_0bbdbf0 in the table g_1610348 and returns the found record's +0x78 pointer, or NULL [V].
void* sub_06bf0a0(uint32_t id);
// ---- end render-74 ----

// ---- render-72: process-weapon-base.cpp (TU 684) 0x6c49b0, not reconstructed: tail-calls
// 0x6c48a0(p +0x6e4, p +0x700, b), which returns a 32-bit word (eax = r12d) [V].  Called by TU 617.
uint32_t sub_06c49b0(void* pWeapon, bool b);
// ---- end render-72 ----

// ---- render-81: callees of TU 611 0x618f30 (src/unsorted/tu_0611.cpp), not reconstructed ----
// melee-weapon.cpp (TU 686): 0x6c93a0 is the same checked downcast as sub_06c93e0 (type record
// g_16106d0) [V]; 0x6c97c0 returns *(u32*)sub_06c10b0(p); 0x6c97d0 returns 0 when u16 +0x710 is 0,
// else +0x86c plus sub_06c10b0(p) +4 [V].  MeleeWeapon slots +0x740 / +0x748 (0x6cba70 / 0x6cba80)
// return u32 +0x864 / +0x868 [V vtable 0x14d5dc8].
MeleeWeapon* sub_06c93a0(Process* p);       // 0x6c93a0
uint32_t     sub_06c97c0(MeleeWeapon* p);   // 0x6c97c0
int32_t      sub_06c97d0(MeleeWeapon* p);   // 0x6c97d0
// weapon-pickup.cpp (TU 660) 0x6755c0: checked downcast (type record g_160e138) [V].
Process*     sub_06755c0(Process* p);       // 0x6755c0
// process-weapon-base.cpp (TU 684) 0x6bf2a0: sub_06bee50(id), then sub_0bc4820(that, id), and
// returns the found record's +8 pointer or NULL [V].
void*        sub_06bf2a0(uint32_t id);      // 0x6bf2a0
// ---- end render-81 ----

#endif // UNK_GAME_WEAPON_H
