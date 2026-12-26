#ifndef C2_GPU_OPTIONS_H
#define C2_GPU_OPTIONS_H

/* What can be asked of the SDL3 GPU renderer beyond the original look. sdl3_hwrend.c (src/port/sdl3) keeps one of these and
 * offers it to the mods at the points GpuRendererOpens and GpuFrameShown (src/overrides.h). All zero is the original look,
 * which is what the classic build gets.
 *
 * The renderer itself does the first group. The rest is done by the mods' own part of the renderer (src/mods/gpu_effects.c),
 * which reads it from here too. */
typedef struct tGpu_options {
    /* Set at GpuRendererOpens. */
    int anisotropy; /* textures seen at a low angle stay sharp: 2..16; 0: plain bilinear filtering */
    int samples;    /* multisampling smooths the edges of polygons: 2, 4 or 8, less when the graphics card cannot; 0: off */
    int mipmaps;    /* nonzero: smaller versions of textures for the distance, made so that the transparent colour does not
                     * bleed; 0: one size */

    int ambient_occlusion;  /* nonzero: creases and corners are darker (mods/ambient_occlusion) */
    int grading;            /* nonzero: less ambient light, more sun, more contrast (mods/grading) */
    int eye_adaptation;     /* nonzero: the race view brightens under a roof, over a second or so (mods/eye_adaptation) */
    float draw_distance;    /* the game's far plane is this many times the original's, for the size of the shadows; below 1
                             * counts as 1 (mods/draw_distance) */
    int sun_shadow_map;     /* the sun casts the shadow of everything on everything, from a map this many texels wide
                             * (512..8192, a power of two); 0: no such shadows (mods/sun_shadows) */
    float sun_shadow_range; /* half the width of the sharp part of those shadows, around the camera, in view units; 0: from
                             * the far plane */

    /* Set at GpuFrameShown, for the next frame. */
    float eye_cover; /* how much of the sky above the camera is roofed over: 0 (open) .. 1 (tunnel) */
} tGpu_options;

#endif
