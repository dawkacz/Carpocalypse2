#include "frontend_networksummary.h"

#include "font.h"
#include "frontend.h"
#include "frontend_main.h"
#include "frontend_quit.h"
#include "globvars.h"
#include "globvrpb.h"
#include "globvrbm.h"
#include "graphics.h"
#include "network.h"
#include "polyfont.h"
#include "utility.h"

#include "c2_stdlib.h"
#include "c2_string.h"
// GLOBAL: CARMA2_HW 0x00686ec0
int gPlayer_lookup_netsummary[14];

// GLOBAL: CARMA2_HW 0x006864fc
int gFrontend_netsummary_first_iteration;


#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tNet_game_player_info gNet_players[12];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL EdgeTriggerModeOff(void);
extern void C2_HOOK_FASTCALL EdgeTriggerModeOn(void);
extern void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend);
extern const char* C2_HOOK_FASTCALL GetMiscString(int pIndex);
extern const char* C2_HOOK_FASTCALL IString_Get(int pIndex);
extern void C2_HOOK_FASTCALL LoadMenuSettings(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL WaitForNoKeys(void);
extern void __cdecl _ftol();
extern tConnected_items* gConnected_items;
extern tFrontend_slider* gCurrent_frontend_scrollbars;
extern tNet_game_details* gCurrent_net_game;
extern char gDouble_0058a068[];
extern tFrontend_spec gFrontend_QUIT;
extern int gFrontend_scrollbars_updated;
extern int gMouse_in_use;
extern int gNumber_of_net_players;
extern tStruct_00686508* gPTR_00686508;
extern char gPed_flags_0058f2e4[];
extern int gScores_for_places[6];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_00655b44[];
extern char gData_00655b48[];
extern char gString_00655b1c[];
extern char gString_00655b3c[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_00655b44[];
extern char gMatchData_00655b48[];
extern char gMatchString_00655b1c[];
extern char gMatchString_00655b3c[];
#endif
#ifdef C2_USE_ASM
#include "asm/game/frontend_networksummary/004743c0_SortScores.c"
#else
// FUNCTION: CARMA2_C 0x004743c0
static int C2_HOOK_CDECL SortScores(const void* pArg1, const void* pArg2) {

    return gNet_players[*(int*)pArg2].score - gNet_players[*(int*)pArg1].score;
}
#endif

static void C2_HOOK_FASTCALL SortGameScores(void) {

    qsort(gPlayer_lookup_netsummary, gNumber_of_net_players, sizeof(int), SortScores);
}

void C2_HOOK_FASTCALL NetworkSummarySetup(tFrontend_spec* pFrontend) {
    int i;

    strcpy(pFrontend->items[60].text, GetMiscString(eMiscString_player));
    strcpy(pFrontend->items[61].text, GetMiscString(eMiscString_played));
    strcpy(pFrontend->items[62].text, GetMiscString(eMiscString_won));
    strcpy(pFrontend->items[63].text, GetMiscString(eMiscString_score));
    strcpy(pFrontend->items[64].text, IString_Get(182));

    for (i = 0; i < gNumber_of_net_players; i++) {
        gPlayer_lookup_netsummary[i] = i;
    }
    SortGameScores();
    for (i = 0; i < gNumber_of_net_players; i++) {

        pFrontend->items[ 0 + i].visible = 1;
        pFrontend->items[12 + i].visible = 1;
        pFrontend->items[24 + i].visible = 1;
        pFrontend->items[36 + i].visible = 1;
        pFrontend->items[48 + i].visible = 1;
        pFrontend->items[65 + i].visible = 1;
        strcpy(pFrontend->items[0 + i].text, gNet_players[i].player_name);
        if (gNet_players[i].host) {
            strcat(pFrontend->items[0 + i].text, " (");
            strcat(pFrontend->items[0 + i].text, GetMiscString(eMiscString_host));
            strcat(pFrontend->items[0 + i].text, ")");
        }
        sprintf(pFrontend->items[12 + i].text, "%d", gNet_players[i].field_0x7c);
        sprintf(pFrontend->items[24 + i].text, "%d", gNet_players[i].field_0x88);
        sprintf(pFrontend->items[36 + i].text, "%d", gNet_players[i].score);
        sprintf(pFrontend->items[48 + i].text, "%d%%",
                   (int)((float)gNet_players[i].score / (float)(gNet_players[i].field_0x7c) / gScores_for_places[5] * 100.f));
    }
    for (i = gNumber_of_net_players; i < kMax_netplayers; i++) {
        pFrontend->items[ 0 + i].visible = 0;
        pFrontend->items[12 + i].visible = 0;
        pFrontend->items[24 + i].visible = 0;
        pFrontend->items[36 + i].visible = 0;
        pFrontend->items[48 + i].visible = 0;
        pFrontend->items[65 + i].visible = 0;

        pFrontend->items[ 0 + i].text[0] = '\0';
        pFrontend->items[12 + i].text[0] = '\0';
        pFrontend->items[24 + i].text[0] = '\0';
        pFrontend->items[36 + i].text[0] = '\0';
        pFrontend->items[48 + i].text[0] = '\0';
    }

    if (gCurrent_net_game->options.open_game) {
        sprintf(pFrontend->items[78].text, "%s: %s (%s)",
            GetMiscString(eMiscString_open),
            GetMiscString(eMiscString_network_type_start + gCurrent_net_game->type),
            GetMiscString(eMiscString_game_type));
    } else {
        sprintf(pFrontend->items[78].text, "%s: %s (%s)",
            GetMiscString(eMiscString_closed),
            GetMiscString(eMiscString_network_type_start + gCurrent_net_game->type),
            GetMiscString(eMiscString_game_type));
    }
}

#ifdef C2_USE_ASM
#include "asm/game/frontend_networksummary/00473f40_NetSummary_Infunc.c"
#else
// FUNCTION: CARMA2_C 0x00473f40
int C2_HOOK_FASTCALL NetSummary_Infunc(tFrontend_spec* pFrontend) {
    int i;

    Generic_Infunc(pFrontend);
    NetworkSummarySetup(pFrontend);
    for (i = 0; i < pFrontend->count_items; i++) {

        pFrontend->items[i].visible = 1;
    }
    FuckWithWidths(pFrontend);
    gMouse_in_use = 0;
    gFrontend_netsummary_first_iteration = 1;
    return 1;
}
#endif

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x0044bac0
void C2_HOOK_FASTCALL DrawThisCarIconNow(int pCar_index, int pX, int pY) {
    gCar_icons_model_actor->material->colour_map = gTexture_maps[gCar_icons[pCar_index].index];
    BrMaterialUpdate(gCar_icons_model_actor->material, BR_MATU_COLOURMAP);
    gCar_icons_model_actor->model = gCar_icons[pCar_index].model;
    BrMatrix34Translate(&gCar_icons_model_actor->t.t.mat, (float)pX, (float)-pY, 0.f);
    BrActorAdd(g2d_camera, gCar_icons_model_actor);
    BrZbsSceneRender(g2d_camera, g2d_camera, gBack_screen, gDepth_buffer);
    BrActorRemove(gCar_icons_model_actor);
}
#pragma inline_depth()

#pragma inline_depth(0)
// FUNCTION: CARMA2_HW 0x00474400
int C2_HOOK_FASTCALL NetSummary_MenuHandler(tFrontend_spec* pFrontend) {
    int result;
    int i;
    int player_index;

    if (gFrontend_netsummary_first_iteration) {

        gFrontend_selected_item_index = 79;
        gFrontend_netsummary_first_iteration = 0;
    }
    if (gProgram_state.prog_status == eProg_idling) {
        return 1;
    }
    result = Generic_MenuHandler(pFrontend);
    for (i = 0; i < gNumber_of_net_players; i++) {

        player_index = gPlayer_lookup_netsummary[i];
        pFrontend->items[player_index].visible = 1;
        pFrontend->items[12 + player_index].visible = 1;
        pFrontend->items[24 + player_index].visible = 1;
        pFrontend->items[36 + player_index].visible = 1;
        pFrontend->items[48 + player_index].visible = 1;
        pFrontend->items[65 + player_index].visible = 1;
        DrawThisCarIconNow(gNet_players[player_index].car_index, 88, 112 + 24 * i);
    }
    for (i = gNumber_of_net_players; i < kMax_netplayers; i++) {

        pFrontend->items[0 + i].visible = 0;
        pFrontend->items[12 + i].visible = 0;
        pFrontend->items[24 + i].visible = 0;
        pFrontend->items[36 + i].visible = 0;
        pFrontend->items[48 + i].visible = 0;
        pFrontend->items[65 + i].visible = 0;
    }
    return result;
}
#pragma inline_depth()