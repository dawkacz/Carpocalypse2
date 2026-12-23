#include "movie.h"

#include "utility.h"
#include "globvars.h"

#include "globvrpb.h"

#include "sound.h"

#include "video.h"

#include "graphics.h"

#include "platform.h"

#ifndef CARPOCALYPSE2_MATCHING
#include "sdlmovie.h"
#endif

#include <QTML.h>
#include <Movies.h>

#include <FileTypesAndCreators.h>

#include <GXMath.h>

#include <Script.h>

#include <TextUtils.h>

#include "c2_string.h"

extern Movie gQuicktime_movie;
extern ImageSequence gQuicktime_image_sequence;
extern Media gQuicktime_media;
extern Track gQuicktime_track;
extern int gQuicktime_movie_counter;
extern Handle gQuicktime_frame_pixmap_handle;
extern Handle gQuicktime_image_description_handle;
extern Handle gQuicktime_compressed_frame_handle;
extern void (C2_HOOK_CDECL *gQuickTime_trap_callback)();
extern void (C2_HOOK_CDECL *gQuickTime_trap_dispatcher)();

// GLOBAL: CARMA2_HW 0x006a0c24
int gQuickTime_initialized;

// GLOBAL: CARMA2_HW 0x00705440
char gQuick_time_temp_path[256];

// GLOBAL: CARMA2_HW 0x00705240
char gQuick_time_movie_path_stub[256];

// GLOBAL: CARMA2_HW 0x00705340
char gQuick_time_banner_texture_name[256];

// GLOBAL: CARMA2_HW 0x0065ef28
int gQuickTime_quality_code = -1;

// GLOBAL: CARMA2_HW 0x0065ed30
const tQuickTime_name_code gQuickTime_compressor_options[8] = {
    { "animation", 0x726c6520 },
    { "video", 0x72707a61 },
    { "jpeg", 0x6a706567 },
    { "raw", 0x72617720 },
    { "flic", 0x666c6963 },
    { "gif", 0x67696620 },
    { "cinepak", 0x63766964 },
    { "compactvideo", 0x63647663 },
};

// GLOBAL: CARMA2_HW 0x0065ee50
const tQuickTime_name_code gQuickTime_quality_options[6] = {
    { "normal", 0x200 },
    { "min", 0x0 },
    { "low", 0x100 },
    { "high", 0x300 },
    { "max", 0x3ff },
    { "lossless", 0x400 },
};

// GLOBAL: CARMA2_HW 0x006a0c4c
int gQuickTime_compressor_code;

char gDefault_quick_time_quality[] = "normal";

char gDefault_quick_time_compressor[] = "animation";

// Create555BELookupTable

// Convert565BrPixelmapTo555BigEndianPixmap

// SwapPixelmapBytePairs

// WriteBannerFrame

// Allocate555BackScreen

// GetCompressorQualityFromOptions

// GetCompressorTypeFromOptions

// InitMovie

// CreateMovie

// MovieStartNewMovie

// MovieStopRecordingAndSave

// FreeOffQTshite

/*
 * Finishes the current recording: shows the "post processing" message, writes the closing banner frames and
 * closes the movie output.  Does nothing unless a recording is in progress (state 4), exactly like the original
 * MovieStopRecordingIfNecessary at 0x004e1a20, which this implements for non-matching builds.  Always returns 1.
 *
 * Original: after the banner it ended the QuickTime image sequence and media edits, inserted the media into
 * the track, flattened the movie into `<stem><counter>.MOV` and deleted the temporary movie file.  Here the
 * frames already went into the final `.MOV` as they were captured, so closing the writer (MovieFinishOutput,
 * which appends the `moov` index) is all that is left.
 * The matching build does this work in MovieStopRecordingIfNecessary's asm and never calls this function.
 */
int C2_HOOK_FASTCALL MovieStopRecordingAndSave(void) {
#ifndef CARPOCALYPSE2_MATCHING
    if (gNext_replay_record_state != 4) {
        return 1;
    }
    ShowStatusMessage(eMiscString_post_processing, eMiscString_please_wait);
    /* State 20 makes MovieRecordFrame ignore the frames rendered here, so they are not captured. */
    gNext_replay_record_state = 20;
    RenderAFrame(1);
    RenderAFrame(1);
    gNext_replay_record_state = 5;
    WriteBannerFrame();
    gNext_replay_record_state = 0;
    MovieFinishOutput();
#endif
    return 1;
}



#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern tS3_sound_tag C2_HOOK_FASTCALL DRS3StartSound(tS3_outlet* pOutlet, tS3_sound_id pSound);
extern br_uint_8 bl;
extern tS3_outlet* gEffects_outlet;
extern undefined4 gNext_replay_record_state;
extern struct FSSpec gQt_file_spec;
extern char gQuick_time_compressor[32];
extern char gQuick_time_quality[32];
extern short gQuicktime_movie_file;
extern int gRecording_paused;
extern int gShow_status_message;
extern int gStatus_message_1;
extern int gStatus_message_2;
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern unsigned int C2_HOOK_CDECL FUN_00575340();
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern void C2_HOOK_FASTCALL PDFileDelete(const char* pPath, int pIgnore_read_only);
extern void C2_HOOK_FASTCALL RenderAFrame(int pDepth_mask_on);
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gString_0065ef90[];
extern char gString_0065efa8[];
#endif
#ifdef CARPOCALYPSE2_MATCHING
extern char gMatchString_0065ef90[];
extern char gMatchString_0065efa8[];
#endif
// FUNCTION: CARMA2_HW 0x004e1700
void C2_HOOK_CDECL InitQuickTimeStuff(void) {
    OSErr err;

    gQuickTime_initialized = 0;
#ifndef CARPOCALYPSE2_MATCHING
    /* Movie recording no longer needs QuickTime: non-matching builds write the movie with the SDL3 writer
     * (sdlmovie.c), whereas external/dummyqt's InitializeQTML only ever reports failure, which used to leave
     * the Action Replay record button permanently disabled.  Only a build without SDL3 keeps it disabled. */
    (void)err;
    gQuickTime_initialized = C2SdlMovie_IsAvailable();
#else
    err = InitializeQTML(0);
    if (err == noErr) {
        err = EnterMovies();
        if (err == noErr) {
            gQuickTime_initialized = 1;
        }
    }
#endif
    gQuick_time_temp_path[0] = '\0';
    gQuick_time_movie_path_stub[0] = '\0';
    gQuick_time_banner_texture_name[0] = '\0';
}

// FUNCTION: CARMA2_HW 0x004e1740
void C2_HOOK_FASTCALL SetQuickTimeDefaults(void) {

    if (gQuick_time_quality[0] == '\0') {
        strcpy(gQuick_time_quality, gQuickTime_quality_options[0].name);
    }
    if (gQuick_time_compressor[0] == '\0') {
        strcpy(gQuick_time_compressor, gQuickTime_compressor_options[0].name);
    }
    if (gQuick_time_temp_path[0] == '\0') {
        PathCat(gQuick_time_temp_path, gApplication_path, "QTTMP");
    }
    if (gQuick_time_movie_path_stub[0] == '\0') {
        PathCat(gQuick_time_movie_path_stub, gApplication_path, "MOVIE");
    }
    if (gQuick_time_banner_texture_name[0] == '\0') {
        strcpy(gQuick_time_banner_texture_name, "ARBANNER.PIX");
    }
}

#ifdef C2_USE_ASM
#include "asm/game/movie/004e1810_MovieRecordButtonPressed.c"
#else
// FUNCTION: CARMA2_C 0x004e1810
void C2_HOOK_FASTCALL MovieRecordButtonPressed(void) {
    const tQuickTime_name_code* pOption;
    int i;

    if (gQuickTime_initialized != 0) {
        if (gNext_replay_record_state == 4) {
            gRecording_paused = gRecording_paused == 0;
            if (gRecording_paused != 0) {
                DRS3StartSound(gEffects_outlet, 0x232b);
                DRS3StartSound(gEffects_outlet, 0x157c);
                gShow_status_message = 1;
                gStatus_message_1 = 0x119;
                gStatus_message_2 = 0;
                return;
            }
            DRS3StartSound(gEffects_outlet, 0x2333);
            gShow_status_message = 1;
            gStatus_message_1 = 0x117;
            gStatus_message_2 = 0;
            return;
        }
        if (gNext_replay_record_state == 0) {
            gStatus_message_1 = 0x116;
            gNext_replay_record_state = 1;
            gShow_status_message = 1;
            gStatus_message_2 = 0x118;
            gQuicktime_movie_file = 0;
            gRecording_paused = 0;
            if (gQuickTime_quality_code == -1) {
                for (i = 0, pOption = gQuickTime_quality_options;
                    pOption < gQuickTime_quality_options + sizeof(gQuickTime_quality_options) / sizeof(gQuickTime_quality_options[0]);
                    i++, pOption++) {
                    if (strcmp(pOption->name, gQuick_time_quality) == 0) {
                        goto quality_found;
                    }
                }
                gQuickTime_quality_code = 0x100;
                goto quality_continue;
            }
quality_continue:
            if (gQuickTime_compressor_code == 0) {
                for (i = 0, pOption = gQuickTime_compressor_options;
                    pOption < gQuickTime_compressor_options + sizeof(gQuickTime_compressor_options) / sizeof(gQuickTime_compressor_options[0]);
                    i++, pOption++) {
                    if (strcmp(pOption->name, gQuick_time_compressor) == 0) {
                        goto compressor_found;
                    }
                }
                gQuickTime_compressor_code = 0x726c6520;
                goto compressor_done;
compressor_found:
                gQuickTime_compressor_code = gQuickTime_compressor_options[i].code;
compressor_done:
                ;
            }
            gQt_file_spec.vRefNum = 0;
            gQt_file_spec.parID = 0;
            strcpy((char*)gQt_file_spec.name, gQuick_time_temp_path);
            c2pstr((char*)gQt_file_spec.name);
        }
    }
    return;
quality_found:
    gQuickTime_quality_code = gQuickTime_quality_options[i].code;
    goto quality_continue;
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/movie/0056a940_FUN_0056a940.c"
#else
// FUNCTION: CARMA2_C 0x0056a940
void C2_HOOK_STDCALL FUN_0056a940(Movie pMovie) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    DisposeMovie(pMovie);
#else
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
OSErr C2_HOOK_CDECL FUN_0056abe0(short pResource_file) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return CloseMovieFile(pResource_file);
#else
    return 1; /* QuickTime recording is unsupported. */
#endif
}

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
TimeValue C2_HOOK_STDCALL FUN_0056b240(Media pMedia) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return GetMediaDuration(pMedia);
#else
    return 0;
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/0056b260_FUN_0056b260.c"
#else
// FUNCTION: CARMA2_C 0x0056b260
unsigned int C2_HOOK_CDECL FUN_0056b260(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x2006b);
#else
    return 0;
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
OSErr C2_HOOK_CDECL FUN_0056b360(Media pMedia) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return EndMediaEdits(pMedia);
#else
    return 1; /* QuickTime recording is unsupported. */
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/0056b380_FUN_0056b380.c"
#else
// FUNCTION: CARMA2_C 0x0056b380
unsigned int C2_HOOK_CDECL FUN_0056b380(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x20074);
#else
    return 0;
#endif
}
#endif

#ifdef C2_USE_ASM
#include "asm/game/movie/0056b460_FUN_0056b460.c"
#else
// FUNCTION: CARMA2_C 0x0056b460
unsigned int C2_HOOK_CDECL FUN_0056b460(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x2007d);
#else
    return 0;
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
OSErr C2_HOOK_CDECL FUN_0056baa0(short pResource_file) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return CloseMovieFile(pResource_file);
#else
    return 1; /* QuickTime recording is unsupported. */
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/0056bac0_FUN_0056bac0.c"
#else
// FUNCTION: CARMA2_C 0x0056bac0
unsigned int C2_HOOK_CDECL FUN_0056bac0(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x200d7);
#else
    return 0;
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
OSErr C2_HOOK_CDECL FUN_0056c600(Track pTrack, TimeValue pTrack_start, TimeValue pMedia_time, TimeValue pMedia_duration, Fixed pMedia_rate) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return InsertMediaIntoTrack(pTrack, pTrack_start, pMedia_time, pMedia_duration, pMedia_rate);
#else
    return 1; /* QuickTime recording is unsupported. */
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/0056c620_FUN_0056c620.c"
#else
// FUNCTION: CARMA2_C 0x0056c620
unsigned int C2_HOOK_CDECL FUN_0056c620(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x20187);
#else
    return 0;
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
Movie C2_HOOK_CDECL FUN_0056c800(Movie pMovie, long pFlatten_flags, const FSSpec* pFile, OSType pCreator, ScriptCode pScript, long pCreate_flags) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((Movie (C2_HOOK_CDECL *)(unsigned int, Movie, long, const FSSpec*, OSType, ScriptCode, long))gQuickTime_trap_dispatcher)(
        0x2019c, pMovie, pFlatten_flags, pFile, pCreator, pScript, pCreate_flags);
#else
    return NULL;
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/0056d800_FUN_0056d800.c"
#else
// FUNCTION: CARMA2_C 0x0056d800
unsigned int C2_HOOK_CDECL FUN_0056d800(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x30005);
#else
    return 0;
#endif
}
#endif

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
OSErr C2_HOOK_CDECL FUN_0056dac0(ImageSequence pSequence) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((OSErr (C2_HOOK_CDECL *)(unsigned int, ImageSequence))gQuickTime_trap_dispatcher)(0x3001b, pSequence);
#else
    return 1; /* QuickTime recording is unsupported. */
#endif
}

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
void C2_HOOK_CDECL FUN_00570ac0(Handle pHandle) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    ((void (C2_HOOK_CDECL *)(unsigned int, Handle))gQuickTime_trap_dispatcher)(0x150032, pHandle);
#else
#endif
}

/* QuickTime trap wrapper; the matching annotation lives in external/dummyqt/src/dummy.c. */
unsigned int C2_HOOK_CDECL FUN_00575340(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x280017);
#else
    return 0;
#endif
}

#ifdef C2_USE_ASM
#include "asm/game/movie/00575360_FUN_00575360.c"
#else
// FUNCTION: CARMA2_C 0x00575360
unsigned int C2_HOOK_CDECL FUN_00575360(void) {
#ifdef _WIN32
    if (gQuickTime_trap_callback != NULL) {
        gQuickTime_trap_callback();
    }
    return ((unsigned int (C2_HOOK_CDECL *)(unsigned int))gQuickTime_trap_dispatcher)(0x280018);
#else
    return 0;
#endif
}
#endif

// MovieRecordButtonPressed

#ifdef C2_USE_ASM
#include "asm/game/movie/004e1a20_MovieStopRecordingIfNecessary.c"
#else
// FUNCTION: CARMA2_C 0x004e1a20
int C2_HOOK_FASTCALL MovieStopRecordingIfNecessary(void) {
    MovieStopRecordingAndSave();
    KillStatusMessage();
    return 1;
}
#endif

// GenerateOneMovieFrame

// MovieRecordFrame

// MovieRecording

// KillStatusMessage

// ShowStatusMessage

// GetMovieWidth

// GetMovieHeight

// TidyMovieARDisplay

// TrapS3SoundOutput

// FreeS3SoundOutput

// FUNCTION: CARMA2_HW 0x004e1c30
void C2_HOOK_FASTCALL NoOp_004e1c30(void) {
}

// FUNCTION: CARMA2_HW 0x004e1c40
void C2_HOOK_FASTCALL NoOp_004e1c40(void) {
}

// FUNCTION: CARMA2_HW 0x004e1c50
void C2_HOOK_FASTCALL NoOp_004e1c50(void) {
}

// FUNCTION: CARMA2_HW 0x004e1c60
void C2_HOOK_FASTCALL NoOp_004e1c60(undefined4 pArg1, undefined4 pArg2, undefined4 pArg3) {
}
