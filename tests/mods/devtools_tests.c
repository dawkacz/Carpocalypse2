/* Developer tools tests (src/mods/devtools), and how the tools attach to the game (src/overrides.h): the C2_TESTDRIVE
 * autopilot's steering helpers and its wrapper around PollCarControls, the F12 collision overlay, and starting in a race
 * with C2_RACE. Runs without game data, a window, a renderer or an input device.
 *
 * main sets C2_TESTDRIVE=launch for the whole run, because the autopilot reads it once. The autopilot only acts once
 * the race clock runs, so the tests choose with gCountdown and the frame clock whether it does. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "controls.h"
#include "globvars.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "input.h"
#include "loading.h"
#include "mainmenu.h"
#include "physics.h"
#include "polyfont.h"
#include "devtools/collision_debug.h"
#include "devtools/race_start.h"
#include "devtools/testdrive.h"

#include "test_font.h"
#include "test_harness.h"

#include <brender/brender.h>

#include <stdlib.h>
#include <string.h>

extern br_actor* gDont_render_actor;
extern int gCredit_multiplier;
extern int gKey_poll_counter;
extern int gNum_active_cars;
extern tCar_spec* gActive_car_list[139];
extern tU32 gLast_poll_keys;
extern tU32 gLast_tick_count;
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);

/* Control slots PollCarControls reads, mapped to key 1 (never pressed) and key 2 (held "steer right"). */
enum {
    eTest_key_up = 1,
    eTest_key_down = 2,
    eTest_slot_right = 48
};

/* The player's car standing level at the origin, with nothing pressed but "steer right", in a race that has not
 * started. PollCarControls and the autopilot use no other state here. */
static void SetUpCar(void) {
    static tPhysics_object physics;
    static br_actor actor;
    tCar_spec* car = &gProgram_state.current_car;
    size_t i;

    memset(&physics, 0, sizeof(physics));
    memset(&actor, 0, sizeof(actor));
    BrMatrix34Identity(&actor.t.t.mat);
    memset(car, 0, sizeof(*car));
    car->collision_info = &physics;
    car->car_master_actor = &actor;
    car->maxcurve = 0.2f;

    for (i = 0; i < CARPOCALYPSE2_ASIZE(gKey_mapping); i++) {
        gKey_mapping[i] = eTest_key_up;
    }
    gKey_mapping[eTest_slot_right] = eTest_key_down;
    gKey_array[eTest_key_up] = 0;
    gKey_array[eTest_key_down] = 1;
    gLast_poll_keys = PDGetTotalTime(); /* fresh: the real keyboard is not read */

    gAction_replay_mode = 0;
    gNet_mode = eNet_mode_none;
    gEntering_message = 0;
    gRace_finished = 0;
    gCredit_multiplier = 0;
    gWait_for_it = 0;
    gCountdown = 3;
}

/* One frame of the game's clock (100 ms, what GetTotalTime reads) and its poll of the controls. */
static void PollFrame(void) {
    gLast_tick_count += 100;
    PollCarControls(100);
}

/* Fills the stored controls with values no poll produces, to see what a poll writes. */
static void ScribbleControls(void) {
    memset(&gProgram_state.current_car.keys, 0x5a, sizeof(tCar_controls));
    memset(&gProgram_state.current_car.joystick, 0x5a, sizeof(tJoystick));
}

/* Steering helpers. Invariants: the analogue stick value, squared by ControlCar's joystick path
 * (stick^2 / 2^32 * maxcurve), reproduces the requested fraction of full lock; the heading hold steers against the
 * error (car rotated left -> steer right), is clamped to the steering lock, and stays finite at standstill; angle
 * wrapping lands in (-pi, pi]. */
static void test_testdrive_steering_helpers(void) {
    tS32 stick;
    float c;

    stick = TestDrive_SteerStick(0.25f);
    ExpectNear("stick^2 gives a quarter lock", (double)stick * stick / 4294967296.0, 0.25, 1e-4);
    ExpectInt("no steer is a centred stick", TestDrive_SteerStick(0.f), 0);
    ExpectInt("negative fraction clamps to centre", TestDrive_SteerStick(-0.5f), 0);
    ExpectInt("full lock is the full stick", TestDrive_SteerStick(2.f), 65535);

    c = TestDrive_HeadingHoldCurvature(0.1f, 0.f, 20.f, 1.f);
    ExpectTrue("rotated left -> steers right", c < 0.f);
    ExpectNear("yaw rate command over speed", c, -1.5f * 0.1f / 20.f, 1e-6);
    c = TestDrive_HeadingHoldCurvature(-3.f, 0.f, 0.f, 0.02f);
    ExpectNear("clamped to the lock at standstill", c, 0.02f, 1e-6);

    ExpectNear("wrap +3pi/2", TestDrive_WrapAngle(4.712389f), -1.570796f, 1e-4);
    ExpectNear("wrap -pi to +pi", TestDrive_WrapAngle(-3.14159265f), 3.14159265f, 1e-4);
}

/* While the autopilot has nothing to do, the wrapped PollCarControls stores exactly what the original stores. */
static void test_testdrive_idle_keeps_player_controls(void) {
    tCar_controls keys;
    tJoystick joystick;

    SetUpCar();
    ScribbleControls();
    PollCarControls__original(100);
    keys = gProgram_state.current_car.keys;
    joystick = gProgram_state.current_car.joystick;
    ExpectInt("the player steers right", keys.right, 1);

    ScribbleControls();
    PollFrame();
    ExpectInt("same keys", memcmp(&gProgram_state.current_car.keys, &keys, sizeof(keys)), 0);
    ExpectInt("same joystick", memcmp(&gProgram_state.current_car.joystick, &joystick, sizeof(joystick)), 0);
}

/* Once the race runs, the autopilot's controls replace the player's in the car, not in a copy. While a network
 * message is typed neither acts: the car gets no input, as in the original. */
static void test_testdrive_replaces_player_controls(void) {
    tCar_spec* car = &gProgram_state.current_car;
    tCar_controls none;
    int i;

    SetUpCar();
    gCountdown = 0;
    for (i = 0; i < 8; i++) { /* past TD_SETTLE_S */
        ScribbleControls();
        PollFrame();
    }
    ExpectInt("launch holds the throttle", car->keys.acc, 1);
    ExpectInt("the player's key is dropped", car->keys.right, 0);
    ExpectInt("steers with the stick: left", car->joystick.left, 0);
    ExpectInt("steers with the stick: right", car->joystick.right, -1);

    memset(&none, 0, sizeof(none));
    gEntering_message = 1;
    ScribbleControls();
    PollFrame();
    ExpectInt("typing: no keys", memcmp(&car->keys, &none, sizeof(none)), 0);
    ExpectInt("typing: no throttle", car->joystick.acc, -1);
    gEntering_message = 0;
}

/* The key the collision overlay polls for F12 (COLLISION_DEBUG_F12_KEY). */
#define TEST_F12_KEY 102

/* Draws the overlay with F12 up or down and returns how many of its vertices are away from the origin, where the
 * unused ones are. */
static int DrawOverlay(int pF12_down) {
    br_model* model;
    int i;
    int away;

    gKey_poll_counter = 1;
    gKey_array[TEST_F12_KEY] = pF12_down;
    CollisionDebug_Draw();
    gKey_array[TEST_F12_KEY] = 0;

    model = BrModelFind("collision_debug");
    ExpectTrue("overlay model allocated", model != NULL);
    away = 0;
    for (i = 0; model != NULL && i < model->nvertices; i++) {
        if (model->vertices[i].p.v[0] != 0.f || model->vertices[i].p.v[1] != 0.f || model->vertices[i].p.v[2] != 0.f) {
            away++;
        }
    }
    return away;
}

/* Invariants of the F12 overlay. While it is off (the default) it draws nothing: it used to add each active car's
 * collision box regardless, which showed as a black wire cage around any car whose body is smaller than its box.
 * Holding F12 switches it once. A recorded contact is drawn until the game's next DoCollisions, which the overlay
 * wraps and which still does its own work. */
static void test_collision_overlay(void) {
    static tPhysics_object obj;
    static tCollision_contact contact;
    static tWorld_callbacks callbacks;
    tPhysics_object* list = &obj;
    int edge = 4 * 3; /* vertices of an edge: two crossed ribbons of two triangles */
    int boxes_and_wall = (12 + 4) * edge;

    SetUpCar();
    memset(&obj, 0, sizeof(obj));
    obj.actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrMatrix34Identity(&obj.actor->t.t.mat);
    BrMatrix34Identity(&obj.transform_matrix);
    BrVector3Set(&obj.bb1.min, -1.f, 0.f, -2.f);
    BrVector3Set(&obj.bb1.max, 1.f, 1.f, 2.f);
    obj.disable_move_rotate = 1; /* at rest: DoCollisions has nothing to solve */
    gProgram_state.current_car.collision_info = &obj;
    gActive_car_list[0] = NULL;
    gNum_active_cars = 1;
    gDont_render_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gDont_render_actor->t.type = BR_TRANSFORM_IDENTITY; /* a transform would go to the renderer; there is none */

    DrawOverlay(0); /* a car slot without a car: only creates the overlay's actor */
    ExpectTrue("overlay actor added", gDont_render_actor->children != NULL);
    if (gDont_render_actor->children != NULL) {
        gDont_render_actor->children->render_style = BR_RSTYLE_NONE; /* nor is there one to draw this */
        gActive_car_list[0] = &gProgram_state.current_car;

        ExpectInt("off: draws nothing", DrawOverlay(0), 0);
        ExpectInt("F12: car box and test wall", DrawOverlay(1), boxes_and_wall);
        ExpectInt("F12 held: still on", DrawOverlay(1), boxes_and_wall);

        contact.object1 = &obj;
        BrVector3Set(&contact.r1, 0.f, 1.f, 0.f);
        BrVector3Set(&contact.normal, 0.f, 0.f, 1.f);
        CollisionDebug_Note(&contact, 1.f);
        ExpectInt("contact normal", DrawOverlay(0), boxes_and_wall + edge);

        obj.prev = &obj; /* a stale link, which the original clears when it sorts the list */
        DoCollisions(&list, &callbacks);
        ExpectTrue("the original ran", list == &obj && obj.prev == NULL);
        ExpectInt("next step: contact forgotten", DrawOverlay(0), boxes_and_wall);

        ExpectInt("F12 again: off", DrawOverlay(1), 0);
    }

    gNum_active_cars = 0;
    gActive_car_list[0] = NULL;
    gProgram_state.current_car.collision_info = NULL;
}

static void SetVariable(const char* pName, const char* pValue) {
#ifdef _WIN32
    _putenv_s(pName, pValue);
#else
    setenv(pName, pValue, 1);
#endif
}

/* With C2_RACE the game starts with a race where the main menu would open. The letters and the car icons of the race
 * screen, which the menu builds when it first opens, are there by then. After the race the menu comes. The game's own
 * InitPolyFonts runs here, with fonts that have no letters. */
static void test_race_instead_of_the_first_menu(void) {
    static const char folder[] = "c2_devtools_test";
    static const char* const fonts[] = { "TINYFONT", "BIGYELLOWTIMER", "MEDIUM_HEADUP", "BIG_ITALIC", "NETPOSFONT" };
    static tGraf_data graf_data;
    char path[128];
    FILE* f;
    size_t i;

    SetVariable("C2_RACE", "");
    ExpectInt("no race named: the menu", RaceStart_SkipsMenu(), 0);

    EnterTestFolder(folder);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(fonts); i++) {
        WriteTestFont(folder, fonts[i], BR_PMT_RGBA_4444, 16, 0, NULL);
    }
    sprintf(path, "%s/FontCol.TXT", folder); /* 27 fonts, a colour for each corner of their letters */
    f = fopen(path, "wb");
    if (!ExpectTrue("FontCol.TXT written", f != NULL)) {
        return;
    }
    for (i = 0; i < 27 * 4; i++) {
        fprintf(f, "1, 2, 3\n");
    }
    fclose(f);
    graf_data.car_icon_height = 16;
    gCurrent_graf_data = &graf_data;
    gIcons_pix = BrPixelmapAllocate(BR_PMT_RGBA_4444, 16, 32, NULL, 0); /* two cars */
    gCar_icons_model_actor = NULL;
    gProgram_state.prog_status = eProg_idling;

    SetVariable("C2_RACE", "TESTTRK.TXT");
    ExpectInt("the game goes on", DoMainScreen(), 1);
    ExpectInt("with a race", gProgram_state.prog_status, eProg_game_starting);
    ExpectTrue("car icons", gCar_icons_model_actor != NULL && gCar_icons[1].model != NULL);
    ExpectInt("letters", gPoly_fonts[kPolyfont_ingame_italic_red].available, 1);
    ExpectInt("after the race: the menu", RaceStart_SkipsMenu(), 0);

    SetVariable("C2_RACE", "");
    remove(path);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(fonts); i++) {
        RemoveTestFont(folder, fonts[i], 0);
    }
    LeaveTestFolder(folder);
    BrPixelmapFree(gIcons_pix);
    gIcons_pix = NULL;
    gCurrent_graf_data = NULL;
}

/* A race loads the file that C2_RACE names, whatever was chosen in the menu, and its own without C2_RACE. A name that
 * is too long is cut to what fits. */
static void test_race_file(void) {
    static tRace_list_spec chosen;
    static tRace_info race;
    char* file = gProgram_state.track_file_name;
    char long_name[sizeof(gProgram_state.track_file_name) + 20];

    strcpy(chosen.file_name, "Newcity1.TXT");
    race.race_spec = &chosen;
    memset(long_name, 'A', sizeof(long_name) - 1);
    long_name[sizeof(long_name) - 1] = '\0';

    SetVariable("C2_RACE", long_name);
    memset(file, 'x', sizeof(gProgram_state.track_file_name));
    FillInRaceInfo(&race);
    ExpectTrue("long name ends in the field", memchr(file, '\0', sizeof(gProgram_state.track_file_name)) == file + sizeof(gProgram_state.track_file_name) - 1);
    ExpectTrue("long name cut", strncmp(file, long_name, sizeof(gProgram_state.track_file_name) - 1) == 0);

    SetVariable("C2_RACE", "TESTTRK.TXT");
    FillInRaceInfo(&race);
    ExpectTrue("the file named by C2_RACE", strcmp(file, "TESTTRK.TXT") == 0);
    SetVariable("C2_RACE", "");
    FillInRaceInfo(&race);
    ExpectTrue("without it, the race's own", strcmp(file, "Newcity1.TXT") == 0);
}

static const tC2_test g_tests[] = {
    C2_TEST(testdrive_steering_helpers),
    C2_TEST(testdrive_idle_keeps_player_controls), /* before the one that starts the autopilot */
    C2_TEST(testdrive_replaces_player_controls),
    C2_TEST(collision_overlay),
    C2_TEST(race_instead_of_the_first_menu),
    C2_TEST(race_file),
};

int main(int argc, char** argv) {
#ifdef _WIN32
    _putenv("C2_TESTDRIVE=launch");
#else
    setenv("C2_TESTDRIVE", "launch", 1);
#endif
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("devtools", g_tests, argc, argv, NULL);
}
