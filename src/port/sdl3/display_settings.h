#ifndef C2_DISPLAY_SETTINGS_H
#define C2_DISPLAY_SETTINGS_H

/*
 * The display settings that the player gives in environment variables: which
 * renderer, how large the 3D picture is, how smooth. sdl3_hwrend.c reads them.
 * No SDL or game globals: safe to include from unit tests.
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    C2_RENDERER_SOFTWARE = 0,
    C2_RENDERER_GL,
    C2_RENDERER_SDL3GPU,
} carpocalypse2_renderer;

/* Whether two names are the same in any mix of upper and lower case (ASCII). */
static inline int C2SameName(const char* a, const char* b) {
    for (;; a++, b++) {
        char ca = *a >= 'A' && *a <= 'Z' ? (char)(*a - 'A' + 'a') : *a;
        char cb = *b >= 'A' && *b <= 'Z' ? (char)(*b - 'A' + 'a') : *b;
        if (ca != cb) {
            return 0;
        }
        if (ca == '\0') {
            return 1;
        }
    }
}

/*
 * Parses C2_RENDERER. Unset or empty gives the SDL3 GPU renderer, on every
 * device: the software screen is the broken path, and glrend still crashes in
 * its shaders under a real GLES 3.0 context. A name that is not known gives
 * the software renderer.
 */
static inline carpocalypse2_renderer C2ParseRenderer(const char* c2_renderer_env) {
    if (c2_renderer_env == 0 || c2_renderer_env[0] == '\0') {
        return C2_RENDERER_SDL3GPU;
    }
    if (C2SameName(c2_renderer_env, "gl") || C2SameName(c2_renderer_env, "opengl")) {
        return C2_RENDERER_GL;
    }
    if (C2SameName(c2_renderer_env, "sdl3gpu") || C2SameName(c2_renderer_env, "gpu")
        || C2SameName(c2_renderer_env, "vulkan") || C2SameName(c2_renderer_env, "3dfx")
        || C2SameName(c2_renderer_env, "d3d")) {
        return C2_RENDERER_SDL3GPU;
    }
    return C2_RENDERER_SOFTWARE;
}

/*
 * Parses a setting that is on or off, such as C2_SSAO: unset or empty gives
 * default_on, a positive whole number is on, anything else is off.
 */
static inline int C2ParseOnOff(const char* env, int default_on) {
    int i;
    int value;

    if (env == 0 || env[0] == '\0') {
        return default_on ? 1 : 0;
    }
    value = 0;
    for (i = 0; env[i] >= '0' && env[i] <= '9'; i++) {
        value = value * 10 + (env[i] - '0');
    }
    return value > 0 ? 1 : 0;
}

/*
 * Internal 3D render size for the sdl3gpu renderer (C2_RENDER_SCALE).
 *
 * sdl3gpurend draws every frame into an offscreen target and blits that onto
 * the swapchain with linear filtering, so the target may be smaller than the
 * window. Fill cost is per pixel, so a smaller target helps a device whose GPU
 * is slow for its screen. Unset, a device can have a largest height of its own
 * (render_max_height in host.h); C2_RENDER_HEIGHT replaces that one.
 */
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
 * 0 when unset, empty, not a plain number or 0, in which case the device's
 * own cap applies. Heights below C2_RENDER_SCALE_MIN_HEIGHT are raised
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
 * Render-target size for a window of pix_w x pix_h pixels.
 *   c2_render_scale_env: C2_RENDER_SCALE (see C2ParseRenderScale), wins when set.
 *   auto_max_height:     cap on the target height in pixels when no scale is
 *                        set (C2_RENDER_HEIGHT, else the device's own);
 *                        0 keeps the window size.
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

#endif
