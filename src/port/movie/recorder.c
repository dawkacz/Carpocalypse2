/*
 * Action Replay movie recorder, in place of the game's QuickTime one: see recorder.h.
 *
 * The original recorder compressed each frame with QuickTime and flattened them into one `.MOV` at the end.
 * The port has no QuickTime (external/dummyqt only reports failure), so recording goes through sdlmovie.c
 * instead, which writes the same kind of file through SDL3's SDL_IOStream:
 * `<gQuick_time_movie_path_stub><NNN>.MOV`, a QuickTime movie with one 16-bit video track at 55 ms per frame,
 * coded with QuickTime Animation (or uncompressed for the "raw" compressor option).
 * docs/deviations.md lists what differs from the QuickTime path.
 */
#include "recorder.h"

#include "sdlmovie.h"

#include "c2_fn.h"
#include "errors.h"
#include "globvars.h"
#include "graphics.h"
#include "loading.h"
#include "movie.h"
#include "utility.h"
#include "video.h"

#include "brender/brender.h"

#include <stdio.h>
#include <string.h>

extern int gQuickTime_initialized;
extern int gQuicktime_movie_counter;
extern struct Rect gQuicktime_rect;

/* The movie being recorded, or NULL. */
static tC2_sdl_movie* gMovie_output;
/* Size in bytes of the buffer currently held in gQuicktime_frame_pixels, so a resolution change reallocates it. */
static size_t gMovie_frame_buffer_bytes;

/* Wraps the original (0x004e1700), which only enables the Action Replay record button when QuickTime starts.  Here
 * the button needs a movie writer instead: only a build without SDL3 keeps it disabled. */
void C2_HOOK_CDECL InitQuickTimeStuff(void) {
    InitQuickTimeStuff__original();
    gQuickTime_initialized = C2SdlMovie_IsAvailable();
}

/*
 * Completes the current movie file, if any (writes its `moov` index and closes it), and releases the writer.
 * The movie counter advances only when at least one frame was written, so an abort before the first frame does
 * not burn a movie number (and leaves no file: sdlmovie.c creates it on the first frame).  Safe to call when no
 * recording is open (the error path and the normal stop both reach it).
 */
void C2_HOOK_FASTCALL MovieFinishOutput(void) {
    if (gMovie_output == NULL) {
        return;
    }
    if (C2SdlMovie_FrameCount(gMovie_output) > 0) {
        gQuicktime_movie_counter++;
    }
    if (C2SdlMovie_Close(gMovie_output) != 0) {
        dr_dprintf("Action Replay movie: could not finish the movie file");
    }
    gMovie_output = NULL;
}

int C2_HOOK_FASTCALL MovieOutputFrameCount(void) {
    return C2SdlMovie_FrameCount(gMovie_output);
}

/* Replaces the original (part of MovieRecordFrame, 0x004e1da0): cleans up after an aborted recording.  There are no
 * QuickTime handles or temporary files to release. */
void C2_HOOK_FASTCALL FreeOffQTshite(void) {
    MovieFinishOutput();
}

/* Replaces the original (0x004e0f20), which creates the temporary QuickTime movie file.  There is none here.
 * The original falls back to the application directory when its configured paths are unusable; keep that for the
 * output stem, so an empty setting still records somewhere sensible.  Always succeeds. */
short C2_HOOK_FASTCALL InitMovie(void) {
    gQuicktime_rect.top = 0;
    gQuicktime_rect.left = 0;
    gQuicktime_rect.right = GetMovieWidth();
    gQuicktime_rect.bottom = GetMovieHeight();
    if (gQuick_time_movie_path_stub[0] == '\0') {
        PathCat(gQuick_time_movie_path_stub, gApplication_path, "MOVIE");
    }
    return noErr;
}

/* Replaces the original (0x004e0fe0): starts a replay-to-movie recording.  Returns 0 on success, non-zero on any
 * error (the caller then shows "movie error" and aborts).
 *
 * Allocates the 555 frame buffer (resized if the resolution changed since the previous take), opens the movie writer
 * on `<gQuick_time_movie_path_stub><3-digit counter>.MOV` (the original's "%s%3.3d.MOV" name) with the codec picked by
 * gQuickTime_compressor_code, and writes the banner frames.  Fails at once when the build has no movie writer (no
 * SDL3). */
int C2_HOOK_FASTCALL CreateMovie(void) {
    int width;
    int height;
    size_t frame_bytes;
    char path[C2_MOVIE_PATH_MAX];
    tC2_movie_settings settings;

    if (!C2SdlMovie_IsAvailable()) {
        return 1;
    }

    width = GetMovieWidth();
    height = GetMovieHeight();
    if (width <= 0 || height <= 0 || width > C2_MOVIE_MAX_DIMENSION || height > C2_MOVIE_MAX_DIMENSION) {
        return 1;
    }
    frame_bytes = (size_t)width * (size_t)height * sizeof(br_uint_16);
    if (gQuicktime_frame_pixels != NULL && gMovie_frame_buffer_bytes != frame_bytes) {
        BrMemFree(gQuicktime_frame_pixels);
        gQuicktime_frame_pixels = NULL;
    }
    if (gQuicktime_frame_pixels == NULL) {
        gQuicktime_frame_pixels = BrMemAllocate(frame_bytes, 0xfd);
        if (gQuicktime_frame_pixels == NULL) {
            return 1;
        }
        gMovie_frame_buffer_bytes = frame_bytes;
    }
    /* The original left the fresh buffer uninitialised; clear it so any rows the 8-bit converter does not
     * cover (it only fills 200 rows) come out black rather than as random heap contents. */
    memset(gQuicktime_frame_pixels, 0, frame_bytes);

    MovieFinishOutput();
    if (snprintf(path, sizeof(path), "%s%03d.MOV", gQuick_time_movie_path_stub, gQuicktime_movie_counter) >= (int)sizeof(path)) {
        return 1;
    }
    C2SdlMovie_DefaultSettings(&settings);
    settings.codec = C2SdlMovie_CodecForCompressor((uint32_t)gQuickTime_compressor_code);
    if (settings.codec != (uint32_t)gQuickTime_compressor_code && gQuickTime_compressor_code != 0) {
        dr_dprintf("Action Replay movie: compressor '%s' is not available, recording with Animation", gQuick_time_compressor);
    }
    /* gQuickTime_quality_code is -1 until the record button has resolved the "quality" option. */
    if (gQuickTime_quality_code >= 0 && gQuickTime_quality_code <= 0x400) {
        settings.quality = (uint32_t)gQuickTime_quality_code;
    }
    settings.mac_time = C2SdlMovie_CurrentMacTime();
    gMovie_output = C2SdlMovie_Open(path, width, height, &settings);
    if (gMovie_output == NULL) {
        return 1;
    }
    if (WriteBannerFrame() != 0) {
        MovieFinishOutput();
        return 1;
    }
    return 0;
}

/* Replaces the original (0x004e1c70): captures the current frame.  Returns 0 on success, non-zero on error (the
 * recorder then aborts).  Converts the screen to the shared 555 frame buffer and appends it to the movie, which codes it
 * as one QuickTime sample. */
short C2_HOOK_FASTCALL GenerateOneMovieFrame(br_pixelmap* pScreen) {
    if (gMovie_output == NULL) {
        return 1;
    }
    /* FUN_004e1400 takes the lock itself; file I/O must not run while the screen is locked. */
    FUN_004e1400(NULL, pScreen);
    return C2SdlMovie_WriteFrame555BE(gMovie_output, gQuicktime_frame_pixels) != 0;
}

/*
 * Writes the "Action Replay" banner at the start and end of a recording (original code at 0x004e1250, reached
 * from CreateMovie and from MovieStopRecordingIfNecessary).  Loads the banner pixelmap named by
 * gQuick_time_banner_texture_name (disabled when gQuick_time_banner_number is 0), converts it into the shared
 * 555 frame buffer and emits it as 18 identical frames, i.e. about one second of movie.  Returns 0 on success
 * or when there is no banner, non-zero if a frame could not be written.
 *
 * Departures from the original: a banner that is missing or not 320x200 is skipped with a
 * log line where the original called BrFailure and killed the game; the banner pixelmap is freed afterwards
 * where the original leaked it.  Like the original's `gQuicktime_frame_flags = 1`, the frame after the banner
 * (or after the call, when there is no banner) is forced to be a key frame.
 */
int C2_HOOK_FASTCALL WriteBannerFrame(void) {
    enum { kBanner_frame_count = 18 };
    br_pixelmap* banner;
    int i;

    if (gMovie_output == NULL || gQuicktime_frame_pixels == NULL) {
        return 0;
    }
    C2SdlMovie_RequestKeyFrame(gMovie_output);
    if (gQuick_time_banner_number == 0) {
        return 0;
    }
    banner = LoadPixelmap(gQuick_time_banner_texture_name);
    if (banner == NULL) {
        return 0;
    }
    if (banner->width != 320 || banner->height != 200) {
        dr_dprintf("Banner '%s' is %dx%d, expected 320x200: skipping it", gQuick_time_banner_texture_name, (int)banner->width, (int)banner->height);
        BrPixelmapFree(banner);
        return 0;
    }
    memset(gQuicktime_frame_pixels, 0, gMovie_frame_buffer_bytes);
    FUN_004e1400(NULL, banner);
    BrPixelmapFree(banner);
    /* The first banner frame is a key frame (requested above); the 17 repeats code as empty delta frames. */
    for (i = 0; i < kBanner_frame_count; i++) {
        if (C2SdlMovie_WriteFrame555BE(gMovie_output, gQuicktime_frame_pixels) != 0) {
            return 1;
        }
    }
    C2SdlMovie_RequestKeyFrame(gMovie_output);
    return 0;
}

void C2_HOOK_FASTCALL MovieSaveRecording(void) {
    WriteBannerFrame();
    /* The frames went into the final `.MOV` as they were captured, so closing the writer is all that is left. */
    MovieFinishOutput();
}
