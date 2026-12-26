/* Developer tools tests (src/mods/devtools), and how the tools attach to the game (src/overrides.h): the C2_TESTDRIVE
 * autopilot's steering helpers and its wrapper around PollCarControls, the F12 collision overlay, the smash log,
 * starting in a race with C2_RACE and in a car with C2_CAR, and runs that repeat with C2_FRAME_TIME. Runs without game
 * data, a window, a renderer or an input device.
 *
 * main sets C2_TESTDRIVE=launch for the whole run, because the autopilot reads it once. The autopilot only acts once
 * the race clock runs, so the tests choose with gCountdown and the frame clock whether it does. */
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "c2_fn.h"
#include "controls.h"
#include "cutscene.h"
#include "drmem.h"
#include "globvars.h"
#include "globvrbm.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "input.h"
#include "loading.h"
#include "mainmenu.h"
#include "physics.h"
#include "polyfont.h"
#include "devtools/collision_debug.h"
#include "devtools/fixed_clock.h"
#include "devtools/object_log.h"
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
    _putenv_s(pName, pValue != NULL ? pValue : ""); /* an empty value takes the variable away */
#else
    if (pValue != NULL) {
        setenv(pName, pValue, 1);
    } else {
        unsetenv(pName);
    }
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

    gNumber_of_races = 3; /* the last one, which closes its group, is on the chosen track */
    strcpy(gRace_list[0].file_name, "Newcity1.TXT");
    strcpy(gRace_list[1].file_name, "Newsumo.TXT");
    strcpy(gRace_list[2].file_name, "testtrk.txt");
    gRace_list[2].is_boundary = 1;
    gRace_list[2].group = &gRace_groups[1];
    gProgram_state.current_race_index = 0;

    SetVariable("C2_RACE", "TESTTRK.TXT");
    DoMainScreen();
    ExpectInt("the race of that track", gProgram_state.current_race_index, 2);
    ExpectTrue("its group", gCurrent_race_group == &gRace_groups[1]);
    ExpectInt("its kind", gIs_boundary_race, 1);
    ExpectInt("with a race", gProgram_state.prog_status, eProg_game_starting);
    ExpectTrue("car icons", gCar_icons_model_actor != NULL && gCar_icons[1].model != NULL);
    ExpectInt("letters", gPoly_fonts[kPolyfont_ingame_italic_red].available, 1);
    ExpectInt("after the race: the menu", RaceStart_SkipsMenu(), 0);

    SetVariable("C2_RACE", "");
    memset(gRace_list, 0, 3 * sizeof(gRace_list[0]));
    gNumber_of_races = 0;
    gProgram_state.current_race_index = 0;
    gCurrent_race_group = NULL;
    gIs_boundary_race = 0;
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

/* The player starts the race in the car that C2_CAR names, and owns it once from then on. An unknown name, or none,
 * leaves the player's own car. */
static void test_race_car(void) {
    static tRace_list_spec chosen;
    static tRace_info race;
    static tOpponent cars[3];
    tOpponent* opponents = gOpponents;
    int count = gNumber_of_racers;

    race.race_spec = &chosen;
    strcpy(cars[0].car_file_name, "TESTCAR.TXT");
    strcpy(cars[1].car_file_name, "PICKUP.TXT");
    strcpy(cars[2].car_file_name, "FIRETRK.TXT");
    gOpponents = cars;
    gNumber_of_racers = 3;
    gProgram_state.number_of_cars = 1;
    gProgram_state.cars_available[0] = 0;
    gProgram_state.current_car_index = 0;

    SetVariable("C2_CAR", "");
    FillInRaceInfo(&race);
    ExpectInt("no car named: the player's own", gProgram_state.current_car_index, 0);
    SetVariable("C2_CAR", "NOSUCH.TXT");
    FillInRaceInfo(&race);
    ExpectInt("unknown car: the player's own", gProgram_state.current_car_index, 0);
    ExpectInt("unknown car: none added", gProgram_state.number_of_cars, 1);
    SetVariable("C2_CAR", "firetrk.txt");
    FillInRaceInfo(&race);
    FillInRaceInfo(&race);
    ExpectInt("the car named by C2_CAR", gProgram_state.current_car_index, 2);
    ExpectInt("owned once", gProgram_state.number_of_cars, 2);
    ExpectInt("in the garage", gProgram_state.cars_available[1], 2);

    SetVariable("C2_CAR", "");
    gOpponents = opponents;
    gNumber_of_racers = count;
    gProgram_state.number_of_cars = 1;
    gProgram_state.current_car_index = 0;
}

extern FILE* gDiagnostic_file;
extern int gCount_queued_smashes;
extern tQueued_smash gQueued_smashes[20];
extern tSmash_vertex gSmash_glass_fragments[200];
extern br_actor* gUniverse_actor;
extern tSmashable_level* C2_HOOK_FAKE_THISCALL FUN_004ee290(tCar_spec* pCar, tPhysics_object* pCollision_info, br_vector3* pPosition, br_vector3* pOptional_position, br_actor* pActor, tSmashable_item_spec* pArg6, tCar_crush_smashable_part* pSmashable, float pArg8, undefined4 pArg9, undefined4 pArg10);
extern void C2_HOOK_FASTCALL FlushSmashQueue(int pFlush_powerups);
extern void C2_HOOK_FASTCALL CreateSmashedGlassFragments(tU32 pSeed, br_vector3* pDirection, br_actor* pSource_actor, tU32 pTime, int pFace_count, const tU16* pSource_faces, int pVertex_count, const tU16* pSource_vertices, br_material* pOwner, tU32 pFlags, float pLongest_edge_squared, tSmashable_initial_speed_spec* pInitial_speed, const int* pLifetime_range, tU32 pFragment_owner, br_matrix34* pSource_transform);

/* A window on an actor with a model of one triangle. Its first damage level needs a hit of 10, the next one 20, ... */
typedef struct {
    tCar_crush_smashable_part part;
    tSmashable_level levels[5];
    br_material material;
    char name[16];
    br_actor* actor;
    br_model model;
    br_vertex vertices[3];
} tWindow;

static tWindow* NewWindow(int pLevels) {
    static tWindow window;
    int i;

    memset(&window, 0, sizeof(window));
    strcpy(window.name, "?SCREEN.MAT");
    window.material.identifier = window.name;
    window.part.funk_material = &window.material;
    window.part.funk = -1; /* no animated texture */
    window.part.count_smashable_levels = pLevels;
    window.part.levels = window.levels;
    for (i = 0; i < pLevels; i++) {
        window.levels[i].trigger_threshold = 10.f * i;
    }
    window.model.identifier = "WINDOW.DAT";
    window.model.nvertices = 3;
    window.model.nfaces = 1;
    window.model.vertices = window.vertices;
    window.actor = BrActorAllocate(BR_ACTOR_MODEL, NULL);
    window.actor->identifier = "WINDOW.ACT";
    window.actor->model = &window.model;
    return &window;
}

/* From here on the game's diagnostics go to a temporary file. */
static void StartDiagnostics(void) {
    gDiagnostic_file = tmpfile();
}

/* What was written since the start or the last call. */
static const char* Diagnostics(void) {
    static char text[16384];
    size_t size;

    rewind(gDiagnostic_file);
    size = fread(text, 1, sizeof(text) - 1, gDiagnostic_file);
    text[size] = '\0';
    fclose(gDiagnostic_file);
    StartDiagnostics();
    return text;
}

static void StopDiagnostics(void) {
    fclose(gDiagnostic_file);
    gDiagnostic_file = NULL;
}

static int Times(const char* pText, const char* pWord) {
    int n = 0;

    while ((pText = strstr(pText, pWord)) != NULL) {
        pText++;
        n++;
    }
    return n;
}

/* Each line of the log says what object_log.h promises, and there are none without C2_OBJLOG. */
static void test_smash_log(void) {
    static const tU16 indices[3] = { 2, 0, 7 };
    tWindow* window = NewWindow(5);
    tQueued_smash smash;
    const char* text;

    memset(&smash, 0, sizeof(smash));
    window->part.field_0x4c = 2;
    window->levels[2].collision_type = kTextureLevelCollisionChange_PassThrough;
    StartDiagnostics();

    ObjectLog_SmashInput(&window->part, window->actor, 12.5f, 1);
    ObjectLog_SmashApplied(&smash, &window->part, window->actor, 1);
    ObjectLog_GlassFragments(window->actor, 1, 3, indices);
    ExpectStr("nothing without the switch", Diagnostics(), "");

    SetVariable("C2_OBJLOG", "1");
    ObjectLog_SmashInput(&window->part, window->actor, 12.5f, 1);
    text = Diagnostics();
    ExpectTrue("the hit", strstr(text, "input=12.5 current=1 count=5") != NULL);
    ExpectInt("three levels at most", Times(text, "SMASHTHRESH"), 3);
    ExpectTrue("what level 3 needs", strstr(text, "level=3 threshold=30 collision=0") != NULL);

    ObjectLog_SmashApplied(&smash, &window->part, window->actor, 1);
    ExpectTrue("the new level", strstr(Diagnostics(), "from=1 to=2 count=5 collision=1 name=?SCREEN.MAT") != NULL);

    ObjectLog_GlassFragments(window->actor, 1, 3, indices);
    text = Diagnostics();
    ExpectTrue("which vertices", strstr(text, "faces=1 vertices=3") != NULL && strstr(text, "range=0..7") != NULL);
    ExpectTrue("which model", strstr(text, "model_name=WINDOW.DAT actor_name=WINDOW.ACT") != NULL);
    ExpectInt("one that the model does not have", Times(text, "OUTSIDE_MODEL"), 1);
    ExpectTrue("it is this one", strstr(text, "index[2]=7 OUTSIDE_MODEL") != NULL);

    window->model.identifier = NULL;
    ObjectLog_GlassFragments(window->actor, 1, 3, indices);
    ExpectTrue("no name", strstr(Diagnostics(), "model_name=<NULL>") != NULL);

    SetVariable("C2_OBJLOG", NULL);
    StopDiagnostics();
    BrActorFree(window->actor);
}

/* The game's own functions write the log: for a hit that is too weak, a window that breaks, and glass. */
static void test_smash_log_from_the_game(void) {
    static const tU16 face[3] = { 0, 1, 2 };
    static const int lifetime[2] = { 1000, 2000 };
    br_actor* universe = gUniverse_actor;
    tWindow* window = NewWindow(3);
    tSmashable_initial_speed_spec speed;
    br_vector3 point;
    br_matrix34 mat;
    const char* text;
    size_t i;

    memset(&speed, 0, sizeof(speed));
    memset(&point, 0, sizeof(point));
    BrMatrix34Identity(&mat);
    gUniverse_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    BrActorAdd(gUniverse_actor, window->actor);
    SetVariable("C2_OBJLOG", "1");
    StartDiagnostics();

    gCount_queued_smashes = 0;
    ExpectTrue("too weak", FUN_004ee290(NULL, NULL, &point, NULL, window->actor, NULL, &window->part, 5.f, 0, 0) == NULL);
    text = Diagnostics();
    ExpectTrue("the hit is logged", strstr(text, "SMASHINPUT") != NULL);
    ExpectInt("with the two levels there are", Times(text, "SMASHTHRESH"), 2);

    window->levels[1].flags = 1; /* no shrapnel on the way to level 2, which would need a camera */
    window->levels[2].flags = 1;
    window->levels[2].collision_type = kTextureLevelCollisionChange_PassThrough;
    memset(&gQueued_smashes[0], 0, sizeof(gQueued_smashes[0]));
    gQueued_smashes[0].actor = window->actor;
    gQueued_smashes[0].smashable = &window->part;
    gQueued_smashes[0].field_0x38 = 2; /* the level it goes to */
    gCount_queued_smashes = 1;
    FlushSmashQueue(1);
    ExpectTrue("the broken window is logged", strstr(Diagnostics(), "from=0 to=2 count=3 collision=1 name=>SCREEN.MAT") != NULL);

    for (i = 0; i < CARPOCALYPSE2_ASIZE(gSmash_glass_fragments); i++) {
        gSmash_glass_fragments[i].end_time = 1; /* all in use for something more important, so no glass is made */
        gSmash_glass_fragments[i].priority = 255;
    }
    CreateSmashedGlassFragments(1, &point, window->actor, 0, 1, face, 3, face, NULL, 0, 1000.f, &speed, lifetime, 0, &mat);
    ExpectTrue("the glass is logged", strstr(Diagnostics(), "GLASSFRAG actor=") != NULL);
    memset(gSmash_glass_fragments, 0, sizeof(gSmash_glass_fragments));

    SetVariable("C2_OBJLOG", NULL);
    StopDiagnostics();
    BrActorFree(gUniverse_actor);
    gUniverse_actor = universe;
}

/* With C2_RACE the game goes straight to the race, without the films it starts with. */
static void test_race_instead_of_the_films(void) {
    static const char folder[] = "c2_devtools_test";
    const char* text;

    EnterTestFolder(folder);
    gBack_screen = BrPixelmapAllocate(BR_PMT_RGB_565, 16, 16, NULL, 0);
    gDepth_buffer = BrPixelmapAllocate(BR_PMT_DEPTH_16, 16, 16, NULL, 0);
    gKey_array[eTest_key_down] = 0; /* the game waits for this after the films */
    StartDiagnostics();
    SetVariable("C2_RACE", "TESTTRK.TXT");
    DoOpeningAnimation();
    ExpectTrue("no film", strstr(Diagnostics(), ".SMK") == NULL);
    SetVariable("C2_RACE", "");
    DoOpeningAnimation();
    text = Diagnostics();
    ExpectTrue("the first film", strstr(text, "INTERPLAYGO.SMK") != NULL);
    ExpectTrue("the second film", strstr(text, "MIX_INTR.SMK") != NULL);
    StopDiagnostics();
    BrPixelmapFree(gBack_screen);
    BrPixelmapFree(gDepth_buffer);
    gBack_screen = NULL;
    gDepth_buffer = NULL;
    LeaveTestFolder(folder);
}

/* The game's clock with C2_FRAME_TIME. Invariant: it stands still during a picture and moves on by that many milliseconds
 * when one is shown, but for a loop that only waits for time to pass; without the variable it is the real clock. */
static void test_fixed_clock(void) {
    static const char* const off[] = { "", "0", "-5", "1001", "fast" };
    tU32 start;
    tU32 now;
    size_t i;
    long reads;

    SetVariable("C2_FRAME_TIME", "40");
    start = PDGetTotalTime();
    for (i = 0; i < 500; i++) {
        PDGetTotalTime();
    }
    ExpectInt("still during a picture", (int)(PDGetTotalTime() - start), 0);
    FixedClock_PictureShown();
    ExpectInt("one picture later", (int)(PDGetTotalTime() - start), 40);
    FixedClock_PictureShown();
    FixedClock_PictureShown();
    ExpectInt("three pictures later", (int)(PDGetTotalTime() - start), 120);
    for (reads = 0; PDGetTotalTime() - start < 200 && reads < 1000000; reads++) {
    }
    ExpectTrue("a loop that waits comes to its end", reads < 1000000);
    FixedClock_PictureShown();
    now = PDGetTotalTime();
    ExpectInt("still again with the next picture", (int)(PDGetTotalTime() - now), 0);
    for (i = 0; i < CARPOCALYPSE2_ASIZE(off); i++) {
        tU32 real = 12345;

        SetVariable("C2_FRAME_TIME", off[i]);
        FixedClock_Read(&real);
        ExpectInt(off[i], (int)real, 12345);
    }
}

/* The random numbers with C2_FRAME_TIME. Invariant: the same from every start of the game, a pedestrian's seed is its
 * place in the list, and that of broken glass the time, rather than an address; without the variable all stay as the game
 * has them. */
static void test_fixed_random_numbers(void) {
    extern tPedestrian* gPedestrian_array;
    static tPedestrian pedestrians[4];
    tPedestrian* kept = gPedestrian_array;
    int kept_sound = gSound_override;
    tU32 seed;
    int first;

    gSound_override = 0;
    gPedestrian_array = pedestrians;
    SetVariable("C2_FRAME_TIME", "33");
    srand(77);
    CreateStainlessClasses();
    first = rand();
    srand(78);
    CreateStainlessClasses();
    ExpectInt("the same number after another seed", rand(), first);
    ExpectInt("no sound", gSound_override, 1);
    gSound_override = 0;
    seed = 99;
    FixedClock_PedestrianSeed(&seed, &pedestrians[3]);
    ExpectInt("a pedestrian's seed", (int)seed, 3);
    FixedClock_SeedFromClock(&seed);
    ExpectInt("the seed of broken glass", (int)seed, (int)PDGetTotalTime());
    SetVariable("C2_FRAME_TIME", "");
    srand(77);
    first = rand();
    srand(77);
    CreateStainlessClasses();
    ExpectInt("the game's own seed", rand(), first);
    ExpectInt("sound", gSound_override, 0);
    seed = 99;
    FixedClock_PedestrianSeed(&seed, &pedestrians[3]);
    ExpectInt("the pedestrian's own seed", (int)seed, 99);
    FixedClock_SeedFromClock(&seed);
    ExpectInt("the glass's own seed", (int)seed, 99);
    gPedestrian_array = kept;
    gSound_override = kept_sound;
}

/* The order that BRender puts a model's faces in: "2130" is face 2 of the model first. pMaterials has the faces' materials. */
static const char* FaceOrder(br_material* const* pMaterials, int pCount) {
    static char order[16];
    br_model* model = BrModelAllocate("ordered", 3 * pCount, pCount);
    const struct v11model* prepared;
    int count = 0;
    int i;
    int j;

    for (i = 0; i < pCount; i++) {
        for (j = 0; j < 3; j++) {
            model->faces[i].vertices[j] = (br_uint_16)(3 * i + j);
            BrVector3Set(&model->vertices[3 * i + j].p, j == 1 ? 1.f : 0.f, j == 2 ? 1.f : 0.f, (float)i);
        }
        model->faces[i].material = pMaterials[i];
    }
    model->flags = BR_MODF_KEEP_ORIGINAL;
    BrModelAdd(model);
    prepared = model->prepared;
    for (i = 0; i < prepared->ngroups; i++) {
        for (j = 0; j < prepared->groups[i].nfaces; j++) {
            order[count++] = (char)('0' + prepared->groups[i].face_user[j]);
        }
    }
    order[count] = '\0';
    BrModelRemove(model);
    BrModelFree(model);
    return order;
}

/* The order of faces with C2_FRAME_TIME. Invariant: it goes by the names of the materials, and of two with the same name by
 * the first one in the model, wherever they are in memory; without the variable it is the original's, by address. */
static void test_steady_order_of_faces(void) {
    static br_material materials[4]; /* in the order of their addresses */
    br_material* one_way[4];
    br_material* another_way[4];
    int kept_sound = gSound_override;
    int i;

    /* faces 0 to 3 have the materials c, b, a and another b */
    one_way[0] = &materials[0], one_way[1] = &materials[1], one_way[2] = &materials[3], one_way[3] = &materials[2];
    another_way[0] = &materials[2], another_way[1] = &materials[3], another_way[2] = &materials[1], another_way[3] = &materials[0];
    SetVariable("C2_FRAME_TIME", "");
    CreateStainlessClasses();
    ExpectStr("by address", FaceOrder(one_way, 4), "0132");
    ExpectStr("by other addresses", FaceOrder(another_way, 4), "3201");
    SetVariable("C2_FRAME_TIME", "33");
    CreateStainlessClasses();
    for (i = 0; i < 4; i++) {
        one_way[i]->identifier = (char*)(i == 0 ? "c" : i == 2 ? "a" : "b");
    }
    ExpectStr("by name", FaceOrder(one_way, 4), "2130");
    for (i = 0; i < 4; i++) {
        another_way[i]->identifier = (char*)(i == 0 ? "c" : i == 2 ? "a" : "b");
    }
    ExpectStr("by name at other addresses", FaceOrder(another_way, 4), "2130");
    another_way[1]->identifier = NULL;
    another_way[3] = NULL;
    ExpectStr("no material, then no name", FaceOrder(another_way, 4), "3120");
    SetVariable("C2_FRAME_TIME", "");
    CreateStainlessClasses();
    gSound_override = kept_sound;
}

/* The checksum in the telemetry. Invariant: it changes with whatever moves, a pedestrian or one more loose object, and is
 * the same for the same world. */
static void test_world_checksum(void) {
    extern tPedestrian* gPedestrian_array;
    extern int gPed_count;
    static tPedestrian pedestrians[2];
    tPedestrian* kept = gPedestrian_array;
    int kept_count = gPed_count;
    tU32 still;

    gPedestrian_array = pedestrians;
    gPed_count = 2;
    still = TestDrive_WorldChecksum();
    ExpectTrue("the same world", TestDrive_WorldChecksum() == still);
    pedestrians[1].pos.v[2] = .001f;
    ExpectTrue("a pedestrian moved", TestDrive_WorldChecksum() != still);
    pedestrians[1].pos.v[2] = 0.f;
    pedestrians[0].hit_points = 1;
    ExpectTrue("a pedestrian was hurt", TestDrive_WorldChecksum() != still);
    pedestrians[0].hit_points = 0;
    ExpectTrue("back as it was", TestDrive_WorldChecksum() == still);
    gPedestrian_array = kept;
    gPed_count = kept_count;
}

static const tC2_test g_tests[] = {
    C2_TEST(testdrive_steering_helpers),
    C2_TEST(testdrive_idle_keeps_player_controls), /* before the one that starts the autopilot */
    C2_TEST(testdrive_replaces_player_controls),
    C2_TEST(collision_overlay),
    C2_TEST(smash_log),
    C2_TEST(smash_log_from_the_game),
    C2_TEST(race_instead_of_the_first_menu),
    C2_TEST(race_file),
    C2_TEST(race_car),
    C2_TEST(race_instead_of_the_films),
    C2_TEST(fixed_clock),
    C2_TEST(fixed_random_numbers),
    C2_TEST(steady_order_of_faces),
    C2_TEST(world_checksum),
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
