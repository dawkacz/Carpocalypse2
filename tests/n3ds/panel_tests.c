/* On a computer the only missing part of the console's input is the physical buttons. */
#include "test_harness.h"
#include "n3ds/controls.h"
#include "n3ds/race_panel.h"
#include "sdl3/touch.h"
#include "globvars.h"
#include "input.h"
#include "powerups.h"
#include "smashing.h"

#include <stdlib.h>

static unsigned g_buttons;

/* Cursor and last click in lower screen pixels, consumed by the port's mouse functions. */
extern float gPD_mouse_position_x;
extern float gPD_mouse_position_y;
extern float gCursorPos_LastClick_x;
extern float gCursorPos_LastClick_y;
extern bool gMouseLButtonDown;

/* The buttons held at this poll, in libctru's bit order. */
unsigned Console_Buttons(void) {
    return g_buttons;
}

/* The car has an actor while racing. No graphics device is needed to read the controls. */
static void StartRace(void) {
    static br_actor car;
    static tRace_list_spec race;

    g_buttons = 0;
    SDL3TouchInit();
    gProgram_state.racing = 1;
    gProgram_state.current_car.car_master_actor = &car;
    gCurrent_race.race_spec = &race;
    gInventory_selected = -1;
    gMap_view = 0;
    gAction_replay_mode = 0;
    gKey_mapping[49] = 82;
    gKey_mapping[45] = 83;
}

/* The lower screen setting only changes the picture and touch. Even with a mirror, A is gas,
 * and holding it as the large map opens must not send Return. */
static void test_driving(void) {
    const char* setting = getenv("C2_SECOND_SCREEN");
    int mirrored = setting != NULL && setting[0] == '0';
    int keys[151] = { 0 };

    StartRace();
    ExpectInt("panel follows setting", RacePanel_IsUp(), !mirrored);
    ExpectInt("touch follows picture", Controls_FingerIsMouse(), mirrored);
    g_buttons = kButton_a;
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("mapped accelerator", keys[82], 1);
    ExpectInt("no Return in race", keys[51], 0);
    gMap_view = 2;
    SDL3TouchApplyKeys(keys, 2);
    ExpectInt("held A ignored", keys[51], 0);
    g_buttons = 0;
    SDL3TouchApplyKeys(keys, 3);
    g_buttons = kButton_a;
    SDL3TouchApplyKeys(keys, 4);
    ExpectInt("new A confirms", keys[51], 4);
    ExpectInt("no gas on map", keys[82], 1);
}

/* A tap between two polls must reach the game. A finger still on a button when the replay
 * opens must be lifted before it can press that button again. */
static void test_panel_touch(void) {
    SDL_Event event = { 0 };
    int keys[151] = { 0 };

    StartRace();
    event.tfinger.x = 190.f / (SECOND_SCREEN_W - 1);
    event.tfinger.y = 215.f / (SECOND_SCREEN_H - 1);
    event.type = SDL_EVENT_FINGER_DOWN;
    SDL3TouchHandleEvent(&event);
    ExpectInt("repair highlighted", Controls_PressedPanelButtons(), 1u << kSecond_screen_repair);
    event.type = SDL_EVENT_FINGER_UP;
    SDL3TouchHandleEvent(&event);
    SDL3TouchApplyKeys(keys, 1);
    ExpectInt("short tap", keys[83], 1);
    event.type = SDL_EVENT_FINGER_DOWN;
    SDL3TouchHandleEvent(&event);
    gAction_replay_mode = 1;
    SDL3TouchApplyKeys(keys, 2);
    ExpectInt("no panel while replaying", RacePanel_IsUp(), 0);
    gAction_replay_mode = 0;
    SDL3TouchApplyKeys(keys, 3);
    ExpectInt("old touch released", keys[83], 1);
    ExpectInt("highlight cleared", Controls_PressedPanelButtons(), 0);
}

/* SDL reports both endpoints of each axis, including 1 at the last pixel. Menu clicks and
 * drags must stay inside the 320 by 240 LCD, so scaling them by two stays inside the game. */
static void test_menu_touch(void) {
    SDL_Event event = { 0 };

    StartRace();
    gProgram_state.racing = 0;
    event.type = SDL_EVENT_FINGER_DOWN;
    event.tfinger.x = event.tfinger.y = 1.f;
    SDL3TouchHandleEvent(&event);
    ExpectTrue("mouse down", gMouseLButtonDown);
    ExpectNear("rightmost pixel", gCursorPos_LastClick_x, 319, 0);
    ExpectNear("bottom pixel", gCursorPos_LastClick_y, 239, 0);
    event.type = SDL_EVENT_FINGER_MOTION;
    event.tfinger.x = 211.f / 319.f;
    event.tfinger.y = 0.f;
    SDL3TouchHandleEvent(&event);
    ExpectNear("drag in physical pixels", gPD_mouse_position_x, 211, 0);
    ExpectNear("top pixel", gPD_mouse_position_y, 0, 0);
    event.type = SDL_EVENT_FINGER_CANCELED;
    SDL3TouchHandleEvent(&event);
    ExpectTrue("cancel releases mouse", !gMouseLButtonDown);
}

/* The visible button and its hit box agree even though the LCD stores columns from bottom to top. */
static void test_panel_picture(void) {
    static uint16_t pixels[SECOND_SCREEN_W * SECOND_SCREEN_H];
    tSecond_screen_view view = { 0 };
    uint16_t before;
    int at = 171 * 240 + 239 - 202;

    ExpectInt("last map pixel", SecondScreen_ButtonAt(207, 196), kSecond_screen_map);
    ExpectInt("gap below map", SecondScreen_ButtonAt(207, 197), kSecond_screen_no_button);
    ExpectInt("repair interior", SecondScreen_ButtonAt(171, 202), kSecond_screen_repair);
    ExpectInt("outside LCD", SecondScreen_ButtonAt(320, 100), kSecond_screen_no_button);
    SecondScreen_Draw(pixels, &view, 0);
    before = pixels[at];
    SecondScreen_Draw(pixels, &view, 1u << kSecond_screen_repair);
    ExpectTrue("repair changes colour", pixels[at] != before);
    ExpectInt("empty map is black", pixels[239], 0);
}

/* A smash race can have 300 targets. The last marker must still be the player's car,
 * since its position is the centre of the zoomed map. */
static void test_crowded_map(void) {
    static br_actor target;
    static br_model model;
    tSecond_screen_view view;
    int i;

    StartRace();
    gCurrent_race.race_spec->race_type = kRaceType_Smash;
    BrMatrix34Identity(&gCurrent_race.map_transformation);
    BrVector3Set(&gProgram_state.current_car.car_master_actor->t.t.translate.t, 140.f, 80.f, 0.f);
    target.render_style = BR_RSTYLE_FACES;
    target.model = &model;
    gCount_smashable_race_targets = sizeof(gSmashable_race_targets) / sizeof(gSmashable_race_targets[0]);
    for (i = 0; i < gCount_smashable_race_targets; i++) {
        gSmashable_race_targets[i].field_0x8 = -1;
        gSmashable_race_targets[i].actor = &target;
        gSmashable_race_targets[i].model = &model;
    }
    RacePanel_Fill(&view);
    if (ExpectTrue("bounded list", view.marker_count > 0 && view.marker_count <= SECOND_SCREEN_MARKERS)) {
        ExpectInt("player drawn last", view.markers[view.marker_count - 1].kind, kSecond_screen_player);
    }
    ExpectNear("player x", view.player_x, 140, 1e-6);
    ExpectNear("player y", view.player_y, 80, 1e-6);
    gCount_smashable_race_targets = 0;
}

static const tC2_test g_tests[] = {
    C2_TEST(driving),
    C2_TEST(panel_touch),
    C2_TEST(menu_touch),
    C2_TEST(panel_picture),
    C2_TEST(crowded_map),
};

/* Run the requested console tests on the host. */
int main(int argc, char** argv) {
    return C2_RUN_TESTS("panel", g_tests, argc, argv, NULL);
}
