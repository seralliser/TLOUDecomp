// screen-shot-ctrl.cpp
//
// TU 605 (0x60e180..0x60f5de, 10 functions, all reconstructed here).  Reconstruction by
// o55-ghud-1; 0x60e3f0 and 0x60ef30 by render-86.  Original path (assert file string in Start, 0x60e8aa):
//   c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/render/screen-shot-ctrl.cpp
//
// Game-side driver of the engine's screen-shot controller (ScreenShotAct g_1a7b960,
// shared/src/ndlib/render/util/screen-shot.cpp).  Start builds a small program of stage codes
// in m_stages (at most kNumSlotForScreenShotStages = 32 [N assert text]); the per-frame update
// (0x60ef30, called from RenderFrameJob through 0x60f5b0) executes one stage per frame.  Stage
// codes seen in the code: 6 set tile matrix, 11 hi-res tile, 12 take the shot, 15 stitch,
// 17 loop (operands: target index, count), 19 finish, 9 / 10 (g_181a770 +0x157); roles INFERRED.
// The render settings that a capture changes are saved before and restored after it
// (Unk_ScreenShotSaved).  Class and member names are placeholders except Start [N].
#include <stddef.h>
#include <stdint.h>

#include "unk/assert.h"      // RECON_ASSERT
#include "unk/startup.h"     // g_1524a70, g_1568970, sub_0b3a610, g_1b76778, g_153d958
#include "unk/ndlib-io.h"    // sub_0bca4f0, sub_0bca690
#include "unk/level.h"       // g_181a770
#include "unk/camera.h"      // CameraControl
#include "unk/dmenu.h"       // g_156abf0
#include "unk/render.h"      // ScreenShotAct g_1a7b960, g_1526120, g_1a85e50, g_178c78c, g_17aaa28

#define SCREEN_SHOT_CTRL_FILE \
    "c:/perforce/discbot02/t1ps4final-1.11/t1ps4/src/game/render/screen-shot-ctrl.cpp"

#define UNK_AT(T, p, off) (*(T*)((U8*)(p) + (off)))

// Bytes of the render settings block g_181a770 (offsets [V] at the uses).
static inline U8& Setting(U32 off) { return g_181a770[off]; }
static inline bool Flag(U32 off) { return UNK_AT(bool, g_181a770, off); }

// Bytes of the game interface object (g_1524a70.field_00) [V 0x60e1aa..0x60e1bc].
static inline U8& GameIfaceByte(U32 off) { return UNK_AT(U8, g_1524a70.field_00, off); }

// Settings saved around a capture, 0x18 bytes at +0xa8 of the controller [V 0x60e1a0].
struct Unk_ScreenShotSaved
{
    U8    pad_00;
    U8    m_01;   // +0x01 [V] game iface +0x2e85
    U8    m_02;   // +0x02 [V] game iface +0x2e89
    U8    m_03;   // +0x03 [V] game iface +0x2e87
    U8    m_04;   // +0x04 [V] g_181a770 +0x3ed
    U8    pad_05[3];
    I32   m_08;   // +0x08 [V] g_1526120 +0x54
    float m_0c;   // +0x0c [V] g_1a85e50 +0x108c
    float m_10;   // +0x10 [V] g_1a85e50 +0x1090
    float m_14;   // +0x14 [V] g_1a85e50 +0x1094

    void Save();      // 0x60e1a0
    void Restore();   // 0x60e210
};

enum { kNumSlotForScreenShotStages = 32 };   // [N assert text] value from 'cmp eax, 0x21' (0x60e894)

// The controller (file-local overlay: other TUs only pass its address; RenderFrameJob calls
// 0x60f5b0 with it).
class Unk_ScreenShotCtrl
{
public:
    Unk_ScreenShotCtrl();
    void sub_060e330(bool withTiles);
    void Start();            // 0x60e3f0 [N assert function name]
    void sub_060ec70();
    void sub_060ed90();
    void sub_060ee20();
    void sub_060ef30();
    void sub_060f5b0();

    CameraControl*      m_camera;                               // +0x00 [V] from sub_0ba4490 in Start
    bool                m_08;                                   // +0x08 [V] written by 0x60ef30
    U8                  pad_09[3];
    I32                 m_0c;                                   // +0x0c [V] hi-res passes (1, 16, 64, 256)
    I32                 m_10;                                   // +0x10 [V]
    I32                 m_14;                                   // +0x14 [V] tile / loop counter
    I32                 m_18;                                   // +0x18 [V] index passed to g_1a7b960
    I32                 m_1c;                                   // +0x1c [V] cubemap number (1-based)
    U32                 m_numStages;                            // +0x20 [N assert text]
    U32                 m_curStage;                             // +0x24 [V]
    U32                 m_stages[kNumSlotForScreenShotStages];  // +0x28 [V]
    Unk_ScreenShotSaved m_saved;                                // +0xa8 [V]
};

// @func 0x0060e180 sym=_ZN18Unk_ScreenShotCtrlC2Ev
// No callers (the instance's constructor is inlined elsewhere).  m_08 is not set.
Unk_ScreenShotCtrl::Unk_ScreenShotCtrl()
{
    m_numStages = 0;
    m_curStage = 0;
    m_camera = NULL;
    m_0c = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
}

// @func 0x0060e1a0 sym=_ZN19Unk_ScreenShotSaved4SaveEv
void Unk_ScreenShotSaved::Save()
{
    m_01 = GameIfaceByte(0x2e85);
    m_02 = GameIfaceByte(0x2e89);
    m_03 = GameIfaceByte(0x2e87);
    m_04 = Setting(0x3ed);
    m_08 = UNK_AT(I32, g_1526120, 0x54);
    m_0c = UNK_AT(float, g_1a85e50, 0x108c);
    m_10 = UNK_AT(float, g_1a85e50, 0x1090);
    m_14 = UNK_AT(float, g_1a85e50, 0x1094);
}

// @func 0x0060e210 sym=_ZN19Unk_ScreenShotSaved7RestoreEv
// The render-setting values go back through timed settings (priority 1000, blend 1.0) only
// when g_181a770 +0x20b is set.
void Unk_ScreenShotSaved::Restore()
{
    U8* pIface = (U8*)g_1524a70.field_00;   // loaded once [V 0x60e228]
    pIface[0x2e85] = m_01;
    pIface[0x2e89] = m_02;
    pIface[0x2e87] = m_03;
    Setting(0x3ed) = m_04;
    if (Setting(0x20b)) {
        const I32 duration0 = 0;
        sub_0bca4f0(0x23199838, (I32*)(g_1526120 + 0x54), &m_08, 1000, &duration0, 1.0f);
        const I32 duration1 = 0;
        sub_0bca690(0x23199838, (float*)(g_1a85e50 + 0x108c), &m_0c, 1000, &duration1, 1.0f);
        const I32 duration2 = 0;
        sub_0bca690(0x23199838, (float*)(g_1a85e50 + 0x1090), &m_10, 1000, &duration2, 1.0f);
        const I32 duration3 = 0;
        sub_0bca690(0x23199838, (float*)(g_1a85e50 + 0x1094), &m_14, 1000, &duration3, 1.0f);
    }
}

// @func 0x0060e330 sym=_ZN18Unk_ScreenShotCtrl11sub_060e330Eb
// Appends the capture stages: with tiles, a loop over m_0c tiles (6 [9 10] 11 17 <start>
// <count> 15); otherwise ([9 10] 12).  Out-of-line copy (no callers); Start inlines it.
void Unk_ScreenShotCtrl::sub_060e330(bool withTiles)
{
    if (withTiles) {
        U32 loopStart = m_numStages;
        m_stages[m_numStages++] = 6;
        if (Setting(0x157)) {
            m_stages[m_numStages++] = 9;
            m_stages[m_numStages++] = 10;
        }
        m_stages[m_numStages++] = 11;
        m_stages[m_numStages++] = 17;
        m_stages[m_numStages++] = loopStart;
        m_stages[m_numStages++] = m_0c;
        m_stages[m_numStages++] = 15;
    } else {
        if (Setting(0x157)) {
            m_stages[m_numStages++] = 9;
            m_stages[m_numStages++] = 10;
        }
        m_stages[m_numStages++] = 12;
    }
}

// @func 0x0060e3f0 sym=_ZN18Unk_ScreenShotCtrl5StartEv
// Builds the stage list of the pending request.  Requests in order of precedence (g_181a770
// bytes; roles INFERRED from the ScreenShotAct member each leads to): +0xdd screen shot (both
// eyes when the render mode is 6 and the game interface has +0x2e7d), +0x1fc cube map, +0x208
// cube-map probes (all entries of g_17aaa28), +0xec / +0xeb video (+0x13c * +0x134 frames), m_08,
// +0x20b texture shot.  +0x39c selects the hi-res passes.
void Unk_ScreenShotCtrl::Start()
{
    const I32 hiRes = UNK_AT(I32, g_181a770, 0x39c);
    g_178c78c[0] = hiRes != 0;
    g_1a7b960.m_14 = UNK_AT(I32, g_181a770, 0x100);
    I32 passes;
    if (hiRes == 1)
        passes = 16;
    else if (hiRes == 2)
        passes = 64;
    else if (hiRes == 3)
        passes = 256;
    else
        passes = 1;
    m_0c = passes;
    m_numStages = 0;
    UNK_AT(I32, g_181a770, 0x108) = 0;

    if (Setting(0xdd)) {
        if (sub_0aebc90((const Unk_RenderOptions*)g_181a770) && GameIfaceByte(0x2e7d)) {
            m_stages[m_numStages++] = 3;
            m_stages[m_numStages++] = 2;
            if (Setting(0x168)) {
                m_stages[m_numStages++] = 7;
                m_stages[m_numStages++] = 8;
            }
            sub_060e330(hiRes != 0);
            m_stages[m_numStages++] = 1;
            m_stages[m_numStages++] = 1;
            m_stages[m_numStages++] = 1;
            m_stages[m_numStages++] = 1;
            m_stages[m_numStages++] = 4;
            m_stages[m_numStages++] = 2;
            if (Setting(0x168)) {
                m_stages[m_numStages++] = 7;
                m_stages[m_numStages++] = 8;
            }
            sub_060e330(hiRes != 0);
            if (sub_0aebc70((const Unk_RenderOptions*)g_181a770))
                m_stages[m_numStages++] = 16;
        } else {
            m_stages[m_numStages++] = 2;
            if (Setting(0x168)) {
                m_stages[m_numStages++] = 7;
                m_stages[m_numStages++] = 8;
            }
            sub_060e330(hiRes != 0);
        }
        m_stages[m_numStages++] = 19;
    } else if (Setting(0x1fc)) {
        g_1a7b960.m_14 = 6;                  // cube-map raw output
        m_stages[m_numStages++] = 2;
        m_stages[m_numStages++] = 5;
        sub_060e330(false);
        m_stages[m_numStages++] = 18;        // back to slot 1 (the 5) until m_18 == 6
        m_stages[m_numStages++] = 1;
        m_stages[m_numStages++] = 6;
        m_stages[m_numStages++] = 15;
        m_stages[m_numStages++] = 19;
    } else if (Setting(0x208)) {
        g_1a7b960.m_14 = 6;
        m_stages[m_numStages++] = 20;
        m_stages[m_numStages++] = 2;
        m_stages[m_numStages++] = 5;
        m_stages[m_numStages++] = 12;        // no 9 / 10 here, unlike sub_060e330(false)
        m_stages[m_numStages++] = 18;        // back to slot 2 (the 5) until m_18 == 6
        m_stages[m_numStages++] = 2;
        m_stages[m_numStages++] = 6;
        m_stages[m_numStages++] = 15;
        m_stages[m_numStages++] = 21;        // back to slot 1 (the 2) while probes are left
        m_stages[m_numStages++] = 1;
        m_stages[m_numStages++] = 19;
    } else if (Flag(0xec) || Flag(0xeb)) {
        m_camera = sub_0ba4490();            // rdi = &g_1a7b960 is passed but not a parameter there
        const I32 numFrames = UNK_AT(I32, g_181a770, 0x13c) * UNK_AT(I32, g_181a770, 0x134);
        m_stages[m_numStages++] = 2;
        const U32 loopStart = m_numStages;
        m_stages[m_numStages++] = 5;
        if (Setting(0x168)) {
            m_stages[m_numStages++] = 7;
            m_stages[m_numStages++] = 8;
        }
        sub_060e330(hiRes != 0 && !Setting(0xec));
        m_stages[m_numStages++] = 18;
        m_stages[m_numStages++] = loopStart;
        m_stages[m_numStages++] = numFrames;
        m_stages[m_numStages++] = 19;
    } else if (m_08) {
        m_stages[m_numStages++] = 9;
        m_stages[m_numStages++] = 10;
        m_stages[m_numStages++] = 19;
    } else if (Setting(0x20b)) {
        m_stages[m_numStages++] = 2;
        m_stages[m_numStages++] = 5;
        m_stages[m_numStages++] = 1;
        m_stages[m_numStages++] = 1;
        sub_060e330(hiRes != 0);
        m_stages[m_numStages++] = 18;        // back to slot 1 (the 5) until m_18 == 8
        m_stages[m_numStages++] = 1;
        m_stages[m_numStages++] = 8;
        m_stages[m_numStages++] = 19;
    }
    RECON_ASSERT(m_numStages <= kNumSlotForScreenShotStages,
                 "m_numStages <= kNumSlotForScreenShotStages", SCREEN_SHOT_CTRL_FILE, "Start", 0x114);

    m_curStage = 0;
    m_10 = 0;
    m_14 = 0;
    m_18 = 0;
    g_1a7b960.m_0c = 0;
    m_saved.Save();   // inlined [V 0x60e8f8..0x60e960]

    if (!m_08) {
        U8* const pIface = (U8*)g_1524a70.field_00;
        if (!Setting(0xe8))
            Setting(0x3ed) = 1;
        if (!Setting(0xe5)) {
            pIface[0x2e85] = 1;
            pIface[0x2e89] = 1;
            pIface[0x2e87] = 1;
        }
        if (!(Flag(0xe1) || Flag(0xe6)))
            UNK_AT(U8, g_156abf0, 0xa9) = 0;
    }
    Setting(0x148) = 1;
}

// @func 0x0060ec70 sym=_ZN18Unk_ScreenShotCtrl11sub_060ec70Ev
// Stage 19: end of the capture.  Releases the camera, finishes a cubemap set, clears the
// request flags and restores the saved settings.
void Unk_ScreenShotCtrl::sub_060ec70()
{
    m_numStages = 0;
    if (m_camera) {
        Unk_ProcessFrames time;
        time.m_value = 0;
        m_camera->vf_1c8(time, 2);
        m_camera->vf_1c0();
    }
    m_camera = NULL;
    if (Setting(0x208)) {
        Unk_CubemapSet* pSet = g_17aaa28;
        if (pSet)
            sub_0ac6fc0(pSet, sub_0b3a610());
    }
    Setting(0x6e9) = 1;
    Setting(0xdd) = 0;
    Setting(0x1fc) = 0;
    Setting(0x208) = 0;
    Setting(0xeb) = 0;
    Setting(0xec) = 0;
    g_1a7b960.m_0c = 0;
    UNK_AT(U8, g_156abf0, 0xa9) = 1;
    UNK_AT(U8, &g_1568970, 0xa) = 1;
    g_178c78c[0] = 0;
    UNK_AT(I32, g_178c78c, 4) = 0;
    UNK_AT(I32, &g_17aa770, 0) = -1;
    m_saved.Restore();
    Setting(0x148) = 0;
    Setting(0x20b) = 0;
}

// @func 0x0060ed90 sym=_ZN18Unk_ScreenShotCtrl11sub_060ed90Ev
// Per-shot setup by capture kind (cubemap, video / texture (+0xeb / +0xec), +0x20b); clears
// m_14.  The update inlines the same code for stage 5.
void Unk_ScreenShotCtrl::sub_060ed90()
{
    if (Setting(0x1fc)) {
        // UNRESOLVED: the image passes (&g_1a7b960, m_18); sub_0ba3ce0 reads neither and is
        // declared (screen-shot.cpp) without parameters.
        sub_0ba3ce0();
        UNK_AT(I32, &g_17aa770, 0) = (U32)m_18 < 6 ? m_18 : -1;
    } else if (Flag(0xec) || Flag(0xeb)) {
        g_1a7b960.sub_0ba3e20(m_18);
    } else if (Setting(0x20b)) {
        g_1a7b960.sub_0ba41c0(m_18);
    }
    m_14 = 0;
}

// @func 0x0060ee20 sym=_ZN18Unk_ScreenShotCtrl11sub_060ee20Ev
// Stage 12: take the shot of the current kind.
void Unk_ScreenShotCtrl::sub_060ee20()
{
    UNK_AT(U8, &g_1568970, 0xa) = 0;
    if (Setting(0x1fc)) {
        // UNRESOLVED: the image also passes a third argument: NULL, or (when g_181a770 +0x208
        // and g_17aaa28->m_numCubemaps != 0) &g_17aaa28->m_entries[m_1c - 1].  sub_0ba3d00
        // does not read it [V abi] and is declared (screen-shot.cpp) with one parameter.
        g_1a7b960.sub_0ba3d00(m_18);
        return;
    }
    if (Flag(0xec) || Flag(0xeb)) {
        g_1a7b960.sub_0ba3e50(m_18, Setting(0xec) == 0);
        return;
    }
    if (sub_0aebc70((const Unk_RenderOptions*)g_181a770)) {
        g_1a7b960.sub_0ba4160(UNK_AT(I32, g_181a770, 0x6a8) == 0);
        return;
    }
    if (Setting(0x20b)) {
        g_1a7b960.sub_0ba4310(m_18, true);
        return;
    }
    g_1a7b960.TakeAScreenShot(UNK_AT(bool, g_1524a70.field_00, 0x2e9f));
}

// Seconds since g_1b76778 (TSC at start-up) [V 0x60f253, 0x60f4a2].  INFERRED helper.
static inline float SecondsSinceStart()
{
    const U64 ticks = __builtin_ia32_rdtsc() - g_1b76778;
    const U64 freq = g_153d958;
    const U64 secs = ticks / freq;
    return (float)secs + (float)(ticks - secs * freq) / (float)freq;
}

// @func 0x0060ef30 sym=_ZN18Unk_ScreenShotCtrl11sub_060ef30Ev
// Per-frame update: when idle (or at stage 0) starts a requested capture, otherwise executes the
// current stage.  Stages 17, 18 and 21 are followed by their operands in m_stages (slot to go
// back to; count for 17 and 18).
void Unk_ScreenShotCtrl::sub_060ef30()
{
    static bool s_prev472 = Flag(0x472);
    m_08 = Flag(0x472) ? !s_prev472 : false;   // +0x472 was switched on since the last frame

    // Read once, before the stage runs [V 0x60ef9c..0x60efc6].
    const bool shot      = Flag(0xdd);
    const bool cubemap   = Flag(0x1fc);
    const bool probes    = Flag(0x208);
    const bool texture   = Flag(0x20b);
    const bool video     = Flag(0xeb);
    const bool videoTime = Flag(0xec);   // video with +0x144 seconds between frames
    const bool request = m_08 || shot || cubemap || probes || texture || video || videoTime;

    if (m_numStages == 0) {
        if (request)
            Start();
    } else {
        switch (m_stages[m_curStage]) {   // jump table 0x10fbc80
        case 0:
            if (request)
                Start();
            break;
        case 1:
        case 7:
        case 8:
        case 10:
            ++m_curStage;
            break;
        case 2: {
            // Capture position: the current probe, or that of render camera 0.
            ++m_curStage;
            m_10 = 0;
            Unk_Vec4f pos;
            if (m_1c != 0)
                pos = *g_17aaa28->m_entries[m_1c - 1].m_pos;
            else
                pos = UNK_AT(const Unk_Vec4f, sub_0aa82a0(0), 0x230);
            g_17aa770.m_pos = pos;
            break;
        }
        case 3:
            UNK_AT(I32, g_181a770, 0x6a8) = 0;
            g_1a7b960.sub_0ba2c40(true);
            ++m_curStage;
            break;
        case 4:
            UNK_AT(I32, g_181a770, 0x6a8) = 1;
            g_1a7b960.sub_0ba2c40(false);
            ++m_curStage;
            break;
        case 5:
            sub_060ed90();   // inlined [V 0x60f08c..0x60f3cc], with the flags read above
            ++m_curStage;
            break;
        case 6:
            ((Unk_173f590Ssc*)g_173f590)->vf_40(false);
            g_1a7b960.sub_0ba3fb0(m_0c, m_14);
            ++m_curStage;
            break;
        case 9:
            // Nothing to do, and the stage is not advanced [V jump table slot 9].
            // UNRESOLVED: what moves the controller past it; no such write exists in this TU.
            break;
        case 11: {
            g_1a7b960.sub_0ba40c0(m_14);
            const I32 count = UNK_AT(I32, g_181a770, 0x3a0);
            if (count != 0 && m_14 == count - 1) {
                // The stage is not advanced in this case.
                UNK_AT(U8, g_156abf0, 0xa9) = 1;
                UNK_AT(U8, &g_1568970, 0xa) = 1;
            } else {
                ++m_curStage;
            }
            break;
        }
        case 12:
            sub_060ee20();
            if (Setting(0xe1))
                ++UNK_AT(I32, g_181a770, 0x108);   // repeated every frame
            else
                ++m_curStage;
            break;
        case 13:
            g_1a7b960.sub_0ba40c0(m_14);
            ++m_14;
            ++m_curStage;
            break;
        case 14:
            if (cubemap)
                g_1a7b960.sub_0ba3d00(m_18);   // the image also passes rdx = NULL, see sub_060ee20
            else if (video || videoTime)
                g_1a7b960.sub_0ba3e50(m_18, !videoTime);
            ++m_18;
            ++m_curStage;
            break;
        case 15:
            if (cubemap) {
                sub_0bab820(&g_1a7b960, &g_17aaa28->m_entries[m_1c - 1]);
            } else if (video) {
                g_1a7b960.sub_0ba3e50(m_18, false);
                g_1a7b960.sub_0ba3bd0(m_0c, true);
            } else if (texture) {
                g_1a7b960.sub_0ba4310(m_18, false);
                g_1a7b960.sub_0ba3bd0(m_0c, true);
            } else {
                g_1a7b960.sub_0ba3bd0(m_0c, false);
            }
            ((Unk_173f590Ssc*)g_173f590)->vf_40(true);
            m_14 = 0;
            m_18 = 0;
            ++m_curStage;
            break;
        case 16:
            g_1a7b960.sub_0ba3be0(false);
            ++m_curStage;
            break;
        case 17:
            ++m_14;
            if (m_14 == (I32)m_stages[m_curStage + 2])
                m_curStage += 3;
            else
                m_curStage = m_stages[m_curStage + 1];
            break;
        case 18:
            if (videoTime) {
                static float s_lastTime = SecondsSinceStart();
                const float now = SecondsSinceStart();
                if (now - s_lastTime >= UNK_AT(float, g_181a770, 0x144)) {
                    ++m_18;
                    s_lastTime = now;
                }
            } else {
                ++m_18;
            }
            if (m_18 == (I32)m_stages[m_curStage + 2])
                m_curStage += 3;
            else
                m_curStage = m_stages[m_curStage + 1];
            break;
        case 19:
            sub_060ec70();
            break;
        case 20:
            m_1c = g_17aaa28->m_numCubemaps;
            Setting(0x1fc) = 1;
            ++m_curStage;
            break;
        case 21:
            --m_1c;
            if (m_1c == 0) {
                m_curStage += 2;
            } else {
                Setting(0x1fc) = 1;
                m_curStage = m_stages[m_curStage + 1];
            }
            break;
        }
    }
    s_prev472 = Flag(0x472);
}

// @func 0x0060f5b0 sym=_ZN18Unk_ScreenShotCtrl11sub_060f5b0Ev
// Called by RenderFrameJob (0xe5d0).
void Unk_ScreenShotCtrl::sub_060f5b0()
{
    if (Setting(0x140))
        sub_0aa82a0(0);
    sub_060ef30();
}
