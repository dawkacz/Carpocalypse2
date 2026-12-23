#ifndef CARPOCALYPSE2_SDL3_TOUCH_H
#define CARPOCALYPSE2_SDL3_TOUCH_H

#include "carpocalypse2_types.h"
#include "sdl3_touch_layout.h"

#include <SDL3/SDL.h>

/*
 * Android (and optional desktop) virtual/touch controls.
 *
 * Platform glue only:
 * - Race pads (steer / accel / brake / handbrake / repair / reset / camera /
 *   pause) map onto the same KEYMAP_*.TXT / keyboard slots that
 *   PollCarControls / CheckToggles / KeyIsDown already use.
 * - Hit-testing uses the 4:3 UI rect (pillarboxed under C2_WIDESCREEN) so
 *   finger samples match the drawn overlay circles.
 * - Front-end / menu fingers map onto the existing mouse position + left-button
 *   path (PDGetMousePosition / PDMouseButtons / EitherMouseButtonDown).
 * No CARPOCALYPSE2_MATCHING or game-logic ports are touched.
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

/*
 * Draw race pads into the 16-bit game back buffer (no-op if unavailable):
 * one shared cyan look, dithered fills, 9x9 purpose icons, moving steer knob.
 */
void SDL3TouchDrawOverlay(br_pixelmap* back_screen);

#endif /* CARPOCALYPSE2_SDL3_TOUCH_H */
