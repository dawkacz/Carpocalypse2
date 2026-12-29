/* What the port asks of the renderer (src/port/sdl3/sdl3_hwrend.h), answered for the Nintendo 3DS: its own driver, the upper
 * screen for the game, and the lower one. */
#include "sdl3/sdl3_hwrend.h"

#include "console.h"
#include "controls.h"
#include "race_panel.h"
#include "second_screen.h"

#include "sdl3/host.h"

#include "c2_fn.h"
#include "platform.h"

#include <SDL3/SDL.h>

#include <brender/brender.h>
#include "render/commonrend/brender14.h"

#ifndef BR_EXPORT
#define BR_EXPORT C2_HOOK_CDECL
#endif
#include "brc3drend.h"
#include "render/glrend/include/brgl_display.h"

#include "core/fw/devlist.h"
#include "core/fw/devsetup.h"

/* The driver has opened the screen. */
static int g_hardware_active;

carpocalypse2_renderer carpocalypse2_GetRenderer(void) {
    return C2_RENDERER_C3D;
}

const char* carpocalypse2_RendererName(void) {
    return "c3drend";
}

int carpocalypse2_UseHardwareRenderer(void) {
    return g_hardware_active;
}

int carpocalypse2_UseGL(void) {
    return 0;
}

int carpocalypse2_UseSDL3GPU(void) {
    return 0;
}

SDL_WindowFlags carpocalypse2_RendererWindowFlags(void) {
    return 0;
}

/* Races fill the screen, and everything else its middle: 320 of the 400 columns, where each pixel is 2x2 of the game's. */
static void GetViewport(int* x, int* y, float* width_multiplier, float* height_multiplier) {
    int w, h;

    if (gGLWorldRendering) {
        C2GLFitOutput(C3DREND_SCREEN_W, C3DREND_SCREEN_H, x, y, &w, &h);
    } else {
        C2GLUIRect(C3DREND_SCREEN_W, C3DREND_SCREEN_H, x, y, &w, &h);
    }
    *width_multiplier = (float)w / 640.f;
    *height_multiplier = (float)h / 480.f;
}

/* The game wants no more than C2_TEST_FPS pictures a second. The driver itself waits for the screen. */
static void LimitFrames(void) {
    static int fps = -1;
    static Uint64 last;
    Uint64 now;

    if (fps < 0) {
        const char* e = SDL_getenv("C2_TEST_FPS");

        fps = e != NULL ? SDL_atoi(e) : 0;
    }
    if (fps > 0) {
        Uint64 frame = SDL_NS_PER_SECOND / (Uint64)fps;

        now = SDL_GetTicksNS();
        if (last != 0 && now - last < frame) {
            SDL_DelayPrecise(frame - (now - last));
        }
        last = SDL_GetTicksNS();
    }
}

/* In a race the lower screen has its own picture, and 15 times a second are enough for it: drawing it takes the time of a
 * few milliseconds, which the game needs. Menus are the same on both screens, so that a finger can touch them. */
#define PANEL_PERIOD_MS 66

static void FrameDrawn(void) {
    static uint16_t pixels[SECOND_SCREEN_W * SECOND_SCREEN_H];
    static tSecond_screen_view view;
    static Uint64 drawn;
    static unsigned drawn_pressed;
    static int was_up;
    int up = RacePanel_IsUp();
    unsigned pressed = Controls_PressedPanelButtons();
    Uint64 now = SDL_GetTicks();

    if (!up) {
        C3DREND_MirrorToLowerScreen();
    } else if (!was_up || pressed != drawn_pressed || now - drawn >= PANEL_PERIOD_MS) {
        RacePanel_Fill(&view);
        SecondScreen_Draw(pixels, &view, pressed);
        Console_ShowOnLowerScreen(pixels);
        drawn = now;
        drawn_pressed = pressed;
    }
    was_up = up;
}

static void FrameShown(void) {
    gGLFrameHasWorld = 0;
    gGLFrameHasWide = 0;
    LimitFrames();
}

static const tC3DREND_callbacks g_callbacks = {
    GetViewport,
    FrameDrawn,
    FrameShown,
};

br_error carpocalypse2_OpenHardwareScreen(br_pixelmap** screen) {
    br_error r;

    Console_OpenLowerScreen();
    C3DREND_SetCallbacks(&g_callbacks);
    BrDevAddStatic(NULL, BrDrv1C3DBegin, NULL);
    r = BrDevBeginVar(screen, "c3drend",
        BRT_WIDTH_I32, 640,
        BRT_HEIGHT_I32, 480,
        BRT_PIXEL_BITS_I32, 16,
        BRT_PIXEL_TYPE_U8, BR_PMT_RGB_565,
        BR_NULL_TOKEN);
    SDL_Log("c3drend: BrDevBeginVar -> %d", (int)r);
    if (r == 0 && *screen != NULL) {
        g_hardware_active = 1;
        C2_SEAM(HardwareScreenOpened);
        return 0;
    }
    *screen = NULL;
    return r != 0 ? r : 0x1002; /* BRE_FAIL */
}

float C2_HOOK_FASTCALL PDSetWidescreenWorld(int pOn) {
    int x, y, w, h;

    gGLWorldRendering = 0;
    if (!pOn || !g_hardware_active) {
        return 1.f;
    }
    C2GLFitOutput(C3DREND_SCREEN_W, C3DREND_SCREEN_H, &x, &y, &w, &h);
    gGLWorldRendering = 1;
    return (float)w * 3.f / ((float)h * 4.f);
}

/* The mouse is a finger on the lower screen (controls.c), which shows menus at half the size of the game's screen. */
void carpocalypse2_WindowToGamePosition(float pWindow_x, float pWindow_y, int* pGame_x, int* pGame_y) {
    *pGame_x = (int)SDL_floorf(pWindow_x * 2.f);
    *pGame_y = (int)SDL_floorf(pWindow_y * 2.f);
}

/* For touch pads over the game, which has buttons here. */
int carpocalypse2_ScreenSpriteAtlas(const void* bgra, int width, int height) {
    (void)bgra;
    (void)width;
    (void)height;
    return 0;
}

void carpocalypse2_ScreenSprite(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1) {
    (void)x0;
    (void)y0;
    (void)x1;
    (void)y1;
    (void)u0;
    (void)v0;
    (void)u1;
    (void)v1;
}

void C2_HOOK_FASTCALL PDDrawAbove2D(int pOn) {
    if (g_hardware_active) {
        C3DREND_SetDrawAbove2D(pOn);
    }
}

void PDDisplayFlush(br_pixelmap* pm) {
    if (g_hardware_active && pm != NULL) {
        BrPixelmapFlush(pm);
    }
}
