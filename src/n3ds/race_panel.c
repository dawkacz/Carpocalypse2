#include "race_panel.h"

#include "carpocalypse2_macros.h"
#include "displays.h"
#include "globvars.h"
#include "globvrpb.h"
#include "network.h"
#include "opponent.h"
#include "pedestrn.h"
#include "powerups.h"
#include "sdl3/second_screen_hud.h"
#include "smashing.h"
#include "utility.h"

#include <brender/brender.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COLOUR_PLAYER SECOND_SCREEN_RGB(60, 230, 90)
#define COLOUR_OPPONENT SECOND_SCREEN_RGB(240, 60, 50)
#define COLOUR_NET_PLAYER SECOND_SCREEN_RGB(80, 150, 255)
#define COLOUR_WASTED SECOND_SCREEN_RGB(120, 120, 120)
#define COLOUR_PEDESTRIAN SECOND_SCREEN_RGB(250, 210, 60)
#define COLOUR_TARGET SECOND_SCREEN_RGB(240, 100, 220)

static int g_zoom = kSecond_screen_zoom_middle;

/* A paused race still has a car. Menus, the large map and replay need their navigation keys. */
int RacePanel_IsDriving(void) {
    return gProgram_state.racing && !SecondScreen_MenuIsOpen() && !gAction_replay_mode
        && gMap_view != 2 && gProgram_state.current_car.car_master_actor != NULL;
}

/* SETTINGS.TXT controls what is drawn on the lower screen independently of the physical buttons. */
int RacePanel_IsUp(void) {
    static int wanted = -1;

    if (wanted < 0) {
        const char* setting = getenv("C2_SECOND_SCREEN");

        wanted = setting == NULL || setting[0] != '0';
    }
    return wanted && RacePanel_IsDriving();
}

void RacePanel_ChangeZoom(void) {
    g_zoom = (g_zoom + 1) % kSecond_screen_zoom_count;
}

void RacePanel_CopyText(char* text, size_t size, const char* source) {
    size_t n = 0;

    for (; *source != '\0' && n + 1 < size; source++) {
        if ((unsigned char)*source < 0xF0) {
            text[n++] = *source;
        }
    }
    text[n] = '\0';
}

/* A picture of the game, when it has a format that the panel can draw. */
static void SetImage(tSecond_screen_image* image, const br_pixelmap* map) {
    image->pixels = NULL;
    if (map == NULL || map->pixels == NULL || (map->type != BR_PMT_RGB_565 && map->type != BR_PMT_RGBA_4444)) {
        return;
    }
    image->width = map->width;
    image->height = map->height;
    image->row_bytes = map->row_bytes;
    /* What BRender calls RGBA_4444 has its alpha on top in this game. */
    image->format = map->type == BR_PMT_RGB_565 ? kSecond_screen_rgb565 : kSecond_screen_argb4444;
    image->pixels = (const char*)map->pixels + map->base_y * map->row_bytes + map->base_x * 2;
}

/* Project a world position to map pixels. Return NULL when the panel has no space for this marker. */
static tSecond_screen_marker* AddMarker(tSecond_screen_view* view, tSecond_screen_marker_kind kind, const br_vector3* position,
    uint16_t colour) {
    tSecond_screen_marker* m;
    br_vector3 p;
    /* A smash race alone can have 300 targets. RacePanel_Fill centres the map on the player, drawn last. */
    int limit = kind == kSecond_screen_player ? SECOND_SCREEN_MARKERS : SECOND_SCREEN_MARKERS - 1;

    if (view->marker_count >= limit) {
        return NULL;
    }
    BrMatrix34ApplyP(&p, position, &gCurrent_race.map_transformation);
    m = &view->markers[view->marker_count++];
    memset(m, 0, sizeof(*m));
    m->kind = kind;
    m->x = p.v[0];
    m->y = p.v[1];
    m->colour = colour;
    return m;
}

static void AddCar(tSecond_screen_view* view, tSecond_screen_marker_kind kind, const br_actor* actor, uint16_t colour) {
    tSecond_screen_marker* m = AddMarker(view, kind, &actor->t.t.translate.t, colour);
    br_vector3 nose, on_map;

    if (m != NULL) {
        /* A car looks along -z. */
        BrVector3Negate(&nose, (const br_vector3*)actor->t.t.mat.m[2]);
        BrMatrix34ApplyV(&on_map, &nose, &gCurrent_race.map_transformation);
        m->dx = on_map.v[0];
        m->dy = on_map.v[1];
    }
}

static void AddCheckpoints(tSecond_screen_view* view) {
    int count = gCurrent_race.check_point_count;
    int next = gCheckpoint - 1;
    int i;

    if ((gCurrent_race.race_spec->race_type != kRaceType_Carma1 && gCurrent_race.race_spec->race_type != kRaceType_Checkpoints)
            || gNet_mode != eNet_mode_none) {
        return;
    }
    if (count > (int)CARPOCALYPSE2_ASIZE(gCurrent_race.checkpoints)) {
        count = (int)CARPOCALYPSE2_ASIZE(gCurrent_race.checkpoints);
    }
    /* The next one last, on top of the others. */
    for (i = 1; i <= count; i++) {
        int index = (next + i) % count;
        tSecond_screen_marker* m = AddMarker(view,
            index == next ? kSecond_screen_next_checkpoint : kSecond_screen_checkpoint, &gCurrent_race.checkpoints[index].pos, 0);

        if (m != NULL) {
            m->number = index + 1;
        }
    }
}

/* The targets of a race to smash things, as DoMapOverlays (0x00495e10) finds them. */
static void AddTargets(tSecond_screen_view* view) {
    int i;

    if (gCurrent_race.race_spec->race_type < kRaceType_Smash) {
        return;
    }
    for (i = 0; i < gCount_smashable_race_targets; i++) {
        const tSmashable_race_target* target = &gSmashable_race_targets[i];

        if (target->field_0x8 >= 0) {
            if (gPedestrian_array[target->field_0x8].hit_points > 0) {
                AddMarker(view, kSecond_screen_dot, &gPedestrian_array[target->field_0x8].pos, COLOUR_TARGET);
            }
        } else if (target->model != NULL && target->actor->render_style != BR_RSTYLE_NONE && target->actor->model == target->model) {
            AddMarker(view, kSecond_screen_dot, &target->actor->t.t.translate.t, COLOUR_TARGET);
        }
    }
}

/* What the game itself would show on its map, and no more: whether opponents and pedestrians are on it is up to the player's
 * options and powerups. */
static void AddMarkers(tSecond_screen_view* view) {
    br_vector3 position;
    int category, count, i;

    AddCheckpoints(view);
    if (gShow_peds_on_map || gCurrent_race.race_spec->race_type == kRaceType_Peds
            || (gNet_mode != eNet_mode_none && gCurrent_net_game->options.show_powerups_on_map)) {
        count = GetPedCount();
        for (i = 0; i < count; i++) {
            /* Leaves room for the cars. */
            if (view->marker_count < SECOND_SCREEN_MARKERS - 48 && GetPedPosition(i, &position)) {
                AddMarker(view, kSecond_screen_dot, &position, COLOUR_PEDESTRIAN);
            }
        }
    }
    AddTargets(view);
    for (category = gShow_opponents ? eVehicle_opponent : eVehicle_net_player; category >= eVehicle_net_player; category--) {
        count = GetCarCount((tVehicle_type)category);
        for (i = 0; i < count; i++) {
            tCar_spec* car = GetCarSpec((tVehicle_type)category, i);

            if (car != NULL && car->car_master_actor != NULL && car != &gProgram_state.current_car) {
                AddCar(view, kSecond_screen_car, car->car_master_actor, car->knackered ? COLOUR_WASTED
                    : category == eVehicle_opponent ? COLOUR_OPPONENT : COLOUR_NET_PLAYER);
            }
        }
    }
    AddCar(view, kSecond_screen_player, gProgram_state.current_car.car_master_actor, COLOUR_PLAYER);
}

/* The text of one of the messages at the top of the game's own screen, in the language of the game. */
static void CopyHeadup(char* text, size_t size, int headup) {
    text[0] = '\0';
    if (headup >= 0 && headup < (int)CARPOCALYPSE2_ASIZE(gHeadups) && gHeadups[headup].type == eHeadup_coloured_text) {
        RacePanel_CopyText(text, size, gHeadups[headup].data.coloured_text_info.text);
    }
}

/* What is left of a powerup, counted as DrawSinglePowerupIcon (0x004daff0) does. */
static void SetPowerup(tSecond_screen_powerup* shown, const tPowerup* powerup) {
    int left;

    SetImage(&shown->icon, powerup->icon_actor != NULL && powerup->icon_actor->material != NULL
        ? powerup->icon_actor->material->colour_map : powerup->icon);
    RacePanel_CopyText(shown->name, sizeof(shown->name), powerup->message);
    shown->amount[0] = '\0';
    if (powerup->initial_value < 0) {
        snprintf(shown->amount, sizeof(shown->amount), "%d", -powerup->value);
    } else if (powerup->initial_value > 0 || powerup->type == ePowerup_timed) {
        left = powerup->initial_value > 0 ? powerup->value : (int)(powerup->lose_time - GetTotalTime());
        TimerString((tU32)(left > 0 ? left : 0), shown->amount, 0, 0, 1);
    }
}

static void AddPowerups(tSecond_screen_view* view) {
    int i;

    for (i = 0; i < (int)CARPOCALYPSE2_ASIZE(gInventory); i++) {
        view->item_count += gInventory[i] >= 0;
    }
    if (gInventory_selected >= 0 && gInventory[gInventory_selected] >= 0) {
        view->has_item = 1;
        SetPowerup(&view->item, &gPowerup_array[gInventory[gInventory_selected]]);
    }
    for (i = 0; i < gNumber_of_icons && view->active_count < SECOND_SCREEN_ACTIVE_POWERUPS; i++) {
        if (gPickedup_powerups[i].powerup != NULL) {
            SetPowerup(&view->active[view->active_count++], gPickedup_powerups[i].powerup);
        }
    }
}

void RacePanel_Fill(tSecond_screen_view* view) {
    const tCar_spec* car = &gProgram_state.current_car;
    const tSecond_screen_marker* player;
    int i;

    memset(view, 0, sizeof(*view));
    view->zoom = g_zoom;
    SetImage(&view->map, gCurrent_race.map_image);
    AddMarkers(view);
    player = &view->markers[view->marker_count - 1];
    view->player_x = player->x;
    view->player_y = player->y;

    CopyHeadup(view->timer, sizeof(view->timer), gTimer_headup);
    CopyHeadup(view->lines[0], sizeof(view->lines[0]), gLaps_headup);
    CopyHeadup(view->lines[1], sizeof(view->lines[1]), gCar_kill_count_headup);
    CopyHeadup(view->lines[2], sizeof(view->lines[2]), gPed_kill_count_headup);
    CopyHeadup(view->lines[3], sizeof(view->lines[3]), gCredits_won_headup);
    for (i = 0; i < 3; i++) {
        view->levels[i] = car->power_up_levels[i];
        view->slots[i] = car->power_up_slots[i];
    }
    SetImage(&view->damage, gDamage_hud);
    AddPowerups(view);
}
