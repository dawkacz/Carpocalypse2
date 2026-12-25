/* Tests for the on-screen controls (src/android/touch.c, touch_layout.h): where the pads are, what a finger on them
 * presses, and how fingers work the menus. The controls are part of every SDL3 build, so this suite is too. */
#include "carpocalypse2_macros.h"
#include "globvars.h"
#include "graphics.h"
#include "input.h"

#include "android/touch_layout.h"
#include "sdl3/touch.h"

#include "test_harness.h"

#include <stdbool.h>
#include <string.h>

/* The mouse, as sdl3.c keeps it. */
extern bool gMouseLButtonDown;
extern float gPD_mouse_position_x;
extern float gPD_mouse_position_y;

/* Invariant: default landscape pads sit on the edges; the screen centre is free for menu taps. */
static void test_layout_hit_regions(void) {
    tC2_touch_layout layout;
    int left = 0;
    int right = 0;

    C2TouchDefaultLayout(&layout);
    ExpectInt("centre is not a pad", (int)C2TouchHitTest(&layout, 0.5f, 0.5f), (int)kC2_touch_pad_none);
    ExpectInt("steer pad", (int)C2TouchHitTest(&layout, layout.steer_cx, layout.steer_cy), (int)kC2_touch_pad_steer);
    ExpectInt("accel pad", (int)C2TouchHitTest(&layout, layout.accel_cx, layout.accel_cy), (int)kC2_touch_pad_accel);
    ExpectInt("brake pad", (int)C2TouchHitTest(&layout, layout.brake_cx, layout.brake_cy), (int)kC2_touch_pad_brake);
    ExpectInt("handbrake pad", (int)C2TouchHitTest(&layout, layout.handbrake_cx, layout.handbrake_cy),
        (int)kC2_touch_pad_handbrake);
    ExpectInt("camera pad", (int)C2TouchHitTest(&layout, layout.camera_cx, layout.camera_cy), (int)kC2_touch_pad_camera);
    ExpectInt("pause pad", (int)C2TouchHitTest(&layout, layout.pause_cx, layout.pause_cy), (int)kC2_touch_pad_pause);
    ExpectInt("repair pad", (int)C2TouchHitTest(&layout, layout.repair_cx, layout.repair_cy),
        (int)kC2_touch_pad_repair);
    ExpectInt("reset pad", (int)C2TouchHitTest(&layout, layout.reset_cx, layout.reset_cy),
        (int)kC2_touch_pad_reset);

    C2TouchSteerFromOffset(-layout.steer_r, 0.f, layout.steer_r, layout.steer_deadzone, &left, &right);
    ExpectInt("full left stick", left, 1);
    ExpectInt("full left not right", right, 0);
    C2TouchSteerFromOffset(layout.steer_r, 0.f, layout.steer_r, layout.steer_deadzone, &left, &right);
    ExpectInt("full right stick", right, 1);
    ExpectInt("full right not left", left, 0);
    C2TouchSteerFromOffset(0.f, 0.f, layout.steer_r, layout.steer_deadzone, &left, &right);
    ExpectInt("deadzone left", left, 0);
    ExpectInt("deadzone right", right, 0);
}

/* Invariant: the powerup stack (USE hold, inventory < and >) is hit where drawn, sends the right codes
 * (USE = keymap slot 61, inventory = raw F5/F6 key codes) and in the edge layout stays clear of each
 * other, so a thumb on USE never steps the inventory and vice versa. */
static void test_powerup_pads(void) {
    tC2_touch_layout layout;
    int mapping[77];
    int codes[8];
    int n;
    int i;
    float w = 2400.f;
    float h = 1080.f;
    float min_s = 1080.f;
    float use_px;
    float use_py;
    float prev_px;
    float prev_py;
    float next_px;
    float next_py;

    for (i = 0; i < 77; i++) {
        mapping[i] = -2;
    }
    mapping[61] = 123;

    C2TouchDefaultLayout(&layout);
    ExpectInt("USE pad hit", (int)C2TouchHitTest(&layout, layout.powerup_cx, layout.powerup_cy), (int)kC2_touch_pad_powerup);
    ExpectInt("inv prev pad hit", (int)C2TouchHitTest(&layout, layout.inv_prev_cx, layout.inv_prev_cy),
        (int)kC2_touch_pad_inv_prev);
    ExpectInt("inv next pad hit", (int)C2TouchHitTest(&layout, layout.inv_next_cx, layout.inv_next_cy),
        (int)kC2_touch_pad_inv_next);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_powerup, mapping, 77, codes, &n);
    ExpectInt("USE sends keymap slot 61", n == 1 && codes[0] == 123, 1);
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_inv_prev, mapping, 77, codes, &n);
    ExpectInt("inv prev sends F5 code", n == 1 && codes[0] == 0x3f, 1);
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_inv_next, mapping, 77, codes, &n);
    ExpectInt("inv next sends F6 code", n == 1 && codes[0] == 0x40, 1);

    /* Edge layout on a wide panel: distances between the rims must be positive (no overlap). */
    C2TouchEdgeLayout(&layout, (int)w, (int)h);
    use_px = layout.powerup_cx * w;
    use_py = layout.powerup_cy * h;
    prev_px = layout.inv_prev_cx * w;
    prev_py = layout.inv_prev_cy * h;
    next_px = layout.inv_next_cx * w;
    next_py = layout.inv_next_cy * h;
    {
        float d_use_next = ((use_px - next_px) * (use_px - next_px) + (use_py - next_py) * (use_py - next_py));
        float rsum_use_next = (layout.powerup_r + layout.inv_next_r) * min_s;
        float d_next_prev = ((next_px - prev_px) * (next_px - prev_px) + (next_py - prev_py) * (next_py - prev_py));
        float rsum_next_prev = (layout.inv_next_r + layout.inv_prev_r) * min_s;
        ExpectInt("edge USE clear of inv next", d_use_next > rsum_use_next * rsum_use_next, 1);
        ExpectInt("edge inv next clear of inv prev", d_next_prev > rsum_next_prev * rsum_next_prev, 1);
    }
    /* The edge layout is window-normalised: test with the window's aspect, as the game does. */
    ExpectInt("edge USE hit", (int)C2TouchHitTestDrawn(&layout, layout.powerup_cx, layout.powerup_cy, (int)w, (int)h),
        (int)kC2_touch_pad_powerup);
    ExpectInt("edge inv prev hit", (int)C2TouchHitTestDrawn(&layout, layout.inv_prev_cx, layout.inv_prev_cy, (int)w, (int)h),
        (int)kC2_touch_pad_inv_prev);
    ExpectInt("edge inv next hit", (int)C2TouchHitTestDrawn(&layout, layout.inv_next_cx, layout.inv_next_cy, (int)w, (int)h),
        (int)kC2_touch_pad_inv_next);
}

/* Invariant: only a gas finger slid onto USE adds a pad (USE, gas stays held); every other finger and
 * pad pair stays latched to its landing pad. */
static void test_slide_onto_pad(void) {
    tC2_touch_layout layout;

    ExpectInt("gas slid onto USE presses USE", (int)C2TouchSlidePad(kC2_touch_pad_accel, kC2_touch_pad_powerup),
        (int)kC2_touch_pad_powerup);
    ExpectInt("gas still on gas adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_accel, kC2_touch_pad_accel),
        (int)kC2_touch_pad_none);
    ExpectInt("gas slid off into space adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_accel, kC2_touch_pad_none),
        (int)kC2_touch_pad_none);
    ExpectInt("gas slid onto stick adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_accel, kC2_touch_pad_steer),
        (int)kC2_touch_pad_none);
    ExpectInt("gas slid onto brake adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_accel, kC2_touch_pad_brake),
        (int)kC2_touch_pad_none);
    ExpectInt("brake slid onto USE adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_brake, kC2_touch_pad_powerup),
        (int)kC2_touch_pad_none);
    ExpectInt("USE slid onto gas adds nothing", (int)C2TouchSlidePad(kC2_touch_pad_powerup, kC2_touch_pad_accel),
        (int)kC2_touch_pad_none);
    ExpectInt("stick finger never slides onto buttons", (int)C2TouchSlidePad(kC2_touch_pad_steer, kC2_touch_pad_powerup),
        (int)kC2_touch_pad_none);
    ExpectInt("menu pointer never slides", (int)C2TouchSlidePad(kC2_touch_pad_pointer, kC2_touch_pad_accel),
        (int)kC2_touch_pad_none);

    /* With the real edge layout, the USE pad centre hit-tests as USE, so a gas finger moved there fires it. */
    C2TouchEdgeLayout(&layout, 2400, 1080);
    ExpectInt("edge layout: gas finger at USE centre", (int)C2TouchSlidePad(kC2_touch_pad_accel,
        C2TouchHitTestDrawn(&layout, layout.powerup_cx, layout.powerup_cy, 2400, 1080)), (int)kC2_touch_pad_powerup);
}

/* Invariant: menus always take the pointer path; race pads keep exclusive hit regions. */
static void test_menu_pointer_policy(void) {
    tC2_touch_layout layout;
    float wx = 0.f;
    float wy = 0.f;

    C2TouchDefaultLayout(&layout);
    ExpectInt("menu always pointer", C2TouchShouldDriveMenuPointer(0, kC2_touch_pad_steer), 1);
    ExpectInt("menu centre pointer", C2TouchShouldDriveMenuPointer(0, kC2_touch_pad_none), 1);
    ExpectInt("race centre pointer", C2TouchShouldDriveMenuPointer(1, kC2_touch_pad_none), 1);
    ExpectInt("race pad not pointer", C2TouchShouldDriveMenuPointer(1, kC2_touch_pad_accel), 0);
    ExpectInt("race steer not pointer", C2TouchShouldDriveMenuPointer(1, kC2_touch_pad_steer), 0);

    C2TouchNormToWindow(0.5f, 0.25f, 1280, 720, &wx, &wy);
    ExpectTrue("norm x mid", wx > 639.f && wx < 641.f);
    ExpectTrue("norm y quarter", wy > 179.f && wy < 181.f);

    ExpectInt("scroll up flick", C2TouchMenuScrollDelta(0.5f, 0.3f, 0.08f), 1);
    ExpectInt("scroll down flick", C2TouchMenuScrollDelta(0.5f, 0.7f, 0.08f), -1);
    ExpectInt("scroll deadzone", C2TouchMenuScrollDelta(0.5f, 0.52f, 0.08f), 0);

    /* Centre of the default layout stays free for taps during a race. */
    ExpectInt("race centre free", (int)C2TouchHitTest(&layout, 0.5f, 0.5f), (int)kC2_touch_pad_none);
    ExpectInt("centre drives pointer while racing",
        C2TouchShouldDriveMenuPointer(1, C2TouchHitTest(&layout, 0.5f, 0.5f)), 1);
}

/* Invariant: pad presses resolve through KEYMAP slots to engine key codes (incl. Escape on pause). */
static void test_codes_for_pad(void) {
    int mapping[77];
    int codes[8];
    int n;
    int i;

    for (i = 0; i < 77; i++) {
        mapping[i] = 11 + i;
    }
    /* Distinct, in-range codes for the slots the overlay uses. */
    mapping[C2_TOUCH_SLOT_PAUSE] = 63;
    mapping[C2_TOUCH_SLOT_LEFT] = 70;
    mapping[C2_TOUCH_SLOT_RIGHT] = 71;
    mapping[C2_TOUCH_SLOT_ACCEL] = 72;
    mapping[C2_TOUCH_SLOT_DEC] = 73;
    mapping[C2_TOUCH_SLOT_HANDBRAKE] = 106;
    mapping[C2_TOUCH_SLOT_REPAIR] = 45;
    mapping[C2_TOUCH_SLOT_RECOVER] = 60;
    mapping[C2_TOUCH_SLOT_CAMERA] = 23;

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_accel, mapping, 77, codes, &n);
    ExpectInt("accel one code", n, 1);
    ExpectInt("accel -> KEYMAP accel", codes[0], 72);

    /*
     * Brake = keyboard Down: DEC alone. A held HANDBRAKE blocks the engine's
     * N->R engage (!keys.brake), so the brake pad could never reverse (#95).
     */
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_brake, mapping, 77, codes, &n);
    ExpectInt("brake one code", n, 1);
    ExpectInt("brake -> DEC only (no handbrake)", codes[0], 73);

    /* Handbrake = keyboard Space: HANDBRAKE alone, no DEC. */
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_handbrake, mapping, 77, codes, &n);
    ExpectInt("handbrake one code", n, 1);
    ExpectInt("handbrake -> KEYMAP handbrake", codes[0], 106);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_repair, mapping, 77, codes, &n);
    ExpectInt("repair one code", n, 1);
    ExpectInt("repair -> KEYMAP repair", codes[0], 45);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_reset, mapping, 77, codes, &n);
    ExpectInt("reset one code", n, 1);
    ExpectInt("reset -> KEYMAP recover", codes[0], 60);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_camera, mapping, 77, codes, &n);
    ExpectInt("camera one code", n, 1);
    ExpectInt("camera -> KEYMAP camera", codes[0], 23);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_pause, mapping, 77, codes, &n);
    ExpectInt("pause two codes", n, 2);
    ExpectInt("pause -> KEYMAP pause", codes[0], 63);
    ExpectInt("pause also Escape", codes[1], C2_TOUCH_ENGINE_ESCAPE);
}

/* Invariant: pad edges still hit; just outside the radius is free; NULL layout is none;
 * steer is tested before accel so overlapping regions prefer steer (gameplay: left stick
 * cannot be stolen by a right-side pad that somehow overlaps). */
static void test_pad_edges_and_priority(void) {
    tC2_touch_layout layout;
    float edge_x;
    float out_x;
    int left = 0;
    int right = 0;

    ExpectInt("null layout is none", (int)C2TouchHitTest(NULL, 0.5f, 0.5f), (int)kC2_touch_pad_none);
    C2TouchDefaultLayout(&layout);

    /* Stay slightly inside the radius: float add/mul of cx+r can land outside r^2. */
    edge_x = layout.accel_cx + layout.accel_r * 0.999f;
    ExpectInt("accel near radius edge", (int)C2TouchHitTest(&layout, edge_x, layout.accel_cy),
        (int)kC2_touch_pad_accel);
    out_x = layout.accel_cx + layout.accel_r + 0.002f;
    ExpectInt("just outside accel", (int)C2TouchHitTest(&layout, out_x, layout.accel_cy),
        (int)kC2_touch_pad_none);

    /* Deadzone threshold: ax == -deadzone is left; just inside is idle. */
    C2TouchSteerFromOffset(-layout.steer_deadzone * layout.steer_r, 0.f, layout.steer_r,
        layout.steer_deadzone, &left, &right);
    ExpectInt("steer at -deadzone is left", left, 1);
    C2TouchSteerFromOffset(-(layout.steer_deadzone * layout.steer_r) + 0.001f * layout.steer_r, 0.f,
        layout.steer_r, layout.steer_deadzone, &left, &right);
    ExpectInt("steer inside deadzone idle", left | right, 0);

    /* Force an overlap: move accel onto the steer centre; hit-test must still report steer. */
    layout.accel_cx = layout.steer_cx;
    layout.accel_cy = layout.steer_cy;
    ExpectInt("steer wins overlap", (int)C2TouchHitTest(&layout, layout.steer_cx, layout.steer_cy),
        (int)kC2_touch_pad_steer);
}

/* Invariant: during a race every pad stays keys-only; only kC2_touch_pad_none drives the menu pointer. */
static void test_race_pads_exclusive(void) {
    static const tC2_touch_pad pads[] = {
        kC2_touch_pad_steer,
        kC2_touch_pad_accel,
        kC2_touch_pad_brake,
        kC2_touch_pad_handbrake,
        kC2_touch_pad_camera,
        kC2_touch_pad_pause,
        kC2_touch_pad_repair,
        kC2_touch_pad_reset,
    };
    size_t i;

    for (i = 0; i < sizeof(pads) / sizeof(pads[0]); i++) {
        ExpectInt("race pad not pointer", C2TouchShouldDriveMenuPointer(1, pads[i]), 0);
        ExpectInt("menu pad still pointer", C2TouchShouldDriveMenuPointer(0, pads[i]), 1);
    }
    ExpectInt("pointer enum is not a race pad hit", (int)kC2_touch_pad_pointer > (int)kC2_touch_pad_reset, 1);
}

/*
 * Invariant: the default handbrake and brake discs stay clear of each other;
 * if they did overlap, hit-test prefers the handbrake pad.
 */
static void test_handbrake_brake_discs(void) {
    tC2_touch_layout layout;
    float dx;
    float dy;
    float min_s;
    float r_hb;
    float r_brake;
    int w = 640;
    int h = 480;

    C2TouchDefaultLayout(&layout);
    min_s = (float)((w < h) ? w : h);
    r_hb = layout.handbrake_r * min_s;
    r_brake = layout.brake_r * min_s;
    dx = (layout.brake_cx - layout.handbrake_cx) * (float)w;
    dy = (layout.brake_cy - layout.handbrake_cy) * (float)h;
    ExpectTrue("handbrake/brake rims do not overlap",
        dx * dx + dy * dy > (r_hb + r_brake) * (r_hb + r_brake));

    /* Forced overlap: move brake onto the handbrake; hit-test must still report handbrake. */
    layout.brake_cx = layout.handbrake_cx;
    layout.brake_cy = layout.handbrake_cy;
    ExpectInt("handbrake wins brake overlap",
        (int)C2TouchHitTestDrawn(&layout, layout.handbrake_cx, layout.handbrake_cy, w, h),
        (int)kC2_touch_pad_handbrake);
}

/*
 * Invariant: on a wide window, a finger on the drawn pad (UI-rect space) hits,
 * while treating layout X as raw window-normalised (pre-fix bug) misses after
 * pillarbox mapping — matching C2_WIDESCREEN overlay vs finger coordinate space.
 */
static void test_widescreen_hitbox_mapping(void) {
    tC2_touch_layout layout;
    float ux = 0.f;
    float uy = 0.f;
    int ui_w = 0;
    int ui_h = 0;
    float win_nx;
    float reach_x;
    tC2_touch_pad pad;

    C2TouchDefaultLayout(&layout);

    /* 1920x1080 → UI rect is 1440x1080 centred (pillarbox x=240). */
    C2TouchWindowNormToUiNorm(0.5f, 0.5f, 1920, 1080, &ux, &uy, &ui_w, &ui_h);
    ExpectInt("wide UI width", ui_w, 1440);
    ExpectInt("wide UI height", ui_h, 1080);
    ExpectTrue("centre maps near UI mid-x", ux > 0.49f && ux < 0.51f);
    ExpectTrue("centre maps near UI mid-y", uy > 0.49f && uy < 0.51f);

    /* Finger on the accel pad centre in UI space, converted back to window norm. */
    win_nx = (240.f + layout.accel_cx * 1440.f) / 1920.f;
    C2TouchWindowNormToUiNorm(win_nx, layout.accel_cy, 1920, 1080, &ux, &uy, &ui_w, &ui_h);
    pad = C2TouchHitTestDrawn(&layout, ux, uy, ui_w, ui_h);
    ExpectInt("wide mapped accel hits", (int)pad, (int)kC2_touch_pad_accel);

    /* Old bug: treat layout cx as window-normalised X. After UI mapping that
     * sample sits past the drawn circle (right of the 4:3 pillarbox content). */
    C2TouchWindowNormToUiNorm(layout.accel_cx, layout.accel_cy, 1920, 1080, &ux, &uy, &ui_w, &ui_h);
    pad = C2TouchHitTestDrawn(&layout, ux, uy, ui_w, ui_h);
    ExpectInt("unmapped window-norm accel misses after UI map", (int)pad, (int)kC2_touch_pad_none);

    /* Drawn-space radius on 4:3: horizontal norm reach is r * min/w = r * 0.75. */
    reach_x = layout.accel_r * (480.f / 640.f);
    pad = C2TouchHitTestDrawn(&layout, layout.accel_cx + reach_x * 0.99f, layout.accel_cy, 640, 480);
    ExpectInt("4:3 drawn edge still hits", (int)pad, (int)kC2_touch_pad_accel);
    pad = C2TouchHitTestDrawn(&layout, layout.accel_cx + reach_x + 0.002f, layout.accel_cy, 640, 480);
    ExpectInt("4:3 beyond drawn radius misses", (int)pad, (int)kC2_touch_pad_none);
}

/* Invariant: out-of-range KEYMAP codes and steer pads emit nothing; truncated buffers still fill. */
static void test_codes_reject_invalid(void) {
    int mapping[77];
    int codes[8];
    int n;
    int i;

    for (i = 0; i < 77; i++) {
        mapping[i] = -1;
    }
    mapping[C2_TOUCH_SLOT_ACCEL] = 200; /* >= 151 → reject */
    mapping[C2_TOUCH_SLOT_DEC] = 73;
    mapping[C2_TOUCH_SLOT_HANDBRAKE] = 106;

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_accel, mapping, 77, codes, &n);
    ExpectInt("out-of-range accel yields no codes", n, 0);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_steer, mapping, 77, codes, &n);
    ExpectInt("steer pad emits no codes", n, 0);

    n = 1; /* only room for DEC */
    C2TouchCodesForPad(kC2_touch_pad_brake, mapping, 77, codes, &n);
    ExpectInt("brake truncated to one", n, 1);
    ExpectInt("brake first is dec", codes[0], 73);

    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_brake, NULL, 77, codes, &n);
    ExpectInt("null mapping clears count", n, 0);
}

/* Invariant: the edge layout pins pads to the physical window edges (same edge distance, in pixels, on any
 * aspect), keeps the default radii and heights, keeps every pad inside the window without overlaps, and
 * hit-tests in window space; a 4:3 window gives roughly the default 4:3 positions. */
static void test_edge_layout(void) {
    tC2_touch_layout e;
    tC2_touch_layout d;
    const float* pads[8][3];
    int i;
    int j;

    C2TouchDefaultLayout(&d);
    C2TouchEdgeLayout(&e, 2400, 1080);
    ExpectNear("steer 0.20 h from the left edge", e.steer_cx * 2400.f, 0.20f * 1080.f, 0.5);
    ExpectNear("accel 0.14 h from the right edge", (1.f - e.accel_cx) * 2400.f, 0.14f * 1080.f, 0.5);
    ExpectNear("camera 0.08 h from the right edge", (1.f - e.camera_cx) * 2400.f, 0.08f * 1080.f, 0.5);
    ExpectTrue("steer nearer the left edge than the 4:3 layout puts it",
        e.steer_cx * 2400.f < (420.f + d.steer_cx * 1440.f));
    ExpectTrue("radii unchanged", e.steer_r == d.steer_r && e.accel_r == d.accel_r);
    ExpectTrue("heights unchanged", e.steer_cy == d.steer_cy && e.brake_cy == d.brake_cy);

    pads[0][0] = &e.steer_cx; pads[0][1] = &e.steer_cy; pads[0][2] = &e.steer_r;
    pads[1][0] = &e.accel_cx; pads[1][1] = &e.accel_cy; pads[1][2] = &e.accel_r;
    pads[2][0] = &e.brake_cx; pads[2][1] = &e.brake_cy; pads[2][2] = &e.brake_r;
    pads[3][0] = &e.handbrake_cx; pads[3][1] = &e.handbrake_cy; pads[3][2] = &e.handbrake_r;
    pads[4][0] = &e.camera_cx; pads[4][1] = &e.camera_cy; pads[4][2] = &e.camera_r;
    pads[5][0] = &e.pause_cx; pads[5][1] = &e.pause_cy; pads[5][2] = &e.pause_r;
    pads[6][0] = &e.repair_cx; pads[6][1] = &e.repair_cy; pads[6][2] = &e.repair_r;
    pads[7][0] = &e.reset_cx; pads[7][1] = &e.reset_cy; pads[7][2] = &e.reset_r;
    for (i = 0; i < 8; i++) {
        float x = *pads[i][0] * 2400.f;
        float y = *pads[i][1] * 1080.f;
        float r = *pads[i][2] * 1080.f;
        ExpectTrue("pad inside the window", x - r >= 0.f && x + r <= 2400.f && y - r >= 0.f && y + r <= 1080.f);
        for (j = i + 1; j < 8; j++) {
            float dx = x - *pads[j][0] * 2400.f;
            float dy = y - *pads[j][1] * 1080.f;
            float rr = r + *pads[j][2] * 1080.f;
            ExpectTrue("pads do not overlap", dx * dx + dy * dy > rr * rr);
        }
    }

    ExpectInt("window-space hit on steer", C2TouchHitTestDrawn(&e, e.steer_cx, e.steer_cy, 2400, 1080),
        kC2_touch_pad_steer);
    ExpectInt("window-space hit on brake", C2TouchHitTestDrawn(&e, e.brake_cx, e.brake_cy, 2400, 1080),
        kC2_touch_pad_brake);
    ExpectInt("screen centre is no pad", C2TouchHitTestDrawn(&e, 0.5f, 0.5f, 2400, 1080), kC2_touch_pad_none);

    C2TouchEdgeLayout(&e, 640, 480);
    ExpectNear("4:3 window: steer near the default", e.steer_cx, d.steer_cx, 0.05);
    ExpectNear("4:3 window: accel near the default", e.accel_cx, d.accel_cx, 0.05);
    C2TouchEdgeLayout(&e, 0, 0);
    ExpectTrue("unknown window: default layout", e.steer_cx == d.steer_cx && e.accel_cx == d.accel_cx);
}

/* A finger event of finger pId at the pixel (pX, pY) of the 640x480 window that there is without a window. */
static int Finger(Uint32 pType, int pId, float pX, float pY) {
    SDL_Event event;

    memset(&event, 0, sizeof(event));
    event.type = pType;
    event.tfinger.fingerID = (SDL_FingerID)pId;
    event.tfinger.x = pX / 640.f;
    event.tfinger.y = pY / 480.f;
    return SDL3TouchHandleEvent(&event);
}

/* Invariant: in a race, a finger on a pad holds down the key that the player's key mapping has for it until the finger
 * leaves; a finger beside the pads does nothing to the keys. */
static void test_finger_presses_mapped_key(void) {
    int saved_racing = gProgram_state.racing;
    int saved_accel = gKey_mapping[C2_TOUCH_SLOT_ACCEL];
    tC2_touch_layout layout;
    int keys[151];
    int i, pressed;

    C2TouchDefaultLayout(&layout);
    SDL3TouchInit();
    gProgram_state.racing = 1;
    gKey_mapping[C2_TOUCH_SLOT_ACCEL] = 72;

    memset(keys, 0, sizeof(keys));
    ExpectInt("finger on gas is used", Finger(SDL_EVENT_FINGER_DOWN, 1, layout.accel_cx * 640.f, layout.accel_cy * 480.f), 1);
    SDL3TouchApplyKeys(keys, 5);
    for (i = 0, pressed = 0; i < 151; i++) {
        pressed += keys[i] != 0;
    }
    ExpectInt("the mapped key is down", keys[72], 5);
    ExpectInt("and no other", pressed, 1);

    memset(keys, 0, sizeof(keys));
    ExpectInt("finger up is used", Finger(SDL_EVENT_FINGER_UP, 1, layout.accel_cx * 640.f, layout.accel_cy * 480.f), 1);
    SDL3TouchApplyKeys(keys, 5);
    ExpectInt("the key is up again", keys[72], 0);

    /* Every new touch gets a new number: ones that are over must not use up the places for fingers. */
    for (i = 10; i < 30; i++) {
        ExpectInt("one more tap", Finger(SDL_EVENT_FINGER_DOWN, i, layout.accel_cx * 640.f, layout.accel_cy * 480.f), 1);
        Finger(SDL_EVENT_FINGER_UP, i, layout.accel_cx * 640.f, layout.accel_cy * 480.f);
    }

    gProgram_state.racing = saved_racing;
    gKey_mapping[C2_TOUCH_SLOT_ACCEL] = saved_accel;
}

/* Invariant: an action that the player gave to a button of a gamepad (keys 107 to 138) still works on the screen, when the
 * game itself reads the keys. */
static void test_finger_presses_gamepad_key(void) {
    int saved_racing = gProgram_state.racing;
    int saved_handbrake = gKey_mapping[C2_TOUCH_SLOT_HANDBRAKE];
    tC2_touch_layout layout;

    C2TouchDefaultLayout(&layout);
    SDL3TouchInit();
    gProgram_state.racing = 1;
    gKey_mapping[C2_TOUCH_SLOT_HANDBRAKE] = 109;
    memset(gKey_array, 0, sizeof(gKey_array));

    Finger(SDL_EVENT_FINGER_DOWN, 1, layout.handbrake_cx * 640.f, layout.handbrake_cy * 480.f);
    PollKeys();
    ExpectTrue("down", gKey_array[109] != 0);
    Finger(SDL_EVENT_FINGER_UP, 1, layout.handbrake_cx * 640.f, layout.handbrake_cy * 480.f);
    PollKeys();
    ExpectInt("up", gKey_array[109], 0);

    gProgram_state.racing = saved_racing;
    gKey_mapping[C2_TOUCH_SLOT_HANDBRAKE] = saved_handbrake;
}

/* Invariant: outside a race, a finger anywhere is the mouse with its left button down, at once; no pad presses a key,
 * even one that a finger still holds from the race. */
static void test_finger_is_the_mouse_in_menus(void) {
    int saved_racing = gProgram_state.racing;
    int saved_accel = gKey_mapping[C2_TOUCH_SLOT_ACCEL];
    tC2_touch_layout layout;
    int keys[151];

    C2TouchDefaultLayout(&layout);
    SDL3TouchInit();
    gKey_mapping[C2_TOUCH_SLOT_ACCEL] = 72;
    gProgram_state.racing = 1;
    Finger(SDL_EVENT_FINGER_DOWN, 1, layout.accel_cx * 640.f, layout.accel_cy * 480.f);
    gProgram_state.racing = 0;
    gMouse_in_use = 0;
    gMouseLButtonDown = false;

    memset(keys, 0, sizeof(keys));
    SDL3TouchApplyKeys(keys, 5);
    ExpectInt("no key in a menu", keys[72], 0);
    ExpectInt("finger is used", Finger(SDL_EVENT_FINGER_DOWN, 2, 100.f, 200.f), 1);
    ExpectNear("mouse x", gPD_mouse_position_x, 100., 0.01);
    ExpectNear("mouse y", gPD_mouse_position_y, 200., 0.01);
    ExpectInt("button down", gMouseLButtonDown, 1);
    ExpectInt("mouse in use", gMouse_in_use != 0, 1);
    Finger(SDL_EVENT_FINGER_UP, 2, 100.f, 200.f);
    ExpectInt("button up", gMouseLButtonDown, 0);

    SDL3TouchInit();
    gProgram_state.racing = saved_racing;
    gKey_mapping[C2_TOUCH_SLOT_ACCEL] = saved_accel;
}

static const tC2_test g_tests[] = {
    C2_TEST(layout_hit_regions),
    C2_TEST(powerup_pads),
    C2_TEST(slide_onto_pad),
    C2_TEST(menu_pointer_policy),
    C2_TEST(codes_for_pad),
    C2_TEST(pad_edges_and_priority),
    C2_TEST(race_pads_exclusive),
    C2_TEST(handbrake_brake_discs),
    C2_TEST(widescreen_hitbox_mapping),
    C2_TEST(codes_reject_invalid),
    C2_TEST(edge_layout),
    C2_TEST(finger_presses_mapped_key),
    C2_TEST(finger_presses_gamepad_key),
    C2_TEST(finger_is_the_mouse_in_menus),
};

int main(int argc, char** argv) {
    /* The controls look at this once. They are off by default on a computer. */
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), "C2_TOUCH_CONTROLS", "1", true);
    return C2_RUN_TESTS("touch", g_tests, argc, argv, NULL);
}
