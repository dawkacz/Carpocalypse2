#ifndef C2_MODS_AMBIENT_OCCLUSION_H
#define C2_MODS_AMBIENT_OCCLUSION_H

#include "c2_hooks.h"

/*
 * Ambient occlusion (C2_SSAO): creases, corners and the ground under cars are darker in the race view, where less light gets
 * to. The GPU renderer draws it (gpu_ambient_occlusion.h). MOD.md describes how it looks and why.
 */

struct tGpu_options;

/* Runs when the GPU renderer opens, the only one that can do this: reads the switch and asks for it. */
void C2_HOOK_FASTCALL AmbientOcclusion_RendererOpens(struct tGpu_options* pOptions);

#endif
