/* Action Replay movie export tests (moviewriter.c, and the portable recorder in video.c / movie.c).
 *
 * Non-matching builds record replays as a PNG frame sequence instead of a QuickTime movie. Two layers:
 *
 *  1. The encoder in isolation ("encoder_*", "writer_*"): 555 -> RGB24 conversion, PNG framing (every chunk's CRC,
 *     the zlib stream and the scanlines are re-read independently with zlib), frame file names and the sequence
 *     writer, all on synthetic buffers.
 *  2. The recorder state machine around it ("recorder_*"): InitQuickTimeStuff, CreateMovie, GenerateOneMovieFrame,
 *     MovieRecordFrame's frame pacing and error path, driven with a synthetic 8-bit screen and palette. These need
 *     neither game data, a window nor a renderer; the banner (a data file) and MovieStopRecordingAndSave's two
 *     RenderAFrame calls (a renderer) are the parts that cannot run here.
 *
 * Frame files are written into the working directory and removed again. */
/* zlib first: the QuickTime headers pulled in by video.h define __MACTYPES__, which makes zconf.h skip its Byte typedef. */
#include <zlib.h>

#include "globvars.h"
#include "globvrpb.h"
#include "grafdata.h"
#include "movie.h"
#include "moviewriter.h"
#include "platform.h"
#include "video.h"

#include "test_harness.h"

#include <brender/brender.h>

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

/* ---- helpers ---- */

/* Stores a 0RRRRRGGGGGBBBBB colour the way the recorder does: byte-swapped (QuickTime is big-endian). */
static uint16_t Stored555(unsigned r, unsigned g, unsigned b) {
    unsigned value = (r << 10) | (g << 5) | b;

    return (uint16_t)(((value & 0xff) << 8) | (value >> 8));
}

static unsigned Expand5(unsigned v) {
    return (v << 3) | (v >> 2);
}

static unsigned ReadBE32(const unsigned char* p) {
    return ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16) | ((unsigned)p[2] << 8) | p[3];
}

/* Independent PNG reader: checks the signature, the IHDR and every chunk CRC (zlib crc32), inflates the IDAT data and
 * removes the (all-zero) scanline filter bytes. Returns 0 when the stream is a valid 8-bit RGB PNG whose
 * rows all use filter 0; pWidth, pHeight and pRGB (pCapacity bytes) are then filled in. */
static int DecodePng(const unsigned char* pPng, size_t pSize, int* pWidth, int* pHeight, unsigned char* pRGB, size_t pCapacity) {
    static const unsigned char signature[8] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n' };
    size_t pos = 8;
    unsigned char* idat = NULL;
    size_t idat_size = 0;
    unsigned char* raw;
    uLongf raw_size;
    int width = 0, height = 0, seen_iend = 0, ok = 1, y;
    size_t row_bytes;

    if (pSize < 8 || memcmp(pPng, signature, 8) != 0) {
        return 1;
    }
    while (pos + 12 <= pSize && !seen_iend) {
        unsigned length = ReadBE32(pPng + pos);
        const unsigned char* type = pPng + pos + 4;
        const unsigned char* data = pPng + pos + 8;
        unsigned crc;

        if (pos + 12 + length > pSize) {
            ok = 0;
            break;
        }
        crc = (unsigned)crc32(crc32(0L, NULL, 0), type, length + 4);
        if (crc != ReadBE32(data + length)) {
            ok = 0;
            break;
        }
        if (memcmp(type, "IHDR", 4) == 0) {
            if (length != 13 || data[8] != 8 || data[9] != 2 || data[10] != 0 || data[11] != 0 || data[12] != 0) {
                ok = 0;
                break;
            }
            width = (int)ReadBE32(data);
            height = (int)ReadBE32(data + 4);
        } else if (memcmp(type, "IDAT", 4) == 0) {
            idat = realloc(idat, idat_size + length);
            memcpy(idat + idat_size, data, length);
            idat_size += length;
        } else if (memcmp(type, "IEND", 4) == 0) {
            seen_iend = 1;
        }
        pos += 12 + length;
    }
    if (!ok || !seen_iend || width <= 0 || height <= 0 || idat == NULL || pos != pSize) {
        free(idat);
        return 1;
    }
    row_bytes = (size_t)width * 3 + 1;
    raw_size = (uLongf)(row_bytes * (size_t)height);
    raw = malloc(raw_size);
    if (uncompress(raw, &raw_size, idat, (uLong)idat_size) != Z_OK || raw_size != row_bytes * (size_t)height
            || (size_t)width * (size_t)height * 3 > pCapacity) {
        free(raw);
        free(idat);
        return 1;
    }
    for (y = 0; y < height; y++) {
        if (raw[(size_t)y * row_bytes] != 0) {
            ok = 0;
        }
        memcpy(pRGB + (size_t)y * (size_t)width * 3, raw + (size_t)y * row_bytes + 1, (size_t)width * 3);
    }
    free(raw);
    free(idat);
    *pWidth = width;
    *pHeight = height;
    return ok ? 0 : 1;
}

/* Reads a whole file into a malloc'ed buffer; NULL if it does not exist. */
static unsigned char* ReadFile(const char* pPath, size_t* pSize) {
    FILE* f = fopen(pPath, "rb");
    unsigned char* data;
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

/* Decodes the frame file <pStem>_<pFrame>.png; returns 0 on success. */
static int LoadFrame(const char* pStem, int pFrame, int* pWidth, int* pHeight, unsigned char* pRGB, size_t pCapacity) {
    char path[C2_MOVIE_PATH_MAX];
    size_t size;
    unsigned char* png;
    int result;

    C2MovieFormatFramePath(path, sizeof(path), pStem, pFrame);
    png = ReadFile(path, &size);
    if (png == NULL) {
        return 1;
    }
    result = DecodePng(png, size, pWidth, pHeight, pRGB, pCapacity);
    free(png);
    return result;
}

static int FrameExists(const char* pStem, int pFrame) {
    char path[C2_MOVIE_PATH_MAX];
    FILE* f;

    C2MovieFormatFramePath(path, sizeof(path), pStem, pFrame);
    f = fopen(path, "rb");
    if (f != NULL) {
        fclose(f);
    }
    return f != NULL;
}

static void RemoveFrames(const char* pStem, int pCount) {
    char path[C2_MOVIE_PATH_MAX];
    int i;

    for (i = 1; i <= pCount; i++) {
        C2MovieFormatFramePath(path, sizeof(path), pStem, i);
        remove(path);
    }
}

/* ---- encoder ---- */

/* Invariant: the byte-swapped 555 values the recorder stores expand to the matching RGB888, with full-scale 31
 * reaching exactly 255 and 0 staying 0, whatever the host byte order. */
static void test_encoder_converts_555_big_endian(void) {
    const uint16_t src[6] = {
        Stored555(0, 0, 0), Stored555(31, 31, 31), Stored555(31, 0, 0),
        Stored555(0, 31, 0), Stored555(0, 0, 31), Stored555(16, 8, 1),
    };
    unsigned char rgb[18];

    C2MovieConvert555BEToRGB24(rgb, src, 6);
    ExpectInt("black r", rgb[0], 0);
    ExpectInt("black g", rgb[1], 0);
    ExpectInt("black b", rgb[2], 0);
    ExpectInt("white r", rgb[3], 255);
    ExpectInt("white g", rgb[4], 255);
    ExpectInt("white b", rgb[5], 255);
    ExpectInt("red r", rgb[6], 255);
    ExpectInt("red g", rgb[7], 0);
    ExpectInt("red b", rgb[8], 0);
    ExpectInt("green g", rgb[10], 255);
    ExpectInt("green r", rgb[9], 0);
    ExpectInt("blue b", rgb[14], 255);
    ExpectInt("mixed r", rgb[15], (long long)Expand5(16));
    ExpectInt("mixed g", rgb[16], (long long)Expand5(8));
    ExpectInt("mixed b", rgb[17], (long long)Expand5(1));
}

/* Invariant: every distinct 555 value maps to a distinct, correctly ordered RGB triple (no channel bleed). */
static void test_encoder_converts_every_555_value(void) {
    enum { N = 0x8000 };
    uint16_t* src = malloc(N * sizeof(uint16_t));
    unsigned char* rgb = malloc(N * 3);
    unsigned v, bad = 0;

    for (v = 0; v < N; v++) {
        src[v] = Stored555(v >> 10, (v >> 5) & 31, v & 31);
    }
    C2MovieConvert555BEToRGB24(rgb, src, N);
    for (v = 0; v < N; v++) {
        if (rgb[3 * v] != Expand5(v >> 10) || rgb[3 * v + 1] != Expand5((v >> 5) & 31) || rgb[3 * v + 2] != Expand5(v & 31)) {
            bad++;
        }
    }
    ExpectInt("mismatching values", bad, 0);
    free(src);
    free(rgb);
}

/* Invariant: the PNG is a structurally valid file (signature, CRCs, IEND last) that decodes to exactly the input,
 * for sizes that are not multiples of anything convenient. */
static void test_encoder_png_round_trips(void) {
    static const int sizes[][2] = { { 1, 1 }, { 37, 23 }, { 320, 240 }, { 641, 3 } };
    size_t i;

    for (i = 0; i < sizeof(sizes) / sizeof(sizes[0]); i++) {
        int w = sizes[i][0], h = sizes[i][1], dw = 0, dh = 0, x, y;
        size_t png_size = 0, n = (size_t)w * h * 3;
        unsigned char* rgb = malloc(n);
        unsigned char* back = malloc(n);
        unsigned char* png;
        char what[64];

        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                rgb[((size_t)y * w + x) * 3 + 0] = (unsigned char)(x * 7 + y);
                rgb[((size_t)y * w + x) * 3 + 1] = (unsigned char)(y * 13);
                rgb[((size_t)y * w + x) * 3 + 2] = (unsigned char)((x ^ y) * 5);
            }
        }
        png = C2MovieEncodePNG(rgb, w, h, &png_size);
        sprintf(what, "%dx%d encodes", w, h);
        if (ExpectTrue(what, png != NULL)) {
            sprintf(what, "%dx%d decodes", w, h);
            ExpectInt(what, DecodePng(png, png_size, &dw, &dh, back, n), 0);
            ExpectInt("width", dw, w);
            ExpectInt("height", dh, h);
            sprintf(what, "%dx%d pixels", w, h);
            ExpectTrue(what, memcmp(rgb, back, n) == 0);
        }
        free(png);
        free(rgb);
        free(back);
    }
}

/* Invariant: flat colour compresses (the encoder really deflates rather than storing). */
static void test_encoder_png_compresses_flat_image(void) {
    enum { W = 320, H = 240 };
    unsigned char* rgb = calloc(W * H, 3);
    size_t png_size = 0;
    unsigned char* png = C2MovieEncodePNG(rgb, W, H, &png_size);

    if (ExpectTrue("encodes", png != NULL)) {
        ExpectAtMost("png size for a black 320x240 frame", (double)png_size, 2000.0);
    }
    free(png);
    free(rgb);
}

/* Invariant: out-of-range sizes and missing buffers are rejected, not encoded. */
static void test_encoder_rejects_bad_arguments(void) {
    unsigned char px[3] = { 1, 2, 3 };
    size_t size = 123;

    ExpectPtr("zero width", C2MovieEncodePNG(px, 0, 1, &size), NULL);
    ExpectInt("size cleared on failure", (long long)size, 0);
    ExpectPtr("negative height", C2MovieEncodePNG(px, 1, -1, &size), NULL);
    ExpectPtr("too wide", C2MovieEncodePNG(px, C2_MOVIE_MAX_DIMENSION + 1, 1, &size), NULL);
    ExpectPtr("no pixels", C2MovieEncodePNG(NULL, 1, 1, &size), NULL);
    ExpectPtr("no size out", C2MovieEncodePNG(px, 1, 1, NULL), NULL);
}

/* Invariant: frame names are `<stem>_<5-digit number>.png` and an over-long stem fails instead of truncating. */
static void test_encoder_formats_frame_paths(void) {
    char buf[32];
    char tiny[8];

    ExpectInt("ok", C2MovieFormatFramePath(buf, sizeof(buf), "MOVIE007", 1), 0);
    ExpectStr("first frame", buf, "MOVIE007_00001.png");
    ExpectInt("ok big", C2MovieFormatFramePath(buf, sizeof(buf), "m", 12345), 0);
    ExpectStr("five digits", buf, "m_12345.png");
    ExpectInt("too small", C2MovieFormatFramePath(tiny, sizeof(tiny), "MOVIE007", 1), 1);
    ExpectStr("left empty", tiny, "");
    ExpectInt("negative frame", C2MovieFormatFramePath(buf, sizeof(buf), "m", -1), 1);
    ExpectInt("null stem", C2MovieFormatFramePath(buf, sizeof(buf), NULL, 1), 1);
}

/* ---- sequence writer ---- */

/* Invariant: each WriteFrame creates the next numbered file with that frame's pixels, and frames are counted. */
static void test_writer_writes_numbered_frames(void) {
    enum { W = 5, H = 3 };
    static const char stem[] = "c2_movie_test_writer";
    tC2_movie_writer writer;
    uint16_t frame[W * H];
    unsigned char rgb[W * H * 3];
    int dw = 0, dh = 0, i, f;

    ExpectInt("open", C2MovieWriter_Open(&writer, stem, W, H), 0);
    ExpectInt("is open", writer.is_open, 1);
    ExpectInt("no file before first frame", FrameExists(stem, 1), 0);
    for (f = 0; f < 3; f++) {
        for (i = 0; i < W * H; i++) {
            frame[i] = Stored555((unsigned)(f * 10 + i) & 31, (unsigned)(i * 3) & 31, (unsigned)(31 - f));
        }
        ExpectInt("write", C2MovieWriter_WriteFrame555BE(&writer, frame), 0);
        ExpectInt("count", writer.frame_count, f + 1);
        if (ExpectInt("decode", LoadFrame(stem, f + 1, &dw, &dh, rgb, sizeof(rgb)), 0)) {
            ExpectInt("frame width", dw, W);
            ExpectInt("frame height", dh, H);
            for (i = 0; i < W * H; i++) {
                unsigned r = (unsigned)(f * 10 + i) & 31, g = (unsigned)(i * 3) & 31, b = (unsigned)(31 - f);

                if (rgb[3 * i] != Expand5(r) || rgb[3 * i + 1] != Expand5(g) || rgb[3 * i + 2] != Expand5(b)) {
                    ExpectInt("pixel of frame", i, -1);
                    break;
                }
            }
        }
    }
    ExpectInt("no fourth file", FrameExists(stem, 4), 0);
    C2MovieWriter_Close(&writer);
    ExpectInt("closed", writer.is_open, 0);
    ExpectInt("close is idempotent", (C2MovieWriter_Close(&writer), writer.is_open), 0);
    RemoveFrames(stem, 3);
}

/* Invariant: bad arguments never open a writer, and an unopened writer refuses frames. */
static void test_writer_rejects_bad_use(void) {
    tC2_movie_writer writer;
    uint16_t px[4] = { 0, 0, 0, 0 };
    char long_stem[C2_MOVIE_PATH_MAX + 8];

    memset(long_stem, 'a', sizeof(long_stem));
    long_stem[sizeof(long_stem) - 1] = '\0';
    ExpectInt("empty stem", C2MovieWriter_Open(&writer, "", 2, 2), 1);
    ExpectInt("zero size", C2MovieWriter_Open(&writer, "x", 0, 2), 1);
    ExpectInt("oversized", C2MovieWriter_Open(&writer, "x", 2, C2_MOVIE_MAX_DIMENSION + 1), 1);
    ExpectInt("stem too long", C2MovieWriter_Open(&writer, long_stem, 2, 2), 1);
    ExpectInt("still closed", writer.is_open, 0);
    ExpectInt("write while closed", C2MovieWriter_WriteFrame555BE(&writer, px), 1);
    ExpectInt("null writer", C2MovieWriter_WriteFrame555BE(NULL, px), 1);
    C2MovieWriter_Close(NULL);
}

/* Invariant: a frame that cannot be written (missing directory) fails and is not counted, so the recorder aborts
 * instead of silently dropping frames. */
static void test_writer_reports_unwritable_destination(void) {
    tC2_movie_writer writer;
    uint16_t px[4] = { 0, 0, 0, 0 };

    ExpectInt("open does not touch disk", C2MovieWriter_Open(&writer, "c2_movie_no_such_dir/clip", 2, 2), 0);
    ExpectInt("write fails", C2MovieWriter_WriteFrame555BE(&writer, px), 1);
    ExpectInt("not counted", writer.frame_count, 0);
    C2MovieWriter_Close(&writer);
}

/* ---- recorder (video.c / movie.c) ---- */

#ifndef CARPOCALYPSE2_MATCHING

enum { kScreenW = 16, kScreenH = 200 };

static tGraf_data g_graf;
static br_pixelmap g_screen;
static br_pixelmap g_palette_map;
static br_uint_32 g_palette[256];
static uint8_t g_screen_pixels[kScreenW * kScreenH];
static br_pixelmap* g_back_screen;

/* Puts the globals the recorder reads into a known state: an 8-bit mode (the converter then reads 200 rows of
 * the screen through the palette), a deterministic palette, no banner and a fresh frame-buffer cache. */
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

/* Expected RGB of palette index pIndex after the 555 reduction FUN_004e1400 applies. */
static void ExpectedRgb(unsigned pIndex, unsigned char pRGB[3]) {
    br_uint_32 c = g_palette[pIndex];

    pRGB[0] = (unsigned char)Expand5((c >> 19) & 0x1f);
    pRGB[1] = (unsigned char)Expand5((c >> 11) & 0x1f);
    pRGB[2] = (unsigned char)Expand5((c >> 3) & 0x1f);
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

/* Invariant: CreateMovie opens the sequence, GenerateOneMovieFrame writes the screen through the palette, and
 * finishing the recording advances the movie counter so the next take gets a new name. Also covers a resolution
 * change between takes (the frame buffer is reallocated rather than overrun). */
static void test_recorder_captures_screen_frames(void) {
    static const char stem7[] = "c2_movie_test_rec007";
    static const char stem8[] = "c2_movie_test_rec008";
    unsigned char rgb[kScreenW * kScreenH * 3];
    int dw = 0, dh = 0, i, bad;

    SetupRecorder(kScreenW, "c2_movie_test_rec", 7);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    FillScreen(3);
    ExpectInt("frame 1", GenerateOneMovieFrame(&g_screen), 0);
    FillScreen(90);
    ExpectInt("frame 2", GenerateOneMovieFrame(&g_screen), 0);

    if (ExpectInt("load frame 2", LoadFrame(stem7, 2, &dw, &dh, rgb, sizeof(rgb)), 0)) {
        ExpectInt("width", dw, kScreenW);
        ExpectInt("height", dh, kScreenH);
        for (i = 0, bad = 0; i < kScreenW * kScreenH; i++) {
            unsigned char want[3];

            ExpectedRgb((uint8_t)(i * 7 + 90), want);
            bad += memcmp(rgb + 3 * i, want, 3) != 0;
        }
        ExpectInt("pixels differing from palette lookup", bad, 0);
    }
    if (ExpectInt("load frame 1", LoadFrame(stem7, 1, &dw, &dh, rgb, sizeof(rgb)), 0)) {
        unsigned char want[3];

        ExpectedRgb(3, want);
        ExpectTrue("frame 1 keeps its own content", memcmp(rgb, want, 3) == 0);
    }
    MovieFinishOutput();
    ExpectInt("counter advanced after a recorded take", gQuicktime_movie_counter, 8);

    /* second take, half the width */
    g_graf.width = kScreenW / 2;
    ExpectInt("CreateMovie take 2", CreateMovie(), 0);
    FillScreen(5);
    ExpectInt("take 2 frame", GenerateOneMovieFrame(&g_screen), 0);
    if (ExpectInt("load take 2", LoadFrame(stem8, 1, &dw, &dh, rgb, sizeof(rgb)), 0)) {
        ExpectInt("take 2 width", dw, kScreenW / 2);
        ExpectInt("take 2 height", dh, kScreenH);
    }
    MovieFinishOutput();
    ExpectInt("counter after take 2", gQuicktime_movie_counter, 9);
    ExpectInt("finishing twice is harmless", (MovieFinishOutput(), gQuicktime_movie_counter), 9);
    RemoveFrames(stem7, 2);
    RemoveFrames(stem8, 1);
}

/* Invariant: a take that wrote no frame does not consume a movie number. */
static void test_recorder_empty_take_keeps_counter(void) {
    SetupRecorder(kScreenW, "c2_movie_test_empty", 4);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    MovieFinishOutput();
    ExpectInt("counter unchanged", gQuicktime_movie_counter, 4);
    ExpectInt("no banner means no files", FrameExists("c2_movie_test_empty004", 1), 0);
}

/* Invariant: WriteBannerFrame does nothing, successfully, when the banner is disabled or no recording is open. */
static void test_recorder_banner_disabled_is_a_no_op(void) {
    SetupRecorder(kScreenW, "c2_movie_test_banner", 0);
    ExpectInt("closed writer", WriteBannerFrame(), 0);
    ExpectInt("CreateMovie with banner disabled", CreateMovie(), 0);
    ExpectInt("banner disabled", WriteBannerFrame(), 0);
    MovieFinishOutput();
    ExpectInt("nothing written", FrameExists("c2_movie_test_banner000", 1), 0);
}

/* Invariant: MovieRecordFrame's pacing matches the original: a frame is emitted each time at least 55 ms
 * (1000/18, 0x37 in the asm) of game time has accumulated, and the remainder carries over. The C port used `>`,
 * which dropped a frame when the period was exactly 55 ms. */
static void test_recorder_frame_pacing(void) {
    static const char stem[] = "c2_movie_test_pace000";

    SetupRecorder(kScreenW, "c2_movie_test_pace", 0);
    FillScreen(1);
    ExpectInt("CreateMovie", CreateMovie(), 0);
    gNext_replay_record_state = 4;

    MovieRecordFrame(&g_screen, 54);
    ExpectInt("54 ms: no frame yet", FrameExists(stem, 1), 0);
    ExpectInt("54 ms carried", (int)gRecording_time, 54);

    MovieRecordFrame(&g_screen, 1);
    ExpectInt("exactly 55 ms: one frame", FrameExists(stem, 1), 1);
    ExpectInt("only one", FrameExists(stem, 2), 0);
    ExpectInt("nothing left over", (int)gRecording_time, 0);

    MovieRecordFrame(&g_screen, 120);
    ExpectInt("120 ms: two more frames", FrameExists(stem, 3), 1);
    ExpectInt("not three", FrameExists(stem, 4), 0);
    ExpectInt("remainder", (int)gRecording_time, 10);
    ExpectInt("still recording", gNext_replay_record_state, 4);

    gRecording_paused = 1;
    MovieRecordFrame(&g_screen, 500);
    ExpectInt("paused: no more frames", FrameExists(stem, 4), 0);
    ExpectInt("paused: time untouched", (int)gRecording_time, 10);

    MovieFinishOutput();
    RemoveFrames(stem, 3);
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
 * idle (state 0) so the record button works again; the original asm does the same. The C port left it stuck at 10. */
static void test_recorder_error_aborts_and_recovers(void) {
    SetupRecorder(kScreenW, "c2_movie_no_such_dir/clip", 2);
    FillScreen(1);
    PDInitTimer();
    ExpectInt("CreateMovie (nothing is written yet)", CreateMovie(), 0);
    gNext_replay_record_state = 4;
    MovieRecordFrame(&g_screen, 60);
    ExpectInt("aborting", gNext_replay_record_state, 10);
    ExpectInt("error message", gStatus_message_1, eMiscString_movie_error);
    ExpectInt("error detail", gStatus_message_2, eMiscString_aborting);

    MovieRecordFrame(&g_screen, 10);
    ExpectInt("back to idle", gNext_replay_record_state, 0);
    ExpectInt("counter not consumed by a take with no frames", gQuicktime_movie_counter, 2);
    ExpectInt("writer released", (MovieFinishOutput(), gQuicktime_movie_counter), 2);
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

#endif /* !CARPOCALYPSE2_MATCHING */

static const tC2_test g_tests[] = {
    C2_TEST(encoder_converts_555_big_endian),
    C2_TEST(encoder_converts_every_555_value),
    C2_TEST(encoder_png_round_trips),
    C2_TEST(encoder_png_compresses_flat_image),
    C2_TEST(encoder_rejects_bad_arguments),
    C2_TEST(encoder_formats_frame_paths),
    C2_TEST(writer_writes_numbered_frames),
    C2_TEST(writer_rejects_bad_use),
    C2_TEST(writer_reports_unwritable_destination),
#ifndef CARPOCALYPSE2_MATCHING
    C2_TEST(recorder_available_without_quicktime),
    C2_TEST(recorder_init_movie),
    C2_TEST(recorder_captures_screen_frames),
    C2_TEST(recorder_empty_take_keeps_counter),
    C2_TEST(recorder_banner_disabled_is_a_no_op),
    C2_TEST(recorder_frame_pacing),
    C2_TEST(recorder_start_states),
    C2_TEST(recorder_error_aborts_and_recovers),
    C2_TEST(recorder_stop_without_recording),
#endif
};

int main(int argc, char** argv) {
    BrV1dbBeginWrapper_Float();
    return C2_RUN_TESTS("movie", g_tests, argc, argv, NULL);
}
