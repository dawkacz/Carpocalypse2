#ifndef C2_MODS_DRAW_DISTANCE_H
#define C2_MODS_DRAW_DISTANCE_H

#include "c2_hooks.h"

/*
 * Draw distance (C2_DRAW_DISTANCE): the race view and the mirror reach further than in the original, so buildings do
 * not vanish at the far plane. MOD.md describes it.
 */

/* Used when C2_DRAW_DISTANCE is not set. */
#define C2_DRAW_DISTANCE_DEFAULT 2.f

struct tGpu_options;

/* How many times the game's own draw distance the race view and the mirror reach: 1 (the original) .. 4. */
extern float gDraw_distance;

/* Runs when the GPU renderer opens, the only one that gets a longer distance: reads the switch and tells the renderer. */
void C2_HOOK_FASTCALL DrawDistance_RendererOpens(struct tGpu_options* pOptions);

/* The distance that a value of C2_DRAW_DISTANCE stands for. NULL or empty gives C2_DRAW_DISTANCE_DEFAULT; a plain
 * decimal such as "1.5" is clamped to [1, 4]; "0", "1" or anything that is not a plain number gives 1. */
float C2_HOOK_FASTCALL ParseDrawDistance(const char* pText);

#endif
