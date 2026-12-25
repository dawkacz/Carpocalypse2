#include "sdl3/touch.h"

#include "touch_layout.h"

#include "sdl3/host.h"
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
 * (recover) / camera / pause. PDSetKeysFromJoystick merges the virtual presses
 * after the real keyboard and a gamepad have been read.
 *
 * Edge mode (sdl3gpurend, default there): the pads sit at the physical
 * screen edges (C2TouchEdgeLayout, window space) and are drawn as screen
 * sprites over the whole window from a pad atlas built once here. Fallback
 * (glrend / software, or C2_TOUCH_EDGE=0): the pads live in the 4:3 UI
 * presentation rect (pillarboxed under C2_WIDESCREEN) and are drawn into the
 * CPU back screen. Either way SDL finger samples are window-normalised and are
 * mapped into the active layout's space before hit-testing, comparing circles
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

typedef struct tC2_touch_finger {
    SDL_FingerID id;
    tC2_touch_pad pad;
    tC2_touch_pad slide_pad; /* extra pad pressed with pad: USE while a gas finger is over it (C2TouchSlidePad) */
    float x; /* UI-normalised (race) or window-normalised (menu pointer) */
    float y;
    float start_y;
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
static int gTouch_accel;
static int gTouch_brake;
static int gTouch_handbrake;
static int gTouch_camera;
static int gTouch_pause;
static int gTouch_repair;
static int gTouch_reset;
static int gTouch_powerup;
static int gTouch_inv_prev;
static int gTouch_inv_next;
/* Frames the inventory key stays pressed after a finger lands: a tap shorter than one frame would
 * otherwise never be seen by CheckToggles, which polls once per frame (rising edge). */
static int gTouch_inv_prev_hold;
static int gTouch_inv_next_hold;
#define C2_TOUCH_INV_TAP_FRAMES 4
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

static int touch_edge_mode(void);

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

void SDL3TouchInit(void) {
    C2TouchDefaultLayout(&gTouch_layout);
    memset(gTouch_fingers, 0, sizeof(gTouch_fingers));
    gTouch_left = gTouch_right = gTouch_accel = gTouch_brake = 0;
    gTouch_handbrake = gTouch_camera = gTouch_pause = 0;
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
    gTouch_fingers[free_slot].slide_pad = kC2_touch_pad_none;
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
    finger->slide_pad = kC2_touch_pad_none;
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

/* Set the state flag of one button pad (not the stick, which needs the finger position). */
static void touch_press_button(tC2_touch_pad pad) {
    switch (pad) {
    case kC2_touch_pad_accel:
        gTouch_accel = 1;
        break;
    case kC2_touch_pad_brake:
        gTouch_brake = 1;
        break;
    case kC2_touch_pad_handbrake:
        gTouch_handbrake = 1;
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
    case kC2_touch_pad_powerup:
        gTouch_powerup = 1;
        break;
    case kC2_touch_pad_inv_prev:
        gTouch_inv_prev = 1;
        break;
    case kC2_touch_pad_inv_next:
        gTouch_inv_next = 1;
        break;
    default:
        break;
    }
}

/* Recompute button/stick state from the active finger set. */
static void touch_recompute_state(void) {
    int i;

    gTouch_left = gTouch_right = gTouch_accel = gTouch_brake = 0;
    gTouch_handbrake = gTouch_camera = gTouch_pause = 0;
    gTouch_repair = gTouch_reset = 0;
    gTouch_powerup = gTouch_inv_prev = gTouch_inv_next = 0;
    gTouch_steer_nx = gTouch_steer_ny = 0.f;
    gTouch_steer_active = 0;

    for (i = 0; i < C2_TOUCH_MAX_FINGERS; i++) {
        tC2_touch_finger* f = &gTouch_fingers[i];
        if (!f->active) {
            continue;
        }
        switch (f->pad) {
        case kC2_touch_pad_steer: {
            /* Pixels of the layout space, so the dead zone and the knob are round on any aspect (layout x
             * is a fraction of the width, y of the height, radii of min(width, height)). */
            int min_s = gTouch_ui_w < gTouch_ui_h ? gTouch_ui_w : gTouch_ui_h;
            float dx = (f->x - gTouch_active_layout->steer_cx) * (float)gTouch_ui_w;
            float dy = (f->y - gTouch_active_layout->steer_cy) * (float)gTouch_ui_h;
            float r = gTouch_active_layout->steer_r * (float)min_s;
            C2TouchSteerFromOffset(dx, dy, r, gTouch_active_layout->steer_deadzone, &gTouch_left, &gTouch_right);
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
        default:
            touch_press_button(f->pad);
            touch_press_button(f->slide_pad);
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
        finger->slide_pad = kC2_touch_pad_none;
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
        /* Stick tracks the finger. Buttons stay latched to their original pad; a gas finger also
         * presses USE while over the powerup pad (C2TouchSlidePad). */
        if (finger->pad == kC2_touch_pad_steer) {
            touch_recompute_state();
        } else {
            tC2_touch_pad slide = C2TouchSlidePad(finger->pad,
                C2TouchHitTestDrawn(gTouch_active_layout, finger->x, finger->y, gTouch_ui_w, gTouch_ui_h));
            if (slide != finger->slide_pad) {
                finger->slide_pad = slide;
                touch_recompute_state();
            }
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
    int accel = gTouch_accel;
    int brake = gTouch_brake;

    if (pKeys == NULL || !SDL3TouchControlsEnabled()) {
        return;
    }
    /* Only inject while a race is up so menus keep the pointer path. A stale latch must not fire later. */
    if (!gProgram_state.racing) {
        gTouch_inv_prev_hold = gTouch_inv_next_hold = 0;
        return;
    }
    if (gTouch_inv_prev) {
        gTouch_inv_prev_hold = C2_TOUCH_INV_TAP_FRAMES;
    }
    if (gTouch_inv_next) {
        gTouch_inv_next_hold = C2_TOUCH_INV_TAP_FRAMES;
    }

    if (gTouch_left) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_LEFT]);
    }
    if (gTouch_right) {
        touch_press_code(pKeys, pMark, gKey_mapping[C2_TOUCH_SLOT_RIGHT]);
    }
    if (accel) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_accel, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (brake) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_brake, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_handbrake) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_handbrake, gKey_mapping, 77, codes, &n);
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
    if (gTouch_powerup) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_powerup, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
    }
    if (gTouch_inv_prev_hold > 0) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_inv_prev, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
        gTouch_inv_prev_hold--;
    }
    if (gTouch_inv_next_hold > 0) {
        n = (int)(sizeof(codes) / sizeof(codes[0]));
        C2TouchCodesForPad(kC2_touch_pad_inv_next, gKey_mapping, 77, codes, &n);
        touch_press_codes(pKeys, pMark, codes, n);
        gTouch_inv_next_hold--;
    }
}

/*
 * Race pad overlay graphics (16-bit CPU buffer / GPU overlay).
 *
 * One shared cyan rim/fill for every pad; purpose is communicated only by
 * the centred icon (and the steer knob). Soft fills are checkerboard-dithered
 * so the scene shows through (RGB565 samples are otherwise opaque). Magenta
 * BR_COLOUR_565(31,0,31) is the compositor key — never used as pad ink.
 */

#define C2_TOUCH_ICON_SIZE 9

typedef enum tC2_touch_icon {
    kC2_touch_icon_none = 0,
    kC2_touch_icon_accel,   /* up arrow — go */
    kC2_touch_icon_brake,   /* down arrow — stop */
    kC2_touch_icon_handbrake, /* bold H — handbrake (keyboard Space) */
    kC2_touch_icon_repair,  /* wrench */
    kC2_touch_icon_reset,   /* circular recover arrow */
    kC2_touch_icon_camera,  /* camera body + lens */
    kC2_touch_icon_pause,   /* || bars */
    /* Keep the three pad icons above contiguous with accel..pause: the atlas maps tile -> icon by offset. */
    kC2_touch_icon_powerup,   /* lightning bolt — use the selected powerup (hold) */
    kC2_touch_icon_inv_prev,  /* left triangle — previous inventory item */
    kC2_touch_icon_inv_next,  /* right triangle — next inventory item */
    kC2_touch_icon_steer    /* left/right chevrons (under the knob) */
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
 * 9x9 icons (bit 8 = leftmost). Shapes chosen so a glance names the control:
 * gas up-arrow, brake down-arrow, R, wrench, recover loop, camera, pause, ↔.
 */
static const unsigned short gTouch_icon_accel[C2_TOUCH_ICON_SIZE] = {
    0x010, 0x038, 0x07c, 0x0fe, 0x038, 0x038, 0x038, 0x038, 0x000
};
static const unsigned short gTouch_icon_brake[C2_TOUCH_ICON_SIZE] = {
    0x000, 0x038, 0x038, 0x038, 0x038, 0x0fe, 0x07c, 0x038, 0x010
};
static const unsigned short gTouch_icon_handbrake[C2_TOUCH_ICON_SIZE] = {
    0x084, 0x084, 0x084, 0x084, 0x0fc, 0x084, 0x084, 0x084, 0x000
};
static const unsigned short gTouch_icon_repair[C2_TOUCH_ICON_SIZE] = {
    0x0c0, 0x0a0, 0x090, 0x08e, 0x049, 0x02a, 0x01c, 0x008, 0x000
};
static const unsigned short gTouch_icon_reset[C2_TOUCH_ICON_SIZE] = {
    0x038, 0x044, 0x082, 0x100, 0x100, 0x082, 0x054, 0x038, 0x010
};
static const unsigned short gTouch_icon_camera[C2_TOUCH_ICON_SIZE] = {
    0x018, 0x018, 0x1ff, 0x101, 0x145, 0x145, 0x101, 0x1ff, 0x000
};
static const unsigned short gTouch_icon_pause[C2_TOUCH_ICON_SIZE] = {
    0x000, 0x0cc, 0x0cc, 0x0cc, 0x0cc, 0x0cc, 0x0cc, 0x0cc, 0x000
};
static const unsigned short gTouch_icon_steer[C2_TOUCH_ICON_SIZE] = {
    0x000, 0x088, 0x144, 0x222, 0x1ff, 0x222, 0x144, 0x088, 0x000
};
static const unsigned short gTouch_icon_powerup[C2_TOUCH_ICON_SIZE] = {
    0x018, 0x030, 0x060, 0x1fe, 0x030, 0x060, 0x0c0, 0x080, 0x000
};
/* Solid triangles: row r is |r - 4| columns in from the base edge (bit 8 = leftmost column). */
static const unsigned short gTouch_icon_inv_prev[C2_TOUCH_ICON_SIZE] = {
    0x01f, 0x03f, 0x07f, 0x0ff, 0x1ff, 0x0ff, 0x07f, 0x03f, 0x01f
};
static const unsigned short gTouch_icon_inv_next[C2_TOUCH_ICON_SIZE] = {
    0x1f0, 0x1f8, 0x1fc, 0x1fe, 0x1ff, 0x1fe, 0x1fc, 0x1f8, 0x1f0
};

static const unsigned short* touch_icon_bits(tC2_touch_icon icon) {
    switch (icon) {
    case kC2_touch_icon_accel:
        return gTouch_icon_accel;
    case kC2_touch_icon_brake:
        return gTouch_icon_brake;
    case kC2_touch_icon_handbrake:
        return gTouch_icon_handbrake;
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
    case kC2_touch_icon_powerup:
        return gTouch_icon_powerup;
    case kC2_touch_icon_inv_prev:
        return gTouch_icon_inv_prev;
    case kC2_touch_icon_inv_next:
        return gTouch_icon_inv_next;
    default:
        return NULL;
    }
}

static void touch_blit_icon(br_pixelmap* pm, int cx, int cy, int scale, tC2_touch_icon icon,
    br_uint_16 colour) {
    const unsigned short* rows;
    int row;
    int col;
    int ox;
    int oy;

    rows = touch_icon_bits(icon);
    if (rows == NULL || scale < 1) {
        return;
    }
    ox = cx - (C2_TOUCH_ICON_SIZE * scale) / 2;
    oy = cy - (C2_TOUCH_ICON_SIZE * scale) / 2;
    for (row = 0; row < C2_TOUCH_ICON_SIZE; row++) {
        unsigned short bits = rows[row];
        for (col = 0; col < C2_TOUCH_ICON_SIZE; col++) {
            int px;
            int py;
            int sx;
            int sy;
            if ((bits & (1u << ((C2_TOUCH_ICON_SIZE - 1) - col))) == 0) {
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

/* Shared look for every pad: same rim/fill; only the icon differs. */
static void touch_draw_pad(br_pixelmap* pm, int cx, int cy, int radius, int pressed,
    br_uint_16 rim, br_uint_16 fill, br_uint_16 ink, tC2_touch_icon icon) {
    int icon_scale;

    if (pm == NULL || radius < 4) {
        return;
    }
    touch_fill_dither(pm, cx, cy, radius - 1, fill);
    touch_ring(pm, cx, cy, radius, pressed ? 3 : 2, pressed ? ink : rim);
    icon_scale = radius / 8;
    if (icon_scale < 1) {
        icon_scale = 1;
    }
    if (icon_scale > 4) {
        icon_scale = 4;
    }
    touch_blit_icon(pm, cx, cy, icon_scale, icon, pressed ? ink : rim);
}

/*
 * Edge mode: pad atlas + screen sprites.
 *
 * The atlas holds every pad look the race needs, drawn once with the same rim / fill / icon routines as
 * the CPU overlay so both modes look alike: steering ring and knob (idle / active) plus each button pad
 * (idle / pressed), one C2_TOUCH_TILE square tile each, the disc centred with radius C2_TOUCH_TILE_R.
 * It becomes BGRA with straight alpha: the dithered fill turns into an even translucent fill (the GPU
 * blends, no checkerboard needed), rims and icons are opaque, the rest transparent. Transparent texels
 * carry the fill colour so linear filtering at the disc edge does not pull in a bright fringe.
 */
#define C2_TOUCH_TILE 128
#define C2_TOUCH_TILE_R 60
#define C2_TOUCH_ATLAS_COLS 6
#define C2_TOUCH_ATLAS_ROWS 4 /* 2 steer + 2 knob + 20 pad tiles (10 icons, idle and pressed) = 24 */
#define C2_TOUCH_FILL_ALPHA 120

enum {
    kC2_touch_tile_steer = 0,     /* + active */
    kC2_touch_tile_knob = 2,      /* + active */
    kC2_touch_tile_first_pad = 4, /* tC2_touch_icon accel .. inv_next, two tiles (idle, pressed) each */
    kC2_touch_tile_count = 24
};

static br_uint_8* gTouch_atlas;     /* BGRA, C2_TOUCH_ATLAS_COLS x C2_TOUCH_ATLAS_ROWS tiles */
static int gTouch_atlas_failed;     /* allocation failed once: stay in the CPU overlay mode */

static int touch_pad_tile(tC2_touch_icon icon, int pressed) {
    return kC2_touch_tile_first_pad + 2 * ((int)icon - (int)kC2_touch_icon_accel) + (pressed ? 1 : 0);
}

static void touch_build_atlas(void) {
    const br_uint_16 key = touch_rgb565(255, 0, 255);
    const br_uint_16 rim = touch_rgb565(120, 220, 230);
    const br_uint_16 fill = touch_rgb565(20, 35, 45);
    const br_uint_16 ink = touch_rgb565(230, 250, 255);
    const int aw = C2_TOUCH_ATLAS_COLS * C2_TOUCH_TILE;
    const int ah = C2_TOUCH_ATLAS_ROWS * C2_TOUCH_TILE;
    br_pixelmap pm;
    br_uint_16* px;
    int tile;
    int i;

    px = (br_uint_16*)SDL_malloc((size_t)aw * (size_t)ah * sizeof(br_uint_16));
    gTouch_atlas = (br_uint_8*)SDL_malloc((size_t)aw * (size_t)ah * 4u);
    if (px == NULL || gTouch_atlas == NULL) {
        SDL_free(px);
        SDL_free(gTouch_atlas);
        gTouch_atlas = NULL;
        gTouch_atlas_failed = 1;
        return;
    }
    for (i = 0; i < aw * ah; i++) {
        px[i] = key;
    }
    /* Only the fields touch_put reads. */
    memset(&pm, 0, sizeof(pm));
    pm.pixels = px;
    pm.row_bytes = (br_int_16)(aw * (int)sizeof(br_uint_16));
    pm.width = (br_uint_16)aw;
    pm.height = (br_uint_16)ah;

    for (tile = 0; tile < kC2_touch_tile_count; tile++) {
        int cx = (tile % C2_TOUCH_ATLAS_COLS) * C2_TOUCH_TILE + C2_TOUCH_TILE / 2;
        int cy = (tile / C2_TOUCH_ATLAS_COLS) * C2_TOUCH_TILE + C2_TOUCH_TILE / 2;
        int active = tile & 1;
        if (tile < kC2_touch_tile_knob) {
            touch_fill_dither(&pm, cx, cy, C2_TOUCH_TILE_R - 1, fill);
            touch_ring(&pm, cx, cy, C2_TOUCH_TILE_R, active ? 3 : 2, active ? ink : rim);
            touch_blit_icon(&pm, cx, cy, 5, kC2_touch_icon_steer, rim);
        } else if (tile < kC2_touch_tile_first_pad) {
            touch_fill_dither(&pm, cx, cy, C2_TOUCH_TILE_R - 1, fill);
            touch_ring(&pm, cx, cy, C2_TOUCH_TILE_R, active ? 4 : 3, active ? ink : rim);
        } else {
            tC2_touch_icon icon = (tC2_touch_icon)((int)kC2_touch_icon_accel + (tile - kC2_touch_tile_first_pad) / 2);
            /* touch_draw_pad's look, with the icon at the CPU overlay's icon-to-pad ratio (it caps the
             * icon scale for 480-line buffers, too small for this 120-pixel disc). */
            touch_fill_dither(&pm, cx, cy, C2_TOUCH_TILE_R - 1, fill);
            touch_ring(&pm, cx, cy, C2_TOUCH_TILE_R, active ? 4 : 3, active ? ink : rim);
            touch_blit_icon(&pm, cx, cy, 6, icon, active ? ink : rim);
        }
    }

    for (i = 0; i < aw * ah; i++) {
        int x = i % aw;
        int y = i / aw;
        int dx = x % C2_TOUCH_TILE - C2_TOUCH_TILE / 2;
        int dy = y % C2_TOUCH_TILE - C2_TOUCH_TILE / 2;
        int inside = dx * dx + dy * dy <= (C2_TOUCH_TILE_R - 1) * (C2_TOUCH_TILE_R - 1);
        br_uint_16 c = px[i];
        br_uint_8 a = 255;
        br_uint_8* out = &gTouch_atlas[(size_t)i * 4u];

        if (c == key || (inside && c == fill)) {
            a = inside ? C2_TOUCH_FILL_ALPHA : 0;
            c = fill;
        }
        out[0] = (br_uint_8)(((c & 0x1F) << 3) | ((c & 0x1F) >> 2));           /* B */
        out[1] = (br_uint_8)((((c >> 5) & 0x3F) << 2) | (((c >> 5) & 0x3F) >> 4)); /* G */
        out[2] = (br_uint_8)(((c >> 11) << 3) | ((c >> 11) >> 2));              /* R */
        out[3] = a;
    }
    SDL_free(px);
}

/* Non-zero while the pads are drawn as screen sprites at the window edges: touch on, C2_TOUCH_EDGE not 0,
 * and the renderer accepted the atlas (sdl3gpurend). Cheap per call once the atlas is uploaded. */
static int touch_edge_mode(void) {
    static int env_on = -1;

    if (env_on < 0) {
        const char* e = SDL_getenv("C2_TOUCH_EDGE");
        env_on = (e == NULL || e[0] == '\0') ? 1 : SDL_atoi(e) != 0;
    }
    if (!env_on || gTouch_atlas_failed || !SDL3TouchControlsEnabled()) {
        return 0;
    }
    if (gTouch_atlas == NULL) {
        touch_build_atlas();
        if (gTouch_atlas == NULL) {
            return 0;
        }
    }
    return carpocalypse2_ScreenSpriteAtlas(gTouch_atlas, C2_TOUCH_ATLAS_COLS * C2_TOUCH_TILE,
        C2_TOUCH_ATLAS_ROWS * C2_TOUCH_TILE);
}

/* Queues one atlas tile as a disc of radius r_px centred on (cx_px, cy_px) in a w x h pixel window. */
static void touch_queue_tile(int tile, float cx_px, float cy_px, float r_px, int w, int h) {
    /* The tile is wider than its disc (C2_TOUCH_TILE / 2 vs C2_TOUCH_TILE_R): scale the quad to match. */
    float half = r_px * (float)(C2_TOUCH_TILE / 2) / (float)C2_TOUCH_TILE_R;
    float u0 = (float)(tile % C2_TOUCH_ATLAS_COLS) / (float)C2_TOUCH_ATLAS_COLS;
    float v0 = (float)(tile / C2_TOUCH_ATLAS_COLS) / (float)C2_TOUCH_ATLAS_ROWS;

    carpocalypse2_ScreenSprite((cx_px - half) / (float)w, (cy_px - half) / (float)h,
        (cx_px + half) / (float)w, (cy_px + half) / (float)h,
        u0, v0, u0 + 1.f / (float)C2_TOUCH_ATLAS_COLS, v0 + 1.f / (float)C2_TOUCH_ATLAS_ROWS);
}

/* Edge-mode draw: every pad as a screen sprite, in window pixels from the edge layout. */
static void touch_draw_edge(void) {
    int w = 640;
    int h = 480;
    float min_s;
    float steer_cx;
    float steer_cy;
    float steer_r;
    float knob_r;

    if (g_SDL_Window != NULL) {
        SDL_GetWindowSize(g_SDL_Window, &w, &h);
    }
    if (w <= 0 || h <= 0) {
        return;
    }
    C2TouchEdgeLayout(&gTouch_edge_layout, w, h);
    min_s = (float)(w < h ? w : h);

#define C2_TOUCH_QUEUE_PAD(icon, pressed, cx, cy, r) \
    touch_queue_tile(touch_pad_tile((icon), (pressed)), (cx) * (float)w, (cy) * (float)h, (r) * min_s, w, h)

    steer_cx = gTouch_edge_layout.steer_cx * (float)w;
    steer_cy = gTouch_edge_layout.steer_cy * (float)h;
    steer_r = gTouch_edge_layout.steer_r * min_s;
    touch_queue_tile(kC2_touch_tile_steer + ((gTouch_steer_active || gTouch_left || gTouch_right) ? 1 : 0),
        steer_cx, steer_cy, steer_r, w, h);
    knob_r = steer_r / 4.f;
    {
        float knx = gTouch_steer_active ? gTouch_steer_nx : 0.f;
        float kny = gTouch_steer_active ? gTouch_steer_ny : 0.f;
        touch_queue_tile(kC2_touch_tile_knob + ((gTouch_left || gTouch_right) ? 1 : 0),
            steer_cx + knx * (steer_r - knob_r - 2.f), steer_cy + kny * (steer_r - knob_r - 2.f), knob_r, w, h);
    }
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_accel, gTouch_accel,
        gTouch_edge_layout.accel_cx, gTouch_edge_layout.accel_cy, gTouch_edge_layout.accel_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_brake, gTouch_brake,
        gTouch_edge_layout.brake_cx, gTouch_edge_layout.brake_cy, gTouch_edge_layout.brake_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_handbrake, gTouch_handbrake,
        gTouch_edge_layout.handbrake_cx, gTouch_edge_layout.handbrake_cy, gTouch_edge_layout.handbrake_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_camera, gTouch_camera,
        gTouch_edge_layout.camera_cx, gTouch_edge_layout.camera_cy, gTouch_edge_layout.camera_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_pause, gTouch_pause,
        gTouch_edge_layout.pause_cx, gTouch_edge_layout.pause_cy, gTouch_edge_layout.pause_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_repair, gTouch_repair,
        gTouch_edge_layout.repair_cx, gTouch_edge_layout.repair_cy, gTouch_edge_layout.repair_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_reset, gTouch_reset,
        gTouch_edge_layout.reset_cx, gTouch_edge_layout.reset_cy, gTouch_edge_layout.reset_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_powerup, gTouch_powerup,
        gTouch_edge_layout.powerup_cx, gTouch_edge_layout.powerup_cy, gTouch_edge_layout.powerup_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_inv_prev, gTouch_inv_prev,
        gTouch_edge_layout.inv_prev_cx, gTouch_edge_layout.inv_prev_cy, gTouch_edge_layout.inv_prev_r);
    C2_TOUCH_QUEUE_PAD(kC2_touch_icon_inv_next, gTouch_inv_next,
        gTouch_edge_layout.inv_next_cx, gTouch_edge_layout.inv_next_cy, gTouch_edge_layout.inv_next_r);
#undef C2_TOUCH_QUEUE_PAD
}

void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    int w;
    int h;
    int min_s;
    /* One palette for all pads — identity comes from the icon, not the colour. */
    const br_uint_16 rim = touch_rgb565(120, 220, 230);
    const br_uint_16 fill = touch_rgb565(20, 35, 45);
    const br_uint_16 ink = touch_rgb565(230, 250, 255);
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
    if (touch_edge_mode()) {
        touch_draw_edge();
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
    /* Steer: rim + ↔ under a finger-tracking knob (no colourful special case). */
    touch_fill_dither(back_screen, steer_cx, steer_cy, steer_r - 1, fill);
    touch_ring(back_screen, steer_cx, steer_cy, steer_r,
        (gTouch_steer_active || gTouch_left || gTouch_right) ? 3 : 2,
        (gTouch_steer_active || gTouch_left || gTouch_right) ? ink : rim);
    {
        int chevron_scale = steer_r / 14;
        if (chevron_scale < 1) {
            chevron_scale = 1;
        }
        if (chevron_scale > 3) {
            chevron_scale = 3;
        }
        touch_blit_icon(back_screen, steer_cx, steer_cy, chevron_scale, kC2_touch_icon_steer, rim);
    }
    knob_r = steer_r / 4;
    if (knob_r < 4) {
        knob_r = 4;
    }
    {
        float knx = gTouch_steer_active ? gTouch_steer_nx : 0.f;
        float kny = gTouch_steer_active ? gTouch_steer_ny : 0.f;
        int kx = steer_cx + (int)(knx * (float)(steer_r - knob_r - 2));
        int ky = steer_cy + (int)(kny * (float)(steer_r - knob_r - 2));
        touch_fill_dither(back_screen, kx, ky, knob_r, fill);
        touch_ring(back_screen, kx, ky, knob_r, 2,
            (gTouch_left || gTouch_right) ? ink : rim);
    }

    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.accel_cx, gTouch_layout.accel_cy,
        gTouch_layout.accel_r), gTouch_accel, rim, fill, ink, kC2_touch_icon_accel);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.brake_cx, gTouch_layout.brake_cy,
        gTouch_layout.brake_r), gTouch_brake, rim, fill, ink, kC2_touch_icon_brake);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.handbrake_cx, gTouch_layout.handbrake_cy,
        gTouch_layout.handbrake_r), gTouch_handbrake, rim, fill, ink, kC2_touch_icon_handbrake);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.camera_cx, gTouch_layout.camera_cy,
        gTouch_layout.camera_r), gTouch_camera, rim, fill, ink, kC2_touch_icon_camera);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.pause_cx, gTouch_layout.pause_cy,
        gTouch_layout.pause_r), gTouch_pause, rim, fill, ink, kC2_touch_icon_pause);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.repair_cx, gTouch_layout.repair_cy,
        gTouch_layout.repair_r), gTouch_repair, rim, fill, ink, kC2_touch_icon_repair);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.reset_cx, gTouch_layout.reset_cy,
        gTouch_layout.reset_r), gTouch_reset, rim, fill, ink, kC2_touch_icon_reset);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.powerup_cx, gTouch_layout.powerup_cy,
        gTouch_layout.powerup_r), gTouch_powerup, rim, fill, ink, kC2_touch_icon_powerup);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.inv_prev_cx, gTouch_layout.inv_prev_cy,
        gTouch_layout.inv_prev_r), gTouch_inv_prev, rim, fill, ink, kC2_touch_icon_inv_prev);
    touch_draw_pad(back_screen, C2_TOUCH_PX(gTouch_layout.inv_next_cx, gTouch_layout.inv_next_cy,
        gTouch_layout.inv_next_r), gTouch_inv_next, rim, fill, ink, kC2_touch_icon_inv_next);

#undef C2_TOUCH_PX
}
