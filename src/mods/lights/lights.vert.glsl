/* Fire and car lights, their part of the vertex shader (spliced in by gpu_effects.vert.glsl). */

/* The game's own lights are all directional. Point and spot lights are ours, and their colour tops out at 255: this lifts
 * them. */
#define POINT_LIGHT_GAIN 1.5
/* These lights are added per pixel (fireLit in lights.frag.glsl), so not here as well. */
#define LIT_PER_PIXEL (fire_glow != 0u)
