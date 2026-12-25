#ifndef C2_MODS_GPU_EFFECTS_H
#define C2_MODS_GPU_EFFECTS_H

/*
 * The mods' part of the SDL3 GPU renderer (src/port/render/sdl3gpurend): shadows of the sun and of fires, ambient occlusion,
 * eye adaptation and grading. gpu_effects.c runs them in a fixed order at the points in src/overrides.h; each effect's own
 * part is next to its mod (gpu_*.c and *.glsl).
 *
 * Shadows and ambient occlusion need to know the whole scene before its first pixel is shaded. So the draws of the view ahead
 * are kept until its end. They are drawn into depth maps first, and then into the frame, in the game's order.
 *
 * These files are compiled into the renderer, not with the other mods: they use its private headers, and nothing of the game.
 */

#include "drv.h"

#include "gpu_model_data.h"
#include "gpu_options.h"

/* A draw of the view ahead that waits for the end of the scene. */
typedef struct tGpu_draw {
    sdl3_draw draw;
    shader_data_model model;
    int caster;     /* solid, so it goes into the depth maps */
    float bound[4]; /* view-space bounding sphere (x, y, z, radius); a radius below 0: not known */
} tGpu_draw;

/* Says no to a draw that would not show in the part `part` of a depth map, judged by its bounding sphere. */
typedef int tGpu_draw_filter(const float bound[4], int part);

/* What the depth pipelines of the effects have in common: the brender shaders and vertices, no culling (the track has one-sided
 * walls that face away), one sample, a D16 depth buffer that is tested and written. The caller sets the rest. */
void C2_HOOK_FASTCALL GpuEffects_DepthPipeline(HVIDEO hVideo, SDL_GPUGraphicsPipelineCreateInfo* pInfo);

/* A depth target that is cleared first. store: whether a shader looks at it later. */
void C2_HOOK_FASTCALL GpuEffects_ClearedDepth(SDL_GPUDepthStencilTargetInfo* pTarget, SDL_GPUTexture* pTexture, int pStore);

/* Draws the solid draws of the scene into the depth map of the current pass, those that are cut out by their texture too
 * (fences, trees), but not see-through ones. pMode: SHADOW_MODE_*. pMatrix: view space -> clip of the map, or NULL for the
 * matrix that the draws already have. pFilter: NULL draws all. */
void C2_HOOK_FASTCALL GpuEffects_DrawDepth(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pPipeline, uint32_t pMode, const br_matrix4* pMatrix, tGpu_draw_filter* pFilter, int pPart);

/* How far a camera sees, in view units, from its perspective projection. 0 when it is none. */
float C2_HOOK_FASTCALL GpuEffects_FarPlane(const br_matrix4* pProjection);

#endif
