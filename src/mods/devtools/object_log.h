#ifndef CARPOCALYPSE2_OBJECT_LOG_H
#define CARPOCALYPSE2_OBJECT_LOG_H

/*
 * A log of what gets smashed (not in the original game), for finding out why
 * a window or a panel does not break, or breaks into the wrong glass. It goes
 * to the game's DIAGNOST.TXT, and is off unless C2_OBJLOG is set to anything.
 *
 *   SMASHINPUT   a hit on a part: how hard, and the level the part is at.
 *   SMASHTHRESH  what the part's next levels (up to three) need.
 *   SMASHLOG     a part that went to another level.
 *   GLASSFRAG    the model that glass is made from, and which of its vertices.
 *
 * The game calls these where src/overrides.h says.
 */
#include "carpocalypse2_types.h"

/* A hit of strength pImpulse on pSmashable, which is part of pActor and at
 * level pLevel. */
void C2_HOOK_FASTCALL ObjectLog_SmashInput(const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, float pImpulse, int pLevel);

/* pSmashable, a part of pActor, has gone from pOld_level to its level now,
 * because of pSmash. */
void C2_HOOK_FASTCALL ObjectLog_SmashApplied(const tQueued_smash* pSmash, const tCar_crush_smashable_part* pSmashable, const br_actor* pActor, int pOld_level);

/* Glass is about to be made from pFace_count faces of pActor's model;
 * pIndices are the pVertex_count vertices of the model that they use. */
void C2_HOOK_FASTCALL ObjectLog_GlassFragments(const br_actor* pActor, int pFace_count, int pVertex_count, const tU16* pIndices);

#endif
