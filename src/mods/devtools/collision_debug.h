#ifndef CARPOCALYPSE2_COLLISION_DEBUG_H
#define CARPOCALYPSE2_COLLISION_DEBUG_H

#include "physics.h"

/* The collision overlay (not in the original game). F12 switches it on and off.
 * It draws every car's collision box and places a vertical test wall in front of
 * the player's car. collision_debug.c attaches it to the game (see
 * src/overrides.h). */

/* Switches the overlay on or off and places the test wall. */
void C2_HOOK_FASTCALL CollisionDebug_Toggle(void);

/* Forgets the contacts of the previous physics step. */
void C2_HOOK_FASTCALL CollisionDebug_Begin(void);

/* Records a contact of the player's car, to draw its point and normal. pImpulse
 * is only shown in the text. Nothing calls it yet, so no contact is drawn. */
void C2_HOOK_FASTCALL CollisionDebug_Note(tCollision_contact* pContact, float pImpulse);

/* Makes the test wall solid for pObject, if that is the player's car: adds it to
 * the faces the car can hit. Nothing calls it yet, so cars drive through. */
void C2_HOOK_FASTCALL CollisionDebug_InjectWall(tPhysics_object* pObject);

/* Polls F12 and adds the overlay's lines to the scene being rendered. */
void C2_HOOK_FASTCALL CollisionDebug_Draw(void);

/* Draws the overlay's text on top of the finished scene. */
void C2_HOOK_FASTCALL CollisionDebug_DrawText(void);

#endif
