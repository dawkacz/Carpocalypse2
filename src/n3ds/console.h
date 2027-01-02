#ifndef C2_N3DS_CONSOLE_H
#define C2_N3DS_CONSOLE_H

/* What asks libctru directly, for hwrend.c: BRender has types with the same names as libctru, so that no file can include
 * both. Console_Buttons is in controls.h. */

#include <stdint.h>

/* Gives the lower screen one picture of 16-bit pixels, which stays until it is changed. Once, when SDL has opened the
 * screens. */
void Console_OpenLowerScreen(void);

/* Shows a picture on the lower screen (second_screen.h has the order of its pixels). */
void Console_ShowOnLowerScreen(const uint16_t* pixels);

#endif
