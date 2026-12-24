/* Smooth font tests (src/mods/smooth_fonts): the switches, the smoothing of the material that letters share, and the
 * clear texels of the pages, for fonts that the game's own CreatePolyFont loads. Runs without game data, a window or a
 * real renderer. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "font.h"
#include "graphics.h"

#include "stand_in_renderer.h"
#include "test_font.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

/* What the renderer was last told: the filter of a material, and the texels of each page as they were then. */
static br_token g_told_filter;
static tU16 g_told_pages[8][64 * 64];

/* Sets an environment variable; an empty value counts as not set. */
static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

static br_error C2_HOOK_CDECL RecordFilter(br_renderer* pRenderer, br_token pPart, br_int_32 pIndex, br_token_value* pValues, br_int_32* pCount) {
    (void)pRenderer, (void)pPart, (void)pIndex, (void)pCount;
    for (; pValues->t != BR_NULL_TOKEN; pValues++) {
        if (pValues->t == BRT_MAP_INTERPOLATION_T) {
            g_told_filter = pValues->v.t;
        }
    }
    return 0;
}

/* The page stays without a stored copy, so every update of it ends here. */
static br_error C2_HOOK_CDECL RecordPage(br_renderer* pRenderer, br_buffer_stored** pStored, br_token pUse, br_device_pixelmap* pMap, br_token_value* pValues) {
    const br_pixelmap* page = (const br_pixelmap*)pMap;
    int i;

    (void)pRenderer, (void)pStored, (void)pUse, (void)pValues;
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(g_told_pages); i++) {
        if (page == gTexture_maps[i]) {
            memcpy(g_told_pages[i], page->pixels, sizeof(g_told_pages[i]));
        }
    }
    return 0;
}

static void UseRecordingRenderer(void) {
    UseStandInRenderer(NULL, NULL);
    v1db.renderer->dispatch->_partSetMany = RecordFilter;
    v1db.renderer->dispatch->_bufferStoredNew = RecordPage;
}

/* Every kind of texel, from left to right: clear, clear with a colour, soft, solid; then clear again. */
static tU16 AllKinds(int pLetter, int pX, int pY) {
    static const tU16 texels[] = { 0x0000, 0x0f0f, 0x7fff, 0xffff };

    (void)pLetter, (void)pY;
    return pX < (int)CARPOCALYPSE2_ASIZE(texels) ? texels[pX] : 0x0000;
}

/* Checks the texels of a letter's first row, in the page and in what the renderer was told about the page. */
static void ExpectTexels(const char* pWhat, int pLetter, const tU16 pWant[5]) {
    const tPolyFontGlyph* glyph = &gPoly_fonts[kPolyfont_ingame_medium_red].glyphs['A' + pLetter];
    const br_pixelmap* page = gTexture_maps[glyph->index];
    int left = (int)(glyph->texCoord.v[0] * 64.f);
    int top = (int)(glyph->texCoord.v[1] * 64.f);
    int i;

    for (i = 0; i < 5; i++) {
        ExpectInt(pWhat, ((const tU16*)((const char*)page->pixels + top * page->row_bytes))[left + i], pWant[i]);
        ExpectInt("the renderer has it too", g_told_pages[glyph->index][top * 64 + left + i], pWant[i]);
    }
}

static const tU16 g_as_loaded[5] = { 0x0000, 0x0f0f, 0x7fff, 0xffff, 0x0000 };
static const tU16 g_whitened[5] = { 0x0fff, 0x0fff, 0x7fff, 0xffff, 0x0fff };

/* Invariant: on unless C2_SMOOTH_FONTS says no, or C2_CLASSIC=1 is set and C2_SMOOTH_FONTS is not. When it is on, letters
 * are filtered and their clear texels are white. When it is off, both are as in the original. */
static void test_switches(void) {
    static const struct {
        const char *what, *classic, *smooth_fonts;
        int on;
    } cases[] = {
        { "nothing set", "", "", 1 },
        { "off", "", "0", 0 },
        { "on", "", "1", 1 },
        { "classic", "1", "", 0 },
        { "classic, but with smooth fonts", "1", "1", 1 },
        { "not classic", "0", "", 1 },
    };
    size_t i;

    UseRecordingRenderer();
    for (i = 0; i < CARPOCALYPSE2_ASIZE(cases); i++) {
        br_material* material;

        SetVariable("C2_CLASSIC", cases[i].classic);
        SetVariable("C2_SMOOTH_FONTS", cases[i].smooth_fonts);
        gSize_font_texture_pages = 0;
        material = CreatePolyMaterial(0);
        ExpectInt(cases[i].what, (material->flags & BR_MATF_MAP_INTERPOLATION) != 0, cases[i].on);
        ExpectInt("the renderer filters letters", g_told_filter == BRT_LINEAR, cases[i].on);
        LoadTestFont(kPolyfont_ingame_medium_red, "c2_smooth_fonts_test", BR_PMT_RGBA_4444, 16, 1, AllKinds);
        ExpectTexels(cases[i].what, 0, cases[i].on ? g_whitened : g_as_loaded);
    }
    SetVariable("C2_CLASSIC", "");
    SetVariable("C2_SMOOTH_FONTS", "");
}

/* A font takes as many pages as it needs. Invariant: the clear texels of all of them turn white, also where the last page
 * has no letters, and the page before the font's first one stays as it is. Soft and solid texels keep their value. */
static void test_every_page_of_the_font(void) {
    const tU16* before;
    int first;

    UseRecordingRenderer();
    SetVariable("C2_SMOOTH_FONTS", "0");
    gSize_font_texture_pages = 0;
    LoadTestFont(kPolyfont_ingame_medium_blue, "c2_smooth_fonts_test", BR_PMT_RGBA_4444, 32, 1, AllKinds);
    SetVariable("C2_SMOOTH_FONTS", "");
    first = gSize_font_texture_pages;

    /* four letters to a page */
    LoadTestFont(kPolyfont_ingame_medium_red, "c2_smooth_fonts_test", BR_PMT_RGBA_4444, 32, 6, AllKinds);
    ExpectInt("two pages", gSize_font_texture_pages - first, 2);
    ExpectTexels("first letter", 0, g_whitened);
    ExpectTexels("last letter of the first page", 3, g_whitened);
    ExpectTexels("last letter of the second page", 5, g_whitened);
    ExpectInt("below the letters of the second page", ((const tU16*)gTexture_maps[first + 1]->pixels)[63 * 64], 0x0fff);
    before = gTexture_maps[first - 1]->pixels;
    ExpectInt("the page before", before[0], 0x0000);
}

/* When the last letter just fills a page, the game counts one more page, which does not exist. */
static void test_font_that_fills_its_page(void) {
    int first = gSize_font_texture_pages;

    UseRecordingRenderer();
    LoadTestFont(kPolyfont_ingame_medium_red, "c2_smooth_fonts_test", BR_PMT_RGBA_4444, 32, 4, AllKinds);
    ExpectInt("counts two pages", gSize_font_texture_pages - first, 2);
    ExpectPtr("the second does not exist", gTexture_maps[first + 1], NULL);
    ExpectTexels("last letter", 3, g_whitened);
}

/* A font without an alpha channel has no clear texels: 0x0f0f is a colour there. */
static void test_font_without_alpha(void) {
    UseRecordingRenderer();
    LoadTestFont(kPolyfont_ingame_medium_red, "c2_smooth_fonts_test", BR_PMT_RGB_565, 16, 1, AllKinds);
    ExpectTexels("as loaded", 0, g_as_loaded);
}

static const tC2_test g_tests[] = {
    C2_TEST(switches),
    C2_TEST(every_page_of_the_font),
    C2_TEST(font_that_fills_its_page),
    C2_TEST(font_without_alpha),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("smooth_fonts", g_tests, argc, argv, NULL);
}
