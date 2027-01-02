/* Tests for the on-screen controls (src/android/touch.c, touch_layout.h): where the pads are, what a finger on them
 * presses, and how fingers work the menus. The controls are part of every SDL3 build, so this suite is too. */
#include "carpocalypse2_macros.h"
#include "globvars.h"
#include "graphics.h"
#include "input.h"
#include "controls.h"
#include "powerups.h"

#include "android/touch_layout.h"
#include "sdl3/touch.h"
#include "sdl3/sdl3_input.h"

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
    int i;
    float r;

    C2TouchDefaultLayout(&layout);
    ExpectInt("centre is not a pad", C2TouchHitTest(&layout, .5f, .5f), kC2_touch_pad_none);
    for (i = kC2_touch_pad_steer; i < kC2_touch_pad_pointer; ++i) {
        const tC2_touch_button* b = &layout.pad[i];
        ExpectInt("pad owns its centre", C2TouchHitTestDrawn(&layout, b->x, b->y, 640, 480), i);
        ExpectInt("race pad not pointer", C2TouchShouldDriveMenuPointer(1, (tC2_touch_pad)i), 0);
        ExpectInt("menu pad still pointer", C2TouchShouldDriveMenuPointer(0, (tC2_touch_pad)i), 1);
    }
    r = layout.pad[kC2_touch_pad_steer].r;
    C2TouchSteerFromOffset(-r, 0.f, r, layout.steer_deadzone, &left, &right);
    ExpectInt("full left stick", left, 1);
    ExpectInt("full left not right", right, 0);
    C2TouchSteerFromOffset(r, 0.f, r, layout.steer_deadzone, &left, &right);
    ExpectInt("full right stick", right, 1);
    ExpectInt("full right not left", left, 0);
    C2TouchSteerFromOffset(0.f, 0.f, r, layout.steer_deadzone, &left, &right);
    ExpectInt("deadzone left", left, 0);
    ExpectInt("deadzone right", right, 0);
}

/* USE, the two inventory directions and both halves of boost must honour
 * bindings even when a player puts an action on a gamepad key. */
static void test_powerup_pads(void) {
    int mapping[77];
    int codes[8];
    int n;
    int i;

    for (i = 0; i < 77; i++) {
        mapping[i] = -2;
    }
    mapping[61] = 123;
    mapping[63] = 104;
    mapping[64] = 105;

    mapping[49] = 72;
    n = 2;
    C2TouchCodesForPad(kC2_touch_pad_boost, mapping, 77, codes, &n);
    ExpectTrue("boost uses both bindings", n == 2 && codes[0] == 72 && codes[1] == 123);
    n = 1;
    C2TouchCodesForPad(kC2_touch_pad_boost, mapping, 77, codes, &n);
    ExpectTrue("gas first when truncated", n == 1 && codes[0] == 72);
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_powerup, mapping, 77, codes, &n);
    ExpectInt("USE sends keymap slot 61", n == 1 && codes[0] == 123, 1);
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_inv_prev, mapping, 77, codes, &n);
    ExpectInt("prev follows KEYMAP", n == 1 && codes[0] == 104, 1);
    n = 8;
    C2TouchCodesForPad(kC2_touch_pad_inv_next, mapping, 77, codes, &n);
    ExpectInt("next follows KEYMAP", n == 1 && codes[0] == 105, 1);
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
    edge_x = layout.pad[kC2_touch_pad_accel].x + layout.pad[kC2_touch_pad_accel].r * 0.999f;
    ExpectInt("accel near radius edge", (int)C2TouchHitTest(&layout, edge_x, layout.pad[kC2_touch_pad_accel].y),
        (int)kC2_touch_pad_accel);
    out_x = layout.pad[kC2_touch_pad_accel].x + layout.pad[kC2_touch_pad_accel].r + 0.002f;
    ExpectInt("just outside accel", (int)C2TouchHitTest(&layout, out_x, layout.pad[kC2_touch_pad_accel].y),
        (int)kC2_touch_pad_none);

    /* Deadzone threshold: ax == -deadzone is left; just inside is idle. */
    C2TouchSteerFromOffset(-layout.steer_deadzone * layout.pad[kC2_touch_pad_steer].r, 0.f, layout.pad[kC2_touch_pad_steer].r,
        layout.steer_deadzone, &left, &right);
    ExpectInt("steer at -deadzone is left", left, 1);
    C2TouchSteerFromOffset(-(layout.steer_deadzone * layout.pad[kC2_touch_pad_steer].r) + 0.001f * layout.pad[kC2_touch_pad_steer].r, 0.f,
        layout.pad[kC2_touch_pad_steer].r, layout.steer_deadzone, &left, &right);
    ExpectInt("steer inside deadzone idle", left | right, 0);

    /* Force an overlap: move accel onto the steer centre; hit-test must still report steer. */
    layout.pad[kC2_touch_pad_accel].x = layout.pad[kC2_touch_pad_steer].x;
    layout.pad[kC2_touch_pad_accel].y = layout.pad[kC2_touch_pad_steer].y;
    ExpectInt("steer wins overlap", (int)C2TouchHitTest(&layout, layout.pad[kC2_touch_pad_steer].x, layout.pad[kC2_touch_pad_steer].y),
        (int)kC2_touch_pad_steer);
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
    r_hb = layout.pad[kC2_touch_pad_handbrake].r * min_s;
    r_brake = layout.pad[kC2_touch_pad_brake].r * min_s;
    dx = (layout.pad[kC2_touch_pad_brake].x - layout.pad[kC2_touch_pad_handbrake].x) * (float)w;
    dy = (layout.pad[kC2_touch_pad_brake].y - layout.pad[kC2_touch_pad_handbrake].y) * (float)h;
    ExpectTrue("handbrake/brake rims do not overlap",
        dx * dx + dy * dy > (r_hb + r_brake) * (r_hb + r_brake));

    /* Forced overlap: move brake onto the handbrake; hit-test must still report handbrake. */
    layout.pad[kC2_touch_pad_brake].x = layout.pad[kC2_touch_pad_handbrake].x;
    layout.pad[kC2_touch_pad_brake].y = layout.pad[kC2_touch_pad_handbrake].y;
    ExpectInt("handbrake wins brake overlap",
        (int)C2TouchHitTestDrawn(&layout, layout.pad[kC2_touch_pad_handbrake].x, layout.pad[kC2_touch_pad_handbrake].y, w, h),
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
    win_nx = (240.f + layout.pad[kC2_touch_pad_accel].x * 1440.f) / 1920.f;
    C2TouchWindowNormToUiNorm(win_nx, layout.pad[kC2_touch_pad_accel].y, 1920, 1080, &ux, &uy, &ui_w, &ui_h);
    pad = C2TouchHitTestDrawn(&layout, ux, uy, ui_w, ui_h);
    ExpectInt("wide mapped accel hits", (int)pad, (int)kC2_touch_pad_accel);

    /* Old bug: treat layout cx as window-normalised X. After UI mapping that
     * sample sits past the drawn circle (right of the 4:3 pillarbox content). */
    C2TouchWindowNormToUiNorm(layout.pad[kC2_touch_pad_accel].x, layout.pad[kC2_touch_pad_accel].y, 1920, 1080, &ux, &uy, &ui_w, &ui_h);
    pad = C2TouchHitTestDrawn(&layout, ux, uy, ui_w, ui_h);
    ExpectInt("unmapped window-norm accel misses after UI map", (int)pad, (int)kC2_touch_pad_none);

    /* Drawn-space radius on 4:3: horizontal norm reach is r * min/w = r * 0.75. */
    reach_x = layout.pad[kC2_touch_pad_accel].r * (480.f / 640.f);
    pad = C2TouchHitTestDrawn(&layout, layout.pad[kC2_touch_pad_accel].x + reach_x * 0.99f, layout.pad[kC2_touch_pad_accel].y, 640, 480);
    ExpectInt("4:3 drawn edge still hits", (int)pad, (int)kC2_touch_pad_accel);
    pad = C2TouchHitTestDrawn(&layout, layout.pad[kC2_touch_pad_accel].x + reach_x + 0.002f, layout.pad[kC2_touch_pad_accel].y, 640, 480);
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

/* Every pad stays reachable and clear of all the others from 4:3 to 20:8.
 * Only the road in the centre gets wider. */
static void test_edge_layout(void) {
    static const int widths[] = { 640, 854, 1067, 1200 };
    tC2_touch_layout e, d;
    int i, j, k;

    C2TouchDefaultLayout(&d);
    for (k = 0; k < (int)CARPOCALYPSE2_ASIZE(widths); ++k) {
        int w = widths[k];
        C2TouchEdgeLayout(&e, w, 480);
        for (i = kC2_touch_pad_steer; i < kC2_touch_pad_pointer; ++i) {
            const tC2_touch_button* a = &e.pad[i];
            float x = a->x * w;
            float y = a->y * 480;
            float r = a->r * 480;

            ExpectInt("pad centre maps back to itself", C2TouchHitTestDrawn(&e, a->x, a->y, w, 480), i);
            ExpectNear("height stays put", a->y, d.pad[i].y, .0001);
            ExpectNear("size stays put", a->r, d.pad[i].r, .0001);
            ExpectTrue("inside panel", x >= r && x + r <= w && y >= r && y + r <= 480);
            ExpectNear("edge offset independent of aspect", x < w / 2 ? x : w - x,
                d.pad[i].x < .5f ? d.pad[i].x * 640 : (1.f - d.pad[i].x) * 640, .01);
            for (j = i + 1; j < kC2_touch_pad_pointer; ++j) {
                const tC2_touch_button* b = &e.pad[j];
                float rr = (a->r + b->r) * 480.f - .01f;
                float dx = x - b->x * w;
                float dy = y - b->y * 480;
                ExpectTrue("button boxes don't overlap", dx >= rr || dx <= -rr || dy >= rr || dy <= -rr);
            }
        }
        ExpectInt("screen centre free", C2TouchHitTestDrawn(&e, .5f, .5f, w, 480), kC2_touch_pad_none);
    }
    C2TouchEdgeLayout(&e, 0, 0);
    ExpectTrue("unknown window: default layout", e.pad[kC2_touch_pad_steer].x == d.pad[kC2_touch_pad_steer].x
        && e.pad[kC2_touch_pad_accel].x == d.pad[kC2_touch_pad_accel].x);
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
    float x, y;
    int i, pressed;

    C2TouchDefaultLayout(&layout);
    x = layout.pad[kC2_touch_pad_accel].x * 640.f;
    y = layout.pad[kC2_touch_pad_accel].y * 480.f;
    SDL3TouchInit();
    gProgram_state.racing = 1;
    gKey_mapping[C2_TOUCH_SLOT_ACCEL] = 72;

    memset(keys, 0, sizeof(keys));
    ExpectInt("finger on gas is used", Finger(SDL_EVENT_FINGER_DOWN, 1, x, y), 1);
    SDL3TouchApplyKeys(keys, 5);
    for (i = 0, pressed = 0; i < 151; i++) {
        pressed += keys[i] != 0;
    }
    ExpectInt("the mapped key is down", keys[72], 5);
    ExpectInt("and no other", pressed, 1);

    memset(keys, 0, sizeof(keys));
    ExpectInt("finger up is used", Finger(SDL_EVENT_FINGER_UP, 1, x, y), 1);
    SDL3TouchApplyKeys(keys, 5);
    ExpectInt("the key is up again", keys[72], 0);

    /* Every new touch gets a new number: ones that are over must not use up the places for fingers. */
    for (i = 10; i < 30; i++) {
        ExpectInt("one more tap", Finger(SDL_EVENT_FINGER_DOWN, i, x, y), 1);
        Finger(SDL_EVENT_FINGER_UP, i, x, y);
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

    Finger(SDL_EVENT_FINGER_DOWN, 1, layout.pad[kC2_touch_pad_handbrake].x * 640.f, layout.pad[kC2_touch_pad_handbrake].y * 480.f);
    PollKeys();
    ExpectTrue("down", gKey_array[109] != 0);
    Finger(SDL_EVENT_FINGER_UP, 1, layout.pad[kC2_touch_pad_handbrake].x * 640.f, layout.pad[kC2_touch_pad_handbrake].y * 480.f);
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
    Finger(SDL_EVENT_FINGER_DOWN, 1, layout.pad[kC2_touch_pad_accel].x * 640.f, layout.pad[kC2_touch_pad_accel].y * 480.f);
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

/* A thumb can press gas and USE together immediately, then roll off USE without
 * releasing gas. Steering belongs to another finger and survives a cancellation. */
static void test_throttle_gesture(void) {
    tC2_touch_layout l;
    int keys[151] = { 0 };
    int saved[77];
    int racing = gProgram_state.racing;
    float x, y;

    memcpy(saved, gKey_mapping, sizeof(saved));
    C2TouchDefaultLayout(&l);
    x = l.pad[kC2_touch_pad_accel].x * 640.f;
    y = l.pad[kC2_touch_pad_accel].y * 480.f;
    gProgram_state.racing = 1;
    gKey_mapping[49] = 86;
    gKey_mapping[61] = 87;
    gKey_mapping[47] = 88;
    SDL3TouchInit();
    Finger(SDL_EVENT_FINGER_DOWN, 2, l.pad[kC2_touch_pad_steer].x * 640.f - 40.f, l.pad[kC2_touch_pad_steer].y * 480.f);
    Finger(SDL_EVENT_FINGER_DOWN, 1, x, l.pad[kC2_touch_pad_boost].y * 480.f);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("one thumb holds gas", keys[86], 1);
    ExpectInt("same thumb holds USE", keys[87], 1);
    ExpectInt("other thumb steers", keys[88], 1);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x, y);
    SDL3TouchApplyKeys(keys, 2);
    ExpectInt("roll back keeps gas", keys[86], 2);
    ExpectInt("roll back releases USE", keys[87], 1);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x, y - 75.f);
    SDL3TouchApplyKeys(keys, 3);
    ExpectInt("roll up still holds gas", keys[86], 3);
    ExpectInt("roll up engages USE", keys[87], 3);
    keys[87] = 0;
    Finger(SDL_EVENT_FINGER_MOTION, 1, x, y - 51.f);
    SDL3TouchApplyKeys(keys, 3);
    ExpectInt("seam jitter keeps USE", keys[87], 3);
    Finger(SDL_EVENT_FINGER_CANCELED, 1, x, y);
    SDL3TouchApplyKeys(keys, 4);
    ExpectInt("cancel releases gas", keys[86], 3);
    ExpectInt("cancel releases USE", keys[87], 3);
    ExpectInt("cancel leaves other thumb alone", keys[88], 4);
    Finger(SDL_EVENT_FINGER_UP, 2, 0, 0);
    SDL3TouchInit();
    memcpy(gKey_mapping, saved, sizeof(saved));
    gProgram_state.racing = racing;
}

/* Tap between polls and swipe both ways while holding gas. A held drag does not
 * repeat. Inventory keys use the player's bindings, never bare Escape (63). */
static void test_inventory_gesture(void) {
    tC2_touch_layout l;
    int keys[151] = { 0 };
    int saved[77];
    int racing = gProgram_state.racing;
    float x, y;

    memcpy(saved, gKey_mapping, sizeof(saved));
    C2TouchDefaultLayout(&l);
    x = l.pad[kC2_touch_pad_accel].x * 640.f;
    y = l.pad[kC2_touch_pad_accel].y * 480.f;
    gProgram_state.racing = 1;
    gKey_mapping[49] = 86;
    gKey_mapping[61] = 87;
    gKey_mapping[63] = 104;
    gKey_mapping[64] = 105;
    SDL3TouchInit();
    Finger(SDL_EVENT_FINGER_DOWN, 1, x, y);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x - 12.f, y);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("small drift ignored", keys[104], 0);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x - 54.f, y);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("swipe left selects previous", keys[104], 1);
    ExpectInt("no accidental use", keys[87], 0);
    ExpectInt("no Escape", keys[63], 0);
    memset(keys, 0, sizeof(keys));
    Finger(SDL_EVENT_FINGER_MOTION, 1, x - 65.f, y);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("no repeat", keys[104], 0);
    ExpectInt("still on gas", keys[86], 1);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x, y);
    Finger(SDL_EVENT_FINGER_MOTION, 1, x + 54.f, y);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("swipe right selects next", keys[105], 1);
    Finger(SDL_EVENT_FINGER_UP, 1, x, y);
    memset(keys, 0, sizeof(keys));
    SDL3TouchApplyKeys(keys, 1);
    Finger(SDL_EVENT_FINGER_DOWN, 3, l.pad[kC2_touch_pad_inv_prev].x * 640.f, l.pad[kC2_touch_pad_inv_prev].y * 480.f);
    Finger(SDL_EVENT_FINGER_UP, 3, 0, 0);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("short tap survives", keys[104], 1);
    ExpectInt("selector does not accelerate", keys[86], 0);
    SDL3TouchInit();
    memcpy(gKey_mapping, saved, sizeof(saved));
    gProgram_state.racing = racing;
}

/* Use the actual keyboard poll, rising-edge detector and inventory handlers.
 * Two taps between frames must select twice, with a released frame in between. */
static void test_fast_inventory_taps(void) {
    tC2_touch_layout layout;
    tC2_touch_button prev;
    tPowerup items[3] = { 0 };
    tPowerup* powerups = gPowerup_array;
    int inventory[20], mapping[77];
    int racing = gProgram_state.racing;
    int selected = gInventory_selected;
    int cycling = gInventory_cycling;
    tU32 timeout = gInventory_timeout;
    int wait_for_release = gINT_006a0a5c;
    int i;

    memcpy(inventory, gInventory, sizeof(inventory));
    memcpy(mapping, gKey_mapping, sizeof(mapping));
    SDL3TouchInit();
    C2TouchDefaultLayout(&layout);
    prev = layout.pad[kC2_touch_pad_inv_prev];
    gProgram_state.racing = 1;
    gInventory_selected = 0;
    gPowerup_array = items;
    for (i = 0; i < 20; ++i) {
        gInventory[i] = i < 3 ? i : -1;
    }
    for (i = 0; i < 77; ++i) {
        gKey_mapping[i] = 12;
    }
    gKey_mapping[63] = 38;
    gKey_mapping[64] = 39;
    /* Install the SDL scan codes so PollKeys can also observe a key release. */
    KeyBegin();
    ResetPollKeys();
    for (i = 0; i < 2; ++i) {
        Finger(SDL_EVENT_FINGER_DOWN, 3, prev.x * 640.f, prev.y * 480.f);
        Finger(SDL_EVENT_FINGER_UP, 3, prev.x * 640.f, prev.y * 480.f);
    }
    for (i = 0; i < 4; ++i) {
        CyclePollKeys();
        PollKeys();
        CheckToggles(1);
        ExpectInt("one step per tap", gInventory_selected, i < 2 ? 1 : 2);
    }
    gPowerup_array = powerups;
    gInventory_selected = selected;
    gInventory_timeout = timeout;
    gInventory_cycling = cycling;
    gINT_006a0a5c = wait_for_release;
    gProgram_state.racing = racing;
    memcpy(gInventory, inventory, sizeof(inventory));
    memcpy(gKey_mapping, mapping, sizeof(mapping));
    SDL3TouchInit();
    ResetPollKeys();
}

/* Entering replay must drop the pending selector tap and both throttle actions.
 * A new touch where the gas used to be now clicks the replay interface. */
static void test_replay_releases_controls(void) {
    tC2_touch_layout layout;
    tC2_touch_button boost, next;
    int racing = gProgram_state.racing;
    int replay = gAction_replay_mode;
    int saved_mouse = gMouse_in_use;
    int keys[151] = { 0 };
    int i;

    SDL3TouchInit();
    C2TouchDefaultLayout(&layout);
    boost = layout.pad[kC2_touch_pad_boost];
    next = layout.pad[kC2_touch_pad_inv_next];
    gProgram_state.racing = 1;
    gAction_replay_mode = 0;
    Finger(SDL_EVENT_FINGER_DOWN, 1, boost.x * 640.f, boost.y * 480.f);
    Finger(SDL_EVENT_FINGER_DOWN, 2, next.x * 640.f, next.y * 480.f);
    gAction_replay_mode = 1;
    SDL3TouchApplyKeys(keys, 1);
    Finger(SDL_EVENT_FINGER_DOWN, 3, boost.x * 640.f, boost.y * 480.f);
    ExpectTrue("replay takes mouse input", gMouseLButtonDown);
    Finger(SDL_EVENT_FINGER_UP, 3, 0, 0);
    gAction_replay_mode = 0;
    SDL3TouchApplyKeys(keys, 1);
    for (i = 0; i < 151; ++i) {
        ExpectInt("no stale control", keys[i], 0);
    }
    gProgram_state.racing = racing;
    gAction_replay_mode = replay;
    gMouse_in_use = saved_mouse;
    SDL3TouchInit();
}

/* Software uses the same tiles as the phone. The two throttle halves should
 * light together, while a press of the round bolt lights only standalone USE. */
static void test_throttle_picture(void) {
    static br_uint_16 pixels[480][640];
    br_pixelmap screen = { 0 };
    tC2_touch_layout layout;
    int racing = gProgram_state.racing;
    int keys[151] = { 0 };
    int x, gas, boost, use_x, use_y;
    int saved_gas = gKey_mapping[49], saved_use = gKey_mapping[61];
    br_uint_16 idle_gas, idle_boost, idle_use;

    SDL3TouchInit();
    C2TouchDefaultLayout(&layout);
    screen.type = BR_PMT_RGB_565;
    screen.width = 640;
    screen.height = 480;
    screen.row_bytes = sizeof(pixels[0]);
    screen.pixels = pixels;
    gProgram_state.racing = 1;
    gKey_mapping[49] = 86;
    gKey_mapping[61] = 87;
    x = (int)(layout.pad[kC2_touch_pad_accel].x * 640.f);
    gas = (int)(layout.pad[kC2_touch_pad_accel].y * 480.f);
    boost = (int)(layout.pad[kC2_touch_pad_boost].y * 480.f);
    use_x = (int)(layout.pad[kC2_touch_pad_powerup].x * 640.f);
    use_y = (int)(layout.pad[kC2_touch_pad_powerup].y * 480.f);
    SDL3TouchDrawOverlay(&screen);
    idle_gas = pixels[gas][x - 26];
    idle_boost = pixels[boost][x - 26];
    idle_use = pixels[use_y][use_x];
    ExpectInt("road remains clear", pixels[240][320], 0);
    Finger(SDL_EVENT_FINGER_DOWN, 1, (float)x, (float)boost);
    SDL3TouchDrawOverlay(&screen);
    ExpectTrue("lit gas", pixels[gas][x - 26] != idle_gas);
    ExpectTrue("lit combo", pixels[boost][x - 26] != idle_boost);
    ExpectInt("standalone USE stays idle", pixels[use_y][use_x], idle_use);
    Finger(SDL_EVENT_FINGER_UP, 1, (float)x, (float)boost);
    Finger(SDL_EVENT_FINGER_DOWN, 1, (float)use_x, (float)use_y);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("standalone use", keys[87], 1);
    ExpectInt("no gas", keys[86], 0);
    memset(pixels, 0, sizeof(pixels));
    SDL3TouchDrawOverlay(&screen);
    ExpectTrue("lit standalone USE", pixels[use_y][use_x] != idle_use);
    ExpectInt("gas idle", pixels[gas][x - 26], idle_gas);
    gKey_mapping[49] = saved_gas;
    gKey_mapping[61] = saved_use;
    SDL3TouchInit();
    gProgram_state.racing = racing;
}

static const tC2_test g_tests[] = {
    C2_TEST(throttle_gesture),
    C2_TEST(inventory_gesture),
    C2_TEST(fast_inventory_taps),
    C2_TEST(replay_releases_controls),
    C2_TEST(throttle_picture),
    C2_TEST(layout_hit_regions),
    C2_TEST(powerup_pads),
    C2_TEST(menu_pointer_policy),
    C2_TEST(codes_for_pad),
    C2_TEST(pad_edges_and_priority),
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
