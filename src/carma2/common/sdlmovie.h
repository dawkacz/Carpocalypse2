#ifndef GUARD_SDLMOVIE_H
#define GUARD_SDLMOVIE_H

/*
 * Action Replay movie writer for non-matching builds: QuickTime `.MOV` output through SDL3's SDL_IOStream.
 *
 * The original game recorded replays with QuickTime 3 (a Windows DLL the port does not link) into one flattened
 * `<stem><NNN>.MOV` per take, using a 16-bit RGB555 pixmap and, by default, the QuickTime "Animation" codec.
 * SDL3 has no video encoder (its IOStream, surface and camera APIs move bytes and pixels, they do not compress
 * video), so this module writes the same kind of file itself:
 *
 *   - container: a QuickTime movie (`ftyp 'qt  '`, `wide`, `mdat`, then `moov` written on close), one video
 *     track, media timescale 1000 and 55 units per frame -- the original's 0x3e8 / 0x37, i.e. ~18 fps;
 *   - codec 'rle ' (QuickTime Animation, 16-bit): lossless run-length coding. A key frame starts the movie and
 *     follows every C2_MOVIE_KEYFRAME_INTERVAL frames (or C2SdlMovie_RequestKeyFrame); the others only code the
 *     lines and pixels that changed since the previous frame, like the original's temporal compression
 *     (key frame rate 15);
 *   - codec 'raw ' (QuickTime "None", 16-bit): uncompressed big-endian RGB555, for the "raw" compressor option.
 *
 * Both codecs take 16-bit big-endian xRGB1555, which is exactly what the recorder's frame buffer holds, so frames
 * are stored without colour conversion. The files play in VLC, mpv, ffmpeg/ffplay and QuickTime.
 *
 * All file access goes through SDL_IOStream (SDL_IOFromFile for the game, SDL_IOFromDynamicMem in the tests), so
 * the writer runs without a window or SDL_Init, and without game state, identically on 32-bit and 64-bit hosts.
 * The output stream must be seekable: the `mdat` size and atom sizes are patched in place.
 *
 * Non-matching builds only. The stream half needs SDL3 (C2_HAVE_SDL3_MOVIE, set by CMake whenever SDL3 is found,
 * which the SDL3 platform guarantees); see C2SdlMovie_IsAvailable.
 */

#include <stddef.h>
#include <stdint.h>

struct SDL_IOStream;

/* QuickTime media timescale of the movie track: time values are in milliseconds, like the original's. */
#define C2_MOVIE_TIMESCALE 1000
/* Duration of one frame in timescale units: the original recorder emitted a frame per 1000/18 ms (0x37). */
#define C2_MOVIE_FRAME_DURATION (1000 / 18)
/* Key frame distance of the Animation codec, from the original CompressSequenceBegin call (keyFrameRate 15). */
#define C2_MOVIE_KEYFRAME_INTERVAL 15

/* Largest frame edge accepted (QuickTime stores frame sizes as 16-bit values; this also keeps sizes small). */
#define C2_MOVIE_MAX_DIMENSION 16384

/* Capacity of a movie path buffer, including the NUL terminator. */
#define C2_MOVIE_PATH_MAX 512

/* QuickTime codec FourCCs the writer can produce (the same codes as gQuickTime_compressor_options). */
#define C2_MOVIE_CODEC_ANIMATION 0x726c6520u /* 'rle ' */
#define C2_MOVIE_CODEC_RAW 0x72617720u       /* 'raw ' */

/* Seconds between the QuickTime epoch (1904-01-01 UTC) and the Unix epoch. */
#define C2_MOVIE_MAC_EPOCH_OFFSET 2082844800u

/* Encoding parameters of one movie. Fill with C2SdlMovie_DefaultSettings and override fields as needed. */
typedef struct tC2_movie_settings {
    uint32_t codec;          /* C2_MOVIE_CODEC_ANIMATION or C2_MOVIE_CODEC_RAW */
    int keyframe_interval;   /* Animation: a key frame every N frames (1 = key frames only); ignored for raw */
    uint32_t timescale;      /* time units per second of the movie and its media */
    uint32_t frame_duration; /* duration of every frame, in timescale units (non-zero) */
    uint32_t quality;        /* QuickTime codecQuality (0..0x400) recorded in the sample description only */
    uint32_t mac_time;       /* creation/modification time, seconds since 1904-01-01 UTC (0 = unknown) */
} tC2_movie_settings;

/* An open movie. Opaque; create with C2SdlMovie_Open / C2SdlMovie_OpenIO and release with C2SdlMovie_Close. */
typedef struct tC2_sdl_movie tC2_sdl_movie;

/* Returns 1 when movie files can be written (the build has SDL3, C2_HAVE_SDL3_MOVIE), 0 otherwise. Without SDL3
 * the open functions always fail; the codec functions (settings, bound, frame encoder) work in every build. */
int C2SdlMovie_IsAvailable(void);

/* Fills pSettings with the original recorder's parameters: Animation codec, key frame every 15 frames,
 * timescale 1000, 55 units per frame, normal quality (0x200), no timestamp. */
void C2SdlMovie_DefaultSettings(tC2_movie_settings* pSettings);

/*
 * Maps a QuickTime compressor FourCC (gQuickTime_compressor_code) to a codec this writer produces: 'raw ' stays
 * raw, everything else -- Animation itself, and the lossy codecs the port cannot encode (Video 'rpza', JPEG,
 * Cinepak, ...) -- becomes Animation.
 */
uint32_t C2SdlMovie_CodecForCompressor(uint32_t pQuickTime_code);

/* Returns the current time as seconds since 1904-01-01 UTC (SDL_GetCurrentTime), truncated to 32 bits as
 * version-0 QuickTime atoms store it, or 0 if the clock cannot be read. */
uint32_t C2SdlMovie_CurrentMacTime(void);

/* Upper bound, in bytes, of one Animation-coded pWidth x pHeight frame (C2SdlMovie_EncodeAnimationFrame never
 * writes more). Returns 0 for sizes outside 1..C2_MOVIE_MAX_DIMENSION. */
size_t C2SdlMovie_AnimationFrameBound(int pWidth, int pHeight);

/*
 * Encodes one QuickTime Animation (16-bit) sample: a 4-byte big-endian chunk size, a 2-byte header and, per
 * coded line, a skip byte followed by run / literal / skip opcodes ending in 0xFF, then a final 0 byte.
 *
 * pCurrent holds pWidth * pHeight xRGB1555 values in host order (bit 15 ignored), row-major without padding.
 * pPrevious is NULL for a key frame (every line coded in full); otherwise it is the previously encoded frame and
 * only the band of lines that differ is coded, with pixels equal to pPrevious skipped. An unchanged frame is coded
 * as one line that skips everything, so every sample stays a well-formed band for every decoder.
 *
 * Returns the number of bytes written to pDst, or 0 if the arguments are invalid or pCapacity is smaller than
 * C2SdlMovie_AnimationFrameBound(pWidth, pHeight).
 */
size_t C2SdlMovie_EncodeAnimationFrame(uint8_t* pDst, size_t pCapacity, const uint16_t* pCurrent,
    const uint16_t* pPrevious, int pWidth, int pHeight);

/*
 * Prepares a pWidth x pHeight movie written to the file pPath (UTF-8, created or truncated by SDL_IOFromFile).
 * The file is only created when the first frame is written, so a take that records nothing leaves no file.
 * pSettings may be NULL for the defaults. Returns NULL on bad arguments (empty or over-long path, size out of
 * range, unknown codec, zero timescale or frame duration) or when memory runs out.
 */
tC2_sdl_movie* C2SdlMovie_Open(const char* pPath, int pWidth, int pHeight, const tC2_movie_settings* pSettings);

/*
 * Like C2SdlMovie_Open, but writes to an existing seekable stream from its current position; nothing is written
 * before the first frame. When pClose_io is non-zero, C2SdlMovie_Close closes the stream (also on failure);
 * when it is zero the caller keeps ownership, e.g. to read back an SDL_IOFromDynamicMem buffer.
 */
tC2_sdl_movie* C2SdlMovie_OpenIO(struct SDL_IOStream* pIO, int pClose_io, int pWidth, int pHeight,
    const tC2_movie_settings* pSettings);

/*
 * Appends one frame of pWidth * pHeight pixels as stored in the recorder's frame buffer: each element is the
 * byte-swapped xRGB1555 value FUN_004e1400 produces (big-endian QuickTime order in little-endian memory). The
 * swap is undone arithmetically, so the result does not depend on the host's byte order.
 * Returns 0 on success, non-zero if pMovie is NULL, the file cannot be created or the write fails; a failed
 * frame is not counted and the stream is rewound so the movie stays consistent.
 */
int C2SdlMovie_WriteFrame555BE(tC2_sdl_movie* pMovie, const uint16_t* pPixels);

/* Makes the next frame a key frame, and counts the key frame interval from it (QuickTime's keyFrameRate counts
 * from the last key frame as well). The recorder uses it around the banner, like the original's
 * `gQuicktime_frame_flags = 1`. No effect for the raw codec (every raw frame is a key frame) or NULL. */
void C2SdlMovie_RequestKeyFrame(tC2_sdl_movie* pMovie);

/* Number of frames written so far; 0 for NULL. */
int C2SdlMovie_FrameCount(const tC2_sdl_movie* pMovie);

/*
 * Completes the movie -- patches the `mdat` size (switching to a 64-bit `mdat` header past 4 GiB) and appends
 * the `moov` atom with the sample tables -- then closes the stream if the writer owns it and frees pMovie.
 * A movie with no frames writes nothing. Returns 0 on success, non-zero if finishing the file failed.
 * Safe to call with NULL.
 */
int C2SdlMovie_Close(tC2_sdl_movie* pMovie);

#endif /* GUARD_SDLMOVIE_H */
