#ifndef C2_MODS_GPU_FIRE_SHADOWS_H
#define C2_MODS_GPU_FIRE_SHADOWS_H

/*
 * Shadows of the fire that lights the most around the camera, in the SDL3 GPU renderer: depth maps for the six directions
 * around it (fire_shadow_math.h), in the bottom half of the map of the sun shadows, and only with those on. fireVisibility in
 * lights.frag.glsl looks into them.
 */

#include "gpu_effects.h"

/* The view ahead starts: chooses the fire among the scene's lights. Returns nonzero when one casts shadows. */
int C2_HOOK_FASTCALL GpuFireShadows_SceneBegins(const shader_data_scene* pScene);

/* 1 + the index of that light in the scene, 0 for none: fire_shadow in gpu_model_data.h. */
int C2_HOOK_FASTCALL GpuFireShadows_Light(void);

/* The view-space bounding sphere of a group of faces: x, y, z, radius. The radius is below 0 when no fire needs it. */
void C2_HOOK_FASTCALL GpuFireShadows_Bound(const struct v11group* pGroup, const br_matrix4* pModel_view, float pBound[4]);

/* Draws the six maps in the current pass, below the pSize texels high parts of the sun. */
void C2_HOOK_FASTCALL GpuFireShadows_DrawMap(HVIDEO hVideo, SDL_GPUGraphicsPipeline* pPipeline, int pSize);

#endif
