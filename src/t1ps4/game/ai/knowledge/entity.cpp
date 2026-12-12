// t1ps4/src/game/ai/knowledge/entity.cpp (TU 248, 0x20a550..0x212b95, 87 functions; see the list of
// reconstructed functions below).  Reconstruction by o55-gai-10.  Path from the assert of
// GetLikelyPositionPs (0x20cc60, 'c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/knowledge/entity.cpp').
//
// An entity known to an NPC (an element of the knowledge's entity list, unk/game-ai.h
// Unk_AiEntity).  The struct in the header declares only what its callers prove, so the members
// this file touches are reached by offset (EN_AT below).  Offsets [V]:
//   +0x5c   three frame stamps (index 0..2; index -1 means the latest of 1 and 2)
//   +0x90   likely position (copied to +0xa0 when read)
//   +0x15c  two frame stamps (0xc0000000 = never), +0x164 a frame stamp
//   +0x1b0  three frame stamps, valid only when bit 7 of byte +0x1e4 is set; +0x1e0 a float
//   +0x1f8  a flag mask (set / tested by whole masks)
//   +0x1fc  a bit-field word: bit 8 'm_likelyPositionValid' [N], bit 11 tested in the assert
//           'pEntity->IsValid()' (avoid-skill.cpp), bits 14, 15, 16 cleared / set by 0x20c310
// Frame stamps are Unk_AiFrame values (1/300 s); 0xc0000000 is "never" (negative infinity).
//
// Names with image evidence: GetLikelyPositionPs (assert function name of 0x20cc60).  The source
// keeps the placeholder names already used by the callers' declarations in unk/game-ai.h.
//
// UNRESOLVED: the class name (the assert texts give only method names), the roles of the stamp
// arrays and of the flag bits.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"
#include "unk/simd-vec.h"
#include "unk/process.h"         // Unk_Event, g_17697c0, Unk_ProcessFromHandle, GetProcessDeltaTime
#include "unk/startup.h"         // g_156a480
#include "unk/bound-frame.h"     // BoundFrame, Locator, UnkQ_Rotate
#include "unk/game-object.h"     // Character, NdLocatableObject, sub_07be670, sub_07e0050, sub_0acf4e0
#include "unk/ai-controller.h"   // Unk_NavCharacter, sub_08725d0
#include "unk/ai-coordinator.h"  // Unk_ProcessFromHandleNoCheck
#include "unk/game-ai.h"         // Unk_AiEntity, Unk_AiFrame, GetEntityByGuid

#define ENTITY_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/ai/knowledge/entity.cpp"

// Members of the entity by offset (see the file header).
#define EN_AT(T, pEn, off)  (*(T*)((U8*)(pEn) + (off)))
#define EN_CAT(T, pEn, off) (*(const T*)((const U8*)(pEn) + (off)))

static const I32 kFrameNever = (I32)0xc0000000;   // [V] "never" stamp

// The mask at +0x1f8 and the bit-field word at +0x1fc (only this file's view; bits named by
// their offset).  The word is a 32-bit unit (0x20c310 reads and writes it as one dword). [V]
struct Unk_AiEntityBits
{
    U32 m_mask;                      // +0x1f8 set / tested by whole masks (0x20bc60, 0x20beb0)
    U32 bits_00 : 4;                 // +0x1fc bits 0..3, tested together (0x20bf60, 0x20c010)
    U32 bits_04 : 4;                 // bits 4..7, cleared together (0x20dbc0)
    U32 m_likelyPositionValid : 1;   // bit 8  [N] assert text in GetLikelyPositionPs
    U32 bit_09 : 1;                  // bit 9
    U32 m_hasGameObject : 1;         // bit 10 [N] assert text in InformOfProcessChange
    U32 bit_0b : 1;                  // bit 11 tested by sub_020aed0 ('pEntity->IsValid()')
    U32 bit_0c : 1;                  // bit 12
    U32 bit_0d : 1;                  // bit 13
    U32 bit_0e : 1;                  // bit 14
    U32 bit_0f : 1;                  // bit 15
    U32 bit_10 : 1;                  // bit 16
    U32 bit_11 : 1;                  // bit 17
    U32 bit_12 : 1;                  // bit 18
    U32 bits_13 : 2;                 // bits 19, 20 (not touched here)
    U32 bit_15 : 1;                  // bit 21
    U32 bits_16 : 3;                 // bits 22..24 (not touched here)
    U32 bit_19 : 1;                  // bit 25
    U32 bits_1a : 6;
};
static inline Unk_AiEntityBits& EnBits(Unk_AiEntity* p)             { return EN_AT(Unk_AiEntityBits, p, 0x1f8); }
static inline const Unk_AiEntityBits& EnBits(const Unk_AiEntity* p) { return EN_CAT(Unk_AiEntityBits, p, 0x1f8); }

// The byte at +0x1e4. [V 0x20c402, 0x20ca10]
struct Unk_AiEntityByte1e4
{
    U8 bits_0 : 3;
    U8 field_3 : 4;    // bits 3..6, set to 1 by 0x20c350
    U8 m_valid : 1;    // bit 7: the stamps +0x1b0 and the float +0x1e0 are valid [I]
};
static inline Unk_AiEntityByte1e4& EnByte1e4(Unk_AiEntity* p)             { return EN_AT(Unk_AiEntityByte1e4, p, 0x1e4); }
static inline const Unk_AiEntityByte1e4& EnByte1e4(const Unk_AiEntity* p) { return EN_CAT(Unk_AiEntityByte1e4, p, 0x1e4); }

// "Never" stamp. [V]
static inline Unk_AiFrame Unk_FrameNever()
{
    Unk_AiFrame f;
    f.m_value = kFrameNever;
    return f;
}

// Latest of two stamps; ties keep the first operand. [V cmovg / cmovge order]
static inline I32 Unk_FrameMax(I32 a, I32 b)
{
    return b <= a ? a : b;
}

// Noise slots: eight at +0xc0 (0x10 bytes each). [V 0x20ba50, 0x20bc70, 0x20a960]
struct Unk_AiEntitySlot
{
    U32   m_used;    // +0x0 0 = free
    I32   m_id;      // +0x4 -1 after initialisation
    I32   m_frame;   // +0x8 stamp
    float m_value;   // +0xc clamped to [0, 1]
};

// Statics of the TU, set by the static initialiser 0x212b30 (all accessed rip-relative, so
// internal).  Types [I]: the initialiser stores plain words and vectors.
static U32         s_1586a20;   // 0, copied to +0x20 by sub_020a960
static Unk_AiFrame s_1586a24;   // 150; UNRESOLVED use (functions not reconstructed)
static Unk_AiFrame s_1586a28;   // 300; UNRESOLVED use
static Unk_AiFrame s_1586a2c;   // 300; UNRESOLVED use
static Unk_Vec4    s_1586a30;   // 0.01 splatted; compared with a squared distance (sub_020d8b0)
static Unk_Vec4    s_1586a40;   // 0.01 splatted; UNRESOLVED use
static Unk_Vec4    s_1586a50;   // 0.2 splatted; compared by sub_020ccd0
struct Unk_AiEntityLock         // UNRESOLVED: a lock word (atomic store of 0) and a cleared +0x10
{
    volatile I64 m_lock;   // +0x00
    I64          pad_08;
    I64          field_10; // +0x10
};
static Unk_AiEntityLock s_1586a60;

// a.yzx * b - a * b.yzx, rotated back (cross product a x b). [V 0x20cbaa]
static inline __m128 Unk_Cross(__m128 a, __m128 b)
{
    __m128 t = _mm_sub_ps(_mm_mul_ps(_mm_permute_ps(a, 9), b), _mm_mul_ps(a, _mm_permute_ps(b, 9)));
    return _mm_permute_ps(t, 9);
}

// |dot(side, +0xb0)| splatted, `side` = normalised (dir x (0,1,0)) with dir = normalised
// (local position of the +0x10 process - likely position).  Inlined by 0x20ca70 / 0x20ccd0; the
// handle is read unchecked.  [V]
static inline __m128 Unk_EntitySideDot(const Unk_AiEntity* pEntity)
{
    Process* p = Unk_ProcessFromHandleNoCheck(pEntity->field_10.m_pRec);
    __m128 procPos = static_cast<NdLocatableObject*>(p)->m_boundFrame.m_loc.m_pos.m;
    Unk_Vec4 likely = sub_020cc60(pEntity);
    __m128 d = _mm_sub_ps(procPos, likely.m);
    __m128 dir = UnkV_NormalizeOr(d, UnkV_Dot3(d, d), _mm_setzero_ps());
    __m128 side = Unk_Cross(dir, _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f));
    side = UnkV_NormalizeOr(side, UnkV_Dot3(side, side), _mm_setzero_ps());
    return UnkV_Abs(UnkV_Dot3(side, EN_CAT(Unk_Vec4, pEntity, 0xb0).m));
}

// Moves `cur` toward `target` by at most `maxStep` (negative steps count as 0). [V 0x20c1c4]
static inline float Unk_SeekLinear(float cur, float target, float maxStep)
{
    float step = maxStep > 0.0f ? maxStep : 0.0f;
    float diff = target - cur;
    if (0.0f > diff)
        step = diff > -step ? diff : -step;
    else
        step = diff < step ? diff : step;
    return cur + step;
}

// @func 0x0020a960
// Initialises an entity (constructor-like [I]; callers knowledge.cpp 0x219f20, 0x21b5b0 and
// CreateEntity).  Bits 28..31 of +0x1fc are kept; the floats +0xcc of the noise slots are not
// written.  +0x20 is copied from the .bss word g_1586a20.
void sub_020a960(Unk_AiEntity* pEntity)
{
    pEntity->field_10.m_pRec = NULL;
    pEntity->field_10.m_id = 0;
    EN_AT(U32, pEntity, 0x20) = s_1586a20;
    EN_AT(I32, pEntity, 0x24) = kFrameNever;
    EN_AT(I32, pEntity, 0x28) = kFrameNever;
    EN_AT(I32, pEntity, 0x2c) = kFrameNever;
    pEntity->field_38.m_pRec = NULL;
    pEntity->field_38.m_id = 0;
    pEntity->field_48 = 0;
    EN_AT(float, pEntity, 0x4c) = 0.0f;
    EN_AT(I32, pEntity, 0x50) = 0;
    EN_AT(I32, pEntity, 0x54) = kFrameNever;
    EN_AT(I32, pEntity, 0x58) = 0;
    EN_AT(I32, pEntity, 0x5c) = kFrameNever;
    EN_AT(I32, pEntity, 0x60) = kFrameNever;
    EN_AT(I32, pEntity, 0x64) = kFrameNever;
    EN_AT(float, pEntity, 0x68) = 1.7f;
    EN_AT(float, pEntity, 0x6c) = 0.0f;
    EN_AT(I32, pEntity, 0x70) = 0;
    EN_AT(I32, pEntity, 0x74) = kFrameNever;
    EN_AT(I32, pEntity, 0x78) = kFrameNever;
    EN_AT(I32, pEntity, 0x7c) = kFrameNever;
    EN_AT(I32, pEntity, 0x80) = kFrameNever;
    EN_AT(I32, pEntity, 0x84) = kFrameNever;
    EN_AT(I32, pEntity, 0x88) = kFrameNever;
    EN_AT(Unk_Vec4, pEntity, 0x90) = Unk_Vec4(_mm_setzero_ps());
    EN_AT(Unk_Vec4, pEntity, 0xa0) = Unk_Vec4(_mm_setzero_ps());
    EN_AT(Unk_Vec4, pEntity, 0xb0) = Unk_Vec4(_mm_setzero_ps());
    Unk_AiEntitySlot* pSlots = &EN_AT(Unk_AiEntitySlot, pEntity, 0xc0);
    for (I32 i = 0; i < 8; i++) {
        pSlots[i].m_used = 0;
        pSlots[i].m_id = -1;
        pSlots[i].m_frame = 0;
    }
    EN_AT(Unk_Vec4, pEntity, 0x140) = Unk_Vec4(_mm_setzero_ps());
    EN_AT(I32, pEntity, 0x150) = kFrameNever;
    EN_AT(I32, pEntity, 0x154) = kFrameNever;
    EN_AT(I32, pEntity, 0x158) = kFrameNever;
    EN_AT(I32, pEntity, 0x15c) = kFrameNever;
    EN_AT(I32, pEntity, 0x160) = kFrameNever;
    EN_AT(I32, pEntity, 0x164) = kFrameNever;
    EN_AT(I32, pEntity, 0x168) = kFrameNever;
    EN_AT(I32, pEntity, 0x16c) = kFrameNever;
    EN_AT(I32, pEntity, 0x170) = kFrameNever;
    EN_AT(I32, pEntity, 0x174) = 0;
    EN_AT(I32, pEntity, 0x178) = 0;
    EN_AT(float, pEntity, 0x17c) = -1.0f;
    EN_AT(float, pEntity, 0x180) = -1.0f;
    EN_AT(Unk_ProcessHandle, pEntity, 0x188).m_pRec = NULL;
    EN_AT(Unk_ProcessHandle, pEntity, 0x188).m_id = 0;
    EN_AT(Unk_ProcessHandle, pEntity, 0x198).m_pRec = NULL;
    EN_AT(Unk_ProcessHandle, pEntity, 0x198).m_id = 0;
    EN_AT(I32, pEntity, 0x1b0) = kFrameNever;
    EN_AT(I32, pEntity, 0x1b4) = kFrameNever;
    EN_AT(I32, pEntity, 0x1b8) = kFrameNever;
    EN_AT(I32, pEntity, 0x1bc) = kFrameNever;
    EN_AT(U8, pEntity, 0x1e4) = 0;
    EN_AT(float, pEntity, 0x1e0) = 3.4028234663852886e+38f;   // FLT_MAX
    EN_AT(I32, pEntity, 0x1c0) = kFrameNever;
    EnBits(pEntity).m_mask = 0;
    EN_AT(U32, pEntity, 0x1fc) &= 0xf0000000;   // every bit-field of the word below bit 28
}

// @func 0x0020ae90
Unk_AiFrame sub_020ae90()
{
    Unk_AiFrame now;
    now.m_value = g_156a480->field_58;
    return now;
}

// @func 0x0020aeb0
// Called for every entity by knowledge.cpp 0x21a520 with the relocation arguments the knowledge
// itself uses for its own pointers (delta, lo, hi); the entity relocates nothing. [V]
void sub_020aeb0(Unk_AiEntity* pEntity, ptrdiff_t delta, const void* lo, const void* hi)
{
}

// @func 0x0020aec0
// UNRESOLVED: no callers or references found; returns the empty string.
const char* sub_020aec0()
{
    return "";
}

// @func 0x0020aed0
bool sub_020aed0(const Unk_AiEntity* pEntity)
{
    return EnBits(pEntity).bit_0b;
}

// @func 0x0020b3c0
Unk_AiFrame sub_020b3c0(const Unk_AiEntity* pEntity, I32 index)
{
    const Unk_AiFrame* stamps = &EN_CAT(Unk_AiFrame, pEntity, 0x5c);
    Unk_AiFrame r;
    if (index != -1) {
        r = stamps[index];
        return r;
    }
    r.m_value = kFrameNever;
    r.m_value = Unk_FrameMax(stamps[2].m_value, r.m_value);
    r.m_value = Unk_FrameMax(stamps[1].m_value, r.m_value);
    return r;
}

// @func 0x0020b6c0
// A position in the space of the entity's process (+0x10 handle) brought to world space (its
// parent space's rotation and translation); unchanged without the process.
Unk_Vec4 sub_020b6c0(const Unk_AiEntity* pEntity, const Unk_Vec4& pos)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    if (p == NULL)
        return pos;
    const Locator* pSpace = static_cast<NdLocatableObject*>(p)->m_boundFrame.GetParentSpace();
    return Unk_Vec4(_mm_add_ps(UnkQ_Rotate(pSpace->m_rot.m, pos.m), pSpace->m_pos.m));
}

// @func 0x0020b7e0
// The same for a direction (rotation only).
Unk_Vec4 sub_020b7e0(const Unk_AiEntity* pEntity, const Unk_Vec4& dir)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    if (p == NULL)
        return dir;
    const Locator* pSpace = static_cast<NdLocatableObject*>(p)->m_boundFrame.GetParentSpace();
    return Unk_Vec4(UnkQ_Rotate(pSpace->m_rot.m, dir.m));
}

// @func 0x0020b8f0
// The entity whose guid is the event's first parameter (the empty value without parameters).
Unk_AiEntity* sub_020b8f0(Character* pNpc, const Unk_Event* pEvent)
{
    const Unk_BoxedValue& param = pEvent->m_numParams > 0 ? pEvent->m_params[0] : g_17697c0;
    return GetEntityByGuid(Unk_NpcKnowledge(pNpc), (U32)param.m_value);
}

// @func 0x0020ba50
// Records a noise (caller: the noise-stimulus handler 0x210e30) in the first unused slot of the
// eight at +0xc0, or else in the one with the oldest stamp.  If every slot is used and no stamp
// is older than `now`, the index stays -1 and the record lands in the 16 bytes before the array
// (+0xb0): original behaviour, kept.  The value is clamped to [0, 1]; mask bit 0x40.
void sub_020ba50(Unk_AiEntity* pEntity, U32 used, I32 id, Unk_AiFrame now, float value)
{
    Unk_AiEntitySlot* pSlots = &EN_AT(Unk_AiEntitySlot, pEntity, 0xc0);
    I64 index;
    I32 oldestAge = 0;
    I64 oldest = -1;
    for (index = 0; index < 8; index++) {
        if (pSlots[index].m_used == 0)
            break;
        I32 age = now.m_value - pSlots[index].m_frame;
        if (age > oldestAge) {
            oldestAge = age;
            oldest = index;
        }
    }
    if (index == 8)
        index = oldest;
    pSlots[index].m_used = used;
    pSlots[index].m_id = id;
    pSlots[index].m_frame = now.m_value;
    float clamped = 0.0f <= value ? value : 0.0f;
    pSlots[index].m_value = value <= 1.0f ? clamped : 1.0f;
    EnBits(pEntity).m_mask |= 0x40;
}

// @func 0x0020bc60
void sub_020bc60(Unk_AiEntity* pEntity, U32 mask)
{
    EnBits(pEntity).m_mask |= mask;
}

// @func 0x0020bc70
// A slot (any, for id -1, else one with that id) stamped at most `window` ago with a value of at
// least `minValue`.  The used word of the slots is not tested.
bool sub_020bc70(const Unk_AiEntity* pEntity, Unk_AiFrame window, I32 id, float minValue)
{
    const Unk_AiEntitySlot* pSlots = &EN_CAT(Unk_AiEntitySlot, pEntity, 0xc0);
    I32 now = sub_020ae90().m_value;
    if (id == -1) {
        for (I32 i = 0; i < 8; i++) {
            if (now - pSlots[i].m_frame <= window.m_value && pSlots[i].m_value >= minValue)
                return true;
        }
    } else {
        for (I32 i = 0; i < 8; i++) {
            if (pSlots[i].m_id == id && now - pSlots[i].m_frame <= window.m_value &&
                pSlots[i].m_value >= minValue)
                return true;
        }
    }
    return false;
}

// @func 0x0020beb0
bool sub_020beb0(const Unk_AiEntity* pEntity, U32 mask)
{
    return (EnBits(pEntity).m_mask & mask) != 0;
}

// @func 0x0020bec0
bool sub_020bec0(const Unk_AiEntity* pEntity)
{
    return EnBits(pEntity).m_mask != 0;
}

// @func 0x0020bed0
// The entity is the current target entity of its own process (an NPC; sub_009c740).
bool sub_020bed0(const Unk_AiEntity* pEntity)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    return sub_009c740(static_cast<Character*>(p)) == pEntity;
}

// @func 0x0020bf60
// UNRESOLVED: no callers found.  Slot +0x750 of the character of the +0x38 handle when bits 0..3
// of +0x1fc are not all clear, else 0.
U32 sub_020bf60(const Unk_AiEntity* pEntity)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_38.m_pRec, pEntity->field_38.m_id);
    Character* pChar = (Character*)sub_07be670(p);
    if (pChar == NULL || EnBits(pEntity).bits_00 == 0)
        return 0;
    return pChar->vf_750();
}

// @func 0x0020c010
// sub_07c2770 of the character of the +0x38 handle, given `pObj`'s draw-control sphere with the
// w lane (radius [I]) doubled; false without a character, a draw control, or with bits 0..3 of
// +0x1fc clear.
bool sub_020c010(const Unk_AiEntity* pEntity, Process* pObj)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_38.m_pRec, pEntity->field_38.m_id);
    Character* pChar = (Character*)sub_07be670(p);
    void* pDrawControl = pObj ? sub_07e0050(pObj) : NULL;
    if (pDrawControl == NULL || pChar == NULL || EnBits(pEntity).bits_00 == 0)
        return false;
    __m128 s = ((const Unk_Vec4*)sub_0acf4e0(pDrawControl))->m;
    __m128 w = UnkV_Splat3(s);
    Unk_Vec4 sphere(_mm_blend_ps(s, _mm_add_ps(w, w), 8));
    return (U8)sub_07c2770(pChar, (U64)&sphere) != 0;
}

// @func 0x0020c110
bool sub_020c110(const Unk_AiEntity* pEntity)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    Unk_AiFrame limit;
    limit.m_value = 0x1194;   // 15 s
    return !sub_00bae10(static_cast<Character*>(p), limit);
}

// @func 0x0020c1b0
void sub_020c1b0(Unk_AiEntity* pEntity, bool b)
{
    EN_AT(float, pEntity, 0x4c) = 1.0f;
    float dt = GetProcessDeltaTime();
    EN_AT(float, pEntity, 0x4c) = Unk_SeekLinear(EN_AT(float, pEntity, 0x4c), 1.0f, dt);
    if (EN_AT(float, pEntity, 0x4c) == 1.0f) {
        if (!EnBits(pEntity).bit_0e) {
            EnBits(pEntity).bit_0f = 1;
            EN_AT(Unk_AiFrame, pEntity, 0x164) = sub_020ae90();
        }
        EnBits(pEntity).bit_0e = 1;
        EnBits(pEntity).bit_11 = 0;
        EnBits(pEntity).bit_12 = 0;
    }
    EnBits(pEntity).bit_10 = b;
}

// @func 0x0020c270
// UNRESOLVED: no callers found.  sub_020c1b0 without the reset of +0x4c and without bit 16.
void sub_020c270(Unk_AiEntity* pEntity)
{
    float dt = GetProcessDeltaTime();
    EN_AT(float, pEntity, 0x4c) = Unk_SeekLinear(EN_AT(float, pEntity, 0x4c), 1.0f, dt);
    if (EN_AT(float, pEntity, 0x4c) == 1.0f) {
        if (!EnBits(pEntity).bit_0e) {
            EnBits(pEntity).bit_0f = 1;
            EN_AT(Unk_AiFrame, pEntity, 0x164) = sub_020ae90();
        }
        EnBits(pEntity).bit_0e = 1;
        EnBits(pEntity).bit_11 = 0;
        EnBits(pEntity).bit_12 = 0;
    }
}

// @func 0x0020c310
void sub_020c310(Unk_AiEntity* pEntity)
{
    EN_AT(float, pEntity, 0x4c) = 0.0f;
    if (EnBits(pEntity).bit_0e) {
        EnBits(pEntity).bit_0f = 1;
        EN_AT(Unk_AiFrame, pEntity, 0x164) = sub_020ae90();
    }
    EnBits(pEntity).bit_0e = 0;
    EnBits(pEntity).bit_10 = 0;
}

// @func 0x0020c350
// Records the world position of the +0x38 process at +0x1d0 and the current frame at +0x1b4.
// The process is used without a NULL test (original behaviour: a gone process reads the bound
// frame at address 0xd0).
void sub_020c350(Unk_AiEntity* pEntity)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_38.m_pRec, pEntity->field_38.m_id);
    // The bound frame address is formed as p + 0xd0 even for NULL (the original keeps the NULL
    // result); integer arithmetic keeps the compiler from deleting the handle checks as UB.
    BoundFrame* pFrame = (BoundFrame*)((uintptr_t)p + offsetof(NdLocatableObject, m_boundFrame));
    EN_AT(Unk_Vec4, pEntity, 0x1d0) = pFrame->GetLocatorWs().m_pos;
    EN_AT(Unk_AiFrame, pEntity, 0x1b4) = sub_020ae90();
    EnByte1e4(pEntity).field_3 = 1;
}

// @func 0x0020c870
// 3 for kind 5; 0 when the +0x38 process is gone; else the faction relation of the +0x10 and
// +0x38 processes' factions (NdGameObject +0x178): 1 friendly (sub_07ce520), else 2 | enemy
// (sub_07ce550).  The second and third handle reads are unchecked (as in the original).
I32 sub_020c870(const Unk_AiEntity* pEntity)
{
    if (pEntity->field_48 == 5)
        return 3;
    if (Unk_ProcessFromHandle(pEntity->field_38.m_pRec, pEntity->field_38.m_id) == NULL)
        return 0;
    U8 factionA = static_cast<NdGameObject*>(Unk_ProcessFromHandleNoCheck(pEntity->field_10.m_pRec))->field_178;
    U8 factionB = static_cast<NdGameObject*>(Unk_ProcessFromHandleNoCheck(pEntity->field_38.m_pRec))->field_178;
    if (g_1645f10.sub_07ce520(factionA, factionB))
        return 1;
    return g_1645f10.sub_07ce550(factionA, factionB) | 2;
}

// @func 0x0020c9f0
Unk_AiFrame sub_020c9f0(const Unk_AiEntity* pEntity, Unk_AiFrame stamp)
{
    Unk_AiFrame age;
    age.m_value = sub_020ae90().m_value - stamp.m_value;
    return age;
}

// @func 0x0020ca10
Unk_AiFrame sub_020ca10(const Unk_AiEntity* pEntity, I32 index)
{
    Unk_AiFrame r;
    if (!EnByte1e4(pEntity).m_valid) {
        r.m_value = kFrameNever;
        return r;
    }
    const Unk_AiFrame* stamps = &EN_CAT(Unk_AiFrame, pEntity, 0x1b0);
    if (index != -1) {
        r = stamps[index];
        return r;
    }
    r.m_value = kFrameNever;
    r.m_value = Unk_FrameMax(stamps[2].m_value, r.m_value);
    r.m_value = Unk_FrameMax(stamps[1].m_value, r.m_value);
    return r;
}

// @func 0x0020ca70
// UNRESOLVED: no callers found.  |+0xb0 . side| (splatted), `side` being the unit horizontal
// perpendicular of the direction from the likely position to the entity process's local position.
Unk_Vec4 sub_020ca70(const Unk_AiEntity* pEntity)
{
    return Unk_Vec4(Unk_EntitySideDot(pEntity));
}

// @func 0x0020cc60
// GetLikelyPositionPs [N assert function name].  Also stores the position at +0xa0 (a member
// the const method writes: mutable in the original [I]).
Unk_Vec4 sub_020cc60(const Unk_AiEntity* pEntity)
{
    RECON_ASSERT(EnBits(pEntity).m_likelyPositionValid, "m_likelyPositionValid", ENTITY_FILE,
                 "GetLikelyPositionPs", 0x896);
    Unk_Vec4 pos = EN_CAT(Unk_Vec4, pEntity, 0x90);
    EN_AT(Unk_Vec4, (Unk_AiEntity*)pEntity, 0xa0) = pos;
    return pos;
}

// @func 0x0020ccd0
// Caller sub_020ddd0.  Sets bit 17 of +0x1fc when the latest of the stamps +0x5c / +0x64 is older
// than `limit`, or when it is at least 301 frames old, +0x6c exceeds g_151a1c4 and the side
// component (as sub_020ca70) exceeds g_1586a50 in every lane.  A "never" stamp has age 0.
void sub_020ccd0(Unk_AiEntity* pEntity, Unk_AiFrame limit)
{
    I32 latest = EN_AT(I32, pEntity, 0x5c);
    if (EN_AT(I32, pEntity, 0x64) >= latest)
        latest = EN_AT(I32, pEntity, 0x64);
    I32 age = 0;
    if (latest != kFrameNever)
        age = sub_020ae90().m_value - latest;
    if (age <= limit.m_value) {
        if (age < 0x12d)
            return;
        if (!(EN_AT(float, pEntity, 0x6c) > g_151a1c4))
            return;
        if (_mm_movemask_ps(_mm_cmplt_ps(s_1586a50.m, Unk_EntitySideDot(pEntity))) != 0xf)
            return;
    }
    EnBits(pEntity).bit_11 = 1;
}

// @func 0x0020d050
void sub_020d050(Unk_AiEntity* pEntity)
{
    EN_AT(Unk_AiFrame, pEntity, 0x160) = Unk_FrameNever();
    EN_AT(Unk_AiFrame, pEntity, 0x15c) = Unk_FrameNever();
}

// @func 0x0020d070
Unk_AiFrame sub_020d070(const Unk_AiEntity* pEntity, I32 index)
{
    return (&EN_CAT(Unk_AiFrame, pEntity, 0x15c))[index];
}

// @func 0x0020d080
// 1 when the stamp +0x160 is at most `limit` old, else 0 when +0x15c is, else -1.
I32 sub_020d080(const Unk_AiEntity* pEntity, Unk_AiFrame limit)
{
    I32 now = sub_020ae90().m_value;
    if (now - EN_CAT(I32, pEntity, 0x160) <= limit.m_value)
        return 1;
    if (now - EN_CAT(I32, pEntity, 0x15c) <= limit.m_value)
        return 0;
    return -1;
}

// @func 0x0020d0c0
bool sub_020d0c0(const Unk_AiEntity* pEntity, I32 index, Unk_AiFrame limit)
{
    Unk_AiFrame stamp = sub_020b3c0(pEntity, index);
    return sub_020ae90().m_value - stamp.m_value <= limit.m_value;
}

// @func 0x0020d100
bool sub_020d100(const Unk_AiEntity* pEntity)
{
    Unk_AiFrame stamp = sub_020b3c0(pEntity, -1);
    return sub_020ae90().m_value - stamp.m_value < 0x4c;
}

// @func 0x0020d130
float sub_020d130(const Unk_AiEntity* pEntity)
{
    if (!EnByte1e4(pEntity).m_valid)
        return 3.4028234663852886e+38f;   // FLT_MAX [V 0x10b3e48]
    return EN_CAT(float, pEntity, 0x1e0);
}

// @func 0x0020d550
bool sub_020d550(const Unk_AiEntity* pEntity)
{
    return sub_020b3c0(pEntity, -1).m_value != kFrameNever;
}

// @func 0x0020d580
// UNRESOLVED: no out-of-line callers found (inlined into sub_020d840).  Sets bit 21 of +0x1fc;
// on a change also stamps +0x158 and sets mask bit 0x80.
void sub_020d580(Unk_AiEntity* pEntity, bool b)
{
    if (EnBits(pEntity).bit_15 != b) {
        EnBits(pEntity).bit_15 = b;
        EN_AT(Unk_AiFrame, pEntity, 0x158) = sub_020ae90();
        EnBits(pEntity).m_mask |= 0x80;
    }
}

// @func 0x0020d5d0
// Takes the position and handle of the process `p` (called by the three stimulus handlers):
// world position at +0x200; when the +0x38 handle no longer names a live process it becomes
// p's handle, bit 10 of +0x1fc is set and, for a NavCharacter, +0x68 receives the eye height
// (sub_08725d0, lowered by 0.7 for kind 9).
void sub_020d5d0(Unk_AiEntity* pEntity, Process* p)
{
    if (p == NULL)
        return;
    EN_AT(Unk_Vec4, pEntity, 0x200) = static_cast<NdLocatableObject*>(p)->m_boundFrame.GetLocatorWs().m_pos;
    Unk_ProcessHandle& h = EN_AT(Unk_ProcessHandle, pEntity, 0x38);
    if (h.m_pRec != NULL && h.m_id != 0 && h.m_pRec->m_pProcess != NULL && h.m_pRec->m_pProcess->field_8c == h.m_id)
        return;
    h.m_pRec = p->m_pHandle;
    h.m_id = p->field_8c;
    EnBits(pEntity).m_hasGameObject = 1;
    if (!Unk_TypeRecordIsA(p->field_38, g_167af58))
        return;
    if (EN_AT(I32, pEntity, 0x48) == 9)
        EN_AT(float, pEntity, 0x68) = _mm_cvtss_f32(sub_08725d0((const Unk_NavCharacter*)p).m) + -0.7f;
    else
        EN_AT(float, pEntity, 0x68) = _mm_cvtss_f32(sub_08725d0((const Unk_NavCharacter*)p).m);
}

// @func 0x0020d820
// UNRESOLVED: no callers found.  Bit 25 of +0x1fc.
void sub_020d820(Unk_AiEntity* pEntity, bool b)
{
    EnBits(pEntity).bit_19 = b;
}

// @func 0x0020d840
// UNRESOLVED: no out-of-line callers found.  Changes the kind at +0x50 (0 is ignored, and so is
// any change away from 3): mask bit 0x10, stamp +0x74; kind 3 also does sub_020d580(true).
void sub_020d840(Unk_AiEntity* pEntity, I32 kind)
{
    if (kind == 0 || EN_AT(I32, pEntity, 0x50) == 3 || EN_AT(I32, pEntity, 0x50) == kind)
        return;
    EnBits(pEntity).m_mask |= 0x10;
    EN_AT(I32, pEntity, 0x50) = kind;
    EN_AT(Unk_AiFrame, pEntity, 0x74) = sub_020ae90();
    if (kind == 3)
        sub_020d580(pEntity, true);
}

// @func 0x0020d8b0
// UNRESOLVED: no out-of-line callers found.  Sets the likely position (+0x90 and +0xa0) unless
// it is already within 0.5 per axis (sub_06e0110); mask bit 2 when it was unset or moved at
// least g_1586a30 (squared distance); stamps +0x168.
void sub_020d8b0(Unk_AiEntity* pEntity, const Unk_Vec4& pos)
{
    Unk_Vec4& likely = EN_AT(Unk_Vec4, pEntity, 0x90);
    if (EnBits(pEntity).m_likelyPositionValid) {
        Unk_Vec4 eps(_mm_set1_ps(0.5f));
        if (sub_06e0110(pos, likely, eps))
            return;
    }
    if (!EnBits(pEntity).m_likelyPositionValid ||
        _mm_movemask_ps(_mm_sub_ps(UnkV_Dot3(_mm_sub_ps(likely.m, pos.m), _mm_sub_ps(likely.m, pos.m)), s_1586a30.m)) == 0)
        EnBits(pEntity).m_mask |= 2;
    EN_AT(Unk_AiFrame, pEntity, 0x168) = sub_020ae90();
    likely = pos;
    EN_AT(Unk_Vec4, pEntity, 0xa0) = pos;
    EnBits(pEntity).m_likelyPositionValid = 1;
}

// @func 0x0020dbc0
void sub_020dbc0(Unk_AiEntity* pEntity)
{
    EnBits(pEntity).bits_04 = 0;
    EnBits(pEntity).bit_0c = 0;
    EnBits(pEntity).bit_0d = 0;
    EnBits(pEntity).m_mask = 0;
    EN_AT(I32, pEntity, 0x150) = EN_AT(I32, pEntity, 0x28);
    EN_AT(Unk_Vec4, pEntity, 0x140) = EN_AT(Unk_Vec4, pEntity, 0x90);
}

// @func 0x0020ec20
// More than 600 frames (2 s) of the context clock since the stamp +0x30.
bool sub_020ec20(const Unk_AiEntity* pEntity)
{
    return GetContextProcess()->field_b0->m_frame - EN_CAT(I32, pEntity, 0x30) > 0x258;
}

// @func 0x0020f240
// UNRESOLVED: no callers found.  Stamp +0x5c[index] = now - stamp, or "never" (only when bit 9
// of +0x1fc is set) for a "never" stamp.
void sub_020f240(Unk_AiEntity* pEntity, I32 index, Unk_AiFrame now, Unk_AiFrame stamp)
{
    if (stamp.m_value == kFrameNever) {
        if (EnBits(pEntity).bit_09)
            (&EN_AT(I32, pEntity, 0x5c))[index] = kFrameNever;
        return;
    }
    (&EN_AT(I32, pEntity, 0x5c))[index] = now.m_value - stamp.m_value;
}

// @func 0x0020f270
// Called by knowledge.cpp 0x21cfb0 on the previous target entity when the target changes [V];
// empty.
void sub_020f270(Unk_AiEntity* pEntity)
{
}

// @func 0x0020f280
// Called by knowledge.cpp 0x21cfb0 on the new target entity: stamps +0x1f0. [V]
void sub_020f280(Unk_AiEntity* pEntity)
{
    EN_AT(Unk_AiFrame, pEntity, 0x1f0) = sub_020ae90();
}

// @func 0x0020f2a0
// Age of the stamp +0x1f0, 0 while the entity is the current target of its own process (caller:
// $script::npc-get-time-since-targetted).
Unk_AiFrame sub_020f2a0(const Unk_AiEntity* pEntity)
{
    I32 frames = 0;
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    if (sub_009c740(static_cast<Character*>(p)) != pEntity)
        frames = sub_020ae90().m_value - EN_CAT(I32, pEntity, 0x1f0);
    Unk_AiFrame age;
    age.m_value = frames;
    return age;
}

// @func 0x0020fce0
void sub_020fce0(Unk_AiEntity* pEntity)
{
    EN_AT(Unk_AiFrame, pEntity, 0x170) = sub_020ae90();
}

// @func 0x0020fd00
// UNRESOLVED: no callers found.
Unk_AiFrame sub_020fd00(const Unk_AiEntity* pEntity)
{
    return EN_CAT(Unk_AiFrame, pEntity, 0x170);
}

// @func 0x00210c00
// UNRESOLVED: no callers found.  A world direction brought into the space of the entity's
// process (+0x10): the inverse rotation of sub_020b7e0; unchanged without the process.
Unk_Vec4 sub_0210c00(const Unk_AiEntity* pEntity, const Unk_Vec4& dir)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    if (p == NULL)
        return dir;
    const Locator* pSpace = static_cast<NdLocatableObject*>(p)->m_boundFrame.GetParentSpace();
    return Unk_Vec4(UnkQ_InvRotate(pSpace->m_rot.m, dir.m));
}

// @func 0x00210d10
// UNRESOLVED: no callers found.  The inverse of sub_020b6c0 (world position to the process's
// parent space).
Unk_Vec4 sub_0210d10(const Unk_AiEntity* pEntity, const Unk_Vec4& pos)
{
    Process* p = Unk_ProcessFromHandle(pEntity->field_10.m_pRec, pEntity->field_10.m_id);
    if (p == NULL)
        return pos;
    const Locator* pSpace = static_cast<NdLocatableObject*>(p)->m_boundFrame.GetParentSpace();
    return Unk_Vec4(UnkQ_InvRotate(pSpace->m_rot.m, _mm_sub_ps(pos.m, pSpace->m_pos.m)));
}

// @func 0x00211760
// InformOfProcessChange [N assert function name]: the game object of the +0x38 handle was
// replaced (caller knowledge.cpp 0x21a810).  pGoNew is tested again after the assert.
void sub_0211760(Unk_AiEntity* pEntity, Process* pGoOld, Process* pGoNew)
{
    RECON_ASSERT(pGoOld && pGoNew, "pGoOld && pGoNew", ENTITY_FILE, "InformOfProcessChange", 0x764);
    if (Unk_ProcessFromHandle(pEntity->field_38.m_pRec, pEntity->field_38.m_id) != pGoOld)
        return;
    RECON_ASSERT(EnBits(pEntity).m_hasGameObject, "m_hasGameObject", ENTITY_FILE, "InformOfProcessChange", 0x767);
    Unk_ProcessHandle& h = EN_AT(Unk_ProcessHandle, pEntity, 0x38);
    Unk_ProcessHandleRec* pRec = NULL;
    U32 id = 0;
    if (pGoNew) {
        pRec = pGoNew->m_pHandle;
        id = pGoNew->field_8c;
    }
    h.m_pRec = pRec;
    h.m_id = id;
}

// @func 0x00212b30 sym=_GLOBAL__sub_I_entity.cpp
// Static initialiser (init_array slot 0x15547b0).
static struct Unk_EntityStaticInit
{
    Unk_EntityStaticInit()
    {
        s_1586a20 = 0;
        s_1586a24.m_value = 0x96;
        s_1586a28.m_value = 0x12c;
        s_1586a2c.m_value = 0x12c;
        s_1586a30 = Unk_Vec4(_mm_set1_ps(0.01f));
        s_1586a40 = Unk_Vec4(_mm_set1_ps(0.01f));
        s_1586a50 = Unk_Vec4(_mm_set1_ps(0.2f));
        __atomic_store_n(&s_1586a60.m_lock, (I64)0, __ATOMIC_SEQ_CST);
        s_1586a60.field_10 = 0;
    }
} s_entityStaticInit;
