#include "joysticks.h"

#include "sdl3_input.h"
#include "touch.h"

#include "c2_dinput.h"
#include "displays.h"
#include "globvars.h"
#include "joystick.h"
#include "platform.h"

/* input.c: how often the game has read the keys since it last forgot them, which marks a key that is down. */
extern int gKey_poll_counter;

/* The first of the 32 keys that are the buttons of the current joystick. */
#define JOYSTICK_FIRST_KEY 107

/* The original's dead zone, 1000 of DirectInput's 10000 (Win32DInputJoystickEnum, 0x00459c70), in SDL's units. */
#define JOYSTICK_DEAD_ZONE 3277

/* How far a trigger has to be pulled to be a button that is down. */
#define JOYSTICK_TRIGGER_DOWN 0x4000

tJoystick_info g_Joystick_infos[16];
int g_Count_Joystick_infos;

/* What the original code knows of a joystick (c2_dinput.h). Its device only says that there is one. */
void* gDirectInputJoystickDevices[16];
tDirectInputJoystickInfo gDirectInputJoystickInfos[16];

/* What the game's buttons are on a gamepad; the triggers are none of SDL's buttons. */
static const SDL_GamepadButton kButtons[kJoystick_button_count] = {
    SDL_GAMEPAD_BUTTON_SOUTH,
    SDL_GAMEPAD_BUTTON_EAST,
    SDL_GAMEPAD_BUTTON_WEST,
    SDL_GAMEPAD_BUTTON_NORTH,
    SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER,
    SDL_GAMEPAD_BUTTON_INVALID, /* kJoystick_button_left_trigger */
    SDL_GAMEPAD_BUTTON_INVALID, /* kJoystick_button_right_trigger */
    SDL_GAMEPAD_BUTTON_BACK,
    SDL_GAMEPAD_BUTTON_START,
    SDL_GAMEPAD_BUTTON_LEFT_STICK,
    SDL_GAMEPAD_BUTTON_RIGHT_STICK,
    SDL_GAMEPAD_BUTTON_DPAD_UP,
    SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    SDL_GAMEPAD_BUTTON_DPAD_LEFT,
    SDL_GAMEPAD_BUTTON_DPAD_RIGHT,
    SDL_GAMEPAD_BUTTON_GUIDE,
    SDL_GAMEPAD_BUTTON_MISC1,
    SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1,
    SDL_GAMEPAD_BUTTON_LEFT_PADDLE1,
    SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2,
    SDL_GAMEPAD_BUTTON_LEFT_PADDLE2,
    SDL_GAMEPAD_BUTTON_TOUCHPAD,
};

/* The gamepad that the game reads, or NULL when joysticks are off or it is not there. */
static tJoystick_info* CurrentJoystick(void) {
    if (gJoystick_index < 0 || gJoystick_index >= g_Count_Joystick_infos) {
        return NULL;
    }
    return &g_Joystick_infos[gJoystick_index];
}

int Joysticks_Find(SDL_JoystickID pWhich) {
    int i;

    for (i = 0; i < g_Count_Joystick_infos; i++) {
        if (g_Joystick_infos[i].which == pWhich) {
            return i;
        }
    }
    return -1;
}

/* JOYSTICK.TXT cuts a name off at a comma or a slash, cannot tell a space from an underscore and finds nothing by an empty
 * name, and the game's fonts have no letters outside of ASCII. */
void Joysticks_CopyName(char* pDest, size_t pSize, const char* pName) {
    size_t i;

    if (pName == NULL || pName[0] == '\0') {
        pName = "Gamepad";
    }
    for (i = 0; i + 1 < pSize && pName[i] != '\0'; i++) {
        pDest[i] = pName[i] > ' ' && pName[i] < 0x7f && pName[i] != ',' && pName[i] != '/' && pName[i] != '_'
            ? pName[i] : ' ';
    }
    pDest[i] = '\0';
}

/* The settings of a joystick that JOYSTICK.TXT does not have: CollectJoystickButtonInfo (0x0045c370). The original says
 * there that joysticks are off, although they are on until the player leaves the Controls menu, which saves it; the next
 * start then has them off. Here they stay on until the player turns them off. */
static void SetDefaultSettings(tButtonJoystickInfo* pSettings, const char* pName) {
    int i;

    SDL_strlcpy(pSettings->productName, pName, sizeof(pSettings->productName));
    pSettings->count_buttons = kJoystick_button_count;
    for (i = 0; i < (int)SDL_arraysize(pSettings->buttons); i++) {
        pSettings->buttons[i] = i < kJoystick_button_count ? i : -1;
    }
    pSettings->field_0xd4 = 1;    /* The y axis is on. */
    pSettings->field_0xd8 = 1.0f; /* Scale of the x axis. */
    pSettings->field_0xdc = 1.0f; /* Scale of the y axis. */
    pSettings->field_0xe0 = 0;    /* The stick is not a D-pad. */
    pSettings->field_0xe4 = 50;   /* Strength of force feedback. */
    pSettings->field_0xe8 = 1;    /* Joysticks are on. */
}

void Joysticks_Add(SDL_JoystickID pWhich) {
    int index;
    SDL_Gamepad* gamepad;

    index = g_Count_Joystick_infos;
    if (index >= (int)SDL_arraysize(g_Joystick_infos) || Joysticks_Find(pWhich) >= 0) {
        return;
    }
    gamepad = SDL_OpenGamepad(pWhich);
    if (gamepad == NULL) {
        SDL_LogWarn(SDL_LOG_CATEGORY_INPUT, "Cannot open the gamepad (%s)", SDL_GetError());
        return;
    }
    SDL_zero(g_Joystick_infos[index]);
    g_Joystick_infos[index].which = pWhich;
    g_Joystick_infos[index].gamepad = gamepad;
    Joysticks_CopyName(gDirectInputJoystickInfos[index].productName, sizeof(gDirectInputJoystickInfos[index].productName),
        SDL_GetGamepadName(gamepad));
    SetDefaultSettings(&g_Joystick_infos[index].settings, gDirectInputJoystickInfos[index].productName);
    gDirectInputJoystickDevices[index] = &g_Joystick_infos[index];
    g_Count_Joystick_infos = index + 1;
    if (index == 0) {
        gJoystick_index = 0;
    }
}

void Joysticks_Remove(SDL_JoystickID pWhich) {
    int index;
    int count_after;

    index = Joysticks_Find(pWhich);
    if (index < 0) {
        return;
    }
    SDL_CloseGamepad(g_Joystick_infos[index].gamepad);
    count_after = g_Count_Joystick_infos - index - 1;
    SDL_memmove(&g_Joystick_infos[index], &g_Joystick_infos[index + 1], count_after * sizeof(g_Joystick_infos[0]));
    SDL_memmove(&gDirectInputJoystickInfos[index], &gDirectInputJoystickInfos[index + 1],
        count_after * sizeof(gDirectInputJoystickInfos[0]));
    g_Count_Joystick_infos -= 1;
    gDirectInputJoystickDevices[g_Count_Joystick_infos] = NULL;
    if (gJoystick_index > index) {
        gJoystick_index -= 1;
    } else if (gJoystick_index == g_Count_Joystick_infos) {
        gJoystick_index = 0;
    }
}

/* The rule of SelectNextDInputJoystick (0x00459a70). */
int Joysticks_Next(int pCurrent, int pCount) {
    int next;

    if (pCurrent < 0 || pCount <= 0) {
        return pCurrent;
    }
    next = pCurrent + 1;
    if (next > pCount - 1 || next > 0xf) {
        next = 0;
    }
    return next;
}

int Joysticks_AxisPosition(Sint16 pValue, float pScale) {
    int distance;
    int limit;
    int position;

    distance = SDL_abs(pValue) - JOYSTICK_DEAD_ZONE;
    if (distance <= 0) {
        return 0x8000;
    }
    limit = pValue < 0 ? 0x8000 : 0x7fff;
    position = (int)((float)distance * limit / (limit - JOYSTICK_DEAD_ZONE) * pScale + .5f);
    if (position > limit) {
        position = limit;
    }
    return pValue < 0 ? 0x8000 - position : 0x8000 + position;
}

/* 0x004599d0. The original reads the table without looking whether there is such a joystick. */
const char* C2_HOOK_FASTCALL GetCurrentJoystickName(void) {
    if (gJoystick_index < 0 || gJoystick_index >= g_Count_Joystick_infos) {
        return "";
    }
    return gDirectInputJoystickInfos[gJoystick_index].productName;
}

/* 0x00459fd0 */
int C2_HOOK_FASTCALL PDIsJoystickAvailable(int pIndex) {
    return pIndex >= 0 && pIndex < g_Count_Joystick_infos;
}

/* 0x00459f80 */
tButtonJoystickInfo* C2_HOOK_FASTCALL PDGetCurrentJoystickData(void) {
    tJoystick_info* joystick = CurrentJoystick();

    return joystick != NULL ? &joystick->settings : NULL;
}

/* 0x004575b0. SDL3's events fill the table, so there is nothing to look for. */
void C2_HOOK_FASTCALL PDInitJoysticks(void) {
}

/* Turn joysticks off: 0x0045a0c0. */
void C2_HOOK_FASTCALL FUN_0045a0c0(void) {
    gUNK_00595f8c = gJoystick_index;
    gJoystick_index = -1;
}

/* Turn joysticks on: 0x0045a070. The one that was current before may be unplugged by now: then it is the first. The
 * original also goes back to that one when joysticks are on already. LoadJoystickPreferences always ends here, so the key
 * for the next joystick would never leave the first. */
int C2_HOOK_FASTCALL PDEnableJoysticks(void) {
    if (CurrentJoystick() == NULL && g_Count_Joystick_infos != 0) {
        gJoystick_index = PDIsJoystickAvailable(gUNK_00595f8c) ? gUNK_00595f8c : 0;
    }
    return g_Count_Joystick_infos;
}

/* 0x0045c550 */
int C2_HOOK_FASTCALL PDIsJoystickDPadEnabled(void) {
    tButtonJoystickInfo* settings = PDGetCurrentJoystickData();

    return settings != NULL ? settings->field_0xe0 : 0;
}

/* 0x0045c460 */
int C2_HOOK_FASTCALL ToggleJoystickYInvert(void) {
    tButtonJoystickInfo* settings = PDGetCurrentJoystickData();

    if (settings == NULL) {
        return 0;
    }
    settings->field_0xd4 = settings->field_0xd4 == 0;
    gUNK_00595f9c = settings->field_0xd4;
    return gUNK_00595f9c;
}

/* The settings of the current joystick become those that the game reads its axes with. */
static void UseCurrentSettings(void) {
    tButtonJoystickInfo* settings = PDGetCurrentJoystickData();

    if (settings != NULL) {
        gJoystick_x_steering = settings->field_0xd8;
        gJoystick_y_throttle = settings->field_0xdc;
        gUNK_00595f9c = settings->field_0xd4;
    }
}

/* The middle step of CycleJoystick: 0x0045c420 with SelectNextDInputJoystick (0x00459a70), which shows the name of the
 * joystick it goes to. */
void C2_HOOK_FASTCALL FUN_0045c420(void) {
    char buffer[256];

    if (CurrentJoystick() == NULL) {
        return;
    }
    gJoystick_index = Joysticks_Next(gJoystick_index, g_Count_Joystick_infos);
    SDL_snprintf(buffer, sizeof(buffer), "Joystick %d: %s %d", gJoystick_index, GetCurrentJoystickName(),
        (gJoystickFFB & (1 << gJoystick_index)) != 0);
    NewTextHeadupSlot(4, 0, 3000, -1, buffer);
    UseCurrentSettings();
}

/* Has the player touched it: is the stick out of its dead zone, or a button down? */
static bool IsTouched(tJoystick_info* pJoystick) {
    return Joysticks_AxisPosition(SDL_GetGamepadAxis(pJoystick->gamepad, SDL_GAMEPAD_AXIS_LEFTX), 1.f) != 0x8000
        || Joysticks_AxisPosition(SDL_GetGamepadAxis(pJoystick->gamepad, SDL_GAMEPAD_AXIS_LEFTY), 1.f) != 0x8000
        || PDGetJoystickButtonStates() != 0;
}

/* 0x0051d1d0, the first thing each time the game reads the keys. The settings of a gamepad are loaded here, the first
 * time that it is the current one, and not when it is plugged in: SDL's events also arrive while the game reads a text
 * file, and reading a second one then would disturb it. The settings may say that joysticks are off. */
void C2_HOOK_FASTCALL PDReadJoysticks(void) {
    tJoystick_info* joystick = CurrentJoystick();

    if (joystick != NULL && !joystick->settings_loaded) {
        joystick->settings_loaded = true;
        UseCurrentSettings();
        LoadJoystickPreferences();
        joystick = CurrentJoystick();
    }
    if (joystick != NULL && !joystick->used) {
        joystick->used = IsTouched(joystick);
    }
}

/* The position of the current joystick on one axis, or -1 when there is none. There is also none while the player has not
 * touched the gamepad: with a stick that rests in the middle, the wheels of a car straighten at once when a steering key
 * is let go, and not little by little. That is right for a stick, but not for a gamepad that just lies there. */
static int ReadAxis(SDL_GamepadAxis pAxis, float pScale) {
    tJoystick_info* joystick = CurrentJoystick();

    if (joystick == NULL || !joystick->used) {
        return -1;
    }
    return Joysticks_AxisPosition(SDL_GetGamepadAxis(joystick->gamepad, pAxis), pScale);
}

/* 0x00459050 */
int C2_HOOK_FASTCALL GetDirectInputJoy1X(void) {
    return ReadAxis(SDL_GAMEPAD_AXIS_LEFTX, gJoystick_x_steering);
}

/* 0x00459370 */
int C2_HOOK_FASTCALL GetDirectInputJoy1Y(void) {
    if (!gUNK_00595f9c) {
        return -1;
    }
    return ReadAxis(SDL_GAMEPAD_AXIS_LEFTY, gJoystick_y_throttle);
}

/* 0x0051d230 */
int C2_HOOK_FASTCALL PDGetJoy1X(void) {
    return GetDirectInputJoy1X();
}

/* 0x0051d250 */
int C2_HOOK_FASTCALL PDGetJoy1Y(void) {
    return GetDirectInputJoy1Y();
}

/* What is left of Windows' older joystick calls, 0x0051d270 to 0x0051d3d0: four buttons of each of two joysticks, and the
 * axes of a second one. The original never fills them once DirectInput has a joystick. The buttons come through
 * PDSetKeysFromJoystick. */

tU32 C2_HOOK_FASTCALL PDGetJoy1Button1(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button2(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button3(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy1Button4(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button1(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button2(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button3(void) {
    return 0;
}

tU32 C2_HOOK_FASTCALL PDGetJoy2Button4(void) {
    return 0;
}

int C2_HOOK_FASTCALL PDGetJoy2X(void) {
    return -1;
}

int C2_HOOK_FASTCALL PDGetJoy2Y(void) {
    return -1;
}

/* 0x00459690: the buttons of the current joystick that are down, button n in bit n. */
tU32 C2_HOOK_FASTCALL PDGetJoystickButtonStates(void) {
    tJoystick_info* joystick = CurrentJoystick();
    tU32 states;
    int i;

    if (joystick == NULL) {
        return 0;
    }
    states = 0;
    for (i = 0; i < kJoystick_button_count; i++) {
        bool down;

        if (i == kJoystick_button_left_trigger) {
            down = SDL_GetGamepadAxis(joystick->gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) >= JOYSTICK_TRIGGER_DOWN;
        } else if (i == kJoystick_button_right_trigger) {
            down = SDL_GetGamepadAxis(joystick->gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) >= JOYSTICK_TRIGGER_DOWN;
        } else {
            down = SDL_GetGamepadButton(joystick->gamepad, kButtons[i]);
        }
        if (down) {
            states |= 1u << i;
        }
    }
    return states;
}

/* 0x0045b360: the buttons become keys, which the player can give to any action in the Controls menu. This is the last
 * thing each time the game reads the keys, so the buttons on a touch screen come after it: they press the key of their
 * action, and that may be one of these. */
void C2_HOOK_FASTCALL PDSetKeysFromJoystick(int* keys) {
    if (CurrentJoystick() != NULL) {
        tU32 states = PDGetJoystickButtonStates();
        int i;

        for (i = 0; i < 32; i++) {
            keys[JOYSTICK_FIRST_KEY + i] = (states >> i) & 1;
        }
    }
    SDL3TouchApplyKeys(keys, gKey_poll_counter);
}
