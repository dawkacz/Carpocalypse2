#ifndef _SBUFFER_H_
#define _SBUFFER_H_

/* A texture of BRender on the graphics chip. */

#ifdef BR_BUFFER_STORED_PRIVATE

typedef struct br_buffer_stored {
    struct br_buffer_stored_dispatch* dispatch;
    const char* identifier;

    br_device* device;
    br_renderer* renderer;

    br_pixelmap* source;
    br_uint_16 source_flags;

    C3D_Tex texture;                    /* data == NULL: none */
    tPica_format format;

    br_boolean blended;                 /* some texels are not opaque */
    br_boolean cut_out;                 /* ... and those are clear */

    struct br_tv_template* templates;

    br_boolean table_changed;           /* to upload when something is drawn with it */
    br_boolean paletted_source_dirty;
    br_uint_32 palette_revision;
    struct br_device_clut* palette_pointer;
} br_buffer_stored;

/* Makes the texture follow its source, when that is the screen's palette or a part of the screen. */
void BufferStoredC3DRefresh(struct br_buffer_stored* self);

#endif

#endif
