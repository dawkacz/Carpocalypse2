#ifndef C2_MODS_AO_MATH_H
#define C2_MODS_AO_MATH_H

/* The numbers behind ambient occlusion (gpu_ambient_occlusion.c). Pure arithmetic, so the unit tests can check it. */

#include <math.h>

/* Ambient occlusion: hemisphere radius in view units, and the darkening at full occlusion. */
#define C2_AO_RADIUS 0.25f
#define C2_AO_STRENGTH 0.5f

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
 * ambientOcclusion() in ambient_occlusion.frag.glsl, for the tests. One texel holds one depth, and across it a surface seen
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

#endif
