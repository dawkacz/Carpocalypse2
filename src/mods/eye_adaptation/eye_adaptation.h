#ifndef C2_MODS_EYE_ADAPTATION_H
#define C2_MODS_EYE_ADAPTATION_H

#include "carpocalypse2_types.h"

#include "c2_hooks.h"

#include "brender/brender.h"

/*
 * Eye adaptation (C2_EYE_ADAPT), which the original does not have: under a roof the view brightens, as if the eye
 * opened up in a tunnel. This part finds the roof: once per race frame it casts C2_EYE_ROOF_RAYS rays up from the
 * camera through the track, C2_EYE_ROOF_REACH world units long. The GPU renderer does the brightening, over a second
 * or so. MOD.md describes how it looks and why.
 */
#define C2_EYE_ROOF_RAYS 5
#define C2_EYE_ROOF_REACH 2.5f

struct tGpu_options;

/* Nonzero: UpdateEyeCover looks for a roof. 0 keeps the original look. */
extern int gEye_adaptation_on;

/* The fraction of the rays that hit a roof in this frame: 0 (open sky) .. 1 (tunnel). */
extern float gEye_cover;

/* Runs when the GPU renderer opens, the only one that can brighten the view: reads the switch and asks for it. */
void C2_HOOK_FASTCALL EyeAdaptation_RendererOpens(struct tGpu_options* pOptions);

/* Runs after each frame that the GPU renderer shows: hands over gEye_cover, for the next frame. */
void C2_HOOK_FASTCALL EyeAdaptation_FrameShown(struct tGpu_options* pOptions);

/* Fraction of pCount FindFace results (pT, fractions of the ray) that hit within the ray: 0..1. */
float C2_HOOK_FASTCALL EyeCoverFraction(const br_scalar* pT, int pCount);

/* Once per race frame, after MungeExplosions: updates gEye_cover from the camera position (gCamera_to_world). */
void C2_HOOK_FASTCALL UpdateEyeCover(void);

#endif
