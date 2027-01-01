#ifndef C2_LAUNCHER_SCENE_H
#define C2_LAUNCHER_SCENE_H

/* The launcher's picture: a night drive out of a burning city, drawn by the processor alone, like a demo of 1998. The
 * only picture in it is the skull of the project's logo (emblem.h): the rest is calculated. Plain C that knows neither FLTK nor the system, so that
 * tests/port/launcher_tests.c can run it. */

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { kScene_width = 640, kScene_height = 480, kScene_title_height = 24, kScene_icon_size = 192 };

typedef enum tScene_control_kind {
    eScene_selector, /* a value between two arrows, under its label */
    eScene_switch,   /* a lever, with the label to its right */
    eScene_button,
    eScene_fire_button, /* a button with a fire in it, for the thing to press */
    eScene_minimise,    /* these two are for the title bar */
    eScene_close,
} tScene_control_kind;

/* A control as the scene draws it. The launcher's widgets decide where it is and what it does. */
typedef struct tScene_control {
    tScene_control_kind kind;
    int x, y, w, h;
    const char* label; /* '&' comes before the letter to underline, as in FLTK */
    const char* value; /* of a selector */
    bool on;           /* a switch that is on, or a button that is held down */
    bool hot;          /* the mouse is over it */
    bool focused;      /* it has the keyboard */
    bool disabled;
} tScene_control;

/* Everything that changes from frame to frame, besides what the scene moves itself. */
typedef struct tScene_view {
    double time;            /* in seconds since the start: must not go back */
    float mouse_x, mouse_y; /* -1 to 1 from edge to edge of the window: the logo turns to the mouse */
    bool original_look;     /* half the resolution and few colours, a taste of what this setting does to the game */
    const tScene_control* controls;
    int control_count;
} tScene_view;

/* Draws a frame into kScene_width * kScene_height pixels of red, green and blue bytes, from the top left. */
void Scene_Draw(uint8_t* pPixels, const tScene_view* pView);

/* Draws the title bar of the window into kScene_width * kScene_title_height pixels. Of the view it takes the time and the
 * controls. pActive: the window has the keyboard, so the bar burns. */
void Scene_DrawTitle(uint8_t* pPixels, const tScene_view* pView, bool pActive);

/* Throws sparks from a point of the picture, beginning with the next frame. */
void Scene_Sparks(int pX, int pY);

/* Makes an icon of the logo: pSize * pSize pixels of red, green, blue and alpha bytes. kScene_icon_size must be a multiple of
 * pSize. */
void Scene_Icon(uint8_t* pPixels, int pSize);

#ifdef __cplusplus
}
#endif

#endif
