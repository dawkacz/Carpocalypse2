/* A way into a race without the menus: C2_RACE. See race_start.h. */
#include "devtools/race_start.h"

#include "c2_fn.h"
#include "carpocalypse2_types.h"
#include "font.h"
#include "globvars.h"
#include "loading.h"
#include "mainmenu.h"

#include <stdlib.h>
#include <string.h>

/* The race file named by C2_RACE, or NULL. */
static const char* ChosenRace(void) {
    const char* race = getenv("C2_RACE");

    return race != NULL && race[0] != '\0' ? race : NULL;
}

int RaceStart_SkipsMenu(void) {
    static int skipped;

    if (skipped || ChosenRace() == NULL) {
        return 0;
    }
    skipped = 1;
    return 1;
}

/* Wraps the original (0x00494540), which shows the main menu. DoProgram calls it when the game starts and after each race.
 * Returns 0 to quit the game. */
int C2_HOOK_FASTCALL DoMainScreen(void) {
    if (RaceStart_SkipsMenu()) {
        InitPolyFonts(); /* normally done when the menu first opens: the race screen needs its letters and car icons */
        gProgram_state.prog_status = eProg_game_starting;
        return 1;
    }
    return DoMainScreen__original();
}

/* Wraps the original (0x0048d0e0), which takes the file of the race that is about to load from the list of races. */
void C2_HOOK_FASTCALL FillInRaceInfo(tRace_info* pThe_race) {
    const char* race = ChosenRace();
    char* file = gProgram_state.track_file_name;

    FillInRaceInfo__original(pThe_race);
    if (race != NULL) {
        strncpy(file, race, sizeof(gProgram_state.track_file_name) - 1);
        file[sizeof(gProgram_state.track_file_name) - 1] = '\0';
    }
}
