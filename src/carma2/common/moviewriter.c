#include "moviewriter.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <zlib.h>

/* Length of the fixed PNG file signature. */
#define PNG_SIGNATURE_SIZE 8
/* Chunk framing: 4-byte length + 4-byte type + 4-byte CRC. */
#define PNG_CHUNK_OVERHEAD 12
/* IHDR payload: width, height, bit depth, colour type, compression, filter, interlace. */
#define PNG_IHDR_SIZE 13

static const unsigned char kPng_signature[PNG_SIGNATURE_SIZE] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n' };

/* Stores pValue as a big-endian 32-bit integer; PNG is big-endian regardless of the host. */
static void PutBE32(unsigned char* pDst, uint32_t pValue) {
    pDst[0] = (unsigned char)(pValue >> 24);
    pDst[1] = (unsigned char)(pValue >> 16);
    pDst[2] = (unsigned char)(pValue >> 8);
    pDst[3] = (unsigned char)pValue;
}

/*
 * Writes one PNG chunk at pDst and returns the number of bytes used (PNG_CHUNK_OVERHEAD + pLength).
 * The CRC covers the type and the payload, as the PNG specification requires.
 */
static size_t PutChunk(unsigned char* pDst, const char pType[4], const unsigned char* pData, size_t pLength) {
    uLong crc;

    PutBE32(pDst, (uint32_t)pLength);
    memcpy(pDst + 4, pType, 4);
    /* The IDAT payload is deflated directly into place, so source and destination may be the same bytes. */
    if (pLength != 0 && pData != pDst + 8) {
        memmove(pDst + 8, pData, pLength);
    }
    crc = crc32(0L, (const Bytef*)(pDst + 4), (uInt)(pLength + 4));
    PutBE32(pDst + 8 + pLength, (uint32_t)crc);
    return PNG_CHUNK_OVERHEAD + pLength;
}

// Widens a 5-bit channel to 8 bits by replicating its high bits into the low ones, so 0 -> 0 and 31 -> 255.
static unsigned char Expand5To8(unsigned int pValue) {
    return (unsigned char)((pValue << 3) | (pValue >> 2));
}

void C2MovieConvert555BEToRGB24(unsigned char* pDst, const uint16_t* pSrc, size_t pPixel_count) {
    size_t i;

    for (i = 0; i < pPixel_count; i++) {
        unsigned int stored;
        unsigned int value;

        stored = pSrc[i];
        /* Swap the two bytes back arithmetically: the buffer holds the byte-swapped 555 value. */
        value = ((stored & 0xff) << 8) | (stored >> 8);
        pDst[3 * i + 0] = Expand5To8((value >> 10) & 0x1f);
        pDst[3 * i + 1] = Expand5To8((value >> 5) & 0x1f);
        pDst[3 * i + 2] = Expand5To8(value & 0x1f);
    }
}

unsigned char* C2MovieEncodePNG(const unsigned char* pRGB24, int pWidth, int pHeight, size_t* pSize) {
    size_t row_bytes;
    size_t raw_size;
    unsigned char* raw;
    unsigned char* png;
    unsigned char ihdr[PNG_IHDR_SIZE];
    uLongf compressed_capacity;
    uLongf compressed_size;
    size_t png_capacity;
    size_t used;
    int y;

    if (pSize != NULL) {
        *pSize = 0;
    }
    if (pRGB24 == NULL || pSize == NULL
            || pWidth <= 0 || pWidth > C2_MOVIE_MAX_DIMENSION
            || pHeight <= 0 || pHeight > C2_MOVIE_MAX_DIMENSION) {
        return NULL;
    }

    /* Every scanline is one filter-type byte (0 = None) followed by the RGB triples. */
    row_bytes = (size_t)pWidth * 3 + 1;
    raw_size = row_bytes * (size_t)pHeight;
    raw = malloc(raw_size);
    if (raw == NULL) {
        return NULL;
    }
    for (y = 0; y < pHeight; y++) {
        raw[(size_t)y * row_bytes] = 0;
        memcpy(raw + (size_t)y * row_bytes + 1, pRGB24 + (size_t)y * (size_t)pWidth * 3, (size_t)pWidth * 3);
    }

    compressed_capacity = compressBound((uLong)raw_size);
    png_capacity = PNG_SIGNATURE_SIZE + (PNG_CHUNK_OVERHEAD + PNG_IHDR_SIZE)
            + (PNG_CHUNK_OVERHEAD + (size_t)compressed_capacity) + PNG_CHUNK_OVERHEAD;
    png = malloc(png_capacity);
    if (png == NULL) {
        free(raw);
        return NULL;
    }

    memcpy(png, kPng_signature, PNG_SIGNATURE_SIZE);
    used = PNG_SIGNATURE_SIZE;
    PutBE32(ihdr, (uint32_t)pWidth);
    PutBE32(ihdr + 4, (uint32_t)pHeight);
    ihdr[8] = 8;  /* bit depth */
    ihdr[9] = 2;  /* colour type: truecolour (RGB) */
    ihdr[10] = 0; /* compression method: deflate */
    ihdr[11] = 0; /* filter method: adaptive filtering with the five standard filters */
    ihdr[12] = 0; /* interlace: none */
    used += PutChunk(png + used, "IHDR", ihdr, PNG_IHDR_SIZE);

    /* Deflate straight into the IDAT payload area (8 bytes past the chunk start), then frame it in place. */
    compressed_size = compressed_capacity;
    if (compress2(png + used + 8, &compressed_size, raw, (uLong)raw_size, Z_BEST_SPEED) != Z_OK) {
        free(raw);
        free(png);
        return NULL;
    }
    free(raw);
    used += PutChunk(png + used, "IDAT", png + used + 8, (size_t)compressed_size);
    used += PutChunk(png + used, "IEND", NULL, 0);

    *pSize = used;
    return png;
}

int C2MovieFormatFramePath(char* pBuffer, size_t pSize, const char* pStem, int pFrame_number) {
    int written;

    if (pBuffer == NULL || pSize == 0) {
        return 1;
    }
    pBuffer[0] = '\0';
    if (pStem == NULL || pFrame_number < 0) {
        return 1;
    }
    written = snprintf(pBuffer, pSize, "%s_%05d.png", pStem, pFrame_number);
    if (written < 0 || (size_t)written >= pSize) {
        pBuffer[0] = '\0';
        return 1;
    }
    return 0;
}

int C2MovieWriter_Open(tC2_movie_writer* pWriter, const char* pStem, int pWidth, int pHeight) {
    char probe[C2_MOVIE_PATH_MAX];

    if (pWriter == NULL) {
        return 1;
    }
    memset(pWriter, 0, sizeof(*pWriter));
    if (pStem == NULL || pStem[0] == '\0'
            || pWidth <= 0 || pWidth > C2_MOVIE_MAX_DIMENSION
            || pHeight <= 0 || pHeight > C2_MOVIE_MAX_DIMENSION) {
        return 1;
    }
    /* Reject a stem that would overflow the frame path buffer now rather than on every frame. */
    if (C2MovieFormatFramePath(probe, sizeof(probe), pStem, 99999) != 0) {
        return 1;
    }
    pWriter->rgb = malloc((size_t)pWidth * (size_t)pHeight * 3);
    if (pWriter->rgb == NULL) {
        return 1;
    }
    strcpy(pWriter->stem, pStem);
    pWriter->width = pWidth;
    pWriter->height = pHeight;
    pWriter->is_open = 1;
    return 0;
}

int C2MovieWriter_WriteFrame555BE(tC2_movie_writer* pWriter, const uint16_t* pPixels) {
    char path[C2_MOVIE_PATH_MAX];
    unsigned char* png;
    size_t png_size;
    FILE* f;
    int ok;

    if (pWriter == NULL || !pWriter->is_open || pPixels == NULL) {
        return 1;
    }
    if (C2MovieFormatFramePath(path, sizeof(path), pWriter->stem, pWriter->frame_count + 1) != 0) {
        return 1;
    }
    C2MovieConvert555BEToRGB24(pWriter->rgb, pPixels, (size_t)pWriter->width * (size_t)pWriter->height);
    png = C2MovieEncodePNG(pWriter->rgb, pWriter->width, pWriter->height, &png_size);
    if (png == NULL) {
        return 1;
    }
    f = fopen(path, "wb");
    if (f == NULL) {
        free(png);
        return 1;
    }
    ok = fwrite(png, 1, png_size, f) == png_size;
    /* fclose can report a deferred write error (full disk), so it counts towards success. */
    ok = (fclose(f) == 0) && ok;
    free(png);
    if (!ok) {
        remove(path);
        return 1;
    }
    pWriter->frame_count++;
    return 0;
}

void C2MovieWriter_Close(tC2_movie_writer* pWriter) {
    if (pWriter == NULL) {
        return;
    }
    free(pWriter->rgb);
    memset(pWriter, 0, sizeof(*pWriter));
}
