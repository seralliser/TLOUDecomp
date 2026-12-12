// TU 331 (0x286800..0x286c13, 29 functions).  Reconstruction by o55-gply-23.
// Path unknown: no source-path or assert string.  The TU registers CameraControlKnockedDown
// (type record "CameraControlKnockedDown", parent "CameraControlFollow") and its configuration
// "kCameraKnockedDown"; it sits between TU 330 and TU 332 (both without a path), before
// t1ps4/src/game/camera/camera-interface.cpp (TU 337).  Module: t1ps4 game camera.
//
// Besides the class itself the TU holds the out-of-line copies of header-inline code used by
// every camera TU:
//  * Unk_CameraKind / Unk_CameraPriority / Unk_CameraConfig constructors (0x286840..0x286860,
//    called by 20 static initialisers);
//  * CameraControl's inline virtual slots 0x286990..0x286a60 (bodies in unk/camera.h; @func
//    markers below, the vtable of CameraControlKnockedDown emits them here);
//  * CameraControlFollow's inline virtual slots 0x286a00, 0x286a70..0x286ad0, written here
//    out of line (declared in unk/camera.h).
// The destructor 0x286900 inlines ~CameraControlFollow (vtable 0x149ce88, the two sphere cast
// jobs, ~CameraControl); here it is the call to the out-of-line destructor of camera-follow.cpp,
// so it does not byte-match.
//
// Names: CameraControlKnockedDown, its factory and destructors (type record and DB names,
// string-evidence).  No new names.
#include <stddef.h>
#include <stdint.h>

#include "unk/simd-vec.h"
#include "unk/process.h"       // StringToStringId, sub_0beb8e0, sub_0bebaa0, g_1520448, __cxa_atexit
#include "unk/ndlib-util.h"    // Unk_TypeRecord
#include "unk/camera.h"        // CameraControlFollow, CameraControlKnockedDown, Unk_CameraConfig

void* operator new(size_t size);
inline void* operator new(size_t, void* p) noexcept { return p; }

// Type record "CameraControlKnockedDown" (.bss 0x1588710).
Unk_TypeRecord g_1588710;

// @func 0x00286800 sym=_ZL36CameraControlKnockedDown_TypeFactoryPvS_
// Name: DB 'CameraControlKnockedDown::$TypeFactory' [string-evidence].
__attribute__((used)) static void* CameraControlKnockedDown_TypeFactory(void* a, void* pMem)
{
    (void)a;
    if (pMem == NULL)
        pMem = operator new(0x8740);
    return new (pMem) CameraControlKnockedDown;
}

// @func 0x00286840
// Packs a 4-bit class (bits 28..31) and a 28-bit index.
Unk_CameraKind::Unk_CameraKind(U32 hi, U32 lo)
{
    m_value = (hi << 28) | (lo & 0xfffffff);
}

// @func 0x00286850
Unk_CameraPriority::Unk_CameraPriority(I32 v)
{
    m_value = v;
}

// @func 0x00286860
// Fills the record, then registers it (sub_0a26d30, tail call).
Unk_CameraConfig::Unk_CameraConfig(const char* name, const char* className, Unk_CameraStartInfo* pDefault,
                                   U32 size, Unk_CameraKind kind, Unk_CameraPriority priority)
    : m_name(name), m_classId(StringToStringId(className, true)), m_pDefault(pDefault), m_size(size),
      m_kind(kind), m_priority(priority)
{
    sub_0a26d30(this);
}

// @func 0x002868c0
// Default DC settings id of the knocked-down camera (SID 0x731a67c2; the string is UNRESOLVED).
StringId32 CameraControlKnockedDown::vf_2b0()
{
    return 0x731a67c2;
}

// @func 0x002868d0
// Start: the follow camera's start, whose blend is discarded; blends in over 0x96 ticks
// (0.5 s) with curve 2.
Unk_CameraBlend CameraControlKnockedDown::vf_188(const Unk_CameraStartInfo& info)
{
    CameraControlFollow::vf_188(info);
    Unk_CameraBlend blend;
    blend.m_time.m_value = 0x96;
    blend.m_curve = 2;
    return blend;
}

// @func 0x00286900
// @func 0x00286940 sym=_ZN24CameraControlKnockedDownD0Ev
CameraControlKnockedDown::~CameraControlKnockedDown()
{
}

// @func 0x00286990 sym=_ZN13CameraControl6vf_180Ev
// @func 0x002869a0 sym=_ZN13CameraControl6vf_1a0Ev
// @func 0x002869b0 sym=_ZN13CameraControl6vf_1b0Ev
// @func 0x002869c0 sym=_ZN13CameraControl6vf_1d8Ev
// @func 0x002869d0 sym=_ZN13CameraControl6vf_1e8Ev
// @func 0x002869e0 sym=_ZN13CameraControl6vf_1f0Ev
// @func 0x002869f0 sym=_ZN13CameraControl6vf_1f8Ev
// (inline in CameraControl, unk/camera.h: false / empty / empty / 0 / true / false / field_134)

// @func 0x00286a00
bool CameraControlFollow::vf_200()
{
    return true;
}

// @func 0x00286a10 sym=_ZN13CameraControl6vf_208Ev
// @func 0x00286a20 sym=_ZN13CameraControl6vf_218Ev
// @func 0x00286a30 sym=_ZN13CameraControl6vf_220Ev
// @func 0x00286a40 sym=_ZN13CameraControl6vf_238Ev
// @func 0x00286a50 sym=_ZN13CameraControl6vf_248Ev
// @func 0x00286a60 sym=_ZN13CameraControl6vf_250Ev
// (inline in CameraControl: 0 / true / 0 / true / -1.0f (.rodata 0x10be060) / false)

// @func 0x00286a70
bool CameraControlFollow::vf_258()
{
    return field_8628;
}

// @func 0x00286a80
bool CameraControlFollow::vf_280()
{
    return true;
}

// @func 0x00286a90
void CameraControlFollow::vf_298(const Unk_Vec4& v)
{
    field_86c0 = v;
    field_86b1 = true;
}

// @func 0x00286ab0
Unk_Vec4 CameraControlFollow::vf_308(const Unk_Vec4& v)
{
    return v;
}

// @func 0x00286ac0
void CameraControlFollow::vf_338()
{
}

// @func 0x00286ad0
const Unk_CameraFollowSettings* CameraControlFollow::vf_340()
{
    return &g_1589be0;
}

// ===========================================================================
// Static initialiser (0x286ae0): type "CameraControlKnockedDown" (parent "CameraControlFollow",
// 0xc000) and the configuration "kCameraKnockedDown" (start info .bss 0x15887a0).
// ===========================================================================
static const char kCameraControlKnockedDownName[] = "CameraControlKnockedDown";

// @func 0x00286ae0 sym=_GLOBAL__sub_I_tu_0331.cpp
static void RegisterCameraControlKnockedDownType()
{
    StringId32 id = StringToStringId(kCameraControlKnockedDownName, true);
    sub_0beb8e0(&g_1588710, (void*)kCameraControlKnockedDownName, id, CameraControlKnockedDown_TypeFactory,
                0xc000, StringToStringId("CameraControlFollow", true));
    __cxa_atexit((void (*)(void*))sub_0bebaa0, &g_1588710, g_1520448);
}
static struct Unk_Init331 { Unk_Init331() { RegisterCameraControlKnockedDownType(); } } s_init331;

Unk_CameraFollowStartInfo g_15887a0;
Unk_CameraConfig          g_1588800("kCameraKnockedDown", kCameraControlKnockedDownName, &g_15887a0, 0x60,
                                    Unk_CameraKind(2, 0), Unk_CameraPriority(2));
