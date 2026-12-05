#ifndef CARPOCALYPSE2_SDL3_TOUCH_H
#define CARPOCALYPSE2_SDL3_TOUCH_H

#include "carpocalypse2_types.h"
#include "sdl3_touch_layout.h"

#include <SDL3/SDL.h>

/*
 * Android (and optional desktop) virtual/touch driving controls.
 *
 * Platform glue only: finger hits are mapped onto the same engine key codes
 * that keyboard and KEYMAP_*.TXT already drive (PollCarControls / CheckToggles
 * / KeyIsDown(0) for the in-race options menu). No CARPOCALYPSE2_MATCHING or
 * game-logic ports are touched.
 *
 * Pure layout helpers live in sdl3_touch_layout.h (unit-testable without SDL).
 */

/* Non-zero when virtual pads should process fingers (Android by default, or C2_TOUCH_CONTROLS=1). */
int SDL3TouchControlsEnabled(void);

void SDL3TouchInit(void);

/* Consume finger events that land on pads; return non-zero if the event was used. */
int SDL3TouchHandleEvent(const SDL_Event* event);

/*
 * OR virtual pad state into the engine key array PDSetKeyArray fills.
 * Resolves control slots through gKey_mapping so retail KEYMAP files work.
 */
void SDL3TouchApplyKeys(int* pKeys, int pMark);

/* Draw translucent pad outlines into the 16-bit game back buffer (no-op if unavailable). */
void SDL3TouchDrawOverlay(br_pixelmap* back_screen);

#endif /* CARPOCALYPSE2_SDL3_TOUCH_H */
