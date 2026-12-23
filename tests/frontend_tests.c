/* Front-end menu tests (interface-*.c): the compiled-in tFrontend_spec tables.
 * Each menu's behaviour (item count, actions, links between menus) lives in
 * these tables; INTRFACE/<name>.TXT only lays the items out, and
 * LoadMenuSettings rejects a file whose item count differs from count_items.
 * Runs without game data, a window, a renderer or an input device. */
#include "frontend_network.h"
#include "interface.h"
#include "interface-main.h"
#include "interface-netsync.h"
#include "interface-network.h"
#include "interface-network_options.h"
#include "interface-networksummary.h"
#include "interface-wrecks.h"

#include "test_harness.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern br_actor* gFrontend_actor; /* interface.c */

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

static const tC2_test g_tests[] = {
    C2_TEST(formerly_disabled_specs_are_defined),
    C2_TEST(network_menu_links),
    C2_TEST(network_options_buttons_go_back),
    C2_TEST(every_reachable_menu_is_defined),
    C2_TEST(key_ends_mouse_mode),
    C2_TEST(text_item_plate_is_transparent),
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("frontend", g_tests, argc, argv, NULL);
}
