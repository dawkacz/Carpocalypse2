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
/* Second, coarser cascade: half-size as a share of the far plane. Placed C2_SHADOW_AHEAD of its own
 * size ahead, it reaches a little past the far plane, so distant buildings still cast. */
#define C2_SHADOW_FAR_RANGE_OF_FAR 0.6f
/* Off-screen objects still drawn (for the shadow pass only) when their bounds come within this many
 * near-cascade ranges of the near box centre: casters behind or above the camera whose shadows
 * fall into view. */
#define C2_SHADOW_CASTER_REACH 1.5f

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
static inline int C2ShadowMatrixAhead(const float to_light[3], float range, float ahead, float out[16]);

static inline int C2ShadowMatrix(const float to_light[3], float range, float out[16]) {
    return C2ShadowMatrixAhead(to_light, range, C2_SHADOW_AHEAD, out);
}

/* C2ShadowMatrix with the box centre `ahead` ranges in front of the camera instead of C2_SHADOW_AHEAD. */
static inline int C2ShadowMatrixAhead(const float to_light[3], float range, float ahead, float out[16]) {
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
    c[2] = -ahead * range;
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
#define C2_AO_RADIUS 0.25f
#define C2_AO_STRENGTH 0.5f

/*
 * Eye adaptation (C2_EYE_ADAPT): the main 3D view is brightened by (1 + boost) under a roof, as if the eye
 * opened up in a tunnel. It follows how much of the sky above the camera is roofed over (the game casts rays
 * up through the track), not the picture's brightness: a shady street under open sky must not pump, while a
 * tunnel with bright lamps still should. The eye takes C2_EYE_DARK_SECONDS to open up and
 * C2_EYE_BRIGHT_SECONDS to close again, so driving out of a tunnel glares for a moment.
 */
#define C2_EYE_MAX_BOOST 0.6f
#define C2_EYE_DARK_SECONDS 1.2f
#define C2_EYE_BRIGHT_SECONDS 0.7f

/* Boost wanted for a camera whose sky is pCover (0 open .. 1 fully roofed) covered. */
static inline float C2EyeTargetBoost(float pCover) {
    if (!(pCover > 0.f))
        return 0.f;
    return C2_EYE_MAX_BOOST * (pCover < 1.f ? pCover : 1.f);
}

/* Moves pBoost toward pTarget over pSeconds of game time: slowly when opening up, quickly when closing. */
static inline float C2EyeAdaptStep(float pBoost, float pTarget, float pSeconds) {
    float tau = pTarget > pBoost ? C2_EYE_DARK_SECONDS : C2_EYE_BRIGHT_SECONDS;

    if (pSeconds <= 0.f)
        return pBoost;
    return pBoost + (pTarget - pBoost) * (1.f - expf(-pSeconds / tau));
}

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

/*
 * How far behind the AO depth texture a sample must lie to count as buried, in view units: the same sum as
 * ambientOcclusion() in brender.frag, for the tests. One texel holds one depth, and across it a surface seen
 * at a low angle spans more depth than the plain 2% of the radius.
 *   depth:  distance of the fragment along the view.
 *   facing: cosine of the angle between the surface's facing and the line of sight.
 *   proj11: the projection's vertical scale; its sign (which way y goes) does not matter.
 *   rows:   texture rows the viewport covers (ao_rect's dv times the texture's height).
 */
static inline float C2AoMargin(float depth, float facing, float proj11, float rows) {
    float f = fabsf(facing) > 0.02f ? fabsf(facing) : 0.02f;
    float texel = 2.f * depth / (fabsf(proj11) * rows);
    float slope = f < 1.f ? sqrtf(1.f - f * f) / f : 0.f;
    float margin = texel * slope;
    return margin > 0.02f * C2_AO_RADIUS ? margin : 0.02f * C2_AO_RADIUS;
}

/*
 * Whether an object the camera does not see may still cast into the near shadow cascade.
 *   centre: view-space centre of its bounding sphere; radius: that sphere's radius.
 *   range:  the near cascade's half-size (view units).
 * True when the sphere comes within C2_SHADOW_CASTER_REACH ranges of the near box centre.
 */
static inline int C2ShadowCasterInReach(const float centre[3], float radius, float range) {
    float dz = centre[2] + C2_SHADOW_AHEAD * range;
    float reach = C2_SHADOW_CASTER_REACH * range + radius;

    return range > 0.f && centre[0] * centre[0] + centre[1] * centre[1] + dz * dz <= reach * reach;
}

/* Applies a C2ShadowMatrix result to a view-space point (w = 1). */
static inline void C2ShadowApply(const float m[16], const float p[3], float out[3]);

/*
 * Whether an object the camera does not see can still cast into a shadow box.
 *   m:      that box's C2ShadowMatrix (the far cascade covers the whole view).
 *   centre: view-space centre of the object's bounding sphere; radius: its radius.
 *   range:  the box half-size used to build m (view units).
 *   slack:  extra margin in box units, for a matrix from the previous frame (the camera moved since).
 * True when the sphere overlaps the box across the beam and is not wholly beyond its far side
 * (below the ground the box reaches); anything toward the sun inside the beam can cast into it.
 */
static inline int C2ShadowCasterInBox(const float m[16], const float centre[3], float radius, float range, float slack) {
    float p[3], r;

    if (!(range > 0.f)) {
        return 0;
    }
    C2ShadowApply(m, centre, p);
    r = radius / range + slack;
    return fabsf(p[0]) <= 1.f + r && fabsf(p[1]) <= 1.f + r && p[2] <= 1.f + r;
}

/* Applies a C2ShadowMatrix result to a view-space point (w = 1). */
static inline void C2ShadowApply(const float m[16], const float p[3], float out[3]) {
    int i;

    for (i = 0; i < 3; i++) {
        out[i] = m[i] * p[0] + m[4 + i] * p[1] + m[8 + i] * p[2] + m[12 + i];
    }
}

/*
 * Fire shadows (C2_SHADOWS with the game's fire lights): the brightest nearby fire light also gets a
 * shadow map, its six 90-degree faces packed 4 x 2 into the bottom half of the shadow texture (the
 * sun's two cascades fill the top half). brender.frag (fireVisibility) repeats this face choice.
 */
/* Casters nearer the light than this (world/view units) are clipped: the burning car around its own
 * flames must not shadow everything. */
#define C2_FIRE_SHADOW_NEAR 0.35f
/* Only point lights reaching at least this far count as fires (brake lights reach 0.8 car lengths). */
#define C2_FIRE_SHADOW_MIN_RADIUS 2.f

/* Face k looks along C2_FIRE_FACES[k][2] (+x, -x, +y, -y, +z, -z), with [0] its right and [1] its up. */
static const float C2_FIRE_FACES[6][3][3] = {
    { { 0, 0, -1 }, { 0, 1, 0 }, { 1, 0, 0 } },
    { { 0, 0, 1 }, { 0, 1, 0 }, { -1, 0, 0 } },
    { { 1, 0, 0 }, { 0, 0, -1 }, { 0, 1, 0 } },
    { { 1, 0, 0 }, { 0, 0, 1 }, { 0, -1, 0 } },
    { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } },
    { { -1, 0, 0 }, { 0, 1, 0 }, { 0, 0, -1 } },
};

/*
 * Whether a caster's view-space bounding sphere (centre, radius) can show in fire shadow face `face`
 * of a light at `light` reaching `far_z`: within the reach, and not wholly outside any of the face's
 * four 90-degree side planes. Lets the six fire passes skip most of the scene.
 */
static inline int C2FireCasterInFace(int face, const float light[3], float far_z, const float centre[3], float radius) {
    const float(*b)[3] = C2_FIRE_FACES[face];
    float d[3], f, r, u, slack;
    int c;

    if (radius < 0.f)
        return 1; /* bounds unknown */
    for (c = 0; c < 3; c++)
        d[c] = centre[c] - light[c];
    if (d[0] * d[0] + d[1] * d[1] + d[2] * d[2] > (far_z + radius) * (far_z + radius))
        return 0;
    f = b[2][0] * d[0] + b[2][1] * d[1] + b[2][2] * d[2];
    r = b[0][0] * d[0] + b[0][1] * d[1] + b[0][2] * d[2];
    u = b[1][0] * d[0] + b[1][1] * d[1] + b[1][2] * d[2];
    slack = radius * 1.41421356f; /* side planes' normals are (f -/+ r) / sqrt(2) */
    return f - r >= -slack && f + r >= -slack && f - u >= -slack && f + u >= -slack;
}

/*
 * View space -> clip of fire shadow face `face` (0..5) for a light at view-space `light`: a 90-degree
 * perspective from near to far with depth 0..1 (SDL3 GPU / Vulkan), out in the same column-major
 * layout as C2ShadowMatrix. Returns 0 for a bad face or range.
 */
static inline int C2FireFaceMatrix(int face, const float light[3], float near_z, float far_z, float out[16]) {
    const float(*b)[3];
    float a, bz;
    int r, c;

    if (face < 0 || face > 5 || !(near_z > 0.f) || !(far_z > near_z))
        return 0;
    b = C2_FIRE_FACES[face];
    a = far_z / (far_z - near_z);
    bz = -far_z * near_z / (far_z - near_z);
    for (r = 0; r < 4; r++) {
        /* Rows: right, up, depth, w = distance along the face axis. */
        const float* axis = b[r == 0 ? 0 : r == 1 ? 1 : 2];
        float scale = r == 2 ? a : 1.f;
        float t = -(axis[0] * light[0] + axis[1] * light[1] + axis[2] * light[2]);
        for (c = 0; c < 3; c++)
            out[c * 4 + r] = axis[c] * scale;
        out[12 + r] = t * scale + (r == 2 ? bz : 0.f);
    }
    return 1;
}

#endif
