#ifndef C2_GPU_OPTIONS_H
#define C2_GPU_OPTIONS_H

/* What mods can ask of the SDL3 GPU renderer. sdl3_hwrend.c keeps one of these, offers it to the mods at the points
 * GpuRendererOpens and GpuFrameShown (src/overrides.h), and passes it on to the renderer. All zero is the original
 * look, which is what the classic build gets. */
typedef struct tGpu_options {
    /* Set at GpuRendererOpens. */
    int eye_adaptation; /* nonzero: the race view brightens under a roof, over a second or so */
    float draw_distance; /* the game's far plane is this many times the original's, for the size of the shadows; below 1
                          * counts as 1 */

    /* Set at GpuFrameShown, for the next frame. */
    float eye_cover; /* how much of the sky above the camera is roofed over: 0 (open) .. 1 (tunnel) */
} tGpu_options;

#endif
