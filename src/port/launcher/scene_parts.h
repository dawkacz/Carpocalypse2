#ifndef C2_LAUNCHER_SCENE_PARTS_H
#define C2_LAUNCHER_SCENE_PARTS_H

/* What the files of the scene share: scene.c (sky, fire, road), scene_models.c (logo and car) and scene_panel.c (letters,
 * controls and the scroller). */

#include "scene.h"

enum {
    WIDTH = kScene_width,
    HEIGHT = kScene_height,
    HORIZON = 200,
    PANEL_TOP = 318,
    PANEL_BOTTOM = 450,
    /* The fire has one cell for 2 x 2 pixels, from the top of the picture to the horizon. */
    FIRE_WIDTH = WIDTH / 2,
    FIRE_HEIGHT = HORIZON / 2,
};

/* The camera, in metres: the road is flat, and a point at height y and distance z is seen at row
 * HORIZON + FOCAL * (CAMERA_HEIGHT - y) / z. */
#define FOCAL 420.0f
#define CAMERA_HEIGHT 1.7f

/* The frame that is being drawn, three bytes per pixel. */
extern uint8_t* gScene_pixels;

/* Where the logo is, by cell of the fire: it burns there. */
extern uint8_t gLogo_mask[FIRE_HEIGHT][FIRE_WIDTH];

static inline uint8_t* PixelAt(int pX, int pY) {
    return gScene_pixels + (pY * WIDTH + pX) * 3;
}

static inline int Clamp(int pValue, int pMin, int pMax) {
    return pValue < pMin ? pMin : pValue > pMax ? pMax : pValue;
}

static inline float ClampF(float pValue, float pMin, float pMax) {
    return pValue < pMin ? pMin : pValue > pMax ? pMax : pValue;
}

/* Adds light to a pixel. */
static inline void Add(uint8_t* pPixel, int pR, int pG, int pB) {
    int r = pPixel[0] + pR, g = pPixel[1] + pG, b = pPixel[2] + pB;

    pPixel[0] = (uint8_t)(r > 255 ? 255 : r);
    pPixel[1] = (uint8_t)(g > 255 ? 255 : g);
    pPixel[2] = (uint8_t)(b > 255 ? 255 : b);
}

/* Covers a pixel with a colour. pAlpha is 0 to 256. */
static inline void Blend(uint8_t* pPixel, int pR, int pG, int pB, int pAlpha) {
    pPixel[0] = (uint8_t)(pPixel[0] + (((pR - pPixel[0]) * pAlpha) >> 8));
    pPixel[1] = (uint8_t)(pPixel[1] + (((pG - pPixel[1]) * pAlpha) >> 8));
    pPixel[2] = (uint8_t)(pPixel[2] + (((pB - pPixel[2]) * pAlpha) >> 8));
}

/* How much of the way to its goal something goes in this frame, 0 to 1. It is as fast with few frames per second as with
 * many, and stands still when the time does. pSpeed: the larger, the faster. */
float Approach(float pSpeed);

/* Makes what the rest draws with, the first time that it is called. */
void PrepareScene(void);

/* Clouds of 0 to 255 that repeat every 256 units. The coordinates have 8 bits of fraction. */
int Noise(int pU, int pV);

/* The same number between 0 and 1 for the same seed. */
float Hash(int pSeed);

/* The colour of a flame, by its heat: three bytes. */
const uint8_t* FireColour(int pHeat);

/* A soft round light. */
void Glow(float pX, float pY, float pRadius, int pR, int pG, int pB);

/* scene_panel.c: the lines of a letter: pairs of digits, x (0 to 4) and y (0 to 6, downwards), with a space between lines. */
const char* LetterStrokes(char pLetter);
void DrawPanel(const tScene_view* pView);
void DrawScroller(double pTime);

/* scene_models.c. pSway is how far the car is from the middle of the road, in metres, and pLean how much it leans. */
void DrawLogo(const tScene_view* pView);
/* The same once more, over the lamps, which are not to hide the name. Only before DrawCar. */
void DrawLogoAgain(void);
void DrawCar(double pTime, float pSway, float pLean);

#endif
