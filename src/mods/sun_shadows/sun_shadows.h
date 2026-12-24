#ifndef C2_MODS_SUN_SHADOWS_H
#define C2_MODS_SUN_SHADOWS_H

#include "carpocalypse2_types.h"

#include "c2_hooks.h"

#include "brender/brender.h"

/*
 * Sun shadows (C2_SHADOWS): everything in the race view casts a shadow on everything, where the original only draws
 * flat ones under cars. The GPU renderer draws them. This part asks for them, leaves the flat ones out, and hands the
 * renderer the track around the camera as well, because what is out of view can cast a shadow into it. MOD.md describes
 * how it looks and why.
 */
#define C2_SUN_SHADOW_MAP_DEFAULT 2048

struct tGpu_options;

/* Nonzero: the renderer casts sun shadows. 0 keeps the original's flat car shadows. */
extern int gSun_shadows_on;

/* C2_SHADOWS as the width of the shadow map in texels, 0 for off. Unset or empty is C2_SUN_SHADOW_MAP_DEFAULT, and so is
 * a number from 1 to 511. A larger number gives the largest power of two that is not above it, 8192 at most. 0 or
 * anything that is not a plain number is off. */
int C2_HOOK_FASTCALL ParseSunShadowMap(const char* pText);

/* Runs when the GPU renderer opens, the only one that can cast sun shadows: reads the switches and asks for them. */
void C2_HOOK_FASTCALL SunShadows_RendererOpens(struct tGpu_options* pOptions);

/* Widens the range *pMin..*pMax of track columns (or rows) to reach at least pExtra columns to both sides of pCentre. It
 * never gets smaller, and stays within the track's 0..pCount - 1. */
void C2_HOOK_FASTCALL WidenColumnRange(tU8* pMin, tU8* pMax, int pCentre, int pExtra, int pCount);

/* In RenderTrack, once it has the range of columns that the camera sees: with sun shadows, widens it to all columns
 * within pReach (how far the camera sees, in world units) of the camera. */
void C2_HOOK_FASTCALL SunShadows_WidenColumns(tU8* pMin_x, tU8* pMax_x, tU8* pMin_z, tU8* pMax_z, float pReach, br_matrix34* pCamera_to_world, tTrack_spec* pTrack_spec);

#endif
