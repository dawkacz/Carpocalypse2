#ifndef BRC3DREND_H
#define BRC3DREND_H

/* BRender's driver for the graphics chip of the Nintendo 3DS, on top of citro3d.
 *
 * It fills the upper screen (400x240). The game draws into a 640x480 screen: its 3D goes to the chip, and its 2D into memory,
 * from where it is laid over the 3D at half its size. Use it like the drivers for computers:
 *     C3DREND_SetCallbacks(&callbacks);
 *     BrDevAddStatic(NULL, BrDrv1C3DBegin, NULL);
 *     BrDevBeginVar(&screen, "c3drend", BRT_WIDTH_I32, 640, BRT_HEIGHT_I32, 480, ...); */

#include <brender/brender.h>
#include "c2_hooks.h"

/* The size of the upper screen as the player holds the console. */
#define C3DREND_SCREEN_W 400
#define C3DREND_SCREEN_H 240

typedef struct tC3DREND_callbacks {
    /* Where on the upper screen the 640x480 of the game go now, and how large one of its pixels gets. The 2D and the parts
     * of the race screen keep their shape; the view of the race can fill all 400 columns. */
    void (*get_viewport)(int* x, int* y, float* scale_x, float* scale_y);
    /* The upper screen is drawn, but not shown yet. The place for C3DREND_MirrorToLowerScreen. */
    void (*frame_drawn)(void);
    /* The frame is on its way to the screen. */
    void (*frame_shown)(void);
} tC3DREND_callbacks;

/* Call it before the device begins. Members may be NULL. */
void C3DREND_SetCallbacks(const tC3DREND_callbacks* callbacks);

/* The start of the driver, for BrDevAddStatic. */
struct br_device* C2_HOOK_CDECL BrDrv1C3DBegin(const char* arguments);

/* Nonzero: models drawn from now on lie on top of the 2D (the mouse cursor of the replay). */
void C3DREND_SetDrawAbove2D(int on);

/* Shows the middle 320 columns of the upper screen on the lower one, which has that many. Only in frame_drawn. The lower
 * screen has to have the format GSP_RGB565_OES. */
void C3DREND_MirrorToLowerScreen(void);

/* Counts of the last frame, for the log. */
typedef struct tC3DREND_stats {
    unsigned draws;
    unsigned skipped_draws;     /* no room left for commands or vertices */
    unsigned triangles;
    unsigned command_bytes;
    unsigned vertex_ring_bytes;
    float gpu_ms;
    float cpu_ms;
} tC3DREND_stats;
const tC3DREND_stats* C3DREND_Stats(void);

#endif
