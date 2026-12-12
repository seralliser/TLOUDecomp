// Partial reconstruction of TU 852 (0x839660..0x83a5fe, 9 functions).
// Original path (string in the image, used as __FILE__ by the assert below):
//   c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/util/exception-handling-ps4.cpp
// InitExceptionHandler, called directly by main; o55-glib-4 added the small helpers
// 0x839660, 0x839690, 0x839740 and the report-text formatters 0x83a390, 0x83a480, 0x83a530.
// Not reconstructed: 0x839780 (619 bytes) and the coredump handler 0x8399f0 (2461 bytes).

#include <stdarg.h>
#include <stdio.h>

#include "unk/startup.h"
#include "unk/corelib-memory.h"   // sub_0c814f0, AllocatorHeap helpers
#include "unk/ndlib-util.h"       // sub_0c810b0
#include "../../corelib/memory/allocator-heap.h"   // AllocatorHeap

static const char kThisFile[] =
    "c:/perforce/discbot02/t1ps4final-1.11/shared/src/gamelib/util/exception-handling-ps4.cpp";

// Text buffer filled by the coredump handler 0x8399f0 (file-local: only this TU touches it).
// Offsets [V 0x83a480, 0x83a530]; names [I].
struct Unk_ReportText
{
    char*    m_pBuf;       // +0x00
    uint32_t m_capacity;   // +0x08
    uint32_t m_length;     // +0x0c
    bool     m_separate;   // +0x10 entries after the first are preceded by ",\n"
};

// @func 0x00839660
// Allocation callback of the crash-report code (TU 993): prints the size, then allocates it
// with alignment 0x20 (tail call).
void* sub_0839660(uint32_t size)
{
    printf("ExceptionAlloc: %d\n", size);
    return sub_0c810b0(size, 0x20);
}

// @func 0x00839690
// When the build number is set (g_1524a70.field_c8 != -1) or g_164ab38 is set: runs the
// crash-report function 0x96e770 (all arguments 0) with a heap allocator over a fresh block of
// memory-map id 0x9b pushed as the current allocator.
void sub_0839690(void)
{
    if (g_1524a70.field_c8 == -1 && !g_164ab38)
        return;
    uint32_t size = (uint32_t)sub_0c7d010(0x9b);
    void* pMem = sub_0c814f0(size, 0x9b);
    AllocatorHeap heap;
    heap.sub_0c7ec20(pMem, size);
    PushAllocator((Unk_Allocator*)&heap, "", 0, "");
    sub_096e770(NULL, NULL, 0, NULL);
    PopAllocator();
}

// @func 0x00839740
// Hook installed by GameSystemInitInternal (global 0x1700570): forwards its two arguments to
// 0x96de80 with the remaining eight 0.  The tail caller 0x57390 also passes a third (bool)
// argument in edx, which is not read [V]; return type [I].
void sub_0839740(void* a0, uint32_t a1)
{
    sub_096de80(a0, a1, NULL, NULL, NULL, NULL, 0, NULL, 0, 0);
}

// @func 0x0083a390
// Formats into an 8-byte buffer.  Caller 0x8399f0.  Return type [I].
int sub_083a390(char* pBuf, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    return vsnprintf(pBuf, 8, fmt, args);
}

// @func 0x0083a430
// Name evidence: the function-name argument of the assert is the string
// 'InitExceptionHandler'.  The local name 'retval' is from the assert text.
// Registers sub_08399f0 (2461 bytes, not reconstructed) as the system coredump
// handler with a 0x200000-byte handler stack.
void InitExceptionHandler(void)
{
    int retval = sceCoredumpRegisterCoredumpHandler(&sub_08399f0, 0x200000, 0);
    if (!(retval == 0)) {   // SCE_OK == 0
        RECON_ASSERT_FAIL("retval == SCE_OK", kThisFile, "InitExceptionHandler", "", 0x217);
    }
}

// @func 0x0083a480
// Appends formatted text at m_length (bounded by m_capacity).  Caller 0x8399f0.
void sub_083a480(Unk_ReportText* pText, const char* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    pText->m_length += vsnprintf(pText->m_pBuf + pText->m_length,
                                 pText->m_capacity - pText->m_length, fmt, args);
}

// @func 0x0083a530
// Appends ",\n" first when m_separate is set, then the formatted text.  Caller 0x8399f0.
void sub_083a530(Unk_ReportText* pText, const char* fmt, ...)
{
    if (pText->m_separate)
        pText->m_length += snprintf(pText->m_pBuf + pText->m_length,
                                    pText->m_capacity - pText->m_length, ",\n");
    va_list args;
    va_start(args, fmt);
    pText->m_length += vsnprintf(pText->m_pBuf + pText->m_length,
                                 pText->m_capacity - pText->m_length, fmt, args);
}
