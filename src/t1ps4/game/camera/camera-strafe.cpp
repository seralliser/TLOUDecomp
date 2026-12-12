// t1ps4/src/game/camera/camera-strafe.cpp (TU 338, 0x28d8e0..0x29ba8d, 92 functions; 11
// reconstructed here).  Reconstruction by o55-gply-23.  Path: the assert file string of
// SetCameraSettings (0x29ab27), unique to this TU.
//
// CameraControlStrafe (type record g_158a688 "CameraControlStrafe", parent "CameraControl";
// vtable 0x149c658, 79 slots; 0x1cc0 bytes from the factory 0x28d8e0) and the script natives
// that select its DC settings per movement mode.  Reconstructed here: the natives and their
// helper SetCameraSettings.
//
// Not reconstructed (no claims held): the CameraControlStrafe class (factory 0x28d8e0 with an
// inlined constructor, members at +0x1d0 (constructor 0x29a8d0), +0x220 (Unk_Camera8440),
// +0x570 (constructor 0x29af80), +0x1c6c (constructor 0x2f01a0); not declared yet), its methods
// (most of them large vector maths: 0x28de50, 0x28fd30, 0x291a60, 0x2961a0, ...), and the static
// initialiser 0x29b770 (type record, "kCameraStrafe", the native records), which needs the
// factory.
//
// Names: SetCameraSettings (assert function name, already in the DB) and the natives
// ('$script::...' registration strings, already in the DB).  No new names.
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"          // RECON_ASSERT_FAIL
#include "unk/gamelib-script.h"  // ScriptArgIterator, Unk_SV, g_1520710, g_1520714
#include "unk/script.h"          // LookupPointerOrDefault
#include "unk/state-script.h"    // g_1642b90, sub_0776d40
#include "unk/ndlib-io.h"        // sub_0bcbce0, sub_0bca830
#include "unk/ndlib-util.h"      // sub_0be8750

#define CAMERA_STRAFE_FILE "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/camera/camera-strafe.cpp"

// Settings ids of the strafe camera per screen (.bss 0x158a830, 2 x 0x20 bytes), timed values
// set by SetCameraSettings and read by 0x2995d0 / 0x299700.  Roles of the slots from the
// natives that set them [I].  Only this TU references them.
struct Unk_StrafeSettingsIds
{
    U32 m_idle;             // +0x00 camera-set-strafe-idle
    U32 m_flashlight;       // +0x04 camera-set-flashlight
    U32 m_run;              // +0x08 camera-set-strafe-run
    U32 m_sprint;           // +0x0c camera-set-strafe-sprint
    U32 m_crouch;           // +0x10 camera-set-strafe-crouch
    U32 m_flashlightCrouch; // +0x14 camera-set-flashlight-crouch
    U32 m_jump;             // +0x18 camera-set-strafe-jump
    U32 m_melee;            // +0x1c camera-set-strafe-melee
};
Unk_StrafeSettingsIds g_158a830[2];
// .bss 0x158a870 / 0x158a874: set by set-e3-hack-crouch-camera-settings and
// camera-set-push-pull-override.  The static initialiser 0x29b770 (not reconstructed) stores 0
// into both [V 0x29b8b4, 0x29b8c1].
U32 g_158a870;
U32 g_158a874;

// @func 0x0029a960 sym=_ZL17SetCameraSettingsiP17ScriptArgIterator
// Name: assert function 'SetCameraSettings' [string-evidence].  Arguments: settings id, priority
// (clamped to >= 0, + 100) and screen (clamped to 0..1).  The id is the timed value of the
// slot selected by `type`, keyed by sub_0be8750(type, screen).  The switch compares are signed
// (jg), so `type` is a signed int.
static void SetCameraSettings(I32 type, ScriptArgIterator* pArgs)
{
    U32 settingsId = pArgs->sub_0811a90(0, g_1520714);
    I32 priority = pArgs->sub_08119f0(0, g_1520714);
    if (priority < 0)
        priority = 0;
    I32 screen = pArgs->sub_08119f0(0, g_1520714);
    if (screen < 0)
        screen = 0;
    screen = screen < 2 ? screen : 1;
    if (settingsId == 0)
        return;
    if (LookupPointerOrDefault(settingsId, NULL) == NULL)
    {
        // The %s argument is "" in this build (.rodata 0x10bf588) [V 0x29aa45].
        sub_0776d40(&g_1642b90, "camera-set-strafe: settings not found %s \n", "");
        return;
    }
    U32 key = sub_0be8750(type, screen, true);
    U32* pSlot = NULL;
    switch (type)
    {
    case (I32)0xf8fddc9e: pSlot = &g_158a830[screen].m_idle; break;
    case (I32)0xadf27aa8: pSlot = &g_158a830[screen].m_flashlight; break;
    case (I32)0x7d7a8017: pSlot = &g_158a830[screen].m_run; break;
    case (I32)0xd0691780: pSlot = &g_158a830[screen].m_sprint; break;
    case (I32)0x0ec06d5f: pSlot = &g_158a830[screen].m_crouch; break;
    case (I32)0xbacd6e19: pSlot = &g_158a830[screen].m_flashlightCrouch; break;
    case (I32)0x8e2714fc: pSlot = &g_158a830[screen].m_jump; break;
    case (I32)0x1521c3f1: pSlot = &g_158a830[screen].m_melee; break;
    default:
        RECON_ASSERT_FAIL("false", CAMERA_STRAFE_FILE, "SetCameraSettings", "", 0xc7a);
        break;
    }
    I32 duration = 0x1e;
    sub_0bca830(key, pSlot, &settingsId, priority + 100, &duration, 1.0f);
}

// @func 0x0029a910 sym=_ZL11sub_029a910iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-idle' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029a910(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0xf8fddc9e, &it);
    return Unk_SV(0);
}

// @func 0x0029ab80 sym=_ZL11sub_029ab80iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-run' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029ab80(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0x7d7a8017, &it);
    return Unk_SV(0);
}

// @func 0x0029abd0 sym=_ZL11sub_029abd0iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-sprint' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029abd0(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0xd0691780, &it);
    return Unk_SV(0);
}

// @func 0x0029ac20 sym=_ZL11sub_029ac20iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-crouch' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029ac20(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0x0ec06d5f, &it);
    return Unk_SV(0);
}

// @func 0x0029ac70 sym=_ZL11sub_029ac70iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-jump' [string-evidence].  Expects 2 arguments (the others 1).
__attribute__((used)) static Unk_ScriptValue sub_029ac70(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 2);
    SetCameraSettings((I32)0x8e2714fc, &it);
    return Unk_SV(0);
}

// @func 0x0029acc0 sym=_ZL11sub_029acc0iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-flashlight' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029acc0(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0xadf27aa8, &it);
    return Unk_SV(0);
}

// @func 0x0029ad10 sym=_ZL11sub_029ad10iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-push-pull-override' [string-evidence].  Timed value g_158a874
// (key 0x7c2f7800, default 0, priority 100, 30 frames).
__attribute__((used)) static Unk_ScriptValue sub_029ad10(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    U32 id = it.NextStringId(g_1520710, g_1520714);
    U32 def = 0;
    sub_0bcbce0(&g_158a874, &def);
    I32 duration = 0x1e;
    sub_0bca830(0x7c2f7800, &g_158a874, &id, 100, &duration, 1.0f);
    return Unk_SV(0);
}

// @func 0x0029adb0 sym=_ZL11sub_029adb0iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-flashlight-crouch' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029adb0(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0xbacd6e19, &it);
    return Unk_SV(0);
}

// @func 0x0029ae00 sym=_ZL11sub_029ae00iP15Unk_ScriptValuePKv
// Name: '$script::camera-set-strafe-melee' [string-evidence].
__attribute__((used)) static Unk_ScriptValue sub_029ae00(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    SetCameraSettings((I32)0x1521c3f1, &it);
    return Unk_SV(0);
}

// @func 0x0029ae50 sym=_ZL11sub_029ae50iP15Unk_ScriptValuePKv
// Name: '$script::set-e3-hack-crouch-camera-settings' [string-evidence].  Timed value g_158a870
// (key 0x2a22de17, priority 100, 30 frames); unlike push-pull no default is registered.
__attribute__((used)) static Unk_ScriptValue sub_029ae50(int argc, Unk_ScriptValue* argv, const void* self)
{
    ScriptArgIterator it(argc, argv, self, 1);
    U32 id = it.NextStringId(g_1520710, g_1520714);
    I32 duration = 0x1e;
    sub_0bca830(0x2a22de17, &g_158a870, &id, 100, &duration, 1.0f);
    return Unk_SV(0);
}
