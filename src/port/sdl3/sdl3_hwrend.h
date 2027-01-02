#ifndef CARPOCALYPSE2_SDL3_HWREND_H
#define CARPOCALYPSE2_SDL3_HWREND_H

#include "carpocalypse2_types.h"
#include "display_settings.h"

#include <SDL3/SDL.h>

#include <brender/brender.h>

/*
 * BRender hardware output for the SDL3 platform.
 *
 * The retail game only knows the 3dfx path: PDAllocateScreenAndBack() opens a
 * BRender device and then assumes an accelerated, Voodoo-like screen. This
 * module supplies that screen from BRender hardware drivers instead of the
 * memory-backed sdl3_plib software device:
 *
 *   C2_RENDERER=sdl3gpu (default)  render/sdl3gpurend  (SDL3 GPU / Vulkan)
 *   C2_RENDERER=gl                 render/glrend       (OpenGL 3.2 / GLES 3)
 *   C2_RENDERER=software           softrend + SDLREND  (legacy, broken)
 *
 * Both hardware drivers are built from the shared render/commonrend stack.
 *
 * sdl3_hwrend.c defines what is declared here. On the Nintendo 3DS src/n3ds/hwrend.c does, with the driver for its chip.
 */

/* Selected renderer (C2_RENDERER, cached after the first call). */
carpocalypse2_renderer carpocalypse2_GetRenderer(void);

/* Its name as a BRender device. */
const char* carpocalypse2_RendererName(void);

/* Non-zero when the selected renderer is a BRender hardware driver. */
int carpocalypse2_UseHardwareRenderer(void);

/* Non-zero for glrend; kept as a separate predicate because the game-side
 * palette/swap hooks need to know whether they talk to GL or to SDL3 GPU. */
int carpocalypse2_UseGL(void);

/* Non-zero for sdl3gpurend. */
int carpocalypse2_UseSDL3GPU(void);

/* Screen sprites: images drawn over the whole window, outside the game's 4:3 2D layer (the touch pads
 * at the physical screen edges). sdl3gpurend only; see SDL3GPUREND_SetScreenSpriteAtlas /
 * SDL3GPUREND_QueueScreenSprite for the pixel format and coordinates. carpocalypse2_ScreenSpriteAtlas
 * returns 0 when the active renderer cannot draw them (the caller keeps its 4:3 drawing); the atlas
 * pixels must stay alive. carpocalypse2_ScreenSprite queues one quad for the current frame. */
int carpocalypse2_ScreenSpriteAtlas(const void* bgra, int width, int height);
void carpocalypse2_ScreenSprite(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1);

/* Extra SDL window flags needed before SDL_CreateWindow() (GL context). */
SDL_WindowFlags carpocalypse2_RendererWindowFlags(void);

/* Opens the selected hardware device into *screen. Returns a BRender error. */
br_error carpocalypse2_OpenHardwareScreen(br_pixelmap** screen);

/* Uploads CPU pixel writes so the driver can composite them as an overlay.
 * Also declared in platform.h; CopyMapToScreen calls this before the map dim
 * scene so Tab's full-screen map is classified overlay-primary. */
void PDDisplayFlush(br_pixelmap* pm);

/* Maps a mouse position in SDL window coordinates to the game's 640x480 screen, undoing the letterbox /
 * widescreen fit and the window's pixel density. Results can fall outside the screen (callers clamp). */
void carpocalypse2_WindowToGamePosition(float pWindow_x, float pWindow_y, int* pGame_x, int* pGame_y);

#endif /* CARPOCALYPSE2_SDL3_HWREND_H */
