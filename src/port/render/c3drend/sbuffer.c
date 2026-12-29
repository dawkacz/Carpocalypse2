/* Textures. The chip reads them as squares of 8x8 texels in 16 bits, with sides that are a power of 2, and smaller copies
 * for the distance (pica_pixels.h). */
#include "drv.h"

#include <stdlib.h>
#include <string.h>

#include "pixconv.h"
#include "scene.h"

static const GPU_TEXCOLOR g_chip_formats[] = { GPU_RGBA8, GPU_RGBA5551, GPU_RGB565, GPU_RGBA4 };

void BufferStoredC3DInitFields(struct br_buffer_stored* self) {
    memset(&self->texture, 0, sizeof(self->texture));
    self->blended = BR_FALSE;
    self->cut_out = BR_FALSE;
    self->table_changed = BR_FALSE;
}

/* Nonzero for a pixelmap that looks like a shade table: a colour in each column. The software renderer reads those. The game
 * changes them twice for the shadow of each car in each picture, and here nothing is drawn with them. */
static int IsShadeTable(const br_pixelmap* pm) {
    return pm->type == BR_PMT_INDEX_8 && pm->width == 256;
}

/* Makes the texture show a picture (R, G, B, A bytes). levels: with smaller copies. */
static br_error Upload(struct br_buffer_stored* self, const br_uint_8* rgba, int w, int h, int levels) {
    HVIDEO video = C3DREND_LiveVideo();
    int tw = C2PicaTextureSide(w);
    int th = C2PicaTextureSide(h);
    int blended, level;
    tPica_format format = C2PicaChooseFormat(rgba, (size_t)w * h, &blended);
    br_uint_8* scaled = malloc((size_t)tw * th * 4);

    if (scaled == NULL) {
        return BRE_NO_MEMORY;
    }
    C2PicaResize(rgba, w, h, scaled, tw, th);

    /* The chip may still read the old one for the last frame. */
    C3DREND_FreeTextureLater(video, &self->texture);
    for (;;) {
        C3D_TexInitParams params;

        memset(&params, 0, sizeof(params));
        params.width = (u16)tw;
        params.height = (u16)th;
        params.maxLevel = levels ? (u8)(C2PicaLevels(tw, th) - 1) : 0;
        params.format = g_chip_formats[format];
        params.type = GPU_TEX_2D;
        if (C3D_TexInitWithParams(&self->texture, NULL, params)) {
            break;
        }
        memset(&self->texture, 0, sizeof(self->texture));
        if (C3DREND_ReclaimMemory(video)) {
            continue;
        }
        /* Memory is short: a coarse texture is better than none. */
        if (tw <= 2 * C2_PICA_MIN_TEXTURE || th <= 2 * C2_PICA_MIN_TEXTURE) {
            BrWarning("c3drend: no memory for a texture (%dx%d)", w, h);
            free(scaled);
            return BRE_NO_MEMORY;
        }
        C2PicaHalve(scaled, tw, th, scaled);
        tw /= 2;
        th /= 2;
    }
    C3D_TexSetWrap(&self->texture, GPU_REPEAT, GPU_REPEAT);
    for (level = 0; level <= self->texture.maxLevel; level++) {
        if (level != 0) {
            C2PicaHalve(scaled, tw, th, scaled);
            tw /= 2;
            th /= 2;
        }
        C2PicaTile(scaled, tw, th, format, C3D_Tex2DGetImagePtr(&self->texture, level, NULL));
    }
    C3D_TexFlush(&self->texture);
    free(scaled);
    self->format = format;
    self->blended = blended;
    self->cut_out = format == ePica_rgba5551;
    return BRE_OK;
}

/* From a pixelmap in memory. */
static br_error UploadPixelmap(struct br_buffer_stored* self, br_pixelmap* pm) {
    const br_uint_32* palette = NULL;
    br_device_clut* clut = self->device->clut;
    br_uint_32* rgba;
    br_error error;

    if ((pm->flags & BR_PMF_NO_ACCESS) || pm->pixels == NULL) {
        return BRE_FAIL;
    }
    self->table_changed = BR_FALSE;
    self->palette_pointer = NULL;
    self->paletted_source_dirty = BR_FALSE;
    if (pm->type == BR_PMT_INDEX_8) {
        palette = Scene_TexturePalette(pm);
        if (palette == NULL && clut != NULL) {
            palette = clut->entries;
            self->palette_pointer = clut;
            self->palette_revision = clut->revision;
        }
    }
    rgba = malloc((size_t)pm->width * pm->height * 4);
    if (rgba == NULL) {
        return BRE_NO_MEMORY;
    }
    error = BREND_FN(Pixelmap, ExpandToRGBA8888)(pm->pixels, pm->width, pm->height, pm->row_bytes, pm->type, rgba, palette);
    if (error == BRE_OK) {
        error = Upload(self, (const br_uint_8*)rgba, pm->width, pm->height, 1);
    }
    free(rgba);
    return error;
}

void BufferStoredC3DRefresh(struct br_buffer_stored* self) {
    br_pixelmap* pm = self->source;

    if (pm == NULL) {
        return;
    }
    if (ObjectDevice(pm) == self->device) {
        /* A picture that the game draws into a part of the screen's memory, and then shows on a model. */
        br_device_pixelmap* dpm = (br_device_pixelmap*)pm;
        br_uint_32* rgba;

        if (dpm->use_type != BRT_OFFSCREEN || dpm->screen->asFront.video.pixels == NULL || dpm->pm_type != BR_PMT_RGB_565) {
            return;
        }
        rgba = malloc((size_t)dpm->pm_width * dpm->pm_height * 4);
        if (rgba == NULL) {
            return;
        }
        if (BREND_FN(Pixelmap, ExpandToRGBA8888)((const char*)dpm->screen->asFront.video.pixels
                    + dpm->pm_base_y * dpm->pm_row_bytes + dpm->pm_base_x * 2,
                dpm->pm_width, dpm->pm_height, dpm->pm_row_bytes, dpm->pm_type, rgba, NULL) == BRE_OK) {
            Upload(self, (const br_uint_8*)rgba, dpm->pm_width, dpm->pm_height, 0);
        }
        free(rgba);
        return;
    }
    if (self->table_changed || (self->palette_pointer != NULL && self->palette_pointer->revision != self->palette_revision)) {
        UploadPixelmap(self, pm);
    }
}

br_error BREND_CMETHOD_DECL(BREND_CLASS(br_buffer_stored_), update)(struct br_buffer_stored* self,
    struct br_device_pixelmap* pm, br_token_value* tv) {
    br_device* device;
    br_error error;
    (void)tv;

    if (pm == NULL) {
        return BRE_FAIL;
    }
    device = ObjectDevice(pm);
    if (device == NULL && self->source == (br_pixelmap*)pm && IsShadeTable(self->source)) {
        self->table_changed = BR_TRUE;
    } else if (device == NULL) {
        error = UploadPixelmap(self, (br_pixelmap*)pm);
        if (error != BRE_OK) {
            return error;
        }
    } else if (device != self->device) {
        return BRE_FAIL;
    }
    self->source = (br_pixelmap*)pm;
    self->source_flags = pm->pm_flags;
    return BRE_OK;
}

void BREND_CMETHOD_DECL(BREND_CLASS(br_buffer_stored_), free)(br_object* _self) {
    br_buffer_stored* self = (br_buffer_stored*)_self;

    ObjectContainerRemove(self->renderer, (br_object*)self);
    C3DREND_FreeTextureLater(C3DREND_LiveVideo(), &self->texture);
    BrResFreeNoCallback(self);
}
