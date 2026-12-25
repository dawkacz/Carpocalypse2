#ifndef C2_JOYSTICKS_H
#define C2_JOYSTICKS_H

/* The gamepads that are plugged in. They fill the table of joysticks that the original code reads (c2_dinput.h): the
 * first gamepad is joystick 0, and when one is unplugged, those after it move up. */

#include "c2_hooks.h"

#include <SDL3/SDL.h>

/* What a gamepad reported last. */
typedef struct {
    SDL_JoystickID which;
    Uint64 buttons;
    Sint16 axis_motions[SDL_GAMEPAD_AXIS_COUNT];
} tJoystick_info;

extern tJoystick_info g_Joystick_infos[16];
extern int g_Count_Joystick_infos;

/* A gamepad was plugged in. pName is what the game shows, NULL when it has none; a long one is cut off after 79
 * characters. A 17th gamepad is ignored, because the original's table has 16 places. */
void Joysticks_Add(SDL_JoystickID pWhich, const char* pName);

/* A gamepad was unplugged. Nothing happens when it is not in the table. */
void Joysticks_Remove(SDL_JoystickID pWhich);

/* The place of a gamepad in the table, or -1. */
int Joysticks_Find(SDL_JoystickID pWhich);

/* The joystick that the game's key for the next one selects after pCurrent: pCurrent + 1, and 0 after the last of
 * pCount devices or after the 16th. -1 (joysticks are off) and pCount <= 0 (there are none) return pCurrent. */
int Joysticks_Next(int pCurrent, int pCount);

#endif
