#ifndef C2_MODS_GPU_AMBIENT_OCCLUSION_H
#define C2_MODS_GPU_AMBIENT_OCCLUSION_H

/*
 * Ambient occlusion in the SDL3 GPU renderer: before the solid draws of the view ahead go into the frame, they are drawn into
 * a texture with their distance from the camera, at half the size of the picture. ambient_occlusion.frag.glsl then looks how
 * much of it is in front of the space around each fragment.
 */

#include "gpu_effects.h"

/* Makes the sampler, a 1x1 texture to have something bound, and, when asked for (tGpu_options.ambient_occlusion), the
 * pipeline. Returns 0 when the first two fail. Without the pipeline there is no ambient occlusion. */
int C2_HOOK_FASTCALL GpuAmbientOcclusion_Open(HVIDEO hVideo);
void C2_HOOK_FASTCALL GpuAmbientOcclusion_Close(HVIDEO hVideo);

/* The texture, which depends on the size of the picture. When it fails there is no ambient occlusion. */
void C2_HOOK_FASTCALL GpuAmbientOcclusion_OpenTargets(HVIDEO hVideo);
void C2_HOOK_FASTCALL GpuAmbientOcclusion_CloseTargets(HVIDEO hVideo);
int C2_HOOK_FASTCALL GpuAmbientOcclusion_HasTargets(void);

/* Nonzero when all of it is there. */
int C2_HOOK_FASTCALL GpuAmbientOcclusion_IsOn(void);

/* Binds the texture (pTexture nonzero) or the 1x1 one for the shaders of the current pass. */
void C2_HOOK_FASTCALL GpuAmbientOcclusion_Bind(HVIDEO hVideo, int pTexture);

/* Once the scene's viewport is known: where it is in the texture. Returns 0 when ambient occlusion is off. */
int C2_HOOK_FASTCALL GpuAmbientOcclusion_Aim(HVIDEO hVideo);

/* Then lets a draw receive it. */
void C2_HOOK_FASTCALL GpuAmbientOcclusion_ModelData(shader_data_mods* pMods);

/* Fills the texture, in a pass of its own. */
void C2_HOOK_FASTCALL GpuAmbientOcclusion_DrawDepth(HVIDEO hVideo);

#endif
