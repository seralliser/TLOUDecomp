// Cutscene area declarations (shared/src/gamelib/cutscene/, TUs 748-754, 976, 752).
// NOT an original header.  Owner: o55-gcut-1 (first author, for nd-cutscene-loader.cpp, TU 976).
// Others may append; do not reorder existing declarations.
// Evidence tags: [V] read/written as described (address), [N] name from image text, [I] inferred.
#ifndef UNK_CUTSCENE_H
#define UNK_CUTSCENE_H

#include <stddef.h>
#include <stdint.h>

#include "unk/process.h"   // Process, U32, I32, StringId32

// ---- cutscene-util.cpp (TU 748) / cutscene-table.cpp (TU 754) ----
struct Unk_Cutscene;
Process*      sub_07553b0(uint32_t id);   // 0x7553b0 cutscene process by id [I]
Unk_Cutscene* sub_075cfb0(U32 id);        // 0x75cfb0 logged-in cutscene by id [I]

// ---- nd-cutscene-loader.cpp (TU 976) ----
// DC sequence information a loader is spawned with.  Only the offsets the loader reads. [V 0x959e60]
struct Unk_CutsceneSeqEntry         // 0x18 bytes [V stride]
{
    U8          pad_00[8];
    StringId32  m_id;               // +0x08 [V] cutscene id (sub_075cfb0)
    U8          pad_0c[0xc];
};
struct Unk_CutsceneSeqLevel         // 0x10 bytes [V stride]; read as an Unk_LevelNameId {m_string, m_id}
{
    const char* m_string;           // +0x00 [V 0x7a67b0]
    StringId32  m_id;               // +0x08 [V 0x7a67b0]
    U32         pad_0c;
};
struct Unk_CutsceneSeqInfo
{
    const char*            m_name;        // +0x00 [V] printed as 'Cutscene %s'; actor want-load name
    U32                    m_id;          // +0x08 [V] cutscene process id (sub_07553b0)
    U32                    pad_0c;
    U32                    m_numEntries;  // +0x10 [V]
    U32                    pad_14;
    Unk_CutsceneSeqEntry*  m_entries;     // +0x18 [V]
    U8                     pad_20[8];
    I32                    m_numLevels;   // +0x28 [V]
    U32                    pad_2c;
    Unk_CutsceneSeqLevel*  m_levels;      // +0x30 [V]
};
// Spawn info user data (Unk_ProcessSpawnInfo::field_28): 'NdCutsceneLoaderSpawnInfo expected!' [N]
struct NdCutsceneLoaderSpawnInfo
{
    const Unk_CutsceneSeqInfo* m_pSeq;   // +0x00 [V] 'No DC Sequence Information specified!'
    I32                        m_index;  // +0x08 [V] entry index, < 0 = all entries
    bool                       m_flag;   // +0x0c [V] forwarded with event 0xc02fc362 [I role]
};

extern Unk_TypeRecord g_16e2bc0;          // type record "NdCutsceneLoader" (parent "Process") [N]
Process* sub_0959d90(Process* p);         // 0x959d90 checked cast to NdCutsceneLoader [I]
const Process* sub_0959dd0(const Process* p);   // 0x959dd0 same, const [I]
const char* sub_095a1d0(const Process* p);      // 0x95a1d0 sequence name
uint32_t sub_095a2f0(Process* p);         // 0x95a2f0 sequence cutscene id

// ---- cutscene-capture.cpp (TU 752) ----
extern U8 g_1520560[];   // capture settings bytes: +4 enable gate (0x75a370), +5 double resolution (0x75a3a0) [V]

// cutscene-util.cpp (TU 748), same prototype as the definition; declared by o55-ndmisc-2 for
// frame-params.cpp (DisableGameFrame reads byte +0x13d of the result) [V 0x9b21cc].
void* sub_0755580();   // 0x755580

// ---- nd-cutscene.cpp (TU 975), appended by o55-glib-3 ----
// Cutscene data as NdCutscene reads it.  cutscene-table.cpp (TU 754) has a file-local partial
// copy of Unk_Cutscene (+0x18 m_id, +0x60 m_pArtGroup) that agrees with this one; a TU must not
// include both until that copy is dropped.  Offsets [V] from TU 975 unless noted; roles [I].
struct Locator;
struct Unk_ArtGroup;
struct Unk_BgLightTable;   // unk/render.h
struct Unk_CsActorEntry             // 0x30 bytes [V stride 0x956f1a]
{
    U8          pad_00[0x10];
    U32         m_id;               // +0x10 [V] actor id looked up in the controller (sub_0756e40)
    U32         pad_14;
    U32         m_18;               // +0x18 [V 0x956f8f] passed to sub_0ad0d90 with the actor's draw control
    U32         pad_1c;
    const U32*  m_clipAnims;        // +0x20 [V 0x956fcd] indexed by the clock's clip
    U8          pad_28[8];
};
struct Unk_CsTrackEntry             // 0x10 bytes [V stride 0x959357]
{
    U32         m_00;               // +0x00 [V] key of sub_0959330
    U32         m_04;               // +0x04 [V] key of sub_0959380
    U8          pad_08[8];
};
struct Unk_CsAttachEntry            // 0x10 bytes [V stride 0x957269]
{
    U32            m_id;            // +0x00 [V] attach point id
    U32            pad_04;
    const Locator* m_pLoc;          // +0x08 [V] attach point offset
};
struct Unk_Cutscene
{
    const char*        m_name;          // +0x00 [V 0x957ae9] printed as 'Cutscene %s'
    U8                 pad_08[0x10];
    U32                m_id;            // +0x18 [V] (sub_0956d00; cutscene-table.cpp)
    U32                pad_1c;
    I32                m_20;            // +0x20 [V 0x958395] frame compared with the playback end [I]
    U8                 pad_24[0xc];
    U32                m_30;            // +0x30 [V 0x9570cc]
    U32                pad_34;
    I32                m_numActors;     // +0x38 [V] entries of m_actors
    U32                m_numCameras;    // +0x3c [V] 'Cutscene has no cameras!'
    I32                m_numTracks;     // +0x40 [V] entries of m_tracks
    I32                m_numAttach;     // +0x44 [V] entries of m_attach
    I32                m_numGenAttach;  // +0x48 [V] attach points named by sub_0be8750(0xf9918b05, i)
    U32                pad_4c;
    Unk_CsActorEntry*  m_actors;        // +0x50 [V]
    U8                 pad_58[8];
    Unk_ArtGroup*      m_pArtGroup;     // +0x60 (cutscene-table.cpp)
    void*              m_68;            // +0x68 [V 0x958498] camera data
    Unk_CsTrackEntry*  m_tracks;        // +0x70 [V]
    Unk_CsAttachEntry* m_attach;        // +0x78 [V]
    void*              m_80;            // +0x80 [V 0x959452]
    Unk_BgLightTable*  m_pLights;       // +0x88 [V] passed to sub_0a60830 / sub_0a60c20
};
// Cutscene playback clock (cutscene-util.cpp, TU 748, 0x90 bytes [V operator new 0x956962]).
// cutscene-util.cpp has a file-local copy with the same layout and member functions; the fields
// +0x30..+0x50 are the ones the inlined constructor clears [V 0x956985].
struct Unk_CutsceneClock
{
    Unk_CutsceneClock() : m_30(0), m_34(0), m_3c(0), m_4c(0), m_50(0) {}
    bool Update(bool loop);                  // 0x755030
    bool SetFrame(float frame, bool loop);   // 0x755000
    bool Advance(float delta, bool loop);    // 0x755280
    bool Seek(float frame);                  // 0x7552b0

    U32   m_numFrames;       // +0x00
    U32   m_framesPerClip;   // +0x04
    float m_frameRate;       // +0x08 [I]
    U32   pad_0c;
    float m_frame;           // +0x10
    float m_prevFrame;       // +0x14
    float m_delta;           // +0x18
    U8    pad_1c[0x14];
    U32   m_30;              // +0x30
    U32   m_34;              // +0x34
    U8    pad_38[4];
    U32   m_3c;              // +0x3c
    U8    pad_40[0xc];
    U32   m_4c;              // +0x4c
    U32   m_50;              // +0x50
    U8    pad_54[0x14];
    float m_overflow;        // +0x68
    U32   m_frameIndex;      // +0x6c
    U32   m_nextFrameIndex;  // +0x70
    float m_frameFrac;       // +0x74
    U32   m_clip;            // +0x78
    U32   m_prevClip;        // +0x7c
    float m_clipFrac;        // +0x80
    U32   m_lastClip;        // +0x84
    bool  m_clipChanged;     // +0x88
    bool  m_wrapped;         // +0x89
    U8    pad_8a[2];
    float m_lastClipScale;   // +0x8c
};
void sub_0754f40(Unk_CutsceneClock* pClock, const uint8_t* pCutscene);   // 0x754f40 init from a cutscene (curated signature)

// nd-cutscene-controller.cpp (TU 749, not reconstructed): per-actor lookups in the controller's
// 0x120-byte actor records (count +0x410, array +0x418, id at record +0x10) [V 0x756e40, 0x756f10].
struct Unk_CsActorAnimInfo          // record +0x20
{
    U8    pad_00[0xc];
    float m_0c;                     // +0x0c [V 0x95732e]
    U8    pad_10[8];
    float m_18;                     // +0x18 [V 0x958380] start offset in seconds [I]
    U8    pad_1c[0x18];
    U32   m_34;                     // +0x34 [V 0x9573ea]
};
Process*             sub_0756e40(Process* pController, U32 actorId);   // 0x756e40 actor process or NULL
Unk_CsActorAnimInfo* sub_0756f10(Process* pController, U32 actorId);   // 0x756f10 or NULL

// nd-cutscene.cpp (TU 975): accessors called by TUs 749-752 (the argument is an NdCutscene).
U32         sub_0956d00(const Process* pCutscene);   // 0x956d00 m_pCutscene->m_id
const char* sub_0956d10(const Process* pCutscene);   // 0x956d10 m_pCutscene->m_name

// TU 1126 (no path, not reconstructed): 0x18-byte array object NdCutscene keeps at +0x148.
// [V 0xa0cbe0 clears +0x00..+0x0f; 0xa0cbf0 allocates count * 0x20 bytes (align 0x10); 0xa0ccd0
// returns element i; 0xa0cc40 relocates m_data].  Roles [I].
struct Unk_Tu1126Array
{
    U8* m_data;      // +0x00 [V]
    U32 m_capacity;  // +0x08 [V]
    U32 m_count;     // +0x0c [V]
    U32 m_10;        // +0x10 [V]
    U32 m_14;        // +0x14 [V]
};
void sub_0a0cbe0(Unk_Tu1126Array* pArr);                                    // 0xa0cbe0 construct
void sub_0a0cbf0(Unk_Tu1126Array* pArr, U32 capacity);                      // 0xa0cbf0 allocate
void sub_0a0cc40(Unk_Tu1126Array* pArr, I64 delta, uintptr_t lo, uintptr_t hi);   // 0xa0cc40 relocate

#endif // UNK_CUTSCENE_H
