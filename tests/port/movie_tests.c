/* Action Replay movie export tests (src/port/movie), and the game's recorder state machine around it (video.c, movie.c).
 *
 * Non-matching builds record replays as a QuickTime `.MOV` (Animation or raw 16-bit video) written through SDL3's
 * SDL_IOStream. Three layers:
 *
 *  1. The Animation codec in isolation ("codec_*"): exact bytes for small frames, opcode limits, long skips, band
 *     headers of delta frames and randomised key/delta sequences, all decoded by an independent decoder below that
 *     follows the QuickTime Animation format (and rejects anything a strict decoder would).
 *  2. The movie writer ("writer_*"): movies are encoded offline into SDL_IOFromDynamicMem streams (or a file) and
 *     re-read by an independent atom parser: ftyp/wide/mdat/moov layout, sample tables, timing, key frames,
 *     codecs, failure rollback and argument checks.
 *  3. The recorder state machine around it ("recorder_*"): InitQuickTimeStuff, CreateMovie, GenerateOneMovieFrame,
 *     MovieRecordFrame's frame pacing and error path, driven with a synthetic 8-bit screen and palette.
 *
 * Nothing needs game data, a window, a renderer or SDL_Init; the banner (a data file) and
 * MovieStopRecordingIfNecessary's two RenderAFrame calls (a renderer) are the parts that cannot run here. Movie files
 * are written into the working directory and removed again. Layers 2 and 3 need SDL3 (C2_HAVE_SDL3_MOVIE). */
#include "globvars.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "movie.h"
#include "platform.h"
#include "recorder.h"
#include "sdlmovie.h"
#include "video.h"

#include "test_harness.h"

#include <brender/brender.h>

#ifdef C2_HAVE_SDL3_MOVIE
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_properties.h>
#endif

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


extern int gNbPixelBits;
extern br_pixelmap* gRender_palette;
extern int gQuicktime_movie_counter;
extern int gQuickTime_initialized;
extern const char* gDir_separator;
extern struct Rect gQuicktime_rect;

#define FOURCC(A, B, C, D) (((uint32_t)(A) << 24) | ((uint32_t)(B) << 16) | ((uint32_t)(C) << 8) | (uint32_t)(D))

/* ---- helpers ---- */

/* Stores a 0RRRRRGGGGGBBBBB colour the way the recorder does: byte-swapped (QuickTime is big-endian). */
static uint16_t Stored555(unsigned pValue) {
    return (uint16_t)(((pValue & 0xff) << 8) | ((pValue >> 8) & 0xff));
}

static unsigned ReadBE16(const uint8_t* p) {
    return ((unsigned)p[0] << 8) | p[1];
}

static uint32_t ReadBE32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}

/* Deterministic generator so failures reproduce on every host. */
static uint32_t g_rng = 12345;
static uint32_t Rand(void) {
    g_rng = g_rng * 1103515245u + 12345u;
    return g_rng >> 8;
}

/*
 * Independent QuickTime Animation (16-bit) decoder. Applies one sample onto pFrame (pWidth * pHeight host-order
 * 555 values, holding the previous frame for delta samples). Strict: returns non-zero when the chunk size differs
 * from pSize, a band leaves the frame, a skip byte is 0, a run is shorter than 2 (code -1 is the terminator), any
 * pixel lands outside its line, the final 0 byte is missing or bytes are left over. *pBand_first / *pBand_count
 * receive the coded band.
 */
static int DecodeAnimation(const uint8_t* pData, size_t pSize, uint16_t* pFrame, int pWidth, int pHeight,
    int* pBand_first, int* pBand_count) {
    size_t pos;
    unsigned header;
    int first = 0;
    int count = pHeight;
    int y;

    if (pSize < 7 || ReadBE32(pData) != pSize) {
        return 1;
    }
    header = ReadBE16(pData + 4);
    pos = 6;
    if (header & 0x0008) {
        if (pSize < 14) {
            return 1;
        }
        first = (int)ReadBE16(pData + 6);
        count = (int)ReadBE16(pData + 10);
        pos = 14;
    } else if (header != 0) {
        return 1;
    }
    if (count < 1 || first + count > pHeight) {
        return 1;
    }
    for (y = first; y < first + count; y++) {
        uint16_t* line = pFrame + (size_t)y * pWidth;
        int x;

        if (pos >= pSize || pData[pos] == 0) {
            return 1;
        }
        x = pData[pos++] - 1;
        for (;;) {
            int code;

            if (pos >= pSize || x > pWidth) {
                return 1;
            }
            code = (int8_t)pData[pos++];
            if (code == -1) {
                break;
            }
            if (code == 0) {
                if (pos >= pSize || pData[pos] == 0) {
                    return 1;
                }
                x += pData[pos++] - 1;
            } else if (code < 0) {
                int n = -code;
                unsigned value;

                if (pos + 2 > pSize || x + n > pWidth) {
                    return 1;
                }
                value = ReadBE16(pData + pos);
                pos += 2;
                while (n-- > 0) {
                    line[x++] = (uint16_t)value;
                }
            } else {
                if (pos + 2 * (size_t)code > pSize || x + code > pWidth) {
                    return 1;
                }
                while (code-- > 0) {
                    line[x++] = (uint16_t)ReadBE16(pData + pos);
                    pos += 2;
                }
            }
        }
    }
    if (pos + 1 != pSize || pData[pos] != 0) {
        return 1;
    }
    if (pBand_first != NULL) {
        *pBand_first = first;
    }
    if (pBand_count != NULL) {
        *pBand_count = count;
    }
    return 0;
}

/* Encodes pCurrent (against pPrevious, may be NULL) into a fresh buffer; returns it and its size in *pSize. */
static uint8_t* Encode(const uint16_t* pCurrent, const uint16_t* pPrevious, int pWidth, int pHeight, size_t* pSize) {
    size_t bound = C2SdlMovie_AnimationFrameBound(pWidth, pHeight);
    uint8_t* buffer = malloc(bound);

    *pSize = C2SdlMovie_EncodeAnimationFrame(buffer, bound, pCurrent, pPrevious, pWidth, pHeight);
    return buffer;
}

/* Encodes and decodes one frame and checks the result equals pCurrent. A delta (pPrevious set) is decoded on top of
 * pPrevious; a key frame on top of junk, which it must overwrite completely. Returns the encoded size, 0 on failure. */
static size_t RoundTrip(const char* pWhat, const uint16_t* pCurrent, const uint16_t* pPrevious, int pWidth, int pHeight) {
    size_t n = (size_t)pWidth * pHeight;
    size_t size = 0;
    uint8_t* data = Encode(pCurrent, pPrevious, pWidth, pHeight, &size);
    uint16_t* frame = malloc(n * sizeof(uint16_t));
    int ok;

    if (pPrevious != NULL) {
        memcpy(frame, pPrevious, n * sizeof(uint16_t));
    } else {
        memset(frame, 0xa5, n * sizeof(uint16_t));
    }
    ok = ExpectTrue(pWhat, size != 0 && size <= C2SdlMovie_AnimationFrameBound(pWidth, pHeight)
        && DecodeAnimation(data, size, frame, pWidth, pHeight, NULL, NULL) == 0
        && memcmp(frame, pCurrent, n * sizeof(uint16_t)) == 0);
    free(frame);
    free(data);
    return ok ? size : 0;
}

/* ---- Animation codec ---- */

/* Invariant: a tiny key frame codes to exactly the bytes the format prescribes: chunk size, header 0, skip byte 1,
 * a run (-3) of A, a 1-pixel literal of B, the line terminator 0xFF and the final 0. */
static void test_codec_key_frame_exact_bytes(void) {
    static const uint16_t frame[4] = { 0x7c1f, 0x7c1f, 0x7c1f, 0x03e0 };
    static const uint8_t want[15] = { 0, 0, 0, 15, 0, 0, 1, 0xfd, 0x7c, 0x1f, 1, 0x03, 0xe0, 0xff, 0 };
    uint8_t out[64];
    size_t size;

    size = C2SdlMovie_EncodeAnimationFrame(out, sizeof(out), frame, NULL, 4, 1);
    if (ExpectInt("size", (long long)size, 15)) {
        ExpectTrue("bytes", memcmp(out, want, sizeof(want)) == 0);
    }
}

/* Invariant: an unchanged frame is a one-line band that skips the whole line (17 bytes), never an empty sample. */
static void test_codec_unchanged_frame_is_one_skip_line(void) {
    static const uint8_t want[17] = { 0, 0, 0, 17, 0, 8, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0xff, 0 };
    uint16_t frame[6 * 3];
    uint8_t out[256];
    size_t size;
    int i;

    for (i = 0; i < 18; i++) {
        frame[i] = (uint16_t)(i * 1000);
    }
    size = C2SdlMovie_EncodeAnimationFrame(out, sizeof(out), frame, frame, 6, 3);
    if (ExpectInt("size", (long long)size, 17)) {
        ExpectTrue("bytes", memcmp(out, want, sizeof(want)) == 0);
    }
}

/* Invariant: key frames of awkward sizes round-trip exactly, including lines wider than one literal or run. */
static void test_codec_key_frames_round_trip(void) {
    static const int sizes[][2] = { { 1, 1 }, { 2, 1 }, { 37, 23 }, { 129, 2 }, { 320, 200 }, { 641, 3 } };
    size_t i;

    for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        int w = sizes[i][0], h = sizes[i][1], x, y;
        uint16_t* frame = malloc((size_t)w * h * sizeof(uint16_t));
        char what[64];

        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                /* runs of varying length mixed with noise */
                frame[(size_t)y * w + x] = (uint16_t)(((x / (1 + y % 5)) % 3 == 0) ? (Rand() & 0x7fff) : (unsigned)(y * 77));
            }
        }
        sprintf(what, "%dx%d key frame", w, h);
        RoundTrip(what, frame, NULL, w, h);
        free(frame);
    }
}

/* Invariant: runs and literals are split at the codec limits (128 and 127 pixels): flat and noisy 300-pixel lines
 * decode exactly, and a flat line costs only a few run opcodes. */
static void test_codec_respects_run_and_literal_limits(void) {
    enum { W = 300 };
    uint16_t flat[W], noisy[W];
    size_t size;
    int x;

    for (x = 0; x < W; x++) {
        flat[x] = 0x1234;
        noisy[x] = (uint16_t)(x * 2 + 1); /* no two neighbours equal */
    }
    size = RoundTrip("flat line", flat, NULL, W, 1);
    /* 4 size + 2 header + 1 skip + 3 runs of 3 bytes (128 + 128 + 44) + 0xFF + final 0 */
    ExpectInt("flat line size", (long long)size, 4 + 2 + 1 + 9 + 1 + 1);
    size = RoundTrip("noisy line", noisy, NULL, W, 1);
    /* 3 literals (127 + 127 + 46): 3 count bytes + 600 pixel bytes */
    ExpectInt("noisy line size", (long long)size, 4 + 2 + 1 + 3 + 600 + 1 + 1);
}

/* Invariant: a delta frame codes only the band of changed lines and skips unchanged pixels, including skips longer
 * than one skip byte can hold (254) at the start and in the middle of a line. */
static void test_codec_delta_codes_band_and_long_skips(void) {
    enum { W = 700, H = 9 };
    static uint16_t prev[W * H], cur[W * H], frame[W * H];
    size_t size = 0;
    uint8_t* data;
    int first = -1, count = -1, i;

    for (i = 0; i < W * H; i++) {
        prev[i] = (uint16_t)(Rand() & 0x7fff);
    }
    memcpy(cur, prev, sizeof(cur));
    cur[3 * W + 600] ^= 0x7fff;         /* leading skip of 600 */
    cur[5 * W + 10] ^= 0x0001;          /* short leading skip ... */
    cur[5 * W + 690] ^= 0x0001;         /* ... then a middle skip of 679 */
    data = Encode(cur, prev, W, H, &size);
    memcpy(frame, prev, sizeof(frame));
    if (ExpectInt("decodes", DecodeAnimation(data, size, frame, W, H, &first, &count), 0)) {
        ExpectTrue("pixels", memcmp(frame, cur, sizeof(cur)) == 0);
        ExpectInt("band starts at the first changed line", first, 3);
        ExpectInt("band ends at the last changed line", count, 3);
        ExpectAtMost("delta size", (double)size, 60.0);
    }
    free(data);
}

/* Invariant: random key/delta sequences with flat areas, noise, moving blocks and unchanged regions decode back to
 * every input frame, and no sample exceeds the advertised bound. */
static void test_codec_random_sequences_round_trip(void) {
    enum { W = 97, H = 31, FRAMES = 60 };
    static uint16_t prev[W * H], cur[W * H];
    int f, x, y, failures = 0;

    for (f = 0; f < FRAMES; f++) {
        int bx = (int)(Rand() % W), by = (int)(Rand() % H), mode = (int)(Rand() % 4);

        for (y = 0; y < H; y++) {
            for (x = 0; x < W; x++) {
                uint16_t* p = &cur[y * W + x];

                if (mode == 0) {
                    *p = (uint16_t)(Rand() & 0x7fff);
                } else if (mode == 1 && x >= bx && x < bx + 9 && y >= by && y < by + 5) {
                    *p = (uint16_t)(f * 31);
                } else if (mode == 2 && (Rand() % 23) == 0) {
                    *p = (uint16_t)(Rand() & 0x7fff);
                } else if (f == 0) {
                    *p = (uint16_t)(x / 7 + y);
                }
            }
        }
        if (RoundTrip("frame", cur, (f % 15 == 0) ? NULL : prev, W, H) == 0) {
            failures++;
        }
        memcpy(prev, cur, sizeof(cur));
    }
    ExpectInt("failed frames", failures, 0);
}

/* Invariant: bad arguments and short buffers are refused (0 bytes), never overrun. */
static void test_codec_rejects_bad_arguments(void) {
    uint16_t px[4] = { 1, 2, 3, 4 };
    uint8_t out[64];

    ExpectInt("bound 0x0", (long long)C2SdlMovie_AnimationFrameBound(0, 1), 0);
    ExpectInt("bound too tall", (long long)C2SdlMovie_AnimationFrameBound(1, C2_MOVIE_MAX_DIMENSION + 1), 0);
    ExpectInt("capacity below bound", (long long)C2SdlMovie_EncodeAnimationFrame(out, C2SdlMovie_AnimationFrameBound(4, 1) - 1, px, NULL, 4, 1), 0);
    ExpectInt("no pixels", (long long)C2SdlMovie_EncodeAnimationFrame(out, sizeof(out), NULL, NULL, 4, 1), 0);
    ExpectInt("no buffer", (long long)C2SdlMovie_EncodeAnimationFrame(NULL, sizeof(out), px, NULL, 4, 1), 0);
    ExpectInt("negative width", (long long)C2SdlMovie_EncodeAnimationFrame(out, sizeof(out), px, NULL, -4, 1), 0);
}

/* Invariant: the defaults are the original recorder's (Animation, key frame rate 15, 1000 units/s, 55 per frame,
 * normal quality) and only 'raw ' escapes the Animation fallback. */
static void test_codec_settings_and_compressor_mapping(void) {
    tC2_movie_settings s;

    C2SdlMovie_DefaultSettings(&s);
    ExpectInt("codec", s.codec, C2_MOVIE_CODEC_ANIMATION);
    ExpectInt("key frame interval", s.keyframe_interval, 15);
    ExpectInt("timescale", s.timescale, 1000);
    ExpectInt("frame duration", s.frame_duration, 0x37);
    ExpectInt("quality", s.quality, 0x200);
    ExpectInt("raw", C2SdlMovie_CodecForCompressor(FOURCC('r', 'a', 'w', ' ')), C2_MOVIE_CODEC_RAW);
    ExpectInt("animation", C2SdlMovie_CodecForCompressor(FOURCC('r', 'l', 'e', ' ')), C2_MOVIE_CODEC_ANIMATION);
    ExpectInt("cinepak falls back", C2SdlMovie_CodecForCompressor(FOURCC('c', 'v', 'i', 'd')), C2_MOVIE_CODEC_ANIMATION);
    ExpectInt("unset falls back", C2SdlMovie_CodecForCompressor(0), C2_MOVIE_CODEC_ANIMATION);
}

#ifdef C2_HAVE_SDL3_MOVIE

/* ---- independent QuickTime reader ---- */

/* Finds the first atom of pType among the sibling atoms in [pData, pData + pSize). Returns its start (header
 * included) and stores its total size, or NULL. Rejects atoms that overrun their parent. */
static const uint8_t* FindAtom(const uint8_t* pData, size_t pSize, uint32_t pType, size_t* pAtom_size) {
    size_t pos = 0;

    while (pos + 8 <= pSize) {
        uint32_t size = ReadBE32(pData + pos);

        if (size < 8 || pos + size > pSize) {
            return NULL;
        }
        if (ReadBE32(pData + pos + 4) == pType) {
            *pAtom_size = size;
            return pData + pos;
        }
        pos += size;
    }
    return NULL;
}

/* Follows a path of container atoms (each searched among the previous one's children). */
static const uint8_t* FindPath(const uint8_t* pData, size_t pSize, const uint32_t* pPath, int pDepth, size_t* pAtom_size) {
    const uint8_t* atom = NULL;
    size_t size = pSize;
    int i;

    for (i = 0; i < pDepth; i++) {
        atom = FindAtom(i == 0 ? pData : atom + 8, i == 0 ? size : size - 8, pPath[i], &size);
        if (atom == NULL) {
            return NULL;
        }
    }
    *pAtom_size = size;
    return atom;
}

/* What the reader extracts from a movie. */
typedef struct tParsed_movie {
    uint32_t codec;
    int width;
    int height;
    int depth;
    uint32_t timescale;
    uint32_t duration;
    uint32_t sample_duration;
    int sample_count;
    int key_count;      /* entries in stss, -1 when there is no stss (all samples are sync samples) */
    uint32_t keys[64];
    const uint8_t* samples[256];
    uint32_t sizes[256];
} tParsed_movie;

/* Parses and validates a movie produced by the writer. pBase is the stream offset of pData[0] (the offsets in stco
 * are absolute). Returns 0 when the layout is as specified: ftyp 'qt  ', wide, an mdat whose size covers exactly
 * the media, then moov with consistent mvhd/tkhd/mdhd durations, a 'vide' handler and one sample description. */
static int ParseMovie(const uint8_t* pData, size_t pSize, int64_t pBase, tParsed_movie* pOut) {
    static const uint32_t stbl_path[] = { FOURCC('m', 'o', 'o', 'v'), FOURCC('t', 'r', 'a', 'k'), FOURCC('m', 'd', 'i', 'a'),
        FOURCC('m', 'i', 'n', 'f'), FOURCC('s', 't', 'b', 'l') };
    static const uint32_t mdhd_path[] = { FOURCC('m', 'o', 'o', 'v'), FOURCC('t', 'r', 'a', 'k'), FOURCC('m', 'd', 'i', 'a'), FOURCC('m', 'd', 'h', 'd') };
    static const uint32_t hdlr_path[] = { FOURCC('m', 'o', 'o', 'v'), FOURCC('t', 'r', 'a', 'k'), FOURCC('m', 'd', 'i', 'a'), FOURCC('h', 'd', 'l', 'r') };
    static const uint32_t tkhd_path[] = { FOURCC('m', 'o', 'o', 'v'), FOURCC('t', 'r', 'a', 'k'), FOURCC('t', 'k', 'h', 'd') };
    static const uint32_t mvhd_path[] = { FOURCC('m', 'o', 'o', 'v'), FOURCC('m', 'v', 'h', 'd') };
    const uint8_t *mdat, *moov, *stbl, *a, *mvhd, *tkhd, *mdhd, *hdlr;
    size_t mdat_size = 0, moov_size = 0, stbl_size = 0, s = 0, mvhd_size = 0, tkhd_size = 0, mdhd_size = 0, hdlr_size = 0;
    int i;

    memset(pOut, 0, sizeof(*pOut));
    if (pSize < 36 || ReadBE32(pData) != 20 || ReadBE32(pData + 4) != FOURCC('f', 't', 'y', 'p')
            || ReadBE32(pData + 8) != FOURCC('q', 't', ' ', ' ')
            || ReadBE32(pData + 20) != 8 || ReadBE32(pData + 24) != FOURCC('w', 'i', 'd', 'e')) {
        return 1;
    }
    mdat = FindAtom(pData, pSize, FOURCC('m', 'd', 'a', 't'), &mdat_size);
    moov = FindAtom(pData, pSize, FOURCC('m', 'o', 'o', 'v'), &moov_size);
    if (mdat != pData + 28 || moov != mdat + mdat_size || moov + moov_size != pData + pSize) {
        return 2;
    }
    mvhd = FindPath(pData, pSize, mvhd_path, 2, &mvhd_size);
    tkhd = FindPath(pData, pSize, tkhd_path, 3, &tkhd_size);
    mdhd = FindPath(pData, pSize, mdhd_path, 4, &mdhd_size);
    hdlr = FindPath(pData, pSize, hdlr_path, 4, &hdlr_size);
    stbl = FindPath(pData, pSize, stbl_path, 5, &stbl_size);
    if (mvhd == NULL || mvhd_size != 108 || tkhd == NULL || tkhd_size != 92 || mdhd == NULL || mdhd_size != 32
            || hdlr == NULL || stbl == NULL) {
        return 3;
    }
    pOut->timescale = ReadBE32(mvhd + 20);
    pOut->duration = ReadBE32(mvhd + 24);
    if (ReadBE32(tkhd + 28) != pOut->duration || ReadBE32(mdhd + 20) != pOut->timescale || ReadBE32(mdhd + 24) != pOut->duration
            || ReadBE32(tkhd + 20) != 1 || ReadBE32(mvhd + 104) != 2
            || ReadBE32(hdlr + 12) != FOURCC('m', 'h', 'l', 'r') || ReadBE32(hdlr + 16) != FOURCC('v', 'i', 'd', 'e')) {
        return 4;
    }

    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 's', 'd'), &s);
    if (a == NULL || ReadBE32(a + 12) != 1 || ReadBE32(a + 16) != 86) {
        return 5;
    }
    pOut->codec = ReadBE32(a + 20);
    pOut->width = (int)ReadBE16(a + 16 + 32);
    pOut->height = (int)ReadBE16(a + 16 + 34);
    pOut->depth = (int)ReadBE16(a + 16 + 82);
    if (ReadBE16(a + 16 + 84) != 0xffff || ReadBE32(tkhd + 84) != (uint32_t)pOut->width << 16
            || ReadBE32(tkhd + 88) != (uint32_t)pOut->height << 16) {
        return 6;
    }

    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 't', 's'), &s);
    if (a == NULL || ReadBE32(a + 12) != 1) {
        return 7;
    }
    pOut->sample_count = (int)ReadBE32(a + 16);
    pOut->sample_duration = ReadBE32(a + 20);
    if (pOut->sample_count > 256 || pOut->duration != (uint32_t)pOut->sample_count * pOut->sample_duration) {
        return 8;
    }

    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 's', 's'), &s);
    pOut->key_count = -1;
    if (a != NULL) {
        pOut->key_count = (int)ReadBE32(a + 12);
        if (pOut->key_count > 64 || s != 16 + 4 * (size_t)pOut->key_count) {
            return 9;
        }
        for (i = 0; i < pOut->key_count; i++) {
            pOut->keys[i] = ReadBE32(a + 16 + 4 * i);
        }
    }

    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 's', 'c'), &s);
    if (a == NULL || ReadBE32(a + 12) != 1 || ReadBE32(a + 16) != 1 || ReadBE32(a + 20) != 1 || ReadBE32(a + 24) != 1) {
        return 10;
    }
    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 's', 'z'), &s);
    if (a == NULL || ReadBE32(a + 12) != 0 || ReadBE32(a + 16) != (uint32_t)pOut->sample_count) {
        return 11;
    }
    for (i = 0; i < pOut->sample_count; i++) {
        pOut->sizes[i] = ReadBE32(a + 20 + 4 * i);
    }
    a = FindAtom(stbl + 8, stbl_size - 8, FOURCC('s', 't', 'c', 'o'), &s);
    if (a == NULL || ReadBE32(a + 12) != (uint32_t)pOut->sample_count) {
        return 12;
    }
    /* Samples are stored back to back and fill the mdat payload exactly. */
    {
        int64_t expected = pBase + 36;

        for (i = 0; i < pOut->sample_count; i++) {
            int64_t offset = (int64_t)ReadBE32(a + 16 + 4 * i);

            if (offset != expected) {
                return 13;
            }
            pOut->samples[i] = pData + (offset - pBase);
            expected += pOut->sizes[i];
        }
        if (expected - pBase != (int64_t)(28 + mdat_size)) {
            return 14;
        }
    }
    return 0;
}

/* Decodes every sample of an Animation or raw movie into pFrames (sample_count frames of width * height host 555
 * values). Returns 0 when all samples decode. */
static int DecodeMovie(const tParsed_movie* pMovie, uint16_t* pFrames) {
    size_t n = (size_t)pMovie->width * pMovie->height;
    int i;

    for (i = 0; i < pMovie->sample_count; i++) {
        uint16_t* frame = pFrames + n * i;

        if (pMovie->codec == C2_MOVIE_CODEC_RAW) {
            size_t p;

            if (pMovie->sizes[i] != n * 2) {
                return 1;
            }
            for (p = 0; p < n; p++) {
                frame[p] = (uint16_t)ReadBE16(pMovie->samples[i] + 2 * p);
            }
        } else {
            if (i == 0) {
                memset(frame, 0, n * sizeof(uint16_t));
            } else {
                memcpy(frame, frame - n, n * sizeof(uint16_t));
            }
            if (DecodeAnimation(pMovie->samples[i], pMovie->sizes[i], frame, pMovie->width, pMovie->height, NULL, NULL) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* Copies the content of a dynamic-memory stream into a malloc'ed buffer. */
static uint8_t* TakeDynamicMem(SDL_IOStream* pIO, size_t* pSize) {
    const void* data = SDL_GetPointerProperty(SDL_GetIOProperties(pIO), SDL_PROP_IOSTREAM_DYNAMIC_MEMORY_POINTER, NULL);
    Sint64 size = SDL_GetIOSize(pIO);
    uint8_t* copy = malloc(size > 0 ? (size_t)size : 1);

    *pSize = size > 0 ? (size_t)size : 0;
    if (data != NULL && size > 0) {
        memcpy(copy, data, (size_t)size);
    }
    return copy;
}

/* Reads a whole file into a malloc'ed buffer; NULL if it does not exist. */
static uint8_t* ReadFile(const char* pPath, size_t* pSize) {
    FILE* f = fopen(pPath, "rb");
    uint8_t* data;
    long size;

    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)size + 1);
    *pSize = fread(data, 1, (size_t)size, f);
    fclose(f);
    return data;
}

/* Probes attributes rather than opening the file: SDL's Windows backend opens writers without sharing, so fopen
 * fails on a movie that is still being written. */
static int FileExists(const char* pPath) {
    SDL_PathInfo info;

    return SDL_GetPathInfo(pPath, &info) && info.type == SDL_PATHTYPE_FILE;
}

/* Fills pPixels (stored, byte-swapped form) with a frame that depends on pFrame; pValues receives host values. */
static void MakeFrame(uint16_t* pPixels, uint16_t* pValues, int pWidth, int pHeight, int pFrame) {
    int i;

    for (i = 0; i < pWidth * pHeight; i++) {
        unsigned v = (i % 3 == 0) ? (unsigned)(pFrame * 7) : (unsigned)((i * 13 + (i % 5 == 0 ? pFrame : 0)) & 0x7fff);

        pValues[i] = (uint16_t)v;
        pPixels[i] = Stored555(v);
    }
}

/* ---- movie writer ---- */

/* Invariant: a recorded movie is a well-formed QuickTime file (layout, 'rle ' 16-bit description, timescale 1000,
 * 55 units per frame, consistent durations) whose samples decode back to every frame, with the first frame the only
 * sync sample of a short take. */
static void test_writer_writes_playable_animation_movie(void) {
    enum { W = 5, H = 3, FRAMES = 4 };
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    tC2_sdl_movie* movie = C2SdlMovie_OpenIO(io, 0, W, H, NULL);
    uint16_t pixels[W * H], values[FRAMES][W * H], decoded[FRAMES * W * H];
    tParsed_movie parsed;
    uint8_t* data;
    size_t size;
    int f, result;

    ExpectTrue("opened", movie != NULL);
    ExpectInt("nothing written before the first frame", (long long)SDL_GetIOSize(io), 0);
    for (f = 0; f < FRAMES; f++) {
        MakeFrame(pixels, values[f], W, H, f);
        ExpectInt("write", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    }
    ExpectInt("frame count", C2SdlMovie_FrameCount(movie), FRAMES);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    data = TakeDynamicMem(io, &size);
    SDL_CloseIO(io);

    result = ParseMovie(data, size, 0, &parsed);
    if (ExpectInt("parses", result, 0)) {
        ExpectInt("codec", parsed.codec, C2_MOVIE_CODEC_ANIMATION);
        ExpectInt("width", parsed.width, W);
        ExpectInt("height", parsed.height, H);
        ExpectInt("depth", parsed.depth, 16);
        ExpectInt("timescale", parsed.timescale, 1000);
        ExpectInt("sample duration", parsed.sample_duration, 55);
        ExpectInt("duration", parsed.duration, FRAMES * 55);
        ExpectInt("samples", parsed.sample_count, FRAMES);
        ExpectInt("one sync sample", parsed.key_count, 1);
        ExpectInt("first frame is the sync sample", parsed.keys[0], 1);
        if (ExpectInt("decodes", DecodeMovie(&parsed, decoded), 0)) {
            ExpectTrue("frames", memcmp(decoded, values, sizeof(values)) == 0);
        }
    }
    free(data);
}

/* Invariant: the raw codec stores each pixel as its big-endian 555 value (the stored value undone arithmetically),
 * labels the description 'raw ' and needs no sync-sample table. */
static void test_writer_raw_codec_stores_big_endian_pixels(void) {
    enum { W = 4, H = 2 };
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    tC2_movie_settings settings;
    tC2_sdl_movie* movie;
    uint16_t pixels[W * H];
    tParsed_movie parsed;
    uint8_t* data;
    size_t size;
    int i;

    C2SdlMovie_DefaultSettings(&settings);
    settings.codec = C2_MOVIE_CODEC_RAW;
    movie = C2SdlMovie_OpenIO(io, 0, W, H, &settings);
    for (i = 0; i < W * H; i++) {
        pixels[i] = Stored555((unsigned)(0x7c00 >> i) | (unsigned)i);
    }
    ExpectInt("write", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    ExpectInt("write again", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    data = TakeDynamicMem(io, &size);
    SDL_CloseIO(io);
    if (ExpectInt("parses", ParseMovie(data, size, 0, &parsed), 0)) {
        ExpectInt("codec", parsed.codec, C2_MOVIE_CODEC_RAW);
        ExpectInt("no stss", parsed.key_count, -1);
        ExpectInt("sample size", parsed.sizes[0], W * H * 2);
        for (i = 0; i < W * H; i++) {
            unsigned want = (0x7c00u >> i) | (unsigned)i;

            if (ReadBE16(parsed.samples[1] + 2 * i) != want) {
                ExpectInt("pixel", i, -1);
                break;
            }
        }
    }
    free(data);
}

/* Invariant: key frames follow every keyframe_interval frames, counted from the last key frame, and
 * C2SdlMovie_RequestKeyFrame forces one (the recorder's re-armed key frame after the banner). */
static void test_writer_key_frame_schedule(void) {
    enum { W = 3, H = 2, FRAMES = 40 };
    static const uint32_t want[] = { 1, 16, 21, 36 };
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    tC2_sdl_movie* movie = C2SdlMovie_OpenIO(io, 0, W, H, NULL);
    uint16_t pixels[W * H], values[W * H];
    static uint16_t decoded[FRAMES * W * H];
    tParsed_movie parsed;
    uint8_t* data;
    size_t size;
    int f, i;

    for (f = 0; f < FRAMES; f++) {
        MakeFrame(pixels, values, W, H, f);
        if (f == 20) {
            C2SdlMovie_RequestKeyFrame(movie);
        }
        C2SdlMovie_WriteFrame555BE(movie, pixels);
    }
    C2SdlMovie_Close(movie);
    data = TakeDynamicMem(io, &size);
    SDL_CloseIO(io);
    if (ExpectInt("parses", ParseMovie(data, size, 0, &parsed), 0)
            && ExpectInt("sync samples", parsed.key_count, 4)) {
        for (i = 0; i < 4; i++) {
            ExpectInt("sync sample", parsed.keys[i], want[i]);
        }
        /* A sync sample must decode without its predecessor: header 0 codes every line. */
        ExpectInt("frame 21 is a full frame", (long long)ReadBE16(parsed.samples[20] + 4), 0);
        ExpectInt("frame 22 is a band", (long long)ReadBE16(parsed.samples[21] + 4), 8);
        ExpectInt("decodes", DecodeMovie(&parsed, decoded), 0);
    }
    free(data);
}

/* Invariant: a movie started mid-stream records absolute sample offsets, and a stream the writer owns is closed by
 * C2SdlMovie_Close. */
static void test_writer_offsets_are_absolute(void) {
    enum { W = 2, H = 2 };
    static const char junk[] = "0123456789abc";
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    tC2_sdl_movie* movie;
    uint16_t pixels[W * H], values[W * H];
    tParsed_movie parsed;
    uint8_t* data;
    size_t size;

    SDL_WriteIO(io, junk, sizeof(junk));
    movie = C2SdlMovie_OpenIO(io, 0, W, H, NULL);
    MakeFrame(pixels, values, W, H, 1);
    C2SdlMovie_WriteFrame555BE(movie, pixels);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    data = TakeDynamicMem(io, &size);
    SDL_CloseIO(io);
    ExpectTrue("prefix kept", size > sizeof(junk) && memcmp(data, junk, sizeof(junk)) == 0);
    ExpectInt("parses with absolute offsets", ParseMovie(data + sizeof(junk), size - sizeof(junk), (int64_t)sizeof(junk), &parsed), 0);
    free(data);

    /* ownership: pClose_io = 1 means Close closes the stream (no leak, no double close) */
    io = SDL_IOFromDynamicMem();
    movie = C2SdlMovie_OpenIO(io, 1, W, H, NULL);
    C2SdlMovie_WriteFrame555BE(movie, pixels);
    ExpectInt("close owned stream", C2SdlMovie_Close(movie), 0);
}

/* Invariant: an empty take writes nothing at all, and closing NULL is harmless. */
static void test_writer_empty_movie_writes_nothing(void) {
    SDL_IOStream* io = SDL_IOFromDynamicMem();
    tC2_sdl_movie* movie = C2SdlMovie_OpenIO(io, 0, 8, 8, NULL);

    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    ExpectInt("stream untouched", (long long)SDL_GetIOSize(io), 0);
    SDL_CloseIO(io);
    ExpectInt("close NULL", C2SdlMovie_Close(NULL), 0);
    ExpectInt("frame count of NULL", C2SdlMovie_FrameCount(NULL), 0);
    C2SdlMovie_RequestKeyFrame(NULL);
}

/* A stream that wraps a dynamic-memory stream and fails exactly one write call: the n-th (0-based). */
typedef struct tFlaky_stream {
    SDL_IOStream* inner;
    int writes_until_failure;
} tFlaky_stream;

static Sint64 SDLCALL FlakySize(void* pData) {
    return SDL_GetIOSize(((tFlaky_stream*)pData)->inner);
}

static Sint64 SDLCALL FlakySeek(void* pData, Sint64 pOffset, SDL_IOWhence pWhence) {
    return SDL_SeekIO(((tFlaky_stream*)pData)->inner, pOffset, pWhence);
}

static size_t SDLCALL FlakyRead(void* pData, void* pPtr, size_t pSize, SDL_IOStatus* pStatus) {
    (void)pStatus;
    return SDL_ReadIO(((tFlaky_stream*)pData)->inner, pPtr, pSize);
}

static size_t SDLCALL FlakyWrite(void* pData, const void* pPtr, size_t pSize, SDL_IOStatus* pStatus) {
    tFlaky_stream* s = pData;

    if (s->writes_until_failure-- == 0) {
        /* Simulate a full disk in the middle of the sample: part of it lands, then the write fails. */
        SDL_WriteIO(s->inner, pPtr, pSize / 2);
        *pStatus = SDL_IO_STATUS_ERROR;
        return pSize / 2;
    }
    return SDL_WriteIO(s->inner, pPtr, pSize);
}

static bool SDLCALL FlakyClose(void* pData) {
    (void)pData;
    return true;
}

/* Invariant: a frame whose write fails is not counted and its partial bytes are rewound, so the following frames
 * and the finished movie stay consistent (the recorder aborts on such a failure, but the take stays playable). */
static void test_writer_failed_frame_is_rolled_back(void) {
    enum { W = 6, H = 4 };
    tFlaky_stream flaky;
    SDL_IOStreamInterface iface;
    SDL_IOStream* io;
    tC2_sdl_movie* movie;
    uint16_t pixels[W * H], values[3][W * H], decoded[3 * W * H];
    tParsed_movie parsed;
    uint8_t* data;
    size_t size;

    flaky.inner = SDL_IOFromDynamicMem();
    /* StartFile writes ftyp + wide + mdat as 9 separate 32-bit writes; frames are one write each. */
    flaky.writes_until_failure = 9 + 2;
    SDL_INIT_INTERFACE(&iface);
    iface.size = FlakySize;
    iface.seek = FlakySeek;
    iface.read = FlakyRead;
    iface.write = FlakyWrite;
    iface.close = FlakyClose;
    io = SDL_OpenIO(&iface, &flaky);
    movie = C2SdlMovie_OpenIO(io, 1, W, H, NULL);

    MakeFrame(pixels, values[0], W, H, 0);
    ExpectInt("frame 1", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    MakeFrame(pixels, values[1], W, H, 1);
    ExpectInt("frame 2", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    MakeFrame(pixels, values[2], W, H, 2);
    ExpectInt("frame 3 fails", C2SdlMovie_WriteFrame555BE(movie, pixels), 1);
    ExpectInt("not counted", C2SdlMovie_FrameCount(movie), 2);
    ExpectInt("frame 3 retried", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    data = TakeDynamicMem(flaky.inner, &size);
    SDL_CloseIO(flaky.inner);
    if (ExpectInt("parses", ParseMovie(data, size, 0, &parsed), 0)) {
        ExpectInt("samples", parsed.sample_count, 3);
        if (ExpectInt("decodes", DecodeMovie(&parsed, decoded), 0)) {
            ExpectTrue("frames", memcmp(decoded, values, sizeof(values)) == 0);
        }
    }
    free(data);
}

/* Invariant: the path-based writer creates its file on the first frame only, and a destination that cannot be
 * created fails the frame instead of silently dropping it. */
static void test_writer_file_is_created_on_first_frame(void) {
    static const char path[] = "c2_movie_test_writer.MOV";
    uint16_t pixels[4] = { 0, 0, 0, 0 };
    tC2_sdl_movie* movie;
    tParsed_movie parsed;
    uint8_t* data;
    size_t size = 0;

    remove(path);
    movie = C2SdlMovie_Open(path, 2, 2, NULL);
    ExpectTrue("opened", movie != NULL);
    ExpectInt("no file before the first frame", FileExists(path), 0);
    ExpectInt("write", C2SdlMovie_WriteFrame555BE(movie, pixels), 0);
    ExpectInt("file created", FileExists(path), 1);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
    data = ReadFile(path, &size);
    ExpectInt("file parses", data != NULL ? ParseMovie(data, size, 0, &parsed) : -1, 0);
    free(data);
    remove(path);

    movie = C2SdlMovie_Open("c2_movie_no_such_dir/clip.MOV", 2, 2, NULL);
    ExpectTrue("open does not touch the disk", movie != NULL);
    ExpectInt("write fails", C2SdlMovie_WriteFrame555BE(movie, pixels), 1);
    ExpectInt("not counted", C2SdlMovie_FrameCount(movie), 0);
    ExpectInt("close", C2SdlMovie_Close(movie), 0);
}

/* Invariant: bad arguments never open a writer. */
static void test_writer_rejects_bad_arguments(void) {
    tC2_movie_settings settings;
    char long_path[C2_MOVIE_PATH_MAX + 8];
    uint16_t px[4] = { 0, 0, 0, 0 };

    memset(long_path, 'a', sizeof(long_path));
    long_path[sizeof(long_path) - 1] = '\0';
    ExpectPtr("NULL path", C2SdlMovie_Open(NULL, 2, 2, NULL), NULL);
    ExpectPtr("empty path", C2SdlMovie_Open("", 2, 2, NULL), NULL);
    ExpectPtr("path too long", C2SdlMovie_Open(long_path, 2, 2, NULL), NULL);
    ExpectPtr("zero width", C2SdlMovie_Open("x.MOV", 0, 2, NULL), NULL);
    ExpectPtr("too tall", C2SdlMovie_Open("x.MOV", 2, C2_MOVIE_MAX_DIMENSION + 1, NULL), NULL);
    ExpectPtr("NULL stream", C2SdlMovie_OpenIO(NULL, 0, 2, 2, NULL), NULL);
    C2SdlMovie_DefaultSettings(&settings);
    settings.codec = FOURCC('c', 'v', 'i', 'd');
    ExpectPtr("unsupported codec", C2SdlMovie_Open("x.MOV", 2, 2, &settings), NULL);
    C2SdlMovie_DefaultSettings(&settings);
    settings.frame_duration = 0;
    ExpectPtr("zero frame duration", C2SdlMovie_Open("x.MOV", 2, 2, &settings), NULL);
    C2SdlMovie_DefaultSettings(&settings);
    settings.timescale = 0;
    ExpectPtr("zero timescale", C2SdlMovie_Open("x.MOV", 2, 2, &settings), NULL);
    C2SdlMovie_DefaultSettings(&settings);
    settings.keyframe_interval = 0;
    ExpectPtr("zero key frame interval", C2SdlMovie_Open("x.MOV", 2, 2, &settings), NULL);
    ExpectInt("write to NULL", C2SdlMovie_WriteFrame555BE(NULL, px), 1);
    ExpectInt("available", C2SdlMovie_IsAvailable(), 1);
}

/* Invariant: the timestamp is "now" on the QuickTime 1904 epoch: past 2020-01-01 (3660681600). */
static void test_writer_mac_time_is_current(void) {
    ExpectTrue("after 2020", C2SdlMovie_CurrentMacTime() > 3660681600u);
}

/* ---- recorder (video.c / movie.c) ---- */

enum { kScreenW = 16, kScreenH = 200 };

static tGraf_data g_graf;
static br_pixelmap g_screen;
static br_pixelmap g_palette_map;
static br_uint_32 g_palette[256];
static uint8_t g_screen_pixels[kScreenW * kScreenH];
static br_pixelmap* g_back_screen;

/* Puts the globals the recorder reads into a known state: an 8-bit mode (the converter then reads 200 rows of
 * the screen through the palette), a deterministic palette, no banner, default compressor and quality options and
 * a fresh frame-buffer cache. */
static void SetupRecorder(int pWidth, const char* pStemBase, int pCounter) {
    int i;

    /* PossibleLock/PossibleUnlock (used around every screen conversion) look at gBack_screen; a memory pixelmap
     * already has pixels, so locking is a no-op and unlocking goes to the memory device. */
    if (g_back_screen == NULL) {
        g_back_screen = BrPixelmapAllocate(BR_PMT_INDEX_8, 8, 8, NULL, BR_PMAF_NORMAL);
    }
    gBack_screen = g_back_screen;
    for (i = 0; i < 256; i++) {
        g_palette[i] = ((unsigned)i << 16) | ((unsigned)(255 - i) << 8) | (unsigned)((i * 5) & 255);
    }
    memset(&g_palette_map, 0, sizeof(g_palette_map));
    g_palette_map.pixels = g_palette;
    gRender_palette = &g_palette_map;

    memset(&g_graf, 0, sizeof(g_graf));
    g_graf.width = pWidth;
    g_graf.height = kScreenH;
    gCurrent_graf_data = &g_graf;
    gNbPixelBits = 8;

    memset(&g_screen, 0, sizeof(g_screen));
    g_screen.pixels = g_screen_pixels;
    g_screen.row_bytes = kScreenW;
    g_screen.width = (br_uint_16)kScreenW;
    g_screen.height = kScreenH;

    if (gQuicktime_frame_pixel_conversion_table != NULL) {
        BrMemFree(gQuicktime_frame_pixel_conversion_table);
        gQuicktime_frame_pixel_conversion_table = NULL;
    }
    gQuick_time_banner_number = 0;
    gQuickTime_compressor_code = 0;
    gQuickTime_quality_code = -1;
    strcpy(gQuick_time_movie_path_stub, pStemBase);
    gQuicktime_movie_counter = pCounter;
    gNext_replay_record_state = 0;
    gRecording_paused = 0;
    gRecording_time = 0;
    gShow_status_message = 0;
}

static void FillScreen(unsigned pSeed) {
    int i;

    for (i = 0; i < kScreenW * kScreenH; i++) {
        g_screen_pixels[i] = (uint8_t)(i * 7 + pSeed);
    }
}

/* Expected 555 value of palette index pIndex after the reduction FUN_004e1400 applies. */
static uint16_t Expected555(unsigned pIndex) {
    br_uint_32 c = g_palette[pIndex];

    return (uint16_t)((((c >> 19) & 0x1f) << 10) | (((c >> 11) & 0x1f) << 5) | ((c >> 3) & 0x1f));
}

/* Loads and decodes a whole movie file into a malloc'ed frame array; returns NULL if it is missing or invalid. */
static uint16_t* LoadMovie(const char* pPath, tParsed_movie* pParsed, uint8_t** pData) {
    size_t size = 0;
    uint16_t* frames;

    *pData = ReadFile(pPath, &size);
    if (*pData == NULL || ParseMovie(*pData, size, 0, pParsed) != 0) {
        return NULL;
    }
    frames = malloc((size_t)pParsed->sample_count * pParsed->width * pParsed->height * sizeof(uint16_t) + 1);
    if (DecodeMovie(pParsed, frames) != 0) {
        free(frames);
        return NULL;
    }
    return frames;
}

/* Invariant: movie export is available without QuickTime. The port used to leave gQuickTime_initialized at 0
 * (InitializeQTML always fails in dummyqt), which disabled the Action Replay record button entirely. */
static void test_recorder_available_without_quicktime(void) {
    gQuickTime_initialized = 0;
    InitQuickTimeStuff();
    ExpectInt("recording enabled", gQuickTime_initialized, 1);
    ExpectStr("temp path reset", gQuick_time_temp_path, "");
    ExpectStr("banner name reset", gQuick_time_banner_texture_name, "");
}

/* Invariant: InitMovie succeeds with no QuickTime file to create, sizes the movie rect from the graf data and
 * falls back to the application directory for an empty output stem. */
static void test_recorder_init_movie(void) {
    SetupRecorder(kScreenW, "", 0);
    gDir_separator = "/"; /* normally set by the platform start-up code */
    strcpy(gApplication_path, "appdir");
    ExpectInt("noErr", InitMovie(), 0);
    ExpectInt("rect right", gQuicktime_rect.right, kScreenW);
    ExpectInt("rect bottom", gQuicktime_rect.bottom, kScreenH);
    ExpectStr("stem defaulted to <app>/MOVIE", gQuick_time_movie_path_stub, "appdir/MOVIE");
    strcpy(gQuick_time_movie_path_stub, "custom");
    InitMovie();
    ExpectStr("configured stem kept", gQuick_time_movie_path_stub, "custom");
}

/* Invariant: CreateMovie opens `<stub><NNN>.MOV`, GenerateOneMovieFrame records the screen through the palette as
 * Animation-coded samples, and finishing the take writes a playable movie and advances the counter. Also covers a
 * resolution change between takes (the frame buffer is reallocated rather than overrun). */
static void test_recorder_captures_screen_frames(void) {
    static const char path7[] = "c2_movie_test_rec007.MOV";
    static const char path8[] = "c2_movie_test_rec008.MOV";
    tParsed_movie parsed;
    uint16_t* frames;
    uint8_t* data;
    int i, bad;

    SetupRecorder(kScreenW, "c2_movie_test_rec", 7);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    FillScreen(3);
    ExpectInt("frame 1", GenerateOneMovieFrame(&g_screen), 0);
    FillScreen(90);
    ExpectInt("frame 2", GenerateOneMovieFrame(&g_screen), 0);
    ExpectInt("frames so far", MovieOutputFrameCount(), 2);
    MovieFinishOutput();
    ExpectInt("counter advanced after a recorded take", gQuicktime_movie_counter, 8);

    frames = LoadMovie(path7, &parsed, &data);
    if (ExpectTrue("take 1 is a valid movie", frames != NULL)) {
        ExpectInt("codec", parsed.codec, C2_MOVIE_CODEC_ANIMATION);
        ExpectInt("width", parsed.width, kScreenW);
        ExpectInt("height", parsed.height, kScreenH);
        ExpectInt("samples", parsed.sample_count, 2);
        for (i = 0, bad = 0; i < kScreenW * kScreenH; i++) {
            bad += frames[i] != Expected555((uint8_t)(i * 7 + 3));
            bad += frames[kScreenW * kScreenH + i] != Expected555((uint8_t)(i * 7 + 90));
        }
        ExpectInt("pixels differing from the palette lookup", bad, 0);
    }
    free(frames);
    free(data);

    /* second take, half the width */
    g_graf.width = kScreenW / 2;
    ExpectInt("CreateMovie take 2", CreateMovie(), 0);
    FillScreen(5);
    ExpectInt("take 2 frame", GenerateOneMovieFrame(&g_screen), 0);
    MovieFinishOutput();
    ExpectInt("counter after take 2", gQuicktime_movie_counter, 9);
    ExpectInt("finishing twice is harmless", (MovieFinishOutput(), gQuicktime_movie_counter), 9);
    frames = LoadMovie(path8, &parsed, &data);
    if (ExpectTrue("take 2 is a valid movie", frames != NULL)) {
        ExpectInt("take 2 width", parsed.width, kScreenW / 2);
        ExpectInt("take 2 height", parsed.height, kScreenH);
    }
    free(frames);
    free(data);
    remove(path7);
    remove(path8);
}

/* Invariant: the "raw" compressor option records uncompressed video; compressors the port cannot encode (Cinepak)
 * record with Animation instead of failing. */
static void test_recorder_honours_compressor_option(void) {
    static const char raw_path[] = "c2_movie_test_codec000.MOV";
    static const char cvid_path[] = "c2_movie_test_codec001.MOV";
    tParsed_movie parsed;
    uint16_t* frames;
    uint8_t* data;

    SetupRecorder(kScreenW, "c2_movie_test_codec", 0);
    gQuickTime_compressor_code = (int)FOURCC('r', 'a', 'w', ' ');
    FillScreen(9);
    ExpectInt("CreateMovie raw", CreateMovie(), 0);
    GenerateOneMovieFrame(&g_screen);
    MovieFinishOutput();
    frames = LoadMovie(raw_path, &parsed, &data);
    if (ExpectTrue("raw take is a valid movie", frames != NULL)) {
        ExpectInt("raw codec", parsed.codec, C2_MOVIE_CODEC_RAW);
        ExpectInt("raw pixel", frames[5], Expected555((uint8_t)(5 * 7 + 9)));
    }
    free(frames);
    free(data);

    gQuickTime_compressor_code = (int)FOURCC('c', 'v', 'i', 'd');
    ExpectInt("CreateMovie cinepak", CreateMovie(), 0);
    GenerateOneMovieFrame(&g_screen);
    MovieFinishOutput();
    frames = LoadMovie(cvid_path, &parsed, &data);
    if (ExpectTrue("cinepak take is a valid movie", frames != NULL)) {
        ExpectInt("falls back to Animation", parsed.codec, C2_MOVIE_CODEC_ANIMATION);
    }
    free(frames);
    free(data);
    remove(raw_path);
    remove(cvid_path);
}

/* Invariant: WriteBannerFrame re-arms a key frame like the original's gQuicktime_frame_flags = 1, even with the
 * banner disabled, so the frame after it decodes on its own. */
static void test_recorder_banner_rearms_key_frame(void) {
    static const char path[] = "c2_movie_test_key000.MOV";
    tParsed_movie parsed;
    uint16_t* frames;
    uint8_t* data;
    int i;

    SetupRecorder(kScreenW, "c2_movie_test_key", 0);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    for (i = 0; i < 3; i++) {
        FillScreen((unsigned)i);
        GenerateOneMovieFrame(&g_screen);
    }
    ExpectInt("banner disabled", WriteBannerFrame(), 0);
    ExpectInt("banner disabled writes no frames", MovieOutputFrameCount(), 3);
    FillScreen(50);
    GenerateOneMovieFrame(&g_screen);
    MovieFinishOutput();
    frames = LoadMovie(path, &parsed, &data);
    if (ExpectTrue("valid movie", frames != NULL) && ExpectInt("sync samples", parsed.key_count, 2)) {
        ExpectInt("first", parsed.keys[0], 1);
        ExpectInt("after the banner", parsed.keys[1], 4);
    }
    free(frames);
    free(data);
    remove(path);
}

/* Invariant: a take that wrote no frame does not consume a movie number and leaves no file behind. */
static void test_recorder_empty_take_keeps_counter(void) {
    SetupRecorder(kScreenW, "c2_movie_test_empty", 4);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    ExpectInt("closed writer, banner disabled", (WriteBannerFrame(), MovieOutputFrameCount()), 0);
    MovieFinishOutput();
    ExpectInt("counter unchanged", gQuicktime_movie_counter, 4);
    ExpectInt("no file", FileExists("c2_movie_test_empty004.MOV"), 0);
    ExpectInt("no movie open", MovieOutputFrameCount(), 0);
    ExpectInt("banner without a movie", WriteBannerFrame(), 0);
    ExpectInt("frame without a movie fails", GenerateOneMovieFrame(&g_screen), 1);
}

/* Invariant: MovieRecordFrame's pacing matches the original: a frame is emitted each time at least 55 ms
 * (1000/18, 0x37 in the asm) of game time has accumulated, and the remainder carries over. */
static void test_recorder_frame_pacing(void) {
    static const char path[] = "c2_movie_test_pace000.MOV";
    tParsed_movie parsed;
    uint16_t* frames;
    uint8_t* data;

    SetupRecorder(kScreenW, "c2_movie_test_pace", 0);
    FillScreen(1);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    gNext_replay_record_state = 4;

    MovieRecordFrame(&g_screen, 54);
    ExpectInt("54 ms: no frame yet", MovieOutputFrameCount(), 0);
    ExpectInt("54 ms carried", (int)gRecording_time, 54);

    MovieRecordFrame(&g_screen, 1);
    ExpectInt("exactly 55 ms: one frame", MovieOutputFrameCount(), 1);
    ExpectInt("nothing left over", (int)gRecording_time, 0);

    MovieRecordFrame(&g_screen, 120);
    ExpectInt("120 ms: two more frames", MovieOutputFrameCount(), 3);
    ExpectInt("remainder", (int)gRecording_time, 10);
    ExpectInt("still recording", gNext_replay_record_state, 4);

    gRecording_paused = 1;
    MovieRecordFrame(&g_screen, 500);
    ExpectInt("paused: no more frames", MovieOutputFrameCount(), 3);
    ExpectInt("paused: time untouched", (int)gRecording_time, 10);

    MovieFinishOutput();
    frames = LoadMovie(path, &parsed, &data);
    if (ExpectTrue("valid movie", frames != NULL)) {
        ExpectInt("three samples of 55 ms", (long long)parsed.duration, 165);
    }
    free(frames);
    free(data);
    remove(path);
}

/* Invariant: the start-up states advance 1 -> 2 and 3 -> 4 (3 creates the movie), and state 5 re-enables the mouse. */
static void test_recorder_start_states(void) {
    SetupRecorder(kScreenW, "c2_movie_test_states", 0);
    gNext_replay_record_state = 1;
    MovieRecordFrame(&g_screen, 10);
    ExpectInt("1 -> 2", gNext_replay_record_state, 2);

    gNext_replay_record_state = 3;
    MovieRecordFrame(&g_screen, 10);
    ExpectInt("3 -> 4 (movie created)", gNext_replay_record_state, 4);
    ExpectInt("recording message shown", gShow_status_message, 1);
    ExpectInt("recording message", gStatus_message_1, eMiscString_recording_movie);
    MovieFinishOutput();

    gRecording_mouse_disabled = 1;
    gNext_replay_record_state = 5;
    MovieRecordFrame(&g_screen, 10);
    ExpectInt("state 5 enables the mouse", gRecording_mouse_disabled, 0);
}

/* Invariant: a write error aborts the take (state 10, "movie error"), and the cleanup state returns the recorder to
 * idle (state 0) so the record button works again; the original asm does the same. */
static void test_recorder_error_aborts_and_recovers(void) {
    SetupRecorder(kScreenW, "c2_movie_no_such_dir/clip", 2);
    FillScreen(1);
    PDInitTimer();
    ExpectInt("CreateMovie (the file is created on the first frame)", CreateMovie(), 0);
    gNext_replay_record_state = 4;
    MovieRecordFrame(&g_screen, 60);
    ExpectInt("aborting", gNext_replay_record_state, 10);
    ExpectInt("error message", gStatus_message_1, eMiscString_movie_error);
    ExpectInt("error detail", gStatus_message_2, eMiscString_aborting);

    MovieRecordFrame(&g_screen, 10);
    ExpectInt("back to idle", gNext_replay_record_state, 0);
    ExpectInt("counter not consumed by a take with no frames", gQuicktime_movie_counter, 2);
    ExpectInt("writer released", MovieOutputFrameCount(), 0);
}

/* Invariant: stopping only acts on a recording in progress; otherwise it just clears the status message. */
static void test_recorder_stop_without_recording(void) {
    SetupRecorder(kScreenW, "c2_movie_test_stop", 3);
    gShow_status_message = 1;
    gNext_replay_record_state = 0;
    ExpectInt("returns 1", MovieStopRecordingIfNecessary(), 1);
    ExpectInt("message cleared", gShow_status_message, 0);
    ExpectInt("state unchanged", gNext_replay_record_state, 0);
    ExpectInt("counter unchanged", gQuicktime_movie_counter, 3);
}

/* Invariant: saving, which MovieStopRecordingIfNecessary does for a recording in progress, leaves a finished movie and
 * no open writer, and the next take gets a new number. */
static void test_recorder_saves_movie(void) {
    static const char path[] = "c2_movie_test_save004.MOV";
    tParsed_movie parsed;
    uint16_t* frames;
    uint8_t* data;

    SetupRecorder(kScreenW, "c2_movie_test_save", 4);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    FillScreen(3);
    ExpectInt("frame", GenerateOneMovieFrame(&g_screen), 0);
    MovieSaveRecording();
    ExpectInt("writer released", MovieOutputFrameCount(), 0);
    ExpectInt("counter advanced", gQuicktime_movie_counter, 5);
    frames = LoadMovie(path, &parsed, &data);
    if (ExpectTrue("valid movie", frames != NULL)) {
        ExpectInt("width", parsed.width, kScreenW);
    }
    free(frames);
    free(data);
    remove(path);
}

#endif /* C2_HAVE_SDL3_MOVIE */

static const tC2_test g_tests[] = {
    C2_TEST(codec_key_frame_exact_bytes),
    C2_TEST(codec_unchanged_frame_is_one_skip_line),
    C2_TEST(codec_key_frames_round_trip),
    C2_TEST(codec_respects_run_and_literal_limits),
    C2_TEST(codec_delta_codes_band_and_long_skips),
    C2_TEST(codec_random_sequences_round_trip),
    C2_TEST(codec_rejects_bad_arguments),
    C2_TEST(codec_settings_and_compressor_mapping),
#ifdef C2_HAVE_SDL3_MOVIE
    C2_TEST(writer_writes_playable_animation_movie),
    C2_TEST(writer_raw_codec_stores_big_endian_pixels),
    C2_TEST(writer_key_frame_schedule),
    C2_TEST(writer_offsets_are_absolute),
    C2_TEST(writer_empty_movie_writes_nothing),
    C2_TEST(writer_failed_frame_is_rolled_back),
    C2_TEST(writer_file_is_created_on_first_frame),
    C2_TEST(writer_rejects_bad_arguments),
    C2_TEST(writer_mac_time_is_current),
    C2_TEST(recorder_available_without_quicktime),
    C2_TEST(recorder_init_movie),
    C2_TEST(recorder_captures_screen_frames),
    C2_TEST(recorder_honours_compressor_option),
    C2_TEST(recorder_banner_rearms_key_frame),
    C2_TEST(recorder_empty_take_keeps_counter),
    C2_TEST(recorder_frame_pacing),
    C2_TEST(recorder_start_states),
    C2_TEST(recorder_error_aborts_and_recovers),
    C2_TEST(recorder_stop_without_recording),
    C2_TEST(recorder_saves_movie),
#endif
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("movie", g_tests, argc, argv, NULL);
}
