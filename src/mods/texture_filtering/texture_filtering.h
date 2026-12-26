#ifndef C2_MODS_TEXTURE_FILTERING_H
#define C2_MODS_TEXTURE_FILTERING_H

#include "c2_hooks.h"

/*
 * Texture filtering: smaller versions of textures for the distance (C2_MIPMAPS), textures that stay sharp at a low angle
 * (C2_ANISOTROPY), and smooth edges of polygons (C2_MSAA). The renderers of the port do the work; this says how much of it.
 * MOD.md describes how it looks and why.
 */
#define C2_ANISOTROPY_DEFAULT 8
#define C2_MSAA_DEFAULT 4

struct tGpu_options;

/* What C2_ANISOTROPY stands for. NULL or empty is C2_ANISOTROPY_DEFAULT. 0, 1 or anything that is not a plain number is 0,
 * the original's look. Otherwise the level, 16 at most, which is the largest that graphics cards accept. */
int C2_HOOK_FASTCALL ParseAnisotropy(const char* pText);

/* What C2_MSAA stands for. NULL or empty is C2_MSAA_DEFAULT. 0, 1 or anything that is not a plain number is 0, the original's
 * look. Otherwise the largest of 2, 4 and 8 that is not above it. The renderer takes less when the graphics card cannot. */
int C2_HOOK_FASTCALL ParseMultisampling(const char* pText);

/* Runs when the GPU renderer opens: reads the three switches and asks for what they say. */
void C2_HOOK_FASTCALL TextureFiltering_RendererOpens(struct tGpu_options* pOptions);

/* Runs when the OpenGL renderer opens, which can do only the second of the three: *pLevel is its anisotropy. */
void C2_HOOK_FASTCALL TextureFiltering_GlRendererOpens(int* pLevel);

#endif
