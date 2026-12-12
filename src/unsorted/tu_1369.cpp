// Reconstruction of TU 1369 (0x0bb8d10..0x0bb9788, 8 functions) by render-105.
// No source-path string (besides the two per-TU helper copies there are only the two texture paths
// and the font texture names).  Renderer code, of the 2D / window drawing: the global object
// g_1a7c208 with the shaders, font textures and constant buffers shared by window-context.cpp,
// hud-quad.cpp, render-mgr.cpp and TUs 1347, 1351, 1353, 1359 and 1363.  render-mgr.cpp creates
// and releases it (sub_0bb9090 / sub_0bb95b0).
//
// Data of this TU (.bss): g_1a7c208 (0x90 bytes), and the two shader id lists g_1a7c2a0 and
// g_1a7c3d0 (19 entries each), which the static initialiser sub_0bb9640 fills.
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "unk/nd-tu-statics.h"
#include "unk/corelib-memory.h"   // sub_0c811e0, sub_0c81070
#include "unk/startup.h"          // g_1524a70, Unk_AllocContext
#include "unk/ndlib-io.h"         // g_1743038, g_1820740, sub_037d320
#include "unk/render.h"           // Unk_1a7c208, Unk_177f750, Unk_LoadedTexture, sub_0a9a3c0, sub_0b49490

// @func 0x00bb8d10 sym=_ZL11sub_0bb8d10PcmPKcz
// @func 0x00bb8dd0 sym=_ZL11sub_0bb8dd0PKcibS0_z
ND_TU_STATIC_HELPERS(sub_0bb8d10, sub_0bb8dd0)

enum { kT1369NumShaders = 19, kT1369NumFonts = 8 };

// Entry of the table at g_1a7c208 +0x58, 0x18 bytes [V 0xbb91f4..0xbb91fd].
struct Unk_T1369Shaders
{
    void** m_vs;                // +0x00 sub_0a9a3c0
    void** m_ps;                // +0x08 sub_0a9a520
    void** m_gs;                // +0x10 sub_0a9a5d0
};

// Full layout of g_1a7c208 [V 0xbb9294..0xbb94cf, 0xbb9593, cleared by 0xbb96a1..0xbb96b5].
// unk/render.h's Unk_1a7c208 stops at +0x78, so the object is not defined here.
// Proposal: move this layout there.
struct Unk_T1369Lib
{
    uint64_t          m_00;         // +0x00 only cleared
    void*             m_fonts[10];  // +0x08 texture views by font; 6 never set, 9 'symbol_alpha'
    Unk_T1369Shaders* m_58;         // +0x58 kT1369NumShaders entries
    void*             m_60;         // +0x60 constant buffer, 0x40 bytes
    void*             m_68;         // +0x68 0x40 bytes
    void*             m_70;         // +0x70 0x10 bytes
    void*             m_78;         // +0x78 0x30 bytes
    void*             m_80;         // +0x80 0x10 bytes
    void*             m_88;         // +0x88 0x90 bytes
};
static_assert(sizeof(Unk_T1369Lib) == 0x90, "Unk_T1369Lib");
static_assert(offsetof(Unk_T1369Lib, m_58) == 0x58, "Unk_T1369Lib");

// Name ids of the shaders of one entry; 0: none.
struct Unk_T1369ShaderIds
{
    uint32_t m_index;           // +0x00 entry of the table
    uint32_t m_vs;              // +0x04
    uint32_t m_gs;              // +0x08
    uint32_t m_ps;              // +0x0c
};
Unk_T1369ShaderIds g_1a7c2a0[kT1369NumShaders];   // default list
Unk_T1369ShaderIds g_1a7c3d0[kT1369NumShaders];   // list used when game interface +0x2e9c is set

struct Unk_T1369Font
{
    int32_t     m_index;        // +0x00 index in Unk_T1369Lib::m_fonts
    const char* m_name;         // +0x08
};

// Loaded textures searched by path: render manager +0x08 [V 0xbb9302].  Layout from 0xbb8f4c..0xbb8f94
// only; type and writer UNRESOLVED.
struct Unk_T1369TextureItem
{
    uint8_t            pad_00[0x38];
    Unk_LoadedTexture* m_38;    // +0x38
};
struct Unk_T1369TextureList
{
    uint32_t                     m_count;   // +0x00
    uint8_t                      pad_04[0xc];
    const char* const*           m_names;   // +0x10
    Unk_T1369TextureItem* const* m_items;   // +0x18
};

static inline Unk_T1369Lib* T1369_Lib(Unk_1a7c208* p) { return (Unk_T1369Lib*)p; }

// @func 0x00bb8ef0
void* sub_0bb8ef0(Unk_1a7c208* pLib, uint32_t index)
{
    Unk_T1369Shaders* pTable = T1369_Lib(pLib)->m_58;
    return pTable ? &pTable[index] : NULL;
}

// @func 0x00bb8f10
// Font texture by name: from the loaded list when there is one (the first entry whose path contains
// the .tga path and that has a texture), otherwise from a file, <iface +0x918>/data/fonts first when
// the byte at iface +0x2e20 is set, then <iface +0xd18>/data/fonts.  pLib is never read, and the
// caller does not set it up [V].
Unk_LoadedTexture* sub_0bb8f10(Unk_1a7c208* pLib, Unk_GfxDevice* pDevice, const Unk_T1369TextureList* pList,
                               const char* name)
{
    (void)pLib;
    char path[0x400];
    if (pList) {
        sub_037d320(path, "art/general/textures/font/%s.tga", name);
        const uint32_t count = pList->m_count;
        const char* const* pNames = pList->m_names;
        for (uint64_t i = 0; i < count; ++i) {
            Unk_LoadedTexture* pTexture = NULL;
            if (strstr(pNames[i], path))
                pTexture = pList->m_items[i]->m_38;
            if (pTexture)
                return pTexture;
        }
        return NULL;
    }

    char path2[0x400];
    const char* pIface = (const char*)g_1524a70.field_00;
    sub_037d320(path, "%s/data/fonts/%s.tga", pIface + 0x918, name);
    sub_037d320(path2, "%s/data/fonts/%s.tga", pIface + 0xd18, name);
    if (pIface[0x2e20] && g_1743038.sub_0a48010(path)) {
        Unk_LoadedTexture* pTexture = LoadDebugTexture(g_1820740, pDevice, path, false, 0);
        if (pTexture)
            return pTexture;
    }
    if (g_1743038.sub_0a48010(path2))
        return LoadDebugTexture(g_1820740, pDevice, path2, false, 0);
    return NULL;
}

static inline void* T1369_LoadFont(Unk_1a7c208* pLib, Unk_GfxDevice* pDevice, const Unk_T1369TextureList* pList,
                                   const char* name)
{
    Unk_LoadedTexture* pTexture = sub_0bb8f10(pLib, pDevice, pList, name);
    return pTexture ? pTexture->m_view : NULL;
}

static inline void T1369_LoadShaders(Unk_T1369Lib* pLib, const Unk_T1369ShaderIds* pIds)
{
    for (uint32_t i = 0; i < kT1369NumShaders; ++i) {
        Unk_T1369Shaders* pEntry = &pLib->m_58[pIds[i].m_index];
        void** vs = sub_0a9a3c0(g_178c798, pIds[i].m_vs);
        void** ps = sub_0a9a520(g_178c798, pIds[i].m_ps);
        void** gs = sub_0a9a5d0(g_178c798, pIds[i].m_gs);
        pEntry->m_vs = vs;
        pEntry->m_ps = ps;
        pEntry->m_gs = gs;
    }
}

static inline void* T1369_CreateCBuffer(Unk_GfxDevice* pDevice, uint32_t size)
{
    const uint32_t memType = 0xf;
    return sub_0b49490(pDevice, &memType, size, 8, NULL);
}

// @func 0x00bb9090
// Creates the object's shader table, font textures and constant buffers.  The byte at game interface
// +0x2e9c (role UNRESOLVED) selects the other shader list and the font list that has 'main_0'
// instead of 'main_00'.
void sub_0bb9090(Unk_1a7c208* p, Unk_GfxDevice* pDevice)
{
    Unk_T1369Lib* pLib = T1369_Lib(p);
    if (!pLib->m_58) {
        const Unk_AllocContext ctx = { 0x13 };
        Unk_T1369Shaders* pTable =
            (Unk_T1369Shaders*)sub_0c811e0(kT1369NumShaders * sizeof(Unk_T1369Shaders), &ctx);
        memset(pTable, 0, kT1369NumShaders * sizeof(Unk_T1369Shaders));
        pLib->m_58 = pTable;
    }
    if (((const uint8_t*)g_1524a70.field_00)[0x2e9c])
        T1369_LoadShaders(pLib, g_1a7c3d0);
    else
        T1369_LoadShaders(pLib, g_1a7c2a0);

    for (int i = 0; i < 10; ++i)
        pLib->m_fonts[i] = NULL;

    const Unk_T1369TextureList* pList = (const Unk_T1369TextureList*)g_177f750.m_08;
    const Unk_T1369Font fonts[kT1369NumFonts] = {
        { 0, "test2_00" },   { 1, "main_00" },    { 2, "japanese_00" }, { 3, "korean_00" },
        { 5, "russian_00" }, { 4, "chinese_00" }, { 7, "symbol3_00" },  { 8, "distress" },
    };
    const Unk_T1369Font fonts2[kT1369NumFonts] = {
        { 0, "test2_00" },   { 1, "main_0" },     { 2, "japanese_00" }, { 3, "korean_00" },
        { 5, "russian_00" }, { 4, "chinese_00" }, { 7, "symbol3_00" },  { 8, "distress" },
    };
    const Unk_T1369Font* pFonts = ((const uint8_t*)g_1524a70.field_00)[0x2e9c] ? fonts2 : fonts;
    for (int i = 0; i < kT1369NumFonts; ++i)
        pLib->m_fonts[pFonts[i].m_index] = T1369_LoadFont(p, pDevice, pList, pFonts[i].m_name);
    pLib->m_fonts[9] = T1369_LoadFont(p, pDevice, pList, "symbol_alpha");

    pLib->m_60 = T1369_CreateCBuffer(pDevice, 0x40);
    pLib->m_68 = T1369_CreateCBuffer(pDevice, 0x40);
    pLib->m_70 = T1369_CreateCBuffer(pDevice, 0x10);
    pLib->m_78 = T1369_CreateCBuffer(pDevice, 0x30);
    pLib->m_80 = T1369_CreateCBuffer(pDevice, 0x10);
    pLib->m_88 = T1369_CreateCBuffer(pDevice, 0x90);
}

// @func 0x00bb95b0
// Releases the shader table and the constant buffers.  The font textures are not released [V].
void sub_0bb95b0(Unk_1a7c208* p)
{
    Unk_T1369Lib* pLib = T1369_Lib(p);
    if (pLib->m_58) {
        sub_0c81070(pLib->m_58);
        pLib->m_58 = NULL;
    }
    sub_0b43570(&pLib->m_60);
    sub_0b43570(&pLib->m_68);
    sub_0b43570(&pLib->m_70);
    sub_0b43570(&pLib->m_78);
    sub_0b43570(&pLib->m_80);
    sub_0b43570(&pLib->m_88);
}

// @func 0x00bb9620
// sub_0bb8ef0 on g_1a7c208.
void* sub_0bb9620(uint32_t index)
{
    Unk_T1369Shaders* pTable = T1369_Lib(&g_1a7c208)->m_58;
    return pTable ? &pTable[index] : NULL;
}

// Entries that both lists have from the fifth one on.
#define T1369_COMMON_SHADER_IDS                     \
    { 0x04, 0x8598cf59, 0, 0x00f9eb98 },            \
    { 0x05, 0x87eab212, 0, 0x6024039f },            \
    { 0x06, 0x875eaa87, 0, 0x6024039f },            \
    { 0x07, 0xf791914f, 0, 0x6024039f },            \
    { 0x08, 0x0fc63786, 0, 0x00f9eb98 },            \
    { 0x09, 0x9ab47195, 0, 0x6024039f },            \
    { 0x0a, 0x86704c1f, 0, 0x0ca5532e },            \
    { 0x0c, 0xb40b6f76, 0, 0xf7947dda },            \
    { 0x0d, 0xae7fac7a, 0, 0xf00faae4 },            \
    { 0x0e, 0xb40b6f76, 0, 0xcb4f1e37 },            \
    { 0x0f, 0xb40b6f76, 0, 0x2002b5ec },            \
    { 0x0b, 0xbc9cca94, 0, 0x00f9eb98 },            \
    { 0x10, 0xa73dd04f, 0x8efcfc0e, 0x6024039f },   \
    { 0x11, 0xa73dd04f, 0x8efcfc0e, 0x0ca5532e },   \
    { 0x12, 0xa207c11e, 0, 0xaea01d4f }

// @func 0x00bb9640 sym=_GLOBAL__sub_I_tu_1369.cpp
// Static initialiser (constructor slot 0x1555560): clears g_1a7c208 and fills the two id lists.
static void T1369_InitStatics()
{
    static const Unk_T1369ShaderIds kIds[kT1369NumShaders] = {
        { 0x00, 0xe6539ef3, 0, 0xcdf67fdd }, { 0x01, 0xe6539ef3, 0, 0xd6d1d74c },
        { 0x02, 0xe6539ef3, 0, 0x011ddb23 }, { 0x03, 0xe6539ef3, 0, 0xea5d2d49 },
        T1369_COMMON_SHADER_IDS
    };
    static const Unk_T1369ShaderIds kIds2[kT1369NumShaders] = {
        { 0x00, 0xe6539ef3, 0, 0xcdf67fdd }, { 0x01, 0xe6539ef3, 0, 0x233459ce },
        { 0x02, 0xe6539ef3, 0, 0x233459ce }, { 0x03, 0xe6539ef3, 0, 0x2667a8b0 },
        T1369_COMMON_SHADER_IDS
    };
    memset(&g_1a7c208, 0, sizeof(Unk_T1369Lib));
    memcpy(g_1a7c2a0, kIds, sizeof(g_1a7c2a0));
    memcpy(g_1a7c3d0, kIds2, sizeof(g_1a7c3d0));
}
static struct Unk_Init1369 { Unk_Init1369() { T1369_InitStatics(); } } s_init1369;
