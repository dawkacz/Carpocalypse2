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
static float gTouch_steer_nx; /* clamped stick offset in pad radii (-1..1), for knob draw */
static float gTouch_steer_ny;
static int gTouch_steer_active;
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
    gTouch_steer_nx = gTouch_steer_ny = 0.f;
    gTouch_steer_active = 0;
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
    gTouch_steer_nx = gTouch_steer_ny = 0.f;
    gTouch_steer_active = 0;

    for (i = 0; i < C2_TOUCH_MAX_FINGERS; i++) {
        tC2_touch_finger* f = &gTouch_fingers[i];
        if (!f->active) {
            continue;
        }
        switch (f->pad) {
        case kC2_touch_pad_steer: {
            float dx = f->x - gTouch_layout.steer_cx;
            float dy = f->y - gTouch_layout.steer_cy;
            float r = gTouch_layout.steer_r;
            C2TouchSteerFromOffset(dx, dy, r, gTouch_layout.steer_deadzone, &gTouch_left, &gTouch_right);
            gTouch_steer_active = 1;
            if (r > 0.f) {
                gTouch_steer_nx = dx / r;
                gTouch_steer_ny = dy / r;
                if (gTouch_steer_nx > 1.f) {
                    gTouch_steer_nx = 1.f;
                } else if (gTouch_steer_nx < -1.f) {
                    gTouch_steer_nx = -1.f;
                }
                if (gTouch_steer_ny > 1.f) {
                    gTouch_steer_ny = 1.f;
                } else if (gTouch_steer_ny < -1.f) {
                    gTouch_steer_ny = -1.f;
                }
            }
            break;
        }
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

/*
 * Race pad overlay graphics (16-bit CPU buffer / GPU overlay).
 *
 * The compositor treats magenta BR_COLOUR_565(31,0,31) as transparent and
 * every other RGB565 sample as opaque, so "soft" fills use checkerboard
 * dithering to let the scene show through. Icons are tiny bitmaps — no font
 * dependency. Avoid the magenta key colour for any pad ink.
 */

typedef enum tC2_touch_icon {
    kC2_touch_icon_none = 0,
    kC2_touch_icon_accel,
    kC2_touch_icon_brake,
    kC2_touch_icon_reverse,
    kC2_touch_icon_repair,
    kC2_touch_icon_reset,
    kC2_touch_icon_camera,
    kC2_touch_icon_pause,
    kC2_touch_icon_steer
} tC2_touch_icon;

static br_uint_16 touch_rgb565(int r8, int g8, int b8) {
    return (br_uint_16)(((r8 >> 3) << 11) | ((g8 >> 2) << 5) | (b8 >> 3));
}

static void touch_put(br_pixelmap* pm, int x, int y, br_uint_16 colour) {
    br_uint_16* row;

    if (pm == NULL || pm->pixels == NULL || x < 0 || y < 0 || x >= pm->width || y >= pm->height) {
        return;
    }
    row = (br_uint_16*)((char*)pm->pixels + y * pm->row_bytes);
    row[x] = colour;
}

/* Midpoint ring; thickness is concentric rings (usually 1–2). */
static void touch_ring(br_pixelmap* pm, int cx, int cy, int radius, int thickness, br_uint_16 colour) {
    int t;

    if (pm == NULL || radius <= 0) {
        return;
    }
    if (thickness < 1) {
        thickness = 1;
    }
    for (t = 0; t < thickness; t++) {
        int r = radius - t;
        int x;
        int y;
        int err;

        if (r <= 0) {
            break;
        }
        x = r;
        y = 0;
        err = 1 - x;
        while (x >= y) {
            touch_put(pm, cx + x, cy + y, colour);
            touch_put(pm, cx + y, cy + x, colour);
            touch_put(pm, cx - y, cy + x, colour);
            touch_put(pm, cx - x, cy + y, colour);
            touch_put(pm, cx - x, cy - y, colour);
            touch_put(pm, cx - y, cy - x, colour);
            touch_put(pm, cx + y, cy - x, colour);
            touch_put(pm, cx + x, cy - y, colour);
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

/* Checkerboard disc fill — ~50% coverage so the race stays visible underneath. */
static void touch_fill_dither(br_pixelmap* pm, int cx, int cy, int radius, br_uint_16 colour) {
    int y;
    int r2;

    if (pm == NULL || radius <= 0) {
        return;
    }
    r2 = radius * radius;
    for (y = -radius; y <= radius; y++) {
        int x;
        int yy = y * y;
        int py = cy + y;
        if (py < 0 || py >= pm->height) {
            continue;
        }
        for (x = -radius; x <= radius; x++) {
            int px;
            if (x * x + yy > r2) {
                continue;
            }
            px = cx + x;
            if (((px + py) & 1) != 0) {
                continue;
            }
            touch_put(pm, px, py, colour);
        }
    }
}

/*
 * 7x7 icon bitmaps (MSB = left). Drawn centred on the pad. Carmageddon-ish
 * glyph shapes, not text — readable at small radii on a phone.
 */
static const unsigned char gTouch_icon_accel[7] = {
    0x08, 0x1c, 0x3e, 0x08, 0x08, 0x08, 0x00
};
static const unsigned char gTouch_icon_brake[7] = {
    0x00, 0x08, 0x08, 0x08, 0x3e, 0x1c, 0x08
};
static const unsigned char gTouch_icon_reverse[7] = {
    0x1e, 0x11, 0x11, 0x1e, 0x14, 0x12, 0x11
};
static const unsigned char gTouch_icon_repair[7] = {
    0x08, 0x08, 0x3e, 0x08, 0x08, 0x14, 0x22
};
static const unsigned char gTouch_icon_reset[7] = {
    0x0e, 0x11, 0x20, 0x20, 0x11, 0x0a, 0x04
};
static const unsigned char gTouch_icon_camera[7] = {
    0x04, 0x1f, 0x15, 0x15, 0x1f, 0x00, 0x00
};
static const unsigned char gTouch_icon_pause[7] = {
    0x00, 0x12, 0x12, 0x12, 0x12, 0x12, 0x00
};
static const unsigned char gTouch_icon_steer[7] = {
    0x00, 0x12, 0x2a, 0x7f, 0x2a, 0x12, 0x00
};

static const unsigned char* touch_icon_bits(tC2_touch_icon icon) {
    switch (icon) {
    case kC2_touch_icon_accel:
        return gTouch_icon_accel;
    case kC2_touch_icon_brake:
        return gTouch_icon_brake;
    case kC2_touch_icon_reverse:
        return gTouch_icon_reverse;
    case kC2_touch_icon_repair:
        return gTouch_icon_repair;
    case kC2_touch_icon_reset:
        return gTouch_icon_reset;
    case kC2_touch_icon_camera:
        return gTouch_icon_camera;
    case kC2_touch_icon_pause:
        return gTouch_icon_pause;
    case kC2_touch_icon_steer:
        return gTouch_icon_steer;
    default:
        return NULL;
    }
}

static void touch_blit_icon(br_pixelmap* pm, int cx, int cy, int scale, tC2_touch_icon icon,
    br_uint_16 colour) {
    const unsigned char* rows;
    int row;
    int col;
    int ox;
    int oy;

    rows = touch_icon_bits(icon);
    if (rows == NULL || scale < 1) {
        return;
    }
    ox = cx - (7 * scale) / 2;
    oy = cy - (7 * scale) / 2;
    for (row = 0; row < 7; row++) {
        unsigned char bits = rows[row];
        for (col = 0; col < 7; col++) {
            int px;
            int py;
            int sx;
            int sy;
            if ((bits & (1u << (6 - col))) == 0) {
                continue;
            }
            for (sy = 0; sy < scale; sy++) {
                for (sx = 0; sx < scale; sx++) {
                    px = ox + col * scale + sx;
                    py = oy + row * scale + sy;
                    touch_put(pm, px, py, colour);
                }
            }
        }
    }
}

static void touch_draw_pad(br_pixelmap* pm, int cx, int cy, int radius, int pressed,
    br_uint_16 rim, br_uint_16 fill, br_uint_16 ink, tC2_touch_icon icon) {
    int inner;
    int icon_scale;

    if (pm == NULL || radius < 4) {
        return;
    }
    touch_fill_dither(pm, cx, cy, radius - 1, pressed ? ink : fill);
    touch_ring(pm, cx, cy, radius, 2, pressed ? ink : rim);
    inner = radius - 4;
    if (inner > 3) {
        touch_ring(pm, cx, cy, inner, 1, pressed ? rim : touch_rgb565(40, 40, 40));
    }
    icon_scale = radius / 10;
    if (icon_scale < 1) {
        icon_scale = 1;
    }
    if (icon_scale > 3) {
        icon_scale = 3;
    }
    touch_blit_icon(pm, cx, cy, icon_scale, icon, pressed ? touch_rgb565(255, 255, 240) : ink);
}

void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    int w;
    int h;
    int min_s;
    /* Carmageddon-ish palette: toxic lime / blood / amber / steel — not purple. */
    const br_uint_16 steel_rim = touch_rgb565(180, 200, 210);
    const br_uint_16 steel_fill = touch_rgb565(30, 45, 55);
    const br_uint_16 steel_ink = touch_rgb565(210, 230, 240);
    const br_uint_16 lime_rim = touch_rgb565(120, 220, 40);
    const br_uint_16 lime_fill = touch_rgb565(20, 50, 10);
    const br_uint_16 lime_ink = touch_rgb565(180, 255, 60);
    const br_uint_16 blood_rim = touch_rgb565(220, 40, 40);
    const br_uint_16 blood_fill = touch_rgb565(50, 10, 10);
    const br_uint_16 blood_ink = touch_rgb565(255, 70, 50);
    const br_uint_16 amber_rim = touch_rgb565(240, 170, 30);
    const br_uint_16 amber_fill = touch_rgb565(50, 35, 5);
    const br_uint_16 amber_ink = touch_rgb565(255, 200, 60);
    const br_uint_16 teal_rim = touch_rgb565(40, 190, 180);
    const br_uint_16 teal_fill = touch_rgb565(10, 40, 40);
    const br_uint_16 teal_ink = touch_rgb565(80, 240, 220);
    const br_uint_16 ivory_rim = touch_rgb565(220, 210, 180);
    const br_uint_16 ivory_fill = touch_rgb565(40, 35, 25);
    const br_uint_16 ivory_ink = touch_rgb565(255, 245, 210);
    int steer_cx;
    int steer_cy;
    int steer_r;
    int knob_r;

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

#define C2_TOUCH_PX(cx, cy, r) \
    (int)((cx) * (float)w), (int)((cy) * (float)h), (int)((r) * (float)min_s)

    steer_cx = (int)(gTouch_layout.steer_cx * (float)w);
    steer_cy = (int)(gTouch_layout.steer_cy * (float)h);
    steer_r = (int)(gTouch_layout.steer_r * (float)min_s);
    touch_draw_pad(back_screen, steer_cx, steer_cy, steer_r,
        gTouch_steer_active || gTouch_left || gTouch_right,
        steel_rim, steel_fill, steel_ink, kC2_touch_icon_steer);
    /* Moving stick knob tracks the finger (clamped inside the rim). */
    knob_r = steer_r / 4;
    if (knob_r < 4) {
        knob_r = 4;
    }
    {
        float knx = gTouch_steer_active ? gTouch_steer_nx : 0.f;
        float kny = gTouch_steer_active ? gTouch_steer_ny : 0.f;
        int kx = steer_cx + (int)(knx * (float)(steer_r - knob_r - 2));
        int ky = steer_cy + (int)(kny * (float)(steer_r - knob_r - 2));
        touch_fill_dither(back_screen, kx, ky, knob_r,
            (gTouch_left || gTouch_right) ? amber_ink : steel_ink);
        touch_ring(back_screen, kx, ky, knob_r, 2,
            (gTouch_left || gTouch_right) ? amber_rim : steel_rim);
    }

    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.accel_cx, gTouch_layout.accel_cy,
        gTouch_layout.accel_r), gTouch_accel, lime_rim, lime_fill, lime_ink, kC2_touch_icon_accel);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.brake_cx, gTouch_layout.brake_cy,
        gTouch_layout.brake_r), gTouch_brake, blood_rim, blood_fill, blood_ink, kC2_touch_icon_brake);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.reverse_cx, gTouch_layout.reverse_cy,
        gTouch_layout.reverse_r), gTouch_reverse, amber_rim, amber_fill, amber_ink,
        kC2_touch_icon_reverse);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.camera_cx, gTouch_layout.camera_cy,
        gTouch_layout.camera_r), gTouch_camera, ivory_rim, ivory_fill, ivory_ink,
        kC2_touch_icon_camera);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.pause_cx, gTouch_layout.pause_cy,
        gTouch_layout.pause_r), gTouch_pause, ivory_rim, ivory_fill, ivory_ink, kC2_touch_icon_pause);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.repair_cx, gTouch_layout.repair_cy,
        gTouch_layout.repair_r), gTouch_repair, teal_rim, teal_fill, teal_ink, kC2_touch_icon_repair);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.reset_cx, gTouch_layout.reset_cy,
        gTouch_layout.reset_r), gTouch_reset, amber_rim, amber_fill, amber_ink, kC2_touch_icon_reset);

#undef C2_TOUCH_PX
}
