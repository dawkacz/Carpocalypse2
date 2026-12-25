/* Tests of the gamepads of the SDL3 platform (src/port/sdl3/joysticks.c): the table that the original code reads, what
 * the game gets for sticks and buttons, plugging in and out, and the settings in JOYSTICK.TXT. The gamepads are SDL's
 * virtual ones. They go through SDL's events and the game's own reading of the keys, as real ones do. */
#include "c2_dinput.h"
#include "carpocalypse2_macros.h"
#include "controls.h"
#include "displays.h"
#include "globvars.h"
#include "input.h"
#include "joystick.h"
#include "platform.h"
#include "utility.h"
#include "sdl3/joysticks.h"

#include "test_harness.h"

#include <SDL3/SDL.h>

#include <stdio.h>
#include <string.h>

/* The ids of the pretend gamepads. SDL is told to ignore all others, so a real one that is plugged in changes nothing.
 * Each name has a product number of its own, because SDL goes by that number for the name. */
#define TEST_VENDOR 0x1209
#define TEST_PRODUCT 0xc200
#define TEST_PRODUCT_COUNT 16

extern void SDL3ServiceMessages(void);
extern int C2_HOOK_FASTCALL PDIsJoystickAvailable(int pIndex);
extern void C2_HOOK_FASTCALL FUN_0045a0c0(void);
extern void C2_HOOK_FASTCALL FUN_0045c420(void);
extern tJoy_array gJoy_array;

static Uint16 ProductNumber(const char* pName) {
    static char names[TEST_PRODUCT_COUNT][100];
    int i;

    for (i = 0; i < TEST_PRODUCT_COUNT - 1 && names[i][0] != '\0'; i++) {
        if (SDL_strcmp(names[i], pName) == 0) {
            break;
        }
    }
    SDL_strlcpy(names[i], pName, sizeof(names[i]));
    return (Uint16)(TEST_PRODUCT + i);
}

/* Plug in a gamepad with every button and axis, and let the game hear of it. */
static SDL_JoystickID PlugIn(const char* pName) {
    SDL_VirtualJoystickDesc desc;
    SDL_JoystickID id;

    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.vendor_id = TEST_VENDOR;
    desc.product_id = ProductNumber(pName);
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    desc.name = pName;
    id = SDL_AttachVirtualJoystick(&desc);
    ExpectTrue("SDL has a virtual joystick", id != 0);
    SDL3ServiceMessages();
    return id;
}

static void Unplug(SDL_JoystickID pWhich) {
    SDL_DetachVirtualJoystick(pWhich);
    SDL3ServiceMessages();
}

/* Move an axis or press a button of a gamepad. This needs the gamepad to be open, which only the game does. */
static void Move(SDL_JoystickID pWhich, SDL_GamepadAxis pAxis, int pValue) {
    ExpectTrue("axis moves", SDL_SetJoystickVirtualAxis(SDL_GetJoystickFromID(pWhich), pAxis, (Sint16)pValue));
}

static void Press(SDL_JoystickID pWhich, SDL_GamepadButton pButton, bool pDown) {
    ExpectTrue("button moves", SDL_SetJoystickVirtualButton(SDL_GetJoystickFromID(pWhich), pButton, pDown));
}

/* What the game does each time it reads the keys, with nothing left from the time before. */
static void Poll(void) {
    memset(gKey_array, 0, sizeof(gKey_array));
    PollKeys();
}

/* The game's folder is a new one in the system's folder for temporary files, for the JOYSTICK.TXT that it writes. */
static bool UseTempFolder(void) {
    static const char* const kVariables[] = { "TMPDIR", "TEMP", "TMP" };
    const char* base = NULL;
    int i;

    for (i = 0; i < (int)SDL_arraysize(kVariables) && (base == NULL || base[0] == '\0'); i++) {
        base = SDL_getenv(kVariables[i]);
    }
    if (base == NULL || base[0] == '\0') {
#ifdef SDL_PLATFORM_WINDOWS
        base = ".";
#else
        base = "/tmp";
#endif
    }
    SDL_snprintf(gApplication_path, sizeof(gApplication_path), "%s/c2_joysticks_%08x", base, (unsigned)SDL_rand_bits());
    return SDL_CreateDirectory(gApplication_path);
}

static void ForgetSavedSettings(void) {
    tPath_name path;

    PathCat(path, gApplication_path, "JOYSTICK.TXT");
    SDL_RemovePath(path);
}

/* Before each test: as the game starts, with no gamepad and no JOYSTICK.TXT. */
static void Reset(size_t pIndex) {
    (void)pIndex;
    while (g_Count_Joystick_infos != 0) {
        Unplug(g_Joystick_infos[0].which);
    }
    ForgetSavedSettings();
    gJoystick_index = -1;
    gUNK_00595f8c = -1;
    gJoystick_x_steering = 1.f;
    gJoystick_y_throttle = 1.f;
    gUNK_00595f9c = 1;
    gQueued_headup_count = 0;
    Poll();
}

/* Invariant: the original's table has the gamepads in the order they were plugged in, and those after an unplugged one
 * move up with their names and what they report. */
static void test_table(void) {
    SDL_JoystickID first = PlugIn("First pad");
    SDL_JoystickID second = PlugIn("Second pad");
    SDL_JoystickID third = PlugIn("Third pad");

    ExpectInt("three", g_Count_Joystick_infos, 3);
    ExpectInt("place of the second", Joysticks_Find(second), 1);
    ExpectInt("place of a stranger", Joysticks_Find(third + 100), -1);
    ExpectTrue("there is a third", gDirectInputJoystickDevices[2] != NULL);
    ExpectTrue("there is no fourth", gDirectInputJoystickDevices[3] == NULL);
    ExpectInt("the game knows of the third", PDIsJoystickAvailable(2), 1);
    ExpectInt("and of no fourth", PDIsJoystickAvailable(3), 0);

    Joysticks_Add(second);
    ExpectInt("one that is there is not added again", g_Count_Joystick_infos, 3);
    Joysticks_Add(third + 100);
    ExpectInt("one that cannot be opened is not added", g_Count_Joystick_infos, 3);
    Joysticks_Remove(third + 100);
    ExpectInt("still three", g_Count_Joystick_infos, 3);

    ExpectTrue("open while it is there", SDL_GetGamepadFromID(first) != NULL);
    Unplug(first);
    ExpectTrue("closed when it is gone", SDL_GetGamepadFromID(first) == NULL);
    ExpectInt("two are left", g_Count_Joystick_infos, 2);
    ExpectInt("the second is the first now", Joysticks_Find(second), 0);
    ExpectStr("with its name", gDirectInputJoystickInfos[0].productName, "Second pad");
    ExpectTrue("there is a second", gDirectInputJoystickDevices[1] != NULL);
    ExpectTrue("there is no third", gDirectInputJoystickDevices[2] == NULL);
    Press(second, SDL_GAMEPAD_BUTTON_EAST, true);
    Poll();
    ExpectInt("its button", (int)PDGetJoystickButtonStates(), 1 << 1);
}

/* Invariant: the table keeps to its 16 places, and a name to its 79 characters. */
static void test_table_limits(void) {
    SDL_JoystickID pads[17];
    char name[100];
    int i;

    memset(name, 'x', sizeof(name) - 1);
    name[sizeof(name) - 1] = '\0';
    for (i = 0; i < 17; i++) {
        pads[i] = PlugIn(name);
    }
    ExpectInt("length of a name", (int)strlen(gDirectInputJoystickInfos[3].productName), 79);
    ExpectInt("sixteen", g_Count_Joystick_infos, 16);
    ExpectInt("the 17th is ignored", Joysticks_Find(pads[16]), -1);
    ExpectInt("the 16th is as it was", Joysticks_Find(pads[15]), 15);
    Unplug(pads[0]);
    ExpectTrue("the last place is free", gDirectInputJoystickDevices[15] == NULL);
    Unplug(pads[16]);
    ExpectInt("the 17th leaves nothing behind", g_Count_Joystick_infos, 15);
}

/* Invariant: cycling visits every attached gamepad once and wraps to 0; a disabled joystick (-1)
 * or an empty device list is never switched on or changed by cycling. */
static void test_next(void) {
    int i;
    int index;

    ExpectInt("0 of 3", Joysticks_Next(0, 3), 1);
    ExpectInt("1 of 3", Joysticks_Next(1, 3), 2);
    ExpectInt("2 of 3 wraps", Joysticks_Next(2, 3), 0);
    ExpectInt("a single pad wraps to itself", Joysticks_Next(0, 1), 0);
    ExpectInt("disabled stays disabled", Joysticks_Next(-1, 3), -1);
    ExpectInt("no devices keeps index", Joysticks_Next(0, 0), 0);
    ExpectInt("no devices, disabled", Joysticks_Next(-1, 0), -1);
    ExpectInt("unplugged pad restarts at 0", Joysticks_Next(4, 2), 0);
    /* the original tables hold 16 devices: slot 15 always wraps */
    ExpectInt("slot 14 of 20", Joysticks_Next(14, 20), 15);
    ExpectInt("slot 15 of 20 wraps", Joysticks_Next(15, 20), 0);

    index = 0;
    for (i = 0; i < 5; i++) {
        index = Joysticks_Next(index, 5);
    }
    ExpectInt("full cycle of 5 returns to start", index, 0);
}

/* Invariant: a name has nothing that the game's fonts or JOYSTICK.TXT cannot take, and is never empty. */
static void test_names(void) {
    char name[12];

    Joysticks_CopyName(name, sizeof(name), "A,B/C_D\x7f\xc3\xa9" "E");
    ExpectStr("spaces", name, "A B C D   E");
    Joysticks_CopyName(name, sizeof(name), "Twelve chars");
    ExpectStr("as much as there is room for", name, "Twelve char");
    Joysticks_CopyName(name, sizeof(name), NULL);
    ExpectStr("none", name, "Gamepad");
    Joysticks_CopyName(name, sizeof(name), "");
    ExpectStr("empty", name, "Gamepad");
}

/* Invariant: the key for it (ShowCurrentJoystickName, 0x004599f0) shows the current joystick, by its number and name and
 * whether it has force feedback; without one it shows nothing. */
static void test_name_on_screen(void) {
    ShowCurrentJoystickName();
    ExpectInt("joysticks are off", gQueued_headup_count, 0);
    gJoystick_index = 0;
    ShowCurrentJoystickName();
    ExpectInt("there is none", gQueued_headup_count, 0);
    ExpectStr("no name", GetCurrentJoystickName(), "");

    PlugIn("First pad");
    PlugIn("Second pad");
    gJoystick_index = 1;
    ShowCurrentJoystickName();
    if (ExpectInt("one text", gQueued_headup_count, 1)) {
        ExpectStr("text", gQueued_headups[0].text, "Joystick 1: Second pad 0");
    }
    ExpectStr("its name", GetCurrentJoystickName(), "Second pad");
    gJoystick_index = 2;
    ExpectStr("no such joystick", GetCurrentJoystickName(), "");
}

/* Invariant: a stick at rest is in the middle, the dead zone is 10%, and from its edge the position grows evenly to the
 * end of the range. The player's scale stretches it, and never past the end. */
static void test_axis_position(void) {
    ExpectInt("at rest", Joysticks_AxisPosition(0, 1.f), 0x8000);
    ExpectInt("edge of the dead zone, right", Joysticks_AxisPosition(3277, 1.f), 0x8000);
    ExpectInt("edge of the dead zone, left", Joysticks_AxisPosition(-3277, 1.f), 0x8000);
    ExpectNear("just out of it, right", Joysticks_AxisPosition(3300, 1.f), 0x8000 + 26, 1.);
    ExpectNear("just out of it, left", Joysticks_AxisPosition(-3300, 1.f), 0x8000 - 26, 1.);
    ExpectNear("half way, right", Joysticks_AxisPosition((3277 + 32767) / 2, 1.f), 0xbfff, 2.);
    ExpectNear("half way, left", Joysticks_AxisPosition(-(3277 + 32768) / 2, 1.f), 0x4000, 2.);
    ExpectInt("all the way right", Joysticks_AxisPosition(32767, 1.f), 0xffff);
    ExpectInt("all the way left", Joysticks_AxisPosition(-32768, 1.f), 0);
    ExpectInt("scale 0", Joysticks_AxisPosition(32767, 0.f), 0x8000);
    ExpectNear("scale 0.5", Joysticks_AxisPosition(-32768, .5f), 0x4000, 1.);
    ExpectInt("scale 2, right", Joysticks_AxisPosition(20000, 2.f), 0xffff);
    ExpectInt("scale 2, left", Joysticks_AxisPosition(-20000, 2.f), 0);
}

/* Invariant: a gamepad that is plugged in steers and drives the car with its left stick. Up is the throttle and down the
 * brake, by as much as the stick is moved. Until the player touches the gamepad, the car is driven as without one. */
static void test_stick_drives_car(void) {
    tJoystick* joystick = &gProgram_state.current_car.joystick;
    SDL_JoystickID pad;
    int i;

    PollCarControls(0);
    ExpectInt("without a gamepad: left", joystick->left, 0);
    ExpectInt("without a gamepad: right", joystick->right, -1);

    pad = PlugIn("Pad");
    ExpectInt("the game reads it", gJoystick_index, 0);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, 1000);
    Poll();
    PollCarControls(0);
    ExpectInt("not touched: left", joystick->left, 0);
    ExpectInt("not touched: right", joystick->right, -1);
    ExpectInt("not touched: throttle", joystick->acc, -1);

    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, -32768);
    Poll();
    PollCarControls(0);
    ExpectInt("left", joystick->left, 0x10000);
    ExpectInt("not right", joystick->right, -1);

    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, 32767);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTY, -(3277 + 32768) / 2);
    Poll();
    PollCarControls(0);
    ExpectInt("not left", joystick->left, -1);
    ExpectInt("right", joystick->right, 0xfffe);
    ExpectNear("half throttle", joystick->acc, 0x8000, 4.);
    ExpectInt("no brake", joystick->dec, -1);

    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, 0);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTY, 32767);
    Poll();
    PollCarControls(0);
    ExpectInt("straight on at once: left", joystick->left, -1);
    ExpectInt("straight on at once: right", joystick->right, 0);
    ExpectTrue("no throttle", joystick->acc <= 0);
    ExpectInt("brake", joystick->dec, 0xfffe);

    Unplug(pad);
    Poll();
    for (i = 0; i < 4; i++) {
        ExpectInt("nothing is left of it", gJoy_array[i], -1);
    }
}

/* Invariant: button n of the gamepad is key 107 + n, down for as long as the button is, whatever number SDL has for it.
 * The game takes it for any key that is pressed, so the Controls menu can give it to an action. */
static void test_buttons_are_keys(void) {
    static const struct {
        SDL_GamepadButton button;
        int number;
    } kButtons[] = {
        { SDL_GAMEPAD_BUTTON_SOUTH, 0 }, { SDL_GAMEPAD_BUTTON_EAST, 1 }, { SDL_GAMEPAD_BUTTON_WEST, 2 },
        { SDL_GAMEPAD_BUTTON_NORTH, 3 }, { SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 4 },
        { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 5 }, { SDL_GAMEPAD_BUTTON_BACK, 8 }, { SDL_GAMEPAD_BUTTON_START, 9 },
        { SDL_GAMEPAD_BUTTON_LEFT_STICK, 10 }, { SDL_GAMEPAD_BUTTON_RIGHT_STICK, 11 },
        { SDL_GAMEPAD_BUTTON_DPAD_UP, 12 }, { SDL_GAMEPAD_BUTTON_DPAD_DOWN, 13 },
        { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 14 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 15 }, { SDL_GAMEPAD_BUTTON_GUIDE, 16 },
        { SDL_GAMEPAD_BUTTON_MISC1, 17 }, { SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1, 18 },
        { SDL_GAMEPAD_BUTTON_LEFT_PADDLE1, 19 }, { SDL_GAMEPAD_BUTTON_RIGHT_PADDLE2, 20 },
        { SDL_GAMEPAD_BUTTON_LEFT_PADDLE2, 21 }, { SDL_GAMEPAD_BUTTON_TOUCHPAD, 22 },
    };
    SDL_JoystickID pad = PlugIn("Pad");
    int i;
    int key;

    for (i = 0; i < (int)SDL_arraysize(kButtons); i++) {
        Press(pad, kButtons[i].button, true);
        Poll();
        for (key = 0; key < 151; key++) {
            if ((gKey_array[key] != 0) != (key == 107 + kButtons[i].number)) {
                ExpectInt("key of a button", key, 107 + kButtons[i].number);
            }
        }
        ExpectInt("the game sees that key", PDAnyKeyDown(), 107 + kButtons[i].number);
        Press(pad, kButtons[i].button, false);
        Poll();
        ExpectInt("let go", gKey_array[107 + kButtons[i].number], 0);
    }

    Move(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -4000);
    Move(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 4000);
    Poll();
    ExpectInt("left trigger, not half way", gKey_array[113], 0);
    ExpectInt("right trigger, past half way", gKey_array[114], 1);
    Move(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 32767);
    Move(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
    Poll();
    ExpectInt("left trigger, all the way", gKey_array[113], 1);
    ExpectInt("right trigger, let go", gKey_array[114], 0);

    FUN_0045a0c0();
    Poll();
    ExpectInt("joysticks are off", gKey_array[113], 0);
}

/* Invariant: when the gamepad that the game reads is unplugged, the next one takes over; when it is another, the game
 * stays with its own; and one that is plugged in again works at once. */
static void test_unplug_current(void) {
    SDL_JoystickID a = PlugIn("A");
    SDL_JoystickID b = PlugIn("B");
    SDL_JoystickID c = PlugIn("C");

    ExpectStr("the first is read", GetCurrentJoystickName(), "A");
    gJoystick_index = 1;
    Unplug(a);
    ExpectStr("still the same one", GetCurrentJoystickName(), "B");
    Unplug(b);
    ExpectStr("the next one", GetCurrentJoystickName(), "C");
    a = PlugIn("A");
    ExpectStr("a new one does not take over", GetCurrentJoystickName(), "C");
    gJoystick_index = 1;
    Unplug(a);
    ExpectStr("the first after the last", GetCurrentJoystickName(), "C");
    Unplug(c);
    Poll();
    ExpectInt("none: x", PDGetJoy1X(), -1);
    ExpectInt("none: buttons", (int)PDGetJoystickButtonStates(), 0);
    ExpectTrue("none: settings", PDGetCurrentJoystickData() == NULL);

    b = PlugIn("B");
    Press(b, SDL_GAMEPAD_BUTTON_SOUTH, true);
    Poll();
    ExpectInt("back again", gKey_array[107], 1);

    FUN_0045a0c0();
    PlugIn("C");
    ExpectInt("a second one does not turn joysticks on", gJoystick_index, -1);
}

/* Invariant: what the player sets for a gamepad is there again after it is plugged in anew, whatever is in its name, and
 * also that joysticks are off. Leaving the menu without a change leaves them on. */
static void test_settings_are_kept(void) {
    static const char kName[] = "Maker, Inc. Pad/2_x \xc3\xa9";
    SDL_JoystickID pad = PlugIn(kName);

    Poll();
    ExpectStr("name for the file and the screen", GetCurrentJoystickName(), "Maker  Inc. Pad 2 x   ");
    ExpectInt("on without a file", gJoystick_index, 0);
    SaveAllJoystickData();
    Unplug(pad);
    pad = PlugIn(kName);
    Poll();
    ExpectInt("on after the first save", gJoystick_index, 0);

    SetJoystickX(.5f);
    SetJoystickY(1.5f);
    SetJoystickDPadEnabled(1);
    ExpectInt("y axis off", ToggleJoystickYInvert(), 0);
    SaveAllJoystickData();
    Unplug(pad);

    pad = PlugIn("Another pad");
    ExpectNear("another has its own", GetJoystickX(), 1., .001);
    Unplug(pad);

    pad = PlugIn(kName);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, -32768);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTY, -32768);
    Poll();
    ExpectNear("x scale", GetJoystickX(), .5, .001);
    ExpectNear("y scale", GetJoystickY(), 1.5, .001);
    ExpectInt("D-pad", PDIsJoystickDPadEnabled(), 1);
    ExpectInt("still on", gJoystick_index, 0);
    ExpectNear("x is scaled", PDGetJoy1X(), 0x4000, 1.);
    ExpectInt("y is off", PDGetJoy1Y(), -1);
    ExpectInt("y axis on", ToggleJoystickYInvert(), 1);
    ExpectInt("y is on", PDGetJoy1Y(), 0);

    DisableJoysticks();
    ExpectInt("off", gJoystick_index, -1);
    SaveAllJoystickData();
    Unplug(pad);
    pad = PlugIn(kName);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, -32768);
    Poll();
    ExpectInt("still off", gJoystick_index, -1);
    ExpectInt("x is not read", PDGetJoy1X(), -1);
    EnableJoysticks();
    Poll();
    ExpectInt("on again", gJoystick_index, 0);
    ExpectNear("x is read", PDGetJoy1X(), 0x4000, 1.);
}

/* Invariant: the settings of the gamepad before are not used for the next one, which JOYSTICK.TXT knows nothing of. */
static void test_new_pad_has_no_old_settings(void) {
    SDL_JoystickID pad = PlugIn("Old");

    Poll();
    SetJoystickX(0.f);
    ToggleJoystickYInvert();
    Unplug(pad);
    pad = PlugIn("New");
    Move(pad, SDL_GAMEPAD_AXIS_LEFTX, -32768);
    Move(pad, SDL_GAMEPAD_AXIS_LEFTY, -32768);
    Poll();
    ExpectInt("x", PDGetJoy1X(), 0);
    ExpectInt("y", PDGetJoy1Y(), 0);
}

/* Invariant: the key for the next joystick goes to it, with its settings, and says its name; after the last comes the
 * first. The key that turns joysticks off and on comes back to the same one. */
static void test_cycle(void) {
    PlugIn("A");
    PlugIn("B");
    Poll();
    SetJoystickX(.25f);

    CycleJoystick();
    Poll();
    ExpectStr("the second", GetCurrentJoystickName(), "B");
    if (ExpectInt("one text", gQueued_headup_count, 1)) {
        ExpectStr("text", gQueued_headups[0].text, "Joystick 1: B 0");
    }
    ExpectNear("its x scale", gJoystick_x_steering, 1., .001);
    ToggleJoystickEnable();
    ExpectInt("off", gJoystick_index, -1);
    ToggleJoystickEnable();
    ExpectInt("the same one", gJoystick_index, 1);

    CycleJoystick();
    Poll();
    ExpectStr("the first", GetCurrentJoystickName(), "A");
    ExpectNear("its x scale is back", gJoystick_x_steering, .25, .001);

    /* The step in the middle, without the JOYSTICK.TXT that CycleJoystick writes before it and reads after it. */
    FUN_0045c420();
    ExpectInt("to the second", gJoystick_index, 1);
    ExpectNear("with its x scale", gJoystick_x_steering, 1., .001);
}

static const tC2_test g_tests[] = {
    C2_TEST(table),
    C2_TEST(table_limits),
    C2_TEST(next),
    C2_TEST(names),
    C2_TEST(name_on_screen),
    C2_TEST(axis_position),
    C2_TEST(stick_drives_car),
    C2_TEST(buttons_are_keys),
    C2_TEST(unplug_current),
    C2_TEST(settings_are_kept),
    C2_TEST(new_pad_has_no_old_settings),
    C2_TEST(cycle),
};

int main(int argc, char** argv) {
    static const tC2_test_hooks hooks = { Reset };
    static char our_ids[TEST_PRODUCT_COUNT * 16];
    int result;
    int i;

    if (C2TestListOnly(argc, argv)) {
        return C2_RUN_TESTS("joysticks", g_tests, argc, argv, NULL);
    }
    for (i = 0; i < TEST_PRODUCT_COUNT; i++) {
        size_t length = SDL_strlen(our_ids);

        SDL_snprintf(our_ids + length, sizeof(our_ids) - length, "0x%04x/0x%04x,", TEST_VENDOR, TEST_PRODUCT + i);
    }
    SDL_SetHint(SDL_HINT_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT, our_ids);
    PDSetFileVariables();
    if (!SDL_Init(SDL_INIT_GAMEPAD) || !UseTempFolder()) {
        printf("FAIL joysticks: %s\n", SDL_GetError());
        return 1;
    }
    result = C2_RUN_TESTS("joysticks", g_tests, argc, argv, &hooks);
    ForgetSavedSettings();
    SDL_RemovePath(gApplication_path);
    SDL_Quit();
    return result;
}
