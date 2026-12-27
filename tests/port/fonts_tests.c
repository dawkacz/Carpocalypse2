/* Tests for what the game's fonts need on today's screens (src/port/fonts): the quads that letters are drawn on, for a
 * font that the game's own CreatePolyFont loads. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "font.h"
#include "graphics.h"

#include "test_font.h"
#include "test_harness.h"

#include <brender/brender.h>

/* Letters of the font below: the column and the row of their only texel with ink, of 16. Four letters fill a row of the
 * page. Those of its second row are unlike the ones above them. */
static const struct {
    const char* what;
    int right, bottom;
} g_letters[] = {
    { "narrow, last row empty", 4, 12 },
    { "narrow, ink in the last row", 6, 15 },
    { "as wide as the cell", 15, 14 },
    { "the whole cell", 15, 15 },
    { "ink in the last row, second row of the page", 9, 15 },
    { "one texel, second row of the page", 0, 0 },
};

static tU16 OneTexel(int pLetter, int pX, int pY) {
    return pX == g_letters[pLetter].right && pY == g_letters[pLetter].bottom ? 0xffff : 0;
}

static tU16 AllInk(int pLetter, int pX, int pY) {
    (void)pLetter, (void)pX, (void)pY;
    return 0xffff;
}

/* Largest texture coordinate pAxis (0 = across, 1 = down) of a letter's quad: which share of its cell is drawn. */
static float DrawnShare(br_model* pModel, int pAxis) {
    const struct v11model* prepared = pModel->prepared;
    float largest = 0.f;
    int i;

    for (i = 0; i < prepared->groups[0].nvertices; i++) {
        if (prepared->groups[0].vertices[i].map.v[pAxis] > largest) {
            largest = prepared->groups[0].vertices[i].map.v[pAxis];
        }
    }
    return largest;
}

/* The game asks for a quad as large as the letter's whole cell. Invariant: the quad is only as wide as the letter, and
 * without an empty last row, and maps the same share of the cell. So the texels keep their size, and the next letter in
 * the page stays out of reach. */
static void test_quad_fits_the_letter(void) {
    size_t i;

    /* another font first, so that the letters are not in the first page */
    LoadTestFont(kPolyfont_ingame_medium_blue, "c2_fonts_test", BR_PMT_RGBA_4444, 16, (int)CARPOCALYPSE2_ASIZE(g_letters), AllInk);
    LoadTestFont(kPolyfont_ingame_medium_red, "c2_fonts_test", BR_PMT_RGBA_4444, 16, (int)CARPOCALYPSE2_ASIZE(g_letters), OneTexel);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(g_letters); i++) {
        const tPolyFontGlyph* glyph = &gPoly_fonts[kPolyfont_ingame_medium_red].glyphs['A' + i];
        int width = g_letters[i].right + 1;
        int height = g_letters[i].bottom == 15 ? 16 : 15;

        if (!ExpectTrue(g_letters[i].what, glyph->used && glyph->model != NULL)) {
            continue;
        }
        ExpectInt("width of the letter", glyph->glyph_width, width);
        ExpectNear("width of the quad", glyph->model->bounds.max.v[0], width, 0.);
        ExpectNear("height of the quad", -glyph->model->bounds.min.v[1], height, 0.);
        ExpectNear("share of the cell across", DrawnShare(glyph->model, 0), width / 16.f, 1e-6);
        ExpectNear("share of the cell down", DrawnShare(glyph->model, 1), height / 16.f, 1e-6);
    }
}

/* Invariant: letters of one size use one model together (CreatePolyFont, 0x004643f0). In the port every letter had its own,
 * and a font that was loaded again left all of them behind. */
static void test_letters_of_one_size_share_a_quad(void) {
    const tPolyFontGlyph* glyphs = gPoly_fonts[kPolyfont_ingame_medium_green].glyphs;
    size_t i;
    br_model* model;

    LoadTestFont(kPolyfont_ingame_medium_green, "c2_fonts_test", BR_PMT_RGBA_4444, 16, (int)CARPOCALYPSE2_ASIZE(g_letters), AllInk);
    model = glyphs['A'].model;
    ExpectTrue("a quad", model != NULL);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(g_letters); i++) {
        ExpectPtr("the same one", glyphs['A' + i].model, model);
    }
    LoadTestFont(kPolyfont_ingame_medium_green, "c2_fonts_test", BR_PMT_RGBA_4444, 16, (int)CARPOCALYPSE2_ASIZE(g_letters), AllInk);
    ExpectPtr("the next time too", glyphs['A'].model, model);
}

static const tC2_test g_tests[] = {
    C2_TEST(quad_fits_the_letter),
    C2_TEST(letters_of_one_size_share_a_quad),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("fonts", g_tests, argc, argv, NULL);
}
