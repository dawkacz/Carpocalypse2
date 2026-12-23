#ifndef C2_MODS_LIGHTS_H
#define C2_MODS_LIGHTS_H

#include "carpocalypse2_types.h"

#include "c2_hooks.h"

/*
 * Lights that the original does not have: explosions and burning cars light their surroundings (C2_FIRE_LIGHT),
 * and cars have headlights and brake lights (C2_CAR_LIGHTS). They are ordinary BRender lights in the game's world,
 * moved once per race frame after MungeExplosions. MOD.md describes how they look and why.
 */

/* Runs when the GPU renderer opens, the only one that lights the whole scene with these lights: reads the two
 * switches. With any other renderer both kinds of lights stay off. */
void C2_HOOK_FASTCALL Lights_RendererOpens(void);

/* Nonzero: UpdateFireLights moves point lights onto the visible fires. 0 keeps the original unlit fires. */
extern int gFire_lights_on;

/* Point lights in the pool. BRender enables at most 16 lights, and each track loads a few of its own. */
#define C2_FIRE_LIGHT_POOL 6

/* A fire that can light its surroundings: world position and brightness, 0..1. */
typedef struct tFire_light_candidate {
    br_vector3 pos;
    float strength;
} tFire_light_candidate;

/* Picks up to pMax of the pCount fires nearest pEye (strength > 0 only), writing their indices to pOut
 * nearest first. Returns how many were picked. */
int C2_HOOK_FASTCALL SelectFireLights(const tFire_light_candidate* pFires, int pCount, const br_vector3* pEye, int pMax, int* pOut);

/* Once per race frame, after MungeExplosions: puts the light pool on the nearest visible explosions and
 * burning-car flames (warm, fading with the explosion), and takes unused lights out of the world. */
void C2_HOOK_FASTCALL UpdateFireLights(void);

/* Nonzero: UpdateCarLights puts headlights (a faint spot) and brake lights (a red point light, only while
 * braking) on the cars nearest the camera, placed on the car model's own lamp faces. */
extern int gCar_lights_on;

/* Cars that get lights; each uses two pool lights. */
#define C2_CAR_LIGHT_CARS 3

/* Nonzero for a car material that is a lamp: its name holds "lit", "light", "tail" or "brake", any case
 * (EALITR, 37backlit, SKFLITL, clights, wbhlite, BGBRAKE, Jktailt...). The car data has no other light marks. */
int C2_HOOK_FASTCALL IsCarLightMaterialName(const char* pName);

/* Clusters a car's lamp-face centres (pPoints, car space; cars face -z) into front and rear lamps: points
 * ahead of pMid_z within 15% of pLength of the frontmost, and behind it within 15% of the rearmost. Writes
 * the cluster centres to pFront / pRear. Returns bit 0 if front lamps exist, bit 1 if rear lamps do. */
int C2_HOOK_FASTCALL CarLightSpotsFromPoints(const br_vector3* pPoints, int pCount, float pMid_z, float pLength, br_vector3* pFront, br_vector3* pRear);

/* Model-space headlight frame at pPos: its -z axis (a BRender spot's beam) points forward, 8 degrees down. */
void C2_HOOK_FASTCALL CarHeadlightFrame(const br_vector3* pPos, br_matrix34* pOut);

/* Nonzero for the pedestrian blood-cloud animations, whose Explode sprites must not light anything. */
int C2_HOOK_FASTCALL IsBloodExplosion(const tExplosion_animation* pAnimation);

/* The light an Explode sprite casts (UpdateFireLights), kept in the slot's spare byte field_0xb. */
#define C2_EXPLOSION_LIGHT_FIRE 0 /* warm fire light */
#define C2_EXPLOSION_LIGHT_NONE 1 /* none: blood clouds */
#define C2_EXPLOSION_LIGHT_COLD 2 /* cold blue-white (~9000 K): the powerup pickup burst */

/* Which C2_EXPLOSION_LIGHT_* an animation's sprites cast. */
int C2_HOOK_FASTCALL ExplosionLightKind(const tExplosion_animation* pAnimation);

/* Runs in Explode for each new sprite: stores its light kind in pSlot. The byte travels with the slot into the
 * action replay, so a replay shows the same lights. */
void C2_HOOK_FASTCALL Lights_MarkExplosion(tExplosion* pSlot, const tExplosion_animation* pAnimation);

/* Once per race frame, after UpdateFireLights: moves the car-light pool onto the C2_CAR_LIGHT_CARS
 * intact cars nearest the camera and takes unused lights out of the world. */
void C2_HOOK_FASTCALL UpdateCarLights(void);

#endif
