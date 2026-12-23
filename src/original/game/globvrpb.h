#ifndef CARPOCALYPSE2_GLOBVRPB_H
#define CARPOCALYPSE2_GLOBVRPB_H

#include "c2_hooks.h"

#include <brender/br_types.h>
#include "carpocalypse2_types.h"

extern tNet_mode gNet_mode;
extern int gNumber_of_net_players;
extern tNet_game_player_info gNet_players[12];
/* The original reads a "race board" through a view that starts at gNet_players[0].last_score_index
 * (asm: gNet_players+0x94 meter, +0xc8 car, stride 0xd4). It is the same storage as gNet_players[i]
 * (meter == last_score_index, car == car, position == initial_position), so the port indexes gNet_players
 * directly: an overlay struct cannot work on 64-bit, where car is 52 bytes past last_score_index but an
 * 8-aligned pointer member after a 52-byte prefix lands at 56. */
extern int gThis_net_player_index;
extern int gSynch_race_start;
extern int gPending_race;
extern tCar_detail_info gCar_details[60];
extern int gINT_0074b780;
extern int gReceived_car_details;
extern int gStart_race_sent;
extern int gRendering_mirror;

#endif // CARPOCALYPSE2_GLOBVRPB_H
