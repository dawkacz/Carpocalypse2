#ifndef C2_MODS_FIRE_SHADOW_MATH_H
#define C2_MODS_FIRE_SHADOW_MATH_H

/* Where the shadow map of a fire looks (gpu_fire_shadows.c). Pure arithmetic, so the unit tests can check it. */

#include <math.h>

/*
 * Fire shadows (C2_SHADOWS with the game's fire lights): the brightest nearby fire light also gets a
 * shadow map, its six 90-degree faces packed 4 x 2 into the bottom half of the shadow texture (the
 * sun's two cascades fill the top half). fireVisibility() in lights.frag.glsl repeats this face choice.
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
