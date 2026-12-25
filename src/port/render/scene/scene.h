#ifndef C2_RENDER_SCENE_H
#define C2_RENDER_SCENE_H

/* What a hardware renderer has to know about a scene that the BRender of 1998 does not tell a renderer: when it starts, and
 * the material of the model that comes next. (The end needs nothing here: the original flushes the renderer there, and
 * nowhere else.) And one rule that all of our renderers share, for the colours of a texture. */

#include "c2_hooks.h"

#include <brender/br_types.h>

/* Runs when a scene starts, once BRender has given the renderer the camera, the lights and the clip planes. */
typedef void C2_HOOK_CDECL tScene_begin_cbfn(br_renderer* pRenderer);

/* A driver says what its renderers do when a scene starts. pDispatch is the dispatch table of its renderers: BRender's
 * own software renderer has another one, and gets no such call. One driver at a time: the last one that asked counts. */
void C2_HOOK_FASTCALL Scene_OnBegin(const struct br_renderer_dispatch* pDispatch, tScene_begin_cbfn* pBegin);

/* The state of the material that the actor being drawn has, for the parts of its model without a material of their own.
 * NULL when it has none. Valid while BRender draws a stored model. */
br_renderer_state_stored* C2_HOOK_FASTCALL Scene_ModelDefaultState(void);

/* The colours (BR_COLOUR_RGB, 256 of them) of the palette that a texture with one byte per pixel brings along, or NULL when
 * it has none and the palette of the screen counts. The game's films have palettes of their own (PlaySmackerFile). */
const br_uint_32* C2_HOOK_FASTCALL Scene_TexturePalette(const br_pixelmap* pTexture);

#endif
