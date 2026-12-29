#include "console.h"
#include "controls.h"
#include "second_screen.h"

#include <3ds.h>

#include <string.h>

#define SAME(ours, theirs) ((unsigned)(ours) == (unsigned)(theirs))
_Static_assert(SAME(kButton_a, KEY_A) && SAME(kButton_b, KEY_B) && SAME(kButton_select, KEY_SELECT) && SAME(kButton_start, KEY_START)
    && SAME(kButton_right, KEY_DRIGHT) && SAME(kButton_left, KEY_DLEFT) && SAME(kButton_up, KEY_DUP) && SAME(kButton_down, KEY_DDOWN)
    && SAME(kButton_r, KEY_R) && SAME(kButton_l, KEY_L) && SAME(kButton_x, KEY_X) && SAME(kButton_y, KEY_Y) && SAME(kButton_zl, KEY_ZL)
    && SAME(kButton_zr, KEY_ZR) && SAME(kButton_circle_right, KEY_CPAD_RIGHT) && SAME(kButton_circle_left, KEY_CPAD_LEFT)
    && SAME(kButton_circle_up, KEY_CPAD_UP) && SAME(kButton_circle_down, KEY_CPAD_DOWN),
    "controls.h has other numbers than libctru");

/* SDL reads the buttons each time it looks for events. */
unsigned Console_Buttons(void) {
    return hidKeysHeld();
}

void Console_OpenLowerScreen(void) {
    gfxSetScreenFormat(GFX_BOTTOM, GSP_RGB565_OES);
    gfxSetDoubleBuffering(GFX_BOTTOM, false);
    memset(gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL), 0, SECOND_SCREEN_W * SECOND_SCREEN_H * 2);
    gfxFlushBuffers();
    /* The format counts from here on. */
    gfxScreenSwapBuffers(GFX_BOTTOM, false);
}

void Console_ShowOnLowerScreen(const uint16_t* pixels) {
    u8* screen = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, NULL, NULL);

    memcpy(screen, pixels, SECOND_SCREEN_W * SECOND_SCREEN_H * 2);
    GSPGPU_FlushDataCache(screen, SECOND_SCREEN_W * SECOND_SCREEN_H * 2);
}
