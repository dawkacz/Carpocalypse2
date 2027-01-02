#ifndef C3DREND_VIDEO_H
#define C3DREND_VIDEO_H

/* What the driver keeps about the graphics chip, and how it draws with it. */

#include <3ds.h>
#include <citro3d.h>

#include "model_vsh.h" /* made from model.v.pica: the numbers of its inputs */
#include "pica_geometry.h"
#include "pica_pixels.h"
#include "shader_data.h"

/* Both of the screens are 240 wide in memory: they lie on their side. */
#define C3DREND_FB_W C3DREND_SCREEN_H
#define C3DREND_FB_H C3DREND_SCREEN_W

/* Lights that one draw can have: BRender's directional ones, and those with a place (lamps). */
#define C3DREND_MAX_SUNS 4
#define C3DREND_MAX_LAMPS 4
/* Lamps that a scene can have. Each draw takes those that reach it best. */
#define C3DREND_MAX_SCENE_LAMPS 48

/* Pictures under the 3D of a scene. A frame of the game has one or two. */
#define C3DREND_BACKGROUNDS 4

/* The texture for the 2D: 320x240 texels of it are used. */
#define C3DREND_OVERLAY_TEXTURE_W 512
#define C3DREND_OVERLAY_TEXTURE_H 256

enum { eC3d_depth_off, eC3d_depth_less, eC3d_depth_less_equal };
enum { eC3d_cull_none, eC3d_cull_back, eC3d_cull_front };

/* How to draw some triangles: everything the shader and the chip have to know. */
typedef struct tC3d_draw {
    const tPica_vertex* vertices;
    const br_uint_16* indices;
    int index_count;

    C3D_Tex* texture;           /* NULL: none */
    br_uint_8 linear;           /* smooth the texture */
    br_uint_8 blend;
    br_uint_8 cut_out;          /* leave out clear texels */
    br_uint_8 depth;            /* eC3d_depth_... */
    br_uint_8 cull;             /* eC3d_cull_... */
    br_uint_8 fog;
    br_uint_8 flags;            /* the shader's bools */
    br_uint_8 suns, lamps;
    br_uint_8 alpha;            /* 0..255 */
    u32 fog_colour;             /* for a texture combiner */

    C3D_FVec mvp[4];
    C3D_FVec normal[3];
    C3D_FVec view[3];
    C3D_FVec uv[2];
    C3D_FVec fog_row;
    C3D_FVec base, post, ambient;
    C3D_FVec sun_dir[C3DREND_MAX_SUNS], sun_colour[C3DREND_MAX_SUNS];
    C3D_FVec lamp_pos[C3DREND_MAX_LAMPS], lamp_colour[C3DREND_MAX_LAMPS], lamp_reach[C3DREND_MAX_LAMPS];
    C3D_FVec eye;
    C3D_FVec env[3];
} tC3d_draw;

/* A place on the upper screen in its own pixels, from the top left. */
typedef struct tC3d_rect {
    int x, y, w, h;
} tC3d_rect;

/* A draw that has to wait for others. */
typedef struct tC3d_waiting_draw {
    tC3d_draw draw;
    tC3d_rect viewport;
    float z;                    /* of its middle, in view space: more is nearer */
    unsigned order;
} tC3d_waiting_draw;

typedef struct tC3d_queue {
    tC3d_waiting_draw* items;
    unsigned* sorted;
    unsigned count, size;
} tC3d_queue;

/* A light with a place, in view space. */
typedef struct tC3d_lamp {
    float position[3];
    float colour[3];            /* times its intensity */
    float fade_from, fade_slope, reach;
} tC3d_lamp;

/* The lights of the scene, sorted by kind once when it starts. */
typedef struct tC3d_scene_lights {
    float ambient[3];
    int has_ambient;
    int suns, lamps;
    float sun_dir[C3DREND_MAX_SUNS][3];
    float sun_colour[C3DREND_MAX_SUNS][3];
    tC3d_lamp lamp[C3DREND_MAX_SCENE_LAMPS];
} tC3d_scene_lights;

typedef struct _VIDEO {
    int open;
    C3D_RenderTarget* target;

    int in_frame;               /* citro3d takes commands */
    unsigned frame;             /* counts frames, so that vertices of an old one are noticed */
    int depth_used;             /* something was drawn since the depth buffer was cleared */

    /* Vertices and indices that live for one frame. */
    u8* ring;
    u32 ring_size, ring_used;

    tC3d_queue transparent;     /* of this scene, drawn at its end from back to front */
    tC3d_queue above_2d;        /* of this frame, drawn after the 2D */
    int draw_above_2d;

    tC3d_scene_lights lights;
    tC3d_rect viewport;

    /* The 2D picture of the game, in memory. All pixelmaps for drawing share it. */
    void* pixels;
    br_uint_8 pm_type;
    br_uint_16 pm_width, pm_height;
    br_uint_16 pm_row_bytes;
    int cleared;                /* the picture was made clear for this frame */

    C3D_Tex overlay;
    tPica_overlay overlay_state;
    C3D_Tex background[C3DREND_BACKGROUNDS];
    tPica_overlay background_state[C3DREND_BACKGROUNDS];
    int backgrounds_used;

    /* What is 2D over the 3D and what is under it: see scene.c. */
    int overlay_dirty;          /* the 2D has something to show */
    int scene_started;          /* a scene of this frame has started */
    int scene_depth;            /* scenes that have not ended */
    int overlay_primary;        /* the frame is a 2D picture first (map, pause), and scenes only dim it */
    int purge_pending;          /* the first model of the scene says whether the 2D below it goes */
    br_rectangle main_rect;     /* what is cleared then, in pixels of the game */
    br_device_pixelmap* primary_target;
    br_rectangle picture_in_picture; /* a textured part of the race screen, cleared from the 2D at the end; w = 0: none */
} VIDEO, *HVIDEO;

/* Starts the chip. Returns 0 when there is no memory for it. */
int C3DREND_VideoOpen(HVIDEO video);
void C3DREND_VideoClose(HVIDEO video);
/* The open video, or NULL. */
HVIDEO C3DREND_LiveVideo(void);
const tC3DREND_callbacks* C3DREND_Callbacks(void);

/* Starts a frame, if there is none: waits until the chip is done with the last one. */
void C3DREND_BeginFrame(HVIDEO video);
/* Ends it and shows it. */
void C3DREND_EndFrame(HVIDEO video);

/* Memory for vertices or indices of this frame. NULL when none is left, or outside of a frame. */
void* C3DREND_RingAllocate(HVIDEO video, u32 bytes);
/* Memory that the chip reads, for longer. NULL when none is left. */
void* C3DREND_LinearAllocate(u32 bytes);
/* Frees such memory, or a texture, once the chip does not need it for a frame that it still draws. */
void C3DREND_FreeLater(HVIDEO video, void* linear);
void C3DREND_FreeTextureLater(HVIDEO video, C3D_Tex* texture);
/* Frees all of that at once, when memory is short between two frames: on the way from a race to the menus the game draws no
 * frame for long, but replaces hundreds of textures. Returns nonzero when there is more memory than before. */
int C3DREND_ReclaimMemory(HVIDEO video);

/* Where the models of a scene go. */
void C3DREND_SetViewport(HVIDEO video, const tC3d_rect* rect);
/* Draws right away. */
void C3DREND_Draw(HVIDEO video, const tC3d_draw* draw);
/* Keeps a draw for later. Returns 0 when it cannot, and the caller draws it. */
int C3DREND_Enqueue(HVIDEO video, tC3d_queue* queue, const tC3d_draw* draw, float z);
/* Draws what waits, sorted from back to front or in the order it came, and empties the queue. */
void C3DREND_DrawQueue(HVIDEO video, tC3d_queue* queue, int sorted);

/* Makes everything drawn so far lie behind what comes next. */
void C3DREND_ClearDepth(HVIDEO video);

/* Draws a part of the 2D picture (pixels of the game) now, below what follows. Its clear pixels stay black. */
void C3DREND_DrawBackground(HVIDEO video, int x, int y, int w, int h);
/* Draws the 2D picture over everything. */
void C3DREND_DrawOverlay(HVIDEO video);

/* The rectangle on the screen that a rectangle of the game's 640x480 has now (tC3DREND_callbacks.get_viewport). */
void C3DREND_ScreenRect(int x, int y, int w, int h, tC3d_rect* rect);

/* scene.c: what happens when BRender starts and ends a scene, and what a drawn model means for the 2D. */
void C3DREND_SceneBegin(struct br_renderer* renderer, br_device_pixelmap* colour_target);
void C3DREND_SceneEnd(struct br_renderer* renderer);
/* bounds: of the model on the game's screen, in its pixels. dims: it is one of the game's black, see-through rectangles.
 * picture: it shows a texture without looking at depths. */
void C3DREND_ModelDrawn(HVIDEO video, const br_rectangle* bounds, int dims, int picture);

#endif
