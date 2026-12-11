#ifndef COMMONREND_SHADOWMATH_H_
#define COMMONREND_SHADOWMATH_H_

/*
 * Sun shadow-map projection for the SDL3 GPU renderer (C2_SHADOWS, see
 * SDL3GPUREND_ShadowSceneBegin in sdl3gpurend/video.c). Pure arithmetic with
 * no GPU types, so the unit tests can check it.
 *
 * Everything is in BRender view space, where the camera looks down -z. The
 * game hands the renderer model-to-view matrices and view-space lights, but
 * never the camera itself, so the shadow box is placed relative to the camera:
 * an orthographic box around a point ahead of it, seen along the sun.
 */

#include <math.h>

/* Default box half-size as a share of the camera far plane (C2_SHADOW_RANGE overrides it). */
#define C2_SHADOW_RANGE_OF_FAR 0.25f
/* Distance ahead of the camera of the shadow box centre, in shadow ranges:
 * the box then covers from a little behind the camera to ~1.75 ranges ahead. */
#define C2_SHADOW_AHEAD 0.75f
/* Sun elevation above the horizon, in degrees. The track light only shades cars and
 * often points from below the horizon, so shadows take its heading but this height. */
#define C2_SHADOW_SUN_ELEVATION 50.f
/* How far toward the sun the box reaches, in ranges: tall casters between the
 * sun and the visible ground (buildings, bridges) must still land in the map. */
#define C2_SHADOW_TOWARD_SUN 3.f

/*
 * Builds the view-space -> shadow-clip matrix.
 *   to_light: view-space direction toward the sun (any length; BRender bakes
 *             the light intensity into it).
 *   range:    half-width of the square shadow box, in view-space units.
 *   out:      16 floats in GLSL column-major order (out[col * 4 + row]), the
 *             layout of a std140 mat4 and of a br_matrix4 copied byte for byte.
 * The result maps a view-space point to x, y in [-1, 1] across the box (NDC,
 * +y up) and z in [0, 1] from the sun side to the far side, w = 1.
 * Returns 0 (and leaves out untouched) for a zero direction or range.
 */
static inline int C2ShadowMatrix(const float to_light[3], float range, float out[16]) {
    float f[3], r[3], u[3], up[3] = { 0.f, 1.f, 0.f };
    float c[3], len, depth;
    int i;

    len = sqrtf(to_light[0] * to_light[0] + to_light[1] * to_light[1] + to_light[2] * to_light[2]);
    if (!(len > 0.f) || !(range > 0.f)) {
        return 0;
    }
    /* f: the direction the sunlight travels, so depth grows away from the sun. */
    for (i = 0; i < 3; i++) {
        f[i] = -to_light[i] / len;
    }
    /* Any basis across the beam works; view up, unless the sun is straight above/below the view. */
    if (fabsf(f[1]) > 0.99f) {
        up[0] = 1.f;
        up[1] = 0.f;
    }
    r[0] = up[1] * f[2] - up[2] * f[1];
    r[1] = up[2] * f[0] - up[0] * f[2];
    r[2] = up[0] * f[1] - up[1] * f[0];
    len = sqrtf(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    for (i = 0; i < 3; i++) {
        r[i] /= len;
    }
    u[0] = f[1] * r[2] - f[2] * r[1];
    u[1] = f[2] * r[0] - f[0] * r[2];
    u[2] = f[0] * r[1] - f[1] * r[0];

    c[0] = 0.f;
    c[1] = 0.f;
    c[2] = -C2_SHADOW_AHEAD * range;
    depth = (C2_SHADOW_TOWARD_SUN + 1.f) * range;

    for (i = 0; i < 16; i++) {
        out[i] = 0.f;
    }
    for (i = 0; i < 3; i++) {
        out[i * 4 + 0] = r[i] / range;
        out[i * 4 + 1] = u[i] / range;
        out[i * 4 + 2] = f[i] / depth;
    }
    out[12] = -(r[0] * c[0] + r[1] * c[1] + r[2] * c[2]) / range;
    out[13] = -(u[0] * c[0] + u[1] * c[1] + u[2] * c[2]) / range;
    out[14] = (C2_SHADOW_TOWARD_SUN * range - (f[0] * c[0] + f[1] * c[1] + f[2] * c[2])) / depth;
    out[15] = 1.f;
    return 1;
}

/*
 * The shadow-casting sun: the track light's compass heading, raised to
 * C2_SHADOW_SUN_ELEVATION.
 *   light_to: view-space direction toward the track light (any length).
 *   up:       view-space world up (any length).
 *   out:      unit view-space direction toward the sun.
 * A light straight above or below keeps the sun straight overhead.
 * Returns 0 for a zero up vector.
 */
static inline int C2ShadowSunDirection(const float light_to[3], const float up[3], float out[3]) {
    float u[3], h[3], len, d;
    float el = C2_SHADOW_SUN_ELEVATION * 3.14159265f / 180.f;
    int i;

    len = sqrtf(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
    if (!(len > 0.f)) {
        return 0;
    }
    for (i = 0; i < 3; i++) {
        u[i] = up[i] / len;
    }
    d = light_to[0] * u[0] + light_to[1] * u[1] + light_to[2] * u[2];
    for (i = 0; i < 3; i++) {
        h[i] = light_to[i] - d * u[i];
    }
    len = sqrtf(h[0] * h[0] + h[1] * h[1] + h[2] * h[2]);
    if (!(len > 1e-6f)) {
        for (i = 0; i < 3; i++) {
            out[i] = u[i];
        }
        return 1;
    }
    for (i = 0; i < 3; i++) {
        out[i] = h[i] / len * cosf(el) + u[i] * sinf(el);
    }
    return 1;
}

/* Ambient occlusion: hemisphere radius in view units, and the darkening at full occlusion. */
#define C2_AO_RADIUS 0.35f
#define C2_AO_STRENGTH 0.75f

/*
 * Where a scene viewport (x, y, w, h in window pixels, y down) lands in the AO depth texture, which
 * is drawn at half the window size (ao_w x ao_h texels) with the viewport halved. out: u0, v0, du,
 * dv, so a viewport-relative coordinate q in [0, 1]^2 samples at (u0 + q.x du, v0 + q.y dv).
 * Returns 0 for an empty texture.
 */
static inline int C2AoRect(float x, float y, float w, float h, int ao_w, int ao_h, float out[4]) {
    if (ao_w <= 0 || ao_h <= 0) {
        return 0;
    }
    out[0] = x * 0.5f / (float)ao_w;
    out[1] = y * 0.5f / (float)ao_h;
    out[2] = w * 0.5f / (float)ao_w;
    out[3] = h * 0.5f / (float)ao_h;
    return 1;
}

/* Applies a C2ShadowMatrix result to a view-space point (w = 1). */
static inline void C2ShadowApply(const float m[16], const float p[3], float out[3]) {
    int i;

    for (i = 0; i < 3; i++) {
        out[i] = m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2] + m[12 + i];
    }
}

#endif
