#ifndef CARPOCALYPSE2_SDL3_ANDROID_DISPLAY_H
#define CARPOCALYPSE2_SDL3_ANDROID_DISPLAY_H

/*
 * Pure Android launch / presentation helpers (no SDL, no game globals).
 *
 * Contract for the sideload Android path:
 * - Activity is landscape (sensorLandscape) and immersive/fullscreen.
 * - The SDL window matches the device native pixel size (not 640x480).
 * - Race / gameplay world may fill the native aspect (Hor+ widescreen).
 * - Frontend menus keep the designed 4:3 aspect via pillar/letterboxing —
 *   never stretched to fill a wide (or tall) window.
 *
 * These helpers mirror C2GLFitOutput / C2GLUIRect so host unit tests can lock
 * the Android policy without linking the GL driver.
 */

#ifdef __cplusplus
extern "C" {
#endif

/* Manifest orientation string the bundler APK must keep. */
#define C2_ANDROID_SCREEN_ORIENTATION "sensorLandscape"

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

/*
 * Android defaults C2_WIDESCREEN on so race world can Hor+ fill native aspect.
 * Explicit env wins: unset/empty -> default_on; "0" -> off; any positive -> on.
 */
static inline int C2AndroidWidescreenEnabled(const char* c2_widescreen_env, int default_on) {
    int i;
    int value;

    if (c2_widescreen_env == 0 || c2_widescreen_env[0] == '\0') {
        return default_on ? 1 : 0;
    }
    value = 0;
    for (i = 0; c2_widescreen_env[i] >= '0' && c2_widescreen_env[i] <= '9'; i++) {
        value = value * 10 + (c2_widescreen_env[i] - '0');
    }
    return value > 0 ? 1 : 0;
}

/*
 * Race / world output: fill the window width on wide displays; letterbox only
 * when the window is taller than 4:3 (same as C2GLFitOutput).
 */
static inline void C2AndroidRaceOutputRect(int width, int height, int* x, int* y, int* w, int* h) {
    if (width < 1) {
        width = 1;
    }
    if (height < 1) {
        height = 1;
    }
    if (x != 0) {
        *x = 0;
    }
    if (y != 0) {
        *y = 0;
    }
    if (w != 0) {
        *w = width;
    }
    if (h != 0) {
        *h = height;
    }
    if (width * 3 < height * 4) {
        int fit_h = width * 3 / 4;
        if (fit_h < 1) {
            fit_h = 1;
        }
        if (h != 0) {
            *h = fit_h;
        }
        if (y != 0) {
            *y = (height - fit_h) / 2;
        }
    }
}

/*
 * Frontend / HUD / menus: keep designed 4:3 (pillarbox on wide, letterbox on
 * tall). Never stretch UI to the full native aspect.
 */
static inline void C2AndroidMenuOutputRect(int width, int height, int* x, int* y, int* w, int* h) {
    int rx = 0;
    int ry = 0;
    int rw = width;
    int rh = height;

    C2AndroidRaceOutputRect(width, height, &rx, &ry, &rw, &rh);
    if (rw * 3 > rh * 4) {
        int fit = rh * 4 / 3;
        rx += (rw - fit) / 2;
        rw = fit;
    }
    if (x != 0) {
        *x = rx;
    }
    if (y != 0) {
        *y = ry;
    }
    if (w != 0) {
        *w = rw;
    }
    if (h != 0) {
        *h = rh;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* CARPOCALYPSE2_SDL3_ANDROID_DISPLAY_H */
