#ifndef C2_MODS_H
#define C2_MODS_H

#include "c2_hooks.h"

/* Whether a mod that is on by default should run. pVariable is the mod's own environment variable, for example
 * "C2_FIRE_LIGHT": 0 turns the mod off, a positive number turns it on. When it is not set, the mod is on, unless
 * C2_CLASSIC=1 asks for the game without our changes. So C2_CLASSIC=1 C2_FIRE_LIGHT=1 runs just that one mod. */
int C2_HOOK_FASTCALL Mods_SwitchedOn(const char* pVariable);

#endif
