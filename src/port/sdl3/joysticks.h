#ifndef C2_JOYSTICKS_H
#define C2_JOYSTICKS_H

/* The gamepads that are plugged in, in place of the original's DirectInput code (win32/win32_dinput.c). They fill the
 * table of joysticks that the original code reads (c2_dinput.h): the first gamepad is joystick 0, and when one is
 * unplugged, those after it move up. As in the original, the game reads one of them, gJoystick_index. */

#include "c2_hooks.h"
#include "carpocalypse2_types.h"

#include <SDL3/SDL.h>

/* The buttons that the game knows, numbered as most DirectInput gamepads do. Button n is key 107 + n of the KEYMAP files.
 * Triggers count as buttons that are down from half way. */
enum {
    kJoystick_button_left_trigger = 6,
    kJoystick_button_right_trigger = 7,
    kJoystick_button_count = 23
};

/* One gamepad. */
typedef struct {
    SDL_JoystickID which;
    SDL_Gamepad* gamepad;
    tButtonJoystickInfo settings; /* What the player set for it in the Controls menu; JOYSTICK.TXT keeps it. */
    bool settings_loaded;         /* JOYSTICK.TXT has been looked at. */
    bool used;                    /* The player has moved the stick or pressed a button since it was plugged in. */
} tJoystick_info;

extern tJoystick_info g_Joystick_infos[16];
extern int g_Count_Joystick_infos;

/* A gamepad was plugged in: open it, without which SDL reports nothing of it, and put it last in the table. The game
 * reads it when it is the only one. Nothing happens when it cannot be opened, or is there already, or is the 17th: the
 * original's table has 16 places. */
void Joysticks_Add(SDL_JoystickID pWhich);

/* A gamepad was unplugged. If the game was reading it, the next one takes over, or the first after the last. Nothing
 * happens when it is not in the table. */
void Joysticks_Remove(SDL_JoystickID pWhich);

/* The place of a gamepad in the table, or -1. */
int Joysticks_Find(SDL_JoystickID pWhich);

/* Copy a gamepad's name, up to pSize - 1 characters, as the game shows it and as JOYSTICK.TXT has it: what either cannot
 * take becomes a space, and a gamepad without a name (NULL or "") is "Gamepad". */
void Joysticks_CopyName(char* pDest, size_t pSize, const char* pName);

/* The joystick that the game's key for the next one selects after pCurrent: pCurrent + 1, and 0 after the last of
 * pCount devices or after the 16th. -1 (joysticks are off) and pCount <= 0 (there are none) return pCurrent. */
int Joysticks_Next(int pCurrent, int pCount);

/* What the game gets for a stick's position: SDL's -32768 to 32767 becomes 0 to 0xffff, with 0x8000 for a stick at rest.
 * The 10% around the middle count as at rest, and the way from there to the end is stretched over the whole range, as
 * DirectInput does with the dead zone that the original asks for. pScale is the player's setting, 0 to 2: how far the
 * position is from the middle is multiplied by it, up to the end. */
int Joysticks_AxisPosition(Sint16 pValue, float pScale);

#endif
