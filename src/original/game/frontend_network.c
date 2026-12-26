#include "frontend_network.h"

#include "frontend.h"
#include "frontend_main.h"
#include "frontend_network_options.h"
#include "frontend_options.h"
#include "frontend_quit.h"
#include "globvars.h"
#include "globvrpb.h"
#include "graphics.h"
#include "init.h"
#include "input.h"
#include "intrface.h"
#include "loading.h"
#include "loadsave.h"
#include "main.h"
#include "newgame.h"

#include "structur.h"

#include "network.h"
#include "utility.h"
#include "platform.h"

#include "world.h"

#include "c2_string.h"

#include "carpocalypse2_macros.h"
// GLOBAL: CARMA2_HW 0x00763920
tNet_game_type gFrontend_game_type;

// GLOBAL: CARMA2_HW 0x00763b20
tNet_game_options gFrontend_net_options;

// GLOBAL: CARMA2_HW 0x00688aa8
tU32 gFrontend_net_current_roll;

// GLOBAL: CARMA2_HW 0x00686efc
tU32 gFrontend_net_last_roll;

// GLOBAL: CARMA2_HW 0x0059c820
tNet_mode gFrontend_net_mode = eNet_mode_thinking_about_it;

// GLOBAL: CARMA2_HW 0x00763714
tNet_game_details* gGame_to_join;

// GLOBAL: CARMA2_HW 0x007638e0
int gFrontend_net_car_index;

// GLOBAL: CARMA2_HW 0x00763600
char gFrontend_host_join_buffer[256];

// GLOBAL: CARMA2_HW 0x007638a8
const char* gJoined_game_notification;


// GLOBAL: CARMA2_HW 0x0068703c
int gINT_0068703c;

void C2_HOOK_FASTCALL SaveSinglePlayerState(void) {

    if (!gValid_stashed_save_game) {
        MakeSavedGame(&gStashed_save_game);
    }
    gValid_stashed_save_game = 1;
}


void C2_HOOK_FASTCALL NetworkJoinSetup(void) {
    gINT_0068703c = 0;
    SetAlwaysTyping();
    InitGamesToJoin();
    NetStartProducingJoinList(AddToJoinList);
}

#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL DoLoadGame2(tSave_game* pSave_game);
extern void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern void C2_HOOK_FASTCALL InitGame(int pStart_race);
extern void C2_HOOK_FASTCALL LoadMenuSettings(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL LoadRaces(tRace_list_spec* pRace_list, int* pCount, int pRace_type_index);
extern void C2_HOOK_FASTCALL MakeSavedGame(tSave_game* pSave_game);
extern void C2_HOOK_FASTCALL MungeButtonModels(tFrontend_spec* pFrontend, int pButton_index);
extern void C2_HOOK_FASTCALL NetDisposeGameDetails(tNet_game_details* pDetails);
extern void C2_HOOK_FASTCALL NetEndJoinList(void);
extern void C2_HOOK_FASTCALL NetStartProducingJoinList(tAddToJoinListProc *pAdd_proc);
extern tU32 C2_HOOK_FASTCALL PDGetTotalTime(void);
extern int C2_HOOK_FASTCALL PickNetRace(int pCurrent_race, tNet_sequence_type pNet_race_sequence);
extern void C2_HOOK_FASTCALL SetAlwaysTyping(void);
extern void C2_HOOK_FASTCALL SetOptions(tNet_game_type pGame_type, tNet_game_options* pGame_options);
extern void C2_HOOK_FASTCALL ShutdownNetIfRequired(void);
extern tU32 gFrontend_last_scroll;
extern tU32 gFrontend_time_last_input;
extern tJoinable_game gGames_to_join[6];
extern int gINT_00688748;
extern int gLast_graph_sel;
extern tNet_mode gNet_mode;
extern int gNumber_of_races;
extern tProgram_state gProgram_state;
extern int gRace_index;
extern tRace_list_spec gRace_list[100];
extern tSave_game gStashed_save_game;
extern int gValid_stashed_save_game;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL ChooseNetCar(tNet_game_details* pNet_game, tNet_game_options* pOptions, int* pCar_index, int pIm_the_host_so_fuck_off);
extern void C2_HOOK_FASTCALL ClearAlwaysTyping(void);
extern int C2_HOOK_FASTCALL DRStricmp(const char* p1, const char* p2);
extern void C2_HOOK_FASTCALL DisposeStorageSpace(tBrender_storage* pStorage);
extern void C2_HOOK_FASTCALL EdgeTriggerModeOff(void);
extern void C2_HOOK_FASTCALL EdgeTriggerModeOn(void);
extern int C2_HOOK_FASTCALL EitherMouseButtonDown(void);
extern int C2_HOOK_FASTCALL FRONTEND_CreateMenu(tFrontend_spec* pFrontend_spec);
extern int C2_HOOK_FASTCALL FRONTEND_DestroyMenu(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL FindPrevActiveItem(tFrontend_spec* pFrontend, int pStart_index);
extern int C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec *pFrontend, int pX, int pY);
extern void C2_HOOK_FASTCALL GetMousePosition(int *pX, int *pY);
extern const char* C2_HOOK_FASTCALL IString_Get(int pIndex);
extern void C2_HOOK_FASTCALL InitialiseStorageSpace(int pUnknown, tBrender_storage* pStorage_space, int pMax_pixelmaps, int pMax_shade_tables, int pMax_materials, int pMax_models, int pMax_sounds);
extern void C2_HOOK_FASTCALL KillSplashScreen(void);
extern void C2_HOOK_FASTCALL Morph_Initialise(tFrontend_spec* pCurrent, tFrontend_spec* pNext);
extern void C2_HOOK_FASTCALL MungeMetaCharactersChar(char* pText, char pMeta, char pChar);
extern void C2_HOOK_FASTCALL MungeMetaCharactersNum(char* pText, char pMeta, int pNum);
extern tNet_game_details* C2_HOOK_FASTCALL NetHostGame(tNet_game_type pNet_type, tNet_game_options* pOptions, int pRace_index, const char* pHost_name, int pCar_index);
extern int C2_HOOK_FASTCALL NetJoinGame(tNet_game_details *pGame_details,char *pPlayer_name,int pCar_index);
extern void C2_HOOK_FASTCALL NetLeaveGame(tNet_game_details* pNet_game);
extern void C2_HOOK_FASTCALL NetSendHeadupToAllPlayers(char* pMessage);
extern int C2_HOOK_FASTCALL PDAnyKeyDown(void);
extern int C2_HOOK_FASTCALL PDKeyDown(int pKey_index);
extern void C2_HOOK_FASTCALL PollKeys(void);
extern void C2_HOOK_FASTCALL PossibleService(void);
extern int C2_HOOK_FASTCALL ProcessInputString(void);
extern void C2_HOOK_FASTCALL ReenableNetService(void);
extern int C2_HOOK_FASTCALL SaveOptions(void);
extern void C2_HOOK_FASTCALL ServiceGame(void);
extern void C2_HOOK_FASTCALL SolidPolyFontText(const char* pText, int pX, int pY, int pFont, tJustification pJust, int pRender);
extern void C2_HOOK_FASTCALL ToggleSelection(tFrontend_spec* pFrontend);
extern int C2_HOOK_FASTCALL ToggleTyping(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL UpdateScrollPositions(tFrontend_spec* pFrontend);
extern char gCamera_incident_direction[];
extern tRace_info gCurrent_race;
extern tFrontend_spec gFrontend_QUIT;
extern int gFrontend_leave_current_menu;
extern int gFrontend_selected_item_index;
extern int gMouse_in_use;
extern tBrender_storage gNet_cars_storage_space;
extern int gNet_join_host_result;
extern int gNet_storage_space_initialized;
extern int gTyping;
extern int gTyping_slot;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL InitNetStorageSpace(void);
extern int C2_HOOK_FASTCALL PickARandomCar(void);
extern void C2_HOOK_FASTCALL SetNetAvailability(tNet_game_options* pOptions);
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tCar_detail_info gCar_details[60];
extern tNet_game_options* gChosen_net_game_options;
extern int gNet_last_game_type;
extern tNet_game_options gNet_settings[9];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_006556fc[];
extern char gString_00655700[];
extern char gString_00655714[];
extern char gString_00655724[];
extern char gString_00655730[];
extern char gString_0065573c[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_006556fc[];
extern char gMatchString_00655700[];
extern char gMatchString_00655714[];
extern char gMatchString_00655724[];
extern char gMatchString_00655730[];
extern char gMatchString_0065573c[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00467ef0_NetworkJoinMenuInfunc.c"
#else
// FUNCTION: CARMA2_C 0x00467ef0
int C2_HOOK_FASTCALL NetworkJoinMenuInfunc(tFrontend_spec* pFrontend) {
    int i;

    if (!pFrontend->loaded) {
        LoadMenuSettings(pFrontend);
    }
    SaveSinglePlayerState();
    pFrontend->items[30].text[0] = '\0';
    ReadNetGameChoices(&gFrontend_game_type, &gFrontend_net_options, &gRace_index);
    LoadRaces(gRace_list, &gNumber_of_races, gFrontend_game_type);
    strcpy(pFrontend->items[26].text, gProgram_state.player_name);
    FuckWithWidths(pFrontend);
    ResetInterfaceTimeout();

    for (i = 0; i < pFrontend->count_items; i++) {
        switch (i) {
        case 19:
        case 24:
            pFrontend->items[i].visible = 0;
            pFrontend->items[i].enabled = kFrontendItemEnabled_default;
            break;
        default:
            pFrontend->items[i].visible = 1;
            break;
        }
    }
    UpdateNetTrackScroller(pFrontend);
    UpdateNetGameTypeScroller(pFrontend);
    NetworkJoinSetup();
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00468260_NetworkJoinMenuOutfunc.c"
#else
// FUNCTION: CARMA2_C 0x00468260
int C2_HOOK_FASTCALL NetworkJoinMenuOutfunc(tFrontend_spec* pFrontend) {
    int i;
    (void)pFrontend;

    NetEndJoinList();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gGames_to_join); i++) {
        if (i != gLast_graph_sel && gGames_to_join[i].game != NULL) {
            NetDisposeGameDetails(gGames_to_join[i].game);
            gGames_to_join[i].game = NULL;
        }
    }
    return 0;
}
#endif

void C2_HOOK_FASTCALL NetworkJoinUpdateScroller(tFrontend_spec* pFrontend) {
    int have_game;
    int i;

    have_game = 0;
    PossibleService();
    for (i = 0; i < CARPOCALYPSE2_ASIZE(gGames_to_join); i++) {
        if (gGames_to_join[i].game != NULL) {
            have_game = 1;
        }
    }
    if (have_game) {
        int game_i;
        for (i = pFrontend->scrollers[2].indexFirstScrollableItem, game_i = 0; i <= pFrontend->scrollers[2].indexLastScrollableItem; i++, game_i++) {
            if (gGames_to_join[game_i].time != 0 && gGames_to_join[game_i].game != NULL) {
                /* FIXME: game name type is wrong!!! */
                sprintf(pFrontend->items[i].text, "%s", &gGames_to_join[game_i].game->pd_net_info.addr[0xe]);
                pFrontend->items[i].enabled = kFrontendItemEnabled_enabled;
            } else {
                sprintf(pFrontend->items[i].text, "%s", " ");
                pFrontend->items[i].enabled = kFrontendItemEnabled_disabled;
            }
        }
        pFrontend->items[29].enabled = kFrontendItemEnabled_enabled;
    } else {
        sprintf(pFrontend->items[20].text, "%s", IString_Get(253));
        strcpy(pFrontend->items[21].text, " ");
        strcpy(pFrontend->items[22].text, " ");
        strcpy(pFrontend->items[23].text, " ");
        pFrontend->items[20].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[21].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[22].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[23].enabled = kFrontendItemEnabled_disabled;
        pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
    }
    FuckWithWidths(pFrontend);
}

/* Returns 1 if pKey (PDAnyKeyDown's result: an engine key code, or -1 for
 * none) should end mouse mode in a menu handler: any key except code 4.
 * The other front-end handlers write the same test inline. */
int C2_HOOK_FASTCALL FRONTEND_KeyEndsMouseMode(int pKey) {
    return pKey != -1 && pKey != 4;
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00469320_FRONTEND_NetworkJoinMenuHandler.c"
#else
// FUNCTION: CARMA2_C 0x00469320
int C2_HOOK_FASTCALL FRONTEND_NetworkJoinMenuHandler(tFrontend_spec* pFrontend) {
    int original_item_index;

    original_item_index = gFrontend_selected_item_index;
    gTyping_slot = -1;
    EdgeTriggerModeOn();
    KillSplashScreen();
    if (gTyping) {
        int processed = ProcessInputString();
        FuckWithWidths(pFrontend);
        if (processed < 0) {
            NetGameToggleTyping(pFrontend);
        }
    } else {
        int key_down;
        int mouse_down;
        int mouse_item;

        PollKeys();
        EdgeTriggerModeOff();
        key_down = PDAnyKeyDown();
        /* A key press (other than code 4) hands control back to the
         * keyboard. The port had `key_down == -1` here, which switched the
         * mouse off on every frame without a key, so clicks never reached
         * the menu; the original skips on -1 and on 4. */
        if (FRONTEND_KeyEndsMouseMode(key_down)) {
            gMouse_in_use = 0;
            ResetInterfaceTimeout();
        }
        EdgeTriggerModeOn();
        mouse_down = 0;
        mouse_item = original_item_index;
        if (gMouse_in_use) {
            int mouse_x, mouse_y;

            ResetInterfaceTimeout();
            GetMousePosition(&mouse_x, &mouse_y);
            mouse_down = EitherMouseButtonDown();
            mouse_item = GetItemAtMousePos(gCurrent_frontend_spec, mouse_x, mouse_y);
            gFrontend_selected_item_index = mouse_item;
            if (gFrontend_selected_item_index == -1) {
                gFrontend_selected_item_index = 21;
            }
        }
        if (PDKeyDown(72) || PDKeyDown(89)) {
             gFrontend_selected_item_index = FindPrevActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
             if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {

                 ToggleSelection(pFrontend);
                 if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                     pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                 }
             }
        }
        if (PDKeyDown(73) || PDKeyDown(83)) {
            if (gFrontend_selected_item_index < pFrontend->count_items - 1) {
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, gFrontend_selected_item_index);
            } else {
                gFrontend_selected_item_index = FindNextActiveItem(gCurrent_frontend_spec, -1);
            }
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {

                ToggleSelection(pFrontend);
                if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                    pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
                }
            }
        }
        if (PDKeyDown(63)) {
            int i;

            ShutdownNetIfRequired();
            MaybeRestoreSavedGame();
            gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
            FRONTEND_DestroyMenu(pFrontend);
            gCurrent_frontend_spec = pFrontend->previous;
            FRONTEND_CreateMenu(gCurrent_frontend_spec);
            Morph_Initialise(pFrontend, gCurrent_frontend_spec);
            gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
            for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {

                gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
            }
            UpdateScrollPositions(gCurrent_frontend_spec);
            return 0;
        }
        if (PDKeyDown(51) || PDKeyDown(52) || (mouse_down == 1 && mouse_item != -1)) {
            int result;

            ToggleSelection(pFrontend);
            if (!gMouse_in_use
                    && gFrontend_selected_item_index >= gCurrent_frontend_spec->scrollers[0].indexFirstScrollableItem
                    && gFrontend_selected_item_index <= gCurrent_frontend_spec->scrollers[0].indexLastScrollableItem) {

                gFrontend_selected_item_index = 21;
            }
            switch (pFrontend->items[gFrontend_selected_item_index].field_0xc) {
            case 2:
                return 2;
            case 1:
                gFrontend_leave_current_menu = 1;
                break;
            }
            if (pFrontend->items[gFrontend_selected_item_index].action != NULL) {
                result = pFrontend->items[gFrontend_selected_item_index].action(pFrontend);
            } else {
                result = pFrontend->items[original_item_index].field_0xc;
            }
            if (pFrontend->items[(gFrontend_selected_item_index)].menuInfo != NULL) {
                int i;

                /* Coming back to this menu starts here again */
                gCurrent_frontend_spec->default_item = gFrontend_selected_item_index;
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {

                    gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop = gCurrent_frontend_spec->scrollers[i].indexTopItem;
                }
                FRONTEND_DestroyMenu(pFrontend);
                gCurrent_frontend_spec = pFrontend->items[gFrontend_selected_item_index].menuInfo;
                FRONTEND_CreateMenu(gCurrent_frontend_spec);
                if (gCurrent_frontend_spec != pFrontend->previous) {
                    gCurrent_frontend_spec->previous = pFrontend;
                }
                Morph_Initialise(pFrontend, gCurrent_frontend_spec);
                if (gCurrent_frontend_spec == &gFrontend_QUIT) {
                    gFrontend_selected_item_index = 0;
                } else {
                    gFrontend_selected_item_index = gCurrent_frontend_spec->default_item;
                }
                for (i = 0; i < gCurrent_frontend_spec->count_scrollers; i++) {

                    gCurrent_frontend_spec->scrollers[i].indexTopItem = gCurrent_frontend_spec->scrollers[i].indexOfItemAtTop;
                }
                UpdateScrollPositions(gCurrent_frontend_spec);
            }
            return result;
        }
    }
    ServiceGame();
    NetworkJoinUpdateScroller(pFrontend);
    if (gFrontend_leave_current_menu) {
        return 1;
    } else {
        return 0;
    }
}
#endif

void C2_HOOK_FASTCALL UpdateNetTrackScroller(tFrontend_spec* pFrontend) {
    int i;
    tFrontend_scroller_spec* scroller = &pFrontend->scrollers[1];

    for (i = scroller->indexFirstScrollableItem; i < scroller->indexFirstScrollableItem + scroller->nbDisplayedAtOnce; i++) {

        strcpy(pFrontend->items[i].text, gRace_list[i - scroller->indexFirstScrollableItem].name);
    }
}

void C2_HOOK_FASTCALL UpdateNetGameTypeScroller(tFrontend_spec* pFrontend) {
    tFrontend_scroller_spec* scroller;
    int i;

    scroller = &pFrontend->scrollers[0];
    for (i = scroller->indexFirstScrollableItem; i < scroller->indexFirstScrollableItem + scroller->nbDisplayedAtOnce; i++) {
        int text_idx;

        /* indexTopItem counts from the first line too: it is the type that this line shows */
        text_idx = scroller->indexTopItem - scroller->indexFirstScrollableItem + i - scroller->indexFirstScrollableItem;
        if (text_idx >= 2) {
            /* Skip "smashy things" network type */
            text_idx += 1;
        }
        strcpy(pFrontend->items[i].text, GetMiscString(eMiscString_network_type_start + text_idx));
    }
    FuckWithWidths(pFrontend);
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00467ce0_NetGameTypeUp.c"
#else
// FUNCTION: CARMA2_C 0x00467ce0
int C2_HOOK_FASTCALL NetGameTypeUp(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        ScrollUp(pFrontend, 0);
    }
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00468790_NetSetRaceType.c"
#else
// FUNCTION: CARMA2_C 0x00468790
int C2_HOOK_FASTCALL NetSetRaceType(tFrontend_spec* pFrontend) {

    gFrontend_game_type = pFrontend->scrollers[0].indexTopItem - pFrontend->scrollers[0].indexFirstScrollableItem;
    switch (gFrontend_selected_item_index) {
    case 4:
        gFrontend_game_type += 1;
        break;
    case 5:
        gFrontend_game_type += 2;
        break;
    case 6:
        gFrontend_game_type += 3;
        break;
    }

    if (gFrontend_game_type >= 2) {
        gFrontend_game_type += 1;
    }
    pFrontend->items[17].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
    gNet_last_game_type = gFrontend_game_type;
    SaveOptions();
    ReadNetGameChoices(&gFrontend_game_type, &gFrontend_net_options, &gRace_index);
    LoadRaces(gRace_list, &gNumber_of_races, gFrontend_game_type);
    sprintf(pFrontend->items[30].text, "%s", GetMiscString(eMiscString_network_type_description_start + gFrontend_game_type));
    MungeMetaCharactersChar(pFrontend->items[30].text, 'R', '\r');
    pFrontend->scrollers[1].indexTopItem = pFrontend->scrollers[1].indexFirstScrollableItem;
    pFrontend->scrollers[1].count = gNumber_of_races;
    UpdateNetTrackScroller(pFrontend);
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00467dc0_NetGameTypeDn.c"
#else
// FUNCTION: CARMA2_C 0x00467dc0
int C2_HOOK_FASTCALL NetGameTypeDn(tFrontend_spec* pFrontend) {

    if (PDGetTotalTime() - gFrontend_last_scroll > 400) {
        gFrontend_last_scroll = PDGetTotalTime();
        ScrollDn(pFrontend, 0);
    }
    UpdateNetGameTypeScroller(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00466c00_NetRaceUp.c"
#else
// FUNCTION: CARMA2_C 0x00466c00
int C2_HOOK_FASTCALL NetRaceUp(tFrontend_spec* pFrontend) {

    gFrontend_net_current_roll = PDGetTotalTime();
    if (gFrontend_net_current_roll - gFrontend_net_last_roll < 300) {
        return 0;
    }
    gFrontend_net_last_roll = gFrontend_net_current_roll;
    ScrollUp(pFrontend, 1);
    RefreshNetRacesScroller(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/004691a0_NetHostChooseThisRace.c"
#else
// FUNCTION: CARMA2_C 0x004691a0
int C2_HOOK_FASTCALL NetHostChooseThisRace(tFrontend_spec* pFrontend) {

    pFrontend->items[17].enabled = kFrontendItemEnabled_enabled;
    pFrontend->items[29].enabled = kFrontendItemEnabled_disabled;
    gProgram_state.current_race_index = RaceIndex(pFrontend->items[gFrontend_selected_item_index].text);
    FillInRaceDescription(pFrontend->items[30].text, gProgram_state.current_race_index);
    FuckWithWidths(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00466da0_NetRaceDn.c"
#else
// FUNCTION: CARMA2_C 0x00466da0
int C2_HOOK_FASTCALL NetRaceDn(tFrontend_spec* pFrontend) {

    gFrontend_net_current_roll = PDGetTotalTime();
    if (gFrontend_net_current_roll - gFrontend_net_last_roll < 300) {
        return 0;
    }
    gFrontend_net_last_roll = gFrontend_net_current_roll;
    ScrollDn(pFrontend, 1);
    RefreshNetRacesScroller(pFrontend);
    return 0;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00469280_NetCancel.c"
#else
// FUNCTION: CARMA2_C 0x00469280
int C2_HOOK_FASTCALL NetCancel(tFrontend_spec* pFrontend) {
    int i;

    NetEndJoinList();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gGames_to_join); i++) {
        tNet_game_details* game = gGames_to_join[i].game;

        if (i != gLast_graph_sel && game != NULL) {
            NetDisposeGameDetails(game);
            gGames_to_join[i].game = NULL;
        }
    }
    ShutdownNetIfRequired();
    gNet_mode = eNet_mode_none;
    LoadRaces(gRace_list, &gNumber_of_races, -1);
    InitGame(gDev_initial_race);
    MaybeRestoreSavedGame();
    return 0;
}
#endif

int C2_HOOK_FASTCALL DoMultiplayerStartStuff(tNet_mode pNet_mode) {

    if (pNet_mode == eNet_mode_thinking_about_it) {
        if (gGame_to_join == NULL) {
            return 0;
        }
        SolidPolyFontText("Joining a game", 200, 100, kPolyfont_hand_green_15pt_lit, eJust_left, 1);
        gFrontend_net_car_index = -1;

        do {
            gNet_join_host_result = 0;

            if (ChooseNetCar(gCurrent_net_game, &gFrontend_net_options, &gFrontend_net_car_index, 0)) {
                InitNetStorageSpace();
                gNet_join_host_result = NetJoinGame(gGame_to_join, gProgram_state.player_name, gFrontend_net_car_index);
                if (gNet_join_host_result) {
                    DisposeNetStorageSpace();
                } else {
                    LoadRaces(gRace_list, &gNumber_of_races, gCurrent_net_game->type);
                    SetUpOtherNetThings(gGame_to_join);
                    ReenableNetService();
                    strcpy(gFrontend_host_join_buffer, gProgram_state.player_name);
                    strcat(gFrontend_host_join_buffer, " ");
                    gJoined_game_notification = GetMiscString(eMiscString_has_joined_the_game);
                    strcat(gFrontend_host_join_buffer, gJoined_game_notification);
                    NetSendHeadupToAllPlayers(gFrontend_host_join_buffer);
                    gNet_join_host_result = 1;
                }
            }
        } while (gNet_join_host_result == -4);
        if (gNet_join_host_result > 0) {
            return 1;
        }
        NetDisposeGameDetails(gGame_to_join);
    } else {
        gFrontend_net_car_index = -1;
        gRace_index = gProgram_state.current_race_index;
        if (ChooseNetCar(gCurrent_net_game, &gFrontend_net_options, &gFrontend_net_car_index, 1)) {
            InitNetStorageSpace();
            if (NetHostGame(gFrontend_game_type, &gFrontend_net_options, gRace_index,
                             gProgram_state.player_name, gFrontend_net_car_index)) {

                SetUpOtherNetThings(gCurrent_net_game);
                ReenableNetService();
                return 1;
            }
            DisposeNetStorageSpace();
            ReenableNetService();
            NetLeaveGame(gCurrent_net_game);
        }
    }
    return 0;
}

int C2_HOOK_FASTCALL NetworkJoinGoAhead(tFrontend_spec* pFrontend) {
    int i;

    ClearAlwaysTyping();
    if (gLast_graph_sel < 0) {
        return 0;
    }
    NetEndJoinList();
    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gGames_to_join); i++) {
        tNet_game_details* game = gGames_to_join[i].game;

        if (i != gLast_graph_sel && game != NULL) {
            NetDisposeGameDetails(game);
            gGames_to_join[i].game = NULL;
        }
    }
    SaveOptions();
    gGame_to_join = gGames_to_join[gLast_graph_sel].game;
    if (DoMultiplayerStartStuff(gFrontend_net_mode) != 0) {
        return 1;
    }
    InitGamesToJoin();
    gLast_graph_sel = -1;
    NetStartProducingJoinList(AddToJoinList);
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00468460_StartNetworkGame.c"
#else
// FUNCTION: CARMA2_C 0x00468460
int C2_HOOK_FASTCALL StartNetworkGame(tFrontend_spec* pFrontend) {
    int i;
    int selection;

    (void)pFrontend;
    ClearAlwaysTyping();
    if (gLast_graph_sel < 0) {
        return 0;
    }
    NetEndJoinList();
    selection = gLast_graph_sel;
    {
        tJoinable_game* game;

        for (i = 0, game = gGames_to_join; game < &gGames_to_join[CARPOCALYPSE2_ASIZE(gGames_to_join)]; i++, game++) {
            if (i != selection && game->game != NULL) {
                NetDisposeGameDetails(game->game);
                game->game = NULL;
            }
        }
    }
    SaveOptions();
    gGame_to_join = gGames_to_join[gLast_graph_sel].game;
    if (gFrontend_net_mode == eNet_mode_thinking_about_it) {
        if (gGame_to_join != NULL) {
            SolidPolyFontText("Joining a game", 200, 100, kPolyfont_hand_green_15pt_lit, eJust_left, 1);
            gFrontend_net_car_index = -1;
            do {
                int i;

                gNet_join_host_result = 0;
                for (i = 0; i < kMax_netplayers; i++) {
                    gCurrent_race.opponent_list[i].car_spec = NULL;
                }
                gNet_storage_space_initialized = 1;
                InitialiseStorageSpace(0, &gNet_cars_storage_space, 2000, 50, 2000, 2000, 50);
                gNet_join_host_result = NetJoinGame(gGame_to_join, gProgram_state.player_name,
                                                    gFrontend_net_car_index);
                if (gNet_join_host_result == 0) {
                    tNet_game_details* game_to_join;

                    LoadRaces(gRace_list, &gNumber_of_races, gCurrent_net_game->type);
                    game_to_join = gGame_to_join;
                    gProgram_state.skill_level = 1;
                    InitGame(game_to_join->start_race);
                    ReenableNetService();
                    gJoined_game_notification = GetMiscString(eMiscString_has_joined_the_game);
                    strcpy(gFrontend_host_join_buffer, gProgram_state.player_name);
                    strcat(gFrontend_host_join_buffer, " ");
                    strcat(gFrontend_host_join_buffer, gJoined_game_notification);
                    NetSendHeadupToAllPlayers(gFrontend_host_join_buffer);
                    gNet_join_host_result = 1;
                } else {
                    if (gNet_storage_space_initialized != 0) {
                        DisposeStorageSpace(&gNet_cars_storage_space);
                    }
                    gNet_storage_space_initialized = 0;
                }
            } while (gNet_join_host_result == -4);
            if (gNet_join_host_result > 0) {
                goto success;
            }
            NetDisposeGameDetails(gGame_to_join);
        }
    } else {
        gFrontend_net_car_index = -1;
        gRace_index = gProgram_state.current_race_index;
        gChosen_net_game_options = &gFrontend_net_options;
        SetNetAvailability(&gFrontend_net_options);
        gFrontend_net_car_index = PickARandomCar();
        if (gFrontend_net_car_index >= 0) {
            gCar_details[gFrontend_net_car_index].ownership = eCar_owner_someone;
        }
        InitNetStorageSpace();
        if (NetHostGame(gFrontend_game_type, &gFrontend_net_options, gRace_index,
                        gProgram_state.player_name, gFrontend_net_car_index) != NULL) {
            gProgram_state.skill_level = 1;
            {
                tNet_game_details* current_game;

                current_game = gCurrent_net_game;
                InitGame(current_game->start_race);
            }
            ReenableNetService();
            goto success;
        }
        if (gNet_storage_space_initialized != 0) {
            DisposeStorageSpace(&gNet_cars_storage_space);
        }
        gNet_storage_space_initialized = 0;
        ReenableNetService();
        NetLeaveGame(gCurrent_net_game);
    }
    {
        tJoinable_game* game;

        for (game = gGames_to_join; game < &gGames_to_join[CARPOCALYPSE2_ASIZE(gGames_to_join)]; game++) {
            game->game = NULL;
        }
    }
    gLast_graph_sel = -1;
    NetStartProducingJoinList(AddToJoinList);
    return 0;

success:
    return 1;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00468e80_NetworkStartHost.c"
#else
// FUNCTION: CARMA2_C 0x00468e80
int C2_HOOK_FASTCALL NetworkStartHost(tFrontend_spec* pFrontend) {

    gFrontend_net_mode = eNet_mode_host;
    return NetworkJoinGoAhead(pFrontend);
}
#endif

void C2_HOOK_FASTCALL NetworkUpdateSelectedGameInfo(tFrontend_spec* pFrontend) {
    int netgame_idx;

    netgame_idx = 0;
    if (gFrontend_selected_item_index >= pFrontend->scrollers[2].indexFirstScrollableItem
            && (gFrontend_selected_item_index <= pFrontend->scrollers[2].indexLastScrollableItem)) {
        netgame_idx = gFrontend_selected_item_index - pFrontend->scrollers[2].indexFirstScrollableItem;
    }
    if (gGames_to_join[netgame_idx].game != NULL
            && gGames_to_join[netgame_idx].game->type >= 0
            && gGames_to_join[netgame_idx].game->type < 8) {

        size_t len1;
        size_t len2;
        size_t len3;
        char s[256];

        if (PDGetTotalTime() - gGames_to_join[netgame_idx].time >= 15000) {
            DisposeJoinableGame(netgame_idx);
            return;
        }
        len1 = sprintf(s, "Game: %s @R", gGames_to_join[netgame_idx].game->pd_net_info.addr + 14);
        len2 = sprintf(s + len1, "Type: %s @R", GetMiscString(eMiscString_network_type_start + gGames_to_join[netgame_idx].game->type));
        len3 = sprintf(s + len1 + len2, "Players: %d @R", gGames_to_join[netgame_idx].game->num_players);
        sprintf(s + len1 + len2 + len3, "Status: %s, %s ",
                GetMiscString(eMiscString_netgame_stage_start + gGames_to_join[netgame_idx].game->status.stage),
                GetMiscString(gGames_to_join[netgame_idx].game->options.open_game ? eMiscString_open : eMiscString_closed));
        sprintf(pFrontend->items[30].text, "%s", s);
        MungeMetaCharactersChar(pFrontend->items[30].text, 'R', '\r');
    }
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/004682c0_NetJoinChooseThisGame.c"
#else
// FUNCTION: CARMA2_C 0x004682c0
int C2_HOOK_FASTCALL NetJoinChooseThisGame(tFrontend_spec* pFrontend) {
    tJoinable_game* jgame;

    gLast_graph_sel = gFrontend_selected_item_index - pFrontend->scrollers[2].indexFirstScrollableItem;
    jgame = &gGames_to_join[gLast_graph_sel];
    if (gLast_graph_sel < 0 || jgame->game == NULL || (!jgame->game->options.open_game && !jgame->game->no_races_yet) || jgame->game->num_players >= kMax_netplayers) {
        gLast_graph_sel = -1;
    }
    pFrontend->items[17].enabled = kFrontendItemEnabled_disabled;
    NetworkUpdateSelectedGameInfo(pFrontend);
    return 0;
}
#endif

// FUNCTION: CARMA2_HW 0x004670c0
int C2_HOOK_FASTCALL NetGameToggleTyping(tFrontend_spec* pFrontend) {
    ToggleTyping(pFrontend);
    if (!gTyping && strlen(pFrontend->items[gFrontend_selected_item_index].text) != 0) {

        strcpy(gProgram_state.player_name, pFrontend->items[gFrontend_selected_item_index].text);
        SaveOptions();
    }
    return 0;
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_network/00468a50_NetworkStartJoin.c"
#else
// FUNCTION: CARMA2_C 0x00468a50
int C2_HOOK_FASTCALL NetworkStartJoin(tFrontend_spec* pFrontend) {

    gFrontend_net_mode = eNet_mode_thinking_about_it;
    return NetworkJoinGoAhead(pFrontend);
}
#endif

// FUNCTION: CARMA2_HW 0x004682a0
int C2_HOOK_FASTCALL NetToggleMode(tFrontend_spec* pFrontend) {
    (void)pFrontend;
    if (gFrontend_net_mode == eNet_mode_thinking_about_it) {
        gFrontend_net_mode = eNet_mode_host;
    } else {
        gFrontend_net_mode = eNet_mode_thinking_about_it;
    }
    WaitFor(6000);
    return 0;
}
