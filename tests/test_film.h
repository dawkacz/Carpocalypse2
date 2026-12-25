#ifndef C2_TESTS_TEST_FILM_H
#define C2_TESTS_TEST_FILM_H

/* Small Smacker films for tests, written the way RAD's tools write them: SMK2 with plain sound.
 *
 * The picture is made of blocks of 4x4 pixels. Each has colour 0, which is black, or colour 1, which is red in frames 0
 * and 1, green in 2 and 3, blue in 4 and 5, and so on: only every second frame brings a palette. TestFilmPixel says which
 * colour a pixel has. All samples of a frame's sound are the same number: 1000 in frame 0, 2000 in frame 1, and so on. */

#include "test_harness.h"

#include <stdio.h>
#include <string.h>

typedef struct tTest_film {
    int width;  /* both a multiple of 4 */
    int height;
    int frames;
    int rate;        /* as in the file: milliseconds for each frame, or when negative -1/100 ms */
    int sample_rate; /* of the sound, 16 bits and one channel; 0: a silent film */
    int samples;     /* for each frame */
} tTest_film;

/* The colour, 0 or 1, of pixel (pX, pY) in frame pFrame, which counts from 0. */
static inline int TestFilmPixel(int pX, int pY, int pFrame) {
    return ((pX / 4 + pY / 4 + pFrame) & 3) != 0;
}

/* Bits, the lowest of each byte first. */
typedef struct tTest_film_bits {
    unsigned char bytes[64];
    int count;
} tTest_film_bits;

static inline void PutFilmBits(tTest_film_bits* pBits, unsigned int pValue, int pCount) {
    for (; pCount > 0; pCount--, pValue >>= 1, pBits->count++) {
        pBits->bytes[pBits->count / 8] |= (unsigned char)((pValue & 1) << (pBits->count % 8));
    }
}

static inline void PutFilmNumber(FILE* pF, unsigned int pValue) {
    int i;

    for (i = 0; i < 4; i++) {
        fputc((int)(pValue >> (8 * i) & 0xff), pF);
    }
}

/* Three of the four code books say nothing (one value, 0). */
static inline void PutEmptyBook(tTest_film_bits* pBits) {
    PutFilmBits(pBits, 1, 1);
    PutFilmBits(pBits, 1 | 0 << 1 | 0 << 2 | 0 << 10, 11); /* low bytes: only 0 */
    PutFilmBits(pBits, 1 | 0 << 1 | 0 << 2 | 0 << 10, 11); /* high bytes: only 0 */
    PutFilmBits(pBits, 0xfff1, 16);
    PutFilmBits(pBits, 0xfff2, 16);
    PutFilmBits(pBits, 0xfff3, 16);
    PutFilmBits(pBits, 0, 1); /* the only value */
    PutFilmBits(pBits, 0, 1);
}

/* The fourth has a block in one colour, 0 for a 0 and 1 for a 1. 3 in the low byte stands for "one block in one colour". */
static inline void PutBlockBook(tTest_film_bits* pBits) {
    PutFilmBits(pBits, 1, 1);
    PutFilmBits(pBits, 1 | 0 << 1 | 3 << 2 | 0 << 10, 11);
    PutFilmBits(pBits, 1 | 1 << 1 | 0 << 2 | 0 << 3 | 0 << 11 | 1 << 12 | 0 << 20, 21); /* high bytes: 0 and 1 */
    PutFilmBits(pBits, 0xfff1, 16);
    PutFilmBits(pBits, 0xfff2, 16);
    PutFilmBits(pBits, 0xfff3, 16);
    PutFilmBits(pBits, 1 | 0 << 1 | 0 << 2 | 0 << 3 | 1 << 4, 5); /* two values: 3 with colour 0, 3 with colour 1 */
    PutFilmBits(pBits, 0, 1);
}

/* Writes the film pFilm as pPath. Returns 1, or fails the test and returns 0. */
static inline int WriteTestFilm(const char* pPath, const tTest_film* pFilm) {
    enum { kPalette = 1, kSound = 2 };
    tTest_film_bits books;
    int picture = pFilm->width * pFilm->height / 16; /* in bits */
    int sound = pFilm->sample_rate != 0 ? 4 + 2 * pFilm->samples : 0;
    int pass, f, i, x, y, bits, size;
    FILE* file = fopen(pPath, "wb");

    if (!ExpectTrue("film written", file != NULL)) {
        return 0;
    }
    memset(&books, 0, sizeof(books));
    PutEmptyBook(&books);
    PutEmptyBook(&books);
    PutEmptyBook(&books);
    PutBlockBook(&books);

    fwrite("SMK2", 1, 4, file);
    PutFilmNumber(file, (unsigned int)pFilm->width);
    PutFilmNumber(file, (unsigned int)pFilm->height);
    PutFilmNumber(file, (unsigned int)pFilm->frames);
    PutFilmNumber(file, (unsigned int)pFilm->rate);
    PutFilmNumber(file, 0);
    for (i = 0; i < 7; i++) {
        PutFilmNumber(file, i == 0 ? (unsigned int)sound : 0); /* the largest piece of each sound track */
    }
    PutFilmNumber(file, (unsigned int)(books.count + 7) / 8);
    for (i = 0; i < 4; i++) {
        PutFilmNumber(file, 4096);
    }
    for (i = 0; i < 7; i++) {
        PutFilmNumber(file, i == 0 && sound != 0 ? 0x60000000u | (unsigned int)pFilm->sample_rate : 0); /* there, 16 bits */
    }
    PutFilmNumber(file, 0);
    /* The sizes of all frames, then what is in them, then the frames. */
    for (pass = 0; pass < 3; pass++) {
        if (pass == 2) {
            fwrite(books.bytes, 1, (size_t)(books.count + 7) / 8, file);
        }
        for (f = 0; f < pFilm->frames; f++) {
            size = (f % 2 == 0 ? 12 : 0) + sound + (picture + 7) / 8;
            if (pass == 0) {
                PutFilmNumber(file, (unsigned int)(size + 3) & ~3u);
                continue;
            }
            if (pass == 1) {
                fputc((f % 2 == 0 ? kPalette : 0) | (sound != 0 ? kSound : 0), file);
                continue;
            }
            if (f % 2 == 0) {
                /* 3 times 4 bytes: colour 0, colour 1, and 128 and 126 colours that stay as they were, black */
                fputc(3, file);
                fwrite("\0\0", 1, 3, file);
                for (i = 0; i < 3; i++) {
                    fputc(f / 2 % 3 == i ? 63 : 0, file);
                }
                fputc(0x80 | 127, file);
                fputc(0x80 | 125, file);
                fwrite("\0\0", 1, 3, file);
            }
            if (sound != 0) {
                PutFilmNumber(file, (unsigned int)sound);
                for (i = 0; i < pFilm->samples; i++) {
                    fputc(1000 * (f + 1) & 0xff, file);
                    fputc(1000 * (f + 1) >> 8 & 0xff, file);
                }
            }
            for (bits = 0, i = 0, y = 0; y < pFilm->height; y += 4) {
                for (x = 0; x < pFilm->width; x += 4) {
                    bits |= TestFilmPixel(x, y, f) << i;
                    if (++i == 8) {
                        fputc(bits, file);
                        bits = i = 0;
                    }
                }
            }
            if (i != 0) {
                fputc(bits, file);
            }
            for (; size % 4 != 0; size++) {
                fputc(0, file);
            }
        }
    }
    return ExpectTrue("film complete", fclose(file) == 0);
}

#endif
