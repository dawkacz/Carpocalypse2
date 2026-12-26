#ifndef C2_MODS_GPU_SUN_SHADOWS_H
#define C2_MODS_GPU_SUN_SHADOWS_H

/*
 * Sun shadows in the SDL3 GPU renderer: a depth map of the scene as seen from the sun, that the scene's shaders look into
 * (sun_shadows.frag.glsl). It has two square parts side by side in its top half: a sharp one near the camera on the left, and
 * a coarse one that reaches past the far plane on the right (shadow_math.h). The bottom half belongs to the shadows of fires
 * (mods/lights/gpu_fire_shadows.h).
 */

#include "gpu_effects.h"

/* Makes the sampler, a 1x1 map to have something bound, and, when asked for (tGpu_options.sun_shadow_map), the map. Returns 0
 * when the first two fail. Without the map there are no shadows. */
int C2_HOOK_FASTCALL GpuSunShadows_Open(HVIDEO hVideo);
void C2_HOOK_FASTCALL GpuSunShadows_Close(HVIDEO hVideo);

/* The width of one of the two parts of the map in texels, 0 without a map. The map is twice as wide, and twice as high. */
int C2_HOOK_FASTCALL GpuSunShadows_MapSize(void);

/* The pipeline that draws depth into the map. */
SDL_GPUGraphicsPipeline* C2_HOOK_FASTCALL GpuSunShadows_MapPipeline(void);

/* Binds the map (pMap nonzero) or the 1x1 one for the shaders of the current pass. */
void C2_HOOK_FASTCALL GpuSunShadows_Bind(HVIDEO hVideo, int pMap);

/* The view ahead starts: finds the sun among the scene's lights. Returns nonzero when it casts shadows. pView_to_world: tells
 * which way is up, or NULL. */
int C2_HOOK_FASTCALL GpuSunShadows_SceneBegins(const shader_data_scene* pScene, const br_matrix34* pView_to_world);

/* Lets a surface of the view ahead receive shadows, while the scene has a sun. */
void C2_HOOK_FASTCALL GpuSunShadows_ModelData(shader_data_mods* pMods);

/* Once the scene's draws are known: aims the map. pFar: how far the camera sees. Returns 0 when there are no shadows. */
int C2_HOOK_FASTCALL GpuSunShadows_Aim(const tGpu_draw* pDraws, int pCount, float pFar);

/* Then tells a draw where the map looks, or that there are no shadows. */
void C2_HOOK_FASTCALL GpuSunShadows_Aimed(shader_data_mods* pMods);

/* Starts a pass that draws into the cleared map. Returns 0 when it fails. */
int C2_HOOK_FASTCALL GpuSunShadows_BeginMap(HVIDEO hVideo);

/* Draws both parts. */
void C2_HOOK_FASTCALL GpuSunShadows_DrawMap(HVIDEO hVideo);

/* Whether a model that the camera does not see can still cast a shadow into view (an overpass above the camera, a building
 * behind it). pBounds is in the space of the model. */
int C2_HOOK_FASTCALL GpuSunShadows_CastsIntoView(const state_matrix* pMatrices, const br_bounds3_f* pBounds);

#endif
