/* Front-end menu tests (interface-*.c): the compiled-in tFrontend_spec tables.
 * Each menu's behaviour (item count, actions, links between menus) lives in
 * these tables; INTRFACE/<name>.TXT only lays the items out, and
 * LoadMenuSettings rejects a file whose item count differs from count_items.
 * Runs without game data, a window, a renderer or an input device. */
#include "frontend.h"
#include "frontend_network.h"
#include "frontend_newgame.h"
#include "interface.h"
#include "interface-main.h"
#include "interface-netsync.h"
#include "interface-network.h"
#include "interface-network_options.h"
#include "interface-networksummary.h"
#include "interface-wrecks.h"
#include "globvars.h"
#include "sound.h"

#include "test_harness.h"

#include <s3/s3.h>

#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern br_actor* gFrontend_actor; /* interface.c */
extern int gS3_enabled;            /* s3/src/audio.c */
extern tS3_error_codes gS3_last_error;
extern tS3_state gS3_state;

/* Upper bound on distinct menus; the game has about 15. */
#define MAX_MENUS 64
/* Item link value that Generic_MenuHandler and its siblings treat as "go
 * back to pFrontend->previous". */
#define MENU_BACK ((tFrontend_spec*)(uintptr_t)1)

/* Invariant: the five menus that the port used to compile out (`#if 0`, so
 * zero-filled) are defined with their names, item counts and callbacks.
 * The main menu's Multiplayer button opens gFrontend_NETWORK, so an empty
 * spec there sent the front end to a nameless menu with no items. */
static void test_formerly_disabled_specs_are_defined(void) {
    static const struct {
        tFrontend_spec* spec;
        const char* name;
        int count;
        int has_destroy;
    } menus[] = {
        { &gFrontend_NETWORK, "Network", 31, 1 },
        { &gFrontend_NETSYNC, "NetSync", 28, 0 },
        { &gFrontend_NETWORK_OPTIONS, "NetworkOptions", 33, 1 },
        { &gFrontend_NETWORK_SUMMARY, "NetworkSummary", 80, 1 },
        { &gFrontend_WRECKS, "Wrecks", 12, 1 },
    };
    size_t i;

    for (i = 0; i < sizeof(menus) / sizeof(menus[0]); i++) {
        tFrontend_spec* spec = menus[i].spec;

        ExpectStr("name", spec->name, menus[i].name);
        ExpectInt("count_items", spec->count_items, menus[i].count);
        ExpectTrue("create callback", spec->create != NULL);
        ExpectTrue("tick callback", spec->tick != NULL);
        ExpectInt("destroy callback", spec->destroy != NULL, menus[i].has_destroy);
        ExpectPtr("previous menu", spec->previous, &gFrontend_MAIN);
    }
    ExpectInt("NetworkSummary timeout (ms)", gFrontend_NETWORK_SUMMARY.timeout, 30000);
}

/* Invariant: the links inside the network menu point where its actions
 * expect: Multiplayer on the main menu opens it, item 15 opens the network
 * options, item 16 (NetCancel) returns to the main menu. */
static void test_network_menu_links(void) {
    ExpectPtr("Main item 1 (multiplayer)", gFrontend_MAIN.items[1].menuInfo, &gFrontend_NETWORK);
    ExpectPtr("Network item 15", gFrontend_NETWORK.items[15].menuInfo, &gFrontend_NETWORK_OPTIONS);
    ExpectPtr("Network item 16 (cancel)", gFrontend_NETWORK.items[16].menuInfo, &gFrontend_MAIN);
    ExpectInt("Network item 16 string", gFrontend_NETWORK.items[16].stringId, 0x8);
    ExpectInt("Wrecks item 9 string (buy)", gFrontend_WRECKS.items[9].stringId, 0xdd);
}

/* Invariant: the network options menu can be left: OK (31) and Cancel (32)
 * link back to the previous menu (MENU_BACK) as every other OK/back button
 * does. With NULL links, Generic_MenuHandler stayed in the menu forever. */
static void test_network_options_buttons_go_back(void) {
    ExpectInt("item 31 string (ok)", gFrontend_NETWORK_OPTIONS.items[31].stringId, 0x7);
    ExpectPtr("item 31 link", gFrontend_NETWORK_OPTIONS.items[31].menuInfo, MENU_BACK);
    ExpectInt("item 32 string (cancel)", gFrontend_NETWORK_OPTIONS.items[32].stringId, 0x8);
    ExpectPtr("item 32 link", gFrontend_NETWORK_OPTIONS.items[32].menuInfo, MENU_BACK);
}

/* Returns 1 if pSpec was not seen before (and records it), 0 otherwise. */
static int Visit(tFrontend_spec* pSpec, tFrontend_spec** pSeen, int* pCount) {
    int i;

    for (i = 0; i < *pCount; i++) {
        if (pSeen[i] == pSpec) {
            return 0;
        }
    }
    if (*pCount < MAX_MENUS) {
        pSeen[(*pCount)++] = pSpec;
    }
    return 1;
}

/* Invariant: every menu reachable from the main menu, through item links or
 * "previous" links, is a real definition: it has a name (which picks its
 * INTRFACE/<name>.TXT), 0..100 items, a create callback, and an action on
 * every item. A compiled-out spec fails all of these. The back sentinel
 * (MENU_BACK) is followed by no walk. */
static void test_every_reachable_menu_is_defined(void) {
    tFrontend_spec* seen[MAX_MENUS];
    int count = 0;
    int next = 0;
    char what[320];

    Visit(&gFrontend_MAIN, seen, &count);
    while (next < count) {
        tFrontend_spec* spec = seen[next++];
        int i;

        snprintf(what, sizeof(what), "menu #%d (%s) has a name", next - 1, spec->name);
        if (!ExpectTrue(what, spec->name[0] != '\0')) {
            continue;
        }
        snprintf(what, sizeof(what), "%s count_items in 0..100", spec->name);
        ExpectTrue(what, spec->count_items >= 0 && spec->count_items <= 100);
        snprintf(what, sizeof(what), "%s create callback", spec->name);
        ExpectTrue(what, spec->create != NULL);
        for (i = 0; i < spec->count_items && i < 100; i++) {
            snprintf(what, sizeof(what), "%s item %d action", spec->name, i);
            ExpectTrue(what, spec->items[i].action != NULL);
            /* (tFrontend_spec*)1 is the handlers' "back to the previous
             * menu" sentinel, not a menu. */
            if (spec->items[i].menuInfo != NULL && spec->items[i].menuInfo != MENU_BACK) {
                Visit(spec->items[i].menuInfo, seen, &count);
            }
        }
        if (spec->previous != NULL) {
            Visit(spec->previous, seen, &count);
        }
    }
    /* Main, Options, Graphics, Controls, LoadGame, Quit, ChangeCar, Network,
     * NetworkOptions at least. */
    ExpectTrue("at least 9 menus reachable from Main", count >= 9);
    ExpectTrue("menu graph fits the visit table", count < MAX_MENUS);
}

/* Invariant: in a menu, pressing any key except code 4 ends mouse mode, and
 * no key (-1) leaves it on. The network menu had the test inverted, so the
 * mouse was switched off on every idle frame and its buttons could not be
 * clicked. */
static void test_key_ends_mouse_mode(void) {
    ExpectInt("no key (-1)", FRONTEND_KeyEndsMouseMode(-1), 0);
    ExpectInt("key code 4", FRONTEND_KeyEndsMouseMode(4), 0);
    ExpectInt("key code 0", FRONTEND_KeyEndsMouseMode(0), 1);
    ExpectInt("RETURN (63)", FRONTEND_KeyEndsMouseMode(63), 1);
    ExpectInt("DOWN (85)", FRONTEND_KeyEndsMouseMode(85), 1);
}

/* Invariant: the plate behind a menu item without an image is fully transparent, as in the original. The
 * port filled it with opaque black, which showed as a dark box behind every menu text. */
static void test_text_item_plate_is_transparent(void) {
    tFrontend_brender_item item;
    const br_uint_16* texels;
    int i;
    int visible = 0;

    memset(&item, 0, sizeof(item));
    gFrontend_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    FRONTEND_CreateMenuButton(&item, 10, 20, 30, 40, 0, NULL, "Quit");
    ExpectInt("plate type", item.material->colour_map->type, BR_PMT_RGBA_4444);
    texels = item.material->colour_map->pixels;
    for (i = 0; i < 8 * 8; i++) {
        visible += (texels[i] >> 12) != 0;
    }
    ExpectInt("texels with any alpha", visible, 0);
}

/* Invariant: going down a menu skips the items that belong to the slider which is selected, one that is switched off, and
 * the ones that do not show, and starts again at the top; the selection itself does not change
 * (Generic_FindNextActiveItem, 0x00471dd0). */
static void test_going_down_a_menu(void) {
    static tFrontend_spec spec;
    static tFrontend_slider sliders[2];
    int i;

    memset(&spec, 0, sizeof(spec));
    memset(sliders, 0, sizeof(sliders));
    spec.count_items = 10;
    for (i = 0; i < 10; i++) {
        spec.items[i].enabled = 1;
        spec.items[i].visible = 1;
    }
    spec.items[8].visible = 0;
    spec.items[9].enabled = 0;
    /* items 1 to 3 are a slider, 5 to 7 another one, switched off */
    sliders[0].itemid_left_reference = sliders[0].itemid_start = 1;
    sliders[0].next = &sliders[1];
    sliders[1].itemid_left_reference = sliders[1].itemid_start = 5;
    sliders[1].flags = 0x1;
    gCurrent_frontend_scrollbars = sliders;
    gFrontend_selected_item_index = 4;

    ExpectInt("to the slider", Generic_FindNextActiveItem(&spec, 0), 1);
    ExpectInt("past its other items", Generic_FindNextActiveItem(&spec, 1), 4);
    ExpectInt("past the one that is off, the hidden and the disabled item", Generic_FindNextActiveItem(&spec, 4), 0);
    ExpectInt("the selection stays", gFrontend_selected_item_index, 4);
    gCurrent_frontend_scrollbars = NULL;
    gFrontend_selected_item_index = 0;
}

extern int gCursor_tinted_top;
extern int gKey_array[151];
extern int gMouse_in_use;

/* Press or let go of a key of the game's own numbering. The mark is not one that the next look at the keyboard uses, so
 * that this leaves the key as it is. */
static void SetKey(int pKey, int pDown) {
    gKey_array[pKey] = pDown ? -1 : 0;
}

/* Invariant: Esc in a menu goes back to the one before it, on the item that the player left it by, with its lists scrolled
 * to where they were (FRONTEND_GenericMenuHandler, 0x0046c0d0). The port selected the first item. */
static void test_back_to_where_the_player_was(void) {
    static tFrontend_spec first;
    static tFrontend_spec second;
    int i;

    memset(&first, 0, sizeof(first));
    memset(&second, 0, sizeof(second));
    first.count_items = second.count_items = 4;
    for (i = 0; i < 4; i++) {
        first.items[i].enabled = second.items[i].enabled = 1;
        first.items[i].visible = second.items[i].visible = 1;
    }
    first.items[2].menuInfo = &second;
    first.count_scrollers = 1;
    first.scrollers[0].indexFirstScrollableItem = first.scrollers[0].indexLastScrollableItem = -1;
    second.scrollers[0].indexFirstScrollableItem = second.scrollers[0].indexLastScrollableItem = -1;
    first.scrollers[0].indexTopItem = 7;
    second.default_item = 1;
    gFrontend_actor = BrActorAllocate(BR_ACTOR_NONE, NULL);
    gCursor_tinted_top = 0; /* the pointer has its pictures */
    gCurrent_frontend_spec = &first;
    FRONTEND_CreateMenu(&first);
    gMouse_in_use = 0;
    gFrontend_selected_item_index = 2;

    SetKey(51, 1);
    FRONTEND_GenericMenuHandler(&first);
    SetKey(51, 0);
    ExpectPtr("return opens the second menu", gCurrent_frontend_spec, &second);
    ExpectInt("on its own item", gFrontend_selected_item_index, 1);
    ExpectPtr("which knows where it came from", second.previous, &first);

    first.scrollers[0].indexTopItem = 0;
    gFrontend_selected_item_index = 3;
    SetKey(63, 1);
    ExpectInt("Esc stays in the menus", FRONTEND_GenericMenuHandler(&second), 0);
    SetKey(63, 0);
    ExpectPtr("back in the first menu", gCurrent_frontend_spec, &first);
    ExpectInt("on the item that opened the second", gFrontend_selected_item_index, 2);
    ExpectInt("the list as it was", first.scrollers[0].indexTopItem, 7);
    ExpectInt("the second menu remembers its item", second.default_item, 3);
    FRONTEND_DestroyMenu(&first);
    gFrontend_selected_item_index = 0;
    gCurrent_frontend_spec = NULL;
    gCursor_tinted_top = -1;
}

extern char* gMisc_strings[300];
extern char* gInterface_strings[300];
extern int gCount_interface_strings;
extern int gNumber_of_races;
extern tNet_game_details* gCurrent_net_game;
extern int gNumber_of_net_players;
extern void C2_HOOK_FASTCALL NetworkSummarySetup(tFrontend_spec* pFrontend);

/* Invariant: the list of kinds of network game shows the names of the lines that it is scrolled to, without the kind that was
 * left out of the game (UpdateNetGameTypeScroller). The port showed the wrong ones as soon as it was scrolled. */
static void test_names_of_network_games(void) {
    static tFrontend_spec spec;
    static char* names[8] = { "ZERO", "ONE", "LEFT OUT", "THREE", "FOUR", "FIVE", "SIX", "SEVEN" };
    int i;

    memset(&spec, 0, sizeof(spec));
    for (i = 0; i < 8; i++) {
        gMisc_strings[eMiscString_network_type_start + i] = names[i];
    }
    spec.scrollers[0].indexFirstScrollableItem = 4;
    spec.scrollers[0].nbDisplayedAtOnce = 3;
    spec.scrollers[0].indexTopItem = 4;
    UpdateNetGameTypeScroller(&spec);
    ExpectStr("first line", spec.items[4].text, "ZERO");
    ExpectStr("second line", spec.items[5].text, "ONE");
    ExpectStr("third line", spec.items[6].text, "THREE");
    spec.scrollers[0].indexTopItem = 7;
    UpdateNetGameTypeScroller(&spec);
    ExpectStr("scrolled, first line", spec.items[4].text, "FOUR");
    ExpectStr("scrolled, last line", spec.items[6].text, "SIX");
    for (i = 0; i < 8; i++) {
        gMisc_strings[eMiscString_network_type_start + i] = NULL;
    }
}

/* Invariant: the results of a network game say what was played as the menu before it does: the kind of game, and whether it
 * was open (NetSummary_Infunc, 0x00473f40). The port had the words in the opposite order. */
static void test_results_say_what_was_played(void) {
    static const int used[] = { eMiscString_player, eMiscString_played, eMiscString_won, eMiscString_score, eMiscString_open,
        eMiscString_closed, eMiscString_game_type, eMiscString_network_type_start + 1 };
    static char* texts[] = { "PLAYER", "PLAYED", "WON", "SCORE", "OPEN", "CLOSED", "GAME TYPE", "CAR CRUSHER" };
    static tFrontend_spec spec;
    static tNet_game_details game;
    char* before[8];
    char* key_before = gInterface_strings[182];
    int count_before = gCount_interface_strings;
    int i;

    gInterface_strings[182] = "KEY";
    gCount_interface_strings = 300; /* IString_Get has nothing beyond this */
    memset(&spec, 0, sizeof(spec));
    memset(&game, 0, sizeof(game));
    for (i = 0; i < 8; i++) {
        before[i] = gMisc_strings[used[i]];
        gMisc_strings[used[i]] = texts[i];
    }
    game.type = 1;
    gCurrent_net_game = &game;
    gNumber_of_net_players = 0;
    NetworkSummarySetup(&spec);
    ExpectStr("closed", spec.items[78].text, "GAME TYPE: CAR CRUSHER (CLOSED)");
    game.options.open_game = 1;
    NetworkSummarySetup(&spec);
    ExpectStr("open", spec.items[78].text, "GAME TYPE: CAR CRUSHER (OPEN)");
    gCurrent_net_game = NULL;
    for (i = 0; i < 8; i++) {
        gMisc_strings[used[i]] = before[i];
    }
    gInterface_strings[182] = key_before;
    gCount_interface_strings = count_before;
}

/* Invariant: choosing an entry of the menu for a new game makes the sound of a choice, as in the other menus
 * (FRONTEND_NewGameMenuHandler, 0x0046775a). The port was silent there. */
static void test_a_choice_can_be_heard(void) {
    static tFrontend_spec spec;
    static tS3_descriptor choice; /* the only sound that there is */
    static tS3_outlet outlet;     /* without a channel, so that the sound is asked for but not played */

    memset(&spec, 0, sizeof(spec));
    memset(&choice, 0, sizeof(choice));
    memset(&outlet, 0, sizeof(outlet));
    spec.count_items = 2;
    spec.items[0].enabled = spec.items[1].enabled = 1;
    spec.items[0].visible = spec.items[1].visible = 1;
    spec.items[1].field_0xc = 5;
    choice.sample_id = eSoundId_Done;
    choice.low_memory_alternative = -1;
    gS3_state.descriptors = &choice;
    gS3_last_error = eS3_error_none;
    gS3_enabled = gSound_enabled = 1;
    gEffects_outlet = &outlet;
    gCurrent_frontend_spec = &spec;
    gMouse_in_use = 0;
    gFrontend_selected_item_index = 1;

    SetKey(51, 1);
    ExpectInt("the entry's answer", FRONTEND_NewGameMenuHandler(&spec), 5);
    SetKey(51, 0);
    ExpectInt("asked for the sound of a choice", gS3_last_error, eS3_error_channel_alloc);

    gS3_state.descriptors = NULL;
    gS3_last_error = eS3_error_none;
    gS3_enabled = gSound_enabled = 0;
    gEffects_outlet = NULL;
    gCurrent_frontend_spec = NULL;
    gFrontend_selected_item_index = 0;
}

static const tC2_test g_tests[] = {
    C2_TEST(formerly_disabled_specs_are_defined),
    C2_TEST(network_menu_links),
    C2_TEST(network_options_buttons_go_back),
    C2_TEST(every_reachable_menu_is_defined),
    C2_TEST(key_ends_mouse_mode),
    C2_TEST(text_item_plate_is_transparent),
    C2_TEST(going_down_a_menu),
    C2_TEST(back_to_where_the_player_was),
    C2_TEST(names_of_network_games),
    C2_TEST(results_say_what_was_played),
    C2_TEST(a_choice_can_be_heard),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("frontend", g_tests, argc, argv, NULL);
}
