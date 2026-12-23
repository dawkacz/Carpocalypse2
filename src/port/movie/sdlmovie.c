#include "sdlmovie.h"

#include <stdlib.h>
#include <string.h>

/* Longest run the Animation codec can code: opcode -128. */
#define RLE_MAX_RUN 128
/* Longest literal the Animation codec can code: opcode 127. */
#define RLE_MAX_LITERAL 127
/* Longest skip one skip byte can code: the byte stores the skip + 1. */
#define RLE_MAX_SKIP 254

void C2SdlMovie_DefaultSettings(tC2_movie_settings* pSettings) {
    if (pSettings == NULL) {
        return;
    }
    pSettings->codec = C2_MOVIE_CODEC_ANIMATION;
    pSettings->keyframe_interval = C2_MOVIE_KEYFRAME_INTERVAL;
    pSettings->timescale = C2_MOVIE_TIMESCALE;
    pSettings->frame_duration = C2_MOVIE_FRAME_DURATION;
    pSettings->quality = 0x200; /* codecNormalQuality, the original's spatial and temporal quality */
    pSettings->mac_time = 0;
}

uint32_t C2SdlMovie_CodecForCompressor(uint32_t pQuickTime_code) {
    return pQuickTime_code == C2_MOVIE_CODEC_RAW ? C2_MOVIE_CODEC_RAW : C2_MOVIE_CODEC_ANIMATION;
}

size_t C2SdlMovie_AnimationFrameBound(int pWidth, int pHeight) {
    if (pWidth <= 0 || pWidth > C2_MOVIE_MAX_DIMENSION || pHeight <= 0 || pHeight > C2_MOVIE_MAX_DIMENSION) {
        return 0;
    }
    /* Every opcode covers its pixels with at most 3 bytes per pixel (a 1-pixel literal); runs and skips cost
     * less. Each line adds its skip byte and the 0xFF terminator; the sample adds size, band header and the
     * final 0. Long skips cost 2 bytes per 254 pixels, well inside the slack. */
    return (size_t)pHeight * ((size_t)pWidth * 3 + 4) + 32;
}

static uint8_t* PutPixel(uint8_t* pDst, uint16_t pValue) {
    pDst[0] = (uint8_t)(pValue >> 8);
    pDst[1] = (uint8_t)pValue;
    return pDst + 2;
}

/* Number of pixels from pX on that equal the reference frame (0 for a key frame). */
static int CountUnchanged(const uint16_t* pCurrent, const uint16_t* pPrevious, int pX, int pWidth) {
    int n = 0;

    if (pPrevious == NULL) {
        return 0;
    }
    while (pX + n < pWidth && pCurrent[pX + n] == pPrevious[pX + n]) {
        n++;
    }
    return n;
}

/* Emits pSkip pixels as `0, skip + 1` opcodes (each skips at most RLE_MAX_SKIP pixels). */
static uint8_t* PutSkips(uint8_t* pDst, int pSkip) {
    while (pSkip > 0) {
        int n = pSkip > RLE_MAX_SKIP ? RLE_MAX_SKIP : pSkip;

        *pDst++ = 0;
        *pDst++ = (uint8_t)(n + 1);
        pSkip -= n;
    }
    return pDst;
}

/*
 * Codes one line of the Animation codec. The line starts with a skip byte (pixels to leave untouched + 1) and is
 * followed by opcodes: 1..127 = that many literal pixels, -2..-128 = one pixel repeated that many times, 0 = a
 * further skip byte follows, and -1 (0xFF) ends the line. -1 being the terminator is why runs start at 2.
 *
 * Greedy coder: unchanged spans of 2+ pixels are skipped (a lone unchanged pixel costs no more inside a literal),
 * runs of 2+ equal pixels are run-coded, everything else goes into literals. Trailing unchanged pixels need no
 * opcode at all: the decoder keeps the previous frame's content past the terminator.
 */
static uint8_t* EncodeAnimationLine(uint8_t* pDst, const uint16_t* pCurrent, const uint16_t* pPrevious, int pWidth) {
    int x;
    int skip;
    int n;

    skip = CountUnchanged(pCurrent, pPrevious, 0, pWidth);
    if (skip == pWidth) {
        *pDst++ = 1;
        *pDst++ = 0xff;
        return pDst;
    }
    n = skip > RLE_MAX_SKIP ? RLE_MAX_SKIP : skip;
    *pDst++ = (uint8_t)(n + 1);
    pDst = PutSkips(pDst, skip - n);
    x = skip;

    while (x < pWidth) {
        int run;

        skip = CountUnchanged(pCurrent, pPrevious, x, pWidth);
        if (x + skip == pWidth) {
            break;
        }
        if (skip >= 2) {
            pDst = PutSkips(pDst, skip);
            x += skip;
            continue;
        }
        run = 1;
        while (x + run < pWidth && run < RLE_MAX_RUN && pCurrent[x + run] == pCurrent[x]) {
            run++;
        }
        if (run >= 2) {
            *pDst++ = (uint8_t)(256 - run);
            pDst = PutPixel(pDst, pCurrent[x]);
            x += run;
        } else {
            uint8_t* count = pDst++;
            int literal = 0;

            /* x itself starts no run (run == 1); stop before the next run or skippable span. */
            do {
                pDst = PutPixel(pDst, pCurrent[x]);
                literal++;
                x++;
            } while (x < pWidth && literal < RLE_MAX_LITERAL
                && !(x + 1 < pWidth && pCurrent[x + 1] == pCurrent[x])
                && CountUnchanged(pCurrent, pPrevious, x, pWidth) < 2);
            *count = (uint8_t)literal;
        }
    }
    *pDst++ = 0xff;
    return pDst;
}

static uint8_t* PutBE16(uint8_t* pDst, unsigned pValue) {
    pDst[0] = (uint8_t)(pValue >> 8);
    pDst[1] = (uint8_t)pValue;
    return pDst + 2;
}

size_t C2SdlMovie_EncodeAnimationFrame(uint8_t* pDst, size_t pCapacity, const uint16_t* pCurrent,
    const uint16_t* pPrevious, int pWidth, int pHeight) {
    size_t bound;
    size_t line_size;
    size_t size;
    int first;
    int last;
    int y;
    uint8_t* p;

    bound = C2SdlMovie_AnimationFrameBound(pWidth, pHeight);
    if (pDst == NULL || pCurrent == NULL || bound == 0 || pCapacity < bound) {
        return 0;
    }
    line_size = (size_t)pWidth * sizeof(uint16_t);
    first = 0;
    last = pHeight - 1;
    if (pPrevious != NULL) {
        while (first < pHeight
            && memcmp(pCurrent + (size_t)first * pWidth, pPrevious + (size_t)first * pWidth, line_size) == 0) {
            first++;
        }
        if (first == pHeight) {
            /* Nothing changed: code a one-line band that skips the whole line. */
            first = 0;
            last = 0;
        } else {
            while (memcmp(pCurrent + (size_t)last * pWidth, pPrevious + (size_t)last * pWidth, line_size) == 0) {
                last--;
            }
        }
    }

    p = pDst + 4; /* chunk size, patched below */
    if (pPrevious == NULL) {
        p = PutBE16(p, 0x0000);
    } else {
        /* Header flag 8: a band of lines follows (start line, unused, line count, unused). */
        p = PutBE16(p, 0x0008);
        p = PutBE16(p, (unsigned)first);
        p = PutBE16(p, 0);
        p = PutBE16(p, (unsigned)(last - first + 1));
        p = PutBE16(p, 0);
    }
    for (y = first; y <= last; y++) {
        p = EncodeAnimationLine(p, pCurrent + (size_t)y * pWidth,
            pPrevious != NULL ? pPrevious + (size_t)y * pWidth : NULL, pWidth);
    }
    *p++ = 0; /* a skip byte of 0 ends the frame */

    size = (size_t)(p - pDst);
    pDst[0] = (uint8_t)(size >> 24);
    pDst[1] = (uint8_t)(size >> 16);
    pDst[2] = (uint8_t)(size >> 8);
    pDst[3] = (uint8_t)size;
    return size;
}

#ifdef C2_HAVE_SDL3_MOVIE

#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_time.h>
#include <SDL3/SDL_timer.h>

/* Builds a FourCC from its four characters, first character in the most significant byte. */
#define FOURCC(A, B, C, D) (((uint32_t)(A) << 24) | ((uint32_t)(B) << 16) | ((uint32_t)(C) << 8) | (uint32_t)(D))

/* Size of the leading `ftyp` atom: header, major brand, minor version, one compatible brand. */
#define FTYP_SIZE 20
/* Size of the `wide` placeholder that a 64-bit `mdat` header absorbs when the media data passes 4 GiB. */
#define WIDE_SIZE 8
/* Size of a plain atom header (32-bit size + type). */
#define ATOM_HEADER_SIZE 8
/* Deepest atom nesting in the movie header: moov/trak/mdia/minf/stbl/stsd. */
#define MAX_ATOM_DEPTH 8

struct tC2_sdl_movie {
    SDL_IOStream* io;          /* output stream; NULL until the first frame for path-based movies */
    int close_io;              /* non-zero when Close must close io */
    char path[C2_MOVIE_PATH_MAX]; /* file to create on the first frame (empty for stream-based movies) */
    int width;                 /* frame width in pixels */
    int height;                /* frame height in pixels */
    tC2_movie_settings settings;
    int started;               /* non-zero once the file header has been written */
    Sint64 mdat_header_pos;    /* stream offset of the `wide` atom that precedes the `mdat` header */
    Sint64 mdat_data_pos;      /* stream offset of the first media byte */
    int frame_count;           /* frames written (and recorded in the sample tables) */
    int frames_since_key;      /* frames written since the last key frame; at keyframe_interval the next is key */
    int force_key;             /* non-zero when the next frame must be a key frame (first frame, RequestKeyFrame) */
    int capacity;              /* allocated entries of the sample tables */
    Uint64* sample_offsets;    /* stream offset of each sample (one sample per chunk) */
    Uint32* sample_sizes;      /* byte size of each sample */
    Uint8* sample_is_key;      /* non-zero for sync samples */
    uint16_t* current;         /* frame being encoded, as host-order xRGB1555 */
    uint16_t* previous;        /* previously encoded frame, the reference of Animation delta frames */
    uint8_t* sample;           /* encoded sample buffer */
    size_t sample_capacity;    /* bytes allocated for sample */
};

/*
 * Big-endian atom writer on top of an SDL_IOStream. Sizes are written as placeholders by BeginAtom and patched by
 * EndAtom (seek back, write, seek forward), so the sizes of nested atoms never have to be computed up front.
 * Any failed SDL call clears `ok`; later calls still run but the result is reported as a failure.
 */
typedef struct tAtom_writer {
    SDL_IOStream* io;
    int ok;
    int depth;
    Sint64 start[MAX_ATOM_DEPTH];
} tAtom_writer;

static void Put8(tAtom_writer* pW, Uint8 pValue) {
    pW->ok = SDL_WriteU8(pW->io, pValue) && pW->ok;
}

static void Put16(tAtom_writer* pW, Uint16 pValue) {
    pW->ok = SDL_WriteU16BE(pW->io, pValue) && pW->ok;
}

static void Put32(tAtom_writer* pW, Uint32 pValue) {
    pW->ok = SDL_WriteU32BE(pW->io, pValue) && pW->ok;
}

static void Put64(tAtom_writer* pW, Uint64 pValue) {
    pW->ok = SDL_WriteU64BE(pW->io, pValue) && pW->ok;
}

static void PutZeros(tAtom_writer* pW, size_t pCount) {
    while (pCount-- != 0) {
        Put8(pW, 0);
    }
}

/* Writes a QuickTime Pascal string (length byte + characters) in exactly pField_size bytes when pField_size is
 * non-zero (zero-padded, as in the sample description's compressor name), or in 1 + length bytes otherwise. */
static void PutPascal(tAtom_writer* pW, const char* pText, size_t pField_size) {
    size_t length = strlen(pText);

    if (pField_size != 0 && length > pField_size - 1) {
        length = pField_size - 1;
    }
    Put8(pW, (Uint8)length);
    pW->ok = SDL_WriteIO(pW->io, pText, length) == length && pW->ok;
    if (pField_size != 0) {
        PutZeros(pW, pField_size - 1 - length);
    }
}

/* The identity transformation matrix of mvhd and tkhd: fixed-point 16.16 a, b, c, d, tx, ty and 2.30 u, v, w. */
static void PutIdentityMatrix(tAtom_writer* pW) {
    Put32(pW, 0x00010000);
    Put32(pW, 0);
    Put32(pW, 0);
    Put32(pW, 0);
    Put32(pW, 0x00010000);
    Put32(pW, 0);
    Put32(pW, 0);
    Put32(pW, 0);
    Put32(pW, 0x40000000);
}

static void BeginAtom(tAtom_writer* pW, Uint32 pType) {
    Sint64 here = SDL_TellIO(pW->io);

    if (here < 0 || pW->depth >= MAX_ATOM_DEPTH) {
        pW->ok = 0;
        return;
    }
    pW->start[pW->depth++] = here;
    Put32(pW, 0);
    Put32(pW, pType);
}

/* Opens a "full" atom: an atom whose payload starts with a version byte and 24 bits of flags. */
static void BeginFullAtom(tAtom_writer* pW, Uint32 pType, Uint32 pVersion_and_flags) {
    BeginAtom(pW, pType);
    Put32(pW, pVersion_and_flags);
}

static void EndAtom(tAtom_writer* pW) {
    Sint64 end;
    Sint64 start;

    if (pW->depth <= 0) {
        pW->ok = 0;
        return;
    }
    start = pW->start[--pW->depth];
    end = SDL_TellIO(pW->io);
    /* Header atoms stay far below 4 GiB (the sample tables hold at most 20 bytes per frame). */
    if (end < start || end - start > 0xffffffff) {
        pW->ok = 0;
        return;
    }
    if (SDL_SeekIO(pW->io, start, SDL_IO_SEEK_SET) != start) {
        pW->ok = 0;
        return;
    }
    Put32(pW, (Uint32)(end - start));
    if (SDL_SeekIO(pW->io, end, SDL_IO_SEEK_SET) != end) {
        pW->ok = 0;
    }
}

uint32_t C2SdlMovie_CurrentMacTime(void) {
    SDL_Time now;

    if (!SDL_GetCurrentTime(&now)) {
        return 0;
    }
    /* SDL_Time is nanoseconds since the Unix epoch; version-0 atoms hold 32-bit seconds since 1904 (wraps 2040). */
    return (uint32_t)(SDL_NS_TO_SECONDS(now) + C2_MOVIE_MAC_EPOCH_OFFSET);
}

static int ValidSettings(const tC2_movie_settings* pSettings) {
    return (pSettings->codec == C2_MOVIE_CODEC_ANIMATION || pSettings->codec == C2_MOVIE_CODEC_RAW)
        && pSettings->keyframe_interval >= 1
        && pSettings->timescale != 0
        && pSettings->frame_duration != 0;
}

/* Allocates a movie and its frame buffers; the output stream is attached by the caller. */
static tC2_sdl_movie* AllocateMovie(int pWidth, int pHeight, const tC2_movie_settings* pSettings) {
    tC2_sdl_movie* movie;
    tC2_movie_settings defaults;
    size_t pixels;

    if (pSettings == NULL) {
        C2SdlMovie_DefaultSettings(&defaults);
        pSettings = &defaults;
    }
    if (pWidth <= 0 || pWidth > C2_MOVIE_MAX_DIMENSION || pHeight <= 0 || pHeight > C2_MOVIE_MAX_DIMENSION
            || !ValidSettings(pSettings)) {
        return NULL;
    }
    movie = calloc(1, sizeof(*movie));
    if (movie == NULL) {
        return NULL;
    }
    movie->width = pWidth;
    movie->height = pHeight;
    movie->settings = *pSettings;
    movie->force_key = 1;
    pixels = (size_t)pWidth * (size_t)pHeight;
    movie->current = malloc(pixels * sizeof(uint16_t));
    if (pSettings->codec == C2_MOVIE_CODEC_ANIMATION) {
        movie->previous = malloc(pixels * sizeof(uint16_t));
        movie->sample_capacity = C2SdlMovie_AnimationFrameBound(pWidth, pHeight);
    } else {
        movie->sample_capacity = pixels * 2;
    }
    movie->sample = malloc(movie->sample_capacity);
    if (movie->current == NULL || movie->sample == NULL
            || (pSettings->codec == C2_MOVIE_CODEC_ANIMATION && movie->previous == NULL)) {
        C2SdlMovie_Close(movie);
        return NULL;
    }
    return movie;
}

tC2_sdl_movie* C2SdlMovie_Open(const char* pPath, int pWidth, int pHeight, const tC2_movie_settings* pSettings) {
    tC2_sdl_movie* movie;

    if (pPath == NULL || pPath[0] == '\0' || strlen(pPath) >= C2_MOVIE_PATH_MAX) {
        return NULL;
    }
    movie = AllocateMovie(pWidth, pHeight, pSettings);
    if (movie == NULL) {
        return NULL;
    }
    strcpy(movie->path, pPath);
    movie->close_io = 1;
    return movie;
}

tC2_sdl_movie* C2SdlMovie_OpenIO(SDL_IOStream* pIO, int pClose_io, int pWidth, int pHeight,
    const tC2_movie_settings* pSettings) {
    tC2_sdl_movie* movie;

    if (pIO == NULL) {
        return NULL;
    }
    movie = AllocateMovie(pWidth, pHeight, pSettings);
    if (movie == NULL) {
        if (pClose_io) {
            SDL_CloseIO(pIO);
        }
        return NULL;
    }
    movie->io = pIO;
    movie->close_io = pClose_io != 0;
    return movie;
}

int C2SdlMovie_FrameCount(const tC2_sdl_movie* pMovie) {
    return pMovie != NULL ? pMovie->frame_count : 0;
}

void C2SdlMovie_RequestKeyFrame(tC2_sdl_movie* pMovie) {
    if (pMovie != NULL) {
        pMovie->force_key = 1;
    }
}

/* Creates the file if needed and writes `ftyp`, the `wide` placeholder and an `mdat` header whose size is
 * patched on close. Returns non-zero on success. */
static int StartFile(tC2_sdl_movie* pMovie) {
    tAtom_writer w;

    if (pMovie->io == NULL) {
        pMovie->io = SDL_IOFromFile(pMovie->path, "wb");
        if (pMovie->io == NULL) {
            return 0;
        }
    }
    w.io = pMovie->io;
    w.ok = 1;
    w.depth = 0;
    pMovie->mdat_header_pos = SDL_TellIO(w.io);
    if (pMovie->mdat_header_pos < 0) {
        return 0;
    }
    Put32(&w, FTYP_SIZE);
    Put32(&w, FOURCC('f', 't', 'y', 'p'));
    Put32(&w, FOURCC('q', 't', ' ', ' ')); /* major brand: QuickTime */
    Put32(&w, 0x20050300);                 /* minor version: the QuickTime spec revision ffmpeg also writes */
    Put32(&w, FOURCC('q', 't', ' ', ' '));
    pMovie->mdat_header_pos += FTYP_SIZE;
    Put32(&w, WIDE_SIZE);
    Put32(&w, FOURCC('w', 'i', 'd', 'e'));
    Put32(&w, 0); /* mdat size, patched on close */
    Put32(&w, FOURCC('m', 'd', 'a', 't'));
    pMovie->mdat_data_pos = pMovie->mdat_header_pos + WIDE_SIZE + ATOM_HEADER_SIZE;
    if (!w.ok) {
        return 0;
    }
    pMovie->started = 1;
    return 1;
}

/* Makes room for at least one more entry in the sample tables. Returns non-zero on success. */
static int GrowSampleTables(tC2_sdl_movie* pMovie) {
    int capacity;
    Uint64* offsets;
    Uint32* sizes;
    Uint8* keys;

    if (pMovie->frame_count < pMovie->capacity) {
        return 1;
    }
    if (pMovie->capacity > 0x3fffffff / 2) {
        return 0;
    }
    capacity = pMovie->capacity != 0 ? pMovie->capacity * 2 : 256;
    offsets = realloc(pMovie->sample_offsets, (size_t)capacity * sizeof(*offsets));
    if (offsets == NULL) {
        return 0;
    }
    pMovie->sample_offsets = offsets;
    sizes = realloc(pMovie->sample_sizes, (size_t)capacity * sizeof(*sizes));
    if (sizes == NULL) {
        return 0;
    }
    pMovie->sample_sizes = sizes;
    keys = realloc(pMovie->sample_is_key, (size_t)capacity * sizeof(*keys));
    if (keys == NULL) {
        return 0;
    }
    pMovie->sample_is_key = keys;
    pMovie->capacity = capacity;
    return 1;
}

int C2SdlMovie_WriteFrame555BE(tC2_sdl_movie* pMovie, const uint16_t* pPixels) {
    size_t pixels;
    size_t i;
    size_t size;
    int key;
    Sint64 offset;

    if (pMovie == NULL || pPixels == NULL) {
        return 1;
    }
    if (!pMovie->started && !StartFile(pMovie)) {
        return 1;
    }
    if (!GrowSampleTables(pMovie)) {
        return 1;
    }

    pixels = (size_t)pMovie->width * (size_t)pMovie->height;
    key = 1;
    if (pMovie->settings.codec == C2_MOVIE_CODEC_RAW) {
        for (i = 0; i < pixels; i++) {
            unsigned stored = pPixels[i];

            /* The stored value is already the big-endian pair: its high byte is the first byte on disk. */
            pMovie->sample[2 * i + 0] = (uint8_t)(stored & 0xff);
            pMovie->sample[2 * i + 1] = (uint8_t)(stored >> 8);
        }
        size = pixels * 2;
    } else {
        for (i = 0; i < pixels; i++) {
            unsigned stored = pPixels[i];

            pMovie->current[i] = (uint16_t)(((stored & 0xff) << 8) | (stored >> 8));
        }
        key = pMovie->force_key || pMovie->frames_since_key >= pMovie->settings.keyframe_interval;
        size = C2SdlMovie_EncodeAnimationFrame(pMovie->sample, pMovie->sample_capacity, pMovie->current,
            key ? NULL : pMovie->previous, pMovie->width, pMovie->height);
        if (size == 0) {
            return 1;
        }
    }

    offset = SDL_TellIO(pMovie->io);
    if (offset < 0) {
        return 1;
    }
    if (SDL_WriteIO(pMovie->io, pMovie->sample, size) != size) {
        /* Rewind so a later frame or the moov atom overwrites the partial sample. */
        SDL_SeekIO(pMovie->io, offset, SDL_IO_SEEK_SET);
        return 1;
    }
    if (pMovie->settings.codec == C2_MOVIE_CODEC_ANIMATION) {
        uint16_t* swap = pMovie->previous;

        pMovie->previous = pMovie->current;
        pMovie->current = swap;
        pMovie->force_key = 0;
        pMovie->frames_since_key = key ? 1 : pMovie->frames_since_key + 1;
    }
    pMovie->sample_offsets[pMovie->frame_count] = (Uint64)offset;
    pMovie->sample_sizes[pMovie->frame_count] = (Uint32)size;
    pMovie->sample_is_key[pMovie->frame_count] = (Uint8)key;
    pMovie->frame_count++;
    return 0;
}

/* Writes a handler reference atom (`hdlr`): component type, subtype and a Pascal-string component name. */
static void PutHandler(tAtom_writer* pW, Uint32 pComponent_type, Uint32 pSubtype, const char* pName) {
    BeginFullAtom(pW, FOURCC('h', 'd', 'l', 'r'), 0);
    Put32(pW, pComponent_type);
    Put32(pW, pSubtype);
    Put32(pW, 0); /* component manufacturer */
    Put32(pW, 0); /* component flags */
    Put32(pW, 0); /* component flags mask */
    PutPascal(pW, pName, 0);
    EndAtom(pW);
}

/* Writes the sample table (`stbl`): description, timing, sync samples, chunking, sizes and offsets. */
static void PutSampleTable(tAtom_writer* pW, const tC2_sdl_movie* pMovie) {
    int animation;
    int all_key;
    int use_co64;
    int i;

    animation = pMovie->settings.codec == C2_MOVIE_CODEC_ANIMATION;
    all_key = 1;
    use_co64 = 0;
    for (i = 0; i < pMovie->frame_count; i++) {
        all_key = all_key && pMovie->sample_is_key[i];
        use_co64 = use_co64 || pMovie->sample_offsets[i] > 0xffffffffu;
    }

    BeginAtom(pW, FOURCC('s', 't', 'b', 'l'));

    BeginFullAtom(pW, FOURCC('s', 't', 's', 'd'), 0);
    Put32(pW, 1);
    BeginAtom(pW, pMovie->settings.codec);
    PutZeros(pW, 6);                             /* reserved */
    Put16(pW, 1);                                /* data reference index */
    Put16(pW, 0);                                /* version */
    Put16(pW, 0);                                /* revision level */
    Put32(pW, 0);                                /* vendor */
    Put32(pW, pMovie->settings.quality);         /* temporal quality */
    Put32(pW, pMovie->settings.quality);         /* spatial quality */
    Put16(pW, (Uint16)pMovie->width);
    Put16(pW, (Uint16)pMovie->height);
    Put32(pW, 0x00480000);                       /* 72 dpi horizontal */
    Put32(pW, 0x00480000);                       /* 72 dpi vertical */
    Put32(pW, 0);                                /* data size */
    Put16(pW, 1);                                /* frames per sample */
    PutPascal(pW, animation ? "Animation" : "None", 32);
    Put16(pW, 16);                               /* depth: 16-bit RGB555 */
    Put16(pW, 0xffff);                           /* color table ID -1: no color table */
    EndAtom(pW);
    EndAtom(pW);

    BeginFullAtom(pW, FOURCC('s', 't', 't', 's'), 0);
    Put32(pW, 1);
    Put32(pW, (Uint32)pMovie->frame_count);
    Put32(pW, pMovie->settings.frame_duration);
    EndAtom(pW);

    /* Without `stss` every sample is a sync sample. */
    if (!all_key) {
        int key_count = 0;

        for (i = 0; i < pMovie->frame_count; i++) {
            key_count += pMovie->sample_is_key[i] != 0;
        }
        BeginFullAtom(pW, FOURCC('s', 't', 's', 's'), 0);
        Put32(pW, (Uint32)key_count);
        for (i = 0; i < pMovie->frame_count; i++) {
            if (pMovie->sample_is_key[i]) {
                Put32(pW, (Uint32)i + 1);
            }
        }
        EndAtom(pW);
    }

    /* One sample per chunk: every frame is written as soon as it is captured. */
    BeginFullAtom(pW, FOURCC('s', 't', 's', 'c'), 0);
    Put32(pW, 1);
    Put32(pW, 1); /* first chunk */
    Put32(pW, 1); /* samples per chunk */
    Put32(pW, 1); /* sample description ID */
    EndAtom(pW);

    BeginFullAtom(pW, FOURCC('s', 't', 's', 'z'), 0);
    Put32(pW, 0); /* sizes vary: one entry per sample follows */
    Put32(pW, (Uint32)pMovie->frame_count);
    for (i = 0; i < pMovie->frame_count; i++) {
        Put32(pW, pMovie->sample_sizes[i]);
    }
    EndAtom(pW);

    BeginFullAtom(pW, use_co64 ? FOURCC('c', 'o', '6', '4') : FOURCC('s', 't', 'c', 'o'), 0);
    Put32(pW, (Uint32)pMovie->frame_count);
    for (i = 0; i < pMovie->frame_count; i++) {
        if (use_co64) {
            Put64(pW, pMovie->sample_offsets[i]);
        } else {
            Put32(pW, (Uint32)pMovie->sample_offsets[i]);
        }
    }
    EndAtom(pW);

    EndAtom(pW); /* stbl */
}

/* Writes the movie header atom (`moov`) at the current stream position. */
static void PutMovieHeader(tAtom_writer* pW, const tC2_sdl_movie* pMovie) {
    Uint32 time;
    Uint32 duration;
    Uint64 total;

    time = pMovie->settings.mac_time;
    total = (Uint64)pMovie->frame_count * pMovie->settings.frame_duration;
    duration = total > 0xffffffffu ? 0xffffffffu : (Uint32)total;

    BeginAtom(pW, FOURCC('m', 'o', 'o', 'v'));

    BeginFullAtom(pW, FOURCC('m', 'v', 'h', 'd'), 0);
    Put32(pW, time);                      /* creation time */
    Put32(pW, time);                      /* modification time */
    Put32(pW, pMovie->settings.timescale);
    Put32(pW, duration);
    Put32(pW, 0x00010000);                /* preferred rate 1.0 */
    Put16(pW, 0x0100);                    /* preferred volume 1.0 */
    PutZeros(pW, 10);                     /* reserved */
    PutIdentityMatrix(pW);
    PutZeros(pW, 6 * 4);                  /* preview, poster, selection and current times */
    Put32(pW, 2);                         /* next track ID */
    EndAtom(pW);

    BeginAtom(pW, FOURCC('t', 'r', 'a', 'k'));

    /* Flags 0xf: track enabled, in movie, in preview, in poster. */
    BeginFullAtom(pW, FOURCC('t', 'k', 'h', 'd'), 0x0000000f);
    Put32(pW, time);
    Put32(pW, time);
    Put32(pW, 1);                         /* track ID */
    Put32(pW, 0);                         /* reserved */
    Put32(pW, duration);
    PutZeros(pW, 8);                      /* reserved */
    Put16(pW, 0);                         /* layer */
    Put16(pW, 0);                         /* alternate group */
    Put16(pW, 0);                         /* volume: a video track has none */
    Put16(pW, 0);                         /* reserved */
    PutIdentityMatrix(pW);
    Put32(pW, (Uint32)pMovie->width << 16);  /* 16.16 fixed point */
    Put32(pW, (Uint32)pMovie->height << 16);
    EndAtom(pW);

    BeginAtom(pW, FOURCC('m', 'd', 'i', 'a'));

    BeginFullAtom(pW, FOURCC('m', 'd', 'h', 'd'), 0);
    Put32(pW, time);
    Put32(pW, time);
    Put32(pW, pMovie->settings.timescale);
    Put32(pW, duration);
    Put16(pW, 0);                         /* language: English (Macintosh code 0) */
    Put16(pW, 0);                         /* quality */
    EndAtom(pW);

    PutHandler(pW, FOURCC('m', 'h', 'l', 'r'), FOURCC('v', 'i', 'd', 'e'), "VideoHandler");

    BeginAtom(pW, FOURCC('m', 'i', 'n', 'f'));

    /* Flags 1 (no lean ahead); graphics mode ditherCopy (0x40) with the default opcolor. */
    BeginFullAtom(pW, FOURCC('v', 'm', 'h', 'd'), 0x00000001);
    Put16(pW, 0x0040);
    Put16(pW, 0x8000);
    Put16(pW, 0x8000);
    Put16(pW, 0x8000);
    EndAtom(pW);

    PutHandler(pW, FOURCC('d', 'h', 'l', 'r'), FOURCC('a', 'l', 'i', 's'), "DataHandler");

    BeginAtom(pW, FOURCC('d', 'i', 'n', 'f'));
    BeginFullAtom(pW, FOURCC('d', 'r', 'e', 'f'), 0);
    Put32(pW, 1);
    /* Flag 1: the media data is in this file. */
    BeginFullAtom(pW, FOURCC('a', 'l', 'i', 's'), 0x00000001);
    EndAtom(pW);
    EndAtom(pW);
    EndAtom(pW);

    PutSampleTable(pW, pMovie);

    EndAtom(pW); /* minf */
    EndAtom(pW); /* mdia */
    EndAtom(pW); /* trak */
    EndAtom(pW); /* moov */
}

/* Patches the mdat size and appends the movie header. Returns non-zero on success. */
static int FinishFile(tC2_sdl_movie* pMovie) {
    tAtom_writer w;
    Sint64 end;
    Uint64 payload;

    w.io = pMovie->io;
    w.ok = 1;
    w.depth = 0;
    end = SDL_TellIO(w.io);
    if (end < pMovie->mdat_data_pos) {
        return 0;
    }
    payload = (Uint64)(end - pMovie->mdat_data_pos);
    if (payload + ATOM_HEADER_SIZE <= 0xffffffffu) {
        if (SDL_SeekIO(w.io, pMovie->mdat_header_pos + WIDE_SIZE, SDL_IO_SEEK_SET) < 0) {
            return 0;
        }
        Put32(&w, (Uint32)(payload + ATOM_HEADER_SIZE));
        Put32(&w, FOURCC('m', 'd', 'a', 't'));
    } else {
        /* Past 4 GiB the 16-byte extended header (size 1, type, 64-bit size) replaces `wide` + `mdat`. */
        if (SDL_SeekIO(w.io, pMovie->mdat_header_pos, SDL_IO_SEEK_SET) < 0) {
            return 0;
        }
        Put32(&w, 1);
        Put32(&w, FOURCC('m', 'd', 'a', 't'));
        Put64(&w, payload + WIDE_SIZE + ATOM_HEADER_SIZE);
    }
    if (SDL_SeekIO(w.io, end, SDL_IO_SEEK_SET) != end) {
        return 0;
    }
    PutMovieHeader(&w, pMovie);
    return w.ok && SDL_FlushIO(w.io);
}

int C2SdlMovie_Close(tC2_sdl_movie* pMovie) {
    int ok;

    if (pMovie == NULL) {
        return 0;
    }
    ok = 1;
    if (pMovie->started) {
        ok = FinishFile(pMovie);
    }
    if (pMovie->io != NULL && pMovie->close_io) {
        ok = SDL_CloseIO(pMovie->io) && ok;
    }
    free(pMovie->sample_offsets);
    free(pMovie->sample_sizes);
    free(pMovie->sample_is_key);
    free(pMovie->current);
    free(pMovie->previous);
    free(pMovie->sample);
    free(pMovie);
    return ok ? 0 : 1;
}

int C2SdlMovie_IsAvailable(void) {
    return 1;
}

#else /* !C2_HAVE_SDL3_MOVIE */

/* Built without SDL3 (a non-matching Win32-platform build that could not find it): there is no output stream
 * layer, so movie export reports itself unavailable and every open fails. The codec functions above still work. */

int C2SdlMovie_IsAvailable(void) {
    return 0;
}

uint32_t C2SdlMovie_CurrentMacTime(void) {
    return 0;
}

tC2_sdl_movie* C2SdlMovie_Open(const char* pPath, int pWidth, int pHeight, const tC2_movie_settings* pSettings) {
    (void)pPath;
    (void)pWidth;
    (void)pHeight;
    (void)pSettings;
    return NULL;
}

tC2_sdl_movie* C2SdlMovie_OpenIO(struct SDL_IOStream* pIO, int pClose_io, int pWidth, int pHeight,
    const tC2_movie_settings* pSettings) {
    (void)pIO;
    (void)pClose_io;
    (void)pWidth;
    (void)pHeight;
    (void)pSettings;
    return NULL;
}

int C2SdlMovie_WriteFrame555BE(tC2_sdl_movie* pMovie, const uint16_t* pPixels) {
    (void)pMovie;
    (void)pPixels;
    return 1;
}

void C2SdlMovie_RequestKeyFrame(tC2_sdl_movie* pMovie) {
    (void)pMovie;
}

int C2SdlMovie_FrameCount(const tC2_sdl_movie* pMovie) {
    (void)pMovie;
    return 0;
}

int C2SdlMovie_Close(tC2_sdl_movie* pMovie) {
    (void)pMovie;
    return 0;
}

#endif /* C2_HAVE_SDL3_MOVIE */
