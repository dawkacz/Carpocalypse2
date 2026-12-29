#ifndef C3DREND_PICA_PIXELS_H
#define C3DREND_PICA_PIXELS_H

/* Pictures in the form that the graphics chip of the Nintendo 3DS (PICA200) reads: tiles of 8x8 texels, whose texels lie in
 * Z-order. Plain C without the console's headers, so that tests/port/pica_pixels_tests.c runs on a computer. */

#include <stddef.h>
#include <stdint.h>

/* The pixel that means "nothing here, show the 3D" in the game's 2D picture (RGB 565). */
#define C2_PICA_KEY 0xF81Fu

/* The largest side of a texture. The upper screen has 240 lines, so a larger one would only cost memory. */
#define C2_PICA_MAX_TEXTURE 256
/* The smallest side that the chip knows. */
#define C2_PICA_MIN_TEXTURE 8

typedef enum tPica_format {
    ePica_rgba8,
    ePica_rgba5551,
    ePica_rgb565,
    ePica_rgba4
} tPica_format;

/* Where texel (x, y) of a tile is among the tile's 64 texels. x, y: 0..7, y from the top. */
unsigned C2PicaTexelInTile(unsigned x, unsigned y);

/* The side of the texture for a side of a picture: the next power of 2, from C2_PICA_MIN_TEXTURE to C2_PICA_MAX_TEXTURE. */
int C2PicaTextureSide(int size);

/* The number of levels of a texture whose smallest one still has the chip's smallest side. */
int C2PicaLevels(int width, int height);

/* The smallest format that keeps what matters of a picture (R, G, B, A bytes): 16 bits per texel, with as much alpha as the
 * picture has. *pBlended is set when a texel is not opaque. */
tPica_format C2PicaChooseFormat(const uint8_t* rgba, size_t count, int* pBlended);

/* Stretches or shrinks a picture (R, G, B, A bytes) to dw x dh. Shrinking takes the average of what falls together. */
void C2PicaResize(const uint8_t* src, int sw, int sh, uint8_t* dst, int dw, int dh);

/* The next smaller level: the average of every 2x2 texels. Texels with more alpha count more, so that the invisible colour of
 * a clear texel does not make a dark edge. dst may be src. w and h are at least 2. */
void C2PicaHalve(const uint8_t* src, int w, int h, uint8_t* dst);

/* Bytes that a w x h level takes. */
size_t C2PicaLevelBytes(tPica_format format, int w, int h);

/* Writes a picture (R, G, B, A bytes, w and h multiples of 8, top row first) as the texture memory of one level. */
void C2PicaTile(const uint8_t* rgba, int w, int h, tPica_format format, void* dst);

/* Which 8x8 tiles of a picture made by C2PicaShrinkKeyed are clear, so that the many that stay clear cost nothing. */
#define C2_PICA_OVERLAY_TILES (40 * 30)
typedef struct tPica_overlay {
    uint8_t filled[C2_PICA_OVERLAY_TILES];
} tPica_overlay;

/* Halves a rectangle of the game's 2D picture (565, C2_PICA_KEY is clear, 640x480 at most) into a tiled texture with 32 bits
 * per texel, at half its position. Every texel is the average of what is there of 2x2 pixels, and its alpha says how much that
 * is, which keeps small letters readable. The rectangle grows to whole tiles (16 pixels).
 * texture_width: of the texture, a multiple of 8. state: what is in the texture from before, all 1 when that is not known.
 * Returns the number of tiles that are not clear. */
int C2PicaShrinkKeyed(const uint16_t* src, int stride, int width, int height, int x, int y, int w, int h,
    uint32_t* texture, int texture_width, tPica_overlay* state);

/* Nonzero when all pixels of a rectangle are the same; *pColour is that pixel. */
int C2PicaIsSolid(const uint16_t* src, int stride, int x, int y, int w, int h, uint16_t* pColour);

/* Fills a rectangle of a 16 bit picture. The rectangle is cut to the picture. */
void C2PicaFill(uint16_t* dst, int stride, int width, int height, int x, int y, int w, int h, uint16_t colour);

/* Halves the brightness of a rectangle of a 565 picture, but for its clear pixels. The rectangle is cut to the picture. */
void C2PicaDim(uint16_t* dst, int stride, int width, int height, int x, int y, int w, int h);

#endif
