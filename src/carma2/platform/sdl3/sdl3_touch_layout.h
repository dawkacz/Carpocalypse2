#ifndef CARPOCALYPSE2_SDL3_TOUCH_LAYOUT_H
#define CARPOCALYPSE2_SDL3_TOUCH_LAYOUT_H

/*
 * Pure layout / hit-test helpers for Android virtual controls.
 * No SDL or game globals: safe to include from unit tests.
 *
 * Default layout: pad centres/radii are fractions of the 4:3 UI presentation
 * rect (the space the CPU race overlay is drawn into). On wide /
 * C2_WIDESCREEN windows the world may fill the native aspect, but the CPU
 * overlay stays pillarboxed — finger samples must be mapped through that UI
 * rect before hit-testing, and radius checks use the same min(w,h) pixel rule
 * as the overlay draw. Edge layout (C2TouchEdgeLayout): the same pads in
 * window space at the screen edges, for renderers that draw over the window.
 */

#include "sdl3_android_display.h"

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
    C2_TOUCH_SLOT_CAMERA = 0x48,
    C2_TOUCH_ENGINE_ESCAPE = 63
};

typedef enum tC2_touch_pad {
    kC2_touch_pad_none = 0,
    kC2_touch_pad_steer,
    kC2_touch_pad_accel,
    kC2_touch_pad_brake,
    kC2_touch_pad_camera,
    kC2_touch_pad_pause,
    kC2_touch_pad_reverse,
    kC2_touch_pad_repair,
    kC2_touch_pad_reset,
    /* Finger driving the front-end mouse path (not a race pad). */
    kC2_touch_pad_pointer
} tC2_touch_pad;

typedef struct tC2_touch_layout {
    float steer_cx, steer_cy, steer_r;
    float accel_cx, accel_cy, accel_r;
    float brake_cx, brake_cy, brake_r;
    float reverse_cx, reverse_cy, reverse_r;
    float camera_cx, camera_cy, camera_r;
    float pause_cx, pause_cy, pause_r;
    float repair_cx, repair_cy, repair_r;
    float reset_cx, reset_cy, reset_r;
    float steer_deadzone;
} tC2_touch_layout;

static inline void C2TouchDefaultLayout(tC2_touch_layout* out) {
    if (out == 0) {
        return;
    }
    out->steer_cx = 0.18f;
    out->steer_cy = 0.72f;
    out->steer_r = 0.14f;
    out->accel_cx = 0.86f;
    out->accel_cy = 0.58f;
    out->accel_r = 0.09f;
    out->brake_cx = 0.86f;
    out->brake_cy = 0.80f;
    out->brake_r = 0.09f;
    /*
     * Left of the brake stack (same size as brake): DEC without handbrake.
     * Kept clear of the brake disc so a right-thumb reverse press is not
     * stolen by the neighbouring hard-stop pad (see C2TouchCodesForPad).
     */
    out->reverse_cx = 0.66f;
    out->reverse_cy = 0.80f;
    out->reverse_r = 0.09f;
    out->camera_cx = 0.92f;
    out->camera_cy = 0.10f;
    out->camera_r = 0.055f;
    out->pause_cx = 0.08f;
    out->pause_cy = 0.10f;
    out->pause_r = 0.055f;
    out->repair_cx = 0.20f;
    out->repair_cy = 0.10f;
    out->repair_r = 0.055f;
    out->reset_cx = 0.32f;
    out->reset_cy = 0.10f;
    out->reset_r = 0.055f;
    out->steer_deadzone = 0.28f;
}

/*
 * Edge layout: the same pads, but in WINDOW-normalised space and pinned to
 * the physical screen edges. Used when the renderer can draw over the whole
 * window (sdl3gpurend screen sprites): on a wide phone panel the 4:3 layout
 * above leaves the thumbs' pads stranded inside the pillarboxed HUD rect,
 * a long reach in from the screen sides.
 *
 * Offsets below are measured from the left / right window edge in units of
 * min(win_w, win_h), the unit the radii already use, so pads keep their size
 * and their distance from the edge on any aspect ratio. Vertical positions,
 * radii and the dead zone are the default layout's (heights are the same in
 * both spaces: the UI rect spans the full window height on wide panels).
 * A window size that is not positive gives the default layout.
 */
#define C2_TOUCH_EDGE_STEER 0.20f   /* r 0.14: 0.06 margin to the left edge */
#define C2_TOUCH_EDGE_STACK 0.14f   /* accel / brake, r 0.09: 0.05 margin to the right edge */
#define C2_TOUCH_EDGE_REVERSE 0.42f /* left of the brake: ~0.10 gap between the rims at r 0.09 */
#define C2_TOUCH_EDGE_PAUSE 0.08f
#define C2_TOUCH_EDGE_REPAIR 0.20f
#define C2_TOUCH_EDGE_RESET 0.32f
#define C2_TOUCH_EDGE_CAMERA 0.08f

static inline void C2TouchEdgeLayout(tC2_touch_layout* out, int win_w, int win_h) {
    float unit; /* one min(w,h) as a fraction of the window width */

    C2TouchDefaultLayout(out);
    if (out == 0 || win_w <= 0 || win_h <= 0) {
        return;
    }
    unit = (float)((win_w < win_h) ? win_w : win_h) / (float)win_w;
    out->steer_cx = C2_TOUCH_EDGE_STEER * unit;
    out->pause_cx = C2_TOUCH_EDGE_PAUSE * unit;
    out->repair_cx = C2_TOUCH_EDGE_REPAIR * unit;
    out->reset_cx = C2_TOUCH_EDGE_RESET * unit;
    out->accel_cx = 1.f - C2_TOUCH_EDGE_STACK * unit;
    out->brake_cx = 1.f - C2_TOUCH_EDGE_STACK * unit;
    out->reverse_cx = 1.f - C2_TOUCH_EDGE_REVERSE * unit;
    out->camera_cx = 1.f - C2_TOUCH_EDGE_CAMERA * unit;
}

static inline float C2TouchDist2(float ax, float ay, float bx, float by) {
    float dx = ax - bx;
    float dy = ay - by;
    return dx * dx + dy * dy;
}

/*
 * Hit-test in the same pixel space the overlay draws circles into:
 *   centre = (cx * buf_w, cy * buf_h), radius = r * min(buf_w, buf_h).
 * lx/ly are normalised coords inside that buffer / UI rect ([0,1] across it).
 * Prefer this over C2TouchHitTest whenever the presentation aspect is known.
 */
static inline tC2_touch_pad C2TouchHitTestDrawn(const tC2_touch_layout* layout, float lx, float ly,
    int buf_w, int buf_h) {
    float min_s;
    float px;
    float py;
    float r_px;
    float dx;
    float dy;

    if (layout == 0) {
        return kC2_touch_pad_none;
    }
    if (buf_w < 1) {
        buf_w = 1;
    }
    if (buf_h < 1) {
        buf_h = 1;
    }
    min_s = (float)((buf_w < buf_h) ? buf_w : buf_h);
    px = lx * (float)buf_w;
    py = ly * (float)buf_h;

#define C2_TOUCH_HIT_PAD(pad, cx, cy, r) \
    do { \
        r_px = (r) * min_s; \
        dx = px - (cx) * (float)buf_w; \
        dy = py - (cy) * (float)buf_h; \
        if (dx * dx + dy * dy <= r_px * r_px) { \
            return (pad); \
        } \
    } while (0)

    C2_TOUCH_HIT_PAD(kC2_touch_pad_steer, layout->steer_cx, layout->steer_cy, layout->steer_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_accel, layout->accel_cx, layout->accel_cy, layout->accel_r);
    /* Reverse before brake: fat-thumb presses toward R must not latch the hard stop. */
    C2_TOUCH_HIT_PAD(kC2_touch_pad_reverse, layout->reverse_cx, layout->reverse_cy, layout->reverse_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_brake, layout->brake_cx, layout->brake_cy, layout->brake_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_camera, layout->camera_cx, layout->camera_cy, layout->camera_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_pause, layout->pause_cx, layout->pause_cy, layout->pause_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_repair, layout->repair_cx, layout->repair_cy, layout->repair_r);
    C2_TOUCH_HIT_PAD(kC2_touch_pad_reset, layout->reset_cx, layout->reset_cy, layout->reset_r);
#undef C2_TOUCH_HIT_PAD
    return kC2_touch_pad_none;
}

/*
 * Legacy norm-space circle test (assumes square aspect). Prefer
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
 * - brake presses both DEC and HANDBRAKE (hard stop);
 * - reverse presses DEC only (no handbrake) so N→backwards→R and the low-speed
 *   gear-sign flip can engage R. Keep DEC while already in R as well:
 *   PollCarControls clears keys.backwards every poll, then CalcEngineForce
 *   swaps acc↔dec while gear < 0 — so ACCEL-while-R becomes DEC-after-swap
 *   and can flip back to forward at low speed (see C2TouchReverseDriveCodes);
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
    case kC2_touch_pad_accel:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_ACCEL);
        break;
    case kC2_touch_pad_brake:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_DEC);
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_HANDBRAKE);
        break;
    case kC2_touch_pad_reverse:
        /* DEC without handbrake: CalcEngineForce can flip 1↔R or set backwards in N. */
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_DEC);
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
    default:
        break;
    }
#undef C2_TOUCH_PUSH_SLOT
    *inout_count = n;
}

/*
 * KEYMAP codes for a held reverse pad. Always DEC (no handbrake), for every
 * gear — including gear < 0. CalcEngineForce remaps that DEC into throttle
 * while the car is in R; injecting ACCEL instead is what made reverse fight
 * itself after #79. The gear argument is kept for call-site compatibility.
 */
static inline void C2TouchReverseDriveCodes(int gear, const int* key_mapping, int mapping_count,
    int* out_codes, int* inout_count) {
    (void)gear;
    C2TouchCodesForPad(kC2_touch_pad_reverse, key_mapping, mapping_count, out_codes, inout_count);
}

/*
 * When several right-side drive pads are held at once (fat thumb / multi-touch),
 * reverse owns the pedal: suppress accel and brake so handbrake + DEC do not
 * cancel the R engage / reverse throttle path. Steer and the top-row toggles
 * are unaffected. Returns non-zero when reverse is the active drive pad.
 */
static inline int C2TouchDrivePadsExclusive(int reverse_held, int* inout_accel, int* inout_brake) {
    if (!reverse_held) {
        return 0;
    }
    if (inout_accel != 0) {
        *inout_accel = 0;
    }
    if (inout_brake != 0) {
        *inout_brake = 0;
    }
    return 1;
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
 * the race overlay is drawn into. Matches C2AndroidMenuOutputRect / C2GLUIRect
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

    C2AndroidMenuOutputRect(win_w, win_h, &ux, &uy, &uw, &uh);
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

#endif /* CARPOCALYPSE2_SDL3_TOUCH_LAYOUT_H */
