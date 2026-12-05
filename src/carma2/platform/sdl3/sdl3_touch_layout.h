#ifndef CARPOCALYPSE2_SDL3_TOUCH_LAYOUT_H
#define CARPOCALYPSE2_SDL3_TOUCH_LAYOUT_H

/*
 * Pure layout / hit-test helpers for Android virtual controls.
 * No SDL or game globals: safe to include from unit tests.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Control-mapping slots PollCarControls / CheckToggles already read. */
enum {
    C2_TOUCH_SLOT_PAUSE = 0,
    C2_TOUCH_SLOT_LEFT = 47,
    C2_TOUCH_SLOT_RIGHT = 48,
    C2_TOUCH_SLOT_ACCEL = 49,
    C2_TOUCH_SLOT_DEC = 50,
    C2_TOUCH_SLOT_HANDBRAKE = 54,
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
    /* Finger driving the front-end mouse path (not a race pad). */
    kC2_touch_pad_pointer
} tC2_touch_pad;

typedef struct tC2_touch_layout {
    float steer_cx, steer_cy, steer_r;
    float accel_cx, accel_cy, accel_r;
    float brake_cx, brake_cy, brake_r;
    float camera_cx, camera_cy, camera_r;
    float pause_cx, pause_cy, pause_r;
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
    out->camera_cx = 0.92f;
    out->camera_cy = 0.10f;
    out->camera_r = 0.055f;
    out->pause_cx = 0.08f;
    out->pause_cy = 0.10f;
    out->pause_r = 0.055f;
    out->steer_deadzone = 0.28f;
}

static inline float C2TouchDist2(float ax, float ay, float bx, float by) {
    float dx = ax - bx;
    float dy = ay - by;
    return dx * dx + dy * dy;
}

static inline tC2_touch_pad C2TouchHitTest(const tC2_touch_layout* layout, float x, float y) {
    float r2;

    if (layout == 0) {
        return kC2_touch_pad_none;
    }
    r2 = layout->steer_r * layout->steer_r;
    if (C2TouchDist2(x, y, layout->steer_cx, layout->steer_cy) <= r2) {
        return kC2_touch_pad_steer;
    }
    r2 = layout->accel_r * layout->accel_r;
    if (C2TouchDist2(x, y, layout->accel_cx, layout->accel_cy) <= r2) {
        return kC2_touch_pad_accel;
    }
    r2 = layout->brake_r * layout->brake_r;
    if (C2TouchDist2(x, y, layout->brake_cx, layout->brake_cy) <= r2) {
        return kC2_touch_pad_brake;
    }
    r2 = layout->camera_r * layout->camera_r;
    if (C2TouchDist2(x, y, layout->camera_cx, layout->camera_cy) <= r2) {
        return kC2_touch_pad_camera;
    }
    r2 = layout->pause_r * layout->pause_r;
    if (C2TouchDist2(x, y, layout->pause_cx, layout->pause_cy) <= r2) {
        return kC2_touch_pad_pause;
    }
    return kC2_touch_pad_none;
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
 * Invariant: brake presses both DEC and HANDBRAKE; pause presses the pause
 * slot plus Escape (63) for PDKeyDown(63) menu cancel.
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
    case kC2_touch_pad_camera:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_CAMERA);
        break;
    case kC2_touch_pad_pause:
        C2_TOUCH_PUSH_SLOT(C2_TOUCH_SLOT_PAUSE);
        if (n < max_n) {
            out_codes[n++] = C2_TOUCH_ENGINE_ESCAPE;
        }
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
