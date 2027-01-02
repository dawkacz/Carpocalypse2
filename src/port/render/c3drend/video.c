/* The graphics chip of the Nintendo 3DS (PICA200), through citro3d: frames, memory it reads, and drawing.
 *
 * Coordinates. The screens lie on their side in memory: 240 wide and 400 (the upper one) or 320 high, with the first line at
 * the right edge as the player sees it. So a point that BRender puts at (x, y) goes to (y, -x), here and in modelrender.c.
 *
 * Depth. The chip keeps z from -w to 0 and turns it into a depth of 1 (near) to 0 (far). BRender has near at w, far at -w. */
#include "drv.h"

#include <stdlib.h>
#include <string.h>

#include "flat_shbin.h"
#include "model_shbin.h"

/* A race needs about 1.2 kB of commands for each model group. */
#define COMMAND_BYTES 0x180000
/* No draw needs more words than this. */
#define COMMAND_WORDS_PER_DRAW 1024
#define RING_BYTES 0x400000

/* The shader's bools: b0 to b4 in the order of model.v.pica. */
#define MODEL_BOOLS 5
/* citro3d counts all kinds of uniforms together, and picasso each kind from 0. */
#define FIRST_INTEGER 0x60
#define FIRST_BOOL 0x68

typedef struct tFlat_vertex {
    float p[3];
    float uv[2];
    br_uint_8 c[4];
} tFlat_vertex;

static HVIDEO g_live;
static tC3DREND_callbacks g_callbacks;
static tC3DREND_stats g_stats, g_last_stats;

static DVLB_s* g_model_dvlb;
static DVLB_s* g_flat_dvlb;
static shaderProgram_s g_model_program, g_flat_program;
static C3D_AttrInfo g_model_attributes, g_flat_attributes;

/* What the chip was told last, to leave out what stays the same. */
static struct {
    int valid;
    int program;                /* 1: model, 2: flat */
    int combiners;              /* CombinerKey */
    int tests;
    tC3d_rect viewport;
} g_current;

static struct {
    void** linear;
    C3D_Tex* textures;
    unsigned linear_count, linear_size;
    unsigned texture_count, texture_size;
} g_garbage;

void C3DREND_SetCallbacks(const tC3DREND_callbacks* callbacks) {
    g_callbacks = *callbacks;
}

const tC3DREND_callbacks* C3DREND_Callbacks(void) {
    return &g_callbacks;
}

const tC3DREND_stats* C3DREND_Stats(void) {
    return &g_last_stats;
}

HVIDEO C3DREND_LiveVideo(void) {
    return g_live;
}

void C3DREND_SetDrawAbove2D(int on) {
    if (g_live != NULL) {
        g_live->draw_above_2d = on;
    }
}

/* ------------------------------------------------------------------------------------------------------- memory --- */

/* Makes room for one more. Returns 0 when there is no memory. */
static int Grow(void** items, unsigned* size, unsigned count, size_t item_size) {
    if (count == *size) {
        unsigned new_size = *size == 0 ? 32 : *size * 2;
        void* grown = realloc(*items, new_size * item_size);

        if (grown == NULL) {
            return 0;
        }
        *items = grown;
        *size = new_size;
    }
    return 1;
}

static void EmptyGarbage(void) {
    unsigned i;

    for (i = 0; i < g_garbage.linear_count; i++) {
        linearFree(g_garbage.linear[i]);
    }
    for (i = 0; i < g_garbage.texture_count; i++) {
        C3D_TexDelete(&g_garbage.textures[i]);
    }
    g_garbage.linear_count = 0;
    g_garbage.texture_count = 0;
}

int C3DREND_ReclaimMemory(HVIDEO video) {
    if (video == NULL || !video->open || video->in_frame || g_garbage.linear_count + g_garbage.texture_count == 0) {
        return 0;
    }
    /* The start of a frame waits until the chip has finished the last one. This frame stays empty and does not show. */
    C3D_FrameBegin(0);
    EmptyGarbage();
    C3D_FrameEnd(0);
    return 1;
}

void* C3DREND_LinearAllocate(u32 bytes) {
    void* result = linearAlloc(bytes);

    if (result == NULL && C3DREND_ReclaimMemory(g_live)) {
        result = linearAlloc(bytes);
    }
    return result;
}

void C3DREND_FreeLater(HVIDEO video, void* linear) {
    if (linear == NULL) {
        return;
    }
    if (video == NULL || !video->open) {
        linearFree(linear); /* the chip has stopped */
        return;
    }
    if (Grow((void**)&g_garbage.linear, &g_garbage.linear_size, g_garbage.linear_count, sizeof(*g_garbage.linear))) {
        g_garbage.linear[g_garbage.linear_count++] = linear;
    }
}

void C3DREND_FreeTextureLater(HVIDEO video, C3D_Tex* texture) {
    if (texture->data == NULL) {
        return;
    }
    if (video == NULL || !video->open) {
        C3D_TexDelete(texture);
    } else if (Grow((void**)&g_garbage.textures, &g_garbage.texture_size, g_garbage.texture_count, sizeof(*g_garbage.textures))) {
        g_garbage.textures[g_garbage.texture_count++] = *texture;
    }
    memset(texture, 0, sizeof(*texture));
}

void* C3DREND_RingAllocate(HVIDEO video, u32 bytes) {
    void* result;

    bytes = (bytes + 15) & ~15u;
    if (!video->in_frame || video->ring_used + bytes > video->ring_size) {
        return NULL;
    }
    result = video->ring + video->ring_used;
    video->ring_used += bytes;
    return result;
}

/* ------------------------------------------------------------------------------------------------- start and end --- */

static int LoadProgram(shaderProgram_s* program, DVLB_s** dvlb, const u8* code, u32 size) {
    /* The loader takes the code as words that it may write to. */
    *dvlb = DVLB_ParseFile((u32*)(uintptr_t)code, size);
    if (*dvlb == NULL) {
        return 0;
    }
    shaderProgramInit(program);
    return shaderProgramSetVsh(program, &(*dvlb)->DVLE[0]) == 0;
}

int C3DREND_VideoOpen(HVIDEO video) {
    memset(video, 0, sizeof(*video));

    /* SDL has started the screens. */
    gfxSetScreenFormat(GFX_TOP, GSP_BGR8_OES);
    gfxSet3D(false);
    if (!C3D_Init(COMMAND_BYTES)) {
        BrWarning("c3drend: C3D_Init failed");
        return 0;
    }
    video->target = C3D_RenderTargetCreate(C3DREND_FB_W, C3DREND_FB_H, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
    video->ring = linearAlloc(RING_BYTES);
    if (video->target == NULL || video->ring == NULL
        || !C3D_TexInit(&video->overlay, C3DREND_OVERLAY_TEXTURE_W, C3DREND_OVERLAY_TEXTURE_H, GPU_RGBA8)
        || !LoadProgram(&g_model_program, &g_model_dvlb, model_shbin, model_shbin_size)
        || !LoadProgram(&g_flat_program, &g_flat_dvlb, flat_shbin, flat_shbin_size)) {
        BrWarning("c3drend: no memory for the screen");
        C3D_Fini();
        return 0;
    }
    video->ring_size = RING_BYTES;
    C3D_RenderTargetSetOutput(video->target, GFX_TOP, GFX_LEFT,
        GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0)
            | GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8)
            | GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO));

    AttrInfo_Init(&g_model_attributes);
    AttrInfo_AddLoader(&g_model_attributes, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(&g_model_attributes, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(&g_model_attributes, 2, GPU_BYTE, 4);
    AttrInfo_AddLoader(&g_model_attributes, 3, GPU_UNSIGNED_BYTE, 4);
    AttrInfo_Init(&g_flat_attributes);
    AttrInfo_AddLoader(&g_flat_attributes, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(&g_flat_attributes, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(&g_flat_attributes, 2, GPU_UNSIGNED_BYTE, 4);

    memset(video->overlay.data, 0, video->overlay.size);
    C3D_TexFlush(&video->overlay);

    C3D_DepthMap(true, -1.f, 0.f);
    video->open = 1;
    g_live = video;
    return 1;
}

void C3DREND_VideoClose(HVIDEO video) {
    int i;

    if (!video->open) {
        return;
    }
    if (video->in_frame) {
        C3D_FrameEnd(0);
        video->in_frame = 0;
    }
    /* Waits until the chip is done. */
    if (C3D_FrameBegin(0)) {
        C3D_FrameEnd(0);
    }
    gspWaitForVBlank();
    EmptyGarbage();
    free(g_garbage.linear);
    free(g_garbage.textures);
    memset(&g_garbage, 0, sizeof(g_garbage));
    for (i = 0; i < C3DREND_BACKGROUNDS; i++) {
        if (video->background[i].data != NULL) {
            C3D_TexDelete(&video->background[i]);
        }
    }
    C3D_TexDelete(&video->overlay);
    linearFree(video->ring);
    free(video->transparent.items);
    free(video->transparent.sorted);
    free(video->above_2d.items);
    free(video->above_2d.sorted);
    C3D_RenderTargetDelete(video->target);
    shaderProgramFree(&g_model_program);
    shaderProgramFree(&g_flat_program);
    DVLB_Free(g_model_dvlb);
    DVLB_Free(g_flat_dvlb);
    C3D_Fini();
    video->open = 0;
    g_live = NULL;
    memset(&g_current, 0, sizeof(g_current));
}

/* ------------------------------------------------------------------------------------------------------- frames --- */

void C3DREND_BeginFrame(HVIDEO video) {
    if (video->in_frame || !video->open) {
        return;
    }
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
    /* The chip has finished the frame before this one. */
    EmptyGarbage();
    video->in_frame = 1;
    video->frame++;
    video->ring_used = 0;
    video->backgrounds_used = 0;
    video->depth_used = 0;
    video->scene_started = 0;
    video->scene_depth = 0;
    video->purge_pending = 0;
    memset(&g_stats, 0, sizeof(g_stats));
    C3D_RenderTargetClear(video->target, C3D_CLEAR_ALL, 0x000000FF, 0);
    C3D_FrameDrawOn(video->target);
    memset(&g_current, 0, sizeof(g_current));
}

void C3DREND_EndFrame(HVIDEO video) {
    u32* buffer;
    u32 size, used;

    GPUCMD_GetBuffer(&buffer, &size, &used);
    g_stats.command_bytes = used * 4;
    g_stats.vertex_ring_bytes = video->ring_used;
    if (video->ring_used != 0) {
        GSPGPU_FlushDataCache(video->ring, video->ring_used);
    }
    if (g_callbacks.frame_drawn != NULL) {
        g_callbacks.frame_drawn();
    }
    C3D_FrameEnd(0);
    video->in_frame = 0;
    g_stats.gpu_ms = C3D_GetDrawingTime();
    g_stats.cpu_ms = C3D_GetProcessingTime();
    g_last_stats = g_stats;
}

void C3DREND_MirrorToLowerScreen(void) {
    /* A tile is 8 pixels, and 40 columns are left out on each side. */
    u32* middle;

    if (g_live == NULL || !g_live->in_frame) {
        return;
    }
    middle = (u32*)g_live->target->frameBuf.colorBuf + 40 * C3DREND_FB_W;
    C3D_SyncDisplayTransfer(middle, GX_BUFFER_DIM(C3DREND_FB_W, 320),
        (u32*)gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL), GX_BUFFER_DIM(C3DREND_FB_W, 320),
        GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0)
            | GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB565)
            | GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO));
}

/* ------------------------------------------------------------------------------------------------------ drawing --- */

/* Nonzero when the command buffer has room for one more draw. */
static int HasCommandRoom(void) {
    u32* buffer;
    u32 size, used;

    GPUCMD_GetBuffer(&buffer, &size, &used);
    return used + COMMAND_WORDS_PER_DRAW <= size;
}

void C3DREND_ScreenRect(int x, int y, int w, int h, tC3d_rect* rect) {
    int left = 0, top = 0;
    float sx = .5f, sy = .5f;
    int right, bottom;

    if (g_callbacks.get_viewport != NULL) {
        g_callbacks.get_viewport(&left, &top, &sx, &sy);
    }
    rect->x = left + (int)((float)x * sx + .5f);
    rect->y = top + (int)((float)y * sy + .5f);
    right = left + (int)((float)(x + w) * sx + .5f);
    bottom = top + (int)((float)(y + h) * sy + .5f);
    if (rect->x < 0) {
        rect->x = 0;
    }
    if (rect->y < 0) {
        rect->y = 0;
    }
    if (right > C3DREND_SCREEN_W) {
        right = C3DREND_SCREEN_W;
    }
    if (bottom > C3DREND_SCREEN_H) {
        bottom = C3DREND_SCREEN_H;
    }
    rect->w = right - rect->x;
    rect->h = bottom - rect->y;
}

static void SetChipViewport(const tC3d_rect* r) {
    u32 x, y;

    if (g_current.valid && memcmp(&g_current.viewport, r, sizeof(*r)) == 0) {
        return;
    }
    g_current.viewport = *r;
    x = (u32)(C3DREND_FB_W - (r->y + r->h));
    y = (u32)(C3DREND_FB_H - (r->x + r->w));
    C3D_SetViewport(x, y, (u32)r->h, (u32)r->w);
    C3D_SetScissor(GPU_SCISSOR_NORMAL, x, y, x + (u32)r->h, y + (u32)r->w);
}

void C3DREND_SetViewport(HVIDEO video, const tC3d_rect* rect) {
    video->viewport = *rect;
}

static void SetProgram(int program) {
    if (g_current.valid && g_current.program == program) {
        return;
    }
    g_current.program = program;
    C3D_BindProgram(program == 1 ? &g_model_program : &g_flat_program);
    C3D_SetAttrInfo(program == 1 ? &g_model_attributes : &g_flat_attributes);
}

/* The texture combiners: texture times colour (or one of them), and then the fog. alpha: 0..255. fog: 0xBBGGRR, or -1. */
static void SetCombiners(int textured, int flat, int alpha, int fog) {
    C3D_TexEnv* env = C3D_GetTexEnv(0);

    C3D_TexEnvInit(env);
    if (textured) {
        C3D_TexEnvSrc(env, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(env, C3D_RGB, GPU_MODULATE);
    } else {
        C3D_TexEnvSrc(env, C3D_RGB, GPU_PRIMARY_COLOR, 0, 0);
    }
    if (flat) {
        C3D_TexEnvSrc(env, C3D_Alpha, textured ? GPU_TEXTURE0 : GPU_PRIMARY_COLOR, GPU_PRIMARY_COLOR, 0);
        if (textured) {
            C3D_TexEnvFunc(env, C3D_Alpha, GPU_MODULATE);
        }
    } else {
        C3D_TexEnvColor(env, (u32)alpha << 24 | 0xFFFFFF);
        if (textured) {
            C3D_TexEnvSrc(env, C3D_Alpha, GPU_TEXTURE0, GPU_CONSTANT, 0);
            C3D_TexEnvFunc(env, C3D_Alpha, GPU_MODULATE);
        } else {
            C3D_TexEnvSrc(env, C3D_Alpha, GPU_CONSTANT, 0, 0);
        }
    }
    env = C3D_GetTexEnv(1);
    C3D_TexEnvInit(env);
    if (fog >= 0) {
        /* The shader has put into the colour's alpha what the fog leaves. */
        C3D_TexEnvSrc(env, C3D_RGB, GPU_PREVIOUS, GPU_CONSTANT, GPU_PRIMARY_COLOR);
        C3D_TexEnvOpRgb(env, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_ALPHA);
        C3D_TexEnvFunc(env, C3D_RGB, GPU_INTERPOLATE);
        C3D_TexEnvColor(env, 0xFF000000u | (u32)fog);
    }
}

static void SetTests(int depth, int cull, int blend, int cut_out) {
    static const GPU_TESTFUNC depth_functions[] = { GPU_ALWAYS, GPU_GREATER, GPU_GEQUAL };
    static const GPU_CULLMODE cull_modes[] = { GPU_CULL_NONE, GPU_CULL_BACK_CCW, GPU_CULL_FRONT_CCW };
    int key = 1 + depth + 4 * cull + 16 * blend + 32 * cut_out;

    if (g_current.valid && g_current.tests == key) {
        return;
    }
    g_current.tests = key;
    /* What one can see through leaves the depth as it is, as in the drivers for computers. */
    C3D_DepthTest(depth != eC3d_depth_off, depth_functions[depth],
        blend || depth == eC3d_depth_off ? GPU_WRITE_COLOR : GPU_WRITE_ALL);
    C3D_CullFace(cull_modes[cull]);
    if (blend) {
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_ONE, GPU_ZERO);
        C3D_AlphaTest(true, GPU_GREATER, 0);
    } else {
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
        C3D_AlphaTest(cut_out != 0, GPU_GREATER, 0x7F);
    }
}

static void SetVectors(int id, const C3D_FVec* values, int count) {
    memcpy(C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, id, count), values, (size_t)count * sizeof(*values));
}

static void DrawIn(HVIDEO video, const tC3d_draw* draw, const tC3d_rect* viewport) {
    C3D_BufInfo buffers;
    int bools = draw->flags;
    int i;

    if (!video->in_frame || draw->index_count == 0 || viewport->w <= 0 || viewport->h <= 0) {
        return;
    }
    if (!HasCommandRoom()) {
        g_stats.skipped_draws++;
        return;
    }
    SetChipViewport(viewport);
    SetProgram(1);
    SetTests(draw->depth, draw->cull, draw->blend, draw->cut_out);
    SetCombiners(draw->texture != NULL, 0, draw->alpha, draw->fog ? (int)draw->fog_colour : -1);
    g_current.valid = 1;

    if (draw->texture != NULL) {
        GPU_TEXTURE_FILTER_PARAM filter = draw->linear ? GPU_LINEAR : GPU_NEAREST;

        C3D_TexSetFilter(draw->texture, filter, GPU_LINEAR);
        C3D_TexSetFilterMipmap(draw->texture, GPU_LINEAR);
        C3D_TexBind(0, draw->texture);
    }

    SetVectors(VSH_FVEC_mvp, draw->mvp, 4);
    SetVectors(VSH_FVEC_uv_rows, draw->uv, 2);
    SetVectors(VSH_FVEC_fog_row, &draw->fog_row, 1);
    SetVectors(VSH_FVEC_post_colour, &draw->post, 1);
    if (bools & VSH_FLAG_is_lit) {
        SetVectors(VSH_FVEC_normal_rows, draw->normal, 3);
        SetVectors(VSH_FVEC_base_colour, &draw->base, 1);
        SetVectors(VSH_FVEC_ambient, &draw->ambient, 1);
        if (draw->suns != 0) {
            bools |= VSH_FLAG_has_sun;
            SetVectors(VSH_FVEC_sun_dir, draw->sun_dir, draw->suns);
            SetVectors(VSH_FVEC_sun_colour, draw->sun_colour, draw->suns);
            C3D_IVUnifSet(GPU_VERTEX_SHADER, FIRST_INTEGER + VSH_IVEC_sun_loop, draw->suns - 1, 0, 1, 0);
        }
        if (draw->lamps != 0) {
            bools |= VSH_FLAG_has_lamp;
            SetVectors(VSH_FVEC_view_rows, draw->view, 3);
            SetVectors(VSH_FVEC_lamp_pos, draw->lamp_pos, draw->lamps);
            SetVectors(VSH_FVEC_lamp_colour, draw->lamp_colour, draw->lamps);
            SetVectors(VSH_FVEC_lamp_reach, draw->lamp_reach, draw->lamps);
            C3D_IVUnifSet(GPU_VERTEX_SHADER, FIRST_INTEGER + VSH_IVEC_lamp_loop, draw->lamps - 1, 0, 1, 0);
        }
    }
    if (bools & VSH_FLAG_has_environment) {
        SetVectors(VSH_FVEC_eye, &draw->eye, 1);
        SetVectors(VSH_FVEC_env_rows, draw->env, 3);
    }
    for (i = 0; i < MODEL_BOOLS; i++) {
        C3D_BoolUnifSet(GPU_VERTEX_SHADER, FIRST_BOOL + i, (bools >> i) & 1);
    }

    BufInfo_Init(&buffers);
    BufInfo_Add(&buffers, draw->vertices, sizeof(tPica_vertex), 4, 0x3210);
    C3D_SetBufInfo(&buffers);
    C3D_DrawElements(GPU_TRIANGLES, draw->index_count, C3D_UNSIGNED_SHORT, draw->indices);

    if (draw->depth != eC3d_depth_off) {
        video->depth_used = 1;
    }
    g_stats.draws++;
    g_stats.triangles += (unsigned)draw->index_count / 3;
}

void C3DREND_Draw(HVIDEO video, const tC3d_draw* draw) {
    DrawIn(video, draw, &video->viewport);
}

int C3DREND_Enqueue(HVIDEO video, tC3d_queue* queue, const tC3d_draw* draw, float z) {
    tC3d_waiting_draw* item;

    if (!Grow((void**)&queue->items, &queue->size, queue->count, sizeof(*queue->items))) {
        return 0;
    }
    item = &queue->items[queue->count];
    item->draw = *draw;
    item->viewport = video->viewport;
    item->z = z;
    item->order = queue->count++;
    return 1;
}

static const tC3d_waiting_draw* g_sorting;

/* The farthest first, and what is equally far as it came. */
static int CompareWaiting(const void* a, const void* b) {
    unsigned ia = *(const unsigned*)a, ib = *(const unsigned*)b;
    float za = g_sorting[ia].z, zb = g_sorting[ib].z;

    if (za != zb) {
        return za < zb ? -1 : 1;
    }
    return ia < ib ? -1 : 1;
}

void C3DREND_DrawQueue(HVIDEO video, tC3d_queue* queue, int sorted) {
    unsigned* order = NULL;
    unsigned i;

    if (queue->count == 0) {
        return;
    }
    if (sorted) {
        order = realloc(queue->sorted, queue->count * sizeof(*order));
        if (order != NULL) {
            queue->sorted = order;
            for (i = 0; i < queue->count; i++) {
                order[i] = i;
            }
            g_sorting = queue->items;
            qsort(order, queue->count, sizeof(*order), CompareWaiting);
        }
    }
    for (i = 0; i < queue->count; i++) {
        const tC3d_waiting_draw* item = &queue->items[order != NULL ? order[i] : i];

        DrawIn(video, &item->draw, &item->viewport);
    }
    queue->count = 0;
}

/* Draws a rectangle of the screen. u1 and v1: what of the texture belongs to its right and lower edge; the left upper one has
 * (u0, v0). v counts from the top. rgba: its colour. */
static void DrawFlat(HVIDEO video, const tC3d_rect* r, C3D_Tex* texture, float u0, float v0, float u1, float v1, const br_uint_8 rgba[4]) {
    static const tC3d_rect whole = { 0, 0, C3DREND_SCREEN_W, C3DREND_SCREEN_H };
    tFlat_vertex* corner = C3DREND_RingAllocate(video, 4 * sizeof(*corner));
    C3D_BufInfo buffers;
    int i;

    if (corner == NULL || !HasCommandRoom()) {
        g_stats.skipped_draws++;
        return;
    }
    for (i = 0; i < 4; i++) {
        /* a strip: left top, left bottom, right top, right bottom */
        float x = (float)(r->x + (i >= 2 ? r->w : 0)) * (2.f / C3DREND_SCREEN_W) - 1.f;
        float y = 1.f - (float)(r->y + (i & 1 ? r->h : 0)) * (2.f / C3DREND_SCREEN_H);

        corner[i].p[0] = y;
        corner[i].p[1] = -x;
        corner[i].p[2] = 0.f; /* the far end */
        corner[i].uv[0] = i >= 2 ? u1 : u0;
        corner[i].uv[1] = 1.f - (i & 1 ? v1 : v0);
        memcpy(corner[i].c, rgba, 4);
    }
    SetChipViewport(&whole);
    SetProgram(2);
    SetCombiners(texture != NULL, 1, 255, -1);
    if (texture != NULL) {
        C3D_TexSetFilter(texture, GPU_NEAREST, GPU_NEAREST);
        C3D_TexSetWrap(texture, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
        C3D_TexBind(0, texture);
    }
    BufInfo_Init(&buffers);
    BufInfo_Add(&buffers, corner, sizeof(*corner), 3, 0x210);
    C3D_SetBufInfo(&buffers);
    C3D_DrawArrays(GPU_TRIANGLE_STRIP, 0, 4);
    g_current.valid = 1;
}

void C3DREND_ClearDepth(HVIDEO video) {
    static const tC3d_rect whole = { 0, 0, C3DREND_SCREEN_W, C3DREND_SCREEN_H };
    static const br_uint_8 black[4] = { 0, 0, 0, 255 };

    if (!video->in_frame || !video->depth_used) {
        return;
    }
    /* The chip cannot clear between draws: a rectangle at the far end does it. */
    SetTests(eC3d_depth_off, eC3d_cull_none, 0, 0);
    C3D_DepthTest(true, GPU_ALWAYS, GPU_WRITE_DEPTH);
    g_current.tests = 0;
    DrawFlat(video, &whole, NULL, 0.f, 0.f, 0.f, 0.f, black);
    video->depth_used = 0;
}

/* Halves a rectangle of the 2D picture into a texture. Returns how many tiles are not clear. */
static int FillPictureTexture(HVIDEO video, C3D_Tex* texture, tPica_overlay* state, int x, int y, int w, int h) {
    int filled = C2PicaShrinkKeyed(video->pixels, video->pm_row_bytes / 2, video->pm_width, video->pm_height, x, y, w, h,
        texture->data, texture->width, state);
    int first = y < 0 ? 0 : y / 16 * 8;
    int end = (y + h + 15) / 16 * 8;

    if (end > C3DREND_SCREEN_H) {
        end = C3DREND_SCREEN_H;
    }
    if (end > first) {
        GSPGPU_FlushDataCache((u32*)texture->data + first * texture->width, (u32)((end - first) * texture->width * 4));
    }
    return filled;
}

void C3DREND_DrawBackground(HVIDEO video, int x, int y, int w, int h) {
    static const br_uint_8 white[4] = { 255, 255, 255, 255 };
    br_uint_8 colour[4];
    br_uint_16 pixel;
    tC3d_rect r;

    if (video->pixels == NULL || !video->in_frame || video->pm_type != BR_PMT_RGB_565) {
        return;
    }
    if (x < 0) {
        w += x;
        x = 0;
    }
    if (y < 0) {
        h += y;
        y = 0;
    }
    if (w > video->pm_width - x) {
        w = video->pm_width - x;
    }
    if (h > video->pm_height - y) {
        h = video->pm_height - y;
    }
    if (w <= 0 || h <= 0) {
        return;
    }
    C3DREND_ScreenRect(x, y, w, h, &r);
    SetTests(eC3d_depth_off, eC3d_cull_none, 1, 0);
    if (C2PicaIsSolid(video->pixels, video->pm_row_bytes / 2, x, y, w, h, &pixel)) {
        /* The sky or the fog of a race. */
        if (pixel != C2_PICA_KEY) {
            colour[0] = (br_uint_8)((pixel >> 11) * 255 / 31);
            colour[1] = (br_uint_8)((pixel >> 5 & 0x3F) * 255 / 63);
            colour[2] = (br_uint_8)((pixel & 0x1F) * 255 / 31);
            colour[3] = 255;
            DrawFlat(video, &r, NULL, 0.f, 0.f, 0.f, 0.f, colour);
        }
        return;
    }
    if (video->backgrounds_used < C3DREND_BACKGROUNDS) {
        int i = video->backgrounds_used++;
        C3D_Tex* texture = &video->background[i];

        if (texture->data == NULL) {
            if (!C3D_TexInit(texture, C3DREND_OVERLAY_TEXTURE_W, C3DREND_OVERLAY_TEXTURE_H, GPU_RGBA8)) {
                memset(texture, 0, sizeof(*texture));
                return;
            }
            memset(&video->background_state[i], 1, sizeof(video->background_state[i]));
        }
        if (FillPictureTexture(video, texture, &video->background_state[i], x, y, w, h) != 0) {
            DrawFlat(video, &r, texture, (float)x * .5f / C3DREND_OVERLAY_TEXTURE_W, (float)y * .5f / C3DREND_OVERLAY_TEXTURE_H,
                (float)(x + w) * .5f / C3DREND_OVERLAY_TEXTURE_W, (float)(y + h) * .5f / C3DREND_OVERLAY_TEXTURE_H, white);
        }
    }
}

void C3DREND_DrawOverlay(HVIDEO video) {
    static const br_uint_8 white[4] = { 255, 255, 255, 255 };
    tC3d_rect r;

    if (video->pixels == NULL || !video->in_frame || video->pm_type != BR_PMT_RGB_565
        || FillPictureTexture(video, &video->overlay, &video->overlay_state, 0, 0, video->pm_width, video->pm_height) == 0) {
        return;
    }
    C3DREND_ScreenRect(0, 0, video->pm_width, video->pm_height, &r);
    SetTests(eC3d_depth_off, eC3d_cull_none, 1, 0);
    DrawFlat(video, &r, &video->overlay, 0.f, 0.f, (float)video->pm_width * .5f / C3DREND_OVERLAY_TEXTURE_W,
        (float)video->pm_height * .5f / C3DREND_OVERLAY_TEXTURE_H, white);
}
