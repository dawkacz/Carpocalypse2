#ifndef C2_N3DS_CONTROLS_H
#define C2_N3DS_CONTROLS_H

#include <stdint.h>

/* The buttons of the console, numbered as in libctru's KEY_*. controls.c does not include libctru, so that its tests run
 * on any computer; console.c checks the numbers. */
enum {
    kButton_a = 1 << 0,
    kButton_b = 1 << 1,
    kButton_select = 1 << 2,
    kButton_start = 1 << 3,
    kButton_right = 1 << 4,
    kButton_left = 1 << 5,
    kButton_up = 1 << 6,
    kButton_down = 1 << 7,
    kButton_r = 1 << 8,
    kButton_l = 1 << 9,
    kButton_x = 1 << 10,
    kButton_y = 1 << 11,
    kButton_zl = 1 << 14, /* ZL and ZR: only on a New 3DS */
    kButton_zr = 1 << 15,
    kButton_circle_right = 1 << 28,
    kButton_circle_left = 1 << 29,
    kButton_circle_up = 1 << 30
};
#define kButton_circle_down (1u << 31)

/* The buttons that are down. */
unsigned Console_Buttons(void);

/* Nonzero when the lower screen shows menus, and a finger on it is the mouse. */
int Controls_FingerIsMouse(void);

/* Bit n: a finger is on button n of the race panel (tSecond_screen_button). */
unsigned Controls_PressedPanelButtons(void);

#endif
