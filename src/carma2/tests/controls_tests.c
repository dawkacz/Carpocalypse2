/* Controls and input tests (controls.c, joystick.c): joystick index cycling, actor-list callbacks and the
 * nearest-pedestrian search used by the debug/edit keys.
 * Runs without game data, a window, a renderer or an input device. */
#include "controls.h"
#include "globvars.h"
#include "joystick.h"
#include "pedestrn.h"

#include "test_harness.h"

#include <brender/brender.h>

#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern int C2_HOOK_FASTCALL FUN_0045a7f0(char* pFilename, void** pContext);

/* FUN_0045a7f0 (F4 actor-list callback): the context is two real pointers
 * (the original packed them into int[2], which truncates on x64).  Matching
 * .ACT files are added sorted, shown "Capitalised"; POWERUP/CPOINT/TRACKX
 * files and non-matching names are skipped. */
static void test_actor_list_callback(void) {
    static tHeadup_text_buffer buffer;
    char filter[] = ".ACT";
    char name1[] = "zebra.act";
    char name2[] = "Eagle.ACT";
    char name3[] = "powerup.act";
    char name4[] = "readme.txt";
    void* context[2];
    tHeadup_text* text;

    memset(&buffer, 0, sizeof(buffer));
    context[0] = &buffer;
    context[1] = filter;
    ExpectInt("actor list returns 0", FUN_0045a7f0(name1, context), 0);
    FUN_0045a7f0(name2, context);
    FUN_0045a7f0(name3, context);
    FUN_0045a7f0(name4, context);
    ExpectInt("actor list count", buffer.count, 2);
    text = buffer.texts;
    ExpectInt("actor list sorted first", text != NULL && strcmp(text->text, "Eagle.act") == 0, 1);
    ExpectInt("actor list sorted second", text != NULL && text->next != NULL && strcmp(text->next->text, "Zebra.act") == 0, 1);
    while (buffer.texts != NULL) {
        text = buffer.texts;
        buffer.texts = text->next;
        free(text);
    }
}

/* Invariant: cycling visits every attached gamepad once and wraps to 0; a disabled joystick (-1)
 * or an empty device list is never switched on or changed by cycling. */
static void test_cycle_joystick_index(void) {
    int i;
    int index;

    ExpectInt("joystick next 0 of 3", GetNextJoystickIndex(0, 3), 1);
    ExpectInt("joystick next 1 of 3", GetNextJoystickIndex(1, 3), 2);
    ExpectInt("joystick wrap 2 of 3", GetNextJoystickIndex(2, 3), 0);
    ExpectInt("joystick single pad wraps to itself", GetNextJoystickIndex(0, 1), 0);
    ExpectInt("joystick disabled stays disabled", GetNextJoystickIndex(-1, 3), -1);
    ExpectInt("joystick no devices keeps index", GetNextJoystickIndex(0, 0), 0);
    ExpectInt("joystick no devices, disabled", GetNextJoystickIndex(-1, 0), -1);
    ExpectInt("joystick unplugged pad restarts at 0", GetNextJoystickIndex(4, 2), 0);
    /* the original tables hold 16 devices: slot 15 always wraps */
    ExpectInt("joystick slot 14 of 20", GetNextJoystickIndex(14, 20), 15);
    ExpectInt("joystick slot 15 of 20 wraps", GetNextJoystickIndex(15, 20), 0);

    index = 0;
    for (i = 0; i < 5; i++) {
        index = GetNextJoystickIndex(index, 5);
    }
    ExpectInt("joystick full cycle of 5 returns to start", index, 0);
}

/* Invariant: FindNearestPed is a no-op when gPed_count == 0, picks the closest
 * pedestrian within 1e7 squared units, and writes sentinel 0x4b189680 when all
 * pedestrians are >= 1e7 squared units away. */
static void test_find_nearest_ped(void) {
    tPedestrian peds[3];
    tPedestrian* saved_array = gPedestrian_array;
    int saved_count = gPed_count;
    int saved_sel = gSelected_ped;
    int saved_near = gPed_nearness;
    br_vector3 saved_car_pos = gProgram_state.current_car.pos;

    memset(peds, 0, sizeof(peds));
    BrVector3Set(&gProgram_state.current_car.pos, 10.f, 0.f, 0.f);

    gPedestrian_array = peds;
    gPed_count = 0;
    gSelected_ped = 77;
    gPed_nearness = 0;
    FindNearestPed();
    ExpectInt("empty ped list leaves gSelected_ped", gSelected_ped, 77);
    ExpectInt("empty ped list leaves gPed_nearness", gPed_nearness, 0);

    BrVector3Set(&peds[0].pos, 20.f, 0.f, 0.f);  /* dist^2 = 100 */
    BrVector3Set(&peds[1].pos, 12.f, 1.f, 2.f);  /* dist^2 = 9 */
    BrVector3Set(&peds[2].pos, 15.f, 0.f, 0.f);  /* dist^2 = 25 */
    gPed_count = 3;
    FindNearestPed();
    ExpectInt("nearest ped index", gSelected_ped, 1);
    ExpectInt("ped nearness set", gPed_nearness, 1);

    BrVector3Set(&peds[0].pos, 10000.f, 0.f, 0.f); /* dist^2 > 1e7 */
    gPed_count = 1;
    FindNearestPed();
    ExpectInt("far ped fallback sentinel", gSelected_ped, 0x4b189680);
    ExpectInt("far ped nearness set", gPed_nearness, 1);

    gPedestrian_array = saved_array;
    gPed_count = saved_count;
    gSelected_ped = saved_sel;
    gPed_nearness = saved_near;
    gProgram_state.current_car.pos = saved_car_pos;
}

static const tC2_test g_tests[] = {

    C2_TEST(actor_list_callback),
    C2_TEST(cycle_joystick_index),
    C2_TEST(find_nearest_ped),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("controls", g_tests, argc, argv, NULL);
}
