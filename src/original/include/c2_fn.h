#ifndef C2_FN_H
#define C2_FN_H

/* C2_FN(name) marks the definition of an original function that code outside src/original wraps or replaces:
 *
 *     void C2_HOOK_FASTCALL C2_FN(PollCarControls)(tU32 pTime_difference) {
 *
 * The exact build sees the bare name. Any other build looks the function up in src/overrides.h. When the change is
 * part of that build, this definition is compiled as `name__original` and the change defines `name`, so every caller
 * reaches the change, including callers in the same file. Otherwise the marker is the bare name here too.
 *
 * Only the definition gets the marker. Declarations and calls keep using the plain name. */
#ifdef CARPOCALYPSE2_MATCHING
#define C2_FN(name) name
#else
#include "../../overrides.h"
#define C2_FN(name) C2_FN_##name
#endif

#endif
