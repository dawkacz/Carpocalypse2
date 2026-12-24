/* Smooth fonts: the letters of the game's fonts are filtered instead of blocky. */
#include "mods.h"

#include "c2_fn.h"
#include "font.h"

#include "brender/brender.h"

/* Makes the clear texels of a font page (ARGB4444) transparent white. The letters are white with soft alpha edges and get
 * their colour from the vertices of the quad. Smoothing would mix black clear texels into those edges as a dark outline.
 * This includes the part of a page without letters: at the top of a page, smoothing reaches around to its bottom.
 * A page of any other type has no alpha and stays as it is. */
static void WhitenClearTexels(br_pixelmap* pPage) {
    int x, y;

    if (pPage->type != BR_PMT_RGBA_4444) {
        return;
    }
    for (y = 0; y < pPage->height; y++) {
        tU16* row = (tU16*)((char*)pPage->pixels + y * pPage->row_bytes);

        for (x = 0; x < pPage->width; x++) {
            if ((row[x] >> 12) == 0) {
                row[x] = 0x0fff;
            }
        }
    }
}

/* Wraps the original (0x004643f0), which loads a font into new texture pages, starting at gSize_font_texture_pages. */
void C2_HOOK_FASTCALL CreatePolyFont(const char* pName, int pSize, int pIndex) {
    int page = gSize_font_texture_pages;

    CreatePolyFont__original(pName, pSize, pIndex);
    if (!Mods_SwitchedOn("C2_SMOOTH_FONTS")) {
        return;
    }
    for (; page < gSize_font_texture_pages; page++) {
        /* the last page does not exist when the letters just filled the one before */
        if (gTexture_maps[page] != NULL) {
            WhitenClearTexels(gTexture_maps[page]);
            BrMapUpdate(gTexture_maps[page], BR_MAPU_ALL);
        }
    }
}

/* Wraps the original (0x00464cf0), which makes one of the materials that the letters share. The original draws at 640x480,
 * one texel per pixel. Scaled up, unfiltered letters turn blocky. */
br_material* C2_HOOK_FASTCALL CreatePolyMaterial(int pTexture_id) {
    br_material* material = CreatePolyMaterial__original(pTexture_id);

    if (Mods_SwitchedOn("C2_SMOOTH_FONTS")) {
        material->flags |= BR_MATF_MAP_INTERPOLATION;
        BrMaterialUpdate(material, BR_MATU_RENDERING);
    }
    return material;
}
