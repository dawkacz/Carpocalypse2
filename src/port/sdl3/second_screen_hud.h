#ifndef SDL3_SECOND_SCREEN_HUD_H
#define SDL3_SECOND_SCREEN_HUD_H

/* Nonzero while one of the game's menus is open. A race that is paused for the options is still a race
 * (gProgram_state.racing). */
int SecondScreen_MenuIsOpen(void);

#endif
