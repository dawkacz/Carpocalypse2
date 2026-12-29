/* The game's picture in memory (BRender calls it an offscreen pixelmap) and the depth buffer.
 *
 * The chip has nothing of its own for either: there is one depth buffer, and the picture reaches the screen as a texture at
 * the end of the frame. The rules are those of sdl3gpurend/devpixmp.c, which the game's code was made to work with. */
#include "drv.h"

#include <brassert.h>
#include <string.h>

/* At the end of this file. */
static const struct br_device_pixelmap_dispatch devicePixelmapDispatch;

#define F(f) offsetof(struct br_device_pixelmap, f)
static struct br_tv_template_entry devicePixelmapTemplateEntries[] = {
    { BRT(WIDTH_I32), F(pm_width), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(HEIGHT_I32), F(pm_height), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U16, 0 },
    { BRT(PIXEL_TYPE_U8), F(pm_type), BRTV_QUERY | BRTV_ALL, BRTV_CONV_I32_U8, 0 },
    { BRT(OUTPUT_FACILITY_O), F(output_facility), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
    { BRT(FACILITY_O), F(output_facility), BRTV_QUERY, BRTV_CONV_POINTER, 0 },
    { BRT(IDENTIFIER_CSTR), F(pm_identifier), BRTV_QUERY | BRTV_ALL, BRTV_CONV_POINTER, 0 },
    { BRT(MSAA_SAMPLES_I32), F(msaa_samples), BRTV_QUERY | BRTV_ALL, BRTV_CONV_COPY, 0 },
};
#undef F

/* Called from the shared free(). The picture in memory belongs to the screen, which frees it. */
void BREND_FN(DevicePixelmap, DeleteResources)(br_device_pixelmap* self) {
    if (self->use_type == BRT_DEPTH && self->asDepth.backbuffer != NULL) {
        self->asDepth.backbuffer->asBack.depthbuffer = NULL;
    }
}

struct br_tv_template* BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), templateQuery)(br_object* _self) {
    br_device_pixelmap* self = (br_device_pixelmap*)_self;

    if (self->device->templates.devicePixelmapTemplate == NULL) {
        self->device->templates.devicePixelmapTemplate = BrTVTemplateAllocate(self->device, devicePixelmapTemplateEntries,
            BR_ASIZE(devicePixelmapTemplateEntries));
    }
    return self->device->templates.devicePixelmapTemplate;
}

/*
 * Structure used to unpack the 'match' tokens/values
 */
struct pixelmapMatchTokens {
    br_int_32 width;
    br_int_32 height;
    br_int_32 pixel_bits;
    br_uint_8 type;
    br_token use_type;
    br_int_32 msaa_samples;
};

#define F(f) offsetof(struct pixelmapMatchTokens, f)
static struct br_tv_template_entry pixelmapMatchTemplateEntries[] = {
    { BRT_WIDTH_I32, NULL, F(width), BRTV_SET, BRTV_CONV_COPY },
    { BRT_HEIGHT_I32, NULL, F(height), BRTV_SET, BRTV_CONV_COPY },
    { BRT_PIXEL_BITS_I32, NULL, F(pixel_bits), BRTV_SET, BRTV_CONV_COPY },
    { BRT_PIXEL_TYPE_U8, NULL, F(type), BRTV_SET, BRTV_CONV_COPY },
    { BRT_USE_T, NULL, F(use_type), BRTV_SET, BRTV_CONV_COPY },
    { BRT_MSAA_SAMPLES_I32, NULL, F(msaa_samples), BRTV_SET, BRTV_CONV_COPY },
};
#undef F

br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), match)(br_device_pixelmap* self, br_device_pixelmap** newpm, br_token_value* tv) {
    HVIDEO video = &self->screen->asFront.video;
    br_int_32 count;
    br_error err;
    br_device_pixelmap* pm;
    struct pixelmapMatchTokens mt = {
        .width = self->pm_width,
        .height = self->pm_height,
        .pixel_bits = -1,
        .type = BR_PMT_MAX,
        .use_type = BRT_NONE,
        .msaa_samples = 0,
    };
    char tmp[80];

    if (self->device->templates.pixelmapMatchTemplate == NULL) {
        self->device->templates.pixelmapMatchTemplate = BrTVTemplateAllocate(self->device, pixelmapMatchTemplateEntries,
            BR_ASIZE(pixelmapMatchTemplateEntries));
    }
    err = BrTokenValueSetMany(&mt, &count, NULL, tv, self->device->templates.pixelmapMatchTemplate);
    if (err != BRE_OK) {
        return err;
    }

    if (mt.use_type == BRT_NO_RENDER) {
        mt.use_type = BRT_OFFSCREEN;
    }
    if (mt.use_type == BRT_DEPTH) {
        /* One for each picture, and made for it. */
        if (self->use_type != BRT_OFFSCREEN || mt.pixel_bits != 16) {
            return BRE_UNSUPPORTED;
        }
        if (self->asBack.depthbuffer != NULL) {
            return BRE_FAIL;
        }
        mt.type = BR_PMT_DEPTH_16;
    } else if (mt.use_type != BRT_OFFSCREEN) {
        return BRE_UNSUPPORTED;
    }
    if (mt.type == BR_PMT_MAX) {
        mt.type = self->pm_type;
    }
    /* This driver mixes only such a picture with the 3D. */
    if (mt.use_type == BRT_OFFSCREEN && mt.type != BR_PMT_RGB_565) {
        return BRE_UNSUPPORTED;
    }

    /* A child of the screen, so that it goes before the screen does. */
    pm = BrResAllocate(self->screen, sizeof(br_device_pixelmap), BR_MEMORY_OBJECT);
    memset(pm, 0, sizeof(br_device_pixelmap));
    pm->dispatch = &devicePixelmapDispatch;
    BrSprintfN(tmp, sizeof(tmp) - 1, "3DS:%s:%dx%d", mt.use_type == BRT_DEPTH ? "Depth" : "Backbuffer", (int)mt.width, (int)mt.height);
    pm->pm_identifier = BrResStrDup(self, tmp);
    pm->device = self->device;
    pm->output_facility = self->output_facility;
    pm->use_type = mt.use_type;
    pm->screen = self->screen;
    ++self->screen->asFront.num_refs;
    pm->pm_type = mt.type;
    pm->pm_width = mt.width;
    pm->pm_height = mt.height;
    pm->pm_row_bytes = 2 * mt.width;
    pm->pm_flags = BR_PMF_NO_ACCESS;
    pm->pm_origin_x = self->pm_origin_x;
    pm->pm_origin_y = self->pm_origin_y;

    if (mt.use_type == BRT_DEPTH) {
        self->asBack.depthbuffer = pm;
        pm->asDepth.backbuffer = self;
    } else {
        /* All of them share one picture, which stays in place: the game writes into it without locking. */
        if (video->pixels == NULL) {
            video->pixels = BrMemAllocate(pm->pm_height * pm->pm_row_bytes, BR_MEMORY_PIXELS);
            memset(video->pixels, 0, (size_t)pm->pm_height * pm->pm_row_bytes);
        }
        video->pm_type = pm->pm_type;
        video->pm_width = pm->pm_width;
        video->pm_height = pm->pm_height;
        video->pm_row_bytes = pm->pm_row_bytes;
        pm->asBack.lockedPixels = video->pixels;
        pm->pm_pixels = video->pixels;
        pm->pm_flags &= ~BR_PMF_NO_ACCESS;
    }

    *newpm = pm;
    ObjectContainerAddFront(self->output_facility, (br_object*)pm);
    return BRE_OK;
}

br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), rectangleFill)(br_device_pixelmap* self, br_rectangle* rect, br_uint_32 colour) {
    if (self->use_type == BRT_DEPTH) {
        /* The game does so before each scene. There is one depth buffer for all of them. */
        C3DREND_ClearDepth(&self->screen->asFront.video);
        return BRE_OK;
    }
    if (self->use_type != BRT_OFFSCREEN) {
        return BRE_UNSUPPORTED;
    }
    if (self->pm_pixels != NULL) {
        int stride = self->pm_row_bytes / 2;
        br_uint_16 pixel = (br_uint_16)((BR_RED(colour) >> 3) << 11 | (BR_GRN(colour) >> 2) << 5 | BR_BLU(colour) >> 3);

        C2PicaFill((br_uint_16*)self->pm_pixels + self->pm_base_y * stride + self->pm_base_x, stride,
            self->pm_width, self->pm_height, rect->x, rect->y, rect->w, rect->h, pixel);
    }
    return BRE_OK;
}

br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), fill)(br_device_pixelmap* self, br_uint_32 colour) {
    br_rectangle r;

    r.x = 0;
    r.y = 0;
    r.w = self->pm_width;
    r.h = self->pm_height;
    return self->dispatch->_rectangleFill(self, &r, colour);
}

/* The game copies its backdrops with this: always a whole picture. p and sr come out as what was copied. */
br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), rectangleCopyTo)(br_device_pixelmap* self, br_point* p,
    br_device_pixelmap* src, br_rectangle* sr) {
    br_uint_16* pixels;
    int stride, x0, x1, x, y;

    p->x = -self->pm_origin_x;
    p->y = -self->pm_origin_y;
    sr->x = -src->pm_origin_x;
    sr->y = -src->pm_origin_y;

    if (self->use_type != BRT_OFFSCREEN) {
        return BRE_UNSUPPORTED;
    }
    if (src->pm_pixels == NULL || self->screen->asFront.video.pixels == NULL) {
        return BRE_FAIL;
    }
    if (src->pm_type != self->pm_type && src->pm_type != BR_PMT_RGBA_4444) {
        return BRE_UNSUPPORTED;
    }
    stride = self->pm_row_bytes / 2;
    pixels = (br_uint_16*)self->screen->asFront.video.pixels + self->pm_base_y * stride + self->pm_base_x;
    /* The columns of the source that are in both pictures. */
    x0 = sr->x < 0 ? 0 : sr->x;
    if (p->x + (x0 - sr->x) < 0) {
        x0 = sr->x - p->x;
    }
    x1 = sr->x + sr->w;
    if (x1 > src->pm_width) {
        x1 = src->pm_width;
    }
    if (p->x + (x1 - sr->x) > self->pm_width) {
        x1 = self->pm_width - p->x + sr->x;
    }
    for (y = 0; y < sr->h && x1 > x0; y++) {
        int from_y = sr->y + y, to_y = p->y + y;
        const br_uint_16* from;
        br_uint_16* to;

        if (from_y < 0 || to_y < 0 || from_y >= src->pm_height || to_y >= self->pm_height) {
            continue;
        }
        from = (const br_uint_16*)((const char*)src->pm_pixels + from_y * src->pm_row_bytes) + x0;
        to = pixels + to_y * stride + p->x + (x0 - sr->x);
        if (src->pm_type == self->pm_type) {
            memcpy(to, from, (size_t)(x1 - x0) * 2);
        } else {
            /* Alpha is in the top four bits; a backdrop has no use for it. */
            for (x = 0; x < x1 - x0; x++) {
                unsigned c = from[x];
                unsigned r = c >> 8 & 0xF, g = c >> 4 & 0xF, b = c & 0xF;

                to[x] = (br_uint_16)((r << 1 | r >> 3) << 11 | (g << 2 | g >> 2) << 5 | (b << 1 | b >> 3));
            }
        }
    }
    self->asBack.possiblyDirty = 1;
    return BRE_OK;
}

/* The game says that it has drawn 2D. It goes to the chip once, at the end of the frame (devpmc3d.c). */
br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), flush)(br_device_pixelmap* self) {
    HVIDEO video = &self->screen->asFront.video;

    if (self->sub_pixelmap || (!self->asBack.possiblyDirty && !video->overlay_dirty)) {
        return BRE_OK;
    }
    if (video->pixels != NULL) {
        if (video->picture_in_picture.w > 0) {
            C2PicaFill(video->pixels, video->pm_row_bytes / 2, video->pm_width, video->pm_height, video->picture_in_picture.x,
                video->picture_in_picture.y, video->picture_in_picture.w, video->picture_in_picture.h, C2_PICA_KEY);
            video->picture_in_picture.w = 0;
        }
        video->overlay_dirty = 1;
    }
    self->asBack.possiblyDirty = 0;
    return BRE_OK;
}

br_error BREND_CMETHOD_DECL(BREND_CLASS(br_device_pixelmap_), directLock)(br_device_pixelmap* self, br_boolean block) {
    HVIDEO video = &self->screen->asFront.video;
    (void)block;

    ASSERT(self->use_type == BRT_OFFSCREEN);
    /* The first time in a frame, the picture starts out clear. */
    if (!video->cleared) {
        C2PicaFill(video->pixels, video->pm_row_bytes / 2, video->pm_width, video->pm_height, 0, 0,
            video->pm_width, video->pm_height, C2_PICA_KEY);
        video->cleared = 1;
    }
    self->pm_pixels = video->pixels;
    self->asBack.locked = 1;
    self->asBack.possiblyDirty = 1;
    return BRE_OK;
}

/*
 * Default dispatch table for device pixelmap
 */
static const struct br_device_pixelmap_dispatch devicePixelmapDispatch = {
    .__reserved0 = NULL,
    .__reserved1 = NULL,
    .__reserved2 = NULL,
    .__reserved3 = NULL,
    ._free = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), free),
    ._identifier = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), identifier),
    ._type = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), type),
    ._isType = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), isType),
    ._device = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), device),
    ._space = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), space),

    ._templateQuery = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), templateQuery),
    ._query = BR_CMETHOD_REF(br_object, query),
    ._queryBuffer = BR_CMETHOD_REF(br_object, queryBuffer),
    ._queryMany = BR_CMETHOD_REF(br_object, queryMany),
    ._queryManySize = BR_CMETHOD_REF(br_object, queryManySize),
    ._queryAll = BR_CMETHOD_REF(br_object, queryAll),
    ._queryAllSize = BR_CMETHOD_REF(br_object, queryAllSize),

    ._validSource = BR_CMETHOD_REF(br_device_pixelmap_mem, validSource),
    ._resize = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), resize),
    ._match = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), match),
    ._allocateSub = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), allocateSub),

    ._copy = BR_CMETHOD_REF(br_device_pixelmap_gen, copy),
    ._copyTo = BR_CMETHOD_REF(br_device_pixelmap_gen, copyTo),
    ._copyFrom = BR_CMETHOD_REF(br_device_pixelmap_gen, copyFrom),
    ._fill = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), fill),
    ._doubleBuffer = BR_CMETHOD_REF(br_device_pixelmap_fail, doubleBuffer),

    ._copyDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyDirty),
    ._copyToDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyToDirty),
    ._copyFromDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, copyFromDirty),
    ._fillDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, fillDirty),
    ._doubleBufferDirty = BR_CMETHOD_REF(br_device_pixelmap_gen, doubleBufferDirty),

    ._rectangle = BR_CMETHOD_REF(br_device_pixelmap_gen, rectangle),
    ._rectangle2 = BR_CMETHOD_REF(br_device_pixelmap_gen, rectangle2),
    ._rectangleCopy = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), rectangleCopy),
    ._rectangleCopyTo = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), rectangleCopyTo),
    ._rectangleCopyFrom = BR_CMETHOD_REF(br_device_pixelmap_fail, rectangleCopyFrom),
    ._rectangleStretchCopy = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), rectangleStretchCopy),
    ._rectangleStretchCopyTo = BR_CMETHOD_REF(br_device_pixelmap_fail, rectangleStretchCopyTo),
    ._rectangleStretchCopyFrom = BR_CMETHOD_REF(br_device_pixelmap_fail, rectangleStretchCopyFrom),
    ._rectangleFill = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), rectangleFill),
    ._pixelSet = BR_CMETHOD_REF(br_device_pixelmap_mem, pixelSet),
    ._line = BR_CMETHOD_REF(br_device_pixelmap_mem, line),
    ._copyBits = BR_CMETHOD_REF(br_device_pixelmap_mem, copyBits),

    ._text = BR_CMETHOD_REF(br_device_pixelmap_gen, text),
    ._textBounds = BR_CMETHOD_REF(br_device_pixelmap_gen, textBounds),

    ._rowSize = BR_CMETHOD_REF(br_device_pixelmap_fail, rowSize),
    ._rowQuery = BR_CMETHOD_REF(br_device_pixelmap_fail, rowQuery),
    ._rowSet = BR_CMETHOD_REF(br_device_pixelmap_fail, rowSet),

    ._pixelQuery = BR_CMETHOD_REF(br_device_pixelmap_fail, pixelQuery),
    ._pixelAddressQuery = BR_CMETHOD_REF(br_device_pixelmap_fail, pixelAddressQuery),

    ._pixelAddressSet = BR_CMETHOD_REF(br_device_pixelmap_fail, pixelAddressSet),
    ._originSet = BR_CMETHOD_REF(br_device_pixelmap_mem, originSet),

    ._flush = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), flush),
    ._synchronise = BR_CMETHOD_REF(br_device_pixelmap_fail, synchronise),
    ._directLock = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), directLock),
    ._directUnlock = BREND_CMETHOD_REF(BREND_CLASS(br_device_pixelmap_), directUnlock)
};
