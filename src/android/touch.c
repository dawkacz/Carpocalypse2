#include "sdl3/touch.h"

#include "touch_art.h"

#include "sdl3/host.h"
#include "sdl3/second_screen_hud.h"
#include "sdl3/sdl3.h"
#include "sdl3/sdl3_hwrend.h"

#include "globvars.h"
#include "graphics.h"
#include "input.h"

#include <string.h>

/*
 * Virtual on-screen controls for touch devices.
 *
 * Race: fingers on the edge pads press the same gKey_array slots that
 * KEYMAP_*.TXT assigns to steer / accel / brake / handbrake / repair / reset
 * (recover) / camera / pause and the three powerup actions. PDSetKeysFromJoystick
 * merges the virtual presses after the real keyboard and a gamepad have been read.
 *
 * Edge mode (sdl3gpurend, default there): the pads sit at the physical
 * screen edges (C2TouchEdgeLayout, window space) and are drawn as screen
 * sprites over the whole window from a pad atlas built once here. Fallback
 * (glrend / software, or C2_TOUCH_EDGE=0): the pads live in the 4:3 UI
 * presentation rect (pillarboxed under C2_WIDESCREEN) and are drawn into the
 * CPU back screen. Either way SDL finger samples are window-normalised and are
 * mapped into the active layout's space before hit-testing, comparing pad bounds
 * in the same pixel space the pads are drawn in.
 *
 * Menus / front-end: fingers that are not on race pads map onto the existing
 * mouse position + left-button path (GetMousePosition / EitherMouseButtonDown
 * / PDMouseButtons). gMouse_in_use is set immediately so the same frame can
 * activate a menu item — SDL's delayed DoMouseCursor path is too late for a
 * tap. SDL_HINT_TOUCH_MOUSE_EVENTS is turned off while this layer is enabled
 * so we do not double-fire synthetic mouse events.
 */

#define C2_TOUCH_MAX_FINGERS 8

/* One contact owns its control until release. Only the two throttle halves share a gesture. */
typedef struct tC2_touch_finger {
    SDL_FingerID id;
    tC2_touch_pad pad;
    float start_x; /* horizontal neutral point in the active layout */
    float x; /* UI-normalised (race) or window-normalised (menu pointer) */
    float y;
    int swiped; /* must come back to neutral before another selection */
    int active;
} tC2_touch_finger;

static tC2_touch_layout gTouch_layout;      /* 4:3 UI-rect layout (CPU overlay fallback) */
static tC2_touch_layout gTouch_edge_layout; /* window-space layout at the screen edges */
/* Layout the finger samples and the drawn pads use: gTouch_layout or gTouch_edge_layout. */
static const tC2_touch_layout* gTouch_active_layout = &gTouch_layout;
static tC2_touch_finger gTouch_fingers[C2_TOUCH_MAX_FINGERS];
static int gTouch_enabled = -1; /* -1 = decide lazily */
static int gTouch_ui_w = 640;
static int gTouch_ui_h = 480;
static int gTouch_left;
static int gTouch_right;
static int gTouch_pressed[kC2_touch_pad_pointer];
/* Short taps can start and finish between two polls. CheckToggles needs a
 * rising edge for each selection, even for two quick taps in the same direction. */
static struct {
    tC2_touch_pad pending[C2_TOUCH_MAX_FINGERS];
    int count;
    tC2_touch_pad pulse;
    int releasing;
} gTouch_inventory;
static float gTouch_steer_nx; /* clamped stick offset in pad radii (-1..1), for knob draw */
static int gTouch_menu_pointer_count;

/* Declared in sdl3.c — shared mouse state the engine already polls. */
extern bool gMouseLButtonDown;
extern float gPD_mouse_position_x;
extern float gPD_mouse_position_y;
extern float gCursorPos_LastClick_x;
extern float gCursorPos_LastClick_y;
extern bool gCursorPos_LastClick_Valid;

static int touch_edge_mode(void);

/* A paused race still has the racing flag. Let the menu or replay own its
 * entire screen, including the places where the pedals normally sit. */
static int touch_driving(void) {
    return gProgram_state.racing && !SecondScreen_MenuIsOpen() && !gAction_replay_mode;
}

int SDL3TouchControlsEnabled(void) {
    const char* env;

    if (gTouch_enabled >= 0) {
        return gTouch_enabled;
    }
    env = SDL_getenv("C2_TOUCH_CONTROLS");
    if (env != NULL && env[0] != '\0') {
        gTouch_enabled = SDL_atoi(env) != 0;
        return gTouch_enabled;
    }
    gTouch_enabled = gHost.touch_controls;
    return gTouch_enabled;
}

/* Reset both live contacts and taps that the game has not read yet. */
void SDL3TouchInit(void) {
    C2TouchDefaultLayout(&gTouch_layout);
    gTouch_active_layout = &gTouch_layout;
    memset(gTouch_fingers, 0, sizeof(gTouch_fingers));
    memset(gTouch_pressed, 0, sizeof(gTouch_pressed));
    memset(&gTouch_inventory, 0, sizeof(gTouch_inventory));
    gTouch_left = gTouch_right = 0;
    gTouch_steer_nx = 0.f;
    gTouch_menu_pointer_count = 0;
    gTouch_ui_w = 640;
    gTouch_ui_h = 480;
    (void)SDL3TouchControlsEnabled();
    /* Own finger→pointer mapping so menus get a same-frame click. */
    if (gTouch_enabled) {
        SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    }
}

static tC2_touch_finger* touch_find_finger(SDL_FingerID id, int create) {
    int i;
    int free_slot = -1;

    for (i = 0; i < C2_TOUCH_MAX_FINGERS; i++) {
        if (gTouch_fingers[i].active && gTouch_fingers[i].id == id) {
            return &gTouch_fingers[i];
        }
        if (!gTouch_fingers[i].active && free_slot < 0) {
            free_slot = i;
        }
    }
    if (!create || free_slot < 0) {
        return NULL;
    }
    gTouch_fingers[free_slot].id = id;
    gTouch_fingers[free_slot].active = 1;
    gTouch_fingers[free_slot].pad = kC2_touch_pad_none;
    gTouch_fingers[free_slot].swiped = 0;
    gTouch_fingers[free_slot].x = 0.f;
    gTouch_fingers[free_slot].y = 0.f;
    return &gTouch_fingers[free_slot];
}

static void touch_release_finger(tC2_touch_finger* finger) {
    if (finger == NULL) {
        return;
    }
    if (finger->pad == kC2_touch_pad_pointer && gTouch_menu_pointer_count > 0) {
        gTouch_menu_pointer_count -= 1;
    }
    finger->active = 0;
    finger->pad = kC2_touch_pad_none;
}

/* Map a window-normalised finger into the active layout's space (hit / draw space): the whole window in
 * edge mode, else the 4:3 UI rect. Also selects gTouch_active_layout and its pixel size. */
static void touch_finger_to_ui(float nx, float ny, float* out_ux, float* out_uy) {
    int win_w = 640;
    int win_h = 480;
    int ui_w = 640;
    int ui_h = 480;
    float ux = nx;
    float uy = ny;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSize(g_SDL_Window, &win_w, &win_h);
    }
    if (touch_edge_mode()) {
        C2TouchEdgeLayout(&gTouch_edge_layout, win_w, win_h);
        gTouch_active_layout = &gTouch_edge_layout;
        ui_w = win_w > 0 ? win_w : 1;
        ui_h = win_h > 0 ? win_h : 1;
    } else {
        gTouch_active_layout = &gTouch_layout;
        C2TouchWindowNormToUiNorm(nx, ny, win_w, win_h, &ux, &uy, &ui_w, &ui_h);
    }
    gTouch_ui_w = ui_w;
    gTouch_ui_h = ui_h;
    if (out_ux != NULL) {
        *out_ux = ux;
    }
    if (out_uy != NULL) {
        *out_uy = uy;
    }
}

/* Queue one intentional press, independent of how long the arrow is held. */
static void touch_select(tC2_touch_pad pad) {
    if (gTouch_inventory.count < C2_TOUCH_MAX_FINGERS) {
        gTouch_inventory.pending[gTouch_inventory.count++] = pad;
    }
}

/* Rolling vertically switches between gas and gas + USE. The small gap between
 * the two thresholds prevents repeated firing from jitter on the seam.
 * Sideways strokes on plain gas select one item per excursion from neutral. */
static void touch_throttle(tC2_touch_finger* f) {
    const tC2_touch_button* gas = &gTouch_active_layout->pad[kC2_touch_pad_accel];
    float r = gas->r * (gTouch_ui_w < gTouch_ui_h ? gTouch_ui_w : gTouch_ui_h);
    float up = (gas->y - f->y) * gTouch_ui_h;
    float dx = (f->x - f->start_x) * gTouch_ui_w;
    /* Leave room for a right swipe even if the thumb landed near the bezel. */
    float right = SDL_min(r * .88f, (1.f - f->start_x) * gTouch_ui_w * .8f);

    if (f->pad == kC2_touch_pad_boost) {
        if (up < .82f * r) {
            f->pad = kC2_touch_pad_accel;
            f->start_x = f->x;
            f->swiped = 0;
        }
    } else if (SDL_fabsf(dx) < .36f * r) {
        f->swiped = 0;
    } else if (!f->swiped && up < .85f * r && (dx <= -r * .88f || dx >= right)) {
        touch_select(dx < 0.f ? kC2_touch_pad_inv_prev : kC2_touch_pad_inv_next);
        f->swiped = 1;
    }
    if (!f->swiped && up > 1.18f * r && SDL_fabsf((f->x - gas->x) * gTouch_ui_w) < 1.6f * r) {
        f->pad = kC2_touch_pad_boost;
    }
}

/* Combine active contacts. Steering uses only the horizontal component, so the
 * visible knob stays on its track even when a thumb drifts above or below it. */
static void touch_recompute_state(void) {
    int i;

    memset(gTouch_pressed, 0, sizeof(gTouch_pressed));
    gTouch_left = gTouch_right = 0;
    gTouch_steer_nx = 0.f;
    for (i = 0; i < C2_TOUCH_MAX_FINGERS; i++) {
        const tC2_touch_finger* f = &gTouch_fingers[i];
        if (!f->active || f->pad == kC2_touch_pad_pointer) {
            continue;
        }
        gTouch_pressed[f->pad] = 1;
        if (f->pad == kC2_touch_pad_steer) {
            const tC2_touch_button* stick = &gTouch_active_layout->pad[kC2_touch_pad_steer];
            float dx = (f->x - stick->x) * gTouch_ui_w;
            float r = stick->r * (gTouch_ui_w < gTouch_ui_h ? gTouch_ui_w : gTouch_ui_h);
            C2TouchSteerFromOffset(dx, 0.f, r, gTouch_active_layout->steer_deadzone, &gTouch_left, &gTouch_right);
            gTouch_steer_nx = SDL_clamp(dx / r, -1.f, 1.f);
        }
    }
}

/* Map a normalised finger sample onto the engine mouse globals (window space). */
static void touch_apply_menu_pointer(float nx, float ny, int button_down, int record_click) {
    int win_w = 640;
    int win_h = 480;
    float wx;
    float wy;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSize(g_SDL_Window, &win_w, &win_h);
    }
    C2TouchNormToWindow(nx, ny, win_w, win_h, &wx, &wy);
    gPD_mouse_position_x = wx;
    gPD_mouse_position_y = wy;
    /* Same-frame menu handlers need mouse mode before DoMouseCursor runs. */
    gMouse_in_use = 1;
    if (button_down) {
        gMouseLButtonDown = true;
        if (record_click) {
            gCursorPos_LastClick_x = wx;
            gCursorPos_LastClick_y = wy;
            gCursorPos_LastClick_Valid = true;
        }
    } else {
        /* Only clear the button when no other menu finger is still down. */
        if (gTouch_menu_pointer_count <= 0) {
            gMouseLButtonDown = false;
        }
    }
}

/* Route an SDL touch to one race control or the menu mouse. Return nonzero if consumed. */
int SDL3TouchHandleEvent(const SDL_Event* event) {
    tC2_touch_finger* finger;
    tC2_touch_pad pad;
    float x;
    float y;
    float ux;
    float uy;
    int racing;

    if (event == NULL || !SDL3TouchControlsEnabled()) {
        return 0;
    }

    racing = touch_driving();

    switch (event->type) {
    case SDL_EVENT_FINGER_DOWN:
        x = event->tfinger.x;
        y = event->tfinger.y;
        if (racing) {
            touch_finger_to_ui(x, y, &ux, &uy);
            pad = C2TouchHitTestDrawn(gTouch_active_layout, ux, uy, gTouch_ui_w, gTouch_ui_h);
        } else {
            ux = x;
            uy = y;
            pad = kC2_touch_pad_none;
        }
        if (C2TouchShouldDriveMenuPointer(racing, pad)) {
            finger = touch_find_finger(event->tfinger.fingerID, 1);
            if (finger == NULL) {
                return 0;
            }
            finger->pad = kC2_touch_pad_pointer;
            finger->x = x;
            finger->y = y;
            gTouch_menu_pointer_count += 1;
            touch_apply_menu_pointer(x, y, 1, 1);
            return 1;
        }
        finger = touch_find_finger(event->tfinger.fingerID, 1);
        if (finger == NULL) {
            return 0;
        }
        finger->pad = pad;
        finger->x = ux;
        finger->y = uy;
        finger->start_x = ux;
        finger->swiped = 0;
        if (pad == kC2_touch_pad_inv_prev || pad == kC2_touch_pad_inv_next) {
            touch_select(pad);
        }
        touch_recompute_state();
        return 1;

    case SDL_EVENT_FINGER_MOTION:
        finger = touch_find_finger(event->tfinger.fingerID, 0);
        if (finger == NULL || finger->pad == kC2_touch_pad_none) {
            return 0;
        }
        if (finger->pad == kC2_touch_pad_pointer) {
            finger->x = event->tfinger.x;
            finger->y = event->tfinger.y;
            /* Drag updates cursor while held — sliders / scroll grips need this. */
            touch_apply_menu_pointer(finger->x, finger->y, 1, 0);
            return 1;
        }
        touch_finger_to_ui(event->tfinger.x, event->tfinger.y, &finger->x, &finger->y);
        if (finger->pad == kC2_touch_pad_accel || finger->pad == kC2_touch_pad_boost) {
            touch_throttle(finger);
        }
        touch_recompute_state();
        return 1;

    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED:
        finger = touch_find_finger(event->tfinger.fingerID, 0);
        if (finger == NULL) {
            return 0;
        }
        if (finger->pad == kC2_touch_pad_pointer) {
            /* Release first so button-up sees remaining pointer fingers. */
            touch_release_finger(finger);
            touch_apply_menu_pointer(event->tfinger.x, event->tfinger.y, 0, 0);
        } else {
            touch_release_finger(finger);
        }
        touch_recompute_state();
        return 1;

    default:
        return 0;
    }
}

static void touch_press_code(int* pKeys, int pMark, int code) {
    if (pKeys == NULL || code < 0 || code >= 151) {
        return;
    }
    pKeys[code] = pMark;
}

/* PollKeys numbers reads from one after each CyclePollKeys. Keep a press for
 * that whole cycle, then allow one released cycle before the next rising edge. */
static void touch_poll_inventory(int mark) {
    if (mark == 1) {
        gTouch_inventory.releasing = gTouch_inventory.pulse != kC2_touch_pad_none;
        gTouch_inventory.pulse = kC2_touch_pad_none;
    }
    if (!gTouch_inventory.releasing && !gTouch_inventory.pulse && gTouch_inventory.count) {
        gTouch_inventory.pulse = gTouch_inventory.pending[0];
        --gTouch_inventory.count;
        memmove(gTouch_inventory.pending, gTouch_inventory.pending + 1,
            gTouch_inventory.count * sizeof(gTouch_inventory.pending[0]));
    }
}

/* Merge touch with the physical keys already present for poll pMark. */
void SDL3TouchApplyKeys(int* pKeys, int pMark) {
    int i;

    if (pKeys == NULL || !SDL3TouchControlsEnabled()) {
        return;
    }
    if (!touch_driving()) {
        /* Do not resume a held throttle or a buffered selection after returning from a menu. */
        for (i = 0; i < C2_TOUCH_MAX_FINGERS; ++i) {
            if (gTouch_fingers[i].active && gTouch_fingers[i].pad != kC2_touch_pad_pointer) {
                touch_release_finger(&gTouch_fingers[i]);
            }
        }
        memset(&gTouch_inventory, 0, sizeof(gTouch_inventory));
        touch_recompute_state();
        return;
    }
    touch_poll_inventory(pMark);
    if (gTouch_left) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_LEFT]);
    }
    if (gTouch_right) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_RIGHT]);
    }
    for (i = kC2_touch_pad_accel; i < kC2_touch_pad_pointer; ++i) {
        int codes[2];
        int n = 2;
        int j;
        if (i == kC2_touch_pad_inv_prev || i == kC2_touch_pad_inv_next) {
            if ((tC2_touch_pad)i != gTouch_inventory.pulse) {
                continue;
            }
        } else if (!gTouch_pressed[i]) {
            continue;
        }
        C2TouchCodesForPad((tC2_touch_pad)i, gKey_mapping, (int)SDL_arraysize(gKey_mapping), codes, &n);
        for (j = 0; j < n; ++j) {
            touch_press_code(pKeys, pMark, codes[j]);
        }
    }
}

/* The CPU overlay and the GPU sprites sample exactly the same artwork. */
static tC2_touch_pixel* gTouch_atlas;

/* Build once on the first frame needing controls. Allocation failure must
 * leave the default layout usable for input. */
static int touch_prepare_atlas(void) {
    if (!gTouch_atlas) {
        gTouch_atlas = SDL_malloc(sizeof(*gTouch_atlas) * C2_TOUCH_WIDTH * C2_TOUCH_HEIGHT);
        if (!gTouch_atlas) {
            return 0;
        }
        C2TouchPaintAtlas(gTouch_atlas);
    }
    return 1;
}

/* The renderer decides whether screen space sprites are available. */
static int touch_edge_mode(void) {
    static int env_on = -1;
    if (env_on < 0) {
        const char* e = SDL_getenv("C2_TOUCH_EDGE");
        env_on = (e == NULL || e[0] == '\0') ? 1 : SDL_atoi(e) != 0;
    }
    return env_on && touch_prepare_atlas()
        && carpocalypse2_ScreenSpriteAtlas(gTouch_atlas, C2_TOUCH_WIDTH, C2_TOUCH_HEIGHT);
}

/* Scale a tile into the CPU HUD. Ordered coverage keeps the scene visible
 * through the colour-keyed 16-bit overlay without reading back the GPU. */
static void touch_blit(br_pixelmap* pm, int tile, int cx, int cy, int half) {
    static const unsigned char threshold[2][2] = { { 32, 160 }, { 224, 96 } };
    const tC2_touch_pixel* src = gTouch_atlas +
        (tile / C2_TOUCH_COLS * C2_TOUCH_WIDTH + tile % C2_TOUCH_COLS) * C2_TOUCH_TILE;
    int x, y;
    int size = 2 * half;

    for (y = 0; y < size; ++y) {
        int py = cy - half + y;
        const tC2_touch_pixel* line = src + ((2*y + 1) * C2_TOUCH_TILE / (size * 2)) * C2_TOUCH_WIDTH;
        br_uint_16* row;
        if (py < 0 || py >= pm->height) {
            continue;
        }
        row = (br_uint_16*)((char*)pm->pixels + py * pm->row_bytes);
        for (x = 0; x < size; ++x) {
            int px = cx - half + x;
            const tC2_touch_pixel* c = &line[(2*x + 1) * C2_TOUCH_TILE / (size * 2)];
            if (px >= 0 && px < pm->width && c->a > threshold[py & 1][px & 1]) {
                row[px] = pm->type == BR_PMT_RGB_555
                    ? (br_uint_16)((c->r >> 3) << 10 | (c->g >> 3) << 5 | (c->b >> 3))
                    : (br_uint_16)((c->r >> 3) << 11 | (c->g >> 2) << 5 | (c->b >> 3));
            }
        }
    }
}

/* Draw the tile centred on a pad in pixels of the window (pm == NULL) or HUD. */
static void touch_draw_tile(br_pixelmap* pm, int w, int h, int tile, float x, float y, float radius) {
    float half = radius * (.5f * C2_TOUCH_TILE / C2_TOUCH_RADIUS);

    if (pm) {
        touch_blit(pm, tile, (int)(x + .5f), (int)(y + .5f), (int)(half + .5f));
    } else {
        float u = (float)(tile % C2_TOUCH_COLS) / C2_TOUCH_COLS;
        float v = (float)(tile / C2_TOUCH_COLS) / C2_TOUCH_ROWS;
        carpocalypse2_ScreenSprite((x - half) / w, (y - half) / h, (x + half) / w, (y + half) / h,
            u, v, u + 1.f / C2_TOUCH_COLS, v + 1.f / C2_TOUCH_ROWS);
    }
}

/* One layout pass for both render paths. While boosting, light both throttle
 * halves so the thumb cannot hide the fact that gas is still engaged. */
void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    const tC2_touch_layout* layout = &gTouch_layout;
    int w, h, i;
    if (!back_screen || !back_screen->pixels || !SDL3TouchControlsEnabled() || !touch_driving()) {
        return;
    }
    if (touch_edge_mode()) {
        w = 640;
        h = 480;
        if (g_SDL_Window) {
            SDL_GetWindowSize(g_SDL_Window, &w, &h);
        }
        C2TouchEdgeLayout(&gTouch_edge_layout, w, h);
        layout = &gTouch_edge_layout;
        back_screen = NULL;
    } else {
        if ((back_screen->type != BR_PMT_RGB_565 && back_screen->type != BR_PMT_RGB_555) || !touch_prepare_atlas()) {
            return;
        }
        w = back_screen->width;
        h = back_screen->height;
    }
    if (w <= 0 || h <= 0) {
        return;
    }
    for (i = kC2_touch_pad_steer; i < kC2_touch_pad_pointer; ++i) {
        const tC2_touch_button* b = &layout->pad[i];
        float x = b->x * w, y = b->y * h, r = b->r * (w < h ? w : h);
        int down = gTouch_pressed[i] || (tC2_touch_pad)i == gTouch_inventory.pulse
            || (i == kC2_touch_pad_accel && gTouch_pressed[kC2_touch_pad_boost]);
        touch_draw_tile(back_screen, w, h, 2*i + down, x, y, r);
        if (i == kC2_touch_pad_steer) {
            touch_draw_tile(back_screen, w, h, down, x + gTouch_steer_nx * r * .60f, y, .34f * r);
        }
    }
}
