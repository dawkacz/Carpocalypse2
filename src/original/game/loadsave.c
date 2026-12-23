#include "loadsave.h"

#include "globvars.h"
#include "globvrpb.h"
#include "loading.h"
#include "platform.h"
#include "utility.h"

#include "carpocalypse2_macros.h"

#include "c2_string.h"
#include "loadsave.h"

#include "platform.h"
#include "globvars.h"
#include "loading1.h"
#include "packfile.h"
#include "utility.h"
extern void C2_HOOK_FASTCALL SplungeSomeData(void* pData, size_t size);
// GLOBAL: CARMA2_HW 0x00688780
tSave_game gStashed_save_game;

// GLOBAL: CARMA2_HW 0x0068b8ec
int gSave_game_out_of_sync;

// GLOBAL: CARMA2_HW 0x0068c728
int gCount_saved_games;

int gFrontend_count_saved_games;

// GLOBAL: CARMA2_HW 0x0068c72c
tSave_game* gSaved_games;

void C2_HOOK_FASTCALL RestoreSinglePlayerState(void) {

    LoadRaces(gRace_list, &gNumber_of_races, -1);
    DoLoadGame2(&gStashed_save_game);
    gValid_stashed_save_game = 0;
}

#ifdef CARPOCALYPSE2_MATCHING
extern void* C2_HOOK_CDECL BrMemAllocate();
extern FILE* C2_HOOK_FASTCALL DRfopen(const char* pFilename, const char* pMode);
extern void C2_NORETURN C2_HOOK_FASTCALL PDFatalError(const char* pThe_str);
extern void C2_HOOK_FASTCALL PDGetCurrentDate(char* pTimeStr);
extern void C2_HOOK_FASTCALL PDGetCurrentTime(char* pTimeStr);
extern int C2_HOOK_FASTCALL PFfclose(FILE* pFile);
extern br_size_t C2_HOOK_FASTCALL PFfread(void* buf, br_size_t size, unsigned int n, void* f);
extern int C2_HOOK_FASTCALL PFfseek(FILE* pF, int offset, int whence);
extern int C2_HOOK_FASTCALL PFftell(FILE* pF);
extern void C2_HOOK_FASTCALL PFrewind(FILE* pF);
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern tPath_name gApplication_path;
extern br_matrix34 gCamera_to_world;
extern int gCancel_recover;
extern int gCurrent_APO_levels[3];
extern int gIs_boundary_race;
extern int gNumber_of_races;
extern tProgram_state gProgram_state;
extern tRace_list_spec gRace_list[100];
extern char g_source_exists[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_CDECL BrMemFree();
#endif

#ifdef CARPOCALYPSE2_MATCHING
// GLOBAL: CARMA2_HW 0x00658748
const char gSaved_games_filename[] = "SAVEDGAMES.ARS";

// GLOBAL: CARMA2_HW 0x00658758
const char gSaved_games_list_started_str[] = "Saved games list already started";

// GLOBAL: CARMA2_HW 0x00591104
const char gFile_mode_rb[] = "rb";
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL PDFileUnlock(const char* pThe_path);
extern int C2_HOOK_FASTCALL PFfwrite(const void* buf, br_size_t size, unsigned int n, void* f);
extern int gCurrent_APO_potential_levels[3];
extern tNet_mode gNet_mode;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gString_00658744[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchString_00658744[];
#endif
// FUNCTION: CARMA2_HW 0x00466e90
void C2_HOOK_FASTCALL MaybeRestoreSavedGame(void) {

    if (gValid_stashed_save_game) {
        RestoreSinglePlayerState();
    }
}

// FUNCTION: CARMA2_HW 0x00491ce0
int C2_HOOK_FASTCALL DoLoadGame2(tSave_game* pSave_game) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gProgram_state.cars_available) != 60);
    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gCurrent_APO_levels) != 3);

    if (pSave_game->magic != 0x12345678) {
        return 0;
    }
    gProgram_state.skill_level = pSave_game->skill_level;
    gProgram_state.game_completed = pSave_game->game_completed;
    gProgram_state.current_race_index = pSave_game->current_race_index;
    gCurrent_race_group = gRace_list[gProgram_state.current_race_index].group;
    gIs_boundary_race = pSave_game->is_boundary_race;
    gProgram_state.credits = pSave_game->credits;
    strcpy(gProgram_state.car_name, pSave_game->car_name);
    strcpy(gProgram_state.player_name, pSave_game->player_name);
    for (i = 0; i < gNumber_of_races; i++) {
        gRace_list[i].count_opponents = pSave_game->races_finished[i];
    }
    gProgram_state.number_of_cars = pSave_game->number_of_cars;
    gProgram_state.current_car_index = pSave_game->current_car_index;
    memcpy(gProgram_state.cars_available, pSave_game->cars, sizeof(gProgram_state.cars_available));
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gCurrent_APO_levels); i++) {
        gCurrent_APO_levels[i] = gProgram_state.current_car.power_up_levels[i] = pSave_game->apo_levels[i];
        gCurrent_APO_potential_levels[i] = gProgram_state.current_car.power_up_slots[i] = pSave_game->apo_potential[i];
    }
    gProgram_state.field_0x2c = 1;
    return 1;
}

#ifdef C2_USE_ASM
#include "asm/game/loadsave/00491e50_DoLoadMostRecentGame.c"
#else
// FUNCTION: CARMA2_C 0x00491e50
void C2_HOOK_FASTCALL DoLoadMostRecentGame(void) {

    if (StartSavedGamesList()) {
        DoLoadGame(0);
        EndSavedGamesList();
    }
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/loadsave/004919a0_MakeSavedGame.c"
#else
// FUNCTION: CARMA2_C 0x004919a0
void C2_HOOK_FASTCALL MakeSavedGame(tSave_game* pSave_game) {
    int i;

    C2_HOOK_BUG_ON(CARPOCALYPSE2_ASIZE(gProgram_state.cars_available) != 60);

    pSave_game->magic = 0x12345678;
    pSave_game->skill_level = gProgram_state.skill_level;
    pSave_game->game_completed = gProgram_state.game_completed;
    pSave_game->current_race_index = gProgram_state.current_race_index;
    pSave_game->is_boundary_race = gIs_boundary_race;
    pSave_game->credits = gProgram_state.credits;
    strcpy(pSave_game->car_name, gProgram_state.car_name);
    strcpy(pSave_game->player_name, gProgram_state.player_name);
    PDGetCurrentTime(pSave_game->time);
    PDGetCurrentDate(pSave_game->date);
    for (i = 0; i < gNumber_of_races; i++) {
        pSave_game->races_finished[i] = gRace_list[i].count_opponents;
    }
    pSave_game->number_of_cars = gProgram_state.number_of_cars;
    pSave_game->current_car_index = gProgram_state.current_car_index;
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gProgram_state.cars_available); i++) {
        pSave_game->cars[i] = gProgram_state.cars_available[i];
    }
    for (i = 0; i < 3; i++) {
        pSave_game->apo_levels[i] = gCurrent_APO_levels[i];
        pSave_game->apo_potential[i] = gCurrent_APO_potential_levels[i];
    }
}
#endif
#include "carpocalypse2_types.h"

static __inline void C2_HOOK_FASTCALL Encryptificate(tSave_game* pSave_games, int pCount) {

    C2_HOOK_BUG_ON(sizeof(tSave_game) != 0x328);
    SplungeSomeData(pSave_games, pCount * sizeof(tSave_game));
}


// MakeSavedGame

#ifdef C2_USE_ASM
#include "asm/game/loadsave/00491ac0_DoSaveGame.c"
#else
// FUNCTION: CARMA2_C 0x00491ac0
void C2_HOOK_FASTCALL DoSaveGame(void) {
    tPath_name the_path;
    tSave_game save_game;
    FILE* f;
    int i;

    C2_HOOK_BUG_ON(sizeof(tSave_game) != 0x328);

    if (gNet_mode != eNet_mode_none) {
        return;
    }
    PathCat(the_path, gApplication_path, "SAVEDGAMES.ARS");
    PDFileUnlock(the_path);
    f = DRfopen(the_path, "ab+");
    if (f == NULL) {
        return;
    }
    PFfseek(f, 0, SEEK_END);
    for (i = 0; i < 3; i++) {
        gCurrent_APO_potential_levels[i] = gProgram_state.current_car.power_up_slots[i];
    }
    for (i = 0; i < 3; i++) {
        gCurrent_APO_levels[i] = gProgram_state.current_car.power_up_levels[i];
    }
    MakeSavedGame(&save_game);
    Encryptificate(&save_game, 1);
    PFfwrite(&save_game, 1, sizeof(save_game), f);
    PFfclose(f);
    gSave_game_out_of_sync = 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/loadsave/00491bb0_StartSavedGamesList.c"
#else
// FUNCTION: CARMA2_C 0x00491bb0
int C2_HOOK_FASTCALL StartSavedGamesList(void) {
    tPath_name path;
    FILE* f;
    int filesize;

    C2_HOOK_BUG_ON(sizeof(tSave_game) != 0x328);

    if (gSaved_games != NULL) {
        PDFatalError("Saved games list already started");
    }
    PathCat(path, gApplication_path, "SAVEDGAMES.ARS");
    f = DRfopen(path, "rb");
    if (f == NULL) {
        return 0;
    }
    PFfseek(f, 0, SEEK_END);
    filesize = PFftell(f);
    PFrewind(f);
    gCount_saved_games = filesize / sizeof(tSave_game);
    gSaved_games = BrMemAllocate(filesize, kMem_misc);
    PFfread(gSaved_games, 1, filesize, f);
    Encryptificate(gSaved_games, gCount_saved_games);
    PFfclose(f);
    return gCount_saved_games;
}
#endif

// FUNCTION: CARMA2_HW 0x00491c90
void C2_HOOK_FASTCALL EndSavedGamesList(void) {

    if (gSaved_games != NULL) {
        BrMemFree(gSaved_games);
    }
    gSaved_games = NULL;
}

// FUNCTION: CARMA2_HW 0x00491cb0
tSave_game* C2_HOOK_FASTCALL GetNthSavedGame(int pN) {
    if (gSaved_games == NULL || pN >= gCount_saved_games) {
        return NULL;
    }
    return &gSaved_games[gCount_saved_games - pN - 1];
}

// DoLoadGame2

// FUNCTION: CARMA2_HW 0x00491e20
int C2_HOOK_FASTCALL DoLoadGame(int pIndex) {
    if (gSaved_games != NULL && pIndex >= 0 && pIndex < gCount_saved_games) {
        return DoLoadGame2(&gSaved_games[gCount_saved_games - pIndex - 1]);
    }
    return 0;
}

// DoLoadMostRecentGame
