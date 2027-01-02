#ifndef C2_ANDROID_TOUCH_ART_H
#define C2_ANDROID_TOUCH_ART_H

#include "touch_layout.h"

#include <stdint.h>

/* One straight-alpha BGRA atlas for both the window sprites and the 16-bit HUD.
 * Each control has an idle and a held face. Index zero is the steering knob. */
enum {
    C2_TOUCH_TILE = 128,
    C2_TOUCH_RADIUS = 60,
    C2_TOUCH_COLS = 6,
    C2_TOUCH_ROWS = (2 * kC2_touch_pad_pointer + C2_TOUCH_COLS - 1) / C2_TOUCH_COLS,
    C2_TOUCH_WIDTH = C2_TOUCH_COLS * C2_TOUCH_TILE,
    C2_TOUCH_HEIGHT = C2_TOUCH_ROWS * C2_TOUCH_TILE
};

/* A pixel in the sprite format expected by carpocalypse2_ScreenSpriteAtlas. */
typedef struct tC2_touch_pixel {
    uint8_t b, g, r, a;
} tC2_touch_pixel;

/* Fill C2_TOUCH_WIDTH by C2_TOUCH_HEIGHT pixels, in row order. No graphics device needed. */
void C2TouchPaintAtlas(tC2_touch_pixel* pixels);

#endif
