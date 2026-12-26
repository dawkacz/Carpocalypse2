#ifndef C2_MODS_GRADING_H
#define C2_MODS_GRADING_H

#include "c2_hooks.h"

/*
 * Grading (C2_GRADING): in the race view, faces that look away from the sun are darker, sunlit ones brighter, and there is a
 * little more contrast. The shaders of the GPU renderer do it (grading.vert.glsl, grading.frag.glsl). MOD.md describes how it
 * looks and why.
 */

struct tGpu_options;

/* Runs when the GPU renderer opens, the only one that can do this: reads the switch and asks for it. */
void C2_HOOK_FASTCALL Grading_RendererOpens(struct tGpu_options* pOptions);

#endif
