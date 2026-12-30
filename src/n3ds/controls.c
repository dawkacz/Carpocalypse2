/* The console's buttons and a finger on the lower screen, as the keys and the mouse of the game.
 *
 * In a race, a button presses the key that the player's KEYMAP_*.TXT has for its action. Everywhere else the buttons are
 * the few keys that menus know. The circle pad steers through SDL, like the stick of any gamepad (joysticks.c). */
#include "controls.h"

#include "race_panel.h"
#include "second_screen.h"

#include "sdl3/touch.h"

#include "globvars.h"
#include "graphics.h"
#include "input.h"

#include <string.h>

/* What an action is in gKey_mapping. Below 0: a key code of its own, which is not in there. */
enum {
    SLOT_PAUSE = 0,
    SLOT_REPAIR = 45,
    SLOT_LEFT = 47,
    SLOT_RIGHT = 48,
    SLOT_ACCELERATE = 49,
    SLOT_BRAKE = 50,
    SLOT_HANDBRAKE = 54,
    SLOT_RECOVER = 60,
    SLOT_POWERUP = 61,
    SLOT_PREVIOUS_POWERUP = 63,
    SLOT_NEXT_POWERUP = 64,
    SLOT_BUY_ARMOUR = 67,
    SLOT_BUY_POWER = 68,
    SLOT_BUY_OFFENCE = 69,
    SLOT_CAMERA = 72
};
enum {
    KEY_CODE_RETURN = 51,
    KEY_CODE_ESCAPE = 63,
    KEY_CODE_LEFT = 70,
    KEY_CODE_RIGHT = 71,
    KEY_CODE_UP = 72,
    KEY_CODE_DOWN = 73
};
#define KEY_CODES 151
#define KEY_CODE(code) (-(code))

typedef struct tButton_key {
    unsigned buttons;   /* any of these */
    int key;            /* a slot of gKey_mapping, or KEY_CODE() */
} tButton_key;

static const tButton_key kRace_keys[] = {
    { kButton_a, SLOT_ACCELERATE },
    { kButton_b, SLOT_BRAKE },
    { kButton_r | kButton_zr, SLOT_HANDBRAKE },
    { kButton_l | kButton_zl, SLOT_POWERUP },
    { kButton_x, SLOT_CAMERA },
    { kButton_y, SLOT_REPAIR },
    { kButton_select, SLOT_RECOVER },
    { kButton_left, SLOT_LEFT },
    { kButton_right, SLOT_RIGHT },
    { kButton_down, SLOT_PREVIOUS_POWERUP },
    { kButton_up, SLOT_NEXT_POWERUP },
    { kButton_start, SLOT_PAUSE },
};

static const tButton_key kMenu_keys[] = {
    { kButton_a, KEY_CODE(KEY_CODE_RETURN) },
    { kButton_b | kButton_start, KEY_CODE(KEY_CODE_ESCAPE) },
    { kButton_left | kButton_circle_left, KEY_CODE(KEY_CODE_LEFT) },
    { kButton_right | kButton_circle_right, KEY_CODE(KEY_CODE_RIGHT) },
    { kButton_up | kButton_circle_up, KEY_CODE(KEY_CODE_UP) },
    { kButton_down | kButton_circle_down, KEY_CODE(KEY_CODE_DOWN) },
};

/* The same for the buttons on the race panel. The map is not one of the game's. */
static const int kPanel_keys[kSecond_screen_button_count] = {
    [kSecond_screen_previous] = SLOT_PREVIOUS_POWERUP,
    [kSecond_screen_use] = SLOT_POWERUP,
    [kSecond_screen_next] = SLOT_NEXT_POWERUP,
    [kSecond_screen_repair] = SLOT_REPAIR,
    [kSecond_screen_recover] = SLOT_RECOVER,
    [kSecond_screen_camera] = SLOT_CAMERA,
    [kSecond_screen_buy_armour] = SLOT_BUY_ARMOUR,
    [kSecond_screen_buy_power] = SLOT_BUY_POWER,
    [kSecond_screen_buy_offence] = SLOT_BUY_OFFENCE,
};

/* So often the game reads a key that a finger has tapped, however short that was: a tap can begin and end between two
 * pictures. */
#define TAP_READS 4

/* The screen feels one finger. */
static struct {
    int down;
    int is_mouse;                   /* it came down on a menu */
    tSecond_screen_button button;   /* or on this button of the panel */
    int reads_left[kSecond_screen_button_count];
} g_finger;

/* Whether the player was driving at the last read, and the buttons held when leaving the car. They press nothing until they
 * are let go. Otherwise the gas pedal would choose the first line of the menu that comes after a race. */
static int g_was_racing;
static unsigned g_ignored;

/* sdl3.c: the mouse that the game reads. */
extern bool gMouseLButtonDown;
extern float gPD_mouse_position_x;
extern float gPD_mouse_position_y;
extern float gCursorPos_LastClick_x;
extern float gCursorPos_LastClick_y;
extern bool gCursorPos_LastClick_Valid;

int SDL3TouchControlsEnabled(void) {
    return 1;
}

void SDL3TouchInit(void) {
    memset(&g_finger, 0, sizeof(g_finger));
    g_was_racing = 0;
    g_ignored = 0;
    /* A finger is the mouse only when this file says so. */
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
}

int Controls_FingerIsMouse(void) {
    return !RacePanel_IsUp();
}

unsigned Controls_PressedPanelButtons(void) {
    return g_finger.down && !g_finger.is_mouse ? 1u << g_finger.button : 0;
}

/* The mouse is at a point of the lower screen, in its pixels (carpocalypse2_WindowToGamePosition). */
static void MoveMouse(float x, float y) {
    gPD_mouse_position_x = x;
    gPD_mouse_position_y = y;
    /* Menus follow the mouse from this very picture on, not only once the game has seen it move. */
    gMouse_in_use = 1;
}

static int FingerDown(float x, float y) {
    if (Controls_FingerIsMouse()) {
        g_finger.is_mouse = 1;
        g_finger.button = kSecond_screen_no_button;
        MoveMouse(x, y);
        gMouseLButtonDown = true;
        gCursorPos_LastClick_x = x;
        gCursorPos_LastClick_y = y;
        gCursorPos_LastClick_Valid = true;
    } else {
        g_finger.is_mouse = 0;
        g_finger.button = SecondScreen_ButtonAt((int)x, (int)y);
        if (g_finger.button == kSecond_screen_map) {
            RacePanel_ChangeZoom();
        } else {
            g_finger.reads_left[g_finger.button] = TAP_READS;
        }
    }
    g_finger.down = 1;
    return 1;
}

/* Return nonzero for a handled touch. SDL's 3DS driver divides by the last pixel index
 * (319 or 239). Round back to the same pixel for both panel buttons and menu clicks. */
int SDL3TouchHandleEvent(const SDL_Event* event) {
    float x = SDL_roundf(event->tfinger.x * (SECOND_SCREEN_W - 1));
    float y = SDL_roundf(event->tfinger.y * (SECOND_SCREEN_H - 1));

    switch (event->type) {
    case SDL_EVENT_FINGER_DOWN:
        return FingerDown(x, y);
    case SDL_EVENT_FINGER_MOTION:
        if (g_finger.down && g_finger.is_mouse) {
            MoveMouse(x, y);
        }
        return 1;
    case SDL_EVENT_FINGER_UP:
    case SDL_EVENT_FINGER_CANCELED:
        if (g_finger.down && g_finger.is_mouse) {
            gMouseLButtonDown = false;
        }
        g_finger.down = 0;
        return 1;
    default:
        return 0;
    }
}

static void PressKey(int* pKeys, int pMark, int key) {
    int code = key < 0 ? -key : gKey_mapping[key];

    if (code >= 0 && code < KEY_CODES) {
        pKeys[code] = pMark;
    }
}

/* Mark the keys for this poll in pKeys. Mirroring the upper screen changes touch, never the driving buttons. */
void SDL3TouchApplyKeys(int* pKeys, int pMark) {
    int racing = RacePanel_IsDriving();
    unsigned held = Console_Buttons();
    const tButton_key* keys = racing ? kRace_keys : kMenu_keys;
    size_t count = racing ? SDL_arraysize(kRace_keys) : SDL_arraysize(kMenu_keys);
    size_t i;

    if (g_was_racing && !racing) {
        g_ignored = held;
        /* A touch that began on a race button cannot resume its action after a menu or replay.
         * Keep a new menu click if SDL has already delivered it before this poll. */
        if (!g_finger.is_mouse) {
            g_finger.down = 0;
        }
        memset(g_finger.reads_left, 0, sizeof(g_finger.reads_left));
    }
    g_was_racing = racing;
    g_ignored &= held;
    if (racing) {
        g_ignored = 0;
    }
    for (i = 0; i < count; i++) {
        if (held & ~g_ignored & keys[i].buttons) {
            PressKey(pKeys, pMark, keys[i].key);
        }
    }
    if (!racing) {
        return;
    }
    if (held & kButton_start) {
        /* As the pause key does, and Escape, which some of the game asks for by its code. */
        PressKey(pKeys, pMark, KEY_CODE(KEY_CODE_ESCAPE));
    }
    for (i = kSecond_screen_previous; i < kSecond_screen_button_count; i++) {
        if (g_finger.reads_left[i] > 0 || (Controls_PressedPanelButtons() & (1u << i))) {
            PressKey(pKeys, pMark, kPanel_keys[i]);
        }
        if (g_finger.reads_left[i] > 0) {
            g_finger.reads_left[i]--;
        }
    }
}

/* The buttons to touch are on the lower screen, not over the game (hwrend.c draws them). */
void SDL3TouchDrawOverlay(br_pixelmap* back_screen) {
    (void)back_screen;
}
