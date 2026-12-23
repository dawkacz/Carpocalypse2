#ifndef C2_FN_H
#define C2_FN_H

/* C2_FN(name) marks the definition of an original function that code outside src/original wraps or replaces:
 *
 *     void C2_HOOK_FASTCALL C2_FN(PollCarControls)(tU32 pTime_difference) {
 *
 * The exact build sees the bare name. Any other build looks the function up in src/overrides.h. When the change (in
 * src/mods or src/port) is part of that build, this definition is compiled as `name__original` and the change defines
 * `name`, so every caller reaches the change, including callers in the same file. Otherwise the marker is the bare name
 * here too.
 *
 * Only the definition gets the marker. Declarations and calls keep using the plain name.
 *
 * C2_SEAM(name) marks a point inside an original function where a change has to act, when wrapping the whole function
 * is not enough:
 *
 *     C2_SEAM(RenderPassScene);
 *
 * src/overrides.h says what happens there. It is an empty statement in the exact build, and in any other build without
 * that change. The port has such points too, where a mod needs something from it. */
#ifdef CARPOCALYPSE2_MATCHING
#define C2_FN(name) name
#define C2_SEAM(name)
#else
#include "../../overrides.h"
#define C2_FN(name) C2_FN_##name
#define C2_SEAM(name) C2_SEAM_##name
#endif

#endif
