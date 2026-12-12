// Reconstruction of TU 1155 (0xa26aa0..0xa26d67, 7 functions) by o55-weap-1.
// No source-path string; the TU follows ndlib/camera/camera-location.cpp (TU 1154).  The ndlib
// per-TU helper pair and the camera configuration helpers (unk/camera.h): the text of a packed
// camera kind, a lookup in a four-entry text table, configuration registration (keeps the
// largest configuration size), the empty Unk_CameraConfig destructor (registered with atexit by
// every configuration), and the size accessor.  The two relro tables (0x14eb8d0, 0x14eb910)
// are clang switch lookup tables: the switches below reproduce them.
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/camera.h"            // Unk_CameraConfig, Unk_CameraKind, Unk_CameraStartInfo
#include "unk/corelib-memory.h"    // sub_0c811e0, Unk_AllocContext
#include "stdio.h"                 // snprintf (compat)

static U32 g_172e0d0;   // largest registered configuration size [V 0xa26d3c]

// @func 0x00a26aa0 sym=_ZL11sub_0a26aa0PcmPKcz
// @func 0x00a26b60 sym=_ZL11sub_0a26b60PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0a26aa0, sub_0a26b60)

// @func 0x00a26c80
char* sub_0a26c80(const Unk_CameraKind* pKind)
{
    U32 value = pKind->m_value;
    U32 index = value & 0xfffffff;
    const char* pClass;
    switch (value >> 28) {   // class names [V lookup table 0x14eb8d0]
    case 0: pClass = "Invalid"; break;
    case 1: pClass = "Player"; break;
    case 2: pClass = "Gameplay"; break;
    case 3: pClass = "Designer"; break;
    case 4: pClass = "Special"; break;
    case 5: pClass = "Forced"; break;
    case 6: pClass = "Journal"; break;
    default: pClass = "???"; break;
    }
    Unk_AllocContext ctx;
    ctx.field_00 = 0xb;
    char* pBuf = (char*)sub_0c811e0(0x20, &ctx);
    snprintf(pBuf, 0x20, index > 0xfff ? "%s:0x%X" : "%s:%u", pClass, index);
    return pBuf;
}

// @func 0x00a26d10
// Name of a camera priority (Unk_CameraPriority) [V lookup table 0x14eb910]; no recorded callers.
const char* sub_0a26d10(const Unk_CameraPriority* pPriority)
{
    switch (pPriority->m_value) {
    case 1: return "Bottom";
    case 2: return "Normal";
    case 3: return "Override";
    case 4: return "Top";
    default: return NULL;
    }
}

// @func 0x00a26d30
void sub_0a26d30(Unk_CameraConfig* pConfig)
{
    Unk_CameraStartInfo* pDefault = pConfig->m_pDefault;
    pDefault->m_kind = pConfig->m_kind.m_value;
    if (g_172e0d0 < pConfig->m_size)
        g_172e0d0 = pConfig->m_size;
}

// @func 0x00a26d50 sym=_ZN16Unk_CameraConfigD2Ev
Unk_CameraConfig::~Unk_CameraConfig()
{
}

// @func 0x00a26d60
U32 sub_0a26d60(void)
{
    return g_172e0d0;
}
