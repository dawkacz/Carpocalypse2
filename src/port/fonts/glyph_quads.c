/* The quads that the letters of the game's fonts are drawn on, for screens larger than 640x480 and for multisampling. */
#include "c2_fn.h"
#include "font.h"

#include "brender/brender.h"

/* Rows of the letter that need drawing: all pSize of them, or one less when the last one is empty. pGlyph's cell is the
 * pSize square of its texture page (16-bit) at texCoord. */
static int GlyphHeight(const tPolyFontGlyph* pGlyph, int pSize) {
    const br_pixelmap* page = gTexture_maps[pGlyph->index];
    int left = (int)(pGlyph->texCoord.v[0] * page->width);
    int last_row = (int)(pGlyph->texCoord.v[1] * page->height) + pSize - 1;
    const tU16* texels = (const tU16*)((const char*)page->pixels + last_row * page->row_bytes) + left;
    int x;

    for (x = 0; x < pSize; x++) {
        if (texels[x] != 0) {
            return pSize;
        }
    }
    return pSize - 1;
}

/* Wraps the original (part of 0x004643f0), which makes the quad for one letter. CreatePolyFont asks for one as large as
 * the letter's whole cell in the texture page. Where a pixel is only partly covered by the right or bottom edge of the
 * quad, multisampling reads the texture slightly past that edge, and past a full cell lies the next letter: it showed as
 * stray lines beside and below the text. So the quad ends where the letter does. The original function maps the same
 * share of the cell to it, so the letter itself does not change. By now the letter is in its page and its width is
 * known. */
br_model* C2_HOOK_FASTCALL CreateFontCharacterModel(int pIndex, int pAscii, int pWidth, int pHeight, const char* pName) {
    const tPolyFontGlyph* glyph = &gPoly_fonts[pIndex].glyphs[pAscii];

    (void)pWidth;
    return CreateFontCharacterModel__original(pIndex, pAscii, glyph->glyph_width, GlyphHeight(glyph, pHeight), pName);
}
