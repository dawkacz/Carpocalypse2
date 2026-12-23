#ifndef C2_OVERRIDES_H
#define C2_OVERRIDES_H

/* The complete list of original functions that this project wraps, replaces or adds to. It is the only place where the game in
 * src/original and our changes in src/mods meet. The exact build does not include it.
 *
 * tests/overrides_tests.py checks the entries. One for a wrapped or replaced function has two lines:
 *
 *     #define C2_FN_<name> C2_BY_MODS(<name>)
 *     <return type> C2_HOOK_... C2_BY_MODS(<name>)(<parameters>);
 *
 * The first is what C2_FN(<name>) on the original definition stands for (c2_fn.h). The second lets the compiler check
 * that definition and the change's call to `<name>__original` against the same declaration.
 *
 * One for a point inside a function (C2_SEAM(<name>)) names the function of ours that runs there, and declares it:
 *
 *     #define C2_SEAM_<name> C2_IN_MODS(<function>())
 *     void C2_HOOK_... <function>(void); */

#include "carpocalypse2_types.h"

/* The name of an original function that a mod wraps or replaces. Without the mods (the classic build) it keeps its
 * own name, and nothing is left of the change. */
#ifdef C2_MODS
#define C2_BY_MODS(name) name##__original
#else
#define C2_BY_MODS(name) name
#endif

/* A call into a mod from the middle of an original function: nothing without the mods. */
#ifdef C2_MODS
#define C2_IN_MODS(call) call
#else
#define C2_IN_MODS(call) ((void)0)
#endif

/* controls.c, 0x00443e80: the test-drive autopilot replaces the controls that were just read
 * (mods/devtools/testdrive.c). */
#define C2_FN_PollCarControls C2_BY_MODS(PollCarControls)
void C2_HOOK_FASTCALL C2_BY_MODS(PollCarControls)(tU32 pTime_difference);

/* physics.c, 0x004ba6b0: the collision overlay starts a new list of contacts (mods/devtools/collision_debug.c). */
#define C2_FN_DoCollisions C2_BY_MODS(DoCollisions)
void C2_HOOK_FASTCALL C2_BY_MODS(DoCollisions)(tPhysics_object** pObject_list, tWorld_callbacks* pWorld_callbacks);

/* graphics.c, in DoARenderPass (0x004e5680): the collision overlay. Its lines are the last thing in the scene, its text
 * goes on top of the finished scene. */
#define C2_SEAM_RenderPassScene C2_IN_MODS(CollisionDebug_Draw())
void C2_HOOK_FASTCALL CollisionDebug_Draw(void);
#define C2_SEAM_RenderPassText C2_IN_MODS(CollisionDebug_DrawText())
void C2_HOOK_FASTCALL CollisionDebug_DrawText(void);

#endif
