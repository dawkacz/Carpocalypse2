/* A way into a race without the menus, and into any car: C2_RACE and C2_CAR. See race_start.h. */
#include "devtools/race_start.h"

#include "c2_fn.h"
#include "carpocalypse2_macros.h"
#include "carpocalypse2_types.h"
#include "cutscene.h"
#include "font.h"
#include "globvars.h"
#include "loading.h"
#include "mainmenu.h"
#include "utility.h"

#include <stdlib.h>
#include <string.h>

/* The race file named by C2_RACE, or NULL. */
static const char* ChosenRace(void) {
    const char* race = getenv("C2_RACE");

    return race != NULL && race[0] != '\0' ? race : NULL;
}

/* Go to the first race of the list that is on the chosen track, as InitGame does for the first race of all, so that the
 * race has its own opponents and laps. A track that is not in the list keeps those of the current race. */
static void GoToChosenRace(void) {
    int i;

    for (i = 0; i < gNumber_of_races; i++) {
        if (DRStricmp(gRace_list[i].file_name, ChosenRace()) == 0) {
            gProgram_state.current_race_index = i;
            gCurrent_race_group = gRace_list[i].group;
            gIs_boundary_race = gRace_list[i].is_boundary;
            return;
        }
    }
}

int RaceStart_SkipsMenu(void) {
    static int skipped;

    if (skipped || ChosenRace() == NULL) {
        return 0;
    }
    skipped = 1;
    return 1;
}

/* Wraps the original (0x0043f330), which shows the films that the game starts with: not on the way to a race. */
void C2_HOOK_FASTCALL DoOpeningAnimation(void) {
    if (ChosenRace() == NULL) {
        DoOpeningAnimation__original();
    }
}

/* Wraps the original (0x00494540), which shows the main menu. DoProgram calls it when the game starts and after each race. */
void C2_HOOK_FASTCALL DoMainScreen(void) {
    if (RaceStart_SkipsMenu()) {
        InitPolyFonts(); /* normally done when the menu first opens: the race screen needs its letters and car icons */
        GoToChosenRace();
        gProgram_state.prog_status = eProg_game_starting;
        return;
    }
    DoMainScreen__original();
}

/* Put the player in the car that C2_CAR names: the opponent list has the cars, by their files. The car joins those the
 * player owns, so the car menu shows it as the chosen one. A name that is not in the list changes nothing. */
static void TakeChosenCar(void) {
    const char* car = getenv("C2_CAR");
    int index;
    int i;

    if (car == NULL || car[0] == '\0') {
        return;
    }
    for (index = 0; index < gNumber_of_racers; index++) {
        if (DRStricmp(gOpponents[index].car_file_name, car) == 0) {
            break;
        }
    }
    if (index == gNumber_of_racers) {
        return;
    }
    for (i = 0; i < gProgram_state.number_of_cars; i++) {
        if (gProgram_state.cars_available[i] == index) {
            break;
        }
    }
    if (i == gProgram_state.number_of_cars && i < (int)CARPOCALYPSE2_ASIZE(gProgram_state.cars_available)) {
        gProgram_state.cars_available[gProgram_state.number_of_cars++] = index;
    }
    gProgram_state.current_car_index = index;
}

/* Wraps the original (0x0048d0e0), which takes the file of the race that is about to load from the list of races. The
 * player's car loads after this, so C2_CAR chooses it here. */
void C2_HOOK_FASTCALL FillInRaceInfo(tRace_info* pThe_race) {
    const char* race = ChosenRace();
    char* file = gProgram_state.track_file_name;

    FillInRaceInfo__original(pThe_race);
    if (race != NULL) {
        strncpy(file, race, sizeof(gProgram_state.track_file_name) - 1);
        file[sizeof(gProgram_state.track_file_name) - 1] = '\0';
    }
    TakeChosenCar();
}
