#include "video.h"

#include "font.h"

#include "errors.h"

#include "globvars.h"
#include "grafdata.h"
#include "graphics.h"

#include "loading.h"

#include "movie.h"
#ifndef CARPOCALYPSE2_MATCHING
#include "sdlmovie.h"
#endif

#include "platform.h"
#include "utility.h"

#include <FileTypesAndCreators.h>
#include <GXMath.h>
#include <Movies.h>
#include <QTML.h>
#include <Script.h>
#include <TextUtils.h>

#include <string.h>

#include "c2_string.h"
// GLOBAL: CARMA2_HW 0x006a0c24
extern int gQuickTime_initialized;
// GLOBAL: CARMA2_HW 0x006a23b8
int gShow_status_message;

// GLOBAL: CARMA2_HW 0x006a23bc
int gStatus_message_1;

// GLOBAL: CARMA2_HW 0x006a23c0
int gStatus_message_2;

// GLOBAL: CARMA2_HW 0x006a0c50
undefined4 gNext_replay_record_state;

// GLOBAL: CARMA2_HW 0x006a0af0
short gQuicktime_movie_file;

// GLOBAL: CARMA2_HW 0x006a0af8
int gQuicktime_max_compression_size;

// GLOBAL: CARMA2_HW 0x006a0c30
Movie gQuicktime_movie;

// GLOBAL: CARMA2_HW 0x006a0c34
Handle gQuicktime_frame_pixmap_handle;

// GLOBAL: CARMA2_HW 0x006a0c40
Handle gQuicktime_image_description_handle;

// GLOBAL: CARMA2_HW 0x006a0c3c
Handle gQuicktime_compressed_frame_handle;

// GLOBAL: CARMA2_HW 0x006a0c38
void* gQuicktime_compressed_frame_pixels;

// GLOBAL: CARMA2_HW 0x006a0c44
br_uint_16* gQuicktime_frame_pixels;

// GLOBAL: CARMA2_HW 0x006a0c48
br_uint_16* gQuicktime_frame_pixel_conversion_table;

// GLOBAL: CARMA2_HW 0x006a0af4
ImageSequence gQuicktime_image_sequence;

// GLOBAL: CARMA2_HW 0x006a0afc
Media gQuicktime_media;

// GLOBAL: CARMA2_HW 0x006a0c10
Track gQuicktime_track;

// GLOBAL: CARMA2_HW 0x006a0c2c
int gQuicktime_movie_counter;

// GLOBAL: CARMA2_HW 0x006a0b08
struct FSSpec gQt_file_spec;

// GLOBAL: CARMA2_HW 0x006a0c18
struct Rect gQuicktime_rect;

// GLOBAL: CARMA2_HW 0x0065ef2c
int gQuicktime_frame_flags = 1;

// GLOBAL: CARMA2_HW 0x0065ef34
undefined2 DAT_0065ef34;

// GLOBAL: CARMA2_HW 0x006a0c28
int gRecording_paused;

// GLOBAL: CARMA2_HW 0x006a0c54
tU32 gRecording_time;

// GLOBAL: CARMA2_HW 0x006baa28

// GLOBAL: CARMA2_HW 0x006baa28
int gRecording_mouse_disabled;

#ifndef CARPOCALYPSE2_MATCHING
/*
 * Portable Action Replay movie output (non-matching builds only).
 *
 * The original recorder compressed each frame with QuickTime and flattened them into one `.MOV` at the end.
 * Non-matching builds have no QuickTime (external/dummyqt only reports failure), so recording goes through
 * sdlmovie.c instead, which writes the same kind of file through SDL3's SDL_IOStream:
 * `<gQuick_time_movie_path_stub><NNN>.MOV`, a QuickTime movie with one 16-bit video track at 55 ms per frame,
 * coded with QuickTime Animation (or uncompressed for the "raw" compressor option).
 * Intentional departures from the QuickTime path, collected here:
 *  - only the Animation and "raw" compressors exist; the others (video, jpeg, cinepak, ...) record with
 *    Animation, and the "quality" option is only stored as metadata (Animation is coded losslessly);
 *  - the 'QTTMP' temporary movie file and its `.#Res` resource file no longer exist: frames go straight into
 *    the final file, so a take aborted by an error still leaves a playable movie of the frames recorded so far
 *    and the movie counter advances so the next take gets a new name;
 *  - there is no audio track, exactly like the original (its track was video-only);
 *  - a build without SDL3 (Win32 platform) has no movie export, and the record button stays disabled.
 */
static tC2_sdl_movie* gMovie_output;
/* Size in bytes of the buffer currently held in gQuicktime_frame_pixels, so a resolution change reallocates it. */
static size_t gMovie_frame_buffer_bytes;
#endif


#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern C2_NORETURN void C2_HOOK_CDECL BrFailure();
extern void* C2_HOOK_CDECL BrMemAllocate();
extern int C2_HOOK_CDECL FUN_0056a920();
extern OSErr C2_HOOK_CDECL FUN_0056abe0();
extern int C2_HOOK_CDECL FUN_0056b340();
extern short C2_HOOK_CDECL FUN_0056b440();
extern OSErr C2_HOOK_CDECL FUN_0056baa0();
extern Track C2_HOOK_CDECL FUN_0056c640();
extern Media C2_HOOK_CDECL FUN_0056c6e0();
extern int C2_HOOK_CDECL FUN_0056d7e0();
extern int C2_HOOK_CDECL FUN_0056d8a0();
extern short C2_HOOK_CDECL FUN_0056d8c0();
extern void* C2_HOOK_CDECL FUN_0056fde0();
extern int C2_HOOK_CDECL FUN_005705c0();
extern Handle C2_HOOK_CDECL FUN_00570600();
extern void C2_HOOK_CDECL FUN_005707e0();
extern void C2_HOOK_CDECL FUN_00570a40();
extern void C2_HOOK_CDECL FUN_00570ac0();
extern br_pixelmap* C2_HOOK_FASTCALL LoadPixelmap(const char* pPath_name);
extern void C2_HOOK_FASTCALL PDFileDelete(const char* pPath, int pIgnore_read_only);
extern void C2_HOOK_FASTCALL PossibleLock(int pValue);
extern int C2_HOOK_FASTCALL PossibleUnlock(int pValue);
extern void C2_HOOK_CDECL dr_dprintf();
extern tGraf_data* gCurrent_graf_data;
extern int gNbPixelBits;
extern int gQuickTime_compressor_code;
extern int gQuick_time_banner_number;
extern char gQuick_time_banner_texture_name[256];
extern char gQuick_time_temp_path[256];
extern br_pixelmap* gRender_palette;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL PathCat(char* pDestn_str, const char* pStr_1, const char* pStr_2);
extern tPath_name gApplication_path;
extern char gQuick_time_movie_path_stub[256];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern int C2_HOOK_FASTCALL CreateMovie(void);
extern void C2_HOOK_FASTCALL WaitFor(tU32 pDelay);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gData_0065ef48[];
extern char gFloat_0065ef70[];
extern char gString_0065ef90[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchData_0065ef48[];
extern char gMatchFloat_0065ef70[];
extern char gMatchString_0065ef90[];
#endif
// FUNCTION: CARMA2_HW 0x004e2100
int C2_HOOK_FASTCALL GetNextReplayRecordState(void) {
    return gNext_replay_record_state;
}

// FUNCTION: CARMA2_HW 0x004e2110
void C2_HOOK_FASTCALL KillStatusMessage(void) {
    gShow_status_message = 0;
}

// FUNCTION: CARMA2_HW 0x004e1400
void C2_NAKED C2_HOOK_FASTCALL FUN_004e1400(void* pFrame_pixmap_handle, br_pixelmap* pScreen) {
#ifndef CARPOCALYPSE2_MATCHING
    int i;
    int width;
    int height;
    int pixel_step;
    int top;
    int row;
    int col;

    (void)pFrame_pixmap_handle;
    if (gQuicktime_frame_pixel_conversion_table == NULL) {
        gQuicktime_frame_pixel_conversion_table = BrMemAllocate(0x20000, 0xfd);
        if (gNbPixelBits == 0x10) {
            i = 0;
            do {
                unsigned int value;
                br_uint_8 blue;

                value = ((unsigned int)i >> 1) & 0x7fe0;
                blue = (br_uint_8)i;
                value |= blue & 0x1f;
                i++;
                gQuicktime_frame_pixel_conversion_table[i - 1] =
                        ((value & 0xff) << 8) | ((value >> 8) & 0xff);
            } while (i < 0x10000);
        } else {
            br_uint_32* palette;

            palette = gRender_palette->pixels;
            for (i = 0; i < 256; i++) {
                br_uint_32 colour;
                unsigned int value;

                colour = palette[i];
                value = (((colour >> 19) & 0x1f) << 5) | ((colour >> 11) & 0x1f);
                value = (value << 5) | ((colour >> 3) & 0x1f);
                gQuicktime_frame_pixel_conversion_table[i] =
                        ((value & 0xff) << 8) | ((value >> 8) & 0xff);
            }
        }
    }

    PossibleLock(1);
    if (gNbPixelBits == 0x10) {
        width = gCurrent_graf_data->width / 2;
    } else {
        width = gCurrent_graf_data->width;
    }
    height = gCurrent_graf_data->height;
    if (gNbPixelBits == 0x10) {
        height /= 2;
    }

    if (gNbPixelBits == 0x10) {
        pixel_step = 2;
        if (pScreen->height == 200) {
            top = 20;
            height = 200;
            pixel_step = 1;
        } else {
            top = 0;
        }
        row = 0;
        if (height > 0) {
            int destination_offset;

            destination_offset = top * width * 2;
            do {
                if (width > 0) {
                    int source_x;
                    int destination_pixel;

                    source_x = 0;
                    destination_pixel = destination_offset / 2;
                    col = width;
                    do {
                        int source_pixel;

                        source_pixel = (pixel_step * row * (int)pScreen->row_bytes) / 2 + source_x;
                        gQuicktime_frame_pixels[destination_pixel] =
                                gQuicktime_frame_pixel_conversion_table[((br_uint_16*)pScreen->pixels)[source_pixel]];
                        destination_pixel++;
                        source_x += pixel_step;
                        col--;
                    } while (col != 0);
                }
                row++;
                destination_offset += width * 2;
            } while (row < height);
            PossibleUnlock(1);
            return;
        }
    } else {
        row = 0;
        do {
            if (width > 0) {
                col = 0;
                do {
                    int source_pixel;

                    source_pixel = row * (int)pScreen->row_bytes + col;
                    gQuicktime_frame_pixels[row * width + col] =
                            gQuicktime_frame_pixel_conversion_table[((br_uint_8*)pScreen->pixels)[source_pixel]];
                    col++;
                } while (col < width);
            }
            row++;
        } while (row < 200);
    }
    PossibleUnlock(1);
#else
    __asm {
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            sub esp, 0x14
            test eax, eax
            push ebx
            push ebp
            push esi
            push edi
            mov edi, edx
            jne L004e14b4
            push 0xfd
            push 0x20000
            call BrMemAllocate
            mov dword ptr [gQuicktime_frame_pixel_conversion_table], eax
            mov eax, dword ptr [gNbPixelBits]
            add esp, 8
            cmp eax, 0x10
            jne L004e1464
            xor ecx, ecx
    L004e1439:
            mov eax, ecx
            mov dl, cl
            shr eax, 1
            and eax, 0x7fe0
            and edx, 0x1f
            or eax, edx
            xor edx, edx
            mov dl, ah
            inc ecx
            mov dh, al
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            cmp ecx, 0x10000
            mov word ptr [eax + ecx*2 - 2], dx
            jl L004e1439
            jmp L004e14b4
    L004e1464:
            xor ebx, ebx
            xor esi, esi
    L004e1468:
            mov ecx, dword ptr [gRender_palette]
            add esi, 4
            add ebx, 2
            mov edx, dword ptr [ecx + 8]
            mov ecx, dword ptr [edx + esi - 4]
            mov eax, ecx
            mov edx, ecx
            shr eax, 0x13
            and eax, 0x1f
            shr edx, 0xb
            and edx, 0x1f
            shl eax, 5
            shr ecx, 3
            or eax, edx
            mov edx, dword ptr [gQuicktime_frame_pixel_conversion_table]
            and ecx, 0x1f
            shl eax, 5
            or eax, ecx
            xor ecx, ecx
            mov cl, ah
            cmp esi, 0x400
            mov ch, al
            mov word ptr [edx + ebx - 2], cx
            jl L004e1468
    L004e14b4:
            mov ecx, 1
            call PossibleLock
            mov esi, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            cmp esi, 0x10
            jne L004e14da
            mov eax, dword ptr [ecx]
            cdq
            sub eax, edx
            mov ebp, eax
            sar ebp, 1
            jmp L004e14dc
    L004e14da:
            mov ebp, dword ptr [ecx]
    L004e14dc:
            mov eax, dword ptr [ecx + 4]
            cmp esi, 0x10
            mov dword ptr [esp + 0x20], ebp
            jne L004e14ed
            cdq
            sub eax, edx
            sar eax, 1
    L004e14ed:
            cmp esi, 0x10
            mov dword ptr [esp + 0x14], eax
            mov ebx, 2
            jne L004e15bb
            cmp word ptr [edi + 0x36], 0xc8
            jne L004e151c
            mov eax, 0xc8
            mov ecx, 0x14
            mov dword ptr [esp + 0x14], eax
            mov ebx, 1
            jmp L004e151e
    L004e151c:
            xor ecx, ecx
    L004e151e:
            test eax, eax
            mov dword ptr [esp + 0x10], 0
            jle L004e1620
            imul ecx, ebp
            shl ecx, 1
            mov dword ptr [esp + 0x18], ecx
    L004e1537:
            test ebp, ebp
            jle L004e158e
            mov ecx, dword ptr [esp + 0x18]
            xor esi, esi
            mov dword ptr [esp + 0x1c], ebp
    L004e1545:
            mov eax, ebx
            xor ebp, ebp
            imul eax, dword ptr [esp + 0x10]
            movsx edx, word ptr [edi + 0x28]
            imul eax, edx
            cdq
            sub eax, edx
            mov edx, dword ptr [edi + 8]
            sar eax, 1
            add eax, esi
            add ecx, 2
            add esi, ebx
            mov bp, word ptr [edx + eax*2]
            mov eax, dword ptr [gQuicktime_frame_pixel_conversion_table]
            mov dx, word ptr [eax + ebp*2]
            mov eax, dword ptr [gQuicktime_frame_pixels]
            mov word ptr [eax + ecx - 2], dx
            mov eax, dword ptr [esp + 0x1c]
            dec eax
            mov dword ptr [esp + 0x1c], eax
            jne L004e1545
            mov eax, dword ptr [esp + 0x14]
            mov ebp, dword ptr [esp + 0x20]
    L004e158e:
            mov edx, dword ptr [esp + 0x10]
            mov esi, dword ptr [esp + 0x18]
            lea ecx, [ebp + ebp]
            inc edx
            add esi, ecx
            cmp edx, eax
            mov dword ptr [esp + 0x10], edx
            mov dword ptr [esp + 0x18], esi
            jl L004e1537
            mov ecx, 1
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
    L004e15bb:
            xor eax, eax
            mov dword ptr [esp + 0x10], eax
            mov dword ptr [esp + 0x18], eax
    L004e15c5:
            xor eax, eax
            test ebp, ebp
            jle L004e1601
            mov ecx, dword ptr [esp + 0x18]
    L004e15cf:
            movsx edx, word ptr [edi + 0x28]
            mov esi, dword ptr [esp + 0x10]
            xor ebx, ebx
            imul esi, edx
            mov edx, dword ptr [edi + 8]
            add esi, eax
            inc eax
            add ecx, 2
            mov bl, byte ptr [esi + edx]
            mov edx, dword ptr [gQuicktime_frame_pixel_conversion_table]
            mov esi, dword ptr [gQuicktime_frame_pixels]
            cmp eax, ebp
            mov dx, word ptr [edx + ebx*2]
            mov word ptr [esi + ecx - 2], dx
            jl L004e15cf
    L004e1601:
            mov ecx, dword ptr [esp + 0x10]
            mov edx, dword ptr [esp + 0x18]
            lea eax, [ebp + ebp]
            inc ecx
            add edx, eax
            cmp ecx, 0xc8
            mov dword ptr [esp + 0x10], ecx
            mov dword ptr [esp + 0x18], edx
            jl L004e15c5
    L004e1620:
            mov ecx, 1
            call PossibleUnlock
            pop edi
            pop esi
            pop ebp
            pop ebx
            add esp, 0x14
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            mov ax, word ptr [gQuicktime_movie_file]
            sub esp, 0x104
            test ax, ax
            je L004e165a
            push eax
            call CloseMovieFile
            add esp, 4
    L004e165a:
            mov eax, dword ptr [gQuicktime_movie]
            push eax
            call CloseMovieFile
            add esp, 4
            mov edx, 1
            mov ecx, offset gQuick_time_temp_path
            call PDFileDelete
            lea ecx, [esp]
            push offset gQuick_time_temp_path
            push offset gMatchString_0065ef90
            push ecx
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp]
            call PDFileDelete
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            test eax, eax
            je L004e16b8
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], 0
    L004e16b8:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            test eax, eax
            je L004e16d4
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], 0
    L004e16d4:
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            test eax, eax
            je L004e16f0
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], 0
    L004e16f0:
            add esp, 0x104
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004e2120
void C2_HOOK_FASTCALL ShowStatusMessage(int msg1, int msg2) {
    gShow_status_message = 1;
    gStatus_message_1 = msg1;
    gStatus_message_2 = msg2;
}

// FUNCTION: CARMA2_HW 0x004e2190
void C2_HOOK_FASTCALL TidyMovieARDisplay(void) {
    undefined4 state;

    state = gNext_replay_record_state;
    gNext_replay_record_state = 20;
    RenderAFrame(1);
    RenderAFrame(1);
    gNext_replay_record_state = state;
}

#ifndef CARPOCALYPSE2_MATCHING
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

/* Number of frames written to the movie being recorded, or 0 when no movie is open. */
int C2_HOOK_FASTCALL MovieOutputFrameCount(void) {
    return C2SdlMovie_FrameCount(gMovie_output);
}
#endif

/* Tears down the recorder after an aborted recording (state 10 of MovieRecordFrame). */
void C2_HOOK_FASTCALL FreeOffQTshite(void) {
#ifndef CARPOCALYPSE2_MATCHING
    MovieFinishOutput();
#else
    tPath_name path;

    if (gQuicktime_movie_file != 0) {
        CloseMovieFile(gQuicktime_movie_file);
    }
    DisposeMovie(gQuicktime_movie);
    PDFileDelete(gQuick_time_temp_path, 1);
    sprintf(path, "%s.#Res", gQuick_time_temp_path);
    PDFileDelete(path, 1);
    if (gQuicktime_frame_pixmap_handle != NULL) {
        DisposeHandle(gQuicktime_frame_pixmap_handle);
        gQuicktime_frame_pixmap_handle = NULL;
    }
    if (gQuicktime_image_description_handle != NULL) {
        DisposeHandle(gQuicktime_image_description_handle);
        gQuicktime_image_description_handle = NULL;
    }
    if (gQuicktime_compressed_frame_handle != NULL) {
        DisposeHandle(gQuicktime_compressed_frame_handle);
        gQuicktime_compressed_frame_handle = NULL;
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004e2140
int C2_HOOK_FASTCALL GetMovieWidth(void) {
    if (gNbPixelBits == 16) {
        return gCurrent_graf_data->width / 2;
    } else {
        return gCurrent_graf_data->width;
    }
}

// FUNCTION: CARMA2_HW 0x004e2160
int C2_HOOK_FASTCALL GetMovieHeight(void) {
    if (gNbPixelBits == 16) {
        return gCurrent_graf_data->height / 2;
    } else {
        return gCurrent_graf_data->height;
    }
}

// FUNCTION: CARMA2_HW 0x004e0f20
OSErr C2_HOOK_FASTCALL InitMovie(void) {

    gQuicktime_rect.top = 0;
    gQuicktime_rect.left = 0;
    gQuicktime_rect.right = GetMovieWidth();
    gQuicktime_rect.bottom = GetMovieHeight();
#ifndef CARPOCALYPSE2_MATCHING
    /* There is no QuickTime movie file to create.  The original fell back to the application directory when
     * its configured paths were unusable; keep that fallback for the output stem so an empty setting still
     * records somewhere sensible. */
    if (gQuick_time_movie_path_stub[0] == '\0') {
        PathCat(gQuick_time_movie_path_stub, gApplication_path, "MOVIE");
    }
    return noErr;
#endif
    if (CreateMovieFile(&gQt_file_spec, sigMoviePlayer, smCurrentScript, createMovieFileDeleteCurFile, &gQuicktime_movie_file, &gQuicktime_movie) != noErr) {
        PathCat(gQuick_time_temp_path, gApplication_path, "QTTMP");
        PathCat(gQuick_time_movie_path_stub, gApplication_path, "MOVIE");
        return CreateMovieFile(&gQt_file_spec, sigMoviePlayer, smCurrentScript, createMovieFileDeleteCurFile, &gQuicktime_movie_file, &gQuicktime_movie);
    }
}

// FUNCTION: CARMA2_HW 0x004e0fe0
/* Starts a replay-to-movie recording.  Returns 0 on success, non-zero on any error (the caller then shows
 * "movie error" and aborts).
 *
 * Original: created the QuickTime video track, media, frame pixmap and compression buffers, then wrote the
 * banner frames.  Non-matching builds: allocate the 555 frame buffer (resized if the resolution changed since
 * the previous take), open the SDL3 movie writer on `<gQuick_time_movie_path_stub><3-digit counter>.MOV` (the
 * original's "%s%3.3d.MOV" name) with the codec picked by gQuickTime_compressor_code, and write the banner
 * frames.  Fails at once when the build has no movie writer (no SDL3). */
int C2_NAKED C2_HOOK_FASTCALL CreateMovie(void) {
#ifndef CARPOCALYPSE2_MATCHING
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
#else
    __asm {
            push esi
            mov esi, dword ptr [gCurrent_graf_data]
            push edi
            mov edi, dword ptr [gNbPixelBits]
            cmp edi, 0x10
            jne L004e0fff
            mov eax, dword ptr [esi + 4]
            cdq
            sub eax, edx
            mov ecx, eax
            sar ecx, 1
            jmp L004e1002
    L004e0fff:
            mov ecx, dword ptr [esi + 4]
    L004e1002:
            cmp edi, 0x10
            jne L004e1012
            mov eax, dword ptr [esi]
            cdq
            sub eax, edx
            mov esi, eax
            sar esi, 1
            jmp L004e1014
    L004e1012:
            mov esi, dword ptr [esi]
    L004e1014:
            push 0x100
            lea eax, [ecx + ecx]
            push 1
            push eax
            call FUN_0056fde0
            add esp, 8
            lea ecx, [esi + esi]
            push eax
            push 1
            push ecx
            call FUN_0056fde0
            mov edx, dword ptr [gQuicktime_movie]
            add esp, 8
            push eax
            push edx
            call FUN_0056c640
            add esp, 0x10
            mov dword ptr [gQuicktime_track], eax
            call FUN_0056a920
            test ax, ax
            jne L004e124b
            mov eax, dword ptr [gQuicktime_track]
            push 0
            push 0
            push 0x3e8
            push 0x76696465
            push eax
            call FUN_0056c6e0
            add esp, 0x14
            mov dword ptr [gQuicktime_media], eax
            call FUN_0056a920
            test ax, ax
            jne L004e124b
            mov ecx, dword ptr [gQuicktime_media]
            push ecx
            call BeginMediaEdits
            add esp, 4
            test ax, ax
            jne L004e124b
            push 0x32
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov edx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, 0xc
            xor eax, eax
            push offset gQuicktime_max_compression_size
            mov edi, dword ptr [edx]
            push -2
            rep stosd
            stosw
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 0x1e], 0x10
            mov edx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov eax, dword ptr [edx]
            mov word ptr [eax + 0x20], 0x10
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            mov edx, dword ptr [ecx]
            mov word ptr [edx + 0x22], 3
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 0x24], 5
            mov edx, dword ptr [gQuickTime_compressor_code]
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            push edx
            push 0x200
            push 0
            push offset gQuicktime_rect
            push eax
            call FUN_0056d7e0
            add esp, 0x1c
            test ax, ax
            jne L004e124b
            mov ecx, dword ptr [gQuicktime_max_compression_size]
            push ecx
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            push edx
            call FUN_00570a40
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            add esp, 4
            push eax
            call FUN_005707e0
            mov ecx, dword ptr [gQuicktime_compressed_frame_handle]
            add esp, 4
            mov edx, dword ptr [ecx]
            push 4
            mov dword ptr [gQuicktime_compressed_frame_pixels], edx
            call FUN_00570600
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], eax
            call FUN_005705c0
            test ax, ax
            jne L004e124b
            mov eax, dword ptr [gQuicktime_frame_pixels]
            test eax, eax
            jne L004e11f8
            mov edi, dword ptr [gNbPixelBits]
            mov esi, dword ptr [gCurrent_graf_data]
            cmp edi, 0x10
            jne L004e11c6
            mov eax, dword ptr [esi]
            cdq
            sub eax, edx
            mov ecx, eax
            sar ecx, 1
            jmp L004e11c8
    L004e11c6:
            mov ecx, dword ptr [esi]
    L004e11c8:
            mov eax, dword ptr [esi + 4]
            cmp edi, 0x10
            jne L004e11d5
            cdq
            sub eax, edx
            sar eax, 1
    L004e11d5:
            imul eax, ecx
            shl eax, 1
            push 0xfd
            push eax
            call BrMemAllocate
            add esp, 8
            mov dword ptr [gQuicktime_frame_pixels], eax
            test eax, eax
            jne L004e11f8
            mov ax, 1
            pop edi
            pop esi
            ret
    L004e11f8:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov ecx, dword ptr [gQuickTime_compressor_code]
            mov dx, word ptr [DAT_0065ef34]
            push eax
            push 0xc0
            push 0
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            push 0xf
            push 0x200
            push 0x200
            push -2
            push ecx
            push edx
            push offset gQuicktime_rect
            push offset gQuicktime_rect
            push 0
            push eax
            push offset gQuicktime_image_sequence
            call FUN_0056d8a0
            add esp, 0x38
            test ax, ax
            jne L004e124b
            call L004e1250
    L004e124b:
            pop edi
            pop esi
            ret
            nop
            nop
    L004e1250:
            mov eax, dword ptr [gQuick_time_banner_number]
            sub esp, 8
            test eax, eax
            push ebx
            push esi
            push edi
            je L004e13e4
            mov ecx, offset gQuick_time_banner_texture_name
            call LoadPixelmap
            mov esi, eax
            test esi, esi
            je L004e13e4
            cmp word ptr [esi + 0x34], 0x140
            jne L004e1287
            cmp word ptr [esi + 0x36], 0xc8
            je L004e1294
    L004e1287:
            push offset gMatchFloat_0065ef70
            call BrFailure
            add esp, 4
    L004e1294:
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov edx, dword ptr [gQuicktime_frame_pixels]
            mov ecx, dword ptr [eax]
            mov dword ptr [ecx], edx
            mov eax, dword ptr [gNbPixelBits]
            cmp eax, 0x10
            jne L004e12bb
            mov eax, dword ptr [gCurrent_graf_data]
            mov eax, dword ptr [eax]
            cdq
            sub eax, edx
            sar eax, 1
            jmp L004e12c3
    L004e12bb:
            mov ecx, dword ptr [gCurrent_graf_data]
            mov eax, dword ptr [ecx]
    L004e12c3:
            lea edx, [eax + eax]
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            mov ecx, dword ptr [eax]
            mov word ptr [ecx + 4], dx
            mov ebx, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            cmp ebx, 0x10
            jne L004e12ed
            mov eax, dword ptr [ecx]
            cdq
            sub eax, edx
            mov edi, eax
            sar edi, 1
            jmp L004e12ef
    L004e12ed:
            mov edi, dword ptr [ecx]
    L004e12ef:
            mov eax, dword ptr [ecx + 4]
            cmp ebx, 0x10
            jne L004e12fc
            cdq
            sub eax, edx
            sar eax, 1
    L004e12fc:
            mov ecx, eax
            xor eax, eax
            imul ecx, edi
            mov edi, dword ptr [gQuicktime_frame_pixels]
            shl ecx, 1
            mov edx, ecx
            shr ecx, 2
            rep stosd
            mov ecx, edx
            xor edx, edx
            and ecx, 3
            rep stosb
            mov dx, word ptr [esi + 0x34]
            xor eax, eax
            mov al, byte ptr [esi + 0x2c]
            xor ecx, ecx
            mov cx, word ptr [esi + 0x36]
            push eax
            push ecx
            push edx
            push offset gMatchData_0065ef48
            call dr_dprintf
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            add esp, 0x10
            mov edx, esi
            call FUN_004e1400
            xor esi, esi
    L004e1349:
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            lea eax, [esp + 0xf]
            push 0
            push eax
            mov eax, dword ptr [edx]
            mov edx, dword ptr [gQuicktime_image_sequence]
            lea ecx, [esp + 0x18]
            push ecx
            mov ecx, dword ptr [gQuicktime_frame_pixmap_handle]
            push eax
            push 0xc0
            push offset gQuicktime_rect
            push ecx
            push edx
            call FUN_0056d8c0
            add esp, 0x20
            test ax, ax
            jne L004e13da
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov edx, dword ptr [esp + 0x10]
            push 0
            push 0
            mov ecx, dword ptr [eax]
            push 1
            mov dword ptr [ecx + 0x2c], edx
            mov eax, dword ptr [gQuicktime_image_description_handle]
            mov edx, dword ptr [gQuicktime_compressed_frame_handle]
            push eax
            mov eax, dword ptr [eax]
            push 0x37
            mov ecx, dword ptr [eax + 0x2c]
            mov eax, dword ptr [gQuicktime_media]
            push ecx
            push 0
            push edx
            push eax
            call FUN_0056b440
            add esp, 0x24
            test ax, ax
            jne L004e13da
            inc esi
            cmp esi, 0x12
            jl L004e1349
            mov dword ptr [gQuicktime_frame_flags], 1
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L004e13da:
            movsx eax, ax
            pop edi
            pop esi
            pop ebx
            add esp, 8
            ret
    L004e13e4:
            pop edi
            pop esi
            mov dword ptr [gQuicktime_frame_flags], 1
            xor eax, eax
            pop ebx
            add esp, 8
            ret
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
            nop
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004e1c70
/* Captures the current frame.  Returns 0 on success, non-zero on error (the recorder then aborts).
 * Non-matching builds convert the screen to the shared 555 frame buffer and append it to the movie through
 * the SDL3 writer (which codes it as one QuickTime sample); the QuickTime frame pixmap, compressor and media
 * sample are not involved. */
short C2_HOOK_FASTCALL GenerateOneMovieFrame(br_pixelmap* pScreen) {
#ifndef CARPOCALYPSE2_MATCHING
    if (gMovie_output == NULL) {
        return 1;
    }
    /* FUN_004e1400 takes the lock itself; file I/O must not run while the screen is locked. */
    FUN_004e1400(NULL, pScreen);
    return C2SdlMovie_WriteFrame555BE(gMovie_output, gQuicktime_frame_pixels) != 0;
#else
    int frame_flags;
    int pixmap_width;
    int frame_size;
    char codec_info;
    short result;

    if (gQuicktime_frame_flags != 0) {
        frame_flags = 0xc0;
        gQuicktime_frame_flags = 0;
    } else {
        frame_flags = 0x40;
    }
    PossibleLock(1);
    *(void**)(*gQuicktime_frame_pixmap_handle) = gQuicktime_frame_pixels;
    if (gNbPixelBits == 16) {
        pixmap_width = gCurrent_graf_data->width / 2;
    } else {
        pixmap_width = gCurrent_graf_data->width;
    }
    *(short*)(*gQuicktime_frame_pixmap_handle + 4) = pixmap_width * 2;
    FUN_004e1400(gQuicktime_frame_pixmap_handle, pScreen);
    result = FUN_0056d8c0(gQuicktime_image_sequence, gQuicktime_frame_pixmap_handle,
            &gQuicktime_rect, frame_flags, *gQuicktime_compressed_frame_handle,
            &frame_size, &codec_info, 0);
    if (result != 0) {
        PossibleUnlock(1);
        return result;
    }
    *(int*)(*gQuicktime_image_description_handle + 0x2c) = frame_size;
    result = FUN_0056b440(gQuicktime_media, gQuicktime_compressed_frame_handle, 0,
            *(int*)(*gQuicktime_image_description_handle + 0x2c),
            0x37, gQuicktime_image_description_handle, 1, 0, 0);
    if (result != 0) {
        PossibleUnlock(1);
        return result;
    }
    PossibleUnlock(1);
    return 0;
#endif
}

/* The original movie had a single video track and no audio, and its recorder never called a sound hook, so
 * there is nothing to intercept; these remain as documented no-ops for the declarations in video.h. */
void C2_HOOK_FASTCALL TrapS3SoundOutput(void) {
}

void C2_HOOK_FASTCALL FreeS3SoundOutput(void) {
}

/*
 * Writes the "Action Replay" banner at the start and end of a recording (original code at 0x004e1250, reached
 * from CreateMovie and from MovieStopRecordingIfNecessary).  Loads the banner pixelmap named by
 * gQuick_time_banner_texture_name (disabled when gQuick_time_banner_number is 0), converts it into the shared
 * 555 frame buffer and emits it as 18 identical frames, i.e. about one second of movie.  Returns 0 on success
 * or when there is no banner, non-zero if a frame could not be written.
 *
 * Departures from the original (non-matching builds): a banner that is missing or not 320x200 is skipped with a
 * log line where the original called BrFailure and killed the game; the banner pixelmap is freed afterwards
 * where the original leaked it.  Like the original's `gQuicktime_frame_flags = 1`, the frame after the banner
 * (or after the call, when there is no banner) is forced to be a key frame.
 */
int C2_HOOK_FASTCALL WriteBannerFrame(void) {
#ifndef CARPOCALYPSE2_MATCHING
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
#else
    // Placeholder implementation - the matching build's CreateMovie asm carries the banner code inline.
    return 0;
#endif
}

// FUNCTION: CARMA2_HW 0x004e1da0
int C2_NAKED C2_HOOK_FASTCALL MovieRecordFrame(br_pixelmap *pScreen, int pFrame_period) {
#ifndef CARPOCALYPSE2_MATCHING
    tU32 remaining;

    switch (gNext_replay_record_state) {
    case 1:
        gNext_replay_record_state = 2;
        return 0;
    case 2:
        WaitFor(2000);
        if (InitMovie()) {
            gNext_replay_record_state = 10;
            ShowStatusMessage(eMiscString_movie_error, eMiscString_aborting);
            return 0;
        }
        gNext_replay_record_state = 3;
        ShowStatusMessage(eMiscString_initialising_movie, eMiscString_please_wait);
        return 0;
    case 3:
        if (CreateMovie()) {
            gNext_replay_record_state = 10;
            ShowStatusMessage(eMiscString_movie_error, eMiscString_aborting);
            return 0;
        }
        gNext_replay_record_state = 4;
        ShowStatusMessage(eMiscString_recording_movie, 0);
        return 0;
    case 4:
        if (!gRecording_paused) {
            remaining = gRecording_time + pFrame_period;
            gRecording_paused = 0;
            /* The original loops while at least 55 ms (0x37) of game time are owed, i.e. `>=`, not `>`. */
            for (; remaining >= 1000 / 18; remaining -= 1000 / 18) {
                if (GenerateOneMovieFrame(pScreen) != 0) {
                    gNext_replay_record_state = 10;
                    ShowStatusMessage(eMiscString_movie_error, eMiscString_aborting);
                    return 0;
                }
            }
            gRecording_time = remaining;
            return 0;
        }
        break;
    case 5:
        gRecording_mouse_disabled = 0;
        return 0;
    case 10:
        WaitFor(2000);
        FreeOffQTshite();
        /* The original returns to the idle state once the failed recording is cleaned up, so the record
         * button works again. */
        gNext_replay_record_state = 0;
        return 0;
    }
    return 0;
#else
    __asm {
            mov eax, dword ptr [gNext_replay_record_state]
            sub esp, 0x104
            dec eax
            push ebx
            push esi
            push edi
            cmp eax, 0x13
            mov esi, edx
            mov edi, ecx
            ja L004e20bb
            xor ecx, ecx
            mov cl, byte ptr [eax + 0x4e20e8]
            jmp dword ptr [ecx*4 + 0x4e20c8]
            mov dword ptr [gNext_replay_record_state], 2
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov ecx, 0x7d0
            call WaitFor
            mov esi, dword ptr [gNbPixelBits]
            mov ecx, dword ptr [gCurrent_graf_data]
            xor ebx, ebx
            cmp esi, 0x10
            mov word ptr [gQuicktime_rect], bx
            mov word ptr [gQuicktime_rect+0x2], bx
            mov eax, dword ptr [ecx]
            jne L004e1e13
            cdq
            sub eax, edx
            sar eax, 1
    L004e1e13:
            mov word ptr [gQuicktime_rect+0x6], ax
            mov eax, dword ptr [ecx + 4]
            cmp esi, 0x10
            jne L004e1e26
            cdq
            sub eax, edx
            sar eax, 1
    L004e1e26:
            push offset gQuicktime_movie
            push offset gQuicktime_movie_file
            push 0x80000000
            push -2
            push 0x54564f44
            push offset gQt_file_spec
            mov word ptr [gQuicktime_rect+0x4], ax
            call CreateMovieFile
            add esp, 0x18
            cmp ax, bx
            je L004e1edc
            push 0x65ef40
            mov edx, offset gApplication_path
            mov ecx, offset gQuick_time_temp_path
            call PathCat
            mov edx, offset gApplication_path
            mov ecx, offset gQuick_time_movie_path_stub
            push 0x65ef38
            call PathCat
            push offset gQuicktime_movie
            push offset gQuicktime_movie_file
            push 0x80000000
            push -2
            push 0x54564f44
            push offset gQt_file_spec
            call CreateMovieFile
            add esp, 0x18
            cmp ax, bx
            je L004e1edc
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1edc:
            mov dword ptr [gNext_replay_record_state], 3
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x115
            mov dword ptr [gStatus_message_2], 0x118
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            call CreateMovie
            xor ebx, ebx
            cmp ax, bx
            je L004e1f50
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1f50:
            mov dword ptr [gNext_replay_record_state], 4
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x117
            mov dword ptr [gStatus_message_2], ebx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov eax, dword ptr [gRecording_paused]
            xor ebx, ebx
            cmp eax, ebx
            jne L004e20bb
            add esi, dword ptr [gRecording_time]
            cmp esi, 0x37
            jb L004e1fae
    L004e1f9a:
            mov ecx, edi
            call GenerateOneMovieFrame
            cmp ax, bx
            jne L004e1fc0
            sub esi, 0x37
            cmp esi, 0x37
            jae L004e1f9a
    L004e1fae:
            mov dword ptr [gRecording_time], esi
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
    L004e1fc0:
            mov dword ptr [gNext_replay_record_state], 0xa
            mov dword ptr [gShow_status_message], 1
            mov dword ptr [gStatus_message_1], 0x11c
            mov dword ptr [gStatus_message_2], 0x11d
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov ecx, 0x7d0
            call WaitFor
            mov ax, word ptr [gQuicktime_movie_file]
            xor ebx, ebx
            cmp ax, bx
            mov dword ptr [gNext_replay_record_state], ebx
            je L004e201a
            push eax
            call CloseMovieFile
            add esp, 4
    L004e201a:
            mov edx, dword ptr [gQuicktime_movie]
            push edx
            call CloseMovieFile
            add esp, 4
            mov edx, 1
            mov ecx, offset gQuick_time_temp_path
            call PDFileDelete
            lea eax, [esp + 0xc]
            push offset gQuick_time_temp_path
            push offset gMatchString_0065ef90
            push eax
            call sprintf
            add esp, 0xc
            mov edx, 1
            lea ecx, [esp + 0xc]
            call PDFileDelete
            mov eax, dword ptr [gQuicktime_frame_pixmap_handle]
            cmp eax, ebx
            je L004e2075
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_frame_pixmap_handle], ebx
    L004e2075:
            mov eax, dword ptr [gQuicktime_image_description_handle]
            cmp eax, ebx
            je L004e208d
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_image_description_handle], ebx
    L004e208d:
            mov eax, dword ptr [gQuicktime_compressed_frame_handle]
            cmp eax, ebx
            je L004e20bb
            push eax
            call DisposeHandle
            add esp, 4
            mov dword ptr [gQuicktime_compressed_frame_handle], ebx
            xor eax, eax
            pop edi
            pop esi
            pop ebx
            add esp, 0x104
            ret
            mov dword ptr [gRecording_mouse_disabled], 0
    L004e20bb:
            pop edi
            pop esi
            xor eax, eax
            pop ebx
            add esp, 0x104
            ret
            nop
            _emit 0xcb
            _emit 0x1d
            _emit 0x4e
            _emit 0x00
            _emit 0xe1
            _emit 0x1d
            _emit 0x4e
            _emit 0x00
            _emit 0x10
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0x80
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0xb1
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0xf4
            _emit 0x1f
            _emit 0x4e
            _emit 0x00
            _emit 0xbb
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0xbb
            _emit 0x20
            _emit 0x4e
            _emit 0x00
            _emit 0x00
            _emit 0x01
            _emit 0x02
            _emit 0x03
            _emit 0x04
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x05
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x07
            _emit 0x06
            _emit 0x90
            _emit 0x90
            _emit 0x90
            _emit 0x90
    }
#endif
}

// FUNCTION: CARMA2_HW 0x004e7350
void C2_HOOK_FASTCALL DrawStatusMessage(int pReplay_only) {
    int x;
    int y;

    if (gShow_status_message != 0) {
        if (gNext_replay_record_state == 4) {
            x = gCurrent_graf_data->field_0x350;
            y = gCurrent_graf_data->field_0x354;
            if (pReplay_only == 0) {
                DRPixelmapText(gBack_screen, x, y, &gFonts[1], GetMiscString(gStatus_message_1), gBack_screen->width);
            }
        } else {
            x = gCurrent_graf_data->width / 2;
            y = gCurrent_graf_data->height / 2;
            DRPixelmapCentredText(gBack_screen, x, y - 0x40, &gFonts[4], GetMiscString(gStatus_message_1));
            if (gStatus_message_2 != 0) {
                DRPixelmapCentredText(gBack_screen, x, y - 0x20, &gFonts[6], GetMiscString(gStatus_message_2));
            }
        }
    }
}
