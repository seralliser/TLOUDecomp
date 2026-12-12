// Reconstruction of TU 1168 (0xa42740..0xa4298c, 5 functions) by o55-weap-1.
// No source-path string; the TU sits between ndlib/fx/lensflare.cpp (TU 1167) and
// ndlib/io/snd-streaming.cpp (TU 1169).  The ndlib per-TU helper pair, the script native
// "spawn-os-process" (prints that it is only available on Windows and returns 0), an empty hook
// called by tu_1060.cpp, and the static initialiser registering the native.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/script.h"       // Unk_ScriptValue, Unk_ScriptNativeRecord, sub_0bc3b70, StringToStringId
#include "unk/ndlib-util.h"   // sub_0bedd70, sub_0a42940

#ifndef RECON_REGISTER_NATIVE
#define RECON_REGISTER_NATIVE(rec, name, func)                     \
    do {                                                           \
        Unk_ScriptNativeFn fn_ = (func);                           \
        sub_0bc3b70(&(rec), &fn_, StringToStringId((name), true)); \
    } while (0)
#endif

// @func 0x00a42740 sym=_ZL11sub_0a42740PcmPKcz
// @func 0x00a42800 sym=_ZL11sub_0a42800PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a42740, sub_0a42800)

// @func 0x00a42920
// Native "spawn-os-process" [string-evidence: registration name].
static Unk_ScriptValue sub_0a42920(int, Unk_ScriptValue*, const void*)
{
    sub_0bedd70("spawn-os-process is only available on Windows!\n");
    Unk_ScriptValue r;
    r.m_u64 = 0;
    return r;
}

// @func 0x00a42940
void sub_0a42940(void)
{
}

Unk_ScriptNativeRecord g_173f628;   // "spawn-os-process"

// @func 0x00a42950 sym=_GLOBAL__sub_I_tu_1168.cpp
// Static initialiser: registers the native.
static void RegisterNatives()
{
    RECON_REGISTER_NATIVE(g_173f628, "spawn-os-process", sub_0a42920);
}
static struct Unk_Init1168 { Unk_Init1168() { RegisterNatives(); } } s_init1168;
