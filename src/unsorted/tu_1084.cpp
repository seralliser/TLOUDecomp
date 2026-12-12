// Reconstruction of TU 1084 (0x9ceae0..0x9cedbb, 3 functions) by o55-weap-1.
// No source-path string; the TU sits between ndlib/anim/anim-state-layer.cpp (TU 1083) and
// anim-state-snapshot-step.cpp (TU 1085).  The ndlib per-TU helper pair and the anim message
// print (unk/anim-layer.h): formats into a 0x200-byte buffer, prints "Anim: " and the text on
// message channel 6, then prints the text again with sub_0bedc00.
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "unk/nd-tu-statics.h"
#include "unk/anim-layer.h"    // sub_09cecc0
#include "unk/startup.h"       // sub_0c84a70
#include "unk/render.h"        // MsgSetThreadChannel
#include "unk/ndlib-util.h"    // sub_0bedc00
#include "stdio.h"

// @func 0x009ceae0 sym=_ZL11sub_09ceae0PcmPKcz
// @func 0x009ceba0 sym=_ZL11sub_09ceba0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_09ceae0, sub_09ceba0)

// @func 0x009cecc0
void sub_09cecc0(const char* fmt, ...)
{
    char buf[0x200];
    va_list ap;
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    MsgSetThreadChannel(6);
    sub_0c84a70("Anim: ");
    MsgSetThreadChannel(6);
    // Original passes the formatted text as the format string of both prints (kept).
    sub_0c84a70(buf);
    sub_0bedc00(buf);
}
