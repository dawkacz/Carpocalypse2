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
 * KEYMAP_*.TXT assigns to steer / accel / brake / reverse / repair / reset
 * (recover) / camera / pause. PDSetKeyArray merges the virtual presses after
 * reading the real keyboard.
 *
 * Pad layout lives in the 4:3 UI presentation rect (pillarboxed under
 * C2_WIDESCREEN). SDL finger samples are window-normalised, so hit-testing
 * maps them through C2TouchWindowNormToUiNorm and compares circles in the
 * same pixel space the overlay draws.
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
    float x; /* UI-normalised (race) or window-normalised (menu pointer) */
    float y;
    float start_y;
    int active;
} tC2_touch_finger;

static tC2_touch_layout gTouch_layout;
static tC2_touch_finger gTouch_fingers[C2_TOUCH_MAX_FINGERS];
static int gTouch_enabled = -1; /* -1 = decide lazily */
static int gTouch_ui_w = 640;
static int gTouch_ui_h = 480;
static int gTouch_left;
static int gTouch_right;
static int gTouch_accel;
static int gTouch_brake;
static int gTouch_reverse;
static int gTouch_camera;
static int gTouch_pause;
static int gTouch_repair;
static int gTouch_reset;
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
    gTouch_reverse = gTouch_camera = gTouch_pause = 0;
    gTouch_repair = gTouch_reset = 0;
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

/* Map a window-normalised finger into the 4:3 UI rect (overlay / hit space). */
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
    C2TouchWindowNormToUiNorm(nx, ny, win_w, win_h, &ux, &uy, &ui_w, &ui_h);
    gTouch_ui_w = ui_w;
    gTouch_ui_h = ui_h;
    if (out_ux != NULL) {
        *out_ux = ux;
    }
    if (out_uy != NULL) {
        *out_uy = uy;
    }
}

/* Recompute button/stick state from the active finger set. */
static void touch_recompute_state(void) {
    int i;

    gTouch_left = gTouch_right = gTouch_accel = gTouch_brake = 0;
    gTouch_reverse = gTouch_camera = gTouch_pause = 0;
    gTouch_repair = gTouch_reset = 0;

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
        case kC2_touch_pad_reverse:
            gTouch_reverse = 1;
            break;
        case kC2_touch_pad_camera:
            gTouch_camera = 1;
            break;
        case kC2_touch_pad_pause:
            gTouch_pause = 1;
            break;
        case kC2_touch_pad_repair:
            gTouch_repair = 1;
            break;
        case kC2_touch_pad_reset:
            gTouch_reset = 1;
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
    float ux;
    float uy;
    int racing;

    if (event == NULL || !SDL3TouchControlsEnabled()) {
        return 0;
    }

    racing = gProgram_state.racing != 0;

    switch (event->type) {
    case SDL_EVENT_FINGER_DOWN:
        x = event->tfinger.x;
        y = event->tfinger.y;
        if (racing) {
            touch_finger_to_ui(x, y, &ux, &uy);
            pad = C2TouchHitTestDrawn(&gTouch_layout, ux, uy, gTouch_ui_w, gTouch_ui_h);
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
        finger->x = ux;
        finger->y = uy;
        finger->start_y = uy;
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

static void touch_press_codes(int* pKeys, int pMark, const int* codes, int n) {
    int i;

    for (i = 0; i < n; i++) {
        touch_press_code(pKeys, pMark, codes[i]);
    }
}

void SDL3TouchApplyKeys(int* pKeys, int pMark) {
    int codes[8];
    int n;
    int gear;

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
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_brake) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_brake, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_reverse) {
        /*
         * Gear-aware reverse: DEC (no handbrake) engages R from N/1st via
         * CalcEngineForce; once gear < 0, throttle with ACCEL so holding the
         * pad drives backward instead of flipping back to forward.
         */
        gear = gProgram_state.current_car.gear;
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchReverseDriveCodes(gear, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_camera) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_camera, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_pause) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_pause, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_repair) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_repair, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_reset) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_reset, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
}

/* Plot a hollow circle into a 16-bit RGB565 (or similar) back buffer.
 * Midpoint ring: O(radius) writes instead of a full r^2 scan (matters with
 * more race pads on the Android CPU overlay path). */
static void touch_plot_circle(br_pixelmap* pm, int cx, int cy, int radius, br_uint_16 colour) {
    int x;
    int y;
    int err;
    int thickness;

    if (pm == NULL || pm->pixels == NULL || radius <= 0) {
        return;
    }
    thickness = radius > 2 ? 2 : 1;

    /* Draw `thickness` concentric midpoint circles. */
    for (; thickness > 0; thickness--, radius--) {
        if (radius <= 0) {
            break;
        }
        x = radius;
        y = 0;
        err = 1 - x;
        while (x >= y) {
            int pts[8][2];
            int i;

            pts[0][0] = cx + x;
            pts[0][1] = cy + y;
            pts[1][0] = cx + y;
            pts[1][1] = cy + x;
            pts[2][0] = cx - y;
            pts[2][1] = cy + x;
            pts[3][0] = cx - x;
            pts[3][1] = cy + y;
            pts[4][0] = cx - x;
            pts[4][1] = cy - y;
            pts[5][0] = cx - y;
            pts[5][1] = cy - x;
            pts[6][0] = cx + y;
            pts[6][1] = cy - x;
            pts[7][0] = cx + x;
            pts[7][1] = cy - y;
            for (i = 0; i < 8; i++) {
                int px = pts[i][0];
                int py = pts[i][1];
                br_uint_16* row;
                if (px < 0 || py < 0 || px >= pm->width || py >= pm->height) {
                    continue;
                }
                row = (br_uint_16*)((char*)pm->pixels + py * pm->row_bytes);
                row[px] = colour;
            }
            y++;
            if (err < 0) {
                err += 2 * y + 1;
            } else {
                x--;
                err += 2 * (y - x) + 1;
            }
        }
    }
}

void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    int w;
    int h;
    int min_s;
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
    min_s = (w < h) ? w : h;

#define C2_TOUCH_DRAW_PAD(cx, cy, r, pressed) \
    touch_plot_circle(back_screen, (int)((cx) * (float)w), (int)((cy) * (float)h), \
        (int)((r) * (float)min_s), (pressed) ? active : outline)

    C2_TOUCH_DRAW_PAD(gTouch_layout.steer_cx, gTouch_layout.steer_cy, gTouch_layout.steer_r,
        gTouch_left || gTouch_right);
    C2_TOUCH_DRAW_PAD(gTouch_layout.accel_cx, gTouch_layout.accel_cy, gTouch_layout.accel_r, gTouch_accel);
    C2_TOUCH_DRAW_PAD(gTouch_layout.brake_cx, gTouch_layout.brake_cy, gTouch_layout.brake_r, gTouch_brake);
    C2_TOUCH_DRAW_PAD(gTouch_layout.reverse_cx, gTouch_layout.reverse_cy, gTouch_layout.reverse_r,
        gTouch_reverse);
    C2_TOUCH_DRAW_PAD(gTouch_layout.camera_cx, gTouch_layout.camera_cy, gTouch_layout.camera_r, gTouch_camera);
    C2_TOUCH_DRAW_PAD(gTouch_layout.pause_cx, gTouch_layout.pause_cy, gTouch_layout.pause_r, gTouch_pause);
    C2_TOUCH_DRAW_PAD(gTouch_layout.repair_cx, gTouch_layout.repair_cy, gTouch_layout.repair_r, gTouch_repair);
    C2_TOUCH_DRAW_PAD(gTouch_layout.reset_cx, gTouch_layout.reset_cy, gTouch_layout.reset_r, gTouch_reset);

#undef C2_TOUCH_DRAW_PAD
}
