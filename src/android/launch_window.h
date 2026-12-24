#ifndef CARPOCALYPSE2_ANDROID_LAUNCH_WINDOW_H
#define CARPOCALYPSE2_ANDROID_LAUNCH_WINDOW_H

/*
 * Which window the game opens on Android (host.c).
 * No SDL or game globals: safe to include from unit tests.
 *
 * - The activity is landscape (sensorLandscape in packaging/android/AndroidManifest.xml)
 *   and immersive/fullscreen.
 * - The SDL window matches the device's native pixel size (not 640x480).
 *   What is drawn where in it is the same as on a desktop: the race may fill
 *   the width (widescreen), menus and HUD keep 4:3 (C2GLUIRect).
 */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * True when a measured window pixel size is usable for Android present
 * (non-zero and landscape). Used after CreateWindow while the activity
 * finishes sensorLandscape / immersive layout.
 */
static inline int C2AndroidWindowPixelsReady(int pixel_w, int pixel_h) {
    return pixel_w >= 320 && pixel_h >= 240 && pixel_w >= pixel_h;
}

/*
 * Decide launch window size and fullscreen for Android.
 *
 * display_w/h: current/desktop display mode pixels (may be 0 if unknown).
 * c2_resolution: optional "WxH" override (same as desktop C2_RESOLUTION); NULL = use display.
 * Always requests fullscreen on Android. Portrait-shaped display metrics are
 * swapped to landscape so a cold-start race before the activity rotates does
 * not create a tall window (which would letterbox the landscape game).
 *
 * Writes *out_w, *out_h (>= 320x240) and *out_fullscreen (always 1).
 */
static inline void C2AndroidLaunchWindow(int display_w, int display_h, const char* c2_resolution,
    int* out_w, int* out_h, int* out_fullscreen) {
    int win_w = 640;
    int win_h = 480;
    int parsed_w = 0;
    int parsed_h = 0;
    int i;

    if (display_w > 0 && display_h > 0) {
        win_w = display_w;
        win_h = display_h;
    }

    if (c2_resolution != 0 && c2_resolution[0] != '\0') {
        parsed_w = 0;
        parsed_h = 0;
        /* Minimal WxH parse without scanf (host tests stay libc-light). */
        for (i = 0; c2_resolution[i] >= '0' && c2_resolution[i] <= '9'; i++) {
            parsed_w = parsed_w * 10 + (c2_resolution[i] - '0');
        }
        if (c2_resolution[i] == 'x' || c2_resolution[i] == 'X') {
            i++;
            for (; c2_resolution[i] >= '0' && c2_resolution[i] <= '9'; i++) {
                parsed_h = parsed_h * 10 + (c2_resolution[i] - '0');
            }
            if (parsed_w >= 320 && parsed_h >= 240 && c2_resolution[i] == '\0') {
                win_w = parsed_w;
                win_h = parsed_h;
            }
        }
    }

    if (win_w < 320) {
        win_w = 640;
    }
    if (win_h < 240) {
        win_h = 480;
    }

    /* Prefer landscape pixel layout when metrics arrive portrait-first. */
    if (win_h > win_w) {
        int tmp = win_w;
        win_w = win_h;
        win_h = tmp;
    }

    if (out_w != 0) {
        *out_w = win_w;
    }
    if (out_h != 0) {
        *out_h = win_h;
    }
    if (out_fullscreen != 0) {
        *out_fullscreen = 1;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* CARPOCALYPSE2_ANDROID_LAUNCH_WINDOW_H */
