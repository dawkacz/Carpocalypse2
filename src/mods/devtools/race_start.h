#ifndef CARPOCALYPSE2_RACE_START_H
#define CARPOCALYPSE2_RACE_START_H

/*
 * A way into a race without the menus, for tests and tuning (not in the
 * original game). It is off unless its environment variable is set.
 * race_start.c wraps the game's DoMainScreen and FillInRaceInfo (see
 * src/overrides.h).
 *
 *   C2_RACE=<race file>     e.g. Newsumo.TXT. The game starts with this race
 *       instead of the main menu. The menu comes after it, and a race chosen
 *       there loads this file too.
 */

/* Whether a race starts now where the main menu would open: with C2_RACE, and
 * only the first time. */
int RaceStart_SkipsMenu(void);

#endif
