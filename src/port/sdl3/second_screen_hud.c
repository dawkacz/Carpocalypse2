#include "second_screen_hud.h"

#include "host.h"

#include "c2_fn.h"

#include "displays.h"
#include "globvars.h"
#include "graphics.h"
#include "interface.h"

static int g_open_menus;

int SecondScreen_MenuIsOpen(void) {
    return g_open_menus != 0;
}

/* interface.c, 0x0046d8e0: the menus, from the first to the one that the player leaves. */
int C2_HOOK_FASTCALL FrontEndProcessMenus(tFrontendMenuType pFrontendType) {
    int result;

    g_open_menus++;
    result = FrontEndProcessMenus__original(pFrontendType);
    g_open_menus--;
    return result;
}

/* graphics.c, 0x004e4e40: one picture of the race. When the device shows the map and the numbers of the race on another
 * screen, the game's own screen does without them: the small map, the bars, and the counts beside the clock go, as with the
 * game's shorter display (ToggleHeadupLevel). The player's choice is as it was afterwards. */
void C2_HOOK_FASTCALL RenderAFrame(int pDepth_mask_on) {
    int detail_level = gHeadup_detail_level;
    int mini_map_visible = gMini_map_visible;

    if (Host_ShowsRacePanel()) {
        /* 0 to 2 is nothing, short and all; 3 to 5 is the same with the state of an opponent. */
        if (detail_level % 3 == 2) {
            gHeadup_detail_level = detail_level - 1;
        }
        gMini_map_visible = 0;
    }
    RenderAFrame__original(pDepth_mask_on);
    gHeadup_detail_level = detail_level;
    gMini_map_visible = mini_map_visible;
}
