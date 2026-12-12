// tu_0616.cpp
//
// TU 616 (0x61e010..0x621c2a, 6 functions; all 6 reconstructed here).  Reconstruction by render-50,
// continued by render-72 and render-79 (0x61e200, 0x61fcb0; owner layout fix).
// The only path string of the TU is the inlined header shared/src/ndlib/render/gui/hud-draw-queue.h,
// which is not the TU's own file, so the path is unknown; db/curated/tu_modules.csv places it in
// game/render/gui by neighbour interpolation (between TU 615 and TU 617).
//
// Functions on the sub-object at Unk_14c8490 +0x40 (TU 623, src/unsorted/tu_0623.cpp, render-51):
// its constructor (called from 0x63d250), the update 0x61e200 (called from 0x63d650) that fills
// up to ten 0xb0-byte entries (the net players' trackers, then the NPC list of sub_00d5af0), the
// entry draw loop 0x61fc20 (called from 0x63f580), one entry's draw 0x61fcb0 and its two sprite
// helpers 0x61f840 (marker with shadow, optional icon quad, m_tex[2] / m_tex[3]) and 0x6219c0
// (rotated sprite, optionally doubled).  Packed colours are bytes r, g, b, a / 255.  Names are
// placeholders; roles INFERRED.
//
// render-79: the material references of the owner are 12 bytes apart (+0x6e4, +0x6f0, ... [V
// 0x61e090..0x61e1d0]); the shared Unk_HudTexRef is 16 bytes (8-byte aligned union), so the owner
// keeps them as the file-local 12-byte Unk_Tu616TexRef (the earlier Unk_HudTexRef m_tex[14] put
// them at +0x6e8 with a 16-byte stride).
#include <stddef.h>
#include <stdint.h>
#include <string.h>             // strncpy, memcpy
#include <math.h>               // sinf / cosf (_FSin), fabsf, sqrtf, fmodf

#include "unk/render.h"         // sub_0af54e0, Unk_HudTexRef, Unk_HudQuad, g_1526220, g_15ffd00
#include "unk/game-hud.h"       // sub_0af9ce0 (bool view), HudGameState
#include "unk/ndlib-gui.h"      // g_181db90, Unk_HudTextParams, sub_0bae030
#include "unk/ndlib-io.h"       // g_179f820
#include "unk/script.h"         // LookupPointer, LookupPointerInModule
#include "unk/startup.h"        // g_156a480
#include "unk/assert.h"         // RECON_ASSERTF
#include "unk/process.h"        // Process, Unk_ProcessFromHandle
#include "unk/process-handle.h" // Unk_ProcessHandle
#include "unk/bound-frame.h"    // Locator, BoundFrame
#include "unk/simd-vec.h"       // UnkV_Dot3, UnkV_SafeSqrt
#include "unk/camera.h"         // g_172db10, sub_028c6b0, sub_028c7d0
#include "unk/game-ai.h"        // GetPlayer, Unk_NpcManagerAccess, sub_00c9250
#include "unk/game-net.h"       // net player trackers, g_151dbf8, g_15d5d40
#include "unk/game-object.h"    // SmokeBombList, g_1645f10, sub_07e27b0
#include "unk/game-player.h"    // sub_0510f50, sub_04b4140
#include "unk/gamelib-script.h" // sub_07e05f0
#include "unk/anim-layer.h"     // sub_0a058f0
#include "unk/text.h"           // sub_0be50f0, g_1a89460

// FILE-LOCAL INFERRED views: only TU 616 reads these layouts (TU 623 passes the owner as void*).
struct Unk_Tu616Entry                   // 0xb0 bytes [V 0x61fc77 stride; fields from 0x61e200 / 0x61fcb0]
{
    float     m_00;                     // +0x00 screen x (marker +0x00)
    float     m_04;                     // +0x04 screen y
    float     m_08;                     // +0x08 scale
    float     m_0c;                     // +0x0c float argument of the sprite draws, quad +0x100
    float     m_10;                     // +0x10 angle (-pi/2 when the marker has no direction)
    int32_t   m_14;                     // +0x14 text placement 0..3 (3 for the first kind of entry)
    int32_t   m_18;                     // +0x18 marker kind 1..4, 0 = none
    uint8_t   pad_1c[4];
    Unk_Vec4f m_20;                     // +0x20 marker colour
    int32_t   m_30;                     // +0x30 extra quads 0..3
    float     m_34;                     // +0x34 turned into an angle (2 pi x - pi)
    float     m_38;                     // +0x38 same
    char      m_text[0x40];             // +0x3c name (strncpy 0x40, +0x7b = 0)
    uint8_t   pad_7c[4];
    Unk_Vec4f m_80;                     // +0x80 text colour
    void*     m_90;                     // +0x90 icon texture (NULL = none)
    bool      m_98;                     // +0x98 draw the 0xb555d486 icon after the text
    bool      m_99;                     // +0x99 doubled sprites
    bool      m_9a;                     // +0x9a drawn after the others
    bool      m_9b;                     // +0x9b the marker has a direction
    bool      m_9c;                     // +0x9c sub_0aad820 result
    uint8_t   pad_9d[3];
    float     m_a0;                     // +0xa0 sub_0aad820 x
    float     m_a4;                     // +0xa4 sub_0aad820 y
    float     m_a8;                     // +0xa8 0..1 bar (drawn below 1)
    uint8_t   pad_ac[4];
};
struct Unk_Tu616TexRef                  // 12 bytes: Unk_HudTexRef without its 8-byte alignment
{
    uint32_t m_words[2];
    uint32_t m_index;
};
struct Unk_Tu616Owner
{
    Unk_Tu616Entry  m_entries[10];      // +0x000
    int32_t         m_count;            // +0x6e0
    Unk_Tu616TexRef m_tex[14];          // +0x6e4 [V 0x61e090..0x61e1d0]
};

static inline Unk_HudTexRef Tu616_Ref(const Unk_Tu616TexRef& r)
{
    Unk_HudTexRef x;
    x.m_words[0] = r.m_words[0];
    x.m_words[1] = r.m_words[1];
    x.m_index = r.m_index;
    return x;
}
static inline void Tu616_SetRef(Unk_Tu616TexRef* p, Unk_HudTexRef x)
{
    p->m_words[0] = x.m_words[0];
    p->m_words[1] = x.m_words[1];
    p->m_index = x.m_index;
}

// SSE maxss / minss operand order (the second operand wins when unordered).
static inline float Tu616_Max(float a, float b) { return a > b ? a : b; }
static inline float Tu616_Min(float a, float b) { return a < b ? a : b; }
static inline uint32_t Tu616_ToByte(float v) { return (uint8_t)(int32_t)(Tu616_Min(Tu616_Max(v, 0.0f), 1.0f) * 255.0f); }

// Packed colour, bytes r, g, b, a from the low byte up [V 0x620435.., 0x6207e2..].
static inline uint32_t Tu616_PackRgba(const Unk_Vec4f& c)
{
    const uint32_t r = Tu616_ToByte(c.m[0]);
    const uint32_t a = Tu616_ToByte(c.m[3]);
    const uint32_t g = Tu616_ToByte(c.m[1]);
    const uint32_t b = Tu616_ToByte(c.m[2]);
    return r | (a << 24) | (g << 8) | (b << 16);
}

// File-local INFERRED view of the LookupPointer(0xaaf85af) record: only what 0x61fcb0 reads
// [V 0x620282..0x6202c7] (a radius around the centre of a rectangle, roles INFERRED).
struct Unk_Tu616Zone
{
    uint8_t pad_00[4];
    float   m_04;                       // +0x04 radius
    uint8_t pad_08[0x18];
    float   m_20, m_24;                 // +0x20 corner
    uint8_t pad_28[0x20];
    float   m_48, m_4c;                 // +0x48 size
};
// File-local INFERRED view of the 0xbc bytes at +0x120 of the record LookupPointerInModule(0x9353ed16,
// 0x863652c5) +0x78 points to, copied whole by 0x61fcb0 [V 0x61fcf4..0x61fd7f]: five material
// references (read by sub_0af6800) each followed by a rectangle (w, h, x, y; the third with a colour).
struct Unk_Tu616Rect
{
    float m_w, m_h, m_x, m_y;
};
struct Unk_Tu616Style
{
    float             m_00;             // +0x00 (record +0x120) distance base, squared by 0x61e200
    float             m_04;             // +0x04 (record +0x124) minimum scale
    float             m_08;             // +0x08 (record +0x128) maximum scale
    Unk_NdHudMatCache m_matA;           // +0x0c
    Unk_Tu616Rect     m_rectA;          // +0x1c
    Unk_NdHudMatCache m_matB;           // +0x2c
    Unk_Tu616Rect     m_rectB;          // +0x3c
    Unk_NdHudMatCache m_matC;           // +0x4c
    Unk_HudColorRect  m_rectC;          // +0x5c
    Unk_NdHudMatCache m_matD;           // +0x7c
    Unk_Tu616Rect     m_rectD;          // +0x8c
    Unk_NdHudMatCache m_matE;           // +0x9c
    Unk_Tu616Rect     m_rectE;          // +0xac
};

// File-local INFERRED view of that record (sub_063d630 returns it too): only what TU 616 reads.
struct Unk_Tu616Rec
{
    uint8_t        pad_00[0x78];
    Unk_Vec4f      m_78;                // +0x78 NPC marker colour [V 0x61f679]
    uint8_t        pad_88[4];
    float          m_8c, m_90, m_94;    // +0x8c NPC blink colour r, g, b [V 0x61f707]
    uint8_t        pad_98[0x88];
    Unk_Tu616Style m_style;             // +0x120 [V 0x61fd1d..0x61fd59]
};

static_assert(sizeof(Unk_Tu616Entry) == 0xb0 && offsetof(Unk_Tu616Entry, m_90) == 0x90, "entry layout");
static_assert(offsetof(Unk_Tu616Owner, m_tex) == 0x6e4 && sizeof(Unk_Tu616TexRef) == 12, "owner layout");
static_assert(sizeof(Unk_Tu616Style) == 0xbc && offsetof(Unk_Tu616Rec, m_style) == 0x120 &&
              offsetof(Unk_Tu616Rec, m_8c) == 0x8c, "record layout");

// Rectangle scaled by s (vmulps of the four floats); sub_0af8210 reads only these four.
static inline void Tu616_ScaleRect(Unk_HudRect* pOut, const Unk_Tu616Rect& r, float s)
{
    pOut->m_w = s * r.m_w;
    pOut->m_h = s * r.m_h;
    pOut->m_x = s * r.m_x;
    pOut->m_y = s * r.m_y;
}

// Inlined HudDrawQueue::PushItem (hud-draw-queue.h, line 0xcc) of a 0x18-byte item.
static inline void Tu616_PushItem(uint32_t type)
{
    Unk_HudDrawQueue* pQueue = &g_181db90;
    Unk_HudListNode zero = {NULL, NULL};
    void* itemPlace = pQueue->m_arena.Allocate(0x18, 0x10, "", 0, "");
    RECON_ASSERTF(itemPlace, "itemPlace", "../../shared/src\\ndlib/render/gui/hud-draw-queue.h", "PushItem",
                  0xcc, "HudDrawQueue is out of space");
    Unk_HudDrawItem* pItem = (Unk_HudDrawItem*)itemPlace;
    *(Unk_HudListNode*)pItem = zero;
    pItem->m_type = type;
    Unk_HudListNode* pLast = pQueue->m_list.m_prev;
    pItem->m_next = pLast->m_next;
    pItem->m_prev = pLast;
    pLast->m_next->m_prev = pItem;
    pItem->m_prev->m_next = pItem;
}

// Same TU, defined below.
void sub_061fcb0(Unk_Tu616Entry* pEntry, void* pBatch, Unk_Tu616Owner* pOwner);
void sub_06219c0(Unk_HudTexRef ref, const Unk_HudVec2* pPos, uint32_t rgba, bool rotated, bool twice, float size,
                 float angle, float f);

// @func 0x0061e010
// Fourteen material references by id (kind 1, or 0 for 0xd0341127, 0x68782fad and 0xf33becb4);
// the store order below is the image's.  [V]
void sub_061e010(void* p)
{
    Unk_Tu616Owner* o = (Unk_Tu616Owner*)p;
    for (int i = 0; i < 14; ++i)
    {
        o->m_tex[i].m_words[0] = 0;
        o->m_tex[i].m_words[1] = 0;
        o->m_tex[i].m_index = 0xffffffffu;
    }
    o->m_count = 0;
    Tu616_SetRef(&o->m_tex[0], sub_0af54e0(0xafa5df25, 1));
    Tu616_SetRef(&o->m_tex[1], sub_0af54e0(0xa2721081, 1));
    Tu616_SetRef(&o->m_tex[2], sub_0af54e0(0xfe807efc, 1));
    Tu616_SetRef(&o->m_tex[3], sub_0af54e0(0xf357b158, 1));
    Tu616_SetRef(&o->m_tex[4], sub_0af54e0(0x3bb25df9, 1));
    Tu616_SetRef(&o->m_tex[5], sub_0af54e0(0xd0341127, 0));
    Tu616_SetRef(&o->m_tex[6], sub_0af54e0(0x09eb0e06, 1));
    Tu616_SetRef(&o->m_tex[7], sub_0af54e0(0x23ef7e28, 1));
    Tu616_SetRef(&o->m_tex[10], sub_0af54e0(0x68782fad, 0));
    Tu616_SetRef(&o->m_tex[11], sub_0af54e0(0xf33becb4, 0));
    Tu616_SetRef(&o->m_tex[12], sub_0af54e0(0x7b3cd2ad, 1));
    Tu616_SetRef(&o->m_tex[9], sub_0af54e0(0xf85a20db, 1));
    Tu616_SetRef(&o->m_tex[8], sub_0af54e0(0x520d9636, 1));
    Tu616_SetRef(&o->m_tex[13], sub_0af54e0(0x305734df, 1));
}

// Field of an object not described by a shared layout, by byte offset (file-local accessor; the
// offsets are the image's, roles in the comments where used are INFERRED).
template <typename T> static inline T& Tu616_At(const void* p, size_t off)
{
    return *(T*)((uint8_t*)const_cast<void*>(p) + off);
}

// Virtual calls by slot offset on objects whose class is not declared here [V call sites].
static inline Unk_Vec4 Tu616_Vf660(void* p)                 // character slot +0x660, sret (result unused)
{
    typedef Unk_Vec4 (*Fn)(void*);
    return ((Fn)(*(void***)p)[0x660 / 8])(p);
}
static inline Process* Tu616_Vf2f8(void* p)                 // camera-interface object slot +0x2f8
{
    typedef Process* (*Fn)(void*);
    return ((Fn)(*(void***)p)[0x2f8 / 8])(p);
}
static inline bool Tu616_Vf6c0(void* p)                     // character slot +0x6c0
{
    typedef bool (*Fn)(void*);
    return ((Fn)(*(void***)p)[0x6c0 / 8])(p);
}
static inline bool Tu616_Vf48(void* p, uint64_t a)          // player +0x2640 object slot +0x48
{
    typedef bool (*Fn)(void*, uint64_t);
    return ((Fn)(*(void***)p)[0x48 / 8])(p, a);
}
static inline const Unk_ProcessHandle* Tu616_Vf120(void* p) // player +0x10e8 object slot +0x120
{
    typedef const Unk_ProcessHandle* (*Fn)(void*);
    return ((Fn)(*(void***)p)[0x120 / 8])(p);
}
static inline float Tu616_Vf108(void* p)                    // process +0x3e8 object slot +0x108
{
    typedef float (*Fn)(void*);
    return ((Fn)(*(void***)p)[0x108 / 8])(p);
}

// Handle {record, id} of a process from its own fields (+0x78 record, +0x8c id) [V 0x61e3a2].
static inline Unk_ProcessHandle Tu616_HandleOf(const void* pProcess)
{
    Unk_ProcessHandle h;
    h.m_pRec = Tu616_At<Unk_ProcessHandleRec*>(pProcess, 0x78);
    h.m_id = Tu616_At<uint32_t>(pProcess, 0x8c);
    return h;
}
// The handle test of Unk_ProcessFromHandle without the access hooks [V 0x61efad..0x61efdb].
static inline bool Tu616_HandleValid(Unk_ProcessHandleRec* pRec, uint32_t id)
{
    if (pRec == NULL || id == 0)
        return false;
    Process* p = pRec->m_pProcess;
    return p != NULL && p->field_8c == id;
}

// Length of the x, y, z of v, splatted (Dot3, then the masked x * rsqrt(x)) [V 0x61e610..0x61e66c].
static inline __m128 Tu616_Length3(__m128 v)
{
    return UnkV_SafeSqrt(UnkV_Dot3(v, v));
}
// Colour {b0, b8, b16} / 255 of a packed team colour.
static inline void Tu616_TeamColor(Unk_Vec4f* pOut, uint32_t c, float alpha)
{
    const float k = 0.003921569f;
    pOut->m[0] = (float)(int32_t)(c & 0xff) * k;
    pOut->m[1] = (float)(int32_t)((c >> 8) & 0xff) * k;
    pOut->m[2] = (float)(int32_t)((c >> 16) & 0xff) * k;
    pOut->m[3] = alpha;
}

static const float s_tu616Blink[2] = {0.2f, 1.0f};   // rodata 0x10fcdd0, indexed by (0.25 > phase)

// @func 0x0061e200
// Update (called from 0x63d650 in network games).  Clears the entries, then for each of the 8
// net players whose tracker is active (vf_20(false)), whose bit is set in g_151f734 +0x14 and
// whose process handle is live: projects the player's position (tracker sub_0388900 minus the
// motion of its bound frame) with two screen markers (sub_0af7260), scales by the camera distance
// (clamped to the record's +0x124 / +0x128), and fills an entry: for the local player (same vf_00
// member id) a kind-1/2 entry with the team colour and the record's +0x4c0 / +0x4c4 values; for
// the others the name (text db 'common' or tracker +0x160), visibility fades kept in tracker
// +0x4b0 / +0x4b8 [screen], team colour, kind 1, 2 or 4, blinking and health (+0x3e8 slot
// +0x108).  Then, under the NPC manager lock, a kind-2 entry per friendly NPC with a net record
// (sub_03f5870).  At most ten entries.  Roles INFERRED.
void sub_061e200(void* p)
{
    Unk_Tu616Owner* o = (Unk_Tu616Owner*)p;
    o->m_count = 0;
    Process* pPlayer = (Process*)GetPlayer(g_15ffd00->m_508);
    if (pPlayer == NULL)
        return;
    const uint32_t screen = g_15ffd00->m_508;
    const Unk_Vec4 camPos = g_172db10[screen].m_loc.m_pos;
    Unk_NetPlayerTracker* me = GetMeNetPlayerTracker(g_15d5d40, screen);
    if (me == NULL)
        return;
    const Unk_Tu616Rec* pRec = (const Unk_Tu616Rec*)sub_063d630();
    if (pRec == NULL)
        return;
    bool camIsType;   // INFERRED role: the camera of the screen is of type 0x19d7b399
    {
        Process* pCam = sub_028c6b0(g_15ffd00->m_508);
        camIsType = pCam != NULL ? sub_0bebb00(pCam->field_38, 0x19d7b399) : false;
    }
    const Unk_CameraConfig* pType = (const Unk_CameraConfig*)g_158a9b0;
    CameraControl* pCamObj = sub_028c7d0(g_15ffd00->m_508, &pType);
    (void)Tu616_Vf660(pPlayer);
    const bool meFlag = sub_0384e30(me);
    Unk_Vec4 aimPos;
    Process* pTarget = sub_0510f50(Tu616_At<void*>(pPlayer, 0x1090), &aimPos, true);
    if (pCamObj != NULL && pTarget == NULL)
    {
        Process* q = Tu616_Vf2f8(pCamObj);
        pTarget = NULL;
        if (q != NULL)
        {
            pTarget = q;
            void* pTargetable = sub_07e27b0((NdGameObject*)q);
            if (pTargetable != NULL)
            {
                const uint8_t* pInfo = (const uint8_t*)sub_04b4140(
                    g_1512a18 + (uint64_t)Tu616_At<uint32_t>(pPlayer, 0x27d4) * 0x43a0, pTargetable, false);
                if (pInfo != NULL && (pInfo[0x8c] & 0x10) != 0)
                {
                    pTarget = NULL;
                    if (g_151dbf8.sub_038d380(0xa42094f9, Tu616_HandleOf(pPlayer), NULL))
                    {
                        void* pObj = Tu616_At<void*>(pPlayer, 0x2640);
                        if (pObj != NULL && Tu616_Vf48(pObj, Tu616_At<uint64_t>(pPlayer, 0x2530)))
                            pTarget = q;
                    }
                }
            }
        }
    }
    const bool haveCamObj = pCamObj != NULL;
    const float dt = Tu616_At<float>(g_156a480, 0x138);   // INFERRED: frame time
    float dtScaled = dt * 10.0f;
    sub_03ee260(g_15d5d40);
    const Unk_Vec4 camBase = Tu616_At<Unk_Vec4>(sub_0aa82a0(Tu616_At<uint32_t>(me, 0x1e4)), 0x230);
    const float buff = g_151dbf8.sub_038d490(0xe4dc752c, Tu616_HandleOf(pPlayer), 1.0f, NULL);
    const float r = pRec->m_style.m_00;
    const __m128 maxDistSq = _mm_set1_ps(buff * (buff * (r * r)));
    SmokeBombList* pSmoke = sub_07c4000();
    const bool targetValid = pTarget != NULL && haveCamObj;
    const float negDt = -dt;

    Unk_Tu616Entry* e;
    Unk_NetPlayerTracker* t;
    for (uint32_t i = 0; i < 8; ++i)
    {
        if (o->m_count >= 10)
            break;
        void* pCam = sub_0aa82a0(Tu616_At<uint32_t>(me, 0x1e4));
        t = sub_03ec900(g_15d5d40, i);
        if (!t->vf_20(false))
            continue;
        if ((Tu616_At<uint32_t>(g_151f734, 0x14) & (1u << i)) == 0)
            continue;
        Process* pProc = Unk_ProcessFromHandle(t->field_08, t->field_10);
        if (pProc == NULL)
            continue;

        Unk_Vec4 pos = sub_0388900(t);
        {
            const Locator motion = ((BoundFrame*)((uint8_t*)pProc + 0xd0))->sub_0a7c430();
            pos.m = _mm_sub_ps(pos.m, motion.m_pos.m);
        }
        const __m128 dist = Tu616_Length3(_mm_sub_ps(pos.m, camPos.m));
        {
            Unk_Vec4 world(_mm_add_ps(_mm_mul_ps(UnkV_Splat0(dist), Tu616_At<Unk_Vec4>(pCam, 0x220).m), camBase.m));
            float sx, sy;
            sub_0aad640(pCam, &sx, &sy, &world);
            sx = sx / (float)(uint64_t)g_179f820.field_08 + -0.5f;   // stored back, not read again
            (void)sx;
        }
        const bool sameTeam = Tu616_At<int32_t>(me, 0x214) != -1 ? sub_03f82c0(g_15d5d40, t, me) : false;
        bool targeted = targetValid ? Tu616_At<uint32_t>(pTarget, 0xa8) == pProc->field_a8 : false;
        bool procFlag = Tu616_At<uint8_t>(pProc, 0x480) != 0;
        Unk_NdHudScreenMarker mk1;
        Unk_NdHudScreenMarker mk2;
        sub_0af7260(&mk1, g_15ffd00->m_508, (const Unk_Vec4f*)&pos, true, 0.0f, 0.0f);
        sub_0af7260(&mk2, g_15ffd00->m_508, (const Unk_Vec4f*)&pos, true, 128.0f, 32.0f);
        float scale = Tu616_Max(5.0f * Tu616_At<float>(sub_0aa82e0(screen), 0x244) / mk2.m_34, pRec->m_style.m_04);
        const float maxScale = pRec->m_style.m_08;
        float fx, fy;
        const bool onScreen = sub_0aad820(sub_0aa82e0(g_15ffd00->m_508), &fx, &fy, (const Unk_Vec4f*)&pos);
        bool inRange;
        if (sub_0388930(t, screen))
        {
            const Unk_Vec4 d(_mm_sub_ps(Tu616_At<Unk_Vec4>(me, 0x20).m, Tu616_At<Unk_Vec4>(t, 0x20).m));
            const bool inside = mk1.m_3c == 0;
            inRange = _mm_movemask_ps(_mm_sub_ps(maxDistSq, UnkV_Dot3(d.m, d.m))) == 0 ? inside : false;
        }
        else
        {
            inRange = false;
        }
        scale = Tu616_Min(scale, maxScale);

        if (t->vf_00() == me->vf_00())
        {
            // The local player.
            if (!sub_0388d70(t) || meFlag)
                continue;
            e = &o->m_entries[o->m_count++];
            e->m_0c = _mm_cvtss_f32(dist);
            e->m_text[0] = '\0';
            e->m_9c = onScreen;
            e->m_a0 = fx;
            e->m_a4 = fy;
            e->m_00 = mk2.m_00.m[0];
            e->m_04 = mk2.m_00.m[1];
            e->m_08 = scale;
            e->m_30 = 1;
            e->m_34 = 1.0f - Tu616_At<float>(t, 0x4c0);
            Tu616_At<uint32_t>(&e->m_38, 0) = Tu616_At<uint32_t>(t, 0x4c4);
            e->m_14 = 3;
            e->m_18 = sub_0384e30(t) ? 1 : 2;
            const Unk_NetTeamInfo team = sub_03888d0(t, Tu616_At<int32_t>(me, 0x214), 0);
            Unk_Vec4f c;
            Tu616_TeamColor(&c, team.m_08[0], 0.75f);
            e->m_20 = c;
            e->m_80 = c;
            e->m_99 = false;
            e->m_9a = false;
            continue;
        }

        if (!sameTeam && pSmoke->sub_07c4330(camPos, pos))
            continue;   // hidden by a smoke cloud
        procFlag = procFlag & 1;
        if (meFlag)
        {
            // The handle returned by the player +0x10e8 object's slot +0x120 is resolved (with the
            // access hooks) and the result is not used [V 0x61ea82..0x61eafe].
            const Unk_ProcessHandle* h = Tu616_Vf120(Tu616_At<void*>(pPlayer, 0x10e8));
            (void)Unk_ProcessFromHandle(h->m_pRec, h->m_id);
        }
        const bool tFlag = sub_0384e30(t);
        procFlag = procFlag != false;
        const bool shown = sub_0388b70(t);
        bool fadeOut;
        bool show;
        if (sameTeam)
        {
            if (mk1.m_3c == 0)
            {
                fadeOut = false;
                show = true;
            }
            else
            {
                fadeOut = !shown;
                show = shown;
            }
        }
        else
        {
            fadeOut = false;
            show = targeted | (inRange & 1);
        }
        const bool iconFlag = shown;
        targeted = tFlag ? false : show;

        bool show2;
        Process* pChar = sub_03adf10(pProc);
        if (pChar == NULL || sameTeam || Tu616_Vf6c0(pChar))
        {
            show2 = targeted;
        }
        else
        {
            const int32_t age = Tu616_At<int32_t>(Tu616_At<void*>(pChar, 0xb0), 0x10) - Tu616_At<int32_t>(pChar, 0xc2d4);
            const float secs = g_151dbf8.sub_038d490(0x29b3bf20, Tu616_HandleOf(pPlayer), 0.0f, NULL);
            show2 = age < (int32_t)(secs * 300.0f) ? true : targeted;
        }
        bool fadeA = false;
        bool fadeB = false;
        const bool f2 = tFlag ? false : (fadeOut & 1);
        if (!camIsType)
        {
            fadeA = f2;
            fadeB = show2;
        }
        if (Tu616_At<uint8_t>(g_156a488, 0x2e81) != 0)
        {
            const uint64_t bits = Tu616_At<uint64_t>(g_156a480, 0x910);
            if ((bits & 0xa01) == 0xa01 && ((bits & 0x10) >> 4) != 0)
            {
                fadeA = true;
                fadeB = true;
            }
        }
        if (g_151f734[0xf] != 0)
        {
            fadeA = true;
            fadeB = true;
        }
        if (g_151f734[0x10] != 0)
        {
            fadeA = mk1.m_3c == 0;
            fadeB = mk1.m_3c == 0;
        }
        fadeA &= 1;
        fadeB &= 1;
        float* pFade0 = &Tu616_At<float>(t, 0x4b0 + (uint64_t)screen * 4);
        float* pFade1 = &Tu616_At<float>(t, 0x4b8 + (uint64_t)screen * 4);
        float cur;
        if (fadeB && !fadeA)
        {
            *pFade0 = 0.0f;
            cur = 0.0f;
        }
        else
        {
            cur = *pFade0;
        }
        *pFade0 = Tu616_Min(Tu616_Max((fadeA ? dtScaled : negDt) + cur, 0.0f), 1.0f);
        *pFade1 = Tu616_Min(Tu616_Max((fadeB ? dtScaled : negDt) + *pFade1, 0.0f), 1.0f);
        bool blink = !tFlag;

        e = &o->m_entries[o->m_count++];
        if (g_151f734[0x75] != 0)
        {
            const uint8_t* pName = (const uint8_t*)sub_03fce00(g_15d5d40, Tu616_At<int32_t>(t, 0x218));
            if (pName != NULL)
                strncpy(e->m_text, sub_0be50f0(&g_1a89460, Tu616_At<uint32_t>(pName, 0x18)), 0x40);
        }
        else
        {
            strncpy(e->m_text, &Tu616_At<char>(t, 0x160), 0x40);
        }
        e->m_text[0x3f] = '\0';
        e->m_9c = onScreen;
        e->m_a0 = fx;
        e->m_a4 = fy;
        e->m_98 = iconFlag;
        e->m_90 = Tu616_At<void*>(t, 0x6b0);
        e->m_00 = mk2.m_00.m[0];
        e->m_04 = mk2.m_00.m[1];
        e->m_0c = _mm_cvtss_f32(dist);
        e->m_08 = scale;
        e->m_30 = 0;
        e->m_99 = false;
        e->m_9a = false;
        blink = blink & sameTeam;
        {
            const Unk_NetTeamInfo team = sub_03888d0(t, Tu616_At<int32_t>(me, 0x214), 0);
            Unk_Vec4f c;
            Tu616_TeamColor(&c, team.m_08[0], 1.0f);
            e->m_20 = c;
            e->m_80 = c;
        }
        bool bar = procFlag;
        if (sub_0384e30(t))
        {
            e->m_18 = 1;
        }
        else
        {
            e->m_18 = 2;
            if (sameTeam && sub_0388a00(t))
                e->m_18 = 4;
        }
        if (!sameTeam && Tu616_HandleValid(t->field_08, t->field_10) && !sub_0384e30(t))
        {
            // Resolved with the access hooks; the result is not used [V 0x61f005..0x61f0c1].
            (void)Unk_ProcessFromHandle(t->field_08, t->field_10);
        }

        const int32_t frame = Tu616_At<int32_t>(g_15c2aa0, 0x10);
        bar = bar & blink;
        // Recently spawned team mates fade in from blue (1 s at 300 frames per second).
        const float since = (float)(frame - Tu616_At<int32_t>(t, 0x240)) / 300.0f;
        if ((int32_t)((1.0f > since) & sameTeam) == 1)
        {
            const Unk_Vec4f v = e->m_20;
            const float s = Tu616_Min(Tu616_Max(since, 0.0f), 1.0f);
            e->m_20.m[0] = s * v.m[0] + 0.0f;
            e->m_20.m[1] = s * v.m[1] + 0.0f;
            e->m_20.m[2] = s * (v.m[2] + -1.0f) + 1.0f;
            e->m_20.m[3] = s * v.m[3] + 0.0f;
        }
        if (bar)
        {
            e->m_30 = 1;
            e->m_34 = 1.0f - Tu616_At<float>(t, 0x4c0);
            const uint32_t v38 = Tu616_At<uint32_t>(t, 0x4c4);
            Tu616_At<uint32_t>(&e->m_38, 0) = v38;
            const float phase = fmodf((float)frame / 300.0f, 0.5f);
            e->m_80.m[3] = s_tu616Blink[0.25f > phase];
            e->m_20.m[3] = 0.75f;
        }
        e->m_9b = mk2.m_3c != 0;
        if (mk2.m_3c != 0)
            e->m_10 = mk2.m_30;
        else
            e->m_10 = -1.5707964f;
        e->m_80.m[3] = e->m_80.m[3] * *pFade1;
        e->m_20.m[3] = e->m_20.m[3] * *pFade0;
        if (e->m_18 == 1)
            e->m_99 = false;
        e->m_a8 = 1.0f;
        if (sameTeam && !sub_0384e30(t))
            e->m_a8 = Tu616_Vf108(Tu616_At<void*>(pProc, 0x3e8));
    }

    // Friendly NPCs with a net record.
    Unk_NpcManagerAccess npcs;
    const int32_t numNpc = (int32_t)npcs.m_pMgr->m_numNpc;
    for (int32_t j = 0; j < numNpc; ++j)
    {
        if (o->m_count >= 10)
            break;
        void* pCam = sub_0aa82a0(Tu616_At<uint32_t>(me, 0x1e4));
        Process* pNpc = sub_00c9250(npcs.m_pMgr, j);
        if (pNpc == NULL)
            continue;
        if (Tu616_Vf6c0(pNpc))
            continue;
        if (!g_1645f10.sub_07ce520(Tu616_At<uint8_t>(pNpc, 0x178), Tu616_At<uint8_t>(pPlayer, 0x178)))
            continue;
        if (sub_07e05f0(pNpc) == NULL)
            continue;
        // INFERRED: sub_03f5870 returns a record here (+0x88 float, +0x8c copied), not a handle.
        const uint8_t* pNet = (const uint8_t*)sub_03f5870(g_15d5d40, pNpc->field_a8);
        if (pNet == NULL)
            continue;
        const Locator loc = sub_0a058f0((const Unk_AttachSystem*)sub_07e05f0(pNpc), 0x9c4fb3b0);
        const Unk_Vec4 pos(_mm_add_ps(_mm_setr_ps(0.0f, 0.2f, 0.0f, 0.2f), loc.m_pos.m));
        const __m128 dist = Tu616_Length3(_mm_sub_ps(pos.m, camPos.m));
        {
            Unk_Vec4 world(_mm_add_ps(_mm_mul_ps(UnkV_Splat0(dist), Tu616_At<Unk_Vec4>(pCam, 0x220).m), camBase.m));
            float sx, sy;
            sub_0aad640(pCam, &sx, &sy, &world);
            sx = sx / (float)(uint64_t)g_179f820.field_08 + -0.5f;   // stored back, not read again
            (void)sx;
        }
        Unk_NdHudScreenMarker mk1;
        Unk_NdHudScreenMarker mk2;
        sub_0af7260(&mk1, g_15ffd00->m_508, (const Unk_Vec4f*)&pos, true, 0.0f, 0.0f);
        sub_0af7260(&mk2, g_15ffd00->m_508, (const Unk_Vec4f*)&pos, true, 128.0f, 32.0f);
        float fx, fy;
        const bool onScreen = sub_0aad820(sub_0aa82e0(g_15ffd00->m_508), &fx, &fy, (const Unk_Vec4f*)&pos);
        e = &o->m_entries[o->m_count++];
        const bool npcFlag = Tu616_At<uint8_t>(pNpc, 0x480) & 1;
        const uint32_t outside = mk1.m_3c;
        e->m_9c = onScreen;
        e->m_a0 = fx;
        e->m_a4 = fy;
        e->m_0c = _mm_cvtss_f32(dist);
        strncpy(e->m_text, sub_0be50f0(&g_1a89460, 0x24d4c17a), 0x40);
        e->m_text[0x3f] = '\0';
        e->m_98 = false;
        e->m_90 = NULL;
        e->m_00 = mk2.m_00.m[0];
        e->m_04 = mk2.m_00.m[1];
        e->m_08 = mk2.m_38;
        e->m_30 = 0;
        e->m_99 = false;
        e->m_18 = 2;
        e->m_a8 = 1.0f;
        const Unk_Vec4f c = pRec->m_78;
        e->m_20 = c;
        const Unk_Vec4f cClear = {{c.m[0], c.m[1], c.m[2], 0.0f}};
        e->m_80 = outside != 0 ? cClear : c;
        if (outside == 0 && !npcFlag)
            e->m_20 = cClear;
        if (npcFlag)
        {
            e->m_18 = 0;
            e->m_08 = mk2.m_38;
            e->m_30 = 1;
            e->m_34 = 1.0f - Tu616_At<float>(pNet, 0x88);
            const Unk_HudVec2 xy = {pRec->m_8c, pRec->m_90};
            const float z = pRec->m_94;
            Tu616_At<uint32_t>(&e->m_38, 0) = Tu616_At<uint32_t>(pNet, 0x8c);
            const float phase = fmodf((float)Tu616_At<int32_t>(g_15c2aa0, 0x10) / 300.0f, 0.5f);
            e->m_80.m[0] = xy.x;
            e->m_80.m[1] = xy.y;
            e->m_80.m[2] = z;
            e->m_80.m[3] = s_tu616Blink[0.25f > phase];
        }
        e->m_9b = mk2.m_3c != 0;
        if (mk2.m_3c != 0)
            e->m_10 = mk2.m_30;
        else
            e->m_10 = -1.5707964f;
    }
}

// Colour from a packed word: bytes 0..3 times 1/255 as r, g, b, a [V 0x61f91a.., 0x621b3e..].
static inline float Tu616_Byte(uint32_t rgba, int shift) { return (float)(int32_t)((rgba >> shift) & 0xff); }

// @func 0x0061f840
// Marker at *pPos moved by r (cos a, -sin a), r = 30 - size * 40 / 4: a rotated sprite of m_tex[2]
// in (0.3, 0.3, 0.3, alpha / 2); when pTex is given and material 0xf518a1aa is ready, a quad of it
// with pTex (half-size 0.4 * 40 size) in (1, 1, 1, alpha); then m_tex[3] in the packed colour.
// Sprite size is 40 * size, direction (0, 1).  f is stored to an unused local only.  [V]
void sub_061f840(Unk_Tu616Owner* o, void* pTex, const Unk_HudVec2* pPos, uint32_t rgba, float size, float angle,
                 float f)
{
    Unk_HudQuadState state;
    state.m_batch = NULL;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);
    const float sz = size * 40.0f;
    const float r = sz * -0.25f + 30.0f;
    const float c = cosf(angle);
    const float sn = sinf(angle);
    const float dx = r * c;
    const float dy = r * sn;
    const float k = 0.003921569f;
    const float alpha = Tu616_Byte(rgba, 24) * k;
    const float b2 = Tu616_Byte(rgba, 16);
    const float b1 = Tu616_Byte(rgba, 8);
    const float b0 = Tu616_Byte(rgba, 0);
    const Unk_HudVec2 dir = {0.0f, 1.0f};
    const Unk_HudVec2 uv0 = {0.0f, 0.0f};
    const Unk_HudVec2 uv1 = {1.0f, 1.0f};
    const Unk_HudVec2 sprSize = {sz, sz};
    {
        const Unk_Vec4f shade = {{0.3f, 0.3f, 0.3f, alpha * 0.5f}};
        const Unk_HudVec2 pos = {pPos->x - dx, dy + pPos->y};
        sub_0af6c00(NULL, Tu616_Ref(o->m_tex[2]), &shade, true, true, pos, sprSize, dir, uv0, uv1);
    }
    if (pTex != NULL && sub_0af9ce0(&state, sub_0af6920(sub_0af54e0(0xf518a1aa, 0)), pTex, NULL))
    {
        const float cx = pPos->x - dx;
        const float cy = dy + pPos->y;
        const float h = sz * 0.4f;
        const Unk_HudVec2 p0 = {cx - h, cy - h};
        const Unk_HudVec2 p1 = {h + cx, h + cy};
        const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, alpha}};
        const Unk_Vec4f white = {{1.0f, 1.0f, 1.0f, 1.0f}};
        Unk_HudQuad quad;
        sub_0af8000(&quad, &p0, &p1, &color, &color, &uv0, &uv1, &white);
        sub_0af9970(&state, &quad, 1.0f);
        sub_0af9ab0(&state, false);
    }
    (void)f;   // stored to [rbp-0x70] only, never read [V 0x61fb45]
    const Unk_Vec4f color2 = {{k * b0, k * b1, k * b2, alpha}};
    const Unk_HudVec2 pos = {pPos->x - dx, dy + pPos->y};
    sub_0af6c00(NULL, Tu616_Ref(o->m_tex[3]), &color2, true, true, pos, sprSize, dir, uv0, uv1);
}

// @func 0x0061fc20
// Draws every entry without m_9a, then the last entry with m_9a (if any).  The count is re-read
// after each draw.  [V]
void sub_061fc20(void* p, void* pBatch)
{
    Unk_Tu616Owner* o = (Unk_Tu616Owner*)p;
    Unk_Tu616Entry* pLast = NULL;
    for (int64_t i = 0; i < o->m_count; ++i)
    {
        Unk_Tu616Entry* pEntry = &o->m_entries[i];
        if (pEntry->m_9a)
            pLast = pEntry;
        else
            sub_061fcb0(pEntry, pBatch, o);
    }
    if (pLast != NULL)
        sub_061fcb0(pLast, pBatch, o);
}

// @func 0x0061fcb0
// One entry: pushes a 0x3041 item, measures the name (sub_0bae030, scale 0.8 size, box 99999 x 40,
// colour m_80 with the hud alpha packed r << 24 | g << 16 | b << 8 | a), places the anchor by m_14,
// draws the marker of kind m_18 (shrunk to nothing inside the LookupPointer(0xaaf85af) radius,
// wobbling with the frame counter when m_30 is set), the m_30 quads, the m_a8 bar, then the name
// (sub_0baeca0) and the optional icon.  rsi is not read [V abi].  Roles INFERRED.
void sub_061fcb0(Unk_Tu616Entry* e, void* pBatch, Unk_Tu616Owner* o)
{
    (void)pBatch;
    Unk_HudQuadState state;
    state.m_batch = NULL;
    *(uint64_t*)state.pad_08 = 0;
    sub_0af8800(&state.m_textures, NULL, NULL, NULL, NULL);
    const Unk_Tu616Rec* pRec =
        *(const Unk_Tu616Rec* const*)((const uint8_t*)LookupPointerInModule(0x9353ed16, 0x863652c5) + 0x78);
    const Unk_Tu616Style style = pRec->m_style;
    // INFERRED: int at g_156a480 +0xa0 (not in the startup.h view), used as a frame counter.
    const float frame = (float)*(const int32_t*)((const uint8_t*)g_156a480 + 0xa0);
    Tu616_PushItem(0x3041);

    const Unk_Vec4f textColor = e->m_80;
    const float alpha = textColor.m[3] * g_1526220;
    Unk_HudTextParams params;
    params.m_20[1] = e->m_08 * 0.8f;
    params.m_20[0] = e->m_08 * 0.8f;
    params.m_30 = 1;
    params.m_28 = (Tu616_ToByte(textColor.m[0]) << 24) | Tu616_ToByte(alpha) | (Tu616_ToByte(textColor.m[1]) << 16) |
                  (Tu616_ToByte(textColor.m[2]) << 8);
    params.m_00[0] = 0.0f;
    params.m_00[1] = 0.0f;
    params.m_94[0] = 99999.0f;
    params.m_94[1] = 40.0f;
    params.m_34 = 0xc;
    sub_0bae030(&params, e->m_text);

    Unk_HudVec2 iconSize = {0.0f, 0.0f};
    const float s = e->m_08;
    if (e->m_98)
    {
        iconSize.x = s * 40.0f;
        iconSize.y = s * 40.0f;
    }
    const float w = 0.0f + params.m_94[2];
    const float halfW = w * 0.5f;
    const float h = params.m_94[1];
    const float x = Tu616_Min(Tu616_Max(e->m_00 - halfW, 0.0f), (float)(uint64_t)g_179f820.field_08 - w);
    const float cx = halfW + x;
    float y = s * -25.0f + e->m_04;
    const float half = s * 1.5f * 40.0f * 0.5f;
    const Unk_HudVec2 center = {cx + 0.0f, y + (half + s * -150.0f)};

    Unk_HudVec2 anchor;
    float f;
    switch (e->m_14)
    {
    case 0:
        anchor.x = cx;
        anchor.y = y - h;
        f = 0.75f;
        break;
    case 1:
        anchor.x = (cx - halfW) + -10.0f;
        anchor.y = y + h * -0.5f;
        f = 0.6f;
        break;
    case 2:
    {
        float off = 0.0f;
        if (alpha != 0.0f && e->m_text[0] != '\0')
            off = iconSize.x * 0.5f + 6.0f;
        anchor.x = (halfW + cx + 10.0f) + off;
        anchor.y = y + h * -0.5f;
        f = 0.6f;
        break;
    }
    default:
        anchor.x = cx;
        anchor.y = y;
        f = 0.75f;
        break;
    }
    const float angle = e->m_10;

    // Inside the zone's radius the marker size factor is 0.
    float f2 = f;
    const Unk_Tu616Zone* pZone = (const Unk_Tu616Zone*)LookupPointer(0x0aaf85af);
    if (pZone != NULL)
    {
        const float dx = 0.5f * pZone->m_48 + pZone->m_20 - anchor.x;
        const float dy = 0.5f * pZone->m_4c + pZone->m_24 - anchor.y;
        const float d = sqrtf(dx * dx + dy * dy);
        f2 = pZone->m_04 > d ? 0.0f : f;
    }

    const float k = 0.003921569f;   // 1 / 255
    const Unk_HudVec2 dirDown = {0.0f, -1.0f};
    const Unk_HudVec2 uv0 = {0.0f, 0.0f};
    const Unk_HudVec2 uv1 = {1.0f, 1.0f};
    const Unk_Vec4f white = {{1.0f, 1.0f, 1.0f, 1.0f}};
    if (e->m_18 != 0 && (e->m_30 == 0 || e->m_14 != 3))
    {
        if (e->m_30 != 0)
        {
            const float fr = frame / 300.0f;
            const float c = cosf(angle);
            const float sn = sinf(angle);
            const float t = Tu616_Min(Tu616_Max(-(fabsf(cosf(fr * 8.0f)) + -1.0f), 0.0f), 1.0f);
            const float d = t * 20.0f + (1.0f - t) * 0.0f;
            anchor.x = d * c + anchor.x;
            anchor.y = anchor.y - d * sn;
        }
        switch (e->m_18)
        {
        case 1:
        {
            const uint32_t rgba = Tu616_PackRgba(e->m_20);
            const Unk_HudTexRef ref = Tu616_Ref(o->m_tex[4]);
            const bool twice = e->m_99;
            const float fArg = e->m_0c;
            const float sz = f2 * e->m_08 * 40.0f;
            const float r = sz * -0.5f + 0.0f;
            const float c = cosf(angle);
            const float sn = sinf(angle);
            const float dx = r * c;
            const float dy = r * sn;
            const Unk_Vec4f color0 = {{Tu616_Byte(rgba, 0) * k, Tu616_Byte(rgba, 8) * k, Tu616_Byte(rgba, 16) * k,
                                       Tu616_Byte(rgba, 24) * k}};
            Unk_Vec4f color = color0;
            const Unk_HudVec2 size = {sz, sz};
            const Unk_HudVec2 pos = {anchor.x - dx, dy + anchor.y};
            sub_0af6de0(NULL, ref, &color, true, fArg, pos, size, dirDown, uv0, uv1);
            if (twice)
            {
                color = color0;
                const Unk_HudVec2 pos2 = {anchor.x - 3.0f * dx, 3.0f * dy + anchor.y};
                sub_0af6de0(NULL, ref, &color, true, fArg, pos2, size, dirDown, uv0, uv1);
            }
            break;
        }
        case 2:
            if (e->m_9a)
            {
                const float t = f2 * (e->m_08 * -40.0f);
                y = y + (t + t);
                const float sz = f2 * e->m_08;
                sub_061f840(o, e->m_90, &anchor, Tu616_PackRgba(e->m_20), sz + sz, angle, e->m_0c);
            }
            sub_06219c0(Tu616_Ref(o->m_tex[0]), &anchor, Tu616_PackRgba(e->m_20), true, e->m_99, f2 * e->m_08,
                        angle, e->m_0c);
            sub_06219c0(Tu616_Ref(o->m_tex[1]), &anchor, Tu616_PackRgba(e->m_20), true, e->m_99, f2 * e->m_08,
                        angle, e->m_0c);
            break;
        case 3:
            sub_06219c0(Tu616_Ref(o->m_tex[12]), &anchor, Tu616_PackRgba(e->m_20), true, e->m_99, f2 * e->m_08,
                        angle, e->m_0c);
            break;
        case 4:
            sub_06219c0(Tu616_Ref(o->m_tex[0]), &anchor, Tu616_PackRgba(e->m_20), true, e->m_99, f2 * e->m_08,
                        angle, e->m_0c);
            if (e->m_9a)
            {
                // Shadow sprite (76 / 255 grey, half alpha), the icon quad, then m_tex[3].
                {
                    const uint32_t a = Tu616_ToByte(e->m_20.m[3] * 0.5f);
                    const Unk_HudTexRef ref = Tu616_Ref(o->m_tex[2]);
                    const float fArg = e->m_0c;
                    const float sz = f2 * e->m_08 * 40.0f;
                    const float r = sz * -0.5f + 0.0f;
                    const float c = cosf(0.0f);
                    const float sn = sinf(0.0f);
                    Unk_Vec4f shade = {{0.29803923f, 0.29803923f, 0.29803923f, (float)(int32_t)a * k}};
                    const Unk_HudVec2 pos = {anchor.x - r * c, sn * r + anchor.y};
                    const Unk_HudVec2 size = {sz, sz};
                    sub_0af6de0(NULL, ref, &shade, true, fArg, pos, size, dirDown, uv0, uv1);
                }
                if (e->m_90 != NULL && sub_0af9ce0(&state, sub_0af6920(sub_0af54e0(0xf518a1aa, 0)), e->m_90, NULL))
                {
                    const float hs = f2 * e->m_08;
                    const Unk_HudVec2 p1 = {hs + anchor.x, hs + anchor.y};
                    const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, e->m_20.m[3]}};
                    Unk_HudQuad quad;
                    sub_0af8000(&quad, &anchor, &p1, &color, &color, &uv0, &uv1, &white);
                    memcpy(&quad.m_100, &e->m_0c, sizeof(quad.m_100));   // float bits [V 0x620bcd]
                    sub_0af9970(&state, &quad, 1.0f);
                    sub_0af9ab0(&state, false);
                }
                {
                    const uint32_t rgba = Tu616_PackRgba(e->m_20);
                    const Unk_HudTexRef ref = Tu616_Ref(o->m_tex[3]);
                    const float fArg = e->m_0c;
                    const float sz = f2 * e->m_08 * 40.0f;
                    const float r = sz * -0.5f + 0.0f;
                    const float c = cosf(0.0f);
                    const float sn = sinf(0.0f);
                    Unk_Vec4f color = {{Tu616_Byte(rgba, 0) * k, Tu616_Byte(rgba, 8) * k, Tu616_Byte(rgba, 16) * k,
                                        Tu616_Byte(rgba, 24) * k}};
                    const Unk_HudVec2 pos = {anchor.x - r * c, sn * r + anchor.y};
                    const Unk_HudVec2 size = {sz, sz};
                    sub_0af6de0(NULL, ref, &color, true, fArg, pos, size, dirDown, uv0, uv1);
                }
            }
            break;
        default:
            break;
        }
    }

    if (e->m_30 == 3)
    {
        // Green square of side 2 * half around the centre.
        const Unk_HudTexRef ref = Tu616_Ref(o->m_tex[9]);
        const Unk_HudVec2 p0 = {center.x - half, center.y - half};
        const Unk_HudVec2 p1 = {half + center.x, half + center.y};
        const Unk_Vec4f green = {{0.0f, 1.0f, 0.0f, 1.0f}};
        Unk_HudQuad quad;
        sub_0af8000(&quad, &p0, &p1, &green, &green, &uv0, &uv1, &white);
        memcpy(&quad.m_100, &e->m_0c, sizeof(quad.m_100));
        sub_0af9630(&state, ref, &quad);
    }
    else if (e->m_30 == 2)
    {
        // Red square.
        const Unk_HudTexRef ref = Tu616_Ref(o->m_tex[8]);
        const Unk_HudVec2 p0 = {center.x - half, center.y - half};
        const Unk_HudVec2 p1 = {half + center.x, half + center.y};
        const Unk_Vec4f red = {{1.0f, 0.0f, 0.0f, 1.0f}};
        Unk_HudQuad quad;
        sub_0af8000(&quad, &p0, &p1, &red, &red, &uv0, &uv1, &white);
        memcpy(&quad.m_100, &e->m_0c, sizeof(quad.m_100));
        sub_0af9630(&state, ref, &quad);
    }
    else if (e->m_30 == 1)
    {
        const float a = e->m_20.m[3] * g_1526220;
        {
            Unk_HudRect rect;
            Tu616_ScaleRect(&rect, style.m_rectA, e->m_08);
            const Unk_Vec4f rot = {{e->m_38 * 6.2831855f + -3.1415927f, 0.0f, 0.0f, 0.0f}};
            if (sub_0af9d10(&state, (void*)&style.m_matA, &rot))
            {
                Unk_HudQuad quad;
                sub_0af8210(&quad, &rect, &center, &white, &uv0, &uv1, &white);
                sub_0af9970(&state, &quad, 1.0f);
                sub_0af9ab0(&state, false);
            }
        }
        {
            Unk_HudRect rect;
            Tu616_ScaleRect(&rect, style.m_rectB, e->m_08);
            const Unk_Vec4f rot = {{e->m_34 * 6.2831855f + -3.1415927f, 0.0f, 0.0f, 0.0f}};
            if (sub_0af9d10(&state, (void*)&style.m_matB, &rot))
            {
                Unk_HudQuad quad;
                sub_0af8210(&quad, &rect, &center, &white, &uv0, &uv1, &white);
                sub_0af9970(&state, &quad, 1.0f);
                sub_0af9ab0(&state, false);
            }
        }
        if (g_15ffd00->m_gameState->m_117c != 0)
        {
            if (sub_0af9d10(&state, (void*)&style.m_matE, NULL))
            {
                Unk_HudRect rect;
                Tu616_ScaleRect(&rect, style.m_rectE, e->m_08);
                const Unk_Vec4f color = {{1.0f, 1.0f, 1.0f, a}};
                Unk_HudQuad quad;
                sub_0af8210(&quad, &rect, &center, &color, &uv0, &uv1, &white);
                sub_0af9970(&state, &quad, 1.0f);
                sub_0af9ab0(&state, false);
            }
        }
        else if (sub_0af9d10(&state, (void*)&style.m_matC, NULL))
        {
            Unk_HudColorRect rect = style.m_rectC;
            rect.m_w = e->m_08 * rect.m_w;
            rect.m_h = e->m_08 * rect.m_h;
            rect.m_x = e->m_08 * rect.m_x;
            rect.m_y = e->m_08 * rect.m_y;
            const Unk_Vec4f color = {{e->m_20.m[0], e->m_20.m[1], e->m_20.m[2], 1.0f}};
            Unk_HudQuad quad;
            sub_0af8320(&quad, &rect, &center, &color, &uv0, &uv1, &white);
            sub_0af9970(&state, &quad, 1.0f);
            sub_0af9ab0(&state, false);
        }
        if (sub_0af9d10(&state, (void*)&style.m_matD, NULL))
        {
            Unk_HudRect rect;
            Tu616_ScaleRect(&rect, style.m_rectD, e->m_08);
            const Unk_Vec4f color = {{e->m_20.m[0], e->m_20.m[1], e->m_20.m[2], 1.0f}};
            Unk_HudQuad quad;
            sub_0af8210(&quad, &rect, &center, &color, &uv0, &uv1, &white);
            sub_0af8420(&quad, &center, -1.5707964f - e->m_10);
            sub_0af9970(&state, &quad, 1.0f);
            sub_0af9ab0(&state, false);
        }
    }

    // Bar below 1: colour from red (0) to green (1), normalised by its larger component.
    if (1.0f > e->m_a8)
    {
        const float v = e->m_a8;
        const float u = 1.0f - v;
        const float wx = v * 0.0f + u;
        const float wy = u * 0.0f + v;
        const float m = Tu616_Max(wx, wy);
        const float nx = wx / m;
        const float ny = wy / m;
        const float sz = f2 * 20.0f;
        const float sn = sinf(angle);
        const float c = cosf(angle);
        Unk_Vec4f color = {{nx, ny, 0.0f, 1.0f}};
        const Unk_HudVec2 pos = {anchor.x - sz * sn, anchor.y - sz * c};
        const Unk_HudVec2 size = {sz, sz};
        const Unk_HudVec2 dirUp = {0.0f, 1.0f};
        sub_0af6c00(NULL, Tu616_Ref(o->m_tex[13]), &color, true, true, pos, size, dirUp, uv0, uv1);
    }

    if (alpha > 0.0f && e->m_text[0] != '\0')
    {
        params.m_34 = 8;
        params.m_94[0] = 99999.0f;
        params.m_00[0] = cx - halfW;
        const float ty = y - h;
        params.m_00[1] = ty;
        sub_0baeca0(&params, e->m_text);
        if (e->m_98)
        {
            const Unk_HudTexRef ref = sub_0af54e0(0xb555d486, 1);
            const Unk_HudVec2 hs = {iconSize.x * 0.5f, iconSize.y * 0.5f};
            const Unk_HudVec2 c = {(hs.x + (cx + halfW)) + e->m_08 * 6.0f, ty + hs.y};
            const Unk_HudVec2 p0 = {c.x - hs.x, c.y - hs.y};
            const Unk_HudVec2 p1 = {hs.x + c.x, hs.y + c.y};
            const Unk_Vec4f color = {{textColor.m[0], textColor.m[1], textColor.m[2], alpha}};
            Unk_HudQuad quad;
            sub_0af8000(&quad, &p0, &p1, &color, &color, &uv0, &uv1, &white);
            memcpy(&quad.m_100, &e->m_0c, sizeof(quad.m_100));
            sub_0af9630(&state, ref, &quad);
        }
    }
}

// @func 0x006219c0
// Sprite of `ref` at *pPos + offset, size 40 * size, angle a, colour from the packed word (r, g, b,
// a bytes / 255), rotated, distance argument f.  Rotated: direction (cos a, -sin a) and offset
// r (-cos a, sin a) with r = -0.25 * 40 size; else direction (0, -1) and r = -0.5 * 40 size.  With
// `twice` a second sprite at 3 times the offset.  [V]
void sub_06219c0(Unk_HudTexRef ref, const Unk_HudVec2* pPos, uint32_t rgba, bool rotated, bool twice, float size,
                 float angle, float f)
{
    const float sz = size * 40.0f;
    Unk_HudVec2 dir;
    Unk_HudVec2 off;
    if (rotated)
    {
        dir.x = cosf(angle);
        dir.y = -sinf(angle);
        const float r = sz * -0.25f + 0.0f;
        off.x = -(r * cosf(angle));
        off.y = r * sinf(angle);
    }
    else
    {
        const float r = sz * -0.5f + 0.0f;
        off.x = -(r * cosf(angle));
        off.y = r * sinf(angle);
        dir.x = 0.0f;
        dir.y = -1.0f;
    }
    const float k = 0.003921569f;
    Unk_Vec4f color = {{Tu616_Byte(rgba, 0) * k, Tu616_Byte(rgba, 8) * k, Tu616_Byte(rgba, 16) * k,
                        Tu616_Byte(rgba, 24) * k}};
    const Unk_HudVec2 sprSize = {sz, sz};
    const Unk_HudVec2 uv0 = {0.0f, 0.0f};
    const Unk_HudVec2 uv1 = {1.0f, 1.0f};
    const Unk_HudVec2 pos = {off.x + pPos->x, off.y + pPos->y};
    sub_0af6de0(NULL, ref, &color, true, f, pos, sprSize, dir, uv0, uv1);
    if (twice)
    {
        const Unk_HudVec2 pos2 = {off.x * 3.0f + pPos->x, off.y * 3.0f + pPos->y};
        sub_0af6de0(NULL, ref, &color, true, f, pos2, sprSize, dir, uv0, uv1);
    }
}
