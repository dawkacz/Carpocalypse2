#ifndef GUARD_MOVIEWRITER_H
#define GUARD_MOVIEWRITER_H

/*
 * Portable Action Replay movie encoder (non-matching builds).
 *
 * The original game recorded replay movies through QuickTime (a Windows-only DLL that the port does not link),
 * producing one flattened `.MOV` file per recording.  This module replaces that back end with a PNG frame
 * sequence: every captured frame is encoded as a lossless 8-bit RGB PNG named `<stem>_<NNNNN>.png`
 * (frame numbers start at 1).  A sequence can be turned into a video with any modern tool, e.g.
 *     ffmpeg -framerate 1000/55 -i MOVIE000_%05d.png -c:v libx264 -pix_fmt yuv420p MOVIE000.mp4
 *
 * The module is deliberately free of game state (no BRender, no globals) so it behaves identically on 32-bit
 * and 64-bit targets and can be unit-tested with synthetic buffers.  Only zlib (already a dependency of the
 * port) is used.
 */

#include <stddef.h>
#include <stdint.h>

/* Capture rate of the original recorder: it emitted a frame every 1000/18 ms of game time. */
#define C2_MOVIE_FRAMES_PER_SECOND 18

/* Largest frame edge accepted by the encoder (keeps every size computation far from overflow). */
#define C2_MOVIE_MAX_DIMENSION 16384

/* Capacity of the frame path buffer, including the NUL terminator. */
#define C2_MOVIE_PATH_MAX 512

/* An open PNG sequence.  Zero-initialise (or use C2MovieWriter_Open) before use. */
typedef struct tC2_movie_writer {
    int is_open;               /* non-zero between a successful Open and Close */
    int width;                 /* frame width in pixels */
    int height;                /* frame height in pixels */
    int frame_count;           /* number of frames written so far */
    char stem[C2_MOVIE_PATH_MAX]; /* path prefix of every frame, without the `_NNNNN.png` suffix */
    unsigned char* rgb;        /* scratch RGB24 copy of the frame being encoded (width * height * 3 bytes) */
} tC2_movie_writer;

/*
 * Expands pPixel_count QuickTime-style 555 pixels to packed RGB24.
 *
 * Each source element is the 16-bit integer the replay recorder stores in its frame buffer: a 0RRRRRGGGGGBBBBB
 * value whose two bytes were swapped to big-endian order (see FUN_004e1400 / the 555 lookup table in video.c).
 * The swap is undone arithmetically, so the result does not depend on the host's endianness.  5-bit channels
 * are widened to 8 bits by bit replication so full-scale 31 maps to 255.
 *
 * pDst needs 3 * pPixel_count bytes; the output byte order is R, G, B.
 */
void C2MovieConvert555BEToRGB24(unsigned char* pDst, const uint16_t* pSrc, size_t pPixel_count);

/*
 * Encodes packed RGB24 (row-major, no padding) as a PNG held in a newly malloc'ed buffer.
 * Returns the buffer (release with free) and stores its length in *pSize, or returns NULL when the size is out
 * of range or memory runs out.  The image is 8-bit truecolour, filter 0 on every row and a single IDAT chunk,
 * compressed with zlib's fastest level because frames are encoded while the game is running.
 */
unsigned char* C2MovieEncodePNG(const unsigned char* pRGB24, int pWidth, int pHeight, size_t* pSize);

/*
 * Formats the path of a frame: `<pStem>_<pFrame_number as 5 digits>.png`.
 * Returns 0 on success and non-zero if the result does not fit in pSize bytes (pBuffer is then left empty).
 */
int C2MovieFormatFramePath(char* pBuffer, size_t pSize, const char* pStem, int pFrame_number);

/*
 * Begins a sequence of pWidth x pHeight frames whose files share the prefix pStem.  No file is created until
 * the first frame is written.  Returns 0 on success, non-zero on bad arguments or out-of-memory.
 */
int C2MovieWriter_Open(tC2_movie_writer* pWriter, const char* pStem, int pWidth, int pHeight);

/*
 * Appends one frame taken from pWidth * pHeight 555 pixels in the format of C2MovieConvert555BEToRGB24.
 * Returns 0 on success, non-zero if the writer is not open, or encoding or writing the PNG failed
 * (the frame is then not counted).
 */
int C2MovieWriter_WriteFrame555BE(tC2_movie_writer* pWriter, const uint16_t* pPixels);

/* Finishes the sequence and releases its scratch memory.  Safe to call on a closed or zeroed writer. */
void C2MovieWriter_Close(tC2_movie_writer* pWriter);

#endif /* GUARD_MOVIEWRITER_H */
