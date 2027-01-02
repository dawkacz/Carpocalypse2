#include "pica_pixels.h"

#include <string.h>

/* The bits of 0..7, spread out to every second bit. */
static const uint8_t g_spread[8] = { 0, 1, 4, 5, 16, 17, 20, 21 };

unsigned C2PicaTexelInTile(unsigned x, unsigned y) {
    return g_spread[x & 7] | ((unsigned)g_spread[y & 7] << 1);
}

int C2PicaTextureSide(int size) {
    int side = C2_PICA_MIN_TEXTURE;

    while (side < size && side < C2_PICA_MAX_TEXTURE) {
        side *= 2;
    }
    return side;
}

int C2PicaLevels(int width, int height) {
    int side = width < height ? width : height;
    int levels = 1;

    while (side > C2_PICA_MIN_TEXTURE) {
        side /= 2;
        levels++;
    }
    return levels;
}

tPica_format C2PicaChooseFormat(const uint8_t* rgba, size_t count, int* pBlended) {
    int cut_out = 0;
    int soft = 0;
    size_t i;

    for (i = 0; i < count && !soft; i++) {
        uint8_t a = rgba[i * 4 + 3];

        cut_out |= a == 0;
        soft = a != 0 && a != 0xFF;
    }
    *pBlended = cut_out || soft;
    return soft ? ePica_rgba4 : cut_out ? ePica_rgba5551 : ePica_rgb565;
}

void C2PicaResize(const uint8_t* src, int sw, int sh, uint8_t* dst, int dw, int dh) {
    int x, y, sx, sy, c;

    if (sw == dw && sh == dh) {
        memmove(dst, src, (size_t)sw * sh * 4);
        return;
    }
    for (y = 0; y < dh; y++) {
        int y0 = y * sh / dh;
        int y1 = (y + 1) * sh / dh;

        if (y1 <= y0) {
            y1 = y0 + 1;
        }
        for (x = 0; x < dw; x++) {
            int x0 = x * sw / dw;
            int x1 = (x + 1) * sw / dw;
            unsigned sum[4] = { 0, 0, 0, 0 };
            unsigned n;

            if (x1 <= x0) {
                x1 = x0 + 1;
            }
            for (sy = y0; sy < y1; sy++) {
                for (sx = x0; sx < x1; sx++) {
                    for (c = 0; c < 4; c++) {
                        sum[c] += src[((size_t)sy * sw + sx) * 4 + c];
                    }
                }
            }
            n = (unsigned)((y1 - y0) * (x1 - x0));
            for (c = 0; c < 4; c++) {
                dst[((size_t)y * dw + x) * 4 + c] = (uint8_t)((sum[c] + n / 2) / n);
            }
        }
    }
}

void C2PicaHalve(const uint8_t* src, int w, int h, uint8_t* dst) {
    int x, y, c, k;

    for (y = 0; y < h / 2; y++) {
        const uint8_t* row = src + (size_t)y * 2 * w * 4;

        for (x = 0; x < w / 2; x++, row += 8, dst += 4) {
            const uint8_t* t[4];
            unsigned alpha;

            t[0] = row;
            t[1] = row + 4;
            t[2] = row + (size_t)w * 4;
            t[3] = t[2] + 4;
            alpha = (unsigned)t[0][3] + t[1][3] + t[2][3] + t[3][3];
            if (alpha == 0 || alpha == 4 * 255) {
                for (c = 0; c < 3; c++) {
                    dst[c] = (uint8_t)(((unsigned)t[0][c] + t[1][c] + t[2][c] + t[3][c] + 2) / 4);
                }
                dst[3] = (uint8_t)(alpha / 4);
                continue;
            }
            {
                uint8_t out[4];

                for (c = 0; c < 3; c++) {
                    unsigned sum = 0;

                    for (k = 0; k < 4; k++) {
                        sum += (unsigned)t[k][c] * t[k][3];
                    }
                    out[c] = (uint8_t)((sum + alpha / 2) / alpha);
                }
                out[3] = (uint8_t)((alpha + 2) / 4);
                memcpy(dst, out, 4);
            }
        }
    }
}

size_t C2PicaLevelBytes(tPica_format format, int w, int h) {
    return (size_t)w * h * (format == ePica_rgba8 ? 4 : 2);
}

void C2PicaTile(const uint8_t* rgba, int w, int h, tPica_format format, void* dst) {
    uint16_t* out16 = dst;
    uint32_t* out32 = dst;
    int tx, ty;
    unsigned x, y;

    for (ty = 0; ty < h; ty += 8) {
        for (tx = 0; tx < w; tx += 8) {
            for (y = 0; y < 8; y++) {
                const uint8_t* p = rgba + ((size_t)(ty + (int)y) * w + tx) * 4;

                for (x = 0; x < 8; x++, p += 4) {
                    unsigned at = C2PicaTexelInTile(x, y);

                    switch (format) {
                    case ePica_rgba8:
                        out32[at] = (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
                        break;
                    case ePica_rgba5551:
                        out16[at] = (uint16_t)((p[0] >> 3) << 11 | (p[1] >> 3) << 6 | (p[2] >> 3) << 1 | p[3] >> 7);
                        break;
                    case ePica_rgb565:
                        out16[at] = (uint16_t)((p[0] >> 3) << 11 | (p[1] >> 2) << 5 | p[2] >> 3);
                        break;
                    case ePica_rgba4:
                        out16[at] = (uint16_t)((p[0] >> 4) << 12 | (p[1] >> 4) << 8 | (p[2] >> 4) << 4 | p[3] >> 4);
                        break;
                    }
                }
            }
            out16 += 64;
            out32 += 64;
        }
    }
}

/* Nonzero when a 16x16 block has nothing but clear pixels. Reads two at a time: this looks at the whole 2D picture in every
 * frame of a race, and nearly all of it is clear. */
static int BlockIsClear(const uint16_t* src, int stride) {
    const uint32_t clear = C2_PICA_KEY | (uint32_t)C2_PICA_KEY << 16;
    int x, y;

    for (y = 0; y < 16; y++, src += stride) {
        uint32_t pair[8];
        uint32_t differs = 0;

        memcpy(pair, src, sizeof(pair));
        for (x = 0; x < 8; x++) {
            differs |= pair[x] ^ clear;
        }
        if (differs != 0) {
            return 0;
        }
    }
    return 1;
}

static uint32_t Expand565(unsigned p) {
    unsigned r = p >> 11, g = p >> 5 & 0x3F, b = p & 0x1F;

    return (uint32_t)(r << 3 | r >> 2) << 24 | (uint32_t)(g << 2 | g >> 4) << 16 | (uint32_t)(b << 3 | b >> 2) << 8 | 0xFF;
}

/* The average of those of 2x2 pixels that are not clear, as a texel: R in the top byte, then G, B, A. */
static uint32_t ShrinkPixels(unsigned a, unsigned b, unsigned c, unsigned d) {
    static const uint8_t alphas[5] = { 0, 64, 128, 191, 255 };
    unsigned p[4];
    unsigned r = 0, g = 0, bl = 0, n = 0;
    int i;

    if (a == b && c == d && a == c) {
        return a == C2_PICA_KEY ? 0 : Expand565(a);
    }
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[3] = d;
    for (i = 0; i < 4; i++) {
        if (p[i] != C2_PICA_KEY) {
            r += p[i] >> 11;
            g += p[i] >> 5 & 0x3F;
            bl += p[i] & 0x1F;
            n++;
        }
    }
    /* n is not 0: four clear pixels are equal. */
    return (uint32_t)(r * 255 / (31 * n)) << 24 | (uint32_t)(g * 255 / (63 * n)) << 16
        | (uint32_t)(bl * 255 / (31 * n)) << 8 | alphas[n];
}

int C2PicaShrinkKeyed(const uint16_t* src, int stride, int width, int height, int x, int y, int w, int h,
    uint32_t* texture, int texture_width, tPica_overlay* state) {
    int filled = 0;
    int tx, ty, tx0, ty0, tx1, ty1;
    unsigned px, py;

    /* Whole tiles inside the picture. */
    tx0 = x < 0 ? 0 : x / 16;
    ty0 = y < 0 ? 0 : y / 16;
    tx1 = (x + w + 15) / 16;
    ty1 = (y + h + 15) / 16;
    if (tx1 > width / 16) {
        tx1 = width / 16;
    }
    if (ty1 > height / 16) {
        ty1 = height / 16;
    }
    if (tx1 > 40) {
        tx1 = 40;
    }
    if (ty1 > 30) {
        ty1 = 30;
    }
    for (ty = ty0; ty < ty1; ty++) {
        for (tx = tx0; tx < tx1; tx++) {
            const uint16_t* block = src + (size_t)ty * 16 * stride + tx * 16;
            uint32_t* tile = texture + (size_t)ty * 8 * texture_width + tx * 64;
            uint8_t* was_filled = &state->filled[ty * 40 + tx];

            if (BlockIsClear(block, stride)) {
                if (*was_filled) {
                    memset(tile, 0, 64 * sizeof(*tile));
                    *was_filled = 0;
                }
                continue;
            }
            *was_filled = 1;
            filled++;
            for (py = 0; py < 8; py++, block += 2 * stride) {
                const uint16_t* below = block + stride;

                for (px = 0; px < 8; px++) {
                    tile[C2PicaTexelInTile(px, py)]
                        = ShrinkPixels(block[px * 2], block[px * 2 + 1], below[px * 2], below[px * 2 + 1]);
                }
            }
        }
    }
    return filled;
}

int C2PicaIsSolid(const uint16_t* src, int stride, int x, int y, int w, int h, uint16_t* pColour) {
    const uint16_t* first = src + (size_t)y * stride + x;
    int col, row;

    if (w <= 0 || h <= 0) {
        return 0;
    }
    for (col = 1; col < w; col++) {
        if (first[col] != first[0]) {
            return 0;
        }
    }
    for (row = 1; row < h; row++) {
        if (memcmp(first, first + (size_t)row * stride, (size_t)w * sizeof(*src)) != 0) {
            return 0;
        }
    }
    *pColour = first[0];
    return 1;
}

/* Cuts a rectangle to a picture. Returns 0 when nothing is left. */
static int CutToPicture(int width, int height, int* x, int* y, int* w, int* h) {
    if (*x < 0) {
        *w += *x;
        *x = 0;
    }
    if (*y < 0) {
        *h += *y;
        *y = 0;
    }
    if (*w > width - *x) {
        *w = width - *x;
    }
    if (*h > height - *y) {
        *h = height - *y;
    }
    return *w > 0 && *h > 0;
}

void C2PicaFill(uint16_t* dst, int stride, int width, int height, int x, int y, int w, int h, uint16_t colour) {
    uint16_t* first;
    int col, row;

    if (!CutToPicture(width, height, &x, &y, &w, &h)) {
        return;
    }
    first = dst + (size_t)y * stride + x;
    for (col = 0; col < w; col++) {
        first[col] = colour;
    }
    /* The C library copies more than one pixel at a time. */
    for (row = 1; row < h; row++) {
        memcpy(first + (size_t)row * stride, first, (size_t)w * sizeof(*dst));
    }
}

void C2PicaDim(uint16_t* dst, int stride, int width, int height, int x, int y, int w, int h) {
    int col, row;

    if (!CutToPicture(width, height, &x, &y, &w, &h)) {
        return;
    }
    for (row = 0; row < h; row++) {
        uint16_t* p = dst + (size_t)(y + row) * stride + x;

        for (col = 0; col < w; col++) {
            if (p[col] != C2_PICA_KEY) {
                p[col] = p[col] >> 1 & 0x7BEF; /* halves every channel and drops the bit that falls into the next one */
            }
        }
    }
}
