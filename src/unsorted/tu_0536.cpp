// Reconstruction of TU 536 (0x522ec0..0x523032, 5 functions) by o55-weap-1.
// No source-path string; the TU sits between player/player-aim-recoil.cpp (TU 535) and
// player/player-script-funcs.cpp (TU 537).  Module: game/player (tu_modules.csv, neighbour
// interpolation, medium).
//
// A script-manager observer (vtable 0x14bd758, 8 slots; the object g_1520288 lives in .data, so
// it is constant-initialised) registered by sub_0522ed0 (caller GameInitInternal).  When module
// 0x8d5d43f6 is (re)loaded, slot +0x28 copies eleven 32-bit tunables of the player globals
// g_15f5110 (+0xe4..+0x140) and g_15e19d0 from script symbols, each keeping its current value
// when the symbol is missing.  Slots 0x18/0x20/0x30/0x38 are empty bodies in other TUs (folded).
// The base class overlay repeats vox-remap.cpp's (same layout, file-local in every user).
// Names are placeholders; the tunables' roles are UNRESOLVED.
#include <stddef.h>
#include <stdint.h>

#include "unk/script.h"        // LookupPointerOrDefault, sub_0bba720 (RegisterObserver)
#include "unk/game-object.h"   // types game-player.h relies on
#include "unk/game-player.h"   // g_15f5110, g_15e19d0

void operator delete(void* p) noexcept;

struct Unk_ScriptObserverArg
{
    uint32_t m_value;
    Unk_ScriptObserverArg() {}
    Unk_ScriptObserverArg(const Unk_ScriptObserverArg& o) : m_value(o.m_value) {}
};
class Unk_ScriptObserver
{
public:
    virtual ~Unk_ScriptObserver() {}
    virtual void vf_10(uint32_t a, uint32_t b, uint32_t key, void* pSymbol, uint64_t e,
                       Unk_ScriptObserverArg arg);
    virtual void vf_18(uint32_t a, uint32_t b, uint32_t key, uint64_t d, uint64_t e, uint64_t f,
                       uint64_t g, Unk_ScriptObserverArg arg);
    virtual void vf_20(uint32_t a, uint32_t b, uint32_t key, void* pSymbol, Unk_ScriptObserverArg arg);
    virtual void vf_28(uint32_t a, Unk_ScriptObserverArg arg);
    virtual void vf_30(uint32_t a, Unk_ScriptObserverArg arg, I64 delta, uintptr_t lo, uintptr_t hi);
    virtual void vf_38(uint32_t a, Unk_ScriptObserverArg arg);

    Unk_ScriptObserver* m_next;    // +0x08
    Unk_ScriptObserver* m_prev;    // +0x10
    uint32_t            m_key;     // +0x18
    const char*         m_file;    // +0x20
    uint32_t            m_line;    // +0x28
};

class Unk_Observer_14bd758 : public Unk_ScriptObserver
{
public:
    virtual ~Unk_Observer_14bd758();
    virtual void vf_10(uint32_t a, uint32_t b, uint32_t key, void* pSymbol, uint64_t e,
                       Unk_ScriptObserverArg arg);
    virtual void vf_28(uint32_t a, Unk_ScriptObserverArg arg);
};

extern Unk_Observer_14bd758 g_1520288;   // .data (constant-initialised object) [V 0x522ed0]

// @func 0x00522ec0 sym=_ZN20Unk_Observer_14bd758D2Ev
Unk_Observer_14bd758::~Unk_Observer_14bd758()
{
}

// @func 0x00522ed0
void sub_0522ed0()
{
    sub_0bba720(&g_1520288);
}

// @func 0x00522ee0 sym=_ZN20Unk_Observer_14bd758D0Ev
// (deleting destructor: operator delete only)

// @func 0x00522ef0 sym=_ZN20Unk_Observer_14bd7585vf_10EjjjPvm21Unk_ScriptObserverArg
void Unk_Observer_14bd758::vf_10(uint32_t, uint32_t, uint32_t, void*, uint64_t, Unk_ScriptObserverArg)
{
}

// Copy a 32-bit tunable from a script symbol, keeping the current value as default.
static inline void Unk_LoadTunable(uint32_t id, uint32_t* p)
{
    *p = *(const uint32_t*)LookupPointerOrDefault(id, p);
}
#define UNK_T(off) ((uint32_t*)(g_15f5110 + (off)))

// @func 0x00522f00 sym=_ZN20Unk_Observer_14bd7585vf_28Ej21Unk_ScriptObserverArg
void Unk_Observer_14bd758::vf_28(uint32_t moduleId, Unk_ScriptObserverArg)
{
    if (moduleId != 0x8d5d43f6)
        return;
    Unk_LoadTunable(0xdc59d8d3, UNK_T(0xe8));
    Unk_LoadTunable(0xbb1261ab, UNK_T(0xe4));
    Unk_LoadTunable(0xd05f8dd7, UNK_T(0xec));
    Unk_LoadTunable(0x94f6d29b, UNK_T(0xf0));
    Unk_LoadTunable(0xa53a9f74, UNK_T(0xf4));
    Unk_LoadTunable(0xac6e6a19, UNK_T(0xf8));
    Unk_LoadTunable(0x73a16136, UNK_T(0xfc));
    Unk_LoadTunable(0x24ccf707, UNK_T(0x100));
    Unk_LoadTunable(0x466f2111, UNK_T(0x10c));
    Unk_LoadTunable(0x0b97c5ee, UNK_T(0x140));
    Unk_LoadTunable(0x71e35585, &g_15e19d0);
}
