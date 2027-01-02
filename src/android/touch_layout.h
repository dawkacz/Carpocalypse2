#ifndef CARPOCALYPSE2_ANDROID_TOUCH_LAYOUT_H
#define CARPOCALYPSE2_ANDROID_TOUCH_LAYOUT_H

/*
 * Pure layout / hit-test helpers for Android virtual controls.
 * No SDL or game globals: safe to include from unit tests.
 *
 * Default layout: pad centres/radii are fractions of the 4:3 UI presentation
 * rect (the space the CPU race overlay is drawn into). On wide /
 * C2_WIDESCREEN windows the world may fill the native aspect, but the CPU
 * overlay stays pillarboxed — finger samples must be mapped through that UI
 * rect before hit-testing, and button sizes use the same min(w,h) pixel rule
 * as the overlay draw. Edge layout (C2TouchEdgeLayout): the same pads in
 * window space at the screen edges, for renderers that draw over the window.
 */

#include "render/glrend/include/brgl_display.h"

#ifdef __cplusplus
extern "C" {
#endif

/* Control-mapping slots PollCarControls / CheckToggles already read. */
enum {
    C2_TOUCH_SLOT_PAUSE = 0,
    C2_TOUCH_SLOT_REPAIR = 45,
    C2_TOUCH_SLOT_COCKPIT = 46,
    C2_TOUCH_SLOT_LEFT = 47,
    C2_TOUCH_SLOT_RIGHT = 48,
    C2_TOUCH_SLOT_ACCEL = 49,
    C2_TOUCH_SLOT_DEC = 50,
    C2_TOUCH_SLOT_HANDBRAKE = 54,
    /* "Wheel Spin" / change_down in KEYMAP / joystick action tables. */
    C2_TOUCH_SLOT_GEAR_DOWN = 56,
    /* Recover / reset car — SetRecovery toggle (gToggle_array key 0x3c). */
    C2_TOUCH_SLOT_RECOVER = 60,
    /* Use the selected powerup (afterburner, ...): MungeKeyboardPowerup reads KeyIsDown(61), hold to use. */
    C2_TOUCH_SLOT_POWERUP = 61,
    /* CheckToggles calls KeyIsDownNoMouldiness with these KEYMAP indices. */
    C2_TOUCH_SLOT_INV_PREV = 0x3f,
    C2_TOUCH_SLOT_INV_NEXT = 0x40,
    C2_TOUCH_SLOT_CAMERA = 0x48,
    C2_TOUCH_ENGINE_ESCAPE = 63
};

/* The drawable controls, followed by the menu-only pointer. */
typedef enum tC2_touch_pad {
    kC2_touch_pad_none = 0,
    kC2_touch_pad_steer,
    kC2_touch_pad_accel,
    kC2_touch_pad_boost, /* Upper half of the throttle, gas and the selected powerup together. */
    kC2_touch_pad_camera,
    kC2_touch_pad_pause,
    kC2_touch_pad_handbrake,
    kC2_touch_pad_brake,
    kC2_touch_pad_repair,
    kC2_touch_pad_reset,
    /* Hold to use the selected powerup (keymap slot 61). */
    kC2_touch_pad_powerup,
    /* Tap to step the inventory selection back / forward. */
    kC2_touch_pad_inv_prev,
    kC2_touch_pad_inv_next,
    /* Finger driving the front-end mouse path (not a race pad). */
    kC2_touch_pad_pointer
} tC2_touch_pad;

/* Centre in normalised coordinates, half-size in units of the shorter side. */
typedef struct tC2_touch_button {
    float x, y, r;
} tC2_touch_button;

/* Rendering and hit-testing use the same bounds, indexed by tC2_touch_pad. */
typedef struct tC2_touch_layout {
    tC2_touch_button pad[kC2_touch_pad_pointer];
    float steer_deadzone; /* fraction of stick radius */
} tC2_touch_layout;

/* Anchor the two thumb groups to the edges in short-side units. Use the same
 * geometry inside the 4:3 presentation rectangle when drawing into the HUD. */
static inline void C2TouchEdgeLayout(tC2_touch_layout* out, int win_w, int win_h) {
    float u = win_w > 0 && win_h > 0 ? (float)(win_w < win_h ? win_w : win_h) / (float)win_w : .75f;
    if (out == 0) {
        return;
    }
#define C2_PAD(name, cx, cy, radius) do { \
        tC2_touch_button* b = &out->pad[kC2_touch_pad_##name]; \
        b->x = (cx); b->y = (cy); b->r = (radius); \
    } while (0)
    C2_PAD(none, 0.f, 0.f, 0.f);
    C2_PAD(steer, .219f * u, .747f, .163f);
    C2_PAD(pause, .095f * u, .102f, .060f);
    C2_PAD(camera, .235f * u, .102f, .060f);
    C2_PAD(repair, 1.f - .235f * u, .102f, .060f);
    C2_PAD(reset, 1.f - .095f * u, .102f, .060f);

    /* A continuous vertical pedal. The two halves meet at y = .691. */
    C2_PAD(accel, 1.f - .171f * u, .801f, .110f);
    C2_PAD(boost, 1.f - .171f * u, .581f, .110f);
    C2_PAD(brake, 1.f - .407f * u, .809f, .102f);
    C2_PAD(handbrake, 1.f - .407f * u, .586f, .089f);
    /* Standalone use between the larger inventory arrows. */
    C2_PAD(inv_prev, 1.f - .473f * u, .346f, .078f);
    C2_PAD(powerup, 1.f - .296f * u, .346f, .087f);
    C2_PAD(inv_next, 1.f - .119f * u, .346f, .078f);
#undef C2_PAD
    out->steer_deadzone = .23f;
}

/* The software and GL back screen is presented at 4:3. */
static inline void C2TouchDefaultLayout(tC2_touch_layout* out) {
    C2TouchEdgeLayout(out, 640, 480);
}

/* Hit the steering disc and the button faces in the same pixels as the overlay.
 * A slightly generous corner lets the thumb reach the edge of a rounded key. */
static inline tC2_touch_pad C2TouchHitTestDrawn(const tC2_touch_layout* layout, float lx, float ly,
    int buf_w, int buf_h) {
    int i;
    float unit;
    if (!layout || buf_w <= 0 || buf_h <= 0) {
        return kC2_touch_pad_none;
    }
    unit = (float)(buf_w < buf_h ? buf_w : buf_h);
    for (i = kC2_touch_pad_steer; i < kC2_touch_pad_pointer; ++i) {
        const tC2_touch_button* b = &layout->pad[i];
        float x = (lx - b->x) * buf_w;
        float y = (ly - b->y) * buf_h;
        float r = b->r * unit;
        if (i == kC2_touch_pad_steer ? x*x + y*y <= r*r : x >= -r && x <= r && y >= -r && y <= r) {
            return (tC2_touch_pad)i;
        }
    }
    return kC2_touch_pad_none;
}

/*
 * Legacy norm-space hit test (assumes square aspect). Prefer
 * C2TouchHitTestDrawn with the UI / back-buffer size on real devices.
 */
static inline tC2_touch_pad C2TouchHitTest(const tC2_touch_layout* layout, float x, float y) {
    return C2TouchHitTestDrawn(layout, x, y, 1000, 1000);
}

static inline void C2TouchSteerFromOffset(float dx, float dy, float radius, float deadzone,
    int* out_left, int* out_right) {
    float ax;
    float threshold;

    (void)dy;
    if (out_left != 0) {
        *out_left = 0;
    }
    if (out_right != 0) {
        *out_right = 0;
    }
    if (radius <= 0.f) {
        return;
    }
    ax = dx / radius;
    threshold = deadzone;
    if (threshold < 0.f) {
        threshold = 0.f;
    }
    if (threshold > 0.9f) {
        threshold = 0.9f;
    }
    if (ax <= -threshold) {
        if (out_left != 0) {
            *out_left = 1;
        }
    } else if (ax >= threshold) {
        if (out_right != 0) {
            *out_right = 1;
        }
    }
}

/*
 * Resolve which engine key codes a pad press should set, given a KEYMAP-style
 * gKey_mapping table. Writes up to *inout_count codes into out_codes.
 *
 * Invariants:
 * - brake presses DEC only, like keyboard Down: it brakes while moving and,
 *   held at a standstill, CalcEngineForce drops into R. HANDBRAKE must stay
 *   up for that: the N->R engage requires !keys.brake (the handbrake key);
 * - handbrake presses HANDBRAKE only, like keyboard Space;
 * - the upper throttle half presses ACCEL and USE together, respecting both bindings;
 * - repair / reset map to KEYMAP repair (45) and recover (60);
 * - pause presses the pause slot plus Escape (63) for PDKeyDown(63) menu cancel.
 */
static inline void C2TouchCodesForPad(tC2_touch_pad pad, const int* key_mapping, int mapping_count,
    int* out_codes, int* inout_count) {
    int n = 0;
    int max_n;

    if (out_codes == 0 || inout_count == 0 || key_mapping == 0) {
        if (inout_count != 0) {
            *inout_count = 0;
        }
        return;
    }
    max_n = *inout_count;
    if (max_n <= 0) {
        *inout_count = 0;
        return;
    }

#define C2_TOUCH_PUSH_SLOT(slot) \
    do { \
        int code; \
        if ((slot) >= 0 && (slot) < mapping_count && n < max_n) { \
            code = key_mapping[(slot)]; \
            if (code >= 0 && code < 151) { \
                out_codes[n++] = code; \
            } \
        } \
    } while (0)

    switch (pad) {
    case kC2_touch_pad_steer:
        /* Steer alone does not press keys; use C2TouchSteerFromOffset. */
        break;
    case kC2_touch_pad_boost:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_ACCEL);
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_POWERUP);
        break;
    case kC2_touch_pad_accel:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_ACCEL);
        break;
    case kC2_touch_pad_brake:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_DEC);
        break;
    case kC2_touch_pad_handbrake:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_HANDBRAKE);
        break;
    case kC2_touch_pad_camera:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_CAMERA);
        break;
    case kC2_touch_pad_pause:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_PAUSE);
        if (n < max_n) {
            out_codes[n++] = C2_TOUCH_ENGINE_ESCAPE;
        }
        break;
    case kC2_touch_pad_repair:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_REPAIR);
        break;
    case kC2_touch_pad_reset:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_RECOVER);
        break;
    case kC2_touch_pad_powerup:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_POWERUP);
        break;
    case kC2_touch_pad_inv_prev:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_INV_PREV);
        break;
    case kC2_touch_pad_inv_next:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_INV_NEXT);
        break;
    default:
        break;
    }
#undef C2_TOUCH_PUSH_SLOT
    *inout_count = n;
}

/*
 * Front-end / menu touches should drive the existing mouse path.
 * During a race only non-pad fingers (screen centre) become pointers so the
 * virtual pads keep exclusive ownership of their hit regions.
 */
static inline int C2TouchShouldDriveMenuPointer(int racing, tC2_touch_pad pad) {
    if (!racing) {
        return 1;
    }
    return pad == kC2_touch_pad_none;
}

/* Convert SDL finger coords in [0,1] to window pixel coordinates. */
static inline void C2TouchNormToWindow(float nx, float ny, int win_w, int win_h,
    float* out_x, float* out_y) {
    int w = win_w > 0 ? win_w : 1;
    int h = win_h > 0 ? win_h : 1;

    if (out_x != 0) {
        *out_x = nx * (float)w;
    }
    if (out_y != 0) {
        *out_y = ny * (float)h;
    }
}

/*
 * Map SDL finger samples (normalised to the full window) into the 4:3 UI rect
 * the race overlay is drawn into (C2GLUIRect):
 * pillarboxing on wide (C2_WIDESCREEN) and letterboxing on tall windows.
 * Writes UI-normalised coords (0..1 across the UI rect; may fall outside when
 * the finger is in the bars) and the UI pixel size for C2TouchHitTestDrawn.
 */
static inline void C2TouchWindowNormToUiNorm(float nx, float ny, int win_w, int win_h,
    float* out_ux, float* out_uy, int* out_ui_w, int* out_ui_h) {
    int ux = 0;
    int uy = 0;
    int uw = win_w > 0 ? win_w : 1;
    int uh = win_h > 0 ? win_h : 1;
    float wx;
    float wy;

    C2GLUIRect(win_w, win_h, &ux, &uy, &uw, &uh);
    if (uw < 1) {
        uw = 1;
    }
    if (uh < 1) {
        uh = 1;
    }
    C2TouchNormToWindow(nx, ny, win_w, win_h, &wx, &wy);
    if (out_ux != 0) {
        *out_ux = (wx - (float)ux) / (float)uw;
    }
    if (out_uy != 0) {
        *out_uy = (wy - (float)uy) / (float)uh;
    }
    if (out_ui_w != 0) {
        *out_ui_w = uw;
    }
    if (out_ui_h != 0) {
        *out_ui_h = uh;
    }
}

/*
 * Classify a vertical drag for menu scrollers: returns -1 / 0 / +1 when the
 * finger moved past threshold in normalised Y (negative = finger moved up /
 * content should scroll toward later items, matching a typical list flick).
 */
static inline int C2TouchMenuScrollDelta(float start_y, float cur_y, float threshold) {
    float dy;
    float t = threshold;

    if (t < 0.f) {
        t = 0.f;
    }
    dy = cur_y - start_y;
    if (dy <= -t) {
        return 1;
    }
    if (dy >= t) {
        return -1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif

#endif /* CARPOCALYPSE2_ANDROID_TOUCH_LAYOUT_H */
