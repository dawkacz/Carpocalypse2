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
 * Android renderer when C2_RENDERER is unset/empty or explicit.
 *
 * Default remains SDL3 GPU / Vulkan (same as desktop). A black SurfaceView on
 * Android 15/16 is usually a window/surface race (RESIZABLE+fullscreen,
 * portrait-first metrics, missing SDL_WINDOW_VULKAN) — fixed in main.c /
 * RendererWindowFlags — not a reason to switch the default to GLES: glrend's
 * glad path still SIGSEGVs compiling shaders under real ES 3.0 contexts.
 * C2_RENDERER=gl remains available for experiments once that stack is fixed.
 *
 * Returns: 0 = software, 1 = gl (GLES), 2 = sdl3gpu — same order as
 * carpocalypse2_renderer in sdl3_hwrend.h.
 */
static inline int C2AndroidDefaultRenderer(const char* c2_renderer_env) {
    int i;

    if (c2_renderer_env == 0 || c2_renderer_env[0] == '\0') {
        return 2; /* sdl3gpu / Vulkan */
    }
    /* Case-insensitive match without ctype (host tests stay libc-light). */
    {
        char lower[32];
        for (i = 0; c2_renderer_env[i] != '\0' && i < (int)sizeof(lower) - 1; i++) {
            char c = c2_renderer_env[i];
            if (c >= 'A' && c <= 'Z') {
                c = (char)(c - 'A' + 'a');
            }
            lower[i] = c;
        }
        lower[i] = '\0';
        if (lower[0] == 'g' && lower[1] == 'l' && lower[2] == '\0') {
            return 1;
        }
        if (lower[0] == 'o' && lower[1] == 'p' && lower[2] == 'e' && lower[3] == 'n'
            && lower[4] == 'g' && lower[5] == 'l' && lower[6] == '\0') {
            return 1;
        }
        if ((lower[0] == 's' && lower[1] == 'd' && lower[2] == 'l' && lower[3] == '3'
                && lower[4] == 'g' && lower[5] == 'p' && lower[6] == 'u' && lower[7] == '\0')
            || (lower[0] == 'g' && lower[1] == 'p' && lower[2] == 'u' && lower[3] == '\0')
            || (lower[0] == 'v' && lower[1] == 'u' && lower[2] == 'l' && lower[3] == 'k'
                && lower[4] == 'a' && lower[5] == 'n' && lower[6] == '\0')
            || (lower[0] == '3' && lower[1] == 'd' && lower[2] == 'f' && lower[3] == 'x'
                && lower[4] == '\0')
            || (lower[0] == 'd' && lower[1] == '3' && lower[2] == 'd' && lower[3] == '\0')) {
            return 2;
        }
    }
    return 0; /* software / anything else */
}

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

/*
 * Internal 3D render size for the sdl3gpu renderer (C2_RENDER_SCALE).
 *
 * sdl3gpurend draws every frame into an offscreen target and blits that onto
 * the swapchain with linear filtering, so the target may be smaller than the
 * window. Phones are the case that needs it: the window is the native panel
 * (2400x1080, 3200x1440, ...), a similar pixel count to a desktop 1080p
 * window, but the GPU has a fraction of a desktop GPU's fill rate and memory
 * bandwidth, and every fragment of the BRender shader can `discard` (colour
 * key), which turns off the tile GPUs' early depth rejection. Fill cost is
 * per pixel, so a smaller target is the one lever that scales with the panel.
 *
 * C2_RENDER_SCALE_AUTO_MAX_HEIGHT is the Android default: shrink so the
 * target is at most 600 lines, i.e. 800x600 widened to the panel's aspect
 * (2400x1080 -> 1333x600, 3.2x fewer pixels; 3200x1440 -> 1333x600, 5.8x
 * fewer). The game's own 2D layer is 640x480, so HUD and menus are still
 * upscaled, never downsampled. Desktop passes 0 (native size).
 * C2_RENDER_HEIGHT replaces the automatic cap on any platform.
 */
#define C2_RENDER_SCALE_AUTO_MAX_HEIGHT 600
#define C2_RENDER_SCALE_MIN 0.25f
/* Lowest target height any scale may produce: the 2D layer (HUD, text, menus) is a 640x480 image
 * composited into the same target, so fewer lines than 480 would downsample it and break up the
 * text. Windows already shorter than this keep their size. */
#define C2_RENDER_SCALE_MIN_HEIGHT 480

/*
 * Parses C2_RENDER_SCALE: a plain decimal factor such as "0.5" or "1".
 * Returns the factor clamped to [C2_RENDER_SCALE_MIN, 1], or 0 for "automatic"
 * when the variable is unset, empty, not a number or not positive. libc-free
 * (no strtod locale surprises: "0,5" is not a number here, it is automatic).
 */
static inline float C2ParseRenderScale(const char* c2_render_scale_env) {
    const char* p = c2_render_scale_env;
    float value = 0.f;
    float frac = 0.1f;
    int digits = 0;

    if (p == 0) {
        return 0.f;
    }
    while (*p >= '0' && *p <= '9') {
        value = value * 10.f + (float)(*p - '0');
        p++;
        digits++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            value += frac * (float)(*p - '0');
            frac *= 0.1f;
            p++;
            digits++;
        }
    }
    if (digits == 0 || *p != '\0' || value <= 0.f) {
        return 0.f;
    }
    if (value > 1.f) {
        return 1.f; /* never render above the window: the blit would only downsample */
    }
    if (value < C2_RENDER_SCALE_MIN) {
        return C2_RENDER_SCALE_MIN;
    }
    return value;
}

/*
 * Parses C2_RENDER_HEIGHT: a whole number of lines, e.g. "600" for an
 * 800x600-style target widened to the window's aspect. Returns the height, or
 * 0 when unset, empty, not a plain number or 0, in which case the platform's
 * automatic cap applies. Heights below C2_RENDER_SCALE_MIN_HEIGHT are raised
 * by C2RenderTargetSize, heights above the window keep the window size.
 */
static inline int C2ParseRenderHeight(const char* c2_render_height_env) {
    const char* p = c2_render_height_env;
    int value = 0;

    if (p == 0 || *p == '\0') {
        return 0;
    }
    while (*p >= '0' && *p <= '9') {
        if (value > 100000) {
            return 0; /* absurd; also keeps the accumulator from overflowing */
        }
        value = value * 10 + (*p - '0');
        p++;
    }
    return *p == '\0' ? value : 0;
}

/*
 * Parses C2_ANISOTROPY: the sdl3gpurend texture anisotropy level, a whole
 * number. Unset or empty gives default_level (the platform passes
 * C2_ANISOTROPY_DEFAULT). Returns 0 (off, the original bilinear look) for 0, 1
 * or anything that is not a plain number; otherwise the level clamped to 16,
 * the largest that SDL3 GPU backends accept.
 */
#define C2_ANISOTROPY_DEFAULT 8
static inline int C2ParseAnisotropy(const char* c2_anisotropy_env, int default_level) {
    int value;

    if (c2_anisotropy_env == 0 || c2_anisotropy_env[0] == '\0') {
        return default_level;
    }
    value = C2ParseRenderHeight(c2_anisotropy_env);

    if (value <= 1) {
        return 0;
    }
    return value > 16 ? 16 : value;
}

/*
 * Parses C2_MSAA: the sdl3gpurend multisample count. Unset or empty gives
 * default_samples (the platform passes C2_MSAA_DEFAULT). Returns 0 (off, the
 * original aliased look) for 0, 1 or anything that is not a plain number;
 * otherwise the largest of 2, 4 or 8 not above the request (so "6" gives 4,
 * "16" gives 8). The driver steps it down further to what the GPU supports.
 */
#define C2_MSAA_DEFAULT 4
static inline int C2ParseMSAA(const char* c2_msaa_env, int default_samples) {
    int value;

    if (c2_msaa_env == 0 || c2_msaa_env[0] == '\0') {
        return default_samples;
    }
    value = C2ParseRenderHeight(c2_msaa_env);

    if (value >= 8) {
        return 8;
    }
    if (value >= 4) {
        return 4;
    }
    return value >= 2 ? 2 : 0;
}

/*
 * Parses C2_SHADOWS: the sdl3gpurend sun shadow-map size in texels. Unset or empty gives
 * C2_SHADOWS_DEFAULT_SIZE (on by default). 0 or anything that is not a plain number gives 0 (off, the
 * original look). "1" (or any value below 512) is the default size; larger values pick the largest
 * power of two not above the request, capped at 8192.
 */
/*
 * Parses C2_DRAW_DISTANCE: how many times the game's own draw distance the forward view and mirror reach.
 * Unset or empty gives C2_DRAW_DISTANCE_DEFAULT; a plain decimal such as "1.5" is clamped to [1, 4]; "0",
 * "1" or anything that is not a plain number gives 1 (the original distance).
 */
#define C2_DRAW_DISTANCE_DEFAULT 2.f
static inline float C2ParseDrawDistance(const char* c2_draw_distance_env) {
    const char* p = c2_draw_distance_env;
    float value = 0.f;
    float frac = 0.1f;
    int digits = 0;

    if (p == 0 || *p == '\0') {
        return C2_DRAW_DISTANCE_DEFAULT;
    }
    while (*p >= '0' && *p <= '9') {
        value = value * 10.f + (float)(*p - '0');
        p++;
        digits++;
    }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            value += frac * (float)(*p - '0');
            frac *= 0.1f;
            p++;
            digits++;
        }
    }
    if (digits == 0 || *p != '\0' || value < 1.f) {
        return 1.f;
    }
    return value > 4.f ? 4.f : value;
}

#define C2_SHADOWS_DEFAULT_SIZE 2048
static inline int C2ParseShadowMapSize(const char* c2_shadows_env) {
    int value;
    int size;

    if (c2_shadows_env == 0 || c2_shadows_env[0] == '\0') {
        return C2_SHADOWS_DEFAULT_SIZE;
    }
    value = C2ParseRenderHeight(c2_shadows_env);
    if (value <= 0) {
        return 0;
    }
    if (value < 512) {
        return C2_SHADOWS_DEFAULT_SIZE;
    }
    for (size = 512; size * 2 <= value && size < 8192; size *= 2) {
    }
    return size;
}

/*
 * Render-target size for a window of pix_w x pix_h pixels.
 *   c2_render_scale_env: C2_RENDER_SCALE (see C2ParseRenderScale), wins when set.
 *   auto_max_height:     cap on the target height in pixels when no scale is
 *                        set (C2_RENDER_HEIGHT, else the platform default);
 *                        0 keeps the window size (desktop default).
 * Width and height use one factor, so the aspect ratio (and with it the Hor+
 * widescreen factor) is kept up to rounding. The height never drops below
 * C2_RENDER_SCALE_MIN_HEIGHT (or the window height, if that is smaller). A
 * window size that is not positive is passed through unchanged.
 */
static inline void C2RenderTargetSize(int pix_w, int pix_h, const char* c2_render_scale_env,
    int auto_max_height, int* out_w, int* out_h) {
    float scale = C2ParseRenderScale(c2_render_scale_env);
    int w = pix_w;
    int h = pix_h;

    if (pix_w > 0 && pix_h > 0) {
        if (scale <= 0.f) {
            scale = (auto_max_height > 0 && pix_h > auto_max_height)
                ? (float)auto_max_height / (float)pix_h
                : 1.f;
        }
        if ((float)pix_h * scale < (float)C2_RENDER_SCALE_MIN_HEIGHT) {
            scale = pix_h > C2_RENDER_SCALE_MIN_HEIGHT ? (float)C2_RENDER_SCALE_MIN_HEIGHT / (float)pix_h : 1.f;
        }
        if (scale < 1.f) {
            w = (int)((float)pix_w * scale + 0.5f);
            h = (int)((float)pix_h * scale + 0.5f);
            if (w < 1) {
                w = 1;
            }
            if (h < 1) {
                h = 1;
            }
        }
    }
    if (out_w != 0) {
        *out_w = w;
    }
    if (out_h != 0) {
        *out_h = h;
    }
}

#ifdef __cplusplus
}
#endif

#endif /* CARPOCALYPSE2_SDL3_ANDROID_DISPLAY_H */
