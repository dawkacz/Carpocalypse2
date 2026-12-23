#ifndef C2_OVERRIDES_H
#define C2_OVERRIDES_H

/* The complete list of original functions that this project wraps or replaces. It is the only place where the game in
 * src/original and our changes in src/mods meet. The exact build does not include it.
 *
 * An entry has two lines, checked by tests/overrides_tests.py:
 *
 *     #define C2_FN_<name> C2_BY_MODS(<name>)
 *     <return type> C2_HOOK_... C2_BY_MODS(<name>)(<parameters>);
 *
 * The first is what C2_FN(<name>) on the original definition stands for (c2_fn.h). The second lets the compiler check
 * that definition and the change's call to `<name>__original` against the same declaration. */

#include "carpocalypse2_types.h"

/* The name of an original function that a mod wraps or replaces. Without the mods (the classic build) it keeps its
 * own name, and nothing is left of the change. */
#ifdef C2_MODS
#define C2_BY_MODS(name) name##__original
#else
#define C2_BY_MODS(name) name
#endif

/* controls.c, 0x00443e80: the test-drive autopilot replaces the controls that were just read
 * (mods/devtools/testdrive.c). */
#define C2_FN_PollCarControls C2_BY_MODS(PollCarControls)
void C2_HOOK_FASTCALL C2_BY_MODS(PollCarControls)(tU32 pTime_difference);

#endif
