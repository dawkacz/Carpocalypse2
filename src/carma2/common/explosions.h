#ifndef CARPOCALYPSE2_EXPLOSIONS_H
#define CARPOCALYPSE2_EXPLOSIONS_H

#include "carpocalypse2_types.h"

#include "c2_hooks.h"
#include "c2_stdio.h"

extern tSmash_explosion gSmash_explosions[20];

void C2_HOOK_FASTCALL InitExplosions(void);

void C2_HOOK_FASTCALL ResetExplosions(void);

void C2_HOOK_FASTCALL ReadExplosionInfo(FILE* pF, int* pChance_explosion, int* pExplosion_sound_id, tExplosion_animation* pExplosion_groups);

int C2_HOOK_FAKE_THISCALL PointOutOfSightNotAR(const br_vector3* pPoint, undefined4 pArg2, float pMax_distance);

void C2_HOOK_FASTCALL MungeExplosions(void);

void C2_HOOK_FASTCALL Explode(tExplosion_animation* pExplosion_animation, br_actor* pActor, br_bounds3* pBounds, br_vector3* pPos);

void C2_HOOK_FASTCALL FUN_004c89f0(uintptr_t pOwner);

void C2_HOOK_FASTCALL FUN_004eb120(tSmash_vertex* pFragment, tSmashable_initial_speed_spec* pInitial_speed, br_vector3* pDirection, float pScale, int* pTime_range, tU32 pTime, br_vector3* pRandom_direction, br_vector3* pArg7, br_vector3* pArg8);

void C2_HOOK_FASTCALL RemoveExplosions(tCar_spec* pCar);

void C2_HOOK_FASTCALL AddFacesToModel(br_model* pModel, int pFace_count, const tU16* pFace_data, br_material* pMaterial);

void C2_HOOK_FASTCALL FUN_004c8980(uintptr_t pOwner, tU32 pCount, const void* pData, undefined4 pValue);

/* Port-only fire lighting (C2_FIRE_LIGHT; no CARMA2_HW counterpart). */

/* Nonzero: UpdateFireLights moves point lights onto the visible fires. Set by the platform for renderers
 * that light the whole scene with them (sdl3gpurend); 0 keeps the original unlit fires. */
extern int gRenderer_fire_lights;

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

/* Port-only car lights (C2_CAR_LIGHTS): headlights (a faint spot) and brake lights (a red point light,
 * only while braking) on the cars nearest the camera, placed on the car model's own lamp faces. Nonzero:
 * UpdateCarLights runs. */
extern int gRenderer_car_lights;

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

/* Port: the light an Explode sprite casts (UpdateFireLights), kept in the slot's spare byte field_0xb. */
#define C2_EXPLOSION_LIGHT_FIRE 0 /* warm fire light */
#define C2_EXPLOSION_LIGHT_NONE 1 /* none: blood clouds */
#define C2_EXPLOSION_LIGHT_COLD 2 /* cold blue-white (~9000 K): the powerup pickup burst */

/* Which C2_EXPLOSION_LIGHT_* an animation's sprites cast. */
int C2_HOOK_FASTCALL ExplosionLightKind(const tExplosion_animation* pAnimation);

/* Once per race frame, after UpdateFireLights: moves the car-light pool onto the C2_CAR_LIGHT_CARS
 * intact cars nearest the camera and takes unused lights out of the world. */
void C2_HOOK_FASTCALL UpdateCarLights(void);

#endif // CARPOCALYPSE2_EXPLOSIONS_H
