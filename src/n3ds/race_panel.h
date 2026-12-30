#ifndef C2_N3DS_RACE_PANEL_H
#define C2_N3DS_RACE_PANEL_H

#include "second_screen.h"

#include <stddef.h>

/* Nonzero when the physical buttons should drive the car, even with the panel disabled. */
int RacePanel_IsDriving(void);

/* Nonzero while the lower screen shows the race panel (second_screen.h). Otherwise it shows the middle of the upper one:
 * menus, loading screens, the action replay with its buttons, and the game's own large map. With
 * C2_SECOND_SCREEN=0 in SETTINGS.TXT that is all it shows. */
int RacePanel_IsUp(void);

/* Snapshot the active race without changing it. The last marker is always the player's car. */
void RacePanel_Fill(tSecond_screen_view* view);

/* The next zoom of the map. */
void RacePanel_ChangeZoom(void);

/* Copies a text of the game without the bytes from 0xF0 on, which change its font. */
void RacePanel_CopyText(char* text, size_t size, const char* source);

#endif
