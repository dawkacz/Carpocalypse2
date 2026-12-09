#ifndef COMMONREND_MIPGEN_H_
#define COMMONREND_MIPGEN_H_

/*
 * CPU mip-level builder for RGBA8888 textures (C2_MIPMAPS, sdl3gpurend).
 *
 * Carmageddon II textures use pure black (rgb 0) as the transparent colour
 * key, and the fragment shader discards exactly rgb == 0 (brender.frag.glsl),
 * plus alpha < 0.004 for alpha textures. A plain box filter would blend those
 * key texels into their neighbours: cut-out edges would get dark fringes and
 * the averaged texels would no longer be exactly black, so holes would fill
 * with dark smears. This builder treats key texels as empty instead:
 *   - a 2x2 block with 3 or 4 empty texels stays empty (black, the average
 *     alpha of its empty texels), so the cut-out keeps roughly its shape;
 *   - otherwise only the non-empty texels are averaged, and a result that
 *     rounds to rgb 0 is lifted to (0,0,1) so it is not discarded.
 * Textures that use real black without a colour key lose a lone black texel
 * per 2x2 block in the smaller levels (slightly lighter), which is invisible
 * at the distances those levels are sampled.
 */

#include <stdint.h>

/* Byte offsets in an RGBA8888 texel (R8G8B8A8_UNORM memory order). */
#define C2_MIP_A 3

/* Number of mip levels for a w x h texture, down to 1x1 (Vulkan/SDL3 GPU rule:
 * level n is max(1, w >> n) x max(1, h >> n)). */
static inline int C2MipLevelCount(int w, int h) {
    int m = w > h ? w : h;
    int n = 1;

    while (m > 1) {
        m >>= 1;
        n++;
    }
    return n;
}

/* Non-zero when the texel is a colour-key (rgb 0) or fully transparent texel. */
static inline int C2MipTexelEmpty(const uint8_t* t) {
    return (t[0] | t[1] | t[2]) == 0 || t[C2_MIP_A] == 0;
}

/*
 * Builds the next level from src (sw x sh RGBA8888, tightly packed) into dst,
 * which must hold max(1, sw/2) x max(1, sh/2) texels. Each dst texel covers the
 * src 2x2 block at (2x, 2y); an odd last row/column is clamped, as the GPU's
 * level size rule drops it.
 */
static inline void C2MipDownsampleRGBA(const uint8_t* src, int sw, int sh, uint8_t* dst) {
    int dw = sw > 1 ? sw / 2 : 1;
    int dh = sh > 1 ? sh / 2 : 1;
    int x, y, k, c;

    for (y = 0; y < dh; y++) {
        for (x = 0; x < dw; x++) {
            const uint8_t* t[4];
            int sx0 = 2 * x, sy0 = 2 * y;
            int sx1 = sx0 + 1 < sw ? sx0 + 1 : sw - 1;
            int sy1 = sy0 + 1 < sh ? sy0 + 1 : sh - 1;
            unsigned sum[4] = { 0, 0, 0, 0 };
            unsigned empty_alpha = 0;
            int filled = 0;
            uint8_t* out = dst + ((size_t)y * dw + x) * 4;

            if (sx0 >= sw) sx0 = sw - 1;
            if (sy0 >= sh) sy0 = sh - 1;
            t[0] = src + ((size_t)sy0 * sw + sx0) * 4;
            t[1] = src + ((size_t)sy0 * sw + sx1) * 4;
            t[2] = src + ((size_t)sy1 * sw + sx0) * 4;
            t[3] = src + ((size_t)sy1 * sw + sx1) * 4;

            for (k = 0; k < 4; k++) {
                if (C2MipTexelEmpty(t[k])) {
                    empty_alpha += t[k][C2_MIP_A];
                } else {
                    for (c = 0; c < 4; c++)
                        sum[c] += t[k][c];
                    filled++;
                }
            }
            if (filled < 2) {
                /* Mostly key: stay a key texel with the empty texels' mean alpha. */
                unsigned n = (unsigned)(4 - filled);
                out[0] = out[1] = out[2] = 0;
                out[C2_MIP_A] = (uint8_t)((empty_alpha + n / 2) / n);
                continue;
            }
            for (c = 0; c < 4; c++)
                out[c] = (uint8_t)((sum[c] + (unsigned)filled / 2) / (unsigned)filled);
            if ((out[0] | out[1] | out[2]) == 0)
                out[2] = 1; /* never turn a visible texel into the colour key */
        }
    }
}

#endif /* COMMONREND_MIPGEN_H_ */
