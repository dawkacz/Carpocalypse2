#ifndef C2_TOUCH_H
#define C2_TOUCH_H

/*
 * src/n3ds/controls.c handles the console's buttons and lower screen. The other
 * SDL3 builds use src/android/touch.c, enabled by gHost.touch_controls or
 * C2_TOUCH_CONTROLS=1.
 *
 * In a race, pads press the same keys that the player's KEYMAP_*.TXT assigns to
 * steering, gas, brake and so on. Everywhere else a finger is the mouse.
 */

#include "carpocalypse2_types.h"

#include <SDL3/SDL.h>

/* Non-zero when fingers are handled here (gHost.touch_controls, or C2_TOUCH_CONTROLS=0/1). */
int SDL3TouchControlsEnabled(void);

/* Once, before the first event. */
void SDL3TouchInit(void);

/* Consume finger events that land on pads; return non-zero if the event was used. */
int SDL3TouchHandleEvent(const SDL_Event* event);

/*
 * OR virtual pad state into the engine key array once the keyboard and the
 * gamepad have filled it (PDSetKeysFromJoystick, joysticks.c): pKeys[code]
 * becomes pMark for every key that a pad presses. Resolves control slots through
 * gKey_mapping so retail KEYMAP files work.
 */
void SDL3TouchApplyKeys(int* pKeys, int pMark);

/*
 * Draw the race controls as screen sprites or into the 16-bit game back buffer.
 * Both paths use the same pad artwork and horizontal steering indicator.
 */
void SDL3TouchDrawOverlay(br_pixelmap* back_screen);

#endif
