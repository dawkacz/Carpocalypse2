#ifndef C2_MODS_WIDESCREEN_H
#define C2_MODS_WIDESCREEN_H

#include "carpocalypse2_types.h"

#include "c2_hooks.h"

#include "brender/brender.h"

/*
 * Widescreen (C2_WIDESCREEN): on a window wider than 4:3 the race view fills it and shows more to the sides, with the
 * same height (Hor+). The HUD and the menus stay in the centred 4:3 area. MOD.md describes it.
 */

/* Runs when a hardware renderer has opened, the only kind that can draw a wider view: reads the switch and, when it is
 * on, keeps pSet_wide_view. That function of the port draws the scenes that follow across the full window while it is
 * switched on (pOn is 1) and returns how much wider than 4:3 the window is (1 when it is not, or when pOn is 0). */
void C2_HOOK_FASTCALL Widescreen_ScreenOpened(float (C2_HOOK_FASTCALL* pSet_wide_view)(int pOn));

/* Around drawing the race view: pCamera sees more to the sides, by as much as the window is wider than 4:3. Its aspect
 * is only changed in between, so the game's own culling (track, sky, horizon) sees the wider view, and the camera and
 * cockpit code that reads it later does not. */
void C2_HOOK_FASTCALL Widescreen_BeginView(br_camera* pCamera);
void C2_HOOK_FASTCALL Widescreen_EndView(br_camera* pCamera);

/* Whether tinted poly pIndex (a slot of gTintedPolys) covers the whole 640x480 game screen: the underwater and pulse
 * tints do (CreateTintedPoly(0, 0, 640, 480, ...)). Judged from the vertices of its model and the translation of its
 * actor, in the space of the tinted-poly camera: x right, y = -(screen y). An unused slot does not. */
int C2_HOOK_FASTCALL TintedPolyCoversScreen(int pIndex);

#endif
