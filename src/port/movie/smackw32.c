/* The films, .SMK files in the folder CUTSCENE. The original plays them with RAD's smackw32.dll. These are the functions
 * of it that the game calls (PlaySmackerFile, 0x0043e770), on libsmacker (external/libsmacker) and SDL.
 *
 * The game draws the pictures and keeps the time. For each frame it looks at NewPalette, has SmackDoFrame put the picture
 * into its buffer, shows it, goes to the next frame with SmackNextFrame, and asks SmackWait until that one is due. The
 * sound plays by itself, as with the DLL. */
#include "smack.h"

#include "sdl3/sdl3_casefix.h"

#include <SDL3/SDL.h>
#include <smacker.h>

#include <stdio.h>
#include <string.h>

#define SOUND_TRACKS 7

typedef struct tFilm {
    struct _SMACK smack; /* what the game sees; has to be first */
    smk file;
    double ms_per_frame;
    unsigned int frames_done; /* that SmackDoFrame has given to the game */
    Uint64 start;             /* when it gave the first, in ms */
    /* where the game wants the picture (SmackToBuffer) */
    unsigned char* buffer;
    unsigned int x, y, pitch, height;
    /* the sound tracks that play; NULL for the others, and without a sound card */
    SDL_AudioStream* sound[SOUND_TRACKS];
    int uses_sound; /* SDL's sound is in use for this film; it closes streams when nobody uses it */
} tFilm;

/* Opens the film, in any mix of upper and lower case where the system tells them apart. On Linux and Android every fopen()
 * does that by itself (any_case.c has the same for the game's other files). */
static FILE* OpenFilm(const char* pPath) {
    FILE* f = fopen(pPath, "rb");

#if !defined(_WIN32) && !defined(CARPOCALYPSE2_CASEFIX_WRAP)
    if (f == NULL && carpocalypse2_case_fix_enabled()) {
        f = fopen(carpocalypse2_fix_path_case(pPath), "rb");
    }
#endif
    return f;
}

/* Takes what the decoder has of the frame it is at: the palette for the game to see, and the sound. The sound plays from
 * here on, one frame ahead of the picture at least, so that it does not stop while the game draws. */
static void TakeFrame(tFilm* pFilm) {
    const unsigned char* palette = smk_get_palette(pFilm->file);
    int first = pFilm->frames_done == 0;
    int i;

    pFilm->smack.NewPalette = first || memcmp(pFilm->smack.Palette, palette, 3 * 256) != 0;
    memcpy(pFilm->smack.Palette, palette, 3 * 256);
    for (i = 0; i < SOUND_TRACKS; i++) {
        if (pFilm->sound[i] != NULL) {
            SDL_PutAudioStreamData(pFilm->sound[i], smk_get_audio(pFilm->file, (unsigned char)i), (int)smk_get_audio_size(pFilm->file, (unsigned char)i));
        }
    }
}

/* Opens a sound stream for each track of the film that is in pTracks (bit 0 is the first). The streams wait. */
static void OpenSound(tFilm* pFilm, unsigned int pTracks) {
    unsigned char tracks, channels[SOUND_TRACKS], bits[SOUND_TRACKS];
    unsigned long rates[SOUND_TRACKS];
    SDL_AudioSpec spec;
    int i;

    if (smk_info_audio(pFilm->file, &tracks, channels, bits, rates) < 0 || (tracks & pTracks) == 0 || !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
        return;
    }
    pFilm->uses_sound = 1;
    for (i = 0; i < SOUND_TRACKS; i++) {
        if (tracks & pTracks & (1u << i)) {
            spec.format = bits[i] == 16 ? SDL_AUDIO_S16 : SDL_AUDIO_U8;
            spec.channels = channels[i];
            spec.freq = (int)rates[i];
            pFilm->sound[i] = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
        }
    }
}

/* Opens a film and reads its first frame. uFlags says which sound tracks to play (SMACKTRACK1 and so on). Returns NULL when
 * there is no such film or it cannot be read. */
HSMACK SMACK_STDCALL SmackOpen(const char* path, unsigned int uFlags, unsigned int uExtraBuffers) {
    unsigned int tracks = (uFlags & SMACKTRACKS) / SMACKTRACK1;
    unsigned long width, height, frames;
    double us_per_frame;
    tFilm* film;
    FILE* f;

    (void)uExtraBuffers;
    f = OpenFilm(path);
    if (f == NULL) {
        return NULL;
    }
    film = SDL_calloc(1, sizeof(*film));
    if (film == NULL) {
        fclose(f);
        return NULL;
    }
    film->file = smk_open_filepointer(f, SMK_MODE_DISK); /* closes the file, also when it fails */
    if (film->file == NULL) {
        SDL_free(film);
        return NULL;
    }
    if (smk_info_all(film->file, NULL, &frames, &us_per_frame) < 0 || smk_info_video(film->file, &width, &height, NULL) < 0
        || smk_enable_all(film->file, (unsigned char)(SMK_VIDEO_TRACK | tracks)) < 0 || smk_first(film->file) < 0) {
        SmackClose(&film->smack);
        return NULL;
    }
    film->smack.Version = 2;
    film->smack.Width = (unsigned int)width;
    film->smack.Height = (unsigned int)height;
    film->smack.Frames = (unsigned int)frames;
    film->ms_per_frame = us_per_frame / 1000.;
    film->smack.MSPerFrame = (unsigned int)film->ms_per_frame;
    film->smack.OpenFlags = uFlags;
    OpenSound(film, tracks);
    TakeFrame(film);
    return &film->smack;
}

void SMACK_STDCALL SmackClose(HSMACK handle) {
    tFilm* film = (tFilm*)handle;
    int i;

    for (i = 0; i < SOUND_TRACKS; i++) {
        SDL_DestroyAudioStream(film->sound[i]);
    }
    if (film->uses_sound) {
        SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
    smk_close(film->file);
    SDL_free(film);
}

/* Says where SmackDoFrame puts each picture from now on: at (uX, uY) in pBuffer, which has uHeight rows of uPitch bytes.
 * Pictures have one byte for each pixel; uFlags would ask for others, which the game never does. */
void SMACK_STDCALL SmackToBuffer(HSMACK handle, unsigned int uX, unsigned int uY, unsigned int uPitch, unsigned int uHeight, void* pBuffer, unsigned int uFlags) {
    tFilm* film = (tFilm*)handle;

    (void)uFlags;
    film->buffer = pBuffer;
    film->x = uX;
    film->y = uY;
    film->pitch = uPitch;
    film->height = uHeight;
}

/* Puts the picture of the current frame into the game's buffer, as much of it as fits. The film's time begins with the
 * first one. */
unsigned int SMACK_STDCALL SmackDoFrame(HSMACK handle) {
    tFilm* film = (tFilm*)handle;
    const unsigned char* picture = smk_get_video(film->file);
    unsigned int row;
    int i;

    if (film->buffer != NULL && film->x < film->pitch) {
        for (row = 0; row < film->smack.Height && film->y + row < film->height; row++) {
            memcpy(film->buffer + (film->y + row) * film->pitch + film->x, picture + row * film->smack.Width,
                SDL_min(film->smack.Width, film->pitch - film->x));
        }
    }
    if (film->frames_done == 0) {
        film->start = SDL_GetTicks();
        for (i = 0; i < SOUND_TRACKS; i++) {
            if (film->sound[i] != NULL) {
                SDL_ResumeAudioStreamDevice(film->sound[i]);
            }
        }
    }
    film->frames_done++;
    return 0;
}

/* Goes to the next frame. A frame that cannot be read leaves the picture as it is. */
void SMACK_STDCALL SmackNextFrame(HSMACK handle) {
    tFilm* film = (tFilm*)handle;

    if (smk_next(film->file) > 0) {
        TakeFrame(film);
    }
    film->smack.FrameNum++;
}

/* Returns the milliseconds until the frame after the last that SmackDoFrame gave, or 0 when it is due. The game asks again
 * and again, so this rests for a moment to spare the processor. */
unsigned int SMACK_STDCALL SmackWait(HSMACK handle) {
    tFilm* film = (tFilm*)handle;
    double due = film->frames_done * film->ms_per_frame;
    double now = (double)(SDL_GetTicks() - film->start);

    if (film->frames_done == 0 || now >= due) {
        return 0;
    }
    SDL_Delay(1);
    return (unsigned int)SDL_ceil(due - now);
}

/* The DLL gets ready to use MMX, to play through DirectSound, and to draw into the game's window. None of it is needed. */
unsigned int SMACK_STDCALL SmackUseMMX(unsigned int flag) {
    (void)flag;
    return 0;
}

int SMACK_STDCALL SmackSoundUseDirectSound(SMACK_HWND hWnd) {
    (void)hWnd;
    return 0;
}

/* Returns 0 when it fails, as the DLL does. */
int SMACK_STDCALL SmackBufferOpen(SMACK_HWND a1, long a2, long a3, long a4, long a5, long a6) {
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    return 1;
}

/* The game has a second way to play a film, for a renderer that is not in 16 bits (gNbPixelBits), which the port never has.
 * It begins with SmackBlitOpen, and without a blitter there is no film. */
HSMACKBLIT SMACK_STDCALL SmackBlitOpen(unsigned int uSurfaceFormat) {
    (void)uSurfaceFormat;
    return NULL;
}

void SMACK_STDCALL SmackBlitSetPalette(HSMACKBLIT hBlit, void* pPalette, unsigned int uPalType) {
    (void)hBlit;
    (void)pPalette;
    (void)uPalType;
}

void SMACK_STDCALL SmackBlit(HSMACKBLIT hBlit, void* pDest, unsigned int uDestPitch, unsigned int uDestX, unsigned int uDestY, void* pSrc, unsigned int uSrcPitch, unsigned int uSrcX, unsigned int uSrcY, unsigned int uSrcZ, unsigned int uSrcW) {
    (void)hBlit;
    (void)pDest;
    (void)uDestPitch;
    (void)uDestX;
    (void)uDestY;
    (void)pSrc;
    (void)uSrcPitch;
    (void)uSrcX;
    (void)uSrcY;
    (void)uSrcZ;
    (void)uSrcW;
}

void SMACK_STDCALL SmackBlitClose(HSMACKBLIT hBlit) {
    (void)hBlit;
}
