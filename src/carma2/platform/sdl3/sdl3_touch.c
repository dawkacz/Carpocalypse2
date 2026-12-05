#include "sdl3_touch.h"

#include "sdl3.h"

#include "globvars.h"
#include "graphics.h"
#include "input.h"

#include <string.h>

/*
 * Virtual on-screen controls for touch devices.
 *
 * Race: fingers on the edge pads press the same gKey_array slots that
 * KEYMAP_*.TXT assigns to steer / accel / brake / camera / pause.
 * PDSetKeyArray merges the virtual presses after reading the real keyboard.
 *
 * Menus / front-end: fingers that are not on race pads map onto the existing
 * mouse position + left-button path (GetMousePosition / EitherMouseButtonDown
 * / PDMouseButtons). gMouse_in_use is set immediately so the same frame can
 * activate a menu item — SDL's delayed DoMouseCursor path is too late for a
 * tap. SDL_HINT_TOUCH_MOUSE_EVENTS is turned off while this layer is enabled
 * so we do not double-fire synthetic mouse events.
 */

#define C2_TOUCH_MAX_FINGERS 8

typedef struct tC2_touch_finger {
    SDL_FingerID id;
    tC2_touch_pad pad;
    float x;
    float y;
    float start_y;
    int active;
} tC2_touch_finger;

static tC2_touch_layout gTouch_layout;
static tC2_touch_finger gTouch_fingers[C2_TOUCH_MAX_FINGERS];
static int gTouch_enabled = -1; /* -1 = decide lazily */
static int gTouch_left;
static int gTouch_right;
static int gTouch_accel;
static int gTouch_brake;
static int gTouch_camera;
static int gTouch_pause;
static int gTouch_menu_pointer_count;

/* Declared in sdl3.c — shared mouse state the engine already polls. */
extern bool gMouseLButtonDown;
extern float gPD_mouse_position_x;
extern float gPD_mouse_position_y;
extern float gCursorPos_LastClick_x;
extern float gCursorPos_LastClick_y;
extern bool gCursorPos_LastClick_Valid;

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
#if defined(SDL_PLATFORM_ANDROID)
    gTouch_enabled = 1;
#else
    gTouch_enabled = 0;
#endif
    return gTouch_enabled;
}

void SDL3TouchInit(void) {
    C2TouchDefaultLayout(&gTouch_layout);
    memset(gTouch_fingers, 0, sizeof(gTouch_fingers));
    gTouch_left = gTouch_right = gTouch_accel = gTouch_brake = 0;
    gTouch_camera = gTouch_pause = 0;
    gTouch_menu_pointer_count = 0;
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
    gTouch_fingers[free_slot].x = 0.f;
    gTouch_fingers[free_slot].y = 0.f;
    gTouch_fingers[free_slot].start_y = 0.f;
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

/* Recompute button/stick state from the active finger set. */
static void touch_recompute_state(void) {
    int i;

    gTouch_left = gTouch_right = gTouch_accel = gTouch_brake = 0;
    gTouch_camera = gTouch_pause = 0;

    for (i = 0; i < C2_TOUCH_MAX_FINGERS; i++) {
        tC2_touch_finger* f = &gTouch_fingers[i];
        if (!f->active) {
            continue;
        }
        switch (f->pad) {
        case kC2_touch_pad_steer:
            C2TouchSteerFromOffset(f->x - gTouch_layout.steer_cx, f->y - gTouch_layout.steer_cy,
                gTouch_layout.steer_r, gTouch_layout.steer_deadzone, &gTouch_left, &gTouch_right);
            break;
        case kC2_touch_pad_accel:
            gTouch_accel = 1;
            break;
        case kC2_touch_pad_brake:
            gTouch_brake = 1;
            break;
        case kC2_touch_pad_camera:
            gTouch_camera = 1;
            break;
        case kC2_touch_pad_pause:
            gTouch_pause = 1;
            break;
        default:
            break;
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

int SDL3TouchHandleEvent(const SDL_Event* event) {
    tC2_touch_finger* finger;
    tC2_touch_pad pad;
    float x;
    float y;
    int racing;

    if (event == NULL || !SDL3TouchControlsEnabled()) {
        return 0;
    }

    racing = gProgram_state.racing != 0;

    switch (event->type) {
    case SDL_EVENT_FINGER_DOWN:
        x = event->tfinger.x;
        y = event->tfinger.y;
        pad = C2TouchHitTest(&gTouch_layout, x, y);
        if (C2TouchShouldDriveMenuPointer(racing, pad)) {
            finger = touch_find_finger(event->tfinger.fingerID, 1);
            if (finger == NULL) {
                return 0;
            }
            finger->pad = kC2_touch_pad_pointer;
            finger->x = x;
            finger->y = y;
            finger->start_y = y;
            gTouch_menu_pointer_count += 1;
            touch_apply_menu_pointer(x, y, 1, 1);
            return 1;
        }
        if (pad == kC2_touch_pad_none) {
            return 0;
        }
        finger = touch_find_finger(event->tfinger.fingerID, 1);
        if (finger == NULL) {
            return 0;
        }
        finger->pad = pad;
        finger->x = x;
        finger->y = y;
        finger->start_y = y;
        touch_recompute_state();
        return 1;

    case SDL_EVENT_FINGER_MOTION:
        finger = touch_find_finger(event->tfinger.fingerID, 0);
        if (finger == NULL || finger->pad == kC2_touch_pad_none) {
            return 0;
        }
        finger->x = event->tfinger.x;
        finger->y = event->tfinger.y;
        if (finger->pad == kC2_touch_pad_pointer) {
            /* Drag updates cursor while held — sliders / scroll grips need this. */
            touch_apply_menu_pointer(finger->x, finger->y, 1, 0);
            return 1;
        }
        /* Stick tracks the finger; buttons stay latched to their original pad. */
        if (finger->pad == kC2_touch_pad_steer) {
            touch_recompute_state();
        }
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

void SDL3TouchApplyKeys(int* pKeys, int pMark) {
    int codes[8];
    int n;
    int i;

    if (pKeys == NULL || !SDL3TouchControlsEnabled()) {
        return;
    }
    /* Only inject while a race is up so menus keep the pointer path. */
    if (!gProgram_state.racing) {
        return;
    }

    if (gTouch_left) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_LEFT]);
    }
    if (gTouch_right) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_RIGHT]);
    }
    if (gTouch_accel) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_accel, gKey_mapping, 77, codes, &n);
        for (i = 0; i < n; i++) {
            touch_press_code(pKeys, pMark, codes[i]);
        }
    }
    if (gTouch_brake) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_brake, gKey_mapping, 77, codes, &n);
        for (i = 0; i < n; i++) {
            touch_press_code(pKeys, pMark, codes[i]);
        }
    }
    if (gTouch_camera) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_camera, gKey_mapping, 77, codes, &n);
        for (i = 0; i < n; i++) {
            touch_press_code(pKeys, pMark, codes[i]);
        }
    }
    if (gTouch_pause) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_pause, gKey_mapping, 77, codes, &n);
        for (i = 0; i < n; i++) {
            touch_press_code(pKeys, pMark, codes[i]);
        }
    }
}

/* Plot a hollow circle into a 16-bit RGB565 (or similar) back buffer. */
static void touch_plot_circle(br_pixelmap* pm, int cx, int cy, int radius, br_uint_16 colour) {
    int x;
    int y;
    int r2;
    int thickness2;

    if (pm == NULL || pm->pixels == NULL || radius <= 0) {
        return;
    }
    r2 = radius * radius;
    thickness2 = (radius - 2) * (radius - 2);
    if (thickness2 < 0) {
        thickness2 = 0;
    }
    for (y = -radius; y <= radius; y++) {
        int py = cy + y;
        if (py < 0 || py >= pm->height) {
            continue;
        }
        for (x = -radius; x <= radius; x++) {
            int d2 = x * x + y * y;
            int px;
            br_uint_16* row;
            if (d2 > r2 || d2 < thickness2) {
                continue;
            }
            px = cx + x;
            if (px < 0 || px >= pm->width) {
                continue;
            }
            row = (br_uint_16*)((char*)pm->pixels + py * pm->row_bytes);
            row[px] = colour;
        }
    }
}

void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    int w;
    int h;
    /* Soft cyan-ish outline in RGB565 (rrrrrggggggbbbbb approx). */
    const br_uint_16 outline = (br_uint_16)((0x4 << 11) | (0x2E << 5) | 0x1A);
    const br_uint_16 active = (br_uint_16)((0x1F << 11) | (0x3F << 5) | 0x1F);

    if (back_screen == NULL || back_screen->pixels == NULL || !SDL3TouchControlsEnabled()) {
        return;
    }
    if (!gProgram_state.racing) {
        return;
    }
    /* Only draw into 16-bit pixelmaps (software + GPU CPU overlay). */
    if (back_screen->type != BR_PMT_RGB_565 && back_screen->type != BR_PMT_RGB_555) {
        return;
    }

    w = back_screen->width;
    h = back_screen->height;
    if (w <= 0 || h <= 0) {
        return;
    }

#define C2_TOUCH_DRAW_PAD(cx, cy, r, pressed) \
    touch_plot_circle(back_screen, (int)((cx) * (float)w), (int)((cy) * (float)h), \
        (int)((r) * (float)((w < h) ? w : h)), (pressed) ? active : outline)

    C2_TOUCH_DRAW_PAD(gTouch_layout.steer_cx, gTouch_layout.steer_cy, gTouch_layout.steer_r,
        gTouch_left || gTouch_right);
    C2_TOUCH_DRAW_PAD(gTouch_layout.accel_cx, gTouch_layout.accel_cy, gTouch_layout.accel_r, gTouch_accel);
    C2_TOUCH_DRAW_PAD(gTouch_layout.brake_cx, gTouch_layout.brake_cy, gTouch_layout.brake_r, gTouch_brake);
    C2_TOUCH_DRAW_PAD(gTouch_layout.camera_cx, gTouch_layout.camera_cy, gTouch_layout.camera_r, gTouch_camera);
    C2_TOUCH_DRAW_PAD(gTouch_layout.pause_cx, gTouch_layout.pause_cy, gTouch_layout.pause_r, gTouch_pause);

#undef C2_TOUCH_DRAW_PAD
}
