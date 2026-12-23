#include "interface.h"
#include "interface-main.h"
#include "interface-network.h"
#include "globvars.h"
#include "c2_string.h"
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL FuckWithWidths(tFrontend_spec* pFrontend);
extern void C2_HOOK_FASTCALL MungeButtonModels(tFrontend_spec* pFrontend, int pButton_index);
extern void C2_HOOK_FASTCALL RefreshRacesScroller(tFrontend_spec* pFrontend);
extern tFrontend_spec* gCurrent_frontend_spec;
extern tFrontend_spec gFrontend_MAIN;
extern tFrontend_brender_item gFrontend_brender_items[100];
extern tRace_list_spec gRace_list[100];
#endif
#ifdef C2_USE_ASM
#include "asm/game/interface-scrollers/004677d0_GetItemAtMousePos.c"
#else
// FUNCTION: CARMA2_C 0x004677d0
int C2_HOOK_FASTCALL GetItemAtMousePos(tFrontend_spec *pFrontend, int pX, int pY) {
    int i;

    for (i = 0; i < pFrontend->count_items; i++) {

        if (pX >= gFrontend_brender_items[i].model->vertices[1].p.v[0]
                && pX <= gFrontend_brender_items[i].model->vertices[3].p.v[0]
                && pY >= -gFrontend_brender_items[i].model->vertices[0].p.v[1]
                && pY <= -gFrontend_brender_items[i].model->vertices[1].p.v[1]
                && gCurrent_frontend_spec->items[i].enabled > 0 /* default or disabled */
                && gCurrent_frontend_spec->items[i].visible) {
            return i;
                }
    }
    return -1;
}
#endif

void C2_HOOK_FASTCALL RefreshNetRacesScroller(tFrontend_spec* pFrontend) {
    const tRace_list_spec* race_list_item;
    int i;

    race_list_item = &gRace_list[pFrontend->scrollers[1].indexTopItem - pFrontend->scrollers[1].indexFirstScrollableItem];
    for (i = pFrontend->scrollers[1].indexFirstScrollableItem; i <= pFrontend->scrollers[1].indexLastScrollableItem; race_list_item++, i++) {

        strcpy(pFrontend->items[i].text, race_list_item->name);
    }
    FuckWithWidths(pFrontend);
    MungeButtonModels(pFrontend, 0);
}

#ifdef C2_USE_ASM
#include "asm/game/interface-scrollers/00467a70_UpdateScrollPositions.c"
#else
// FUNCTION: CARMA2_C 0x00467a70
void C2_HOOK_FASTCALL UpdateScrollPositions(tFrontend_spec* pFrontend) {

    if (gCurrent_frontend_spec == &gFrontend_MAIN) {
        RefreshRacesScroller(pFrontend);
    }
    if (gCurrent_frontend_spec == &gFrontend_NETWORK) {
        RefreshNetRacesScroller(pFrontend);
    }
}
#endif