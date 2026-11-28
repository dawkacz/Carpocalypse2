#ifndef CARPOCALYPSE2_COLLISION_DEBUG_H
#define CARPOCALYPSE2_COLLISION_DEBUG_H

#include "physics.h"

/* F12. Places a vertical test wall in front of the car and draws the
 * collision box, that wall, and the last contact normals. */
void C2_HOOK_FASTCALL CollisionDebug_Toggle(void);
void C2_HOOK_FASTCALL CollisionDebug_Begin(void);
void C2_HOOK_FASTCALL CollisionDebug_Note(tCollision_contact* pContact, float pImpulse);
void C2_HOOK_FASTCALL CollisionDebug_InjectWall(tPhysics_object* pObject);
void C2_HOOK_FASTCALL CollisionDebug_Draw(void);
void C2_HOOK_FASTCALL CollisionDebug_DrawText(void);

#endif
